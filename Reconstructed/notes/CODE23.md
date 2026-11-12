# CODE 23 notes (quad system variable hooks)

## Corrections to the decompile
- `QuadSI_Get`: Ghidra's C passes `linePos` to `NumToString`; the asm passes
  `lineNo` (A6-$18) and tests `linePos` (A6-$1C) for the " *" suffix. A line
  item is any code >= 0 (`bge`).
- The one-character entries are APL-font bytes: `$B2` quote-quad
  (ecQuoteQuadInput), `$B3` execute (ecExecute), `$C2` quad (ecQuadInput).
- `QuadCT_Set`: valid when `0 <= ct < 1` (`bcs`, then `blt`); a NaN passes.

## Bugs
- `QuadRL_Set` (one-element vector): in ANALYSIS.md §9.
