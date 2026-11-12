# CODE 32 notes

- The decompile shows some loops as `while (count != 0) { ...; count--; }`; the
  asm of every loop in CODE 32-36 is `subq; addq; tst; beq`, i.e. `while (count--)`.
