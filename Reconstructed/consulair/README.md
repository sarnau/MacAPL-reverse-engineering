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
python3 Converted/tools/macemu/consulair.py compare-range Reconstructed/consulair/CODE01.c 1 A04
```

| File | MacAPL's code | Compiles | Result |
|---|---|---|---|
| `CODE02.c` | CODE 2, menus (4 functions, 862 bytes) | 6 | identical; 85 linker fields consistent |
| `CODE03.c` | CODE 3, window updates (1480 bytes) | 5 | identical; 80 fields consistent |
| `CODE10.c` | CODE 10, start-up (976 bytes) | 5 | identical; 89 fields consistent |
| `CODE15.c` | CODE 15, line input (272 bytes) | 3 | identical; 15 fields consistent |
| `CODE30.c` | CODE 30, divide, with SANE arithmetic (1440 bytes) | 9 | identical; 58 fields consistent |
| `CODE06.c` | CODE 6, closing windows and workspaces (1868 bytes) | 11 | identical; 144 fields consistent |
| `CODE11.c` | CODE 11, file commands, page setup, quit (1274 bytes) | 6 | identical; 66 fields consistent |
| `CODE24.c` | CODE 24, the APL Reference window (1520 bytes) | 6 | identical; 91 fields consistent |
| `CODE37.c` | CODE 37, grade up and down (1728 bytes) | 6 | identical; 56 fields consistent |
| `CODE46.c` | CODE 46, the network names (1366 bytes) | 8 | identical; 57 fields consistent |
| `CODE13.c` | CODE 13, the Edit menu and the clipboard window (2008 bytes) | 5 | identical; 149 fields consistent |
| `CODE34.c` | CODE 34, `≥` (2082 bytes) | 7 | identical; 77 fields consistent |
| `CODE35.c` | CODE 35, `>` (2080 bytes) | 7 | identical; 77 fields consistent |
| `CODE38.c` | CODE 38, `∊` (2096 bytes) | 5 | identical; 86 fields consistent |
| `CODE41.c` | CODE 41, dyadic `⍳` (2108 bytes) | 10 | identical; 85 fields consistent |
| `CODE27.c` | CODE 27, `+` (2316 bytes) | 2 | identical; 87 fields consistent |
| `CODE31.c` | CODE 31, `×` (2298 bytes) | 8 | identical; 90 fields consistent |
| `CODE32.c` | CODE 32, `-` (2326 bytes) | 2 | identical; 87 fields consistent |
| `CODE36.c` | CODE 36, `<` (2074 bytes) | 10 | identical; 77 fields consistent |
| `CODE42.c` | CODE 42, `⍴` (1336 bytes) | 9 | identical; 68 fields consistent |
| `CODE26.c` | CODE 26, inner and outer product (2276 bytes) | 6 | identical; 95 fields consistent |
| `CODE39.c` | CODE 39, compress and expand (2312 bytes) | 13 | identical; 101 fields consistent |
| `CODE25.c` | CODE 25, reduce and scan (3294 bytes) | 7 | identical; 157 fields consistent |
| `CODE28.c` | CODE 28, take and drop (3150 bytes) | 15 | identical; 154 fields consistent |
| `CODE40.c` | CODE 40, catenate (4194 bytes) | 8 | identical; 163 fields consistent |
| `CODE08.c` | CODE 8, scalar dispatch and CallSystemName (3904 bytes) | 9 | identical; 371 fields consistent |
| `CODE23.c` | CODE 23, the quad-variable hooks (46 functions, 4692 bytes) | 11 | identical; 235 fields consistent |
| `CODE44.c` | CODE 44, the workspace loader (3700 bytes) | 8 | identical; 207 fields consistent |
| `CODE29.c` | CODE 29, the circle functions (5096 bytes) | 4 | identical; 189 fields consistent |
| `CODE33.c` | CODE 33, `=` and `≠` (4698 bytes) | 5 | identical; 174 fields consistent |
| `CODE07.c` | CODE 7, printing (3594 bytes) | 13 | identical; 257 fields consistent |
| `CODE19.c` | CODE 19, the monadic scalar functions (7598 bytes) | 5 | identical; 282 fields consistent |
| `CODE43.c` | CODE 43, a new workspace's 48 system names (6648 bytes) | 4 | identical; 391 fields consistent |
| `CODE17.c` | CODE 17, structural primitives (6780 bytes) | 13 | identical; 360 fields consistent |
| `CODE45.c` | CODE 45, value display and number formatting (5748 bytes) | 12 | identical; 350 fields consistent |
| `CODE20.c` | CODE 20, the boolean kernels, `≤`, `~` (15296 bytes) | 5 | identical; 795 fields consistent |
| `CODE21.c` | CODE 21, indexing, assignment, branch (7440 bytes) | 13 | identical; 394 fields consistent |
| `CODE14.c` | CODE 14, the object dialogs and editor windows (7756 bytes) | 12 | identical; 440 fields consistent |
| `CODE18.c` | CODE 18, the dyadic math kernels (14770 bytes) | 4 | identical; 679 fields consistent |
| `CODE04.c` | CODE 4, menu commands, error reports, zoom (6960 bytes) | 12 | identical; 582 fields consistent |
| `CODE22.c` | CODE 22, the system functions and the function compiler (9870 bytes) | 5 | identical; 495 fields consistent |
| `CODE05.c` | CODE 5, values and stacks (28 functions, 8476 bytes; includes `ValueCount.c`) | 12 | identical; 391 fields consistent |
| `CODE16.c` | CODE 16, conversions and the tokenizer (9004 bytes) | 8 | identical; 376 fields consistent |
| `CODE01.c` | CODE 1 from `$0A04` (after the runtime library): main, the interpreter step, events, scrolling (11416 bytes) | 10 | identical; 1536 fields consistent |
| `CODE47.c` | CODE 47, a new workspace saver (MacAPL's file has no CODE 47); entries at $0000 and $0010 as MacAPL's jump table has them | — | writes the same files as `src/CODE47_save.c`; in the app built with `BUILTIN_SAVER` (`link/README.md`) it saves workspaces the original MacAPL opens (no original to compare) |
| `ValueCount.c` | CODE 5 `$0ECC`–`$0FBE` (242 bytes) | ~10 | identical; 8 fields consistent |

Each file's header lists what its exact form showed about the original source.

The declarations come from shared headers in [`include/`](include/README.md): `MacAPL.h`
(Consulair's own Toolbox headers, with the corrections MacAPL's code needs, and MacAPL's
records), `Globals.h` and `Protos.h`. Every file includes `MacAPL.h` and nothing else;
the globals are defined once, in A5 order, in `Globals.c` (generated by
`link/make_globals.py`).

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
- **Inline assembly:** `#asm` … `#endasm` blocks sit inside functions; the dialog-filter
  "glue" at CODE 7 `$0CCC` is one, placed after `return err;` and reached through its label.
- **`pascal` functions** get a compiled entry that saves D3–D7/A2–A4 and pops their
  arguments: what the analysis had taken for hand-written glue at CODE 2 `$0000`.
- **`register` parameters** stay in the registers they arrive in (a pointer is moved to A4,
  A3, …); with every parameter a register one, the entry is just `move.l a6,-4(a6)`. That is
  what `src/` had taken for hand-optimised entry code in `GetBit`, `SetBit`, `ElementPtr`.
- **Calls:** a C function's arguments go in D0, D1, … (so "D1 never loaded" in a call is a
  missing argument); its entry saves them with `movem` into the frame. Each frame reserves a
  fixed area below A6 (the A5 slot and 40 bytes) before the memory locals, which follow in
  declaration order: the frame tells how many locals there were and their order.
- **Toolbox names are the 1985 ones:** `GetCtlValue`, `SetCtlMax`, `SetItem`, `AddResMenu`.
  With a later name (`GetControlValue`) the compiler makes an ordinary C call instead of a
  trap. Toolbox results are cast to their type (`(Handle)NewHandle(...)`), or the compiler
  stops on an "Incompatible Pointer Assignment"; a `StringHandle` is dereferenced as
  `*(Ptr *)h` to pass the string.
- **A function with an `extended` parameter** takes all its arguments on the stack and saves
  only A6 (no `movem` of D0–D6); the SANE library routines (`fabs`, `atan`, `sqrt`, ...) are
  called that way, an `extended` result coming back through a pushed address.
- **`extended`** is built in (the 10-byte SANE type). A long becomes extended through the
  runtime routine `_L2X`; `/` on extended values is an `_FP68K` FODIV trap on a temporary.
  Casts change the order operands are evaluated in.
- **Pointers:** much of the code works on `char *` with the scaling written out
  (`p + i * 10`); typed pointer arithmetic compiles differently.
- **Data:** string literals go after the segment's code, reached by `lea d16(pc)`; `static`
  data goes into the globals. A struct assignment between globals is `move.l d16(a5),d16(a5)`.
- **Bit fields** exist and are laid out from the most significant bit: `gPrintFlags`, and
  the value and task flags (`vfTemporary`, `TF_MODIFIED`), which compile to `btst`/`bset`.
  A flag flips as `flag = flag ? 0 : 1`.
- **Results are tested in a second statement:** `err = f(); if (err) return err;`. Folding
  the assignment into the condition tests D0 instead of reloading the variable.
- **More of the "Toolbox" is library glue**, called like C functions with arguments in D0,
  D1, …: the File Manager calls (Consulair's `PBDefs.h` macros around `pbCall`), the List
  Manager, the Print Manager, Standard File (`SFGetFile` takes `&where`), `IUDateString`,
  `GetIndString`, `NumToString`, `TEToScrap`. Spellings decide trap or call:
  `DisposeDialog` and `ChangedResData` are traps, `DisposDialog` and `ChangedResource` aren't.
- **Shifts and halving:** `>>` on a long compiles to `lsr`; MacAPL's `asr` comes from `n / 2`.
- **Conditions:** `a != x && a != y` and `!(a == x || a == y)` compile differently, and so do
  one `&&` chain and two nested `if`s. Comparisons are written left operand first: the
  compiler loads the left pointer before the right one and chooses which operand to widen
  (to `extended` through `_L2X`/`_C2X`, into its own temporary in the fixed frame area).
- **Labels are file-scoped:** a second `done:` anywhere in the file is a compile error
  ("Label used more than once"); later functions use other names (`out:`, `cleanup:`).
  A `goto` to a label in another function compiles without a word: CODE 17's jump into
  `PrimDyadicRotate`'s exit, which runs on the wrong frame, is such a `goto`.
- **Branches:** a forward `goto` compiles to `jmp`, a backward one to `bra`; an `&&` whose last
  term is `!=` is a chain of branches, one ending in `==` or a relation is computed into D0.b.
- **0/1 values:** a bare comparison used as a value compiles to `seq`/`neg`; MacAPL's
  branch-and-move form comes from `cond ? 1 : 0`.
- **Library code inside a segment:** CODE 45 `$00C2` is Consulair's `strncpy` (`StdStr.Asm`)
  and `$00B4` a FOB2D glue, both written as `#asm`.
- **Chained assignments** are common (`total *= s->dim[i] = ...`, `a = b = c = f()`) and
  compile differently from separate statements (the stored address is reused).
- **Signedness shows:** a counter that is `unsigned` multiplies through `LMULU`, a signed one
  through `LMULS`; `ones += *mask++` sign-extends into a signed long only. Read it off the
  runtime call and the `ext`/`and` before deciding a type.
- **A register variable that is never used** still costs: Consulair saves and restores
  its register around every call and stack trap (`move.l a4,-(sp)` / `movea.l (sp)+,a4`).
  A call through a register function pointer pushes the register and calls the pushed copy,
  which in a disassembly looks like a jump through an uninitialised local below the frame.
- **Returns:** many functions return nothing (`return;`, or fall off the end) where `src/`
  returns a value; the callers don't use it.
- **Variables:** Leptonic reused one variable for several jobs, declared locals inside
  blocks, and left some declared but unused (holes in the frame, kept as unused locals).
  Identical string literals are stored once.

## Cost, measured on this trial

A round is one compile (about 15 seconds) and a look at the first difference: 3 to 10
rounds per segment so far, with the segments done in parallel by agents, each with its own
work folder (`CONSULAIR_WORK`). Every segment of MacAPL's own code is done.

**Linked:** [`link/`](link/README.md) links all of it with Consulair's own linker, together
with `Globals.c` (every A5 global, in A5 order), CODE 9's glue and CODE 12's PrLink
([`lib/`](lib/README.md)) and the Standard Library runtime. CODE 255 and CODE 0's header
come out byte-identical, and so does every other CODE resource once the function names
are fitted to the linker's hash (`include/LinkNames.h`; Leptonic's own names are lost).
Linking also checks which label each jump takes; that showed three jumps in CODE 4 and
one in CODE 16, and `compare-segment` now checks label positions too. Not covered yet:
Leptonic's own names (only the bucket window each one hashed into is known) and confirming
that 5.02 is the exact compiler version (nothing points to a different one).
