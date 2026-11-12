# CODE 5 notes (src/CODE05_values.c)

## Reconstruction choices
- `LookupName` initialises `tbl` to NULL, which the binary doesn't; every path that reads it sets
  it first, so behaviour is unchanged.

## Bugs
- `NewValue` (rowBytes), `ElementPtr`: in ANALYSIS.md §9.
