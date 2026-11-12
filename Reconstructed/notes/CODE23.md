# CODE 23 notes (quad system variable hooks)

## Headers
- `QuadSI_Get` is wrapped in `#pragma GCC diagnostic ignored
  "-Wmaybe-uninitialized"`: the uninitialized `lineNo`/`linePos` is the
  binary's bug (ANALYSIS row, `$1703F8`).

## Corrections to the decompile
- `QuadSI_Get`: Ghidra's C passes `linePos` to `NumToString`; the asm passes
  `lineNo` (A6-$18) and tests `linePos` (A6-$1C) for the " *" suffix. A line
  item is any code >= 0 (`bge`).
- The one-character entries are APL-font bytes: `$B2` quote-quad
  (ecQuoteQuadInput), `$B3` execute (ecExecute), `$C2` quad (ecQuadInput).
- `QuadCT_Set`: valid when `0 <= ct < 1` (`bcs`, then `blt`); a NaN passes.

## New bug
- `QuadRL_Set` (`$170A14`): after `ValueCount = 1` it reads the long at +$10
  of the original value. For a scalar that is the element, but for a
  one-element vector or matrix it is shape[0] = 1, so `⎕RL←,5` sets the seed
  to 1 (on top of the known "reads the unconverted original" row).
