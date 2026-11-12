# CODE 45 notes

## Header problems
- In Retro68 `extended` is 12 bytes, but a float element inside a value is 10 bytes. DisplayValue therefore advances by a local `kExtendedBytes` (10) instead of using `extended *` arithmetic.
- `StrNCopy` ($2D00C2) is hand-written asm (strncpy). It is reconstructed as C because it has a prototype.

## Bugs
- `DisplayValue` (high minus before the padding): in ANALYSIS.md §9.
