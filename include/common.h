#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ── Color codes ── */
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

/* ── Data paths ── */
#define DATA_DIR      "data/"
#define TASKS_FILE    "data/tasks.dat"
#define NOTES_FILE    "data/notes.dat"
#define FOCUS_FILE    "data/focus.dat"
#define SETTINGS_FILE "data/settings.dat"
#define USAGE_FILE    "data/usage.dat"

/* ── Limits ── */
#define MAX_TITLE    256
#define MAX_BODY     2048
#define MAX_TAG      64
#define MAX_PASS     128

/* ── Priority ── */
#define PRIO_LOW    1
#define PRIO_MED    2
#define PRIO_HIGH   3

typedef struct {
    int  id;
    char title[MAX_TITLE];
    char body[MAX_BODY];
    char tag[MAX_TAG];
    int  priority;
    char due[32];
    int  done;
    char created[32];
} Task;

typedef struct {
    int  id;
    char title[MAX_TITLE];
    char body[MAX_BODY];
    char category[MAX_TAG];
    char tag[MAX_TAG];
    char created[32];
} Note;

typedef struct {
    int   total_sessions;
    float total_hours;
    char  last_date[32];
    int   daily_sessions;
} FocusStats;

void print_banner(void);
void get_current_time(char *buf, size_t sz);
void ensure_data_dir(void);
void log_command(const char *cmd);

#endif 