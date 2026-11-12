# CODE 43 notes

## New bug

- `NewWorkspace`, quad-PORTS block ($2B0A80/$2B0A84): `clr.l (0x10,A4)` twice,
  so `shape[0]` is cleared twice and `shape[1]` of the rank-2 empty char matrix
  is never set. Probably a typo for `shape[1] = 0`. Latent (QuadPORTS_Get
  rebuilds the value).

## Other

- Names written as `QUAD "XLOAD"` with local `#define QUAD "\xC2"` /
  `QUOTEQUAD "\xB2"`; the binary has one string table at $2B18EE.
- Default quad-CT written as the hex-float `0xFFC00000C99D6631p-110L`
  (exact SANE `3FD0 FFC00000C99D6631`).
- NLT and greeting (STR 330) lengths are sign-extended bytes, `(signed char)**h`.
