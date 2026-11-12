#!/bin/sh
# Build CODE 47 and the "MacAPL Key" resource file.
#   build/code47.bin   the segment's code (offset 0 = the first byte after the CODE header)
#   MacAPL Key         the key file: resource fork with CODE 47 (macOS native fork)
#   MacAPL Key.rsrc    the same resource fork as a flat file
#   MacAPL Key.bin     the same as MacBinary II, for copying into an emulator
set -e
cd "$(dirname "$0")"
T=${RETRO68:-$HOME/Retro68-build/toolchain}/bin
mkdir -p build
CFLAGS="-std=gnu17 -Os -mcpu=68000 -mpcrel -ffixed-a5 -ffreestanding -fno-builtin \
 -fno-tree-loop-distribute-patterns -fno-asynchronous-unwind-tables -Wall -Wextra \
 -DMACAPL_LAYOUT_CHECK -DMACAPL_A5_GLOBALS -I../Reconstructed/include"
# the source is part of the reconstruction; MACAPL_A5_GLOBALS reaches MacAPL's globals through A5
$T/m68k-apple-macos-gcc $CFLAGS -c -o build/save.o ../Reconstructed/src/CODE47_save.c
$T/m68k-apple-macos-as -m68000 -o build/entry.o entry.s
# link twice, at different addresses: identical bytes prove the code is position independent
for base in 0 0x10000; do
  $T/m68k-apple-macos-ld.real -T code47.ld --defsym BASE=$base -o build/code47_$base.elf build/entry.o build/save.o
  $T/m68k-apple-macos-objcopy -O binary -j .text build/code47_$base.elf build/code47_$base.bin
done
cmp build/code47_0.bin build/code47_0x10000.bin || { echo "CODE 47 is not position independent"; exit 1; }
cp build/code47_0.bin build/code47.bin
python3 make_key.py build/code47.bin
