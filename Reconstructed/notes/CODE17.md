# CODE 17 notes

## Reconstruction notes
- `PrimReverse`, `PrimReverseFirst` and `PrimMonadicTranspose` branch into
  `PrimDyadicRotate`'s exit at $11081E on a failed repack, running that code on
  their own frame. Written inline (label `rotateExit`) with the frame slots it
  actually reads (see the comments).

## New bugs (not in ANALYSIS.md)
- `BitmapFlipVertical` $111334: when `NewPtr` fails, the `ObjDeepCopy` copy leaks.
- `PrimMonadicTranspose` $111542: for a tPict B, the packed copy made by
  `ObjToPackedBool` is neither pushed nor disposed before `ObjToByteBool`
  replaces it (leak).
- `PrimMonadicTranspose` $111704: the vector path jumps past the repacking, so
  the transpose of a bit vector comes back as a byte-boolean (tByteBool) matrix.
- `PrimMonadicTranspose` $1117D4: the shared exit disposes B, which is still on
  the value stack and still locked, and returns errNone (DisposeValue's D0); the
  result leaks. (ANALYSIS mentions the exit, not this effect.)
- `PrimDyadicTranspose` $1118FE: A is popped with `PopAndDispose` before its
  elements are read; a temporary integer A (not copied by ObjToInteger) is read
  after it was freed.
