# CODE 16 notes

## Reconstruction choices
- `ObjCopyIntoVar`: the Consulair bit-field byte that saves dst's flags is a
  local struct of 1-bit fields; the restore (`_SETBITS` on the flags byte) is
  written with a local `PutFlag` macro.
- Element pointers to floats use `extended *` (10 bytes in Consulair, 12 in
  Retro68; the source would have been written this way).
- `ObjToPackedBool`'s float `SetBit` call is written as an unprototyped
  `((void (*)())SetBit)(...)` call, so the arguments go on the stack as in the binary.

## Bugs
- `ObjToPackedBool` (SetBit), `ObjDeepCopy`, `ByteBoolToIntInPlace`: in ANALYSIS.md §9.
