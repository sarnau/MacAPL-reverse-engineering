# CODE 2 notes (src/CODE02_menus.c)

## Headers
- `ReturnZeroPascalGlue` ($20000) is glue and is described, not written (CONVENTIONS).

## New bugs
- `ExportScrap` ($20068): `gPrivScrap` is locked for PutScrap and never unlocked (nothing in the
  program unlocks it); later `GetScrap` calls into it have to grow a locked handle.
