# PACK 0 notes (src/PACK0_listmgr.c)

Apple's assembly List Manager, 4542 bytes, version 4, Pascal conventions. All 26 IM IV
routines are in the table at $36 (selector/2 indexes the word table). Public routines are
in address order in the C file; the internal helpers are placed before their first use,
each with its address.

## What the C can't express
- **The dispatcher** ($0C-$34): RecoverHandle/HLock of the package itself, the pop of the
  selector under the return address, the jump through the table with A1 = exit stub $2C,
  and the stub's write of D1 (the saved flags byte) back into the master pointer. It is
  described in the header comment, not written.
- **The epilogue's argument pop** (`adda.w d0,sp` with D0 = 4 ... 26) and the jump through
  A1 are what the `pascal` keyword and a normal return give each function. `$98` patches
  the saved A1 to an `rts` for the internal Pascal routines (UpdateScrollBars $F0,
  SetScrollBarValues $FA, HiliteCell $634) called with `bsr`; in C that is just a call.
- **Register-called helpers** (D7 = cell, D3 = cellArray byte offset, A2 = routine to call,
  results in condition codes) are C functions taking a `ListFrame *` and returning values.
  `ForEachSelected` ($E80) takes a callback plus a context pointer instead of A2 and
  D0/D1 accumulators.
- **Self-calls through `_Pack0`** (LDraw, LRect, LScroll, LSetSelect, LUpdate, LGetSelect,
  LCellSize, LDoDraw, LClrCell) are written with the Retro68 trap names so they really go
  through the trap and nest the dispatcher, list lock and port save, as in the binary.
- **LClrCell** ($1058) is not a call: it rearranges the stack and falls into LSetCell.
- **LLastClick** ($E0) uses no prologue and returns with `rts` past the exit stub.
- **LClick's flags** live in reused argument slots: selFlags copy in the high byte of pt.v
  ($E), the "sense" in the low byte of modifiers ($D), "first pass" in bit 15 of
  modifiers. In C they are locals in `ClickState`.
- **Garbage arguments**: LNew sends lInitMsg with 14 bytes of uninitialised stack for
  select/rect/cell/offset/len. The C passes zeros.
- **lClikLoop** is called with no result slot and the `beq` tests the CCR the routine
  returns with. The C calls it as `pascal Boolean (*)(void)`.
- `RectMeetsRgn` ($E14) returns TRUE as the byte $10. The C returns 0x10.

## Uncertain
- **SelectRange $5A0**: LSetSelect is passed `{v = D1, h = D3}`, but the loop's row is D5.
  D1 at that point is whatever the ROM's `PtInRect` (called just before) left there. If
  PtInRect pops the point's v into D1 this is correct by side effect; otherwise shift- and
  command-click range selection set the wrong rows. Without a 64K ROM image this can't be
  settled. The C passes the row, with a `BUG?` comment.
- **AdjustOneBar**: `sle d0` sets only the low byte, but `HiliteControl` gets the whole
  word. The high byte comes from the previous trap's D0. The C passes 255/0.
- **LockDefProc $6E6**: HLock gets the handle in A0 *after* LoadResource, so it relies on
  LoadResource leaving A0 alone.
- **GetCellInfo $FE4**: for a cell outside dataBounds the index slot (-$14) gets the
  caller's stale D3. All callers then return, so the C leaves it unchanged.
- **IndexToCell $103E**: `divu` overflow (quotient > 65535, or a negative offset) leaves D7
  unchanged in the asm. The C divides normally. This only matters for broken offsets.
- **Plain click on a selected cell** ($43A): other selected cells are only deselected when
  the clicked cell was *not* selected. This contradicts IM IV ("all others deselected"),
  but may be on purpose, so that a double click keeps a multiple selection. Marked
  `BUG (new, possibly intended)`.

## New bugs (marked in the source)
- $EE LLastClick leaves the package locked (skips the exit stub).
- $16A LActivate ignores the call entirely while drawing is off, lActive included.
- $1BE RedrawBar: ValidRect through a pointer into the unlocked control, taken before
  ShowControl.
- $360 LClick reads the selection bit past the end of cellArray for a click below or right
  of the last cell.
- $5A0 see above (D1 as row).
- $6F6 UnlockDefProc's `beq` after `movea.l` tests stale flags, so the LDEF may stay locked.
- $872 LNew doubles the cell count with `lsl.w`: 32K cells or more give a wrong size and
  maxIndex.
- $87E LNew doesn't check NewHandleClear for the record.
- $956 LNew: if the cells handle fails, it returns NIL and leaks the record and the
  scroll bars.
- $AD4 ResizeList: word size arithmetic with `ext.l`, and no check of SetHandleSize.
- $C72 LRect: a negative column leaves `right` as the caller had it.
- $E5E RedrawBarInRgn passes &contrlRect of an unlocked control to a routine that calls
  NewRgn first.
- $EFE LSetSelect with lNoNilHilite won't deselect an empty cell either.
- $114A LSearch doesn't check GetResource('PACK', 6).
- LDispose (`clr.l 8(a6)`, $9EC) on purpose makes the epilogue write the saved flags byte
  to address 0. This is a trick, not marked as a bug.

## Behaviour worth knowing (not marked)
- LNextCell writes theCell back even when it returns FALSE (h wrapped to left, or
  v = bottom). LSearch writes back the cell after the last one when nothing matches.
- LGetCell with a negative *dataLen passes a negative count to BlockMove.
- LSetCell/LAddToCell don't check Munger. A failed Munger still shifts the offsets.
- LClick sets the scroll bar's refCon to the list handle for good ($4E8).
- The ForEachSelected loop ($E80) includes the final cellArray entry. LGetSelect's loop
  does not.
- LUpdate draws only cells inside dataBounds and never erases the rest of rView. Callers
  (LAddRow/LDelRow's tail) EraseRgn first.
- LSize only invalidates when the visible rectangle has to move.
