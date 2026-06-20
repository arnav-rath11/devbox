#ifndef LOCK_H
#define LOCK_H
void lock_file(const char *path);
void unlock_file(const char *path);
int  count_locked_files(void);
#endif