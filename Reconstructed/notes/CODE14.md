# CODE 14 notes

## Headers
- `EditObjectDlgFilterGlue` ($E08AA) and `ObjectListDlgFilterGlue` ($E1D10) have prototypes in MacAPLProto.h, but they are Pascal filter glue, so per CONVENTIONS they are described, not written. Ghidra has the wrong start for `ObjectListDlgFilterGlue`: the glue really begins at **$E1D0A**, which is the address passed to ModalDialog; $E1D10 is in the middle of it. The matching glue for `CopyObjectsDlgFilter` is at $E154C, has no name, and falls inside Ghidra's range for `CmdCopyObjects`.

## Reconstruction notes
- In `CmdEditObject`, the error code and item 5's handle use the same variable (A6-$132), as in the binary. So the first pass through the alert loop treats the user item's handle as the "error".
- List Manager names: LFind becomes Retro68's `LGetCellDataLocation`, and LDoDraw becomes `LSetDrawingMode`.
- `UpdateSIWindow`: the binary calls the `_Delay` trap directly and drops the final tick count. The C passes a local for it.

## New bugs
- `EditObjectDlgFilter` $E0A24: after LClick, the address of the `item` slot is passed to `LGetSelect(true, &cell)`. The search therefore starts at the cell given by item 5's handle value instead of (0,0). If that handle is not NULL, the selection may not be found, and the typed name is not cleared.
- `CmdEditObject` $E06A6: any itemHit other than 0, 2, 7, 8 and 40 is handled as OK, the same pattern as ObjectListCommand. This only matters if item 3 (the edit text) is enabled in DITL 331, which was not checked.
- `OpenEditWindow` $E0F84: the `ecWait…Editor` item is pushed with `pos` uninitialised.
