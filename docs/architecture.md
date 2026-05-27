# MiniDB-C Architecture

MiniDB-C is a lightweight file-based database engine written in C.

It stores fixed-size records inside a binary file and exposes database-like operations through a command-line interface.

## Record layout

Each record is represented by this C structure:

```c
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char email[MAX_EMAIL_LENGTH];
    int is_deleted;
} Record;
```

The database file is a sequence of `Record` objects written directly in binary format.

## Persistence

Records are stored in:

```text
data/database.db
```

The program uses low-level C file operations:

- `fopen`
- `fread`
- `fwrite`
- `fseek`
- `remove`
- `rename`

## Insert

Insert opens the database file in append-binary mode:

```c
fopen(db_file, "ab");
```

Before insertion, the database scans existing active records to ensure the ID is unique.

## Select

Select opens the file in read-binary mode and reads records one by one.

Deleted records are skipped.

## Find by ID

Find scans the database sequentially until it finds an active record with the requested ID.

This is an O(n) operation.

## Update

Update opens the database in read/write binary mode:

```c
fopen(db_file, "rb+");
```

When the target record is found, the file pointer has already moved past it.  
The program moves the pointer back by one record:

```c
fseek(file, -(long)sizeof(Record), SEEK_CUR);
```

Then it overwrites the record using `fwrite`.

## Delete

Delete is implemented as a soft delete.

Instead of removing the record physically, the program sets:

```c
record.is_deleted = 1;
```

This keeps the file structure simple and avoids shifting binary data.

## Compact

Compaction creates a temporary file and copies only active records into it.

Then it replaces the original database file.

Process:

1. Open original database.
2. Create temporary database.
3. Copy non-deleted records.
4. Remove original file.
5. Rename temporary file.

## Export

Export writes all active records to a CSV file.

Example:

```csv
id,name,age,email
1,Sara,23,sara@email.com
```

## Limitations

This project is intentionally simple.

Current limitations:

- No dynamic schema
- No SQL parser
- Sequential lookup only
- Fixed-size records
- No indexing yet
- No transactions
- No concurrent access control

## Possible improvements

Future improvements could include:

- Index file for faster lookup
- CSV import
- Query filters
- Transaction log
- File locking
- Variable-length records
