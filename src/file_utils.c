#include "../include/file_utils.h"
#include "../include/common.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

void file_stats(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { printf(RED "Cannot open: %s\n" RESET, path); return; }

    long lines = 0, words = 0, chars = 0;
    int in_word = 0;
    int c;

    while ((c = fgetc(f)) != EOF) {
        chars++;
        if (c == '\n') lines++;
        if (c == ' ' || c == '\n' || c == '\t') in_word = 0;
        else { if (!in_word) { words++; in_word = 1; } }
    }
    fclose(f);

    printf(BOLD "\nFile Stats: %s\n" RESET, path);
    printf("Lines      : " CYAN "%ld\n" RESET, lines);
    printf("Words      : " CYAN "%ld\n" RESET, words);
    printf("Characters : " CYAN "%ld\n\n" RESET, chars);
}

void file_search(const char *pattern) {
#ifdef _WIN32
    WIN32_FIND_DATA fd;
    HANDLE h = FindFirstFile(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        printf(YELLOW "No files found matching: %s\n" RESET, pattern);
        return;
    }
    printf(BOLD "\nFiles matching '%s':\n" RESET, pattern);
    do {
        printf("  " CYAN "%s\n" RESET, fd.cFileName);
    } while (FindNextFile(h, &fd));
    FindClose(h);
#else
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "find . -name \"%s\" 2>/dev/null", pattern);
    printf(BOLD "\nSearching for: %s\n\n" RESET, pattern);
    system(cmd);
#endif
}

void file_explorer(void) {
#ifdef _WIN32
    printf(YELLOW "File explorer: use Windows Explorer or dir command.\n" RESET);
#else
    char path[512] = ".";
    DIR *d;
    struct dirent *entry;

    while (1) {
        d = opendir(path);
        if (!d) { printf(RED "Cannot open directory.\n" RESET); break; }

        printf(CYAN BOLD "\n📁 %s\n" RESET, path);
        printf("───────────────────────────\n");

        int idx = 1;
        char entries[256][256];
        int is_dir[256];
        int count = 0;

        while ((entry = readdir(d)) != NULL && count < 256) {
            if (entry->d_name[0] == '.') continue;
            strcpy(entries[count], entry->d_name);

            char full[1024];
            snprintf(full, sizeof(full), "%s/%s", path, entry->d_name);
            struct stat st;
            stat(full, &st);
            is_dir[count] = S_ISDIR(st.st_mode);

            if (is_dir[count])
                printf("[%d] " BLUE "📁 %s/\n" RESET, idx, entry->d_name);
            else
                printf("[%d] 📄 %s\n", idx, entry->d_name);
            count++; idx++;
        }
        closedir(d);

        printf("\n[0] Back/Quit\nSelect: ");
        int choice; scanf("%d", &choice); getchar();
        if (choice == 0) break;
        if (choice < 1 || choice > count) continue;

        choice--;
        if (is_dir[choice]) {
            char newpath[1024];
            snprintf(newpath, sizeof(newpath), "%s/%s", path, entries[choice]);
            strncpy(path, newpath, sizeof(path));
        } else {
            printf(BOLD "File: %s/%s\n" RESET, path, entries[choice]);
        }
    }
#endif
}

void file_compare(const char *f1, const char *f2) {
    FILE *a = fopen(f1, "r"), *b = fopen(f2, "r");
    if (!a || !b) {
        printf(RED "Cannot open one or both files.\n" RESET);
        if (a) fclose(a);
        if (b) fclose(b);
        return;
    }

    char la[4096], lb[4096];
    int line = 1, diffs = 0;

    printf(BOLD "\nComparing: %s  ↔  %s\n\n" RESET, f1, f2);

    while (fgets(la, sizeof(la), a) && fgets(lb, sizeof(lb), b)) {
        if (strcmp(la, lb) != 0) {
            printf(RED "Line %d:\n" RESET, line);
            printf("  < %s", la);
            printf("  > %s\n", lb);
            diffs++;
        }
        line++;
    }

    if (diffs == 0) printf(GREEN "Files are identical.\n" RESET);
    else printf(YELLOW "\n%d difference(s) found.\n" RESET, diffs);

    fclose(a); fclose(b);
}