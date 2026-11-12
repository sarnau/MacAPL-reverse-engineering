# CODE 40 notes

- `CatenateBitMatrices`: the binary has two full copies of the lock / baseAddr /
  OpenPort / CopyBits / OffsetRect sequence (axis 0 and axis -1/1); the source
  shares it and picks the OffsetRect offsets with `if (axis == 0)`. Same calls,
  same order.
- `CatenateAlongAxis`: `leftChunk = rightChunk = 0` is not in the binary; it
  only silences -Wmaybe-uninitialized (every path to the copy loop sets both).
- The binary clears an unused frame slot (A6-$60) at entry; omitted.
