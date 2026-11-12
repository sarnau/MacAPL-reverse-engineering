# CODE 24 notes (APL Reference window)

## Headers
- Consulair's `pbCall(&pb, 0, trap)` glue is written as Retro68's
  `PBGetFInfoSync`/`PBOpenSync`/`PBSetFPosSync`/`PBReadSync`/`PBCloseSync`.

## Bugs
- `OpenReferenceWindow` (STR 338 locked, text handle leaks): in ANALYSIS.md §9.
