# CODE 1 notes (src/CODE01_main.c)

Only the application code from $10A04 is reconstructed; $10000-$10A02 is the Consulair runtime.

## Headers
- `CallDyadicPrim(gCurItem.a)` is sign-extended in the binary ($1103E, ext.w/ext.l), so
  `ExecItem.a` was presumably a `char` in the source (MacAPLTypes.h has `unsigned char`); no
  behavioural difference.

## Reconstruction choices
- InterpStep's four "find the enclosing line item" loops are written out inline as in the binary
  (the binary has four copies).

## Bugs
- `CharQueueAppend`, `DoKeyDown`, `DoMouseDown`: in ANALYSIS.md §9.
