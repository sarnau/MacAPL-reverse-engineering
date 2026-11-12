# CODE 21 notes

## Headers
No problems found in the shared headers.

## Reconstruction choices
- The 20-byte per-axis descriptor of `PrimIndex`/`AssignIndexed` is a local
  `AxisDesc` struct.
- `PrimBranch` reads the stop bit as `((APLFunction *)*h)->lines[lineNo - 2]`,
  the same address as the binary's `(N+1)*4 + $10`.

## New bugs
- `AssignIndexed` ($151262): after the per-axis loop for `N[I;J]` it tests
  `gScalarExtent > $7FFFFFFF` with a signed compare, which is never true, so
  gScalarExtent stays -1 and a bitmap result value is created with width -1
  (the intended value would also have been the first axis, not the last).
- `BuildIndexList_Dead` (unreachable): `ObjDeepCopy` can allocate, but the
  element pointer into R ($151980) and the dereferenced new list ($1519DA)
  are not re-read afterwards.
