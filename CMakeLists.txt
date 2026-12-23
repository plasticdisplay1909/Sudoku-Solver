CC      ?= gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -Wshadow -O2 -g -Iinclude

SRC   := $(filter-out src/interface/cli.c,$(wildcard src/*/*.c))
OBJ   := $(patsubst %.c,build/%.o,$(SRC))
TESTS := $(patsubst tests/unit/%.c,build/tests/%,$(wildcard tests/unit/*.c))

all: $(OBJ)

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/tests/%: tests/unit/%.c $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< $(OBJ) -o $@

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

clean:
	rm -rf build

.PHONY: all test clean