# CODE 21 notes

## Reconstruction choices
- The 20-byte per-axis descriptor of `PrimIndex`/`AssignIndexed` is a local
  `AxisDesc` struct.
- `PrimBranch` reads the stop bit as `((APLFunction *)*h)->lines[lineNo - 2]`,
  the same address as the binary's `(N+1)*4 + $10`.

## Bugs
- `AssignIndexed`, `BuildIndexList_Dead`: in ANALYSIS.md §9.
