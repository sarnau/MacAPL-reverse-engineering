# CODE 9 and CODE 12: the library code

MacAPL's CODE 9 (768 bytes) is the C-callable glue for the Toolbox's [Pascal only] routines,
and CODE 12 (442 bytes) is Apple's Print Manager interface, PrLink. Neither is MacAPL's own
program text. This folder works out where they come from and rebuilds both, byte for byte,
with the original tools: Consulair Mac C 5.02 (its compiler, and the assembler built into
it) and the Consulair Linker 5.01, both run headless in
[`Converted/tools/macemu/`](../../../Converted/tools/macemu/).

```
python3 Reconstructed/consulair/lib/build.py              # everything; exit 1 on a mismatch
python3 Reconstructed/consulair/lib/build.py FILE [SEG]   # one .c or .Asm file against CODE SEG
python3 Reconstructed/consulair/lib/build.py -v FILE SEG START   # plus a word-by-word listing
```

The work volume is `$CONSULAIR_WORK` (default `Reconstructed/build/consulair-lib/`, which
git ignores). The Consulair sources are read from the Consulair disks (`$CONSULAIR`, default
`~/Downloads/Gato/other-versions/mac/consulair/files/`) and are not copied here.

| File | What it is |
|---|---|
| `build.py` | compiles, assembles, links and compares |
| `Glue.c` | CODE 9, reconstructed: 44 functions, most of them `#asm` bodies |
| `PrLink.Asm` | CODE 12, reconstructed: Apple's PrLink in Consulair assembler |

## Result

| | Compiled/assembled with Mac C 5.02 | Linked with the Consulair Linker |
|---|---|---|
| `Glue.c` | **identical** to CODE 9: 768 bytes; 13 linker-filled fields (9 `jsr` to PrLink, 4 branches), consistent | **identical**: the 9 `jsr d16(A5)` reach the same CODE 12 routines (other jump-table slots: the test program's table is smaller) |
| `PrLink.Asm` | **identical** to CODE 12: 442 bytes; 26 linker-filled fields (all branch and PC-relative displacements), consistent | **identical**, every byte |

The link test (`link_test` in `build.py`) links `Glue` and `PrLink`, each in a segment of
its own, behind a generated `main()` that calls every glue routine, and compares the linked
CODE 2 and CODE 3 with MacAPL's CODE 9 and CODE 12.

## Where each function comes from

On the Consulair disks, the candidates are the **IMLib** sources on *Examples I*
(Andrew Shebanow et al., HyperSoft; `IMLib.link` builds `IMLib.Rel` from them), the List
Manager glue `LibList.c` (Eric Olson, Turning Point Software, 1.0, 4/16/86, also on
*Examples I*), and `stdfile.c` of the Mac C 5.0 Standard Library (*Mac C Toolkit*). For
each function: the counterpart, and whether that file, compiled with Mac C 5.02, gives
MacAPL's bytes.

### CODE 9

| Offset | Function | Counterpart on the disks | Disk source compiled | Notes |
|---|---|---|---|---|
| $0000 | `GetIndString` (54) | IMLib `ToolUtils.c` 9/3/85 | different | ToolUtils.c is a 256-byte C version; MacAPL's is assembler (`_GetResource`, walk the list, `_BlockMove`; no NIL check). Not on the disks |
| $0036 | `NumToString` (10) | IMLib `Packages.Asm`, module `Binary2Decimal` | different | Packages.Asm saves and restores A0 around `_Pack7` (14 bytes); MacAPL's doesn't |
| $0040 | `StringToNum` (16) | same module | **identical** | includes the 10/18/85 selector fix |
| $0050 | `SFGetFile` (24) | Standard Library `stdfile.c`, module `SFGETFILE` | **identical** | see *Linking* below |
| $0068 | `SFPutFile` (20) | `stdfile.c`, module `SFPUTFILE` | **identical** | |
| $007C-$00E2 | `PrintDefaultGlue`, `PrStlDialogGlue`, `PrJobDialogGlue`, `PrValidateGlue`, `PrPicFileGlue`, `PrOpenDocGlue`, `PrOpenPageGlue`, `PrClosePageGlue`, `PrCloseDocGlue` | none | - | registers to Pascal stack frame, `jsr` to PrLink in CODE 12 (jump-table targets: CODE 12 $50, $58, $60, $80, $92, $00, $26, $2E, $1E). IMLib 5.0 has no such glue: its `Print.h` declares the Print Manager routines `pascal` (new in Mac C 5.0) and links Apple's newer `PrintCalls.Rel` |
| $00E2 | `TEFromScrap` (54) | IMLib `TECalls.c` 7/6/85, mod. 10/18/85 | different | same job, but MacAPL's uses the low-memory globals `TEScrpHandle`/`TEScrpLength` directly (TECalls.c calls `TEScrapHandle()`, `TESetScrapLen()`), stores 0 for a negative length and returns nothing; compiled *without* `#Options +Z` (TECalls.c has `+Z`, which drops the 40-byte register save area: MacAPL's frames are `link a6,#-56`, as in MacAPL's own code) |
| $0118 | `TEToScrap` (54) | same | different | as above (`HLock`/`PutScrap`/`HUnlock` on `TEScrpHandle`) |
| $014E | `IUDateString` (14) | IMLib `Packages.Asm`, module `IntlTime` | **identical** | |
| $015C | `IUTimeString` (14) | same module | different | Packages.Asm pushes `wantSeconds` with `MOVE.B D1,-(SP)` (`1F01`), MacAPL with `MOVE.W` (`3F01`). And `IntlTime` also holds `IUDatePString` and `IUTimePString`, which MacAPL doesn't have: the linker takes whole modules, so MacAPL's module had only these two |
| $016A | `LNew` (38) | `LibList.c` | different | MacAPL's pops `scrollHoriz`/`scrollVert` off the stack into A0/A1 and pushes them, and `cSize`, `drawIt`, `hasGrow`, as they are; LibList.c dereferences `cSize` and normalises each Boolean (`TST.B/SNE/EXT.W`) |
| $0190 | `LDispose` | `LibList.c` | **identical** | |
| $019A | `LAddColumn` | `LibList.c` | **identical** | |
| $01AC | `LAddRow` | `LibList.c` | **identical** | |
| $01BE | `LDelColumn` | `LibList.c` | **identical** | |
| $01CC | `LDelRow` | `LibList.c` | **identical** | |
| $01DA | `LAddToCell` | `LibList.c` | different | Cell passed by value (LibList.c: by address, dereferenced) |
| $01EA | `LClrCell` | `LibList.c` | different | Cell by value |
| $01F6 | `LGetCell` | `LibList.c` | different | Cell by value |
| $0206 | `LSetCell` | `LibList.c` | different | Cell by value; `dataLen` pushed as a long (`MOVE.L D1`) |
| $0216 | `LCellSize` | `LibList.c` | different | Point by value |
| $0222 | `LGetSelect` | `LibList.c` | different | Booleans not normalised (argument or result) |
| $0234 | `LSetSelect` | `LibList.c` | different | Boolean as is, Cell by value |
| $0242 | `LClick` | `LibList.c` | different | Point by value, result not normalised |
| $0254 | `LLastClick` | `LibList.c` | **identical** | |
| $0262 | `LFind` | `LibList.c` | different | Cell by value |
| $0272 | `LNextCell` | `LibList.c` | different | Booleans not normalised |
| $0286 | `LRect` | `LibList.c` | different | Cell by value |
| $0294 | `LSearch` | `LibList.c` | different | result not normalised |
| $02AA | `LSize` | `LibList.c` | **identical** | |
| $02B8 | `LDraw` | `LibList.c` | different | Cell by value |
| $02C4 | `LDoDraw` | `LibList.c` | different | Boolean as is |
| $02D0 | `LScroll` | `LibList.c` | **identical** | |
| $02DE | `LAutoScroll` | `LibList.c` | **identical** | |
| $02E8 | `LUpdate` | `LibList.c` | **identical** | |
| $02F4 | `LActivate` | `LibList.c` | different | Boolean as is |

The List Manager glue is in LibList.c's order with LibList.c's selectors, without its
extensions (`SearchGEProc`, `LSearchGE`, `LSearchColGE`, `LAddCell`): another version of
the same file, written for Points and Cells passed by value. 14 of the 44 functions of CODE 9
come out identical from the disks' own files; none of the disks' files gives the whole
segment. CODE 9 is therefore not IMLib 5.0 + LibList 1.0: it is an older (or private)
version of this glue — the Print glue for the pre-5.0 PrLink and IMLib.Doc's remark that
SFGetFile was moved into the 5.0 Standard Library both point to a pre-5.0 IMLib — and
`Glue.c` reconstructs it. Its `TEFromScrap`/`TEToScrap` are compiled C; they were built
with the options of MacAPL's own code (no `+Z`).

### CODE 12

All of CODE 12 is one module: Apple's old **PrLink** (the 1984/85 Print Manager glue that
`PrintCalls.Rel` replaced; IMLib.Doc: "this file superceeds the old PrLink.REL"). Its code
is the same as `~/Downloads/MacASM v1.2 ƒ/Examples/PrLink.Asm` (a MacASM-tokenised
source), whose labels `PrLink.Asm` here uses. Neither `PrintCalls.Rel` on *Examples I*
(an MDS object, `PrintCalls.TXT` + `PrGlue.Txt`: a different, later design) nor its copy
matches.

| Offset | Entry | | Offset | Entry |
|---|---|---|---|---|
| $0000 | `PrOpenDoc` | | $0088 | `PrJobMerge` |
| $001E | `PrCloseDoc` | | $0092 | `PrPicFile`, then the shared PDEF dispatcher (`Pr_3`..`Pr_6`, to $00F8) |
| $0026 | `PrOpenPage` | | $00F8 | `PrDrvrOpen` |
| $002E | `PrClosePage` | | $011E | `PrDrvrClose` |
| $003C | `PrCfgDialog` | | $012E | `PrCtlCall` |
| $0046 | (unlabelled: PDEF 7, routine 0) | | $015A | `PrOpen` |
| $0050 | `PrintDefault` | | $0162 | `PrClose` (with `Pr_12`: PrintErr := ResErr at $0196) |
| $0058 | `PrStlDialog` | | $01AA | `PrError` |
| $0060 | `PrJobDialog` | | $01B2 | `PrSetError` |
| $0068 | `PrStlInit` | | | |
| $0070 | `PrJobInit` | | | |
| $0078 | `PrDlgMain` | | | |
| $0080 | `PrValidate` | | | |

(`tools/gen/gen_protos.tsv` has 13 of these 21 entry points; it doesn't list `PrCfgDialog`,
`PrStlInit`, `PrJobInit`, `PrDlgMain`, `PrJobMerge`, `PrDrvrClose`, `PrCtlCall`, `PrError`,
`PrSetError`, and its `PrSetErrFromResErr` is `Pr_12`.)

## Linking: what the experiments show

With the Consulair Linker 5.01 (test links in the work volume, see `link_test`):

* `#Options M` makes every function a module of its own, and the linker takes from a `.Rel`
  only the modules something refers to — a plain `.Rel` is used like a library. MacAPL's
  CODE 9 keeps all 44 routines although only 30 have jump-table entries (are called from
  another segment), so its glue was **one** module: `Glue.c` has no `#Options M`, and
  compiles identical either way. (Linking the whole application showed this; see
  `../link/README.md`.)
* A library's modules go where the library is listed in the link file, in library order,
  whoever refers to them (a `SFGetFile` called only from segment 2 still lands in segment 1
  when `Standard Library` is listed there).
* A second definition of `SFGETFILE` (as a module, or as a symbol in another module) next to
  the Standard Library's is a fatal "Multiply defined library module" / "Symbol Multiply
  Defined" error.

MacAPL's CODE 1 starts with the Standard Library's runtime modules (QStartLib ... STR2DEC),
so the runtime library was listed in segment 1. If it had been the Toolkit disk's full
`Standard Library.Rel`, `SFGetFile`/`SFPutFile` would be in CODE 1 (and a copy in CODE 9
would not link). They are in CODE 9, between `StringToNum` and the Print glue, so MacAPL's
runtime library had no `stdfile` modules (a reduced library, as IMLib.Doc suggests building)
and the two came from an object listed in CODE 9's segment along with the rest of the glue.
Their bytes are those of 5.0's `stdfile.c`; since IMLib.Doc says the Standard File glue
moved *into* the 5.0 Standard Library, the likely source is the same pre-5.0 IMLib.

## Notes for running Consulair's tools

* The assembler reads an `INCLUDE`d `.D` file (MacTraps.D, SysEqu.D, ToolEqu.D, ...) as a
  symbol dump only if its file type is `PSYM` (creator `ASM `, as on the disks); as a TEXT
  file it fails on every line. `build.py` sets the type in the volume's `.finderinfo`.
* `#include "x.h"` is looked up next to the source, not in `Includes/`; `build.py` puts the
  headers in both places.
* Mac C 5.02 assembles `.Asm` files directly (Packages.Asm, PrLink.Asm here); a C file is
  compiled to `.ASM` and assembled by the same assembler.
* `#Options +Z` drops the 40-byte register save area from a function's frame.
