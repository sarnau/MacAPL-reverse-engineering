# CODE 29 notes (circle)

## Other
- The 2^-33 threshold comes from the routine Ghidra calls `ScalbX` (A5+$C2,
  register arguments D0 = -33, D1 = 1); written as `scalb(-33, 1)`.

## Bugs
- Odd functions' sign and `¯1○x` for |x| >= 0.5: in ANALYSIS.md §9.
