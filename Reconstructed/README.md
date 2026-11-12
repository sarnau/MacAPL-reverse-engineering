# MacAPL 2.11, reconstructed C source

This is C source for MacAPL 2.11, rebuilt from the 68000 binary by way of the Ghidra project. It covers every function Leptonic wrote, one file per CODE segment. It is meant to be read: the code follows the binary instruction for instruction, bugs included, but is written as ordinary C, the way it could have been written for Consulair Mac C 5.x in 1986.

It is not the original source, which is lost. Names, local variables, comments and the split into files are the reconstruction's. Where the binary's behaviour is wrong, the code says so in a `/* BUG: … */` comment that matches [`Extracted/MacAPL/ANALYSIS.md`](../Extracted/MacAPL/ANALYSIS.md).

## In numbers

- **322 functions** in 44 segment files, about 20,000 lines. That is every function MacAPL's own code has: CODE 1 from `$10A04`, CODE 2–8, 10, 11 and 13–46.
- **The list definition procedure** `LDEF` 0 in `src/LDEF0_textlist.c`. It draws one line of text per cell for the object lists. It is a separate code resource with the Pascal calling convention, almost certainly Apple's standard text LDEF, and its compiled code takes its arguments at the same offsets as the original.
- **A new CODE 47** in `src/CODE47_save.c`: File ▸ Save and Save As…. The release doesn't have the segment (a registered copy got it in the "MacAPL Key" file), so this one was written for the project; it isn't reconstructed from anything. `make key` builds it into a "MacAPL Key" file, and `make test-key` tests it against MacAPL's own loader; see [`notes/CODE47.md`](notes/CODE47.md).
- **The List Manager** `PACK` 0 in `src/PACK0_listmgr.c`. MacAPL carries it for Macs with the 64K ROM. It is hand-written Apple assembly with a 26-entry selector dispatch, written here as 26 `pascal` routines (`Pack0_LNew` …) and their internal helpers. The bugs it contains (for example `LLastClick` leaves the package locked) are marked, and `notes/PACK0.md` lists the places that depend on register contents left over from ROM traps.
- **About 400 `BUG` comments.** They cover every bug in ANALYSIS.md that falls in a reconstructed function, plus 62 new ones the reconstruction found. The new ones are in ANALYSIS.md too, marked *reconstruction*.
- **77 globals** with their initial values, and **171 checked struct offsets**.

## How it was made, and how far to trust it

Each segment was rewritten from the typed Ghidra decompile and checked against the disassembly function by function. Where the two disagreed, the asm won: on signedness, widths, which stack slot is meant, and code paths the decompile dropped. Floating point is written as Consulair's native `extended` arithmetic, so the compiler's `_L2X`/`Pack4` sequences become ordinary expressions. A few places the binary's behaviour can't be written in C, and they keep the binary's behaviour with a comment:
- a jump into another function's exit code;
- a register variable that is read but never set;
- uninitialized locals, kept uninitialized (the Makefile turns those warnings off).

What has not been done:
- **The objects haven't been linked or run.** `make check` proves the source is well-formed C and the layouts match, nothing more.
- **The exact source form is in [`consulair/`](consulair/README.md), not in `src/`.** That folder runs the original compiler and linker headless and compares their output with MacAPL's bytes. Every segment of MacAPL's own code (CODE 1 from `$10A04`, CODE 2–8, 10, 11 and 13–46) compiles identical. Linked with Consulair's linker, together with the library glue and `Globals.c`, every CODE resource of MacAPL comes out byte-identical. The link names are fitted to the linker's hash, since Leptonic's own names are lost. `src/` has the same behaviour, written in a more readable form; see [`src/` and `consulair/`](#src-and-consulair) below.
- **The bugs the reconstruction found have all been traced a second time** in the asm alone (their status in ANALYSIS.md says so). One claim was refuted and replaced, and eleven were narrowed or extended.

The reconstruction also showed that the original was written **without prototypes**. Two bugs only happen that way:
- `ObjToPackedBool` calls `SetBit` with an `extended` argument. Consulair then passes all the arguments on the stack while `SetBit` takes them in registers, so the bits land in low memory.
- `CopyScalarConvert` calls `SetBit` with the bit index left out.

The reconstruction uses ANSI prototypes so that it can be checked, but it writes these two calls the way the original must have, through an unprototyped `void (*)()` cast. That is why it is compiled as `gnu17`: C23 has no unprototyped calls.

## `src/` and `consulair/`

The two folders hold the same program. `consulair/` is the exact form: K&R C that Consulair Mac C 5.02 compiles to MacAPL's bytes and its linker links into MacAPL. Where the two disagree on a name, a type, a result or an argument, `consulair/` is right, because a wrong choice there changes the bytes or breaks the link. `src/` is the readable form, checked with gcc. It keeps ANSI prototypes, enums, the `VShape`/`VData` macros and structured control flow, and it doesn't copy the statement shapes Consulair needs: operand order, `goto` loops, reused variables, unused frame slots. It also names some constants that are string literals in the original (`static` arrays here), and some of its locals (`leftX`, `tmpX`, `acc`, ...) are only the compiler's temporaries there.

`src/`, `include/` and `tools/gen/` were synced with `consulair/` on these points:
- **Names.** `PutChar` is `SessionPutChar`: Consulair's Standard Library defines `PUTCHAR`, so the linker refuses a second one (Leptonic's name is unknown). CODE 17's stubs are `PrimDecode`, `PrimEncode`, `PrimDomino` and `PrimDyadicDeal`, the names CODE 8 calls them by. The CODE 9 Print glue is `C_PrOpenDoc` etc. in `tools/gen/` (the only names whose hash fits MacAPL's jump table; `src/` calls the Print Manager directly, so it isn't affected). SANE's `TruncX` is `tint`, as in Consulair's library, which has no `trunc`.
- **Result types.** `ReturnZero` returns a long (an `int`). `GetInputChar` returns the queued char sign-extended to a long. `PrintEnd`, `PrintStartPage`, `PrintEndPage`, `PrintNewLine`, `PrintChar`, `PrintBuffer` and the four ModalDialog filters return long, not short. `FormatDateTime` returns long (0). `CmdEditObject`, `CmdCopyObjects` and `ObjectListCommand` stay `void`, with a comment: in the original they are long functions whose early exits leave D0 undefined, and no caller reads the result. `PutChars` has no result type in the original and leaves D0 at 0.
- **Parameters.** `SessionPutChar` takes a char, `ReferenceFindKey` an unsigned char, and `FormatExtended`'s `keepZeros` is a short. Comments note where the original differs in a way `src/` can't show: `QuadPORTS_Set` has no parameter; one `PushExec` call in CODE 1 passes a second argument; CODE 10 calls `LoadWorkspaceFile` with one.
- **Signedness.** These are now signed:
  - `gElemSize` (plain `char`, so the `(signed char)` casts are gone), `CharQueue.data` and the low-memory `PortBUse`;
  - CODE 17's ranks, CODE 19's counts, CODE 21's `resultCount` and `AxisDesc.stride`, and `OpScan`'s count (CODE 25);
  - take and drop's counts, ranks and row sizes (CODE 28), compress and expand's `ones` and ranks (CODE 39), and catenate's rank (CODE 40);
  - `PrintPicture`'s line count, and CODE 26's `resultCount` (synced earlier).

  `gMasterCount` and the value and exec stack counts are now unsigned. In `DisplayValue` the change would only have moved casts around, so a comment gives the original's types.
- **Comments that were wrong:**
  - `DisposeValue`, `ElementPtr`, `GetBit` and `SetBit` are plain C with `register` parameters, not hand-written entry code.
  - CODE 45's `$2D00B4` is `#asm` glue inside the segment, with Leptonic's own 24-byte decimal record. It is not the library's `num2dec`.
  - Also new in comments: the jump into `PrimDyadicRotate`'s exit is a `goto` in the source; `ReturnZero`'s jump-table entry points to the missing CODE 47; `quad-DUMP` has dead code after its return.

Synced earlier from the same comparison: `ObjToInteger`'s bound (2147483640.0), the zoom fields (`zoomWidth` at +$122), the bare returns of CODE 13. The corrections in `tools/gen/` are not in the Ghidra project, so running `tools/MacAPLGenHeaders.java` again would undo them.

## Layout

```
include/
  MacAPL.h          the one header every file includes
  Consulair.h       the Consulair environment: extended, the SANE library, CtoPStr, CatchSignal
  MacAPLTypes.h     values, tasks, execution items, symbol tables, enums  (generated)
  MacAPLGlobals.h   the A5-world globals and the low-memory globals used    (generated);
                    with MACAPL_A5_GLOBALS, each global as its A5 offset (for make key)
  MacAPLProto.h     prototypes of every reconstructed function, by segment (generated)
  MacAPLMacros.h    VShape / VData / CurTask
  MacAPLDefs.h      window kinds, editor flags, the character-queue record, the CODE 47 entry points
src/
  CODEnn_<area>.c   one file per CODE segment, functions in address order
  CODE47_save.c     the new CODE 47 (Save / Save As), built on its own by make key
  CODE47_entry.s    its two entry branches, at $0000 and $0010
  LDEF0_textlist.c  the list definition procedure (resource LDEF 0)
  PACK0_listmgr.c   the List Manager package (resource PACK 0)
  globals.c         every global, with its initial value from CODE 255     (generated)
check/
  layout_check.c    asserts every struct field offset and size against the binary (generated)
  test_code47.py    CODE 47 against MacAPL's own loader, on an emulated 68000 (make test-key)
notes/              per-segment notes from the reconstruction
tools/              the generators (see below)
CONVENTIONS.md      the rules the source follows
MacAPL Key.bin      the key file with CODE 47, as MacBinary II (make key)
MacAPL Key.rsrc     the same, as a bare resource fork
```

## What is not here

- **The Consulair runtime and SANE glue** (CODE 1 below `$10A04`). This is `START`, `__GetGlobals`, `CatchSignal`/`Signal`, `LMULS`/`LDIVS`, the float conversions and the SANE wrappers. It is the compiler's `Standard Library.Rel`, which [`consulair/link/`](consulair/link/README.md) links in with the same layout. The source uses it implicitly (`*`, `/` and `extended` arithmetic) or by name (`sqrt`, `log`, `CatchSignal`).
- **The Toolbox package glue of CODE 9** (List Manager, Standard File, `GetIndString`, `NumToString`, …) **and the Print Manager library of CODE 12.** `src/` calls the Toolbox routines directly. [`consulair/lib/`](consulair/lib/README.md) rebuilds both segments byte for byte (a pre-5.0 IMLib-style glue, and Apple's old PrLink).
- **Jump-table thunks and branch islands.**
- **The original CODE 47.** It is not in the release; it came with the "MacAPL Key" file. `src/CODE47_save.c` is a replacement, and `consulair/CODE47.c` the same saver in the Consulair dialect, linked into the rebuilt application.
- **The resources** (menus, dialogs, strings, fonts). They are in [`Extracted/MacAPL/`](../Extracted/MacAPL/INDEX.md).

## Checking it

The source compiles with Retro68's `m68k-apple-macos-gcc`, against its `Multiverse.h` Toolbox interfaces:

```
make check
```

This compiles every file with `-Wall -Wextra` and checks the struct layouts against the binary. The objects are not linked into an application. In Consulair Mac C, `extended` is the 10-byte SANE type; for the compile check it is `long double`, and only `check/layout_check.c` uses the 10-byte form.

## Regenerating the headers

1. In Ghidra, with the "MacAPL" program open, run `tools/MacAPLGenHeaders.java`. It writes `tools/gen/`.
2. Run `python3 tools/make_headers.py` (writes `include/` and `check/`).
3. Run `python3 tools/make_globals.py` (writes `src/globals.c`).
