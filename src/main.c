#include "../include/common.h"
#include "../include/tasks.h"
#include "../include/notes.h"
#include "../include/password.h"
#include "../include/lock.h"
#include "../include/hash.h"
#include "../include/focus.h"
#include "../include/dashboard.h"
#include "../include/file_utils.h"
#include "../include/dev_tools.h"
#include "../include/project_gen.h"
#include "../include/help.h"
#include "../include/backup.h"
#include "../include/analytics.h"

static void interactive_menu(void);

int main(int argc, char *argv[]) {
    ensure_data_dir();

    if (argc == 1) {
        interactive_menu();
        return 0;
    }

    const char *cmd = argv[1];
    log_command(cmd);

    if (strcmp(cmd, "help") == 0) {
        if (argc >= 3) help_command(argv[2]);
        else help_general();
    }
    else if (strcmp(cmd, "manual") == 0) show_manual();

    else if (strcmp(cmd, "task") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox task add|list|done <id>|delete <id>\n" RESET); return 1; }
        if      (strcmp(argv[2], "add")    == 0) task_add();
        else if (strcmp(argv[2], "list")   == 0) task_list();
        else if (strcmp(argv[2], "done")   == 0) { if (argc >= 4) task_done(atoi(argv[3])); }
        else if (strcmp(argv[2], "delete") == 0) { if (argc >= 4) task_delete(atoi(argv[3])); }
        else suggest_command(argv[2]);
    }

    else if (strcmp(cmd, "note") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox note add|list|search <q>|delete <id>\n" RESET); return 1; }
        if      (strcmp(argv[2], "add")    == 0) note_add();
        else if (strcmp(argv[2], "list")   == 0) note_list();
        else if (strcmp(argv[2], "search") == 0) {
            if (argc >= 4) note_search(argv[3]);
            else printf(YELLOW "Provide a search query.\n" RESET);
        }
        else if (strcmp(argv[2], "delete") == 0) { if (argc >= 4) note_delete(atoi(argv[3])); }
        else suggest_command(argv[2]);
    }

    else if (strcmp(cmd, "password") == 0) {
        int len = (argc >= 3) ? atoi(argv[2]) : 16;
        generate_password(len);
    }

    else if (strcmp(cmd, "lock") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox lock <file>\n" RESET); return 1; }
        lock_file(argv[2]);
    }
    else if (strcmp(cmd, "unlock") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox unlock <file.enc>\n" RESET); return 1; }
        unlock_file(argv[2]);
    }

    else if (strcmp(cmd, "hash") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox hash <file>\n" RESET); return 1; }
        hash_file(argv[2]);
    }

    else if (strcmp(cmd, "focus") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox focus start <mins> | focus stats\n" RESET); return 1; }
        if (strcmp(argv[2], "start") == 0) {
            int mins = (argc >= 4) ? atoi(argv[3]) : 25;
            focus_start(mins);
        } else if (strcmp(argv[2], "stats") == 0) focus_stats();
        else suggest_command(argv[2]);
    }

    else if (strcmp(cmd, "dashboard") == 0) show_dashboard();

    else if (strcmp(cmd, "stats") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox stats <file>\n" RESET); return 1; }
        file_stats(argv[2]);
    }

    else if (strcmp(cmd, "search") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox search <pattern>\n" RESET); return 1; }
        file_search(argv[2]);
    }

    else if (strcmp(cmd, "explorer") == 0) file_explorer();

    else if (strcmp(cmd, "compare") == 0) {
        if (argc < 4) { printf(YELLOW "Usage: devbox compare <file1> <file2>\n" RESET); return 1; }
        file_compare(argv[2], argv[3]);
    }

    else if (strcmp(cmd, "json") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox json <file.json>\n" RESET); return 1; }
        json_format(argv[2]);
    }

    else if (strcmp(cmd, "encode") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox encode <file>\n" RESET); return 1; }
        base64_encode_file(argv[2]);
    }
    else if (strcmp(cmd, "decode") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox decode <file>\n" RESET); return 1; }
        base64_decode_file(argv[2]);
    }

    else if (strcmp(cmd, "uuid") == 0) generate_uuid();

    else if (strcmp(cmd, "time") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox time now | devbox time <unix_ts>\n" RESET); return 1; }
        time_convert(argv[2]);
    }

    else if (strcmp(cmd, "calc") == 0) calculator();

    else if (strcmp(cmd, "convert") == 0) unit_converter();

    else if (strcmp(cmd, "color") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox color <#RRGGBB>\n" RESET); return 1; }
        color_preview(argv[2]);
    }

    else if (strcmp(cmd, "create") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox create cproject|webapp|cli\n" RESET); return 1; }
        create_project(argv[2]);
    }

    else if (strcmp(cmd, "usage")  == 0) show_usage();
    else if (strcmp(cmd, "report") == 0) show_report();

    else if (strcmp(cmd, "backup") == 0) backup_data();
    else if (strcmp(cmd, "restore") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox restore <backup.tar.gz>\n" RESET); return 1; }
        restore_data(argv[2]);
    }
    else if (strcmp(cmd, "export") == 0) {
        if (argc < 3) { printf(YELLOW "Usage: devbox export notes\n" RESET); return 1; }
        export_data(argv[2]);
    }

    else if (strcmp(cmd, "settings") == 0) {
        printf(CYAN BOLD "\n-- Settings --\n" RESET);
        printf("Settings module coming in v1.1.\n\n");
    }

    else {
        suggest_command(cmd);
        return 1;
    }

    return 0;
}

static void interactive_menu(void) {
    print_banner();
    int choice;
    do {
        printf(CYAN BOLD);
        printf("+==============================+\n");
        printf("|        DEVBOX v1.0           |\n");
        printf("+==============================+\n");
        printf(RESET);
        printf("|  1.  Dashboard               |\n");
        printf("|  2.  Tasks                   |\n");
        printf("|  3.  Notes                   |\n");
        printf("|  4.  Focus Timer             |\n");
        printf("|  5.  Password Generator      |\n");
        printf("|  6.  File Locker             |\n");
        printf("|  7.  File Statistics         |\n");
        printf("|  8.  Developer Tools         |\n");
        printf("|  9.  Project Generator       |\n");
        printf("| 10.  Analytics               |\n");
        printf("| 11.  Help                    |\n");
        printf("| 12.  Exit                    |\n");
        printf(CYAN BOLD "+==============================+\n" RESET);
        printf(YELLOW "Select: " RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
            case 1: show_dashboard(); break;
            case 2: {
                printf("1.Add  2.List  3.Done  4.Delete: ");
                int tc; scanf("%d", &tc); getchar();
                if      (tc == 1) task_add();
                else if (tc == 2) task_list();
                else if (tc == 3) { printf("ID: "); int id; scanf("%d",&id); getchar(); task_done(id); }
                else if (tc == 4) { printf("ID: "); int id; scanf("%d",&id); getchar(); task_delete(id); }
                break;
            }
            case 3: {
                printf("1.Add  2.List  3.Search  4.Delete: ");
                int nc; scanf("%d", &nc); getchar();
                if      (nc == 1) note_add();
                else if (nc == 2) note_list();
                else if (nc == 3) {
                    printf("Query: "); char q[256];
                    fgets(q, 256, stdin); q[strcspn(q,"\n")] = 0;
                    note_search(q);
                }
                else if (nc == 4) { printf("ID: "); int id; scanf("%d",&id); getchar(); note_delete(id); }
                break;
            }
            case 4: {
                printf("Minutes (0 = default 25): ");
                int mins; scanf("%d",&mins); getchar();
                focus_start(mins == 0 ? 25 : mins);
                break;
            }
            case 5: {
                printf("Length: ");
                int len; scanf("%d",&len); getchar();
                generate_password(len);
                break;
            }
            case 6: {
                printf("1.Lock  2.Unlock: ");
                int lc; scanf("%d",&lc); getchar();
                printf("File path: "); char fp[512];
                fgets(fp, 512, stdin); fp[strcspn(fp,"\n")] = 0;
                if (lc == 1) lock_file(fp); else unlock_file(fp);
                break;
            }
            case 7: {
                printf("File path: "); char sp[512];
                fgets(sp, 512, stdin); sp[strcspn(sp,"\n")] = 0;
                file_stats(sp);
                break;
            }
            case 8: {
                printf("1.UUID  2.Timestamp  3.Calc  4.Convert: ");
                int dc; scanf("%d",&dc); getchar();
                if      (dc == 1) generate_uuid();
                else if (dc == 2) time_convert("now");
                else if (dc == 3) calculator();
                else if (dc == 4) unit_converter();
                break;
            }
            case 9: {
                printf("1.cproject  2.webapp  3.cli: ");
                int pc; scanf("%d",&pc); getchar();
                create_project(pc==1 ? "cproject" : pc==2 ? "webapp" : "cli");
                break;
            }
            case 10: show_report(); break;
            case 11: help_general(); break;
            case 12: printf(GREEN "Goodbye!\n" RESET); break;
            default: printf(RED "Invalid choice.\n" RESET);
        }
    } while (choice != 12);
}