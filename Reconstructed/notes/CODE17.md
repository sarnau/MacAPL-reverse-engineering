# CODE 17 notes

## Reconstruction notes
- `PrimReverse`, `PrimReverseFirst` and `PrimMonadicTranspose` branch into
  `PrimDyadicRotate`'s exit at $11081E on a failed repack, running that code on
  their own frame. Written inline (label `rotateExit`) with the frame slots it
  actually reads (see the comments).

## Bugs
- `BitmapFlipVertical`, `PrimMonadicTranspose`, `PrimDyadicTranspose`: in ANALYSIS.md §9.
