# CODE 20 notes

- The four logical kernels (`ScalarAnd`, `ScalarNand`, `ScalarNor`, `ScalarOr`)
  are the same code except for `&&`/`||`, a final `!`, and `and.w`/`or.w`/`not.w`
  in the word path. The reconstruction writes them with one body macro
  (`LOGICAL_KERNEL`), so each element is still processed in the binary's order.
- `PrimMonadicNot` (picture left locked): in ANALYSIS.md §9.
