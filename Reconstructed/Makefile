# Compile-check the reconstructed source with Retro68 (m68k-apple-macos-gcc).
# The objects are not linked: the goal is a source that compiles cleanly and
# whose data layouts match the binary (check/layout_check.c).
RETRO68 ?= $(HOME)/Retro68-build/toolchain
CC      := $(RETRO68)/bin/m68k-apple-macos-gcc
# gnu17: the source is pre-ANSI in spirit, and two calls are deliberately unprototyped (C23
# would forbid them). The source keeps the binary's uninitialized locals (they are bugs or don't matter, as in
# the original) and Consulair's void main, so those three warnings are off.
CFLAGS  := -std=gnu17 -O1 -fno-builtin -Wall -Wextra -Wno-unused-parameter -Wno-uninitialized \
           -Wno-maybe-uninitialized -Wno-main -Iinclude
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
