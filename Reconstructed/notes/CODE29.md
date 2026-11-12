# CODE 29 notes (circle)

## Other
- The 2^-33 threshold comes from the routine Ghidra calls `ScalbX` (A5+$C2,
  register arguments D0 = -33, D1 = 1); written as `scalb(-33, 1)`.

## New bugs
- The odd functions ¯7 (atanh), ¯5 (asinh), 5 (sinh), 7 (tanh) compute the
  result for |x|, call `copysign(x, t)` into a temporary and then store `t`,
  so the sign is lost: `5○¯1` gives 1.175 instead of ¯1.175
  (`$1D0902`-`$1D090E`, `$1D0BC0`, `$1D119A`, `$1D1372`).
- ¯1 (asin) for |x| >= 0.5 computes the radicand as `2(1-t) - (1-t^2)`,
  which is `(1-t)^2`, so it returns `atan(x / (1-|x|))`: `¯1○0.5` gives
  0.785 instead of 0.524 (`$1D0D6E`-`$1D0E10`). The careful form would be
  `2(1-t) - (1-t)^2`. ANALYSIS.md's "all 15 circle functions are correct"
  needs revising.
