# CODE 43 notes

- Names written as `QUAD "XLOAD"` with local `#define QUAD "\xC2"` /
  `QUOTEQUAD "\xB2"`; the binary has one string table at $2B18EE.
- Default quad-CT written as the hex-float `0xFFC00000C99D6631p-110L`
  (exact SANE `3FD0 FFC00000C99D6631`).
- NLT and greeting (STR 330) lengths are sign-extended bytes, `(signed char)**h`.
- `NewWorkspace` (⎕PORTS shape[0] cleared twice): in ANALYSIS.md §9.
