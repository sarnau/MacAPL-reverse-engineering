# CODE 24 notes (APL Reference window)

## Headers
- Consulair's `pbCall(&pb, 0, trap)` glue is written as Retro68's
  `PBGetFInfoSync`/`PBOpenSync`/`PBSetFPosSync`/`PBReadSync`/`PBCloseSync`.

## New bugs
- `OpenReferenceWindow`: when the user cancels SFGetFile it returns with the
  STR 338 handle still locked (`$180116`).
- `OpenReferenceWindow`: the text handle (up to 32000 bytes) leaks when
  PBOpen fails (`$1801FC`), and when SetFPos or Read fails (`$180228`,
  `$18032C`); after a failed Read the window stays open with an empty TE.
