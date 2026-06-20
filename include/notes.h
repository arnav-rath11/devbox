#ifndef NOTES_H
#define NOTES_H
#include "common.h"
void note_add(void);
void note_list(void);
void note_search(const char *query);
void note_delete(int id);
int  note_count(void);
#endif