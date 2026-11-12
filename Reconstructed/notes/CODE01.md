# CODE 1 notes (src/CODE01_main.c)

Only the application code from $10A04 is reconstructed; $10000-$10A02 is the Consulair runtime.

## Headers
- `void main(void)` (MacAPLProto.h) draws -Wmain from gcc; silenced with a local
  `#pragma GCC diagnostic ignored "-Wmain"`.
- `ScrollStepActionGlue` really starts at $132DA (`move.l (SP)+,A0`); Ghidra's function starts two
  bytes in at $132DC. DoMouseDown passes $132DA to TrackControl for the SI 'Speed' slider ($12E9C),
  so the "no reference found" comments on it and on `ScrollStepAction` are wrong. The glue is
  described, not written (CONVENTIONS); the C passes `ScrollStepAction`. Same for the HScrollAction
  and VScrollAction glues at $1305A and $131B8.
- `CallDyadicPrim(gCurItem.a)` is sign-extended in the binary ($1103E, ext.w/ext.l), so
  `ExecItem.a` was presumably a `char` in the source; no behavioural difference.

## New bugs
- `CharQueueAppend` ($13570-$13610): the full test and the compaction use readPos (+$C) and
  writePos (+8) the wrong way round (the reader, `GetInputChar`, takes data[readPos++]). A queue that
  fills before it has been read to the end is neither grown nor compacted; the byte is written past
  the end of the handle (e.g. pasting more than the type-ahead queue holds, $A6-$10 = 150 bytes at
  first).
- `CharQueueAppend` ($1361C): on the grow path it calls `HUnlock(*h)` instead of `HUnlock(h)`, so
  `SetHandleSize(h, size + 100)` runs on a still locked handle (result unchecked).
- `DoKeyDown` ($134C2, $13504): the edit-window paths end with a bare `return`; D0 still holds the
  window's refCon (the edit index; LMULS keeps D0), which DoOneEvent returns as an error: typing in
  edit window 1, 2 or 3 reports error 1, 2 or 3. Effect inferred.
- `DoKeyDown` ($13422): the session-window beep path (input not accepted) also ends with a bare
  `return`; D0 holds 1 (the condition byte) unless SysBeep changes it, i.e. errUnexpected. Written
  as `return 1`; uncertain.
- `DoMouseDown` ($12DBC): a click in an edit window's text goes to `gEdits[gCurEdit].te` without
  first setting gCurEdit from the window's refCon (the scroll-bar path does). Effect inferred.

## Not fully certain
- The two DoKeyDown return values above depend on what the bare `return` leaves in D0.
- InterpStep's four "find the enclosing line item" loops are written out inline as in the binary
  (the binary has four copies).
