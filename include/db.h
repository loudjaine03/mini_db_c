#ifndef DB_H
#define DB_H

#include "record.h"

int db_insert(const char *db_file, Record record);
int db_select_all(const char *db_file);
int db_find_by_id(const char *db_file, int id, Record *result);
int db_update(const char *db_file, int id, Record updated_record);
int db_delete(const char *db_file, int id);
int db_count(const char *db_file);
int db_compact(const char *db_file);
int db_export_csv(const char *db_file, const char *csv_file);

#endif
