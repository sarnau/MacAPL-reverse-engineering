# CODE 46 notes

- No AppleTalk parameter-block types in the headers or Retro68's Multiverse.h.
  The file defines a local `NetPB` (CntrlParam header + Inside Macintosh II
  registerName / lookupName / removeName / openATPSkt fields at +$1C). Could
  move to MacAPLTypes.h.
- Consulair's `pbCall(pb, 0, trap)` glue is written as `PBOpenSync` /
  `PBControlSync`.
- `ATP_OpenSocket` returns `pb.ioResult`, not the call's D0 (same value, sync).
