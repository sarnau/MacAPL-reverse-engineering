# The reconstruction under Consulair Mac C

`src/` is checked with gcc: it compiles, and its records have the binary's layouts. That
says nothing about whether it is the *source* MacAPL was compiled from. This folder
checks that directly: the files here are compiled with **Consulair Mac C 5.02**, the
compiler MacAPL was built with, and the code must come out as MacAPL's bytes.

The compiler runs headless in [`Converted/tools/macemu/`](../../Converted/tools/macemu/):
a small 68000 Macintosh (Unicorn, with the Segment Loader, Memory, Resource and File
Managers, Toolbox stubs and SANE in Python) launches the compiler with the source file
as its Finder document and lets it write its `.Rel` object into a host folder.
`consulair.py` then decodes the object and compares it with MacAPL's CODE resource.
Bytes the linker fills in (A5 offsets of globals, jump-table calls, label displacements)
can't be compared one by one; instead they are checked for consistency, one value per
symbol across the whole segment.

```
python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE02.c 2
python3 Converted/tools/macemu/consulair.py compare Reconstructed/consulair/ValueCount.c 5 ECC FBE
```

| File | MacAPL's code | Result |
|---|---|---|
| `CODE02.c` | all of CODE 2 (4 functions, 862 bytes) | identical: 679 compiler bytes, 183 linker-filled and consistent |
| `ValueCount.c` | CODE 5 `$0ECC`–`$0FBE` | identical: 219 compiler bytes, 23 linker-filled and consistent |

The source here has the same behaviour as `src/`; what changes is how it is written.

## What Consulair needs to produce MacAPL's bytes

- **K&R C:** parameters declared after the parameter list; no `signed` (and `char` is
  signed); `int` is 32 bits. The Toolbox routines need no declarations: the compiler
  knows them, and compiles them to traps with Pascal arguments.
- **`register` variables.** Consulair keeps every variable in memory unless it is
  declared `register`; pointers then go to A4, A3, ..., longs to D6, D5, .... MacAPL's
  code shows which locals Leptonic declared so.
- **The statement shapes, not only their effect:**
  - `n *= x` and `n = n * x` compile differently (around the `LMULS` call, `move.l` in
    and out against `exg d6,d1` twice);
  - the operand order inside macros matters: `VData` is `(char *)p + 0x10 + (unsigned char)(p->rank << 2)`;
  - a `break` on the last case of a `switch` adds a jump; `break` and `return` compile
    differently (a jump to the end of the switch, or a branch to the one epilogue);
  - code shared between cases (labels, fall-through) shows where it sat in the source.
- **`pascal` functions** get a compiled entry that saves D3–D7/A2–A4 and pops their
  arguments: what the analysis had taken for hand-written glue at CODE 2 `$0000`.

## Cost, measured on this trial

ValueCount took about ten compile rounds, CODE 2 six; a round is one compile (about 15
seconds) and a look at the first difference. The remaining work is the other 44 segments
(about 320 functions). Not covered yet: linking with Consulair's own linker (which would
check the linker-filled bytes exactly and the segment layout), the CODE 1 runtime and the
library glue (which come from Consulair's libraries, not from MacAPL's source), and
confirming that 5.02 is the exact compiler version (the trial gives no sign of a
different one).
