#include "../include/dashboard.h"
#include "../include/tasks.h"
#include "../include/notes.h"
#include "../include/focus.h"
#include "../include/lock.h"

void show_dashboard(void) {
    char now[32]; get_current_time(now, sizeof(now));

    printf(CYAN BOLD);
    printf("\n╔═══════════════════════════════════════╗\n");
    printf("║          DEVBOX DASHBOARD              ║\n");
    printf("╠═══════════════════════════════════════╣\n");
    printf(RESET);

    printf("║  " YELLOW "Tasks Pending   : " RESET "%-20d   ║\n", task_count_pending());
    printf("║  " GREEN  "Tasks Completed : " RESET "%-20d   ║\n", task_count_done());
    printf("║                                       ║\n");
    printf("║  " BLUE   "Notes Stored    : " RESET "%-20d   ║\n", note_count());
    printf("║                                       ║\n");
    printf("║  " MAGENTA"Focus Hours     : " RESET "%-20.1f   ║\n", focus_total_hours());
    printf("║                                       ║\n");
    printf("║  " RED    "Files Locked    : " RESET "%-20d   ║\n", count_locked_files());
    printf("║                                       ║\n");
    printf("║  " CYAN   "Current Date    : " RESET "%-20s   ║\n", now);

    printf(CYAN BOLD);
    printf("╚═══════════════════════════════════════╝\n\n" RESET);
}