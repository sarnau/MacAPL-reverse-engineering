# MacAPL 68000 disassembly

Annotated disassembly of every code resource in `MacAPL/MacAPL`. It was produced with capstone 5 (68000 mode) by `Converted/tools/dis68k.py`, and spot-checked against GNU `m68k-elf-objdump`.

## Reading the listings

- Each line shows the offset within the segment, the instruction bytes, the instruction, and a comment.
- Offsets are counted from the start of the segment's code, which is 4 bytes into the resource (after the jump-table header).
- `JTn:` labels are entry points exported through the jump table. `sub_XXXX` labels are local `bsr`/`jsr` targets, and `loc_XXXX` labels are branch targets.
- A-line traps are named from the Retro68/multiversal interface headers. OS-trap flag bits are shown after the name, as `,IMMED`, `,SYS/ASYNC` or `,CLEAR`.
- **Selectors:** for `Pack4` (SANE FP68K) and `Pack5` (Elems68K) calls, the pushed selector is decoded, as in `FOADD.ext` or `FOCPX.ext`. The format suffix after the dot is `ext`, `dbl`, `sgl`, `int`, `comp` or `long`. `Pack0` (List Manager) and other package selectors are named when the selector is pushed right before the trap.
- `jsr $xxx(a5)` calls through the jump table are resolved to `-> CODE n JTk`. The full table is in `CODE_000_jumptable.txt`.
- **LDEF 0 and PACK 0** begin with the 12-byte code-resource header (`bra.s` to the entry, flags, type, id, version), listed as data. PACK 0's selector table at `$36` (26 word offsets, one per List Manager routine) is listed as data too. The routines carry the names of the reconstructed C (`Pack0_LNew`, `TextListDef`, …).

## Compiler and runtime names

MacAPL was built with **Consulair Mac C** (5.x era). The Consulair runtime routines are labeled with their official names. These come from the Mac C 5.0 `Standard Library.Rel` in the preserved Consulair distribution:
- `Converted/tools/consulair_rel.py` decodes the `.Rel` code sections into byte patterns, with the linker-filled bytes left as wildcards.
- `Converted/tools/match_rel.py` finds each section in MacAPL's code. Each section matches at exactly one place.

**CODE 1 `$0000–$04A0`** is all library code: 15 modules, linked in order.

| Address | Module | Routines |
|---|---|---|
| `$0000` | QStartLib | `START` (entry point), `FINISH` |
| `$0030` | initglobals | `SEGSTART`, `__GetGlobals` (copies `CODE 255` into the A5 globals) |
| `$010E` | Signals | `CatchSignal`, `Signal` (= `FINDSTACK`), `localSignal` |
| `$0130` | Math | `LMULS`, `LMULU`, `LDIVS` (= `LMODS`), `LDIVU` (= `LMODU`) |
| `$01DE` | BitFields | `_GETBITS`, `_SETBITS` |
| `$0280` | PascalStrings | `CtoPStr`, `PtoCStr` |
| `$02B4` | PBCalls | `pbCall` |
| `$02D2`–`$0486` | FloatLib | SANE conversions: `_X2L`, `_D2I`, `_X2U`, `_X2B`, `_L2X`, `_C2X`, `_NEGX`, and others |
| `$0486` | FloatConv | `str2dec` |

**Other library code:**
- `main` (CODE 1 `$0A66`) is MacAPL's own `main()`, the routine `START` calls.
- CODE 9 `$0050` and `$0068` are the library's `SFGetFile` and `SFPutFile` glue.

816 jump-table calls now show the routine name, as in `-> CODE 1 LMULS (JT22)`. Local labels from the library sources, such as `GLOBLOOP` and `GOTERRSTACK`, are kept too. The full map is in `Converted/tools/consulair_names.json`.

## Limitations

- **No symbols:** the binary has no MacsBug procedure names. Apart from the Consulair library routines above, all routine names are synthetic.
- **Data shown as code:** the sweep is linear, so data inside segments (constant tables, Pascal strings) shows up as odd instructions or `dc.w`.
- **Globals unnamed:** A5 globals and low-memory globals are not named.
- **Not code:** `CODE 255` is the A5-world initialized-data image that the Consulair runtime (`__GetGlobals` in CODE 1) unpacks at launch, so it is given as a hex dump. The Ghidra program has it unpacked into the `A5World` block (see [../ghidra/README.md](../ghidra/README.md)).

## Segments

[CODE_000_jumptable.txt](CODE_000_jumptable.txt): the 335 jump-table entries, with their A5 offsets and targets.

| Resource | Bytes | Instructions | JT entries | Local subs | Traps | Most-used traps | File |
|---|---|---|---|---|---|---|---|
| CODE 1 | 13980 | 4171 | 43 | 17 | 220 | UnloadSeg, Pack4, HUnlock, GetControlValue, TrackControl, TEScroll | [CODE_001.s](CODE_001.s) |
| CODE 2 | 862 | 260 | 3 | 0 | 60 | DisableItem, EnableItem, ZeroScrap, SetHandleSize, HLock, GetHandleSize | [CODE_002.s](CODE_002.s) |
| CODE 3 | 1480 | 466 | 4 | 0 | 64 | GetControlValue, DrawControls, DrawGrowIcon, TEScroll, SetControlValue, GetWRefCon | [CODE_003.s](CODE_003.s) |
| CODE 4 | 6960 | 1994 | 10 | 5 | 171 | UnloadSeg, GetControlValue, DrawGrowIcon, HLock, GetWRefCon, TEScroll | [CODE_004.s](CODE_004.s) |
| CODE 5 | 8476 | 2373 | 27 | 1 | 69 | HUnlock, HLock, BlockMove, DisposeHandle, GetHandleSize, NewHandle | [CODE_005.s](CODE_005.s) |
| CODE 6 | 1868 | 523 | 1 | 2 | 32 | HUnlock, CloseWindow, GetWRefCon, ParamText, Alert, TEDispose | [CODE_006.s](CODE_006.s) |
| CODE 7 | 3594 | 1085 | 3 | 10 | 92 | MoveTo, GetDialogItem, HUnlock, Move, HLock, FrontWindow | [CODE_007.s](CODE_007.s) |
| CODE 8 | 3904 | 1062 | 7 | 0 | 18 | UnloadSeg, HLock, HUnlock | [CODE_008.s](CODE_008.s) |
| CODE 9 | 768 | 320 | 30 | 0 | 38 | Pack0, Pack7, Pack3, Pack6, GetResource, BlockMove | [CODE_009.s](CODE_009.s) |
| CODE 10 | 976 | 285 | 1 | 0 | 45 | GetMenu, InsertMenu, NewHandle, GetString, HLock, HUnlock | [CODE_010.s](CODE_010.s) |
| CODE 11 | 1274 | 398 | 5 | 0 | 42 | SetControlValue, GetDialogItem, FrontWindow, InitCursor, HLock, DisposeDialog | [CODE_011.s](CODE_011.s) |
| CODE 12 | 442 | 144 | 11 | 2 | 7 | GetResource, PBOpenSync, PBCloseSync, PBControlSync, OpenResFile, CloseResFile | [CODE_012.s](CODE_012.s) |
| CODE 13 | 2008 | 588 | 8 | 0 | 71 | FrontWindow, GetWRefCon, HUnlock, UnloadScrap, SysBeep, HLock | [CODE_013.s](CODE_013.s) |
| CODE 14 | 7756 | 2229 | 10 | 4 | 219 | GetDialogItem, HLock, HUnlock, SetControlValue, SysBeep, DisposeDialog | [CODE_014.s](CODE_014.s) |
| CODE 15 | 272 | 83 | 2 | 0 | 1 | SysBeep | [CODE_015.s](CODE_015.s) |
| CODE 16 | 9004 | 2479 | 15 | 1 | 88 | HUnlock, HLock, Pack4, SetHandleSize, BlockMove, GetHandleSize | [CODE_016.s](CODE_016.s) |
| CODE 17 | 6780 | 1874 | 14 | 1 | 49 | BlockMove, HUnlock, HLock, NewPtr, DisposePtr, GetHandleSize | [CODE_017.s](CODE_017.s) |
| CODE 18 | 14770 | 4029 | 6 | 1 | 72 | Pack4 | [CODE_018.s](CODE_018.s) |
| CODE 19 | 7598 | 2101 | 12 | 0 | 69 | HUnlock, Pack4, HLock | [CODE_019.s](CODE_019.s) |
| CODE 20 | 15296 | 4419 | 6 | 0 | 125 | Pack4, HUnlock, HLock | [CODE_020.s](CODE_020.s) |
| CODE 21 | 7440 | 1986 | 6 | 0 | 55 | HUnlock, HLock, DisposePtr, BlockMove, NewPtr, SetPort | [CODE_021.s](CODE_021.s) |
| CODE 22 | 9870 | 2735 | 20 | 1 | 89 | HUnlock, HLock, PtrAndHand, GetHandleSize, BlockMove, NewHandle | [CODE_022.s](CODE_022.s) |
| CODE 23 | 4692 | 1336 | 46 | 0 | 54 | HLock, HUnlock, SetHandleSize, GetHandleSize, Pack4, UnloadScrap | [CODE_023.s](CODE_023.s) |
| CODE 24 | 1520 | 438 | 3 | 0 | 47 | HLock, HUnlock, SetHandleSize, NewHandle, SetPort, TECalText | [CODE_024.s](CODE_024.s) |
| CODE 25 | 3294 | 880 | 3 | 0 | 25 | Pack4, HLock, UnloadSeg, HUnlock | [CODE_025.s](CODE_025.s) |
| CODE 26 | 2276 | 612 | 2 | 0 | 13 | HLock, HUnlock | [CODE_026.s](CODE_026.s) |
| CODE 27 | 2316 | 639 | 1 | 0 | 5 | Pack4 | [CODE_027.s](CODE_027.s) |
| CODE 28 | 3150 | 887 | 2 | 0 | 18 | HLock, HUnlock, BlockMove, OpenPort, SetPortBits, EraseRect | [CODE_028.s](CODE_028.s) |
| CODE 29 | 5096 | 1279 | 1 | 1 | 47 | Pack4 | [CODE_029.s](CODE_029.s) |
| CODE 30 | 1440 | 392 | 1 | 0 | 6 | Pack4 | [CODE_030.s](CODE_030.s) |
| CODE 31 | 2298 | 613 | 1 | 0 | 6 | Pack4 | [CODE_031.s](CODE_031.s) |
| CODE 32 | 2326 | 639 | 1 | 0 | 5 | Pack4 | [CODE_032.s](CODE_032.s) |
| CODE 33 | 4698 | 1325 | 2 | 0 | 24 | Pack4 | [CODE_033.s](CODE_033.s) |
| CODE 34 | 2082 | 584 | 1 | 0 | 8 | Pack4 | [CODE_034.s](CODE_034.s) |
| CODE 35 | 2080 | 584 | 1 | 0 | 8 | Pack4 | [CODE_035.s](CODE_035.s) |
| CODE 36 | 2074 | 583 | 1 | 0 | 8 | Pack4 | [CODE_036.s](CODE_036.s) |
| CODE 37 | 1728 | 518 | 2 | 0 | 10 | HLock, HUnlock, Pack4 | [CODE_037.s](CODE_037.s) |
| CODE 38 | 2096 | 588 | 1 | 0 | 11 | Pack4, HLock, HUnlock | [CODE_038.s](CODE_038.s) |
| CODE 39 | 2312 | 646 | 2 | 0 | 19 | HLock, HUnlock, BlockMove | [CODE_039.s](CODE_039.s) |
| CODE 40 | 4194 | 1116 | 2 | 2 | 25 | HLock, HUnlock, CopyBits, BlockMove, OpenPort, OffsetRect | [CODE_040.s](CODE_040.s) |
| CODE 41 | 2108 | 578 | 1 | 0 | 11 | Pack4, HLock, HUnlock | [CODE_041.s](CODE_041.s) |
| CODE 42 | 1336 | 359 | 2 | 0 | 1 | BlockMove | [CODE_042.s](CODE_042.s) |
| CODE 43 | 6648 | 1935 | 1 | 0 | 17 | GetString, HLock, HUnlock, ReleaseResource, BlockMove, SelectWindow | [CODE_043.s](CODE_043.s) |
| CODE 44 | 3700 | 1072 | 4 | 3 | 21 | HLock, HUnlock, GetString, ReleaseResource, BlockMove, NewHandle | [CODE_044.s](CODE_044.s) |
| CODE 45 | 5748 | 1660 | 3 | 5 | 44 | HUnlock, HLock, GetHandleSize, SetPort, InvalRect, SetWindowPic | [CODE_045.s](CODE_045.s) |
| CODE 46 | 1366 | 390 | 3 | 5 | 10 | GetString, BlockMove, ReleaseResource, NewPtr, SetHandleSize, DisposePtr | [CODE_046.s](CODE_046.s) |
| CODE 255 | 3710 | 0 | 0 | 0 | 0 |  | [CODE_255_data.txt](CODE_255_data.txt) |
| LDEF 0 | 146 | 49 | 0 | 0 | 8 | InvertRect, GetFontInfo, AddPt, MoveTo, PenNormal, EraseRect | [LDEF_0.s](LDEF_0.s) |
| PACK 0 | 4542 | 1575 | 0 | 42 | 118 | Pack0, HLock, ValidRect, PtInRect, ShowControl, NewRgn | [PACK_0.s](PACK_0.s) |
