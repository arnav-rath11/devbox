#include "../include/notes.h"

static int next_note_id(void) {
    FILE *f = fopen(NOTES_FILE, "rb");
    if (!f) return 1;
    int max = 0; Note n;
    while (fread(&n, sizeof(Note), 1, f)) if (n.id > max) max = n.id;
    fclose(f); return max + 1;
}

void note_add(void) {
    ensure_data_dir();
    Note n = {0};
    n.id = next_note_id();

    printf(CYAN "Note Title: " RESET);
    fgets(n.title, MAX_TITLE, stdin);
    n.title[strcspn(n.title, "\n")] = 0;

    printf(CYAN "Body: " RESET);
    fgets(n.body, MAX_BODY, stdin);
    n.body[strcspn(n.body, "\n")] = 0;

    printf(CYAN "Category: " RESET);
    fgets(n.category, MAX_TAG, stdin);
    n.category[strcspn(n.category, "\n")] = 0;

    printf(CYAN "Tag: " RESET);
    fgets(n.tag, MAX_TAG, stdin);
    n.tag[strcspn(n.tag, "\n")] = 0;

    get_current_time(n.created, sizeof(n.created));

    FILE *f = fopen(NOTES_FILE, "ab");
    if (!f) { printf(RED "Error saving note.\n" RESET); return; }
    fwrite(&n, sizeof(Note), 1, f);
    fclose(f);
    printf(GREEN "✔ Note #%d saved!\n" RESET, n.id);
}

void note_list(void) {
    FILE *f = fopen(NOTES_FILE, "rb");
    if (!f) { printf(YELLOW "No notes found.\n" RESET); return; }

    printf(BOLD "\n%-4s %-30s %-15s %-10s %s\n" RESET,
           "ID", "Title", "Category", "Tag", "Created");
    printf("───────────────────────────────────────────────────────────────────\n");

    Note n; int found = 0;
    while (fread(&n, sizeof(Note), 1, f)) {
        printf("%-4d %-30s %-15s %-10s %s\n",
               n.id, n.title, n.category, n.tag, n.created);
        found = 1;
    }
    fclose(f);
    if (!found) printf(YELLOW "No notes found.\n" RESET);
}

void note_search(const char *query) {
    FILE *f = fopen(NOTES_FILE, "rb");
    if (!f) { printf(YELLOW "No notes found.\n" RESET); return; }
    Note n; int found = 0;
    printf(BOLD "\nSearch results for: " CYAN "%s\n\n" RESET, query);
    while (fread(&n, sizeof(Note), 1, f)) {
        if (strstr(n.title, query) || strstr(n.body, query) || strstr(n.tag, query)) {
            printf(GREEN "#%d" RESET " %s\n   %s\n   [%s] [%s] %s\n\n",
                   n.id, n.title, n.body, n.category, n.tag, n.created);
            found = 1;
        }
    }
    fclose(f);
    if (!found) printf(YELLOW "No matching notes.\n" RESET);
}

void note_delete(int id) {
    FILE *f = fopen(NOTES_FILE, "rb");
    if (!f) { printf(RED "No notes file.\n" RESET); return; }
    Note notes[1024]; int count = 0, found = 0; Note n;
    while (fread(&n, sizeof(Note), 1, f)) {
        if (n.id != id) notes[count++] = n;
        else found = 1;
    }
    fclose(f);
    if (!found) { printf(RED "Note #%d not found.\n" RESET, id); return; }
    f = fopen(NOTES_FILE, "wb");
    for (int i = 0; i < count; i++) fwrite(&notes[i], sizeof(Note), 1, f);
    fclose(f);
    printf(GREEN "Note #%d deleted.\n" RESET, id);
}

int note_count(void) {
    FILE *f = fopen(NOTES_FILE, "rb");
    if (!f) return 0;
    int n = 0; Note note;
    while (fread(&note, sizeof(Note), 1, f)) n++;
    fclose(f); return n;
}