# MacAPL in Ghidra

The Ghidra project `MacAPL` (in `MacAPL/`) has one program, **`MacAPL`**. It
holds all 46 CODE segments, using the language `68000:BE:32:default` and the
compiler spec `align2_int32`: 16-bit alignment and a 4-byte `int`, as in
Consulair Mac C. This is the same spec your Gato project's
`SetConsulairCompilerSpec` sets.

## Memory map

| Block | Address | Contents |
|---|---|---|
| `LowMem` | `$000000–$002FFF` | Mac low-memory globals. Uninitialized; it exists only so references resolve. |
| `CODE_n` | `$n0000` (n = 1…46) | CODE resource n, without its 4-byte segment header. A segment offset in the listings under `disasm/` is the low 16 bits of the address, so `CODE 1 $0A66` is at `$10A66`. |
| `A5World` | `$7FED44–$800A97` | 4796 bytes of globals below A5, then 2712 bytes above it. The globals are filled with their initial values, unpacked from CODE 255 the same way Consulair's `__GetGlobals` does it at launch. The jump table at `A5+32` is in its *loaded* form (`seg.w`, `JMP abs.l`). |
| `Traps` | `$F00000` | Synthetic stubs, one per A-line trap, such as `_InitGraf` and `_GetResource`. |

The register A5 is fixed at `$800000` across all code, so `-n(a5)` resolves
to a global. Each jump-table slot is a thunk of its target routine. The
68000 language treats `jsr n(a5)` as an indirect call, so each of the 2112
call sites through the jump table also gets a call-override reference to the
real routine. The decompiler then shows `LMULS()`, `JT130()` and so on.

## A-line traps

Ghidra's 68000 language does not decode Mac A-line traps, so disassembly
stops at every Toolbox call. **Inside the Ghidra program only**, each trap
word that is reached by code flow is replaced:

- The word becomes `JSR (A0)` (`$4E90`).
- The instruction gets a call-override reference to the stub of the same name.
- Its EOL comment keeps the original trap word, e.g. `_InitGraf  ($A86E)`.

The decompiler then shows calls such as `_InitGraf()`. Only `_ExitToShell` is
marked as non-returning.

This has two side effects:

- **Bytes differ at trap sites.** The bytes Ghidra shows there are not the original bytes.
- **Toolbox arguments look like locals.** The stubs have no Pascal prototypes, so arguments pushed for Toolbox calls appear as stack locals in decompiled code.

The original files are unchanged.

## Names and markup

- **Function names:**
  - The 82 Consulair Mac C runtime names, such as `START`, `__GetGlobals` and `LMULS`.
  - `main`.
  - `JTn` for every other jump-table entry.
- **Labels:**
  - Library-internal labels.
  - Aliases.
- **Plate comments:** at each library module.
- **EOL comments:** at each trap, including SANE `Pack4`/`Pack5` selectors such as `FOTTI.ext`.
- **Switch tables:** Consulair switch statements are decoded (`move.w tbl(pc,d0.w),d0 / jmp tbl(pc,d0.w)`, with negative word offsets).
- **Prologue seeding:** functions with no caller are found from their Consulair prologue.
- **Coverage:** 1063 functions: 551 code routines, 331 jump-table thunks and 181 trap stubs. 98.5% of code bytes are disassembled; the rest is data or dead library code.
- **Missing CODE 47:** jump-table entries JT333 and JT334 point into CODE 47, which is not in this free copy.
- **Analyzer setting:** "Non-Returning Functions – Discovered" is turned off for this program, because it wrongly marked trap stubs as non-returning.

## Rebuilding

```bash
python3 Converted/tools/ghidra_prep.py MacAPL/MacAPL Extracted/MacAPL/disasm Converted/tools/consulair_names.json Extracted/MacAPL/ghidra
```

```bash
python3 Converted/tools/ghidra_load.py
```

`ghidra_load.py` needs a running Ghidra with the GhidraMCP HTTP plugin (port
8089) and the project open, but without a `MacAPL` program in it. The Ghidra
scripts it runs are in `Converted/tools/ghidra/`.

## Analysis passes (added later)

- **Calling convention:** the `__consulair` calling convention (arguments in D0–D6, result in D0, only A5/A6/SP preserved) is a program spec extension, applied to all compiled routines (`MacAPLConvention`).
- **Branch fix:** "Shared Return Calls" is turned off. `MacAPLUnsplit` cleared the 159 tail-call overrides that analyzer put on intra-function branches and deleted the 72 fake functions they had split off.
- **Analysis names:** 323 function names and 68 global names from [../ANALYSIS.md](../ANALYSIS.md) are stored in `analysis_names.json` and applied with `MacAPLNames`. The source report and the confidence level are in each function's comment.
- **Data types:** category `/MacAPL` holds `TaskRecord` (`$19A` bytes) and `ExecItem` (12 bytes), plus `TaskFlags` and Mac typedefs. `gTasks` (A5-$ED0, `$7FF130`) is typed `TaskRecord[4]`, and `gCurItem` (A5-$1258) is an `ExecItem`. `PushExec`, `PopExec`, `PeekExec` and `PokeExec` take an `ExecItem *` (`MacAPLTaskStruct`).
- **A5 re-asserted:** later disassembly passes had dropped the fixed A5 value on about 23k instructions (they decompiled with `unaff_A5`). `MacAPLConvention` now sets it again at the end of the load.
- **Toolbox types:** `/MacOS` holds the classic Toolbox types (772 types, from the Retro68 multiversal `Multiverse.h`, extracted with `Converted/tools/mac_toolbox_types.py`):
  - **Layout check:** all 224 structs and unions have the same size as when m68k gcc lays them out, e.g. GrafPort 108, WindowRecord 156, DialogRecord 170, TERec 98, EventRecord 16, QDGlobals 206, TPrint 120.
  - **Added by hand:** the AppleTalk records `AddrBlock` and `NamesTableEntry`.
  - **Enums:** `EventKind` (the type of `EventRecord.what`), `EventModifiers`, `EventMask`, `WindowKind` (the type of `WindowRecord.windowKind`, including MacAPL's `kMacAPL…` kinds `$80`–`$86`), `WindowPart`, `ControlPart`, `DialogItemType`, and `OSErrCode` (`OSErr` is a typedef of it, so error codes print by name).
  - **Deliberate deviation:** `WindowPtr` and `DialogPtr` point to `WindowRecord`/`DialogRecord` instead of `GrafPtr`, so window fields show by name (e.g. `w->windowKind`).
- **Trap prototypes:** 173 of the 179 trap stubs have their real prototype (`MacAPLMacTypes`). The `_Pack` traps dispatch on a selector and stay generic.
  - **Toolbox traps** use Pascal stack storage: the last argument at SP+4, the result slot above the arguments, and the callee pops the arguments. Their convention is `__toolboxtrap`, which may change D0–D2 and A0–A1.
  - **OS traps** use the registers from the interfaces' `#pragma parameter`. Their convention is `__ostrap` (changes only D0) or `__ostrap_a0` (also A0, for traps that return a value there).
- **MacAPL data with Mac types** (`MacAPLApplyMacTypes`):
  - `TaskRecord.windowRecord` is a `WindowRecord`.
  - `gEdits` is `EditRecord[4]` (`$D2` bytes each) at A5-$862.
  - Toolbox globals are typed: `gEvent`/`gPrevEvent`, `gMenus[4]`, `gPrintRec`, `gDlgList`, `gScrapInfo`, `gPictWindowRec`, `gNBPEntry`, `qd` (QDGlobals at A5-$CE) and others.
  - The 21 low-memory globals MacAPL uses are named and typed (`Ticks`, `ApplLimit`, `MonkeyLives`, `PrintErr`, `ResErr`, `TEScrpHandle`, `AppParmHandle`, `PortAUse`, …). `$282`, `$29E` and `$1F40` are still unknown.
- **Execution machinery** (`MacAPLExecTypes`):
  - **Value structs:** `APLValue` (the 16-byte value header, with `APLType`, `ValueFlags` and `ValueFlags2`), `Workspace` (`symbols`, `execStack`, `valueStack`), `ExecStack` (`count`, `ExecItem items[]`) and `ValueStack`, each with a handle typedef. `TaskRecord.wsRoot` is a `WorkspaceHandle`, and `ExecItem.handle` is an `APLValueHandle`.
  - **Enums:** `ExecCode` is the type of `ExecItem.code` (`ecImmediate`, `ecPendingDyadic`, `ecDelay`, …, plus `ecFirstLine`, `ecSIVisibleFirst` and `ecSIVisibleLimit`). `APLError` holds the 36 error codes of STR# 339; it is the return type of the Exec routines, `ElementPtr` and `SetValueCount`, and the type of `gLastError`/`gTmpErr`.
  - **Runtime calling convention:** `LMULS`/`LMULU`/`LDIVS`/`LDIVU` use their real register interface (D0, D1 in; result in D1; the remainder in D0 for `LMOD*`). Their `__consulair_rt` convention changes only D0, D1 and D7. This removed about 900 `extraout_D1` artifacts program-wide.
  - **ExecItemView:** a union of `ExecItem` with `raw[3]` (three longs). Consulair copies a 12-byte frame as three longs, and the ones at +4 and +8 straddle fields. The copy variables (`elem`, `popped`, `itemArg`) and `ExecStack.items` use this view, so copies decompile as `popped.raw[1] = elem->raw[1]` instead of casts.
  - **Locals and prologue slots:** locals in the four Exec routines are typed (`elem`, `popped`, `stack`, `stackPtr`, `err`). In 322 routines the prologue slots are named `savedA5` (-8(a6)) and `frameMarker` (-4(a6), the Signal marker).
- **Value routines and runtime** (`MacAPLRuntime`):
  - **Value routines:** `PushValue`/`PopValue`/`PeekValue`/`PopAndDispose`, `NewValue(&h, name, APLType, rank, count)`, `DisposeValue`, `DisposeIfTemp`, `ValueCount`, `GetBit`/`SetBit(BitMap *, index)` and `AppendData` have real prototypes, and the locals of the value-stack routines are typed.
  - **Runtime helpers:** the Consulair helpers in CODE 1 have their register interfaces:
    - `_GETBITS`/`_SETBITS` (A0 base, descriptor word)
    - `CtoPStr`/`PtoCStr` (D0, result in A0)
    - `pbCall(D0 pb, D1.b async, D2.w trap, D3.w selector)`
    - float to integer `_X2L` etc. (A0 = &x → D0), integer to float `_L2X` etc. (D0, A0 = &dst; A0 preserved)
    - `_NEGx` (A0 → A1)
    - `CatchSignal`/`Signal` (setjmp/longjmp; `Signal` never returns)
  - **Divide result:** `LDIVS`/`LDIVU` return `DivResult {quot (D1), rem (D0)}`, so remainders show up (e.g. `_BitTst(bp, q.rem)`).
  - **SANE wrappers:** `SqrtX`, `LnX`, `ExpX`, `SinX`…, `XpwrY`, `XpwrI`, `ScalbX`, `CopySignX`, `RandomX`, `PiX`, `InfX` and `Dec2X` take the extended argument by value on the stack, followed by the result pointer; the caller pops.
  - **Effects:** each helper group has its own convention listing exactly which registers it changes (`__consulair_fp/_str/_pb/_sane/_sig/_scan`).
  - **APLError:** 180 routines return `APLError`. They are listed in `ghidra/error_routines.json`, which `Converted/tools/find_error_returns.py` finds from the decompiled C; inferred parameters were committed first.
- **Symbol tables** (`MacAPLSymTab`):
  - **`SymbolTable`:** an `APLValue` header, then `count` and `SymEntry entries[]`, each `{value, key}`. The key is the first 4 name bytes, big-endian, upper-cased for `⎕` names; entries are sorted by key, then by the rest of the name.
  - **`FunctionValue`:** `locals`, `header` and `lines[]`.
  - **`HandleVector`:** the common layout of workspaces and functions, used for lookup contexts.
  - **`Workspace.symbols`** is a `SymbolTableHandle`.
  - **Prototypes and locals** are applied to `SymTabSearch`, `LookupName` (dynamic scope), `DefineName` and `RemoveName`.
  - **Flag names:** `ValueFlags`/`ValueFlags2` have zero members (`vfNone`, `vf2None`), and bit `$02` of `flags2` is `vf2NoValue`.
  - **`_SETBITS`:** its convention changes only D7, and its value is a byte.
- **Character classes** (`MacAPLCharClass`):
  - **`gCharClass`** (A5-$44E) is `CharClass[256]`. The bits are `ccNameStart`, `ccNameChar`, `ccNumberStart`, `ccNumberChar`, `ccMonadic`, `ccDyadic`, `ccScalar`, `ccBlank`, `ccMonadicOperator`, `ccProductOperator`, `ccLeftOperand`, `ccRightOperand` and `ccBracket`, plus `ccUnused8000`, which is set on 11 functions but never tested.
  - **`gKeyMap`** (A5-$24E) is `uchar[256]`.
  - **`IsValidAPLName(uchar *name, int len)`** returns -1 or 0.
  - **`CmdEditObject`:** its name buffer is a `Str255` (`objName`).
- **System names** (`MacAPLSysNames`):
  - **`APLValue.sysId`** is a `SysNameId` enum: `sidIO`, `sidIO_Set`, …, `sidPORTS_Set`, plus `sidUnnamed1D`, an id pair with no name in the table.
  - **Dispatch:** `CallSystemName(APLValueHandle value, int assign)` calls `handler[sysId + assign](value)` through a `SysHandler` pointer; a signature override is attached to the `jsr (a0)` at `$80F26`.
  - **Handler names:** the 69 handlers are named `QuadXX_Get` / `QuadXX_Set` (variables) or `SysXX` (functions), and their jump-table thunks `jt_<handler>`.
  - **Name strings:** `strSysNames` (`$2B18EE`) is the pool of `⎕`-name strings; NewWorkspace passes each one to `NewValue` (the first is `⎕XLOAD`).
  - **Override fix:** `MacAPLThunks` once attached jump-table call overrides to computed `jsr (a0)` calls (in `CallSystemName` and `CallDyadicPrim`). It now only touches `jsr`/`jmp d16(a5)`; the 85 wrong overrides were removed.
- **Type conversions** (`MacAPLConvert`):
  - **Layout:** CODE 16 holds one "convert to type T" routine per `APLType`, in type order: `ObjToChar`, `ObjToInteger`, `ObjToFloatInPlace`, `ObjToByteBool`, (`TokenizeLine` for type 5), `ObjToNested` … `ObjToPict`, `ObjToPictureBitmap`, `ObjToPackedBool`, plus `ObjDeepCopy`.
  - **Prototype:** all of them are `APLError ObjToX(APLValueHandle *value)`. The parameter is in/out: when a conversion is needed, `*value` is replaced by a new temporary copy and the original is not freed, so callers keep both and `DisposeIfTemp` the copy.
  - **`TokenizeLine`:** `APLError TokenizeLine(APLValueHandle *line)`, with named locals (`tokens`, `n`, `parens`, `brackets`, `litStart`, `constant`, …) and its marker bytes `tokNameMark` (`&`), `tokPadMark` (`@`), `tokConstMark` (`%`) and `tokCommentMark` (`⍝`).
  - **Unconvertible types:** types 1 and 6–12 cannot be converted to; those routines only accept values already of that type, and nothing calls them.
- **Value data views** (`MacAPLValueViews`):
  - **The views:** `APLScalar` (header, then a union `v {i, x, c}` at +$10) and `APLVector` (header, `len` at +$10, a union `data {i[], s[], c[], x[], h[]}` from +$14), each with a handle typedef.
  - **Where they apply:** the parameter and handle copies (`orig` = the D0 spill, `conv` = the `ObjToInteger` copy) of 17 CODE 23 hooks, so accesses read `(*orig)->v.i`, `(*value)->len` and `(*value)->data.i[k]`.
  - **Not covered:**
    - `⎕PICT`'s reads use offsets computed from the rank.
  - **`⎕CLIPBOARD` read:**
    - **Value:** an `APLClipboardValue` union: a picture as an `APLBitMatrix` (`rows`, `cols`, `map`: the BitMap, then the bits, a `$26`-byte prefix) or text as an `APLVector`.
    - **Globals:** `gClipboardState` is a `ClipboardState` enum (`csUnknown`/`csText`/`csPicture`), and `gPrivScrap` a `PicHandle`.
    - **Locals:** `rows`, `rowBytes` and `offPort` are named.
    - **Still generic:** the BitMap header is written through a rank-computed offset.
  - **`⎕PICT`:** `TaskRecord.quadPICT` is a `QuadPictSpec` (`top`, `left`, `height`, `width`, and the never-read `unused4`/`unused5`). The picture window global is `gPictWindow`, formerly `gDragOnlyWindow`.
  - **`⎕CLIPBOARD` assign:** `QuadCLIPBOARD_Set` takes the same union, extended with `APLPictValue` (`rows`, `cols`, `pic`: the PicHandle). Its locals are `cur` (converted in place), `original`, `bitsOrLen`, `err` and `offPort`.
    - `⎕TS` indexes elements from 1.
    - 10-byte `extended80` copies come out as three moves.
    - SANE compares return only in the condition codes.
- **Token bytes** (`MacAPLDisplay`): `TokenByte` (1 byte) names the bytes of a tokenized line that the code treats specially: `tokConst` `%`, `tokName` `&`, `tokPad` `@`, `tokComment` `⍝`, `tokLParen`/`tokRParen`, `tokLBracket`/`tokRBracket`, `tokAltLParen`/`tokAltRParen` ($83/$84), `tokLabel` `:`, `tokSemicolon`, `tokAssign` `←`, `tokBranch` `→`, `tokQuote` (input only), and the output characters `tokCR`, `tokSpace`, `tokHighMinus` (`¯`) and `tokRho` (`⍴`), and `tokBackspace` ($08, keyboard input). Any other value is an APL-font character. `PutChar` is `APLError PutChar(TokenCode token)`, so its calls read `PutChar(tokCR)`, `PutChar(tokSpace)` etc. `TokenCode` is the same set widened to 32 bits, for zero-extended register copies (PrintFunctionLine's `ch`). `gScanPtr` is a `TokenByte *` and `gScratchByte` a `TokenByte`, so InterpStep's dispatch reads `gScratchByte == tokAssign` etc.; `TokenizeLine`'s `ch` is a `TokenByte`.
- **`DisplayValue`** (`MacAPLDisplay`): its locals are named (`value`, `elem`, `v`, `err`, `count`, `cols`, `rowsPerPlane`, `row`, `colWidth`, `numStr`, `digits`, …; slots the compiler reuses are named for both uses), and its comment summarizes how each type is printed. `DumpSymbolTable(SymbolTableHandle)` is typed. `PrintFunctionLine` is `int PrintFunctionLine(TokenByte *tokens, int len, int caretPos)`; it returns the display column of byte position `caretPos` (for ReportAPLError's caret), and its locals are named (`p`, `end`, `column`, `caretLeft`, `constant`, `capture`, …). `FormatExtended` (`MacAPLFormat`) has its real prototype:
- **Text output and line input** (`MacAPLText`): `PutChars` is `APLError PutChars(TokenByte *text, int len)`; it calls `PutChar` for each byte and always returns `errNone`. The constant strings it prints are `TokenByte` arrays with names: `strBoolOne`/`strBoolZero` (` 1`/` 0`), `strVRHeader`, `strLinePad`, `strVRClose` (∇ listings), `strErrLBracket`/`strErrRBracket`/`strSixBlanks`/`strCaretCR` (error reports) and `strCRSixBlanks` (object listings). The Pascal-string buffers whose length byte callers pass to `PutChars` are `Str255` locals: `objName` (CmdPrintObjects), `lineText` (ReportAPLError), `dateText` (LoadWorkspaceFile). Line input: `int ReadLineChar(APLVectorHandle line)` (returns −1 when CR ends the line), `TokenByte GetInputChar(void)` and `int InputAvailable(void)`.
- **Error report** (`MacAPLErrorReport`): `void ReportAPLError(APLError err, APLValueHandle line, int pos)`. InterpStep passes `gLastError` and `gErrFrame`'s handle and pos, CmdEditObject passes `(err, 0, 0)`, but `line` and `pos` are overwritten before they are read: the function finds the line again on the exec stack. Steps: dispose the value stack; set `⎕EN`; empty `⎕DM` and capture output into it (outputMode 6); walk the exec stack, popping locked functions (the error becomes `errDomain` unless it's a system function) and suspending the first unlocked function frame (pos = −1); print STR# 339[err] (1–36), `NAME[n] ` or 6 blanks, the line through `PrintFunctionLine`, and the caret (columns 0–99 only); trim `⎕DM`; then run `⎕ALX` (attention, when non-empty) or `⎕ELX` as an `ecLatent` item, or else display `⎕DM`. Errors are printed silently for `errStopPoint` (only `NAME[n]`). Locals: `errCode`, `shownLine`, `caretPos` (the spilled arguments), `status`, `lineNo_or_indent`, `fnName`, `quadVar` (⎕EN then ⎕DM), `latentExpr`, `savedOutputMode`, `savedCapture`. The name strings are labelled `strQuadEN`, `strQuadDM`, `strQuadALX`, `strQuadELX`. `ShowErrorAlert(char *message)` (ALRT 337) and `int TECurrentColumn(TEHandle te)` are typed.
- **Low memory** (`MacAPLApplyMacTypes`): all 17 low-memory globals the code accesses are named and typed. That includes `Key1Trans` (`$29E`, `byte *`, from the Consulair SysEqu) and `SwitcherGlobals` (`$282`, `SwitcherInfo *`, inferred). Auto-analysis had also turned struct displacements (`(0x10,A0)`), immediates (`#$400`) and stack operands into fake low-memory references with `DAT_` labels. The script now deletes them (41 references) and keeps only absolute-short accesses. The functions that use them are named: `SetSwitcherBackground`, `BeepEvery64Seconds` (both have no callers), `SetKey1TransFlag` (JT43) and `ClearKey1TransFlag` (JT55).
- **Interpreter** (`MacAPLInterp`): `InterpStep` has a step-by-step comment. A function value is `APLFunction` (`hdr`, `count` = lines + 2, `locals`, `header`, `lines[]`), and its locals are a `LocalsList` of 8-byte `LocalEntry {var, unknown4}`. On a local's variable, `vfFnRightArg`/`vfFnLeftArg`/`vfFnResult` mark the header names and `vfLocked` marks a label. `ExecItem.pos` is a union `ExecPos` (`n`; `w.hi`/`w.lo`; `op.right`/`op.left`), which removes most of the split-word noise (69 → 16 `CONCAT22`s). Typed A5 globals: `gCallFn` (`APLFunctionHandle`), `gLeftArg`/`gRightArg`, `gLocalsList`, `gLocalsIter`, `gFrameDepth`, `gTmpHandle`, `gScanCount`, `gCurCharClass`, `gArgCount`, `gMasterCount`. Prototypes: `HasLeftOperand(TokenByte *p)`, `ObjCopyIntoVar(src, dst)`, `CallMonadicPrim`/`CallDyadicPrim(TokenByte prim)`.
- **Function compiler** (`MacAPLCompile`): `APLError CompileFunctionText(APLValueHandle text, APLFunctionHandle *fnOut, int *errLine, int *unused)`. Called by `SysFX` (char matrix) and `CloseEditWindow` (CR-separated vector). `SysFX` (`⎕FX`) has a comment and named locals (`arg`, `fn`, `result`, `err`, `errLine`, `nameLen`). On success it returns the function's name; on a definition error it returns the failing line number. It creates each header name and local as a char-scalar variable with `vf2NoValue|vfSystem` (plus `vfFnResult`/`vfFnLeftArg`/`vfFnRightArg`) in `fn->locals`, and each label as an int scalar holding its line number (`vfLocked|vfSystem`). `fn->header` is a plain handle: `[len]result [len]left [len]right` followed by the `;locals` text. Each line is tokenized and appended to `fn->lines`. Locals are named (`p`, `end`, `left`, `width`, `start`, `len`, `lineNo`, `hdrState`, `resultName`/`leftName`/`fnName`/`rightName`/`localName` with their lengths, …).
- **DefineName** (`MacAPLSymTab`): its comment now covers the whole procedure: lookup through `LookupName`; insert at the index of the last table searched (the globals for context 0 or a function context); or replace and `DisposeValue` the old object. When the old object had no value, the new one inherits its `sysId` and flag bits, and that copy has a bug (see ANALYSIS.md).
- **Assignment** (`MacAPLAssign`): `APLError AssignName(char *name, int len)` has a comment and named locals (`value`, `var`, `table`, `index`, `err`, `savedSysId`, `cName`). Order of checks: `⎕←`/`⍞←`; LookupName; locked → silently ignored; function → SYNTAX; system name → get hook; picture variable → redraw or close the window; otherwise a new global; then the system name's set hook; then `ObjCopyIntoVar`. `ObjCopyIntoVar(src, dst)` has a comment and named locals (`srcArg`, `dstVar`, `d`, `savedBits`): it's a shallow copy that keeps the target's name, `sysId` and six flag bits. `DisposeValue` and `DisposeIfTemp` have comments covering what each type owns. `NewValue` (sizes, the bitmap header taken from `gScalarExtent`, names and `$EF` → hidden, per-type children; named locals), `PopValue`, `PushValue`, `SetValueCount`, `AppendData` and `PopAndDispose` have comments, and `gElemSize` (A5-$45E) is a typed 16-byte table; `ObjDeepCopy` has a comment too, and `CollectIndexList` has a comment and named locals (`marker`, `err`, `list`, `elem`). `BuildIndexList` is renamed `BuildIndexList_Dead`: dyadic `;` can't be reached, because `;` lists are built by `CollectIndexList`.
- **Editor commit** (`MacAPLEditor`): `APLError CloseEditWindow(int editIndex)` has a comment and named locals (`te` as a `TERec *`, `ownerTask`, `item`, `text`, `err`, `errLine`). It needs an `ecWaitVarEditor`/`ecWaitFnEditor` item on top of the exec stack. A variable gets the TE text in place; a function is compiled and defined (on a compile error the bad line is selected and ALRT 349 shown). Then the wait item is marked done (`b = $FF`) and the window closed. `CmdEditObject` (the Edit Object dialog, DLOG 331) has a comment and named locals (`dlg`, `front`, `obj`, `radioFunctions`/`radioVariables`, `showFunctions`, `itemHandle_or_err`, …), and its filter glue at $E08AA is named `EditObjectDlgFilterGlue`. `APLError OpenEditWindow(APLValueHandle obj)` has a comment and named locals (`w`, `viewRect`, `destRect`, `item`, `title`, …). It fills the editor by capturing `DisplayValue` into the TE text (outputMode 6, no `⎕PW` wrap) and pushes the editor-wait item. `SysEDIT` (`title ⎕EDIT text`) has a comment and named locals (`text`, `titleVal`, `title`, `err`).
- **New workspace** (`MacAPLWorkspace`): `NewWorkspace` has a comment listing the 48 system names it creates, with their types, flags and defaults (`⎕IO` 1, `⎕PP` 10, `⎕PW` 75, `⎕TT` 60, `⎕CT` ≈1.42E¯14, `⎕RL` 16807, `⎕SF` `⎕:` + CR + 6 blanks, …). The `⎕CT` constant at $2B19EE is commented. `APLError NewWorkspaceTask(WorkspaceHandle *wsRootOut, ConstStringPtr title)` has a comment and named locals (`ws`, `w`, `buf`, `destRect`, `viewRect`, `err`): it builds the workspace value, the session window with its TE and scroll bars, the input queue, output buffer and `$Wst` input line, and resets the task fields.
- **Primitives** (`MacAPLPrims`): `PrimReshape` (dyadic `⍴`) has a comment and named locals (`shape`, `data`, `result`, `shapeCursor`, `dst`, `total`, `n`, `i_or_chunkBytes`). `ObjToInteger` (comment with its float test), `DyEqual(ScalarKernelArgs *args)` and `ScalarKernelLess(ScalarKernelArgs *args)` (the `=` and `<` kernels; comments with their tolerance tests), `ScalarDyadic(TokenByte prim)` and `SelectScalarKernel(args, kernelOut, elemSizeOut, prim)` (with the new `ScalarKernelArgs` block: result/left/right type, data, index, step, count; named locals `left`, `right`, `result`, `args`, `kernel`, …), `CallDyadicPrim` (comment with the full character → handler table: scalars go to `ScalarDyadic`, 16 structural primitives through the jump table, everything else SYNTAX), `PrimCatenate` / `PrimCatenateFirst` (now `APLError (void)`: they return `CatenateAlongAxis(-1 / 0)`'s error; `⍪` is char $F8 → JT317), `CatenateBitMatrices(left, right, axis, resultOut)` (CopyBits path; named locals `rows`, `cols`, `resultType`, `leftBits`/`rightBits`/`resultBits`, `port`, `rect`), `CatenateAlongAxis(int axis)` (named locals `left`, `right`, `result`, `leftChunk`/`rightChunk`, `leftStride`/`rightStride`, `rows`, …), `ObjToFloatInPlace` with `IntToFloatInPlace`/`ByteBoolToFloatInPlace` (typed `APLError f(APLValueHandle value)`, comments), `ObjToByteBool` (named locals `src`, `bools`, `dst`, `r`, `oneMinusCT`, …) and `ObjToPackedBool` has a comment and named locals (`src`, `bits`, `bitmap` as a `BitMap *`, `port` as a `GrafPort`, `x`, `count`, `bitIndex`, …).
- **Leftovers** (`MacAPLLeftovers`, runs last): the program now has no `FUN_`, `JTnnn` or `jt_JTnnn` names and no `DAT_` labels in the A5 world or on code constants. Functions: `DoDiskEvent`/`DoDriverEvent` (JT51/JT49, both empty), `ObjectListDlgFilter` + glue, `ScrollStepAction` + glue, `PrSetErrFromResErr`, the shared exits `DyEqualReturnOK`/`DyNotEqualReturnOK`/`ReturnErrNone_120A26`, and the unreferenced `RemX`, `ReturnZeroPascalGlue`, `NewWindowTE`, `PrinterToPoints`, `MemEqual`, `StubNotAvailable1`–`4`. Jump-table thunks are named after their targets; JT78 (→ `RemoveName`) and JT108 (→ `TEToScrapGlue`) had never been disassembled and now are. Globals: `gPrintLine`, `gPrintColumn`, `gPrintCharsPerLine`, `gClipVScroll`, `gClipTE`, `gClipFlag`, `gRefScroll`, `gRefTE`, `gRefFindPos`; `gVRNumberLines` is renamed `gPrintPortOrVRFlag` (it is also the printer port). Code constants are typed: SANE `extended80` values (`kOneX_…`, `kZeroX_…`, `kHalfX`, `kQuarterX`, `kSixtyX`, `kMaxLongX`, `kFactorialLimitX` = 12!, `kInfX`, `kNaNX`, `kQuadRLDefaultX`, `kQuadCTDefaultX`), the `⎕SI` pieces (`strSI…`), the `⎕` names LoadWorkspaceFile restores (`strWsQuad…`), `strPrintDriver`, `strPorts…`, empty strings, and `gPrPicFileSavedRegs`. References that auto-analysis made from immediates to addresses without memory are removed.
- **Kernels and types** (`MacAPLPrims`, `MacAPLTypePass`): all 21 scalar kernels are `APLError f(ScalarKernelArgs *args)`, and the comparison, arithmetic, indexing, `⍳`, `∊` and `↑` routines have comments with their exact tests. `MacAPLTypePass` (runs last) sets 123 `undefined` return types from how callers use D0 (93 void, 17 int, 12 short, 1 char) plus 11 by hand, and names the remaining `param_N` arguments by type. The 23 functions still `undefined` are runtime internals and unused glues without callers. The headline bugs are summarized in `Extracted/MacAPL/bug-summary.html` (published as a private page).
- **Declaration audit** (`MacAPLDeclFix`, runs last): every Consulair-framed function's parameter count now matches the argument registers its prologue saves (`movem.l D0–Dn`). The exceptions are three register-form helpers (`DisposeValue`, `ElementPtr`, `GetBit`) and `QuadPORTS_Set`, which keeps the common handler signature. The type pass had locked 35 signatures with zero parameters; they were unlocked, re-inferred and committed, and seven were declared by hand (`RectMinusScrollBars`, `ListHasSelection`, the NBP/ATP calls, `ReturnZero`). `NetOpen` takes one argument, `GetBit` returns `int`, `_HideWindow`/`_EnableItem` have trap prototypes, and `CopyScalarConvert` takes `ScalarKernelArgs *`. No `void` function has callers that read D0, and no return type is narrower than its callers' use. No duplicate or low-confidence function names remain. Globals: all 2120 sized accesses into the A5 world and low memory were checked against the field type they hit. The only mismatches are struct copies done with longs, which are expected. The 18 globals that had a name but no type are now typed (`gCurTask`, `gCurEdit`, `gHitPart`, `gNoKeyFile`, `gLinesPerPage`, `gPageNo` short; `gScalarExtent`, `gOpenWSCount`, `gNetKind`, `gMenuChoice` int; `gPrintTime` uint; `gPrintFlags` ushort; `gDAMenuState` byte; `gPictBitmap` APLValueHandle; `gRefFindStr` Handle; `gListingHeader` StringHandle; `gPrintPortOrVRFlag` GrafPtr).
- **Stack locals** (`MacAPLLocalsMath`, `MacAPLLocalsBool`, `MacAPLLocalsKernels`, `MacAPLLocalsStruct`, `MacAPLLocalsMisc`, run after `MacAPLDeclFix`): the 64 functions that still had six or more `local_xx`/`xStack_xx` names now have every A6-frame slot named and typed (10-byte SANE temporaries as `extended80`, the kernels' saved `ScalarKernelArgs *` as `argsSave`/`argsCopy`, reused slots with combined names such as `count_or_axis`). What remains are slots below the frame, which the code uses for pushed SANE/trap arguments. `MonReciprocal` and `QuadQuad_Set` are named in `MacAPLPrims`. `QuadQuad_Set` failed to decompile ("Could not finish collapsing block structure") until `MacAPLOpenQuestions` put a RETURN flow override on its branch to the shared epilogue.
- **Bug comments** (`MacAPLBugComments`, runs after the locals scripts): 41 routines whose bugs the two locals passes found have full comments that state each bug with its address. Among them are `PrimDyadicDrop`, `MonCeiling`, `DyEqual`/`DyNotEqual`, `OpInnerProduct`, `OpReduce`, `PrimReverse`, `PrimDyadicTake`, `PrimExpand`, `PrimMonadicNot`, `MonRoll`, `CmdCopyObjects`, `SysSTOP`/`SysTRACE` and `LoadWorkspaceFile`/`WS_ReadValueTree`. The decompiled C now says what `ANALYSIS.md` says.
- **Remaining locals** (`MacAPLLocals2Runtime`, `MacAPLLocals2UI`, `MacAPLLocals2Values`, `MacAPLLocals2System`, run after `MacAPLBugComments`): the other 161 functions with auto-named locals now have their frame slots named and typed. The C/SANE runtime stubs share their tails' frames (`result`, `xCopy`). Arguments copied by the prologue are named `…Arg`. File Manager and printing blocks are typed `ParamBlockRec`, `SFReply` and `DateTimeRec`. The 77 functions that still show a `local_`/`xStack_` name have it only on pushed outgoing arguments, block temporaries below the frame, or stack parameters. `MacAPLDeclFix` now declares `NBP_RegisterName(interval, count, nte)` and gives the four NBP/ATP helpers an `OSErr` return, which `NetOpen` tests.
  - **Arguments:** 7 register arguments plus 1 on the stack: `pp`, `x`, `expChar`, `general`, `digits`, `plusSign`, `spaceSign`, `keepZeros`.
  - **Result:** the sign character; the sign is not written into the text.
  - **Locals:** `dec` (Decimal), `form` (DecForm), `p`, `point`, `pointPos`, `sign`, ….
  - **Helpers:** `UIntToRadixStr` (result in A0), `StrNCopy` (strncpy, result in A0) and `SANE_X2Dec` (FOB2D) have their register interfaces.
- **Last comments** (`MacAPLRuntimeComments`, `MacAPLOpenQuestions`, run last): every function now has a comment. The 13 C start-up and SANE glue routines in CODE 1 (`__GetGlobals`, the `Signal` unwinder, the float→integer clamps, the comparisons with zero, negation, `str2dec`, `main`), the unreferenced List Manager glue at `$9019A` (now `LAddColumnGlue`) and a branch island in `DyBinomialInt` are described. `PrimBranch` states the `→N` stop-bit off-by-one and the missing range check, `DoOneEvent` says that event 9 (not `networkEvt`) raises Attention, `SetKey1TransFlag` explains the `Key1Trans+2` write, and the `TaskFlags` values `TF_02`/`TF_08` are marked unused. `QuadQuad_Set`'s branch at `$1705A4` has a RETURN flow override, so the export now decompiles all 475 functions with no failures.
- **Reconstruction fixes** (`MacAPLReconFixes`, runs last): the corrections found while rebuilding the C source. 31 prototypes are fixed: `DefineName`/`RemoveName` take a `SymbolTableHandle`, the dialog filters take `(DialogPtr, EventRecord *, short *)`, the window helpers a `WindowPtr`, the workspace reader a `ParamBlockRec *`, and six routines that were `void` return their D0. `CircleFunctionEval` has its three stack arguments (`result`, `selector`, `x` by value). `ScalarKernelArgs.unknown0C` is `dstStep`. The two zoom fields of `TaskRecord`/`EditRecord` had swapped names. `APLFunction.locals` is a `SymbolTableHandle`. A `ScalarKernel` function type is defined. Three glue functions get their real starts: `ScrollStepActionGlue` at `$132DA` (the SI Speed slider's action procedure, so it is used after all), `ObjectListDlgFilterGlue` at `$E1D0A`, and the new `CopyObjectsDlgFilterGlue` at `$E154C`.
- **LDEF 0 and PACK 0** (`MacAPLPackLdef`, runs last): the two other code resources are memory blocks of their own, `LDEF_0` at `$E00000` and `PACK_0` at `$E10000`, with resource offsets kept (so `$E10218` is PACK 0's `$218`). The resource headers and PACK 0's 26-word selector table at `$36` are typed. 87 functions (1 in LDEF 0, 86 in PACK 0) are named after `Reconstructed/src/LDEF0_textlist.c` and `PACK0_listmgr.c`: `TextListDef`, `Pack0_Dispatch`, the 26 routines as `Pack0_L…` and the helpers. All of them decompile. The entry points (`TextListDef` and the 26 `Pack0_L…` routines) have their Inside Macintosh signatures in the Pascal-stack convention `__toolboxtrap`, with the arguments, the result slot above them, and the callee popping the arguments. The internal helpers pass values in registers as hand-written asm does, so their parameters aren't typed.
- **Missing call overrides:** 512 `jsr n(a5)` sites had been disassembled while A5 was unknown and so had no jump-table reference. `MacAPLThunks` now decodes them from the bytes, which took indirect `(*_Name)()` calls from 508 down to 3.
- **Fragments removed:** 22 functions that began inside other routines (left over from the early non-returning-trap damage) were removed, and their parents regrown.
- **Decompiled C:** `decomp/CODE_n.c` and `decomp/profile.tsv` (from `MacAPLExport`) are snapshots of the decompiled C after these passes.

