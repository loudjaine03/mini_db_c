#include "utils.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int parse_int(const char *str, int *out) {
    char *endptr = NULL;
    long value;

    if (str == NULL || out == NULL) {
        return 0;
    }

    errno = 0;
    value = strtol(str, &endptr, 10);

    if (errno != 0 || endptr == str || *endptr != '\0') {
        return 0;
    }

    if (value < INT_MIN || value > INT_MAX) {
        return 0;
    }

    *out = (int)value;
    return 1;
}

void safe_copy(char *dest, const char *src, size_t dest_size) {
    if (dest == NULL || src == NULL || dest_size == 0) {
        return;
    }

    strncpy(dest, src, dest_size - 1);
    dest[dest_size - 1] = '\0';
}

int file_exists(const char *filename) {
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        return 0;
    }

    fclose(file);
    return 1;
}
