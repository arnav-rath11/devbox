#include "../include/backup.h"
#include "../include/common.h"

void backup_data(void) {
    char ts[32];
    get_current_time(ts, sizeof(ts));
    for (int i = 0; ts[i]; i++)
        if (ts[i] == ' ' || ts[i] == ':') ts[i] = '-';

    char archive[256];
    snprintf(archive, sizeof(archive), "backup_%s.tar.gz", ts);

#ifdef _WIN32
    printf(YELLOW "Windows: manually copy the data/ folder to back up.\n" RESET);
#else
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "tar -czf %s data/ 2>/dev/null", archive);
    if (system(cmd) == 0)
        printf(GREEN "✔ Backup saved to %s\n\n" RESET, archive);
    else
        printf(RED "Backup failed. Ensure data/ exists.\n" RESET);
#endif
}

void restore_data(const char *path) {
#ifdef _WIN32
    printf(YELLOW "Windows: manually copy the backup data/ folder here.\n" RESET);
#else
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "tar -xzf %s 2>/dev/null", path);
    if (system(cmd) == 0)
        printf(GREEN "✔ Data restored from %s\n\n" RESET, path);
    else
        printf(RED "Restore failed. Check the backup path.\n" RESET);
#endif
}

void export_data(const char *type) {
    if (strcmp(type, "notes") == 0) {
        FILE *src = fopen(NOTES_FILE, "rb");
        if (!src) { printf(YELLOW "No notes to export.\n" RESET); return; }

        FILE *csv = fopen("notes_export.csv", "w");
        fprintf(csv, "ID,Title,Category,Tag,Created\n");

        Note n;
        while (fread(&n, sizeof(Note), 1, src))
            fprintf(csv, "%d,\"%s\",\"%s\",\"%s\",\"%s\"\n",
                    n.id, n.title, n.category, n.tag, n.created);

        fclose(src); fclose(csv);
        printf(GREEN "✔ Notes exported to notes_export.csv\n\n" RESET);
    } else {
        printf(YELLOW "Export type unknown. Try: devbox export notes\n" RESET);
    }
}