#include "db.h"
#include "config.h"

#include <stdio.h>
#include <stdlib.h>

static int db_id_exists(const char *db_file, int id) {
    Record record;
    FILE *file = fopen(db_file, "rb");

    if (file == NULL) {
        return 0;
    }

    while (fread(&record, sizeof(Record), 1, file) == 1) {
        if (!record.is_deleted && record.id == id) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

int db_insert(const char *db_file, Record record) {
    FILE *file;

    if (!validate_record(&record)) {
        return INVALID_INPUT;
    }

    if (db_id_exists(db_file, record.id)) {
        return DUPLICATE_ID;
    }

    file = fopen(db_file, "ab");
    if (file == NULL) {
        return ERROR;
    }

    if (fwrite(&record, sizeof(Record), 1, file) != 1) {
        fclose(file);
        return ERROR;
    }

    fclose(file);
    return SUCCESS;
}

int db_select_all(const char *db_file) {
    Record record;
    int found = 0;
    FILE *file = fopen(db_file, "rb");

    if (file == NULL) {
        printf("Database is empty or does not exist.\n");
        return SUCCESS;
    }

    print_record_header();

    while (fread(&record, sizeof(Record), 1, file) == 1) {
        if (!record.is_deleted) {
            print_record(&record);
            found = 1;
        }
    }

    if (!found) {
        printf("No active records found.\n");
    }

    fclose(file);
    return SUCCESS;
}

int db_find_by_id(const char *db_file, int id, Record *result) {
    Record record;
    FILE *file = fopen(db_file, "rb");

    if (file == NULL || result == NULL) {
        return NOT_FOUND;
    }

    while (fread(&record, sizeof(Record), 1, file) == 1) {
        if (!record.is_deleted && record.id == id) {
            *result = record;
            fclose(file);
            return SUCCESS;
        }
    }

    fclose(file);
    return NOT_FOUND;
}

int db_update(const char *db_file, int id, Record updated_record) {
    Record record;
    FILE *file;

    if (!validate_record(&updated_record)) {
        return INVALID_INPUT;
    }

    updated_record.id = id;
    updated_record.is_deleted = 0;

    file = fopen(db_file, "rb+");
    if (file == NULL) {
        return NOT_FOUND;
    }

    while (fread(&record, sizeof(Record), 1, file) == 1) {
        if (!record.is_deleted && record.id == id) {
            if (fseek(file, -(long)sizeof(Record), SEEK_CUR) != 0) {
                fclose(file);
                return ERROR;
            }

            if (fwrite(&updated_record, sizeof(Record), 1, file) != 1) {
                fclose(file);
                return ERROR;
            }

            fclose(file);
            return SUCCESS;
        }
    }

    fclose(file);
    return NOT_FOUND;
}

int db_delete(const char *db_file, int id) {
    Record record;
    FILE *file = fopen(db_file, "rb+");

    if (file == NULL) {
        return NOT_FOUND;
    }

    while (fread(&record, sizeof(Record), 1, file) == 1) {
        if (!record.is_deleted && record.id == id) {
            record.is_deleted = 1;

            if (fseek(file, -(long)sizeof(Record), SEEK_CUR) != 0) {
                fclose(file);
                return ERROR;
            }

            if (fwrite(&record, sizeof(Record), 1, file) != 1) {
                fclose(file);
                return ERROR;
            }

            fclose(file);
            return SUCCESS;
        }
    }

    fclose(file);
    return NOT_FOUND;
}

int db_count(const char *db_file) {
    Record record;
    int count = 0;
    FILE *file = fopen(db_file, "rb");

    if (file == NULL) {
        printf("Active records: 0\n");
        return SUCCESS;
    }

    while (fread(&record, sizeof(Record), 1, file) == 1) {
        if (!record.is_deleted) {
            count++;
        }
    }

    fclose(file);
    printf("Active records: %d\n", count);
    return SUCCESS;
}

int db_compact(const char *db_file) {
    Record record;
    FILE *input = fopen(db_file, "rb");
    FILE *output;

    if (input == NULL) {
        return NOT_FOUND;
    }

    output = fopen(TEMP_DB_FILE, "wb");
    if (output == NULL) {
        fclose(input);
        return ERROR;
    }

    while (fread(&record, sizeof(Record), 1, input) == 1) {
        if (!record.is_deleted) {
            if (fwrite(&record, sizeof(Record), 1, output) != 1) {
                fclose(input);
                fclose(output);
                return ERROR;
            }
        }
    }

    fclose(input);
    fclose(output);

    if (remove(db_file) != 0) {
        return ERROR;
    }

    if (rename(TEMP_DB_FILE, db_file) != 0) {
        return ERROR;
    }

    return SUCCESS;
}

int db_export_csv(const char *db_file, const char *csv_file) {
    Record record;
    FILE *input = fopen(db_file, "rb");
    FILE *output;

    if (input == NULL) {
        return NOT_FOUND;
    }

    output = fopen(csv_file, "w");
    if (output == NULL) {
        fclose(input);
        return ERROR;
    }

    fprintf(output, "id,name,age,email\n");

    while (fread(&record, sizeof(Record), 1, input) == 1) {
        if (!record.is_deleted) {
            fprintf(output, "%d,%s,%d,%s\n",
                    record.id,
                    record.name,
                    record.age,
                    record.email);
        }
    }

    fclose(input);
    fclose(output);
    return SUCCESS;
}
