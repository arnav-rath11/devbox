#include "../include/analytics.h"
#include "../include/common.h"

void show_usage(void) {
    FILE *f = fopen(USAGE_FILE, "r");
    if (!f) { printf(YELLOW "No usage data yet.\n" RESET); return; }

    char cmd_counts[64][64] = {0};
    int counts[64] = {0};
    int total = 0, ncmds = 0;
    char line[256];

    while (fgets(line, sizeof(line), f)) {
        char *pipe = strchr(line, '|');
        if (!pipe) continue;
        char *cmd = pipe + 1;
        cmd[strcspn(cmd, "\n")] = 0;
        total++;

        int found = 0;
        for (int i = 0; i < ncmds; i++) {
            if (strcmp(cmd_counts[i], cmd) == 0) {
                counts[i]++; found = 1; break;
            }
        }
        if (!found && ncmds < 64) {
            strncpy(cmd_counts[ncmds], cmd, 63);
            counts[ncmds++] = 1;
        }
    }
    fclose(f);

    /* Bubble sort descending */
    for (int i = 0; i < ncmds - 1; i++)
        for (int j = 0; j < ncmds - 1 - i; j++)
            if (counts[j] < counts[j+1]) {
                int tc = counts[j]; counts[j] = counts[j+1]; counts[j+1] = tc;
                char tb[64];
                strncpy(tb, cmd_counts[j], 63);
                strncpy(cmd_counts[j], cmd_counts[j+1], 63);
                strncpy(cmd_counts[j+1], tb, 63);
            }

    printf(BOLD "\n── Usage Statistics ──\n\n" RESET);
    printf("Total Commands Run: " CYAN "%d\n\n" RESET, total);
    printf(BOLD "%-20s %s\n" RESET, "Command", "Count");
    printf("────────────────────────────\n");
    int show = ncmds < 10 ? ncmds : 10;
    for (int i = 0; i < show; i++)
        printf("%-20s " CYAN "%d\n" RESET, cmd_counts[i], counts[i]);
    putchar('\n');
}

void show_report(void) {
    printf(BOLD CYAN "\n── Weekly Report ──\n\n" RESET);

    FILE *tf = fopen(TASKS_FILE, "rb");
    int t_done = 0, t_pend = 0;
    if (tf) {
        Task t;
        while (fread(&t, sizeof(Task), 1, tf))
            t.done ? t_done++ : t_pend++;
        fclose(tf);
    }

    FILE *nf = fopen(NOTES_FILE, "rb");
    int n_count = 0;
    if (nf) {
        Note n;
        while (fread(&n, sizeof(Note), 1, nf)) n_count++;
        fclose(nf);
    }

    printf("Tasks Completed : " GREEN "%d\n" RESET, t_done);
    printf("Tasks Pending   : " YELLOW "%d\n" RESET, t_pend);
    printf("Notes Created   : " CYAN "%d\n" RESET, n_count);
    printf("\nRun 'devbox focus stats' for focus hours.\n\n");
}