# CODE 31 notes

- `ScalarKernelMultiply`'s integer-result branch (unreachable: SelectScalarKernel always
  asks for a float result) has no int x int case. Its bits x bits addition: in ANALYSIS.md §9.
