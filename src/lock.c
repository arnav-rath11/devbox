#include "../include/lock.h"
#include "../include/common.h"

static void xor_crypt(unsigned char *data, size_t len, const char *key) {
    size_t klen = strlen(key);
    for (size_t i = 0; i < len; i++)
        data[i] ^= (unsigned char)key[i % klen];
}

void lock_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { printf(RED "Cannot open file: %s\n" RESET, path); return; }

    char password[MAX_PASS];
    printf(CYAN "Set encryption password: " RESET);
    fgets(password, MAX_PASS, stdin);
    password[strcspn(password, "\n")] = 0;

    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    rewind(f);

    unsigned char *buf = malloc(sz);
    if (!buf) { fclose(f); return; }
    fread(buf, 1, sz, f);
    fclose(f);

    xor_crypt(buf, sz, password);

    char outpath[512];
    snprintf(outpath, sizeof(outpath), "%s.enc", path);
    FILE *out = fopen(outpath, "wb");
    fwrite(buf, 1, sz, out);
    fclose(out);
    free(buf);

    printf(GREEN "✔ File locked → %s\n" RESET, outpath);

    FILE *log = fopen("data/locked.dat", "a");
    if (log) { fprintf(log, "%s\n", outpath); fclose(log); }
}

void unlock_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { printf(RED "Cannot open file: %s\n" RESET, path); return; }

    char password[MAX_PASS];
    printf(CYAN "Enter decryption password: " RESET);
    fgets(password, MAX_PASS, stdin);
    password[strcspn(password, "\n")] = 0;

    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    rewind(f);

    unsigned char *buf = malloc(sz);
    fread(buf, 1, sz, f);
    fclose(f);

    xor_crypt(buf, sz, password);

    char outpath[512];
    strncpy(outpath, path, sizeof(outpath));
    char *dot = strstr(outpath, ".enc");
    if (dot) *dot = '\0';
    else strncat(outpath, ".dec", sizeof(outpath) - strlen(outpath) - 1);

    FILE *out = fopen(outpath, "wb");
    fwrite(buf, 1, sz, out);
    fclose(out);
    free(buf);

    printf(GREEN "✔ File unlocked → %s\n" RESET, outpath);
}

int count_locked_files(void) {
    FILE *f = fopen("data/locked.dat", "r");
    if (!f) return 0;
    int n = 0; char line[512];
    while (fgets(line, sizeof(line), f)) n++;
    fclose(f); return n;
}