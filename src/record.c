#include "record.h"
#include "utils.h"

#include <stdio.h>
#include <string.h>

Record create_record(int id, const char *name, int age, const char *email) {
    Record record;

    record.id = id;
    safe_copy(record.name, name, MAX_NAME_LENGTH);
    record.age = age;
    safe_copy(record.email, email, MAX_EMAIL_LENGTH);
    record.is_deleted = 0;

    return record;
}

int validate_record(const Record *record) {
    if (record == NULL) {
        return 0;
    }

    if (record->id <= 0) {
        return 0;
    }

    if (record->age < 0 || record->age > 150) {
        return 0;
    }

    if (strlen(record->name) == 0 || strlen(record->email) == 0) {
        return 0;
    }

    return 1;
}

void print_record_header(void) {
    printf("%-6s %-25s %-6s %-35s\n", "ID", "Name", "Age", "Email");
    printf("----------------------------------------------------------------------\n");
}

void print_record(const Record *record) {
    if (record == NULL || record->is_deleted) {
        return;
    }

    printf("%-6d %-25s %-6d %-35s\n",
           record->id,
           record->name,
           record->age,
           record->email);
}
