# Simple cross-platform leaning Makefile (works best with mingw32/mingw64 or clang on Windows)

CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -O2
INCLUDES = -Iinclude
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
BIN = scavenger

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJ) $(BIN)

.PHONY: all clean run
