#include "../include/help.h"
#include "../include/common.h"

static const char *ALL_CMDS[] = {
    "task", "note", "password", "lock", "unlock", "hash",
    "focus", "dashboard", "stats", "search", "explorer", "compare",
    "json", "encode", "decode", "uuid", "time", "calc", "convert", "color",
    "create", "usage", "report", "backup", "restore", "export",
    "settings", "help", "manual", NULL
};

static int lev(const char *a, const char *b) {
    int la = strlen(a), lb = strlen(b);
    int d[64][64];
    for (int i = 0; i <= la; i++) d[i][0] = i;
    for (int j = 0; j <= lb; j++) d[0][j] = j;
    for (int i = 1; i <= la; i++)
        for (int j = 1; j <= lb; j++) {
            int cost = a[i-1] != b[j-1];
            int mn = d[i-1][j] + 1;
            if (d[i][j-1] + 1 < mn) mn = d[i][j-1] + 1;
            if (d[i-1][j-1] + cost < mn) mn = d[i-1][j-1] + cost;
            d[i][j] = mn;
        }
    return d[la][lb];
}

void suggest_command(const char *unknown) {
    printf(RED "Unknown command: '%s'\n\n" RESET, unknown);
    printf(YELLOW "Did you mean:\n" RESET);
    for (int i = 0; ALL_CMDS[i]; i++)
        if (lev(unknown, ALL_CMDS[i]) <= 2)
            printf("  " CYAN "%s\n" RESET, ALL_CMDS[i]);
    printf("\nRun " BOLD "devbox help" RESET " for all commands.\n\n");
}

void help_general(void) {
    printf(CYAN BOLD "\n── DEVBOX v1.0 Help ──────────────────────────────────\n\n" RESET);

    printf(BOLD "Tasks:\n" RESET);
    printf("  devbox task add          Add a task\n");
    printf("  devbox task list         List all tasks\n");
    printf("  devbox task done <id>    Mark task done\n");
    printf("  devbox task delete <id>  Delete task\n\n");

    printf(BOLD "Notes:\n" RESET);
    printf("  devbox note add          Add a note\n");
    printf("  devbox note list         List all notes\n");
    printf("  devbox note search <q>   Search notes\n");
    printf("  devbox note delete <id>  Delete note\n\n");

    printf(BOLD "Security:\n" RESET);
    printf("  devbox password <len>    Generate password\n");
    printf("  devbox lock <file>       Encrypt file\n");
    printf("  devbox unlock <file>     Decrypt file\n");
    printf("  devbox hash <file>       Hash a file\n\n");

    printf(BOLD "Focus:\n" RESET);
    printf("  devbox focus start <m>   Pomodoro timer\n");
    printf("  devbox focus stats       Focus statistics\n\n");

    printf(BOLD "File Utilities:\n" RESET);
    printf("  devbox stats <file>      File statistics\n");
    printf("  devbox search <pattern>  Search files\n");
    printf("  devbox explorer          File explorer\n");
    printf("  devbox compare f1 f2     Compare two files\n\n");

    printf(BOLD "Developer Tools:\n" RESET);
    printf("  devbox json <file>       Format JSON\n");
    printf("  devbox encode <file>     Base64 encode\n");
    printf("  devbox decode <file>     Base64 decode\n");
    printf("  devbox uuid              Generate UUID\n");
    printf("  devbox time now|<ts>     Timestamp convert\n");
    printf("  devbox calc              Calculator\n");
    printf("  devbox convert           Unit converter\n");
    printf("  devbox color <#hex>      Color preview\n\n");

    printf(BOLD "Project Generator:\n" RESET);
    printf("  devbox create cproject   Scaffold C project\n");
    printf("  devbox create webapp     Scaffold web project\n");
    printf("  devbox create cli        Scaffold CLI tool\n\n");

    printf(BOLD "Analytics:\n" RESET);
    printf("  devbox dashboard         Productivity dashboard\n");
    printf("  devbox usage             Usage statistics\n");
    printf("  devbox report            Weekly report\n\n");

    printf(BOLD "Data:\n" RESET);
    printf("  devbox backup            Backup all data\n");
    printf("  devbox restore <file>    Restore backup\n");
    printf("  devbox export notes      Export notes\n\n");

    printf(BOLD "Other:\n" RESET);
    printf("  devbox manual            Full manual\n");
    printf("  devbox settings          Settings menu\n\n");
}

void help_command(const char *cmd) {
    if (strcmp(cmd, "task") == 0) {
        printf(CYAN BOLD "\n── task ──\n" RESET);
        printf("Purpose: Manage tasks with priority and due dates.\n\n");
        printf("Usage:\n");
        printf("  devbox task add\n  devbox task list\n");
        printf("  devbox task done <id>\n  devbox task delete <id>\n\n");
        printf("Example:\n  devbox task add\n  devbox task done 3\n\n");
    } else if (strcmp(cmd, "password") == 0) {
        printf(CYAN BOLD "\n── password ──\n" RESET);
        printf("Purpose: Generate strong random passwords.\n\n");
        printf("Usage: devbox password <length>\n\n");
        printf("Example: devbox password 20\n\n");
        printf("Strength: <10 = WEAK, 10-15 = MEDIUM, 16+ = STRONG\n\n");
    } else if (strcmp(cmd, "focus") == 0) {
        printf(CYAN BOLD "\n── focus ──\n" RESET);
        printf("Purpose: Pomodoro-style focus timer.\n\n");
        printf("Usage:\n  devbox focus start <minutes>\n  devbox focus stats\n\n");
        printf("Example: devbox focus start 25\n\n");
    } else if (strcmp(cmd, "lock") == 0) {
        printf(CYAN BOLD "\n── lock / unlock ──\n" RESET);
        printf("Purpose: Encrypt or decrypt files with a password.\n\n");
        printf("Usage:\n  devbox lock <file>\n  devbox unlock <file.enc>\n\n");
    } else {
        printf(YELLOW "No detailed help for '%s'. Try: devbox help\n\n" RESET, cmd);
    }
}

void show_manual(void) {
    printf(CYAN BOLD "\n════════════════════════════════════════\n");
    printf("          DEVBOX v1.0 MANUAL\n");
    printf("════════════════════════════════════════\n\n" RESET);

    printf(BOLD "DESCRIPTION\n" RESET);
    printf("  DEVBOX is an all-in-one terminal productivity suite built in C.\n");
    printf("  Combines task management, notes, encryption, developer tools,\n");
    printf("  file utilities, and project scaffolding into one CLI binary.\n\n");

    printf(BOLD "INTERACTIVE MODE\n" RESET);
    printf("  Run `devbox` (no arguments) to open the interactive menu.\n\n");

    printf(BOLD "DATA STORAGE\n" RESET);
    printf("  All data lives in ./data/ as binary files.\n");
    printf("  Use `devbox backup` to create a full tar.gz backup.\n\n");

    printf(BOLD "ENCRYPTION NOTE\n" RESET);
    printf("  File locking uses XOR cipher with your password as the key.\n");
    printf("  For stronger security, upgrade to AES (via OpenSSL).\n\n");

    printf(BOLD "EXTENDING DEVBOX\n" RESET);
    printf("  1. Create src/mymod.c and include/mymod.h\n");
    printf("  2. Add to Makefile SRCS list\n");
    printf("  3. Add a command case in main.c\n\n");

    help_general();
}