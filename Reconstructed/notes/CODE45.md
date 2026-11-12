# CODE 45 notes

## Header problems
- In Retro68 `extended` is 12 bytes, but a float element inside a value is 10 bytes. DisplayValue therefore advances by a local `kExtendedBytes` (10) instead of using `extended *` arithmetic.
- `StrNCopy` ($2D00C2) is hand-written asm (strncpy). It is reconstructed as C because it has a prototype.

## New bugs
- `DisplayValue` float matrices, $2D0BD8-$2D0C2C: a negative number's high minus is printed *before* the column padding. In a matrix the ¯ ends up at the column's left edge, separated from its digits (e.g. `¯  1.5`). Vectors are unaffected, since colWidth = 1 means there is no padding.
