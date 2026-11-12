# Compile-check the reconstructed source with Retro68 (m68k-apple-macos-gcc).
# The objects are not linked: the goal is a source that compiles cleanly and
# whose data layouts match the binary (check/layout_check.c).
RETRO68 ?= $(HOME)/Retro68-build/toolchain
CC      := $(RETRO68)/bin/m68k-apple-macos-gcc
CFLAGS  := -O1 -fno-builtin -Wall -Wextra -Wno-unused-parameter -Iinclude
SRC     := $(wildcard src/*.c)
OBJ     := $(patsubst src/%.c,build/%.o,$(SRC))

check: build/layout_check.o $(OBJ)
	@echo "all $(words $(SRC)) source files compile; layouts match"

build/%.o: src/%.c include/*.h | build
	$(CC) $(CFLAGS) -c -o $@ $<

build/layout_check.o: check/layout_check.c include/*.h | build
	$(CC) $(CFLAGS) -c -o $@ $<

build:
	mkdir -p build

clean:
	rm -rf build

.PHONY: check clean
