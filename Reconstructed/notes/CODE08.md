# CODE 8 notes (src/CODE08_dispatch.c)

## New bugs
- `ScalarDyadic` ($8070E): only the left operand's type is checked (char needs char; nested,
  function, workspace give DOMAIN). A nested, function or workspace right operand with a numeric
  left operand is not rejected and goes on to SelectScalarKernel and the kernel.
- `ScalarDyadic` ($808D2/$8090E): a `tPict` operand (type 12) is also converted with
  `ObjToPackedBool`, like a byte boolean (intended or not; recorded for the converter's owner).
