#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

int parse_int(const char *str, int *out);
void safe_copy(char *dest, const char *src, size_t dest_size);
int file_exists(const char *filename);

#endif
