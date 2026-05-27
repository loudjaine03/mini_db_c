CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude
TARGET = minidb

SRC = src/main.c src/cli.c src/db.c src/record.c src/utils.c
OBJ = $(SRC:.c=.o)

.PHONY: all clean test run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	chmod +x tests/test_minidb.sh
	./tests/test_minidb.sh

clean:
	rm -f $(OBJ) $(TARGET)
	rm -f data/*.db data/*.tmp tests/output.csv
