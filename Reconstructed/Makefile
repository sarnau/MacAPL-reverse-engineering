# Compile-check the reconstructed source with Retro68 (m68k-apple-macos-gcc).
# The objects are not linked: the goal is a source that compiles cleanly and
# whose data layouts match the binary (check/layout_check.c).
#
# make key       builds the new CODE 47 (src/CODE47_save.c) into "MacAPL Key"
# make test-key  runs it against MacAPL's own loader on an emulated 68000
RETRO68 ?= $(HOME)/Retro68-build/toolchain
CC      := $(RETRO68)/bin/m68k-apple-macos-gcc
AS      := $(RETRO68)/bin/m68k-apple-macos-as
LD      := $(RETRO68)/bin/m68k-apple-macos-ld.real
OBJCOPY := $(RETRO68)/bin/m68k-apple-macos-objcopy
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

# ---- CODE 47 and the "MacAPL Key" file
# CODE 47 is built on its own: 68000, position independent (-mpcrel), A5 kept out of the
# register allocator, no static data. MACAPL_A5_GLOBALS reaches MacAPL's globals at their
# A5 offsets; MACAPL_LAYOUT_CHECK gives the records the binary's layout.
KEYFLAGS := -std=gnu17 -Os -mcpu=68000 -mpcrel -ffixed-a5 -ffreestanding -fno-builtin \
            -fno-tree-loop-distribute-patterns -fno-asynchronous-unwind-tables -Wall -Wextra \
            -DMACAPL_LAYOUT_CHECK -DMACAPL_A5_GLOBALS -Iinclude

key: build/code47.bin
	python3 tools/make_key.py build/code47.bin .

test-key: key
	python3 check/test_code47.py

build/key/save.o: src/CODE47_save.c include/*.h | build/key
	$(CC) $(KEYFLAGS) -c -o $@ $<

build/key/entry.o: src/CODE47_entry.s | build/key
	$(AS) -m68000 -o $@ $<

# linked twice, at different addresses: identical bytes prove the code is position independent
build/code47.bin: build/key/entry.o build/key/save.o tools/code47.ld
	for base in 0 0x10000; do \
	  $(LD) -T tools/code47.ld --defsym BASE=$$base -o build/key/code47_$$base.elf build/key/entry.o build/key/save.o && \
	  $(OBJCOPY) -O binary -j .text build/key/code47_$$base.elf build/key/code47_$$base.bin || exit 1; \
	done
	cmp build/key/code47_0.bin build/key/code47_0x10000.bin || { echo "CODE 47 is not position independent"; exit 1; }
	cp build/key/code47_0.bin $@

# only gcc's own outputs: build/ also holds the Consulair work folders (consulair/)
clean:
	rm -rf build/*.o build/key build/code47.bin

.PHONY: check clean key test-key

build/key:
	mkdir -p build/key
