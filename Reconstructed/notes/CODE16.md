# CODE 16 notes

## Reconstruction choices
- `ObjDeepCopy`: `err` is declared `APLError err = err;` (self-initialisation)
  so that gcc does not warn about the uninitialized return on an empty nested
  value. The binary really does return the stale stack slot ($100122).
- `ObjCopyIntoVar`: the Consulair bit-field byte that saves dst's flags is a
  local struct of 1-bit fields; the restore (`_SETBITS` on the flags byte) is
  written with a local `PutFlag` macro.
- Element pointers to floats use `extended *` (10 bytes in Consulair, 12 in
  Retro68; the source would have been written this way).

## New bugs
- `ObjToPackedBool` float case ($101FBC-$101FE2): `SetBit(bitmap, i, r)` with
  `r` an extended. Consulair pushes all three arguments on the stack when one
  is an extended, but `SetBit` ($51096) takes them in D0-D2. It receives the
  bit index (left in D0) as the BitMap pointer and stale D1/D2, so every float
  converted to packed bits (`~1.0`, `(2÷2)∧1`, catenating 0.0/1.0 onto bits,
  ScalarDyadic operands, ...) sets or clears a bit in low memory near address
  0 and leaves the result's bits uninitialized. The only `SetBit` call in the
  program that passes arguments on the stack.
- `ObjDeepCopy` ($100122): an empty nested value returns `err` uninitialized.
- `ByteBoolToIntInPlace` ($101764) also sizes from `GetHandleSize` (the
  ANALYSIS row names only the two float conversions).
