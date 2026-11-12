# CODE 14 notes

## Reconstruction notes
- List Manager names: LFind becomes Retro68's `LGetCellDataLocation`, and LDoDraw becomes `LSetDrawingMode`.
- `UpdateSIWindow`: the binary calls the `_Delay` trap directly and drops the final tick count. The C passes a local for it.

## Open
- `CmdEditObject` $E06A6: any itemHit other than 0, 2, 7, 8 and 40 is handled as OK, the same pattern as ObjectListCommand. This only matters if item 3 (the edit text) is enabled in DITL 331, which was not checked.

## Bugs
- `EditObjectDlgFilter`, `OpenEditWindow`, `CmdEditObject` (shared error/item slot): in ANALYSIS.md §9.
