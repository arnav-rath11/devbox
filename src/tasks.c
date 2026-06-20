#include "../include/tasks.h"

static int next_id(void) {
    FILE *f = fopen(TASKS_FILE, "rb");
    if (!f) return 1;
    int max = 0;
    Task t;
    while (fread(&t, sizeof(Task), 1, f)) {
        if (t.id > max) max = t.id;
    }
    fclose(f);
    return max + 1;
}

void task_add(void) {
    ensure_data_dir();
    Task t = {0};
    t.id = next_id();

    printf(CYAN "Task Title: " RESET);
    fgets(t.title, MAX_TITLE, stdin);
    t.title[strcspn(t.title, "\n")] = 0;

    printf(CYAN "Body/Description: " RESET);
    fgets(t.body, MAX_BODY, stdin);
    t.body[strcspn(t.body, "\n")] = 0;

    printf(CYAN "Tag (e.g. work, study): " RESET);
    fgets(t.tag, MAX_TAG, stdin);
    t.tag[strcspn(t.tag, "\n")] = 0;

    printf(CYAN "Priority (1=Low, 2=Med, 3=High): " RESET);
    scanf("%d", &t.priority);
    getchar();
    if (t.priority < 1 || t.priority > 3) t.priority = PRIO_MED;

    printf(CYAN "Due Date (YYYY-MM-DD or leave blank): " RESET);
    fgets(t.due, sizeof(t.due), stdin);
    t.due[strcspn(t.due, "\n")] = 0;

    t.done = 0;
    get_current_time(t.created, sizeof(t.created));

    FILE *f = fopen(TASKS_FILE, "ab");
    if (!f) { printf(RED "Error saving task.\n" RESET); return; }
    fwrite(&t, sizeof(Task), 1, f);
    fclose(f);
    printf(GREEN "✔ Task #%d added!\n" RESET, t.id);
}

void task_list(void) {
    FILE *f = fopen(TASKS_FILE, "rb");
    if (!f) { printf(YELLOW "No tasks found.\n" RESET); return; }

    printf(BOLD "\n%-4s %-30s %-8s %-5s %-12s %s\n" RESET,
           "ID", "Title", "Priority", "Done", "Due", "Tag");
    printf("───────────────────────────────────────────────────────────────────\n");

    Task t;
    int found = 0;
    while (fread(&t, sizeof(Task), 1, f)) {
        found = 1;
        const char *prio = t.priority == PRIO_HIGH ? RED "HIGH" RESET :
                           t.priority == PRIO_MED  ? YELLOW "MED " RESET : GREEN "LOW " RESET;
        const char *status = t.done ? GREEN "✔" RESET : RED "✗" RESET;
        printf("%-4d %-30s %-8s  %-5s %-12s %s\n",
               t.id, t.title, prio, status, t.due, t.tag);
    }
    fclose(f);
    if (!found) printf(YELLOW "No tasks found.\n" RESET);
}

void task_done(int id) {
    FILE *f = fopen(TASKS_FILE, "rb+");
    if (!f) { printf(RED "No tasks file.\n" RESET); return; }
    Task t;
    int found = 0;
    while (fread(&t, sizeof(Task), 1, f)) {
        if (t.id == id) {
            t.done = 1;
            fseek(f, -(long)sizeof(Task), SEEK_CUR);
            fwrite(&t, sizeof(Task), 1, f);
            found = 1;
            break;
        }
    }
    fclose(f);
    if (found) printf(GREEN "✔ Task #%d marked as done!\n" RESET, id);
    else printf(RED "Task #%d not found.\n" RESET, id);
}

void task_delete(int id) {
    FILE *f = fopen(TASKS_FILE, "rb");
    if (!f) { printf(RED "No tasks file.\n" RESET); return; }

    Task tasks[1024];
    int count = 0, found = 0;
    Task t;
    while (fread(&t, sizeof(Task), 1, f)) {
        if (t.id != id) tasks[count++] = t;
        else found = 1;
    }
    fclose(f);

    if (!found) { printf(RED "Task #%d not found.\n" RESET, id); return; }

    f = fopen(TASKS_FILE, "wb");
    for (int i = 0; i < count; i++) fwrite(&tasks[i], sizeof(Task), 1, f);
    fclose(f);
    printf(GREEN "Task #%d deleted.\n" RESET, id);
}

int task_count_pending(void) {
    FILE *f = fopen(TASKS_FILE, "rb");
    if (!f) return 0;
    int n = 0; Task t;
    while (fread(&t, sizeof(Task), 1, f)) if (!t.done) n++;
    fclose(f); return n;
}

int task_count_done(void) {
    FILE *f = fopen(TASKS_FILE, "rb");
    if (!f) return 0;
    int n = 0; Task t;
    while (fread(&t, sizeof(Task), 1, f)) if (t.done) n++;
    fclose(f); return n;
}