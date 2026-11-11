# Group E_ui: CODE 2, 4, 5, 6, 7, 9, 11, 12, 13, 14

Legend: **[V]** verified (I read the C and/or the listing at the cited address); **[I]** inferred (strong evidence, not fully traced).
Addresses are `$nXXXX` = CODE n offset XXXX. A5 offsets are written `A5-$xxx`.

## 1. Overview

These segments make up the Macintosh user-interface layer of MacAPL. They also hold the core value/stack helpers that every other segment uses (CODE 5).

- **CODE 4** is the menu dispatcher `JT57` (MENU 317–320 → handler routines). It also has window activate/deactivate (`JT53`/`JT56`), grow and zoom relayout (`JT59`, `JT52`), the function-editor line-number gutter (`JT60`), and the APL error reporter (`JT54`), which builds ⎕EN/⎕DM and runs ⎕ELX/⎕ALX.
- **CODE 2** is `AdjustMenus` (`JT45`, enables items by front-window kind) and `ExportScrap` (`JT47`).
- **CODE 5** is the low-level runtime:
  - value allocation and freeing (`JT78`/`JT81`): the 16-byte value header plus a dimension vector.
  - element count and element pointers, resizing.
  - the per-workspace value stack (`$Wos`) and execution stack (`$WSI`, 12-byte items).
  - symbol-table lookup, insert and delete (`$Wsy`).
  - session-window character output with ⎕PW wrapping and output redirection (to the session TE, a capture handle, or the printer).
  - creating a new workspace task with its session window (`JT74`).
- **CODE 6** is File▸Close (`JT89`): it dispatches on window kind and closes a workspace or an edit window. Closing an edit window commits the edited function or character vector.
- **CODE 7** is printing: Print Text and Print Objects, the page layout engine and the progress dialog.
- **CODE 11** is Page Setup, Page Format, Quit, and date/time formatting.
- **CODE 13** is the Edit menu (Undo, Cut, Copy, Paste, Clear) and the APL Clipboard window.
- **CODE 14** is the Commands menu:
  - the State Indicator window, which updates live and has a speed slider.
  - the Edit Object dialog and opening edit windows.
  - the Copy, Lock, Hide and Expunge object-list dialogs (List Manager).
- **CODE 9 and CODE 12** are pure library glue:
  - CODE 9: GetIndString, NumToString/StringToNum, SFGetFile/SFPutFile, TEFromScrap/TEToScrap, IUDate/TimeString, and every List Manager `_Pack0` call.
  - CODE 12: the standard Apple PrLink glue (PrOpen/PrClose plus the PDEF-dispatched Pr* calls).

**Free-version mechanism (key finding).**
- At launch, CODE 10 `$005E` calls `OpenResFile("MacAPL Key")` (pstring at `$103C4`).
- If the file is missing, the global `A5-$1286` is set to −1; otherwise it is set to 0. [V]
- When the key file is present it is open in the resource chain. So it almost certainly supplies the missing **CODE 47** (Save = `JT334`, Save As = `JT333`) and the missing **ALRT 326**, the "Save before closing?" alert (DITL 327 "Chg" exists, ALRT 326 does not). [I, strong]
- Without the key file:
  - Save and Save As are disabled at launch (CODE 10).
  - `JT45` keeps them disabled.
  - `JT57` returns error **31** ("Not available in the runtime version").
  - `CloseWorkspace` never asks to save.

## 2. Per segment

### CODE 2 (UI helpers)
- `JT45 $200A4` **AdjustMenus** [V]. It is called from CODE 1 before `MenuSelect`/`MenuKey` ($128C2, $13352) and works from `FrontWindow` and `windowKind` (+$6C).
  - **No window:** File New/Open enabled; Close/Save/SaveAs/PrintText/PrintObjects disabled; Edit Undo/Cut/Copy/Paste/Clear/SendToBack disabled; Commands item 4 (Edit Object) disabled.
  - **Any window:**
    - Close is enabled.
    - Send to Back is enabled only if the window's `nextWindow` (+$90) ≠ 0.
    - New/Open are enabled only if `A5-$868` (number of workspaces) < 4.
  - **kind $80 (session):**
    - Save/SaveAs are enabled only if `A5-$1286 == 0` (key file present).
    - Edit Object is enabled only if `task+$12A == -1` (no edit window open for this workspace).
    - Print Text and Print Objects are enabled; Undo is disabled; Cut/Copy/Paste/Clear are enabled.
  - **$81 (clipboard) and $83 (reference):** Print Text is enabled.
  - **$82 (SI) and $86 (picture):** Print Text is disabled.
  - **$84/$85 (edit windows):** Save/SaveAs are disabled; Print Text, Print Objects and Undo are enabled.
  - **Default (a DA):** the Edit items are enabled for `SystemEdit`.
- `JT47 $20030` **ExportScrap** [V]. Scrap state `A5-$11D6`:
  - 1 (APL text in TEScrap) → `ZeroScrap` + `TEToScrap` (`JT107`).
  - 2 (picture in handle `A5-$11DA`) → `ZeroScrap` + `PutScrap('PICT')`.
  - Afterwards it sets the state to 0.
  - It is called from CODE 1 around DA activation and suspend ($12684, $12844).
- `JT46 $20020` returns 0. `FUN_00020000` is a Pascal-convention wrapper around it with no references (dead code, or a callback stub). [V]

### CODE 4 (menus, windows, error report)
- `JT57 $40000` **DoMenuCommand(menuResult)** [V]. The full mapping is in the table below. It ends with `HiliteMenu(0)` and returns an APL error code; the caller acts on it.

| Menu | Item | Handler |
|---|---|---|
| 317 Apple | 1 About | `GetResource('APLi',0)`; the 3 longs after the pstring go through NumToString to ^0 ^1 ^2, ^3 = "" (`$41B0C`); `Alert(314)` |
| | 2 APL Reference | `JT292` (CODE 24) |
| | ≥3 | `GetMenuItemText` + `OpenDeskAcc` |
| 318 File | 1 New | `JT322`, then `ShowWindow(task+4)` |
| | 2 Open… | `JT326` |
| | 3 Close | `JT89` (CODE 6) |
| | 4 Save | `A5-$1286==0` ? `JT334` (**CODE 47, missing**) : return **31** |
| | 5 Save As… | `A5-$1286==0` ? `JT333` (**CODE 47, missing**) : return **31** |
| | 7 Page Setup… | `JT133` (CODE 11) |
| | 8 Page Format… | `JT134` (CODE 11) |
| | 9 Print Text… | `JT90` (CODE 7) |
| | 10 Print Objects… | `JT92` (CODE 7) |
| | 12 Quit | `JT132` (CODE 11) |
| 319 Edit | 8 APL Clipboard | `A5-$11CA==0` ? `JT150` (show) : `JT147` (hide) |
| | 10 Send to Back | `SendBehind(FrontWindow, nil)` |
| | DA front (kind<0) | export scrap first (as `JT47` does), then `SystemEdit(item-1)`; if handled, `JT149` (refresh the clipboard window) |
| | 1 Undo | `JT152` (CODE 13) |
| | 3 Cut | `JT154` |
| | 4 Copy | `JT153` |
| | 5 Paste | `JT151` |
| | 6 Clear | `JT148` |
| 320 Commands | 1 State Indicator | `task+$12E==0` ? `JT156` (open SI) : `JT163` (close SI) |
| | 2 Interrupt Execution | return **13** (Attention Signaled) |
| | 4 Edit Object… | `JT155` |
| | 5 Copy Objects… | `JT164` |
| | 6 Lock Objects… | `JT160` = `ObjectListCommand(4)` |
| | 7 Hide Objects… | `JT161` = `ObjectListCommand(5)` |
| | 8 Expunge Objects… | `JT157` = `ObjectListCommand(3)` |

- `JT59 $4049A` **RelayoutWindow(win, newSize)** [V].
  - It is called after GrowWindow and ZoomWindow (CODE 1 $12980, $129D2, $12A06).
  - It erases and invalidates the window, does `SizeWindow` when the size ≠ 0, then repositions the scroll bars and the TE for the window kind.
  - Kinds handled: $80 (via refCon → task), $81 (clipboard), $83 (reference, vertical bar only), $84/$85 (via refCon → edit record).
  - Last it applies `TEScroll(-hValue, -vValue)` and `DrawGrowIcon`.
- `FUN_000407a2` **PlaceVScrollBar(win, ctl)**: `MoveControl(right-15, top-1)`, `SizeControl(16, height-13)`. [V]
- `FUN_000407fc` **PlaceHScrollBar(win, ctl)**. [V]
- `FUN_00040f18` **ResizeTE(win, hTE)** [V]:
  - `destRect` = `viewRect` = portRect minus the 15-px scroll bars, with a 4-px left inset.
  - For a function editor (kind $84) it adds a 32-px left gutter for line numbers.
  - Then `TECalText`.
- `FUN_00040eac` shrinks a rect by 15 on the right and bottom. `FUN_00040edc` makes a `TENew` from that rect (no callers). [V]
- `JT52 $40858` **ToggleZoom** [V]. It handles the zoom box by hand (it is called from CODE 1 after `sub_32F0` = TrackBox).
  - It finds the window (`A5-$1264`) among the workspace windows (`task+4`) or the edit windows (`edit+$14`).
  - The window is hidden with `ShowHide(false)`.
  - **Zoomed bit clear** (task flag +$198 bit $20, or edit flag +$D0 bit $40): it saves the user rect (task +$11E..+$126, edit +$B8..+$C2), moves and sizes the window to the screen rect `A5-$120A..-$1204`, and sets the bit.
  - **Zoomed bit set:** it restores the saved rect and clears the bit.
  - Then it relays out the scroll bars and TE, `TEScroll`s, calls `ShowHide(true)` and returns −1.
- `JT60 $40D94` **DrawFnLineNumbers(hTE)** [V].
  - It erases the 32-px gutter of the function-editor window (`TE.inPort` +$52).
  - It counts lines (`nLines` +$5E, +1 if the text ends in CR).
  - For each line it draws `[n]` at TE line height; at line 0 and after the last line it draws char $A9 instead (this must be ∇ in the APL font).
  - It is called after edits in kind $84 windows (CODE 13 Cut/Paste/Clear; CODE 1 TEKey on CR or BS).
- `JT54 $40F8E` **ReportAPLError(code, fnHandle, lineNo)** [V], called from the interpreter loop (CODE 1 `FUN_00010ab2`) and from `JT155`.
  1. It pops the value stack until it is clean.
  2. It stores `code` into ⎕EN: `JT65` lookup of "⎕EN" (`$41B0D` = C2 'E' 'N'), field +$10.
  3. It looks up "⎕DM" (`$41B11`) and redirects output: `task+$AC` = 6 (capture mode), `task+$D0` = the ⎕DM handle. This way `JT69`/`JT80` write the message into ⎕DM.
  4. It walks the exec stack ($WSI) to find the innermost function frame (item code ≥0 and not flag $20) and its line.
  5. It clamps the code to 1..36 and takes the message with `GetIndString(STR# 339, code)`.
  6. **Workspace window** (the task value has type 9, `+$C` == 9):
     - It writes the message and CR, unless the code is 32 (⎕STOP).
     - Then it writes the function text `name[line]` followed by `"  "`.
     - Then the formatted line (`JT328`), with a caret line made of spaces plus `$41B22` = BC 0D (the caret in the APL font).
  7. **Otherwise:** `FUN_00041654` puts the message in `Alert(337)` (DITL 338 "^0^1^2^3", text in ^3).
  8. It restores the output mode and the capture handle, then picks the latent expression:
     - code 13: ⎕ALX ("ALX", `$41B25`), falling back to ⎕ELX if ⎕ALX is empty.
     - otherwise: ⎕ELX ("ELX", `$41B2A`).
  9. **If the latent expression is non-empty:**
     - It parses it (`JT170`) and pushes it as an exec item (code −2).
     - It records the exec item in the task (+$182/+$186/+$18A).
     - It sets task flag +$198 bit 4.
  10. **Otherwise** it prints ⎕DM to the session (`JT67`, `JT68`, `JT327`, `JT82`).
  11. Finally it sets `A5-$1240` = $FF.
- `FUN_00041654` **ShowErrorAlert(cstr)** → `Alert(337)`. [V]
- `JT53 $416C2` **ActivateWindow** (window = event message `A5-$1282`) [V].
  - It sets `A5-$1264` and `SetPort`.
  - For kinds $80 and $82 it enables the Commands menu. It sets Commands item 1 to STR 329 "Hide State Indicator" or STR 328 "Show State Indicator", depending on `task+$12E`.
  - For other kinds it disables the whole Commands menu (item 0).
  - It does `TEActivate`, `HiliteControl(…,0)` on the window's scroll bars and `DrawGrowIcon`.
- `JT56 $41900` **DeactivateWindow**: the mirror of `JT53` (`TEDeactivate`, `HiliteControl 255`). [V]
- `JT55 $416AC` = `ClearKey1TransFlag`: clears byte `Key1Trans+2` (low-memory `$29E`). Purpose unknown; it is called from the CODE 1 event loop (JT1) and from CODE 10. [V code / purpose unknown]
- `JT58 $41AAA` **CStrLen**. [V]
- `JT61 $41AD6` **ToUpperASCII**. [V]

### CODE 5 (value runtime, stacks, symbol table, session output)
- `JT78 $50334` **NewValue(&h, cName, type, rank, n)** [V].
  - It allocates a handle of 16 + 4·rank + data bytes.
  - Data size: `n·elemSize[type]` (table `A5-$45E`). Types $D/$E use a special 16-bit-row size computed from `A5-$1234`.
  - It sets the header (see §3). The name is copied into its own handle; `name == NULL` marks the value as temporary (flag $80).
  - A name containing byte $EF sets flag $10. [I: probably the hidden/system marker]
  - Types 7/10/11 store the count in dim[0].
  - Type 8 (function) gets a child type-7 table at +$14 when n≠0.
  - Type 9 (workspace) gets three children: +$14 "$Wsy" (type 7, symbol table), +$18 "$WSI" (type 11, exec stack), +$1C "$Wos" (type 10, value stack). The strings are at `$52106`.
  - It returns 3 (WS FULL) when `NewHandle` fails.
- `JT74 $50700` **NewWorkspaceTask(&h, title)** [V]. It creates the type-9 workspace value and then sets up the task record:
  - `GetNewWindow(323, storage = task+8)`, `task+4` = the window, `windowKind` = $80, `refCon` = task index, `SetWTitle`.
  - File type `'APLw'` at +$D6.
  - The window is staggered by 20/8 px per index.
  - Input buffer handle +$B0 and output buffer +$B4, each with a 16-byte header.
  - +$B8 = a "$Wst" char-vector value.
  - `TextFont(242 APL)`, `TENew` into +$A4 (with `TE+$48` = −1), and the vertical and horizontal scroll bars into +$13A and +$136.
  - Flags +$198: bits 5, 3, 2, 6 and 7 cleared, bit 4 set.
  - Field values: +$A8 = 1, +$AC = 1, +$12A = −1, +$12E = 0, +$17E/+$180/+$18E/+$190 = 0.
  - It increments `A5-$868`.
- `JT81 $50B6E` **DisposeValue(h)** [V].
  - If `h` is the value shown in the picture window (`A5-$462`), it closes that window (`A5-$502`).
  - It frees the name handle and then frees the children by type:
    - type 5: scans for `%` markers.
    - types 6 and 10: the handle list.
    - type 7: the table pairs.
    - type 8: text and line handles.
    - type 9: the three children.
    - type 12: the pixmap.
  - Last it does `DisposeHandle`.
- `JT86` **DisposeIfTemp** (flag $80). [V]
- `JT63 $50ECC` **ValueCount(h)** [V].
  - type 12 (picture): width·height of the rect.
  - types $D/$E: rows·cols.
  - otherwise: (size − 16 − 4·rank) / elemSize.
- `JT70 $50FBE` **ElementPtr(ptr, &out, i)** [V]: `i<0` → 12; out of range → 7.
- `JT79` **GetBit(i)** and `JT85` **SetBit(i, v)** for bit-packed arrays (`_BitTst`/`_BitSet`/`_BitClr`). [V]
- `JT88 $51126` **SetValueCount(h, n)**: resizes the handle with $60 bytes of slack; `MemErr` → 3. [V]
- `JT62 $5121C` **AppendData(h, src, nBytes)**: grows the handle, `BlockMove`, and bumps dim[0] if rank 1. [V]
- **Value stack ($Wos at workspace+$1C, 4-byte handles, depth counter `task+$17E`):**
  - `JT68` **PushValue**.
  - `JT82` **PopValue** (empty → 21).
  - `JT72` **PopAndDispose**.
  - `JT64` **PeekValue(n)**. [V]
- **Exec stack ($WSI at workspace+$18, 12-byte items, depth counter `task+$180`):**
  - `JT83` **PushExec**, `JT76` **PopExec**, `JT66` **PeekExec(n)**, `JT75` **PokeExec(n)**.
  - Push, Pop and Poke call `JT158` (UpdateSIWindow) when the item code is > −10 and the SI window `task+$12E` is open. This is the live SI display. [V]
- `FUN_00051804` **SymTabSearch(table, name, len, &val, &idx)** [V].
  - It searches the sorted type-7 table: 8-byte entries {handle, 4-byte key}.
  - It compares the first 4 bytes as a long key and then the rest of the name handle.
  - Names starting with $C2 (⎕) compare case-insensitively (`JT61`).
  - It returns 0 (found), or 10 (not found) with the insertion index.
  - Value flag +5 bit 1 makes an entry count as "not found" (10).
- `JT65 $51AB0` **LookupName(ctx, name, len, &val, &table, &idx)** [V].
  - `ctx` 0 = the current workspace.
  - type 7: search that table.
  - type 8 (function): its local table first, then the workspace globals.
  - type 9: walks the exec stack for function frames (code 0, flag $40), searching each frame's local table, then the globals.
  - Any other ctx type returns **17**.
- `JT84 $51D26` **DefineName(ctx, hVal, …)**: inserts or replaces a symbol-table entry; when replacing it copies the old entry's flag bits and +$E. [V]
- `JT77 $5203C` **RemoveName(ctx, hVal)**: deletes the entry, used by Expunge. [V]
- **Session I/O:**
  - `JT69 $501E0` **PutChar(c)** dispatches on the output mode `task+$AC` [V]:
    - 1 = session: BS → `TEKey`; otherwise append to the output buffer (`JT12`). CR flushes. ⎕PW wrapping: when the current column (`JT71`) plus the pending length ≥ `task+$150`, it emits a CR.
    - 6 = capture: `PtrAndHand` into the handle at `task+$D0`.
    - 7 = printer: `JT91`.
    - Anything else returns **17**.
  - `JT80` **PutChars(p, n)**. [V]
  - `JT67` **FlushOutput**: `TESetSelect(32767,32767)` + `TEInsert` of the buffer, then `JT50` (scroll to the caret). [V]
  - `JT71` **TECurrentColumn**. [V]
  - `JT73` **InputAvailable**: if input mode `task+$A8` == 1, flush and return the input-buffer count. [V]
  - `JT87` **GetInputChar**: takes the next char from the input buffer +$B0; used by CODE 15 (⍞/⎕ input). [V]

### CODE 6 (Close)
- `JT89 $60000` **CloseFrontWindow** [V]. It clears `A5-$1240` and then works on the front window:
  - the clipboard window → `JT147`.
  - kind<0 → `CloseDeskAcc`.
  - $80 → `CloseWorkspace`.
  - $82 → `JT163`.
  - $83 → `JT293` (CODE 24, close the reference window).
  - $84/$85 → `CloseEditWindow`.
  - $86 → close the picture window and free `A5-$462`.
  - anything else → `HideWindow`.
- `FUN_00060134` **CloseWorkspace(task)** [V].
  1. It closes the workspace's edit window (if `task+$12A ≥ 0`) and its SI window.
  2. **If `A5-$1286==0` (key file present) and the dirty flag is set** (task+$198 bit $40): it puts the title in ^0 and shows `Alert(326)`.
     - Yes → `JT334` (Save, CODE 47).
     - Cancel → `A5-$1240`=$FF and return.
     - ALRT 326 is not in this file.
  3. It frees the workspace value, `TEDispose`s, disposes both scroll bars, `CloseWindow`s, frees the buffers and clears the slot.
  4. It decrements `A5-$868`.
- `FUN_0006036e` **CloseEditWindow(editIdx)** [V]. It peeks the top exec item, which must be an edit marker; otherwise it returns **17** (`$6041C`).
  - Marker −$17 (char-vector edit): it copies the TE text into the existing value and pushes it.
  - Marker −$16 (function edit):
    - It makes a char vector of the text and defines the function (`JT232`).
    - On failure it selects the offending line in the TE and shows `Alert(349)` "Can't define the function - ^0. Change line ^1…" (with `GetIndString(339, err)` and `NumToString(line)`).
    - On success it calls `JT84`.
  - Then it pops the marker, `CloseWindow`s, `TEDispose`s, clears the slot and sets the owner `task+$12A` = −1.

### CODE 7 (printing)
- **Helpers** [V]:
  - `FUN_00070000` **LineHeight** (ascent+descent+leading).
  - `FUN_0007001e` **CharWidth** (`widMax`).
  - `FUN_00070034` scales x·72/120.
- `FUN_00070054` **PrintBegin** [V].
  1. `PrOpen` (`JT144`), `PrJobDialog` (`JT103`), `PrOpenDoc` (`JT101`).
  2. It sets up the port with APL font 242, 12 pt.
  3. It saves `Time` in `A5-$121C` and starts page 1 (`FUN_000701b6`).
  4. It shows the progress dialog DLOG 340 (`A5-$123A`).
  - On a `PrError` it shows `Alert(348)` (PrErr).
- `FUN_000701b6` **PrintStartPage** [V].
  - `PrOpenPage`.
  - It computes chars/line (`A5-$121E`) and lines/page (`A5-$1220`).
  - It draws the header text (`A5-$1218`) and, when flag $80 is set, "Page n".
  - It draws a rule.
- `FUN_000702fa` **PrintEndPage** [V].
  - It draws the footer rule.
  - Flag $10: the date and time (`JT131`).
  - Flag $04: the workspace name (task+$DE, a pstring).
  - Then `PrClosePage`.
- `FUN_000703f2` **PrintNewLine** (with page break). [V]
- `JT91 $7044E` **PrintChar(c)** (output mode 7; CR = newline, wraps at chars/line). [V]
- `FUN_00070494` **PrintBuffer(base, off, len)**. [V]
- `FUN_000704ec` **PrintPicture(hVal)**: a type-12 bitmap value drawn with `CopyBits` into the printer port. [V]
- `FUN_00070168` **PrintEnd** [V].
  - `PrCloseDoc`.
  - `PrPicFile` if spooling (`prJob.bJDocLoop`, +$44).
  - `PrClose` and dispose the progress dialog.
- `JT90 $705FE` **CmdPrintText** [V].
  - It returns without doing anything unless `MonkeyLives` ($100) < 0, so it does nothing under The Monkey.
  - It picks the TE: session +$A4, clipboard `A5-$11B6`, reference `A5-$50E`, or edit +$B4; other windows → beep.
  - It prints the selection, or all the text if the selection is empty.
- `JT92 $70756` **CmdPrintObjects** (session window only) [V].
  - DLOG 339 with a List Manager list (`A5-$123E`) filled by `JT162(list, 0)`; "(empty list)" (STR 340) if there is none.
  - Filter `FUN_00070ce4`.
  - For each selected object, the format flags `A5-$1214` decide what is printed:
    - $20: name and shape.
    - $40: values.
    - $08: a new page per object.
  - Output goes through mode 7 (`task+$D0` = the printer port).
- `FUN_00070ce4` **ListDialogFilter**: a click in the user item → `LClick`, then the default button is hilited while there is a selection. Return/Enter → OK when there is a selection, else beep. Tab → item $28. [V]

### CODE 9 (library glue) [V]
| Routine | Function |
|---|---|
| `JT110` | GetIndString(dst, strListID, index) |
| `JT112` | NumToString(n, str) |
| `JT102` | StringToNum |
| `$90050` / `$90068` | SFGetFile / SFPutFile (Consulair library) |
| `$9007C` | PrintDefault |
| `JT116` | PrStlDialog |
| `JT103` | PrJobDialog |
| `$9009C` | PrValidate |
| `JT105` | PrPicFile |
| `JT101` | PrOpenDoc |
| `JT127` | PrOpenPage |
| `JT106` | PrClosePage |
| `JT121` | PrCloseDoc |
| `JT126` | TEFromScrap |
| `JT107` | TEToScrap |
| `JT115` | IUDateString |
| `JT129` | IUTimeString |

List Manager (`_Pack0`) glue:

| Routine | Call |
|---|---|
| `JT109` | LNew |
| `JT128` | LDispose |
| `$9019A` | LAddColumn |
| `JT111` | LAddRow |
| `$901BE` | LDelColumn |
| `JT104` | LDelRow |
| `JT118` | LAddToCell |
| `$901EA` | LClrCell |
| `JT123` | LGetCell |
| `$90206` | LSetCell |
| `$90216` | LCellSize |
| `JT117` | LGetSelect |
| `JT120` | LSetSelect |
| `JT122` | LClick |
| `$90254` | LLastClick |
| `JT119` | LFind (LGetCellDataLocation) |
| `JT125` | LNextCell |
| `$90286` | LRect |
| `$90294` | LSearch |
| `$902AA` | LSize |
| `JT124` | LDraw |
| `JT108` | LDoDraw / LSetDrawingMode |
| `$902D0` | LScroll |
| `$902DE` | LAutoScroll |
| `JT114` | LUpdate |
| `$902F4` | LActivate |

### CODE 11 [V]
- `JT131` **FormatDateTime(secs, pstr)**: date + " " + time.
- `JT135` **ListHasSelection(list)**: two `LGetSelect` calls.
- `JT133` **CmdPageSetup**: `PrOpen`, `PrStlDialog` on `A5-$122E`, `PrClose`; `Alert(348)` on error.
- `JT134` **CmdPageFormat**: DLOG 342. The checkboxes map to bits of `A5-$1214`:

| Item | Option | Bit |
|---|---|---|
| 3 | sizes | $2000 |
| 4 | values | $4000 |
| 5 | page numbers | $8000 |
| 6 | date/time | $1000 |
| 7 | one object per page | $0800 |
| 8 | workspace name | $0400 |

  Item 9 (edit text) is the header text, kept in handle `A5-$1218` through `PtrToXHand`. Cancel throws the changes away.
- `JT132` **CmdQuit** [V].
  - It returns without doing anything unless `MonkeyLives` < 0.
  - It closes the front window repeatedly (`JT89`) until no windows are left, the same window comes back to the front, or `A5-$1240` is set (Cancel).
  - Then it calls `JT28`, exports the scrap (as `JT47`), calls `JT330` and `JT43`, and does `ExitToShell`.

### CODE 12 (PrLink glue) [V]
- The standard Apple printing glue. Each entry loads `d1` = (param bytes << 16) | (high bit: has result) | PDEF offset and `d0` = the PDEF id. `loc_009A` then does `GetResource('PDEF', id)`, locks it, jumps to offset `d1.b`, and sets `PrintErr` ($944) = −192 if the resource is missing.

| Entry | Routine | PDEF id / offset |
|---|---|---|
| `JT137` | PrOpenDoc | id = `bDocLoop & 3`, off 0; also copies `prJob.bJDocLoop` into `$946` |
| `JT145` | PrCloseDoc | off 4 |
| `JT136` | PrOpenPage | off 8 |
| `JT141` | PrClosePage | off $C |
| `JT146` | PrintDefault | PDEF 4, off 0 |
| `JT143` | PrStlDialog | PDEF 4, off 4 |
| `JT140` | PrJobDialog | PDEF 4, off 8 |
| `JT138` | PrValidate | PDEF 4, off $18 |
| `JT139` | PrPicFile | PDEF 5 |
| `JT144` | PrOpen | opens ".Print", then `GetResource('STR ', -8192)` + `OpenResFile` |
| `JT142` | PrClose | `CloseResFile` |

### CODE 13 (Edit menu, clipboard window) [V]
- `JT152` **EditUndo**: only in edit windows. It shows `CautionAlert(328)` "Close this editing window without applying any of the changes you made?". On OK it pops the edit marker and closes the window without committing. Otherwise it beeps.
- `FUN_000d0028` is a mis-split copy of the same body.
- `JT154` **EditCut**: `TECut` on the session TE ($80) or edit TE ($84 also redraws the gutter). It sets the edit dirty bit (+$D0 bit 7), scrap state 1 and `TEScrpLength`, then `UnloadScrap` and refreshes the clipboard window. Any other kind returns **17** (`$D01D2`).
- `JT153` **EditCopy**: `TECopy` for $80, $84 and $85. Other kinds: `Signal(17)` (`$D0272`).
- `JT151` **EditPaste**.
  - If the scrap state is 0 it loads the desk scrap first: `TEFromScrap`, state 1.
  - If the scrap state is 2 (PICT) it returns **17** (`$D02B8`). Pictures cannot be pasted.
  - Session window: when input mode `+$A8`==1 it feeds every scrap char into the input buffer (`JT12`), so pasting means typing; otherwise it beeps.
  - Edit windows: `TEPaste` (+ gutter, dirty).
- `JT148` **EditClear**: `TEDelete` in edit windows only.
- `JT150` **ShowClipboard**:
  - Sets Edit item 8 to STR 322 "Hide Clipboard".
  - `GetNewWindow(325)` → `A5-$11CA`, kind $81, APL font.
  - Creates a vertical bar (`A5-$11BA`), a horizontal bar (`A5-$11BE`) and a TE (`A5-$11B6`), then calls `JT149`.
- `JT147` **HideClipboard**: STR 321 "Show Clipboard", disposes everything.
- `JT149` **UpdateClipboardWindow**.
  - If the scrap state is 0 it probes `GetScrap('PICT')` (→ state 2) or `TEFromScrap` (→ state 1).
  - State 2: draws the picture `A5-$11DA`, offset by the scroll values.
  - Otherwise: `TESetText` from `TEScrpHandle` and `TEUpdate`.

### CODE 14 (Commands menu)
- `JT156` **ShowSIWindow** [V].
  - `GetNewWindow(326)` → `task+$12E`, kind $82, refCon = task.
  - `GetNewControl(321 "Speed")` → `task+$132`, APL font.
  - Sets Commands item 1 to STR 329 "Hide State Indicator".
  - If the window is already open it just selects it.
- `JT158` **UpdateSIWindow(win)** [V].
  - It builds a char vector with `JT259` (SI listing) and draws it with `TETextBox` below a 16-px band that holds the speed slider.
  - Then it calls `Delay(GetControlValue(speed))`, which slows execution so you can watch the stack.
  - It is called on every exec-stack push or pop (CODE 5).
- `JT163` **HideSIWindow** (sets item 1 back to STR 328). [V]
- `JT155` **CmdEditObject** [V].
  - Works only on a session window, and only when the workspace has no edit window (`task+$12A<0`); otherwise it beeps.
  - DLOG 331 (DITL 332) with a List Manager list (`A5-$123E`).
  - The list is filled by `JT162(list, 1)` (defined functions) or `JT162(list, 2)` (character vectors), switched by radio buttons 7/8; Tab (item $28) toggles them.
  - The filter is `FUN_000e08c2`: clicking a cell copies its name into edit text 3.
  - On Edit:
    - It takes the selected cell (`LGetCell`) or the typed name.
    - It calls `JT65`. Not found → validate the name (`JT175`), create an empty char vector (type 1) or function (type 8) with `JT78`, and define it (`JT84`).
    - Only a char vector of rank ≤1, or a function that is not locked (flag $20), can be opened. If +$E≠0 it calls `JT94` first.
    - Then it calls `JT159`.
  - Errors show `Alert(344)` "Can't edit this object - ^0", with the message from STR# 339.
- `JT159 $E0AF0` **OpenEditWindow(hVal)** [V].
  - A type-8 function that is suspended on the exec stack → error **26**; another type → **12**; rank ≥2 → **8**; no free slot of 4 → **20**.
  - It puts the value in the edit slot (+0) and the slot index in the owner `task+$12A` (owner index at +$C4).
  - `GetNewWindow(324)` into slot+$18; kind $84 for a function, $85 for a char vector.
  - The window is staggered; APL font; TE at +$B4 (32-px gutter for functions); scroll bars +$CC (vertical) and +$C8 (horizontal); title = the object name.
  - It formats the object into the TE text by setting capture `task+$D0` = `TE.hText` and calling `JT68`/`JT329`/`JT82`.
  - For a function with fewer than 3 lines it places the selection.
  - It pushes an exec marker (−$16 for a function, −$17 for a char vector) with `JT83`.
- `JT164` **CmdCopyObjects** [V].
  - DLOG 346 is a prompt shown above `SFGetFile` (type `'APLw'`).
  - Then DLOG 345 with a list of objects that are not hidden and not system objects, and a "Protected" checkbox (item 3).
  - When Protected is checked, names that already exist in the target are left out of the list. **But the list is filled from the current workspace's own symbol table** (`gTasks[gCurTask].wsRoot`), not from the chosen file, so every name "already exists" and a checked box empties the list. STR 340 "(empty list)" is drawn over the list every time.
  - The filter is `FUN_000e1564`.
  - ~~The actual copy is done by code outside this segment.~~ Rechecked: nothing copies. On OK it reads the selection with `LGetCell` and a data length of 0, reads the checkbox, disposes the list and dialog and returns; the chosen file is never opened. **Copy Objects… does nothing.**
- `JT162 $E1686` **FillObjectList(list, mode)** [V]. It adds a row per symbol-table entry with flags+5 bit 1 clear. Each cell holds a ∇ prefix for functions ("∇ " at `$E1E45`) and the name. Filters by mode:
  - 0 (print): not hidden, or +$E≠0; and flags+5 bit 0 clear.
  - 1: functions, not hidden, not locked, +$E==0.
  - 2: char vectors of rank ≤1, not hidden, not locked.
  - 3 (expunge): not hidden, flag 8 clear, +$E==0.
  - 4 (lock): not hidden, not locked, +$E==0.
  - 5 (hide): not hidden, +$E==0.
- `FUN_000e1994` **ObjectListCommand(op)** [V].
  - DLOG 347; the verb ^0 comes from `GetIndString(340, op)` = "expunge", "lock" or "hide"; ^1 = the workspace title.
  - For each selected cell it looks the name up (`JT65`). Then:
    - op 3: `JT77` + `JT81` (expunge).
    - op 4: sets flag $20 **and falls through** to set $10 (lock also hides).
    - op 5: sets flag $10 (hide).
  - Seen at `$E1CB2`/`$E1CBE`.
- `FUN_000e1d22`/`FUN_000e1e2e`/`FUN_000e1d84`/`FUN_000e1dce`/`FUN_000e1d70`: fragments of the generic list-dialog filter (the same logic as `FUN_00070ce4`). [V]

## 3. Data structures

**Workspace task record** (0x19A bytes ×4 at `A5-$ED0`; current index `A5-$ED2`):

| Off | Meaning | Evidence |
|---|---|---|
| +$00 | handle of the workspace value (type 9) | JT65 default ctx; JT74 |
| +$04 | WindowPtr of the session window | JT74 $50774, JT52 |
| +$08 | WindowRecord storage ($9C bytes) | `GetNewWindow(…, task+8)` $5074E |
| +$A4 | session TEHandle | JT74, JT53, JT90 |
| +$A8 | input mode (1 = accepting keyboard/paste input) | JT73, JT151, CODE 1 $133EA |
| +$AC | output mode (1 session, 6 capture-to-handle, 7 printer) | JT69, JT54 |
| +$B0 | input buffer handle (16-byte header: +4 count, +$C read pos, +$10 data) | JT87, JT151 |
| +$B4 | output buffer handle (same header) | JT67 |
| +$B8 | "$Wst" char-vector value | JT74, cleared in CloseWorkspace |
| +$D0 | capture target handle for output mode 6 | JT54, JT159 |
| +$D4 | byte, = $FF at creation [I: file info valid] | JT74 |
| +$D6 | file type 'APLw' (+$DA, +$DC zeroed: vRefNum/version?) | JT74 [I] |
| +$DE | workspace name pstring | CODE 7 `FUN_000702fa` |
| +$11E..+$128 | saved user rect for manual zoom (+$11E/+$120 top-left; +$122, +$126 longs width/height) | JT52 |
| +$12A | index of this workspace's edit window, −1 = none | JT45, JT159, CODE 6 |
| +$12E | SI WindowPtr (0 = closed) | JT156/JT163 |
| +$132 | SI speed ControlHandle (CNTL 321) | JT156, JT158 |
| +$136 | horizontal ControlHandle | JT74, JT59 |
| +$13A | vertical ControlHandle | JT74, JT59 |
| +$150 | ⎕PW (line width for wrapping) | JT69 [I] |
| +$17E | value-stack depth (short) | JT68/JT82 |
| +$180 | exec-stack depth (short) | JT83/JT76 |
| +$182..+$18D | saved 12-byte latent-expression exec item | JT54 |
| +$190/+$194 | text end/start pointers of the latent expression | JT54 |
| +$198 | flags: $20 zoomed, $40 modified (needs save), $04 latent expr pending, $10 set at init, $80/$08/$02 unknown | JT52, CODE 6, JT54, JT74 |

**Edit-window record** (0xD2 bytes ×4 at `A5-$862`; current index `A5-$864`):

| Off | Meaning |
|---|---|
| +$00 | handle of the value being edited (0 = free slot) |
| +$14 | WindowPtr |
| +$18 | WindowRecord storage |
| +$B4 | TEHandle |
| +$B8..+$C3 | saved user rect for zoom |
| +$C4 | owning task index |
| +$C8 | horizontal scroll control |
| +$CC | vertical scroll control |
| +$D0 | flags: $80 modified, $40 zoomed |

**Window kinds** (`windowKind` +$6C, set right after GetNewWindow) [V]:

| Kind | WIND | Window | Created by | Global / refCon |
|---|---|---|---|---|
| $80 | 323 | Workspace session | `JT74` $50778 | refCon = task |
| $81 | 325 | APL Clipboard | `JT150` $D056E | `A5-$11CA` |
| $82 | 326 | State Indicator | `JT156` $E005C | refCon = task, `task+$12E` |
| $83 | 327 | APL Reference | CODE 24 $246 | `A5-$516` |
| $84 | 324 | Function editor | `JT159` $E0C44 | refCon = edit index |
| $85 | 324 | Character-vector editor | `JT159` $E0C52 | refCon = edit index |
| $86 | 328 | Picture (⎕PICT) | CODE 45 $1092 | `A5-$502` |

**Value header** (handle) [V from JT78/JT63/JT81]:

| Off | Meaning |
|---|---|
| +$00 | long total size |
| +$04 | flags byte: $80 temporary, $40 has sub-tables, $20 locked, $10 hidden, $08/$04/$02/$01 other |
| +$05 | flags2: bit 1 = excluded from object lists and lookup; bit 0 = excluded from printing |
| +$08 | name handle (C string) |
| +$0C | type: 1 char, 5, 6, 7 symbol table, 8 function, 9 workspace, 10 handle list, 11 exec stack, 12 picture, 13/14 2-D bitmap-like |
| +$0D | rank |
| +$0E | short; ≠0 blocks lock/hide/expunge/edit [I: shadow or suspension count] |
| +$10 | dims (4·rank), then the data |

The element size per type is the byte table at `A5-$45E`.

**Exec-stack item** (12 bytes): {+0 long handle, +4 short code, +6 …}. Codes seen:
- −1: function frame.
- −2: latent expression.
- −6: barrier.
- −$16: function-edit marker.
- −$17: char-vector-edit marker.
- ≥0: frame with a line number.

**Symbol-table entry** (type 7 data): 8 bytes {handle, 4-byte name key}, sorted.

**Scrap** (`A5-$11D6`): 0 = desk scrap not imported, 1 = text in TEScrap (APL chars), 2 = PICT in `A5-$11DA`.

## 4. Globals

| A5 off | Name | Meaning | Evidence |
|---|---|---|---|
| -$1286 | gNoKeyFile | −1 if "MacAPL Key" could not be opened; gates Save/SaveAs (error 31) and the save prompt | CODE 10 $70/$78; JT45; JT57; CODE 6 |
| -$1284 | gEvent | EventRecord (message -$1282, modifiers -$1276) | JT53, CODE 1 $13332/$13344 |
| -$1264 | gCurWindow | window being acted on | JT52/53/56/59 |
| -$1258 | gTmpExecItem | 12-byte scratch exec item (-$1254 = code) | JT54, JT152 |
| -$1244 | gPrintTE | TE being printed | JT90 |
| -$1240 | gAbortClose | set on Cancel in the save prompt and after an error report; stops the Quit loop | CODE 6, JT132, JT54 |
| -$123E | gDlgList | ListHandle in the current list dialog | JT92, JT155, JT164 |
| -$123A | gPrintProgressDlg | DLOG 340 | FUN_00070054 |
| -$1234 | ? | row size for types 13/14 | JT78 |
| -$122E | gPrintRec | THPrint | JT133, FUN_00070054 |
| -$122A | gPrPort | TPPrPort | CODE 7 |
| -$1226/-$1224/-$1222 | gPageNo / gPageLine / gPageCol | print position | CODE 7 |
| -$1220/-$121E | gLinesPerPage / gCharsPerLine | | FUN_000701b6 |
| -$121C | gPrintTime | Time at the start of the job | FUN_00070054 |
| -$1218 | gHeaderText | header handle ("MacAPL Listing") | JT134 |
| -$1214 | gPrintFormat | format flags word (see JT134) | JT134, CODE 7 |
| -$120A..-$1204 | gZoomRect | full-screen rect for ToggleZoom | JT52 |
| -$11FA/-$11F6/-$11F2/-$11EE | gAppleMenu / gFileMenu / gEditMenu / gCmdMenu | MENU 317–320 | CODE 10 |
| -$11EA | gMenuResult | MenuSelect/MenuKey result | CODE 1 $1336C |
| -$11DA | gPictScrap | PICT scrap handle | CODE 10 $56, JT47 |
| -$11D6 | gScrapState | 0/1/2 | JT47, JT149–154 |
| -$11CA | gClipWindow | | JT150 |
| -$11BE/-$11BA/-$11B6 | gClipHScroll / gClipVScroll / gClipTE | | JT150 |
| -$ED2 | gCurTask | | brief |
| -$ED0 | gTasks[4] | | |
| -$868 | gNumWorkspaces | ≤4 (gates New/Open) | JT74, JT45, CODE 6 |
| -$864 | gCurEdit | edit index | JT159 |
| -$862 | gEdits[4] | | |
| -$516/-$512/-$50E | gRefWindow / gRefVScroll / gRefTE | | CODE 24 $23E, JT59, JT90 |
| -$502 | gPictWindow | storage at -$4FE | CODE 45, JT89 |
| -$462 | gPictValue | value shown in the picture window | JT81, JT89 |
| -$45E | gElemSize[] | bytes per element by type | JT63/JT70/JT78 |
| -$24E | gKeyMap[256] | keyboard char → APL-font char translation | CODE 1 $133A2 |

Low memory used: `$944` PrintErr, `$946` PrintVars (bDocLoop), `$100` MonkeyLives, `$AB0`/`$AB4` TEScrpLength/TEScrpHandle, `$A60` MemErr, `$20C` Time.

## 5. Proposed function names

| Address | Current | Proposed | Conf. | Purpose |
|---|---|---|---|---|
| $200A4 | JT45 | AdjustMenus | high | enable/disable items by front window |
| $20030 | JT47 | ExportScrap | high | TEToScrap or PutScrap PICT |
| $20020 | JT46 | ReturnZero | medium | stub |
| $40000 | JT57 | DoMenuCommand | high | MENU 317–320 dispatch |
| $4049A | JT59 | RelayoutWindow | high | after grow/zoom: controls+TE |
| $407A2 | FUN_000407a2 | PlaceVScrollBar | high | |
| $407FC | FUN_000407fc | PlaceHScrollBar | high | |
| $40858 | JT52 | ToggleZoom | high | manual zoom with saved rect |
| $40D94 | JT60 | DrawFnLineNumbers | high | ∇ and [n] gutter |
| $40EAC | FUN_00040eac | RectMinusScrollBars | medium | |
| $40EDC | FUN_00040edc | NewWindowTE | low | unreferenced |
| $40F18 | FUN_00040f18 | ResizeTE | high | |
| $40F8E | JT54 | ReportAPLError | high | ⎕EN/⎕DM/⎕ELX/⎕ALX |
| $41654 | FUN_00041654 | ShowErrorAlert | high | ALRT 337 |
| $416AC | JT55 | ClearLowMem29EFlag | low | |
| $416C2 | JT53 | ActivateWindow | high | |
| $41900 | JT56 | DeactivateWindow | high | |
| $41AAA | JT58 | CStrLen | high | |
| $41AD6 | JT61 | ToUpperASCII | high | |
| $50000 | JT73 | InputAvailable | medium | |
| $5004E | JT87 | GetInputChar | medium | |
| $500BC | JT67 | FlushSessionOutput | high | |
| $50186 | JT71 | TECurrentColumn | high | |
| $501E0 | JT69 | PutChar | high | output-mode dispatch, ⎕PW wrap |
| $50300 | JT80 | PutChars | high | |
| $50334 | JT78 | NewValue | high | |
| $50700 | JT74 | NewWorkspaceTask | high | |
| $50B6E | JT81 | DisposeValue | high | |
| $50EA2 | JT86 | DisposeIfTemp | high | |
| $50ECC | JT63 | ValueCount | high | |
| $50FBE | JT70 | ElementPtr | high | |
| $5101C | JT79 | GetBit | medium | |
| $51096 | JT85 | SetBit | medium | |
| $51126 | JT88 | SetValueCount | high | |
| $5121C | JT62 | AppendData | medium | |
| $512D8 | JT68 | PushValue | high | |
| $51362 | JT82 | PopValue | high | |
| $51422 | JT72 | PopAndDispose | high | |
| $51452 | JT64 | PeekValue | high | |
| $514D0 | JT83 | PushExec | high | |
| $515AC | JT76 | PopExec | high | |
| $516BE | JT66 | PeekExec | high | |
| $51746 | JT75 | PokeExec | high | |
| $51804 | FUN_00051804 | SymTabSearch | high | |
| $51AB0 | JT65 | LookupName | high | |
| $51D26 | JT84 | DefineName | medium | |
| $5203C | JT77 | RemoveName | medium | |
| $60000 | JT89 | CloseFrontWindow | high | |
| $60134 | FUN_00060134 | CloseWorkspace | high | |
| $6036E | FUN_0006036e | CloseEditWindow | high | commits the edit |
| $70000 | FUN_00070000 | FontLineHeight | high | |
| $7001E | FUN_0007001e | FontCharWidth | high | |
| $70034 | FUN_00070034 | ScaleToPrinter | low | |
| $70054 | FUN_00070054 | PrintBegin | high | |
| $70168 | FUN_00070168 | PrintEnd | high | |
| $701B6 | FUN_000701b6 | PrintStartPage | high | |
| $702FA | FUN_000702fa | PrintEndPage | high | |
| $703F2 | FUN_000703f2 | PrintNewLine | high | |
| $7044E | JT91 | PrintChar | high | |
| $70494 | FUN_00070494 | PrintBuffer | high | |
| $704EC | FUN_000704ec | PrintPicture | medium | |
| $705FE | JT90 | CmdPrintText | high | |
| $70756 | JT92 | CmdPrintObjects | high | |
| $70CE4 | FUN_00070ce4 | ListDialogFilter | high | |
| $90000 | JT110 | GetIndString | high | |
| $90036 | JT112 | NumToString | high | |
| $90040 | JT102 | StringToNum | high | |
| $9007C | FUN_0009007c | PrintDefaultGlue | high | |
| $90084 | JT116 | PrStlDialogGlue | high | |
| $90090 | JT103 | PrJobDialogGlue | high | |
| $9009C | FUN_0009009c | PrValidateGlue | high | |
| $900A8 | JT105 | PrPicFileGlue | high | |
| $900B8 | JT101 | PrOpenDocGlue | high | |
| $900C8 | JT127 | PrOpenPageGlue | high | |
| $900D2 | JT106 | PrClosePageGlue | high | |
| $900DA | JT121 | PrCloseDocGlue | high | |
| $900E2 | JT126 | TEFromScrapGlue | high | |
| $90118 | JT107 | TEToScrapGlue | high | |
| $9014E | JT115 | IUDateStringGlue | high | |
| $9015C | JT129 | IUTimeStringGlue | high | |
| $9016A | JT109 | LNewGlue | high | |
| $90190 | JT128 | LDisposeGlue | high | |
| $901AC | JT111 | LAddRowGlue | high | |
| $901BE | FUN_000901be | LDelColumnGlue | high | |
| $901CC | JT104 | LDelRowGlue | high | |
| $901DA | JT118 | LAddToCellGlue | high | |
| $901EA | FUN_000901ea | LClrCellGlue | high | |
| $901F6 | JT123 | LGetCellGlue | high | |
| $90206 | FUN_00090206 | LSetCellGlue | high | |
| $90216 | FUN_00090216 | LCellSizeGlue | high | |
| $90222 | JT117 | LGetSelectGlue | high | |
| $90234 | JT120 | LSetSelectGlue | high | |
| $90242 | JT122 | LClickGlue | high | |
| $90254 | FUN_00090254 | LLastClickGlue | high | |
| $90262 | JT119 | LFindGlue | high | |
| $90272 | JT125 | LNextCellGlue | high | |
| $90286 | FUN_00090286 | LRectGlue | high | |
| $90294 | FUN_00090294 | LSearchGlue | high | |
| $902AA | FUN_000902aa | LSizeGlue | high | |
| $902B8 | JT124 | LDrawGlue | high | |
| $902C4 | JT108 | LDoDrawGlue | high | |
| $902D0 | FUN_000902d0 | LScrollGlue | high | |
| $902DE | FUN_000902de | LAutoScrollGlue | high | |
| $902E8 | JT114 | LUpdateGlue | high | |
| $902F4 | FUN_000902f4 | LActivateGlue | high | |
| $B0000 | JT131 | FormatDateTime | high | |
| $B007A | JT135 | ListHasSelection | high | |
| $B00C2 | JT133 | CmdPageSetup | high | |
| $B00FE | JT134 | CmdPageFormat | high | |
| $B0444 | JT132 | CmdQuit | high | |
| $C0000 | JT137 | PrOpenDoc | high | |
| $C001E | JT145 | PrCloseDoc | high | |
| $C0026 | JT136 | PrOpenPage | high | |
| $C002E | JT141 | PrClosePage | high | |
| $C0050 | JT146 | PrintDefault | high | |
| $C0058 | JT143 | PrStlDialog | high | |
| $C0060 | JT140 | PrJobDialog | high | |
| $C0080 | JT138 | PrValidate | high | |
| $C0092 | JT139 | PrPicFile | high | |
| $C009A | FUN_000c009a | PrGlueDispatch | high | |
| $C00F8 | FUN_000c00f8 | PrDrvrOpen | high | |
| $C015A | JT144 | PrOpen | high | |
| $C0162 | JT142 | PrClose | high | |
| $D0000 | JT152 | EditUndo | high | |
| $D00E6 | FUN_000d00e6 | UndoEditWindow | high | |
| $D00DC | FUN_000d00dc | BeepReturn | medium | |
| $D00FE | JT154 | EditCut | high | |
| $D020C | JT153 | EditCopy | high | |
| $D02A8 | JT151 | EditPaste | high | |
| $D043A | JT148 | EditClear | high | |
| $D0510 | JT150 | ShowClipboard | high | |
| $D0676 | JT147 | HideClipboard | high | |
| $D06CE | JT149 | UpdateClipboardWindow | high | |
| $E0000 | JT156 | ShowSIWindow | high | |
| $E00D0 | JT158 | UpdateSIWindow | high | |
| $E01B6 | JT163 | HideSIWindow | high | |
| $E0278 | JT160 | CmdLockObjects | high | |
| $E028A | JT157 | CmdExpungeObjects | high | |
| $E029C | JT161 | CmdHideObjects | high | |
| $E02AE | JT155 | CmdEditObject | high | |
| $E08C2 | FUN_000e08c2 | EditObjectDlgFilter | high | |
| $E0AF0 | JT159 | OpenEditWindow | high | |
| $E0FBA | JT164 | CmdCopyObjects | high | |
| $E1564 | FUN_000e1564 | CopyObjectsDlgFilter | high | |
| $E1686 | JT162 | FillObjectList | high | |
| $E1994 | FUN_000e1994 | ObjectListCommand | high | expunge/lock/hide |
| $E1E2E | FUN_000e1e2e | ObjListDlgFilter | medium | |

## 6. Free-version restrictions and notable findings

- **Key file / runtime mode.** CODE 10 opens `"MacAPL Key"` and sets `A5-$1286` (see §1). Every save path depends on it:
  - Save → `JT334` and Save As → `JT333`. Both entries point into CODE 47, which is missing here.
  - The "Save before closing?" alert ALRT 326 is also missing (DITL 327 is present).
  - Without the key file, Save and Save As return **31** "Not available in the runtime version" (`JT57` at `$401B6`/`$401DC`) and are disabled in the menu.
  - The About box text says the full version "allows you to create new workspaces". [V for code, I for "key file supplies CODE 47 + ALRT 326"]
- **About box serial.** It is just data: resource **`APLi` 0** = pstring "MacAPL ©1987 Leptonic Systems Co." followed by the longs 2, 11 and **31415** (0x7AB7). `JT57` `$40046–$400F6` converts them with NumToString into ^0, ^1 and ^2 of DITL 315 "MacAPL version ^0.^1 serial ^2", so it shows "version 2.11 serial 31415". The serial is not computed, checked or compared anywhere in my segments. 31415 looks like a placeholder (π). [V]
- **Error 17 sites in my segments.** None of these is a free-version feature gate; they are "unsupported in this context" returns. [V]

| Site | Routine | Condition |
|---|---|---|
| `$502E0` | `JT69` PutChar | output mode not 1/6/7 |
| `$51CCA` | `JT65` LookupName | context value of an unexpected type |
| `$6041C` | CloseEditWindow | top exec item is not an edit marker |
| `$D01D2` | `JT154` Cut | window kind is not $80/$84/$85 |
| `$D0272` | `JT153` Copy | kind not $80/$84/$85, via `Signal(17)` |
| `$D02B8` | `JT151` Paste | scrap is a PICT |

- **Error 31 sites:** `$401B6`/`$401DC` (`JT57` Save and Save As).
- **Lock implies hide:** Lock sets flags $20 | $10 (fall-through at `$E1CB2`→`$E1CBE`). [V]
- **The Monkey:** Print Text and Quit do nothing unless `MonkeyLives` ($100) < 0 (`JT90`, `JT132`). The intent is probably to keep The Monkey from printing or quitting. [V]
- **Typing is blocked while editing:** keys in a session window beep while that workspace has an edit window open (`task+$12A ≥ 0`) or is not in input mode (CODE 1 `$133EA–$13420`). The 0x80 session and the edit windows go through `TEKey`, and the reference window goes to `JT294`. [V]
- **Keyboard and font:**
  - Every text window uses `TextFont(242)`, FOND 242 "APL".
  - The APL glyphs sit at the Macintosh character codes, so typing is mostly 1:1.
  - The keymap `A5-$24E` is identity except for these remaps:

| From | To |
|---|---|
| $03 (Enter) | CR |
| $1B | $0C |
| `^` | $E9 |
| $82 | $C7 |
| $A0 | `~` |
| $A3 | `<` |
| $A6 | `>` |
| $B0 | `=` |
| $B5 | `\|` |
| $B9 | `*` |
| $C4 | `_` |
| $CA (non-breaking space) | space |
| $CF | `?` |
| $D1 | `-` |
| $E4 | $AB |
| $E7 | $AC |
| $F1 | $B2 |
| $FB | `'` |

  The table was read from Ghidra memory at $7FFDB2. [V]
- **SI window as an execution monitor:** every exec push or pop redraws the SI window and calls `Delay` by the "Speed" slider value (CNTL 321, ICON 130/131 Slow/Fast). [V code; I icon role]
- **Pasting into the session = typing:** Paste feeds the scrap chars into the input buffer. [V]
- **Network dialogs** DLOG 350/351 and ALRT 352 are not referenced from any of my segments; I found no `$15E`/`$15F` resource-ID pushes in any listing. [V for my segments]

## 7. Open questions
- Exactly what CODE 47 contains: it must implement `JT333`/`JT334` and is presumably shipped inside the "MacAPL Key" file. Confirming this needs a full copy.
- `JT55`: the meaning of the byte at `Key1Trans+2` (`$29E` holds the translator's address). Nothing in the release installs a translator, so it is probably a flag of a separately supplied APL keyboard translator.
- The precise meaning of value flags +4 bits $08/$04/$02/$01, +5 bits, and the +$E short. +$E looks like a "suspended/shadowed" count.
- Task fields +$D4..+$DD (probably file info: vRefNum, version), and the user-rect layout at +$11E.
- Who performs the actual object copy after the `JT164` dialog. The CODE 14 tail after `ModalDialog` uses `LGetCell` and the Protected state, but the copy call itself was not traced.
- Types 5, 6, 13 and 14 of the value type byte (outside the UI scope).
