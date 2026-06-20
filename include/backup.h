#ifndef BACKUP_H
#define BACKUP_H
void backup_data(void);
void restore_data(const char *path);
void export_data(const char *type);
#endif