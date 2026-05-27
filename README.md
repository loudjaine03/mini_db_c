# MiniDB-C

MiniDB-C is a lightweight file-based database engine written in C.


## Features

- Binary file persistence
- Fixed-size records
- Insert records
- Select all records
- Find record by ID
- Update records
- Soft delete
- Count active records
- Compact database file
- Export active records to CSV
- Modular C codebase
- Makefile-based build
- Simple shell test script


## Usage

### Insert

```bash
./minidb insert 1 "Sara" 23 "sara@email.com"
```

### Select all records

```bash
./minidb select
```

### Find by ID

```bash
./minidb find 1
```

### Update

```bash
./minidb update 1 "Sara Bensalem" 24 "sara.bensalem@email.com"
```

### Delete

```bash
./minidb delete 1
```

### Count active records

```bash
./minidb count
```

### Compact database

```bash
./minidb compact
```

### Export to CSV

```bash
./minidb export users.csv
```

## Example Session

```bash
./minidb insert 1 "Name" 23 "name@email.com"
./minidb insert 2 "Name2" 25 "name2@email.com"
./minidb select
./minidb find 1
./minidb update 1 "Updated Name" 24 "updated@email.com"
./minidb delete 2
./minidb count
./minidb compact
./minidb export users.csv
```

## Run Tests

```bash
make test
```

## Clean Build Files

```bash
make clean
```


## Database Design

Each record has the following structure:

```c
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char email[MAX_EMAIL_LENGTH];
    int is_deleted;
} Record;
```

Records are stored sequentially in a binary file.

Deletion is implemented using a soft-delete flag.  
Compaction physically removes deleted records by creating a clean database file.
