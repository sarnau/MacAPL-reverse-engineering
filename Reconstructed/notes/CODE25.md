# CODE 25 notes (reduce, scan, CopyScalarConvert)

## Headers
- `CopyScalarConvert` is wrapped in `#pragma GCC diagnostic ignored
  "-Wuninitialized"/"-Wmaybe-uninitialized"` for the stale-D2 bug below.

## New bugs
- `CopyScalarConvert` float -> packed bits (`$190C04`-`$190C14`): the call
  is `SetBit(dst, x > ⎕CT, D2)`: the 0/1 value goes in the index register and
  whatever D2 held is the value, so bit 0 or 1 of the result is written
  instead of bit dstIndex. Most likely `SetBit(dst, x > ct)` with the index
  argument missing in the source.
- `CopyScalarConvert` (`$190CB6`) steps the source by `rightStep` instead of
  `leftStep`. Harmless: every caller passes a count of 1.
- `OpScan` (`$190318`) doesn't check the CopyScalarConvert that writes each
  row's first element: a DOMAIN ERROR is overwritten by the next row, or in
  the last row OpScan returns it without disposing the result (leak).
- (For the record) int -> byte boolean stores the low byte with no 0/1 check.
