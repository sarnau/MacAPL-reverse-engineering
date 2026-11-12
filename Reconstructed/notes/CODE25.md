# CODE 25 notes (reduce, scan, CopyScalarConvert)

## Reconstruction choices
- The float-to-bits `SetBit` call with the missing index is written as an unprototyped
  `((void (*)())SetBit)(dst, x > ct)` call, as in the binary.

## Other
- (For the record) int -> byte boolean stores the low byte with no 0/1 check.

## Bugs
- `CopyScalarConvert`, `OpScan`: in ANALYSIS.md §9.
