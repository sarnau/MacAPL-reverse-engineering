# Conventions for the reconstructed source

The goal is the C source a Leptonic programmer could have written in 1986 for Consulair Mac C 5.x, one file per CODE segment. Compiled, it should behave exactly like MacAPL 2.11, bugs included. It is a reconstruction for reading, not a decompiler dump.

## Faithfulness

- **Behaviour must match the binary, instruction by instruction.** That covers every test, every order of calls, every error code and every early return, including the missing ones (leaks, unchecked errors, values left locked).
- **Uninitialized locals stay uninitialized** when the binary reads a slot it never wrote. The Makefile turns those warnings off, so the source needs no `x = x` or pragmas.
- **Keep the bugs.** Never fix one. Mark each with a `/* BUG: … */` comment that says what goes wrong, in the words of `Extracted/MacAPL/ANALYSIS.md` where it has a row. A bug you notice that is not in ANALYSIS.md gets `/* BUG (new): … */` and an address.
- **Check against the asm when the decompile is unclear.** The decompile can be wrong about types, signedness, byte versus word versus long, or which stack slot is meant. `asm/CODE_n.s` lists each function's frame (A6 offsets) and its instructions.
- **Width and signedness matter.** Keep `(unsigned char)` truncations, `short` loop counters, sign extensions and unsigned compares when the binary has them (`bcs`/`bhi` are unsigned; `blt`/`bgt` are signed).
- **Name every function as `include/MacAPLProto.h` does, with the same parameters.** That is the Ghidra name, except where linking `consulair/` showed it can't be right: `SessionPutChar` (Consulair's library defines `PUTCHAR`), and `PrimDecode`, `PrimEncode`, `PrimDomino`, `PrimDyadicDeal` without Ghidra's `_NA`/`_Dead` suffixes. Give the function's address in a comment above it: `/* … ($2A0000) */`.

## Readability

- **Write ordinary structured C.** Use `for`/`while`/`switch`, early returns, and `goto` only where the binary's flow can't be written otherwise.
- **No decompiler artefacts.** No `frameMarker`, `savedA5`, `register_SP`, `CONCAT`, `uVar3`, `(int)&x[1].size + …` pointer arithmetic or `_Pack4` calls.
- **Use the struct fields and the macros.** `VShape(p)` / `VData(p)` (`include/MacAPLMacros.h`) for a value's shape and data, and `CurTask` for `gTasks[gCurTask]`.
- **Name locals by meaning.** The Ghidra names (`asm/CODE_n.s` frame list) are a good start.
- **Floating point is the Consulair `extended` type with normal operators.** The decompile's `_L2X`, `_X2L`, `_Pack4` (FOADD/FOSUB/FOMUL/FODIV/FOCMP …) sequences are the compiler's own code for `extended` arithmetic, conversions and compares. Write them as `x = (extended)n;`, `y = a / b;`, `if (a < b)`.
  - The opword gives the operation: `$0000` add, `$0002` sub, `$0004` mul, `$0006` div, `$0008` compare, `$000C` rem, `$000E` convert to extended, `$0010` convert from extended, `$0014` rint, `$0016` trunc. The high byte is the operand format: `$00` extended, `$08` double, `$10` single, `$20` 16-bit int, `$28` long, `$30` comp.
  - **Exception:** `ipower`'s 16-bit exponent bug and similar library-interface bugs stay visible as calls.
- **SANE library routines use Consulair's `sane.h` names** (declared in `include/Consulair.h`): `SqrtX`→`sqrt`, `LnX`→`log`, `RintX`→`rint`, `TruncX`→`tint`, `AbsX`→`fabs`, `XpwrY`→`power`, `XpwrI`→`ipower`, `RandomX`→`randomx`, `Dec2X`→`dec2num`, `SANE_X2Dec`→`num2dec`, `SinX`/`CosX`/`TanX`/`AtanX`→`sin`/`cos`/`tan`/`atan`, `ExpX`→`exp`, `ScalbX`→`scalb`, `LogbX`→`logb`, `CopySignX`→`copysign`, `RemX`→`remainder`, `InfX`→`inf`, `PiX`→`pi`.
- **Integer multiply and divide are plain `*`, `/` and `%`.** `LMULS`, `LMULU`, `LDIVS`, `LDIVU` and `LMOD*` are the compiler's runtime.
- **Toolbox calls use their Inside Macintosh names without the leading underscore** (`_NewHandle` → `NewHandle`), with Retro68's prototypes (`Multiverse.h`). Pascal strings stay Pascal strings (`Str255`, `unsigned char *`).
- **Library glue is not reconstructed.** The CODE 9 routines (`LNewGlue`, `SFGetFile`, `GetIndString`, `NumToString`, …) and the CODE 12 Print Manager calls are the compiler's library. Call the Toolbox routine directly (`LNew(...)`, `PrOpenDoc(...)`).
- **Callbacks the binary wraps in hand-made asm glue** (`…Glue` routines inside a segment, for dialog filters and control actions) are written as the C function. A comment says that glue sat between it and the Toolbox, and the glue itself is described rather than written.
- **Jump-table thunks** (`jt_…`, the `A5World` functions) and branch islands are not functions in the source. Callers call the target directly.
- **Comments** explain what a block does and why, briefly, in the style of `CODE42_reshape.c`. Don't comment the obvious. Do comment non-obvious flags, magic constants and dead code.

## Files

- **One file per segment:** `src/CODEnn_<area>.c` (e.g. `CODE18_math.c`), functions in address order. Two digits of segment number, `CODE01_…` to `CODE46_…`.
- **Every file includes only `"MacAPL.h"`.**
- **Functions** not in `MacAPLProto.h` are `static`, and so are file-local tables and data. Code constants (`kOneX_…` in Ghidra) become `static const` values or literals.
- **Shared headers in `include/` are generated or shared, so leave them alone.** If a prototype, a type or a global is wrong or missing, write it in `notes/CODEnn.md` (what, why, address) and work around it locally with a cast. Don't redefine it.
- **Each file must compile with no errors and no warnings:**
  ```
  m68k-apple-macos-gcc -std=gnu17 -c -O1 -fno-builtin -Wall -Wextra -Wno-unused-parameter \
      -Wno-uninitialized -Wno-maybe-uninitialized -Wno-main -Iinclude -o /dev/null src/CODEnn_x.c
  ```
  (`~/Retro68-build/toolchain/bin/`). `make check` builds them all.
