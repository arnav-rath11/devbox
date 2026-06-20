#include "../include/common.h"
#include <sys/stat.h>

void print_banner(void) {
    printf(CYAN BOLD);
    printf("╔══════════════════════════════════╗\n");
    printf("║        DEVBOX v1.0               ║\n");
    printf("║  Developer Productivity Toolbox  ║\n");
    printf("╚══════════════════════════════════╝\n");
    printf(RESET);
}

void get_current_time(char *buf, size_t sz) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, sz, "%Y-%m-%d %H:%M:%S", tm_info);
}

void ensure_data_dir(void) {
#ifdef _WIN32
    _mkdir(DATA_DIR);
#else
    mkdir(DATA_DIR, 0755);
#endif
}

void log_command(const char *cmd) {
    ensure_data_dir();
    FILE *f = fopen(USAGE_FILE, "a");
    if (!f) return;
    char ts[32];
    get_current_time(ts, sizeof(ts));
    fprintf(f, "%s|%s\n", ts, cmd);
    fclose(f);
}