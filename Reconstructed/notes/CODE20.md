# CODE 20 notes

- The four logical kernels (`ScalarAnd`, `ScalarNand`, `ScalarNor`, `ScalarOr`)
  are the same code except for `&&`/`||`, a final `!`, and `and.w`/`or.w`/`not.w`
  in the word path. The reconstruction writes them with one body macro
  (`LOGICAL_KERNEL`), so each element is still processed in the binary's order.
- **New bug**: `PrimMonadicNot` on a `tPict` locks the picture value
  (`HLock` at $14371E), then replaces `value` with the `ObjToPackedBool` copy and
  disposes that copy. The original picture is never unlocked: the final
  `HUnlock` is skipped because `value` is NULL. A picture variable stays locked.
