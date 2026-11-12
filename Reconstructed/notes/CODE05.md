# CODE 5 notes (src/CODE05_values.c)

## New bugs
- `NewValue` ($506A8): for a `tBits`/`tPictureBits` value with count 0, `rowBytes` is never computed
  and the BitMap's rowBytes gets a stale stack word. The source initialises the local to 0 (to compile
  without warnings), so it stores 0 there instead.
- `ElementPtr` ($50FD6): the header offset is `(byte)(rank*4 + $10)`, the $10 included in the 8-bit
  sum, so it wraps at rank 60, earlier than `VData`'s `$10 + (byte)(rank*4)` (rank 64).

## Not fully certain
- `LookupName` initialises `tbl` to NULL only to silence -Wmaybe-uninitialized; every path that reads
  it sets it first, so behaviour is unchanged.
