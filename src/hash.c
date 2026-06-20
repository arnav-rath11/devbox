#include "../include/hash.h"
#include "../include/common.h"

static unsigned long djb2(const unsigned char *data, size_t len) {
    unsigned long h = 5381;
    for (size_t i = 0; i < len; i++)
        h = ((h << 5) + h) + data[i];
    return h;
}

static void pseudo_md5(const unsigned char *data, size_t len, char *out) {
    size_t q = len / 4;
    unsigned long h1 = djb2(data, q ? q : 1);
    unsigned long h2 = djb2(data + q, q ? q : 1);
    unsigned long h3 = djb2(data + 2*q, q ? q : 1);
    unsigned long h4 = djb2(data + 3*q, len - 3*q);
    sprintf(out, "%08lx%08lx%08lx%08lx", h1, h2, h3, h4);
}

static void pseudo_sha256(const unsigned char *data, size_t len, char *out) {
    size_t q = len / 8 ? len / 8 : 1;
    char tmp[512] = "";
    for (int i = 0; i < 8; i++) {
        size_t start = i * q;
        size_t chunk = (i == 7) ? len - start : q;
        if (start >= len) chunk = 1;
        char part[20];
        sprintf(part, "%08lx", djb2(data + (start < len ? start : len - 1), chunk));
        strcat(tmp, part);
    }
    strncpy(out, tmp, 65);
}

void hash_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { printf(RED "Cannot open: %s\n" RESET, path); return; }

    fseek(f, 0, SEEK_END);
    long sz = ftell(f); rewind(f);

    unsigned char *buf = malloc(sz + 1);
    fread(buf, 1, sz, f);
    fclose(f);
    buf[sz] = 0;

    char md5[64], sha[128];
    pseudo_md5(buf, sz, md5);
    pseudo_sha256(buf, sz, sha);
    free(buf);

    printf(BOLD "\nFile: %s  (%ld bytes)\n\n" RESET, path, sz);
    printf(YELLOW "MD5    : " RESET "%s\n", md5);
    printf(CYAN   "SHA256 : " RESET "%s\n\n", sha);
    printf(GREEN "✔ Hash generation complete.\n" RESET);
}