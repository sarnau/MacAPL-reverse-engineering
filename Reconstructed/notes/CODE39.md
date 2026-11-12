# CODE 39 notes

## New bug

- **`PrimCompress` with a one-element vector mask** (`(,1)/V`): the
  single-boolean shortcut reads the byte at `*left + $10` (`move.b (0x10,A0)`,
  $270118), the data only for a scalar. For a rank-1 mask it is the high byte
  of `shape[0]` (0), so the result is allocated empty, while the copy loop
  (mask step 0, reading the real mask byte) copies every element of B into it,
  past the end of the block.
