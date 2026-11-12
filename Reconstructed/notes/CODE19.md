# CODE 19 notes (src/CODE19_monmath.c)

## Notes on the reading
- `MonNegate` float: the binary computes `0.0 - x` from the constant at $131D9A, so -0.0
  negates to +0.0. Written as `0.0 - x` to keep that.
- `MonSignum` float and `DyResidue` float A = 0 tests use `_X2B` (a truth test), written
  as `if (!x)`.
- `MonConjugateIdentity` converts only types 4, 12 and 14 (not 13, which is already packed).

## Bugs
- `MonMagnitude`: in ANALYSIS.md §9.
