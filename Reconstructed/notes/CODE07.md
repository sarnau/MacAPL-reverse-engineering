# CODE 7 notes

## Header gaps
- `gPrintFlags` is a bit field (Consulair `_SETBITS`, offsets counted from bit 15): $8000 page numbers, $4000 values, $2000 shapes, $1000 date, $0800 new page per object, $0400 workspace name. MacAPLGlobals.h has no names for them; CODE 7 and CODE 11 each name them locally as `pf…`.
- Retro68 renames: `LFind` is `LGetCellDataLocation` and `LDoDraw` is `LSetDrawingMode`.

## Bugs
- `PrintChar`, `PrintPicture`, `CmdPrintObjects`: in ANALYSIS.md §9.
