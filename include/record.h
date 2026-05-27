#ifndef RECORD_H
#define RECORD_H

#include "config.h"

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char email[MAX_EMAIL_LENGTH];
    int is_deleted;
} Record;

Record create_record(int id, const char *name, int age, const char *email);
int validate_record(const Record *record);
void print_record(const Record *record);
void print_record_header(void);

#endif
