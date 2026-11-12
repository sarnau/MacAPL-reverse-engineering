# CODE 18 notes (src/CODE18_dymath.c)

## Disagreement with ANALYSIS.md
- Row "`0|B` gives 0 instead of `B`" (CODE 18 `DyResidue` $122562-$1225CE) does not
  match the code. Every residue leaf tests A first (`move.l (A0),D7; bne` at $122540,
  `_X2B` at $122B32 for floats, `GetBit; tst.l` at $12277A for bits) and takes r = B
  when A = 0, so int `0|5` gives 5. analysis/3-scalar-math.md ("If A=0, the result is
  B") agrees with the code. Not marked as a bug in the source.

## New bugs
- $120592 `DyBinomialInt`, float!float leaf: after storing the binomial it does
  `tmpX = A; tmpX += B (FOADD); *dst = X2L(tmpX)`, so the result is A+B rounded
  (2.0!5.0 gives 7). The other leaves are not affected.
- $1232E8 `DyResidue`, bit result (both operands booleans: SelectScalarKernel picks
  tBits/tPictureBits for `|` then): it stores GetBit(B) and never reads A, so 1|1
  gives 1 (should be 0).

## Notes on the reading
- Consulair's two divide helpers: A5+$172 returns the quotient of D1/D0 (in D1), used by
  the binomial; A5+$15A returns the remainder in D0, used by residue (B rem A) and
  MonRoll. Written as `/` and `%`.
- Max/min leaves are all `L > R ? L : R` / `L < R ? L : R`, operands re-read (GetBit and
  _L2X called again) for the chosen value; NaN picks the right operand.
