#include "../include/focus.h"
#include "../include/common.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_sec(s) Sleep((s)*1000)
#else
#include <unistd.h>
#define sleep_sec(s) sleep(s)
#endif

static void load_stats(FocusStats *fs) {
    FILE *f = fopen(FOCUS_FILE, "rb");
    if (!f) { memset(fs, 0, sizeof(*fs)); return; }
    fread(fs, sizeof(FocusStats), 1, f);
    fclose(f);
}

static void save_stats(FocusStats *fs) {
    ensure_data_dir();
    FILE *f = fopen(FOCUS_FILE, "wb");
    if (!f) return;
    fwrite(fs, sizeof(FocusStats), 1, f);
    fclose(f);
}

void focus_start(int minutes) {
    if (minutes <= 0) minutes = 25;
    int total = minutes * 60;

    printf(CYAN BOLD "\n🍅 Pomodoro Timer — %d minutes\n" RESET, minutes);
    printf("Press Ctrl+C to stop early.\n\n");

    for (int elapsed = 0; elapsed <= total; elapsed++) {
        int pct = (elapsed * 40) / total;
        printf("\r[");
        for (int i = 0; i < 40; i++)
            printf(i < pct ? GREEN "█" RESET : "░");
        int rem = total - elapsed;
        printf("] %02d:%02d remaining", rem / 60, rem % 60);
        fflush(stdout);
        if (elapsed < total) sleep_sec(1);
    }

    printf("\n\n" GREEN BOLD "✔ Session complete! Take a break.\n" RESET);

    FocusStats fs;
    load_stats(&fs);
    fs.total_sessions++;
    fs.total_hours += minutes / 60.0f;
    fs.daily_sessions++;
    get_current_time(fs.last_date, sizeof(fs.last_date));
    save_stats(&fs);
}

void focus_stats(void) {
    FocusStats fs; load_stats(&fs);
    printf(BOLD "\n── Focus Statistics ──\n" RESET);
    printf("Total Sessions : " CYAN "%d\n" RESET, fs.total_sessions);
    printf("Total Hours    : " CYAN "%.1f h\n" RESET, fs.total_hours);
    printf("Last Session   : " CYAN "%s\n\n" RESET, fs.last_date);
}

float focus_total_hours(void) {
    FocusStats fs; load_stats(&fs); return fs.total_hours;
}