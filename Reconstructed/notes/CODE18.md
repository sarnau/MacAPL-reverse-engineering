# CODE 18 notes (src/CODE18_dymath.c)

## Notes on the reading
- Consulair's two divide helpers: A5+$172 returns the quotient of D1/D0 (in D1), used by
  the binomial; A5+$15A returns the remainder in D0, used by residue (B rem A) and
  MonRoll. Written as `/` and `%`.
- Max/min leaves are all `L > R ? L : R` / `L < R ? L : R`, operands re-read (GetBit and
  _L2X called again) for the chosen value; NaN picks the right operand.

## Bugs
- `DyBinomialInt` (float!float), `DyResidue` (bit result): in ANALYSIS.md §9.
