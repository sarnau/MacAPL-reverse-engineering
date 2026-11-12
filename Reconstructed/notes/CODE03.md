# CODE 3 notes (src/CODE03_update.c)

## New bugs
- `TEShowCaret` ($30274): the TE record pointer (`*tE0`, in A4) is kept across `TEScroll`, which can
  move memory; the following read of `destRect.right` ($30522) may use a stale pointer. Latent.
