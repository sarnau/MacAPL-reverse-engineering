# CODE 31 notes

- `ScalarKernelMultiply`'s A6-$24 (`dstIndex`) is read by the bit fast path and
  never written (the ANALYSIS bug). It is written as `long dstIndex = dstIndex;` so that
  gcc doesn't warn. The self-initialisation has no counterpart in the binary.
- **New bug (unreachable)**: in the integer-result branch, bits x bits adds the
  two bits (`add.l` at $1F01C6) instead of multiplying them. The branch is unreachable
  because SelectScalarKernel always asks for a float result. The integer branch
  also has no int x int case.
