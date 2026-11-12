# CODE 28 notes (take and drop)

## ANALYSIS.md correction
- The row "`A↑B` on bitmaps and pictures uses a GrafPort that lies outside
  its stack frame" is not right. The port is a block-local: the bitmap case
  starts with `adda.w #-$6C,SP` (`$1C039E`), so SP is at A6-$100 and the port
  fills A6-$100..A6-$95 exactly; the OpenPort/SetPortBits/EraseRect/ClosePort
  calls push below it, and `adda.w #$6C,SP` (`$1C03D2`) releases it. Written
  as a block-local `GrafPort` with a comment, not a BUG.

## Other
- `PrimDyadicDrop`: `skipBytes` is set only for rank > 1, and `n` is unset
  when A is empty; both harmless, but the function is wrapped in
  `#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"`.
- `PrimDyadicDrop` doesn't skip between rows at all for packed bits.
