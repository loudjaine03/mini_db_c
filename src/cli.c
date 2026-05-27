#include "cli.h"
#include "config.h"
#include "db.h"
#include "record.h"
#include "utils.h"

#include <stdio.h>
#include <string.h>

static void print_result_message(int result, const char *success_message) {
    switch (result) {
        case SUCCESS:
            printf("%s\n", success_message);
            break;
        case NOT_FOUND:
            printf("Error: record or database not found.\n");
            break;
        case DUPLICATE_ID:
            printf("Error: a record with this ID already exists.\n");
            break;
        case INVALID_INPUT:
            printf("Error: invalid input.\n");
            break;
        default:
            printf("Error: operation failed.\n");
            break;
    }
}

void print_usage(void) {
    printf("MiniDB-C - File-based database engine\n\n");
    printf("Usage:\n");
    printf("  ./minidb insert <id> <name> <age> <email>\n");
    printf("  ./minidb select\n");
    printf("  ./minidb find <id>\n");
    printf("  ./minidb update <id> <name> <age> <email>\n");
    printf("  ./minidb delete <id>\n");
    printf("  ./minidb count\n");
    printf("  ./minidb compact\n");
    printf("  ./minidb export <csv_file>\n");
    printf("  ./minidb help\n\n");
    printf("Examples:\n");
    printf("  ./minidb insert 1 \"Sara\" 23 \"sara@email.com\"\n");
    printf("  ./minidb select\n");
    printf("  ./minidb find 1\n");
}

int handle_command(int argc, char *argv[]) {
    const char *command;

    if (argc < 2) {
        print_usage();
        return ERROR;
    }

    command = argv[1];

    if (strcmp(command, "help") == 0) {
        print_usage();
        return SUCCESS;
    }

    if (strcmp(command, "insert") == 0) {
        int id;
        int age;
        Record record;
        int result;

        if (argc != 6) {
            print_usage();
            return INVALID_INPUT;
        }

        if (!parse_int(argv[2], &id) || !parse_int(argv[4], &age)) {
            printf("Error: id and age must be valid integers.\n");
            return INVALID_INPUT;
        }

        record = create_record(id, argv[3], age, argv[5]);
        result = db_insert(DB_FILE, record);
        print_result_message(result, "Record inserted successfully.");
        return result;
    }

    if (strcmp(command, "select") == 0) {
        if (argc != 2) {
            print_usage();
            return INVALID_INPUT;
        }

        return db_select_all(DB_FILE);
    }

    if (strcmp(command, "find") == 0) {
        int id;
        Record record;
        int result;

        if (argc != 3) {
            print_usage();
            return INVALID_INPUT;
        }

        if (!parse_int(argv[2], &id)) {
            printf("Error: id must be a valid integer.\n");
            return INVALID_INPUT;
        }

        result = db_find_by_id(DB_FILE, id, &record);
        if (result == SUCCESS) {
            printf("Record found:\n");
            print_record_header();
            print_record(&record);
        } else {
            print_result_message(result, "");
        }

        return result;
    }

    if (strcmp(command, "update") == 0) {
        int id;
        int age;
        Record record;
        int result;

        if (argc != 6) {
            print_usage();
            return INVALID_INPUT;
        }

        if (!parse_int(argv[2], &id) || !parse_int(argv[4], &age)) {
            printf("Error: id and age must be valid integers.\n");
            return INVALID_INPUT;
        }

        record = create_record(id, argv[3], age, argv[5]);
        result = db_update(DB_FILE, id, record);
        print_result_message(result, "Record updated successfully.");
        return result;
    }

    if (strcmp(command, "delete") == 0) {
        int id;
        int result;

        if (argc != 3) {
            print_usage();
            return INVALID_INPUT;
        }

        if (!parse_int(argv[2], &id)) {
            printf("Error: id must be a valid integer.\n");
            return INVALID_INPUT;
        }

        result = db_delete(DB_FILE, id);
        print_result_message(result, "Record deleted successfully.");
        return result;
    }

    if (strcmp(command, "count") == 0) {
        if (argc != 2) {
            print_usage();
            return INVALID_INPUT;
        }

        return db_count(DB_FILE);
    }

    if (strcmp(command, "compact") == 0) {
        int result;

        if (argc != 2) {
            print_usage();
            return INVALID_INPUT;
        }

        result = db_compact(DB_FILE);
        print_result_message(result, "Database compacted successfully.");
        return result;
    }

    if (strcmp(command, "export") == 0) {
        int result;

        if (argc != 3) {
            print_usage();
            return INVALID_INPUT;
        }

        result = db_export_csv(DB_FILE, argv[2]);
        print_result_message(result, "Database exported successfully.");
        return result;
    }

    printf("Error: unknown command '%s'.\n\n", command);
    print_usage();
    return INVALID_INPUT;
}
