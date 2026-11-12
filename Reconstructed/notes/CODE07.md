# CODE 7 notes

## Header gaps
- `gPrintFlags` is a bit field (Consulair `_SETBITS`, offsets counted from bit 15): $8000 page numbers, $4000 values, $2000 shapes, $1000 date, $0800 new page per object, $0400 workspace name. Each file names them locally as `pf…`.
- Retro68 renames: `LFind` is `LGetCellDataLocation` and `LDoDraw` is `LSetDrawingMode`.

## New bugs
- **PrintChar** ($70488): on a column overflow it does `pea PrintNewLine; move.l (sp)+,d0`, i.e. `return PrintNewLine;` without calling it. Long lines are never wrapped, and the non-zero result stops `PrintBuffer`, so Print Text ends at the first line longer than the page width.
- **PrintPicture** ($70582, called from $70C02 for tPict as well as tPictureBits): for a tPict value it treats the PicHandle as a BitMap. The baseAddr store overwrites the PicHandle, and the bounds are read past the end of the $1C-byte value.
- **CmdPrintObjects** ($70986): `TETextBox(*h+1, (long)*h, …)` passes the string's master pointer as the length, instead of its length byte, for the "no objects" text.
