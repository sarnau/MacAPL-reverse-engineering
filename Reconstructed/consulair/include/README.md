# Shared headers for the Consulair reconstruction

Every `CODEnn.c` here used to declare what it needed itself: its own `Handle`, `Rect`,
`WindowRecord`, a partial `APLValue` (28 copies, several of them variants), and an
`extern` for each global and function it touched. These headers replace those
declarations with one set, so that a file starts with

```c
#include "MacAPL.h"
```

and still compiles to MacAPL's exact bytes. All 44 `CODEnn.c` files and `ValueCount.c`
use them, and all are still identical. `link/symbols.py` reports only the library aliases
(`LDIVS`/`LMODS`, `LDIVU`/`LMODU`). Two files keep a small view type of their own where
no shared type gives the same code: CODE 23's `SignedShape` (a short stored into a
signed shape), and CODE 43's `ValueBytes` (a char array at +$10). Files differing in
`ExecItem.a`, `shape`, `CharQueue.data` and the like compile the same with the shared
types; CODE 23's range tests needed `(long)` casts on the unsigned `shape`.

The compiler's field table is near its limit with everything included: about 28,700 of
32,000.

| Header | What it holds |
|---|---|
| `MacAPL.h` | A stand-in for `Macdefs.h` (`Ptr`, `Handle`, `ProcPtr`, `Str255`, `Point`, `Rect`). Then Consulair's own Toolbox headers (`Quickdraw.h`, `Window.h`, `TextEdit.h`, `Events.h`, `Menu.h`, `Control.h`, `Dialog.h`, `Memory.h`, `Resource.h`, `Packages.h`, `Font.h`, `MiscMgr.h`, `SANE.H` with `SaneTypes.h`, `PBDefs.h`, `HFSdefs.h`, `ListMan.h`, `Print.h`) with the corrections listed below. Then the Toolbox records Consulair has no header for (`StringHandle`, `DateTimeRec`, `AppFile`, `AddrBlock`, `NamesTableEntry`, `NetPB`), the low-memory globals (`ROM85`, `Ticks`, `TEScrpHandle`, ...), and MacAPL's own records: `APLValue` with `VData`/`UVData`, `APLVector`, `APLScalar`, `APLPictValue`, `SymEntry`, `SymbolTable`, `LocalEntry`, `APLFunction`, `Workspace`, `ExecItem`, `ValueStack`, `ExecStack`, `CharQueue`, `QuadPictSpec`, `TaskRecord` with `CurTask`, `EditRecord`, `PrintFlags`, `SwitcherInfo`, `XDecimal`, `ScalarKernelArgs` and `AxisDesc`. Last, it includes the next two headers. |
| `Globals.h` | An `extern` for each of the 77 A5 globals in `../Globals.c`, in A5 order, with its type. |
| `Protos.h` | The result type of every function defined in a `CODEnn.c`, by segment, in K&R form (`extern long NewValue();`). It also declares the `#asm` glue entry points (`ListFilterGlue`, ...) and CODE 47's `JT333`/`JT334`. |

Names and layouts follow `Reconstructed/include/MacAPLTypes.h` where the Consulair files
agree with it. Every field type is one that each file tried compiles to the same bytes
with.

## How the headers reach the compiler

`consulair.py`'s `setup()` copies `include/*.h` into the work volume's `Includes/` on
every compile, converting them to CR line endings. While copying it also expands each
header's own `#include`s in place, for this reason:

macemu's `PBOpenWD` (`fs_hfs` selector 1) ignores a working-directory `ioVRefNum` when
`ioWDDirID` is 0, and hands back the current directory instead. So the compiler can open
a header in `Includes/` from the source file, but not a second header from inside that
one: "Invalid file or too many nested include files". This also breaks Consulair's own
nested includes, such as `Quickdraw.h` including `macdefs.h`. The fix in `macemu.py` is
one line, `dirid = self.r32(a0 + 48) or self.wd_dir(self.r16s(a0 + 22))`. It wasn't
made here because `macemu.py` was outside this change's scope. With that fix in place,
the expansion in `setup()` could go.

## What Consulair's headers needed, and why

- **`Macdefs.h` is replaced.** It declares `Rect` as two `Point`s and adds
  `#define top topLeft.v`, `#define left topLeft.h`, and the same for `bottom` and
  `right`. Those macros rewrite every identifier with those names. MacAPL's code has
  locals called `left` and `right` everywhere (the APL arguments), and `QuadPictSpec` has
  fields called `top` and `left`. `MacAPL.h` defines the same types with four plain
  `short` sides and sets `MacdefsLoaded`. The layout is the same, and so is the code.
- **`Dialog.h`** has `#define DisposDialog(d) DisposeDialog(d)`. That turns MacAPL's
  `DisposDialog`, a jsr to the library, into the `DisposeDialog` trap, so it is
  `#undef`'d.
- **`Packages.h`'s `SFReply`** ends in `Namelength, Name[63]`. MacAPL uses
  `fName[64]`, a whole Pascal string passed to `BlockMove`, as `Corrections.h` also
  does. `SFReply` is `#undef`'d and redefined.
- **`ListMan.h`** declares `LGetSelect`, `LClick` and `LNextCell` as `char`. MacAPL
  tests their results as words: CODE 11 differs with `char` (`tst.b`). Those
  declarations are renamed away by macros around the `#include`, and the three are
  declared `short`.
- **`Print.h`** declares the Print Manager as `pascal ... extern`, which passes the
  arguments on the stack. MacAPL calls it through the library as C: `PrOpen` and
  `PrClose` by those names, and the rest through `PrJobDialogGlue`, `PrOpenDocGlue` and
  the other `...Glue` routines. The pascal declarations are renamed away, and only the
  records (`TPrint`, `THPrint`, `TPrStatus`, ...) are used. `Print.h` also uses
  `TPStr80` without defining it, so `MacAPL.h` defines it.
- **`Events.h`'s `EventRecord`** has a signed `when`. `IsDoubleClick` (CODE 1) compares
  times unsigned (`bls`), and CODE 1 differs with `long`. `EventRecord` is redefined
  with `unsigned long when`; CODE 7, 14 and 24 compile the same either way.
- **`SaneTypes.h`** has no include guard, and `SANE.H` includes it, so only `SANE.H` is
  included.
- **These headers work unchanged:**
  - The "functions returning other than integer" cast macros (`#define FrontWindow
    (WindowPtr)FrontWindow`, `GetMenu`, `NewHandle`, `GetString`, `GetNewWindow`, ...)
    are harmless, since casts cost nothing. A file's own `(MenuHandle)GetMenu(317)` just
    becomes a double cast.
  - `TextEdit.h`'s `teLength` macro (for `telength`), `MiscMgr.h`'s `ScrapStuff`
    (`PScrapStuff` is added), and `HFSdefs.h`'s `ParamBlockRec` all match the binary's
    offsets.
- **Consulair's types differ from what the files had declared**, so a converted file
  may need these source edits:
  - `WindowPtr` is a macro for `GrafPtr` (`GrafPort *`), and `WindowRecord` starts with
    `GrafPort port`:
    - `w->windowKind` becomes `((WindowPeek)w)->windowKind`.
    - `rec.portRect` becomes `rec.port.portRect`.
    - `w->portRect` still works.
  - `QD` is a `struct QDVar *`, so `QD->bounds` becomes `QD->screenBits.bounds`.
  - `HFSdefs.h`'s `ParamBlockRec` nests its fields: `pb.ParamUnion.ioParam.ioRefNum`,
    `pb.ParamUnion.fileParam.ioFDirIndex`. Its `ioNamePtr` is a `StringPtr`.

## Rules found about the compiler

- **Pointer types are checked.** An assignment or comparison between different pointer
  types stops the compile: "Incompatible Pointer Assignment" or "Incompatible
  Pointers". An integer constant is accepted. So a global's or field's pointer type has
  to suit every file that stores into it or compares it, or the file casts. Casts
  compile to nothing. CODE 10 now writes `(PicHandle)NewHandle(0)` and
  `(THPrint)NewHandle(120)`.
- **A declaration that differs from the definition is an error** ("Identifier Type
  does not Match Previous Decl or Use"). That rules out declaring a function one way in
  `Protos.h` and defining it another way.
- **Result types:**
  - `void` and `long` compile the same at a call; `char` and `short` don't, because the
    caller extends D0.
  - `ToUpperASCII` is defined `char` in CODE 4, but CODE 5 (its only caller) compiles
    to MacAPL's bytes only with an `int` result. The original CODE 5 must have called it
    undeclared, so `Protos.h` doesn't declare it.
  - The functions defined without a type (`PutChars`, `SetBit`, `ReturnZero`) are
    declared `int`; `long` would conflict with the definition.
- **An `extern` that is never used leaves no trace in the object.** Including the whole
  header set therefore changes no `.Rel` beyond what the file uses.
- **Struct member names are per struct.** There is no global member namespace.
- **Bit fields:**
  - `unsigned` bit fields fill a 32-bit unit from the most significant bit, and a member
    after them starts after the unit (`APLValue.name` is at +$8).
  - A trailing unit counts only 2 bytes in `sizeof`, so `TaskRecord` stays $19A bytes
    and `EditRecord` stays $D2.
  - `NewValue`'s `clr.l 4(a4)` over the flag bits is written `((long *)p)[1] = 0`.

## Field and global types, with the evidence

The method: change one declaration in a file as it was, compile, compare. Where the files
had disagreed:

| Choice | Why |
|---|---|
| `APLValue.shape` is `unsigned long` | CODE 14 and 17 differ with `long` (`LMULU`). The other 18 files tried compile the same either way, except CODE 23, which reads a scalar's element at +$10 as a signed `shape[0]`. Use `((APLScalar *)p)->v.i` or a `(long)` cast there. |
| `ExecItem.a` is `char` | CODE 4 and 21 differ with `unsigned char`. CODE 1, 6, 8, 13, 14, 17, 22, 23, 25, 44, 5 and 26 compile the same either way. |
| `EventRecord.when` is `unsigned long` | CODE 1 needs it (see above). |
| `CharQueue.data` is `char` | `GetInputChar` (CODE 5) returns the byte as a long, through `ext.w`/`ext.l`. CODE 1 is the same either way. |
| `TaskRecord.lineEnd` and `.lineCur` are `char *` | CODE 4, 5, 17 and 44 assign them to and from `char *`. CODE 1 uses `unsigned char *` (`gScanPtr`) and needs casts or `UVData`. |
| `VData` is `char *`; `UVData` is `unsigned char *` | CODE 45 (and CODE 1) use the unsigned form, and a cast of `VData` instead adds a `movea`. |
| `XDecimal` and SANE's `decimal` | CODE 45's X2Dec glue uses a 24-byte record, with a word sign and a signed count. CODE 16's `str2dec`/`dec2num` use SANE's 26-byte one. |
| `SymEntry.key` is `unsigned long` | CODE 14 and 22 compile the same either way. |
| `gCharClass` is `unsigned short[256]` | CODE 22 compiles the same either way. |
| `gErrorJustReported` is `char` | CODE 11 compiles the same either way. |
| `Ticks` and `Time` are `unsigned long` | CODE 1, 7, 22 and 23 compile the same either way. |
| `SFReply.fName` is `char[64]` | CODE 24 compiles the same either way. |
| `gPrivScrap` is a `PicHandle`, `gPrintRec` a `THPrint`, `gPrintPortOrVRFlag` a `GrafPtr` | These are the real types (src/). Files that store a `Handle` or a `long` into them cast. |
| `LGetSelect`, `LClick` and `LNextCell` return `short` | CODE 11 needs it (see above). |

## Resource ids

`MacAPL.h` names the ALRT and DLOG ids (`enum AlertID`: `kAlertAbout` ... ; `enum
DialogID`: `kDialogEditObject` ...), the same as `include/MacAPLDefs.h` in the gcc tree;
the code uses the names, and the bytes are unchanged. Consulair defines none of an
enum's constants, silently, when the enum has no tag or when it comes after the
Toolbox headers, so these two are tagged and sit at the top of `MacAPL.h`.

## Converting a file: checklist (how the files were converted)

1. Delete the declaration block between the header comment and the first function, and
   put `#include "MacAPL.h"` there. Keep only the macros that really are the file's own.
   `CurTask`, `VData`, the low-memory globals and the `PB...` macros are now in the
   headers. Also delete the "The declarations below are only what CODE nn needs" line.
2. Compile and compare. A first automatic pass of step 1 alone, done on copies outside
   the repository, already compiled IDENTICAL for CODE 8, 11, 15, 16, 18, 19, 20, 25,
   27–36, 38–41 and 46. The other files need some of these edits:
   - **APLValue bit names:**
     - `leftArg`/`rightArg` become `fnLeftArg`/`fnRightArg`.
     - `f6`/`flag6` become `hasChildren`.
     - In the second byte, `g7`/`flag27`/`f2_7` become `f2bit7`, and so on.
     - CODE 43's 7-bit `flags2` becomes the single bits.
     - CODE 5's `f.b.x` becomes `x`.
   - **Value fields:**
     - `->len` and `->dim[i]` become `->shape[0]` and `->shape[i]`.
     - The `v` unions (CODE 43, 44) become `APLScalar`/`APLVector` casts.
     - CODE 1's `APLValue` carries `locals` and `lines[2]` after the shape. Use
       `APLFunction` instead; CODE 1's `lines[1]` is `APLFunction`'s `lines[0]`.
   - **Composite records** declared as `char hdr[0x14]`, `char hdr[0x18]` and so on
     become `Workspace`, `APLFunction`, `APLPictValue` and `SymbolTable`, after
     checking the offsets. `struct FunctionValue` is `APLFunction` and `struct
     PictValue` is `APLPictValue`.
   - **TaskRecord:**
     - `pictTop`/`pictLeft`/`pictHeight`/`pictWidth`/`pict4`/`pict5` become
       `quadPICT.top`/`.left`/`.height`/`.width`/`.unused4`/`.unused5`.
     - `wsName` becomes `fileInfo.fName`.
     - The flag bits are `noResultDisplay`, `modified`, `zoomed`, `init`, `flag3` and
       `linePending`; `flag7` is `noResultDisplay`.
     - The zoom state is `Point zoomPos`.
   - **EditRecord:** the flags are `modified` and `zoomed`.
   - **Window, dialog and print types:**
     - `WindowPtr`/`DialogPtr` need `(WindowPeek)` for `windowKind` and `contRgn`.
     - A `WindowRecord` global's `portRect` becomes `port.portRect`.
     - `(*gPrintRec)->bJDocLoop` becomes `(*gPrintRec)->PrJob.bJDocLoop`.
   - **CODE 24 and 44's flat `ParamBlockRec`** (`#define ioMisc u1.misc`) becomes
     `HFSdefs.h`'s `pb.ParamUnion.ioParam.x` and `pb.ParamUnion.fileParam.x`, with
     `(StringPtr)` for `ioNamePtr`.
   - **CODE 22's `struct HeaderState`** is a bit-field record used only there. Move it
     into `MacAPL.h`.
3. If the comparison is DIFFERENT, look for a field or global whose signedness or
   width the file reads, in the table above or a new one. Test the choice by changing
   only that declaration in the original file. If the file needs the other type, use a
   cast at the use, or a second name, and say so in the file's header comment and in
   `MacAPL.h`. Change a shared type only if every converted file still compiles
   identically, then recompile all of them.
4. After compiling, run `python3 Reconstructed/consulair/link/symbols.py <work folder>`.
   It should list only `LDIVS`/`LMODS` and `LDIVU`/`LMODU`.

`../Globals.c` is unchanged. It defines each global as an untyped block of the size its
A5 offset leaves it, which pins CODE 255's records and the offsets. A typed `Globals.c`
would have to reproduce the padding the next offset leaves after each global. It
therefore doesn't include `Globals.h`, which would conflict with its `char` blocks.
