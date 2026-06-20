#ifndef TASKS_H
#define TASKS_H
#include "common.h"
void task_add(void);
void task_list(void);
void task_done(int id);
void task_delete(int id);
int  task_count_pending(void);
int  task_count_done(void);
#endif