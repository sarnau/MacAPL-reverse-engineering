# CODE 13 notes
## New bugs
- **EditUndo** ($D0038): peeks and pops the exec stack of `gCurTask`, not the window's owner task. This is the same problem as CloseEditWindow (ANALYSIS row on CODE 6).
## Not fully certain
- `EditUndo` ($D0034) and `EditPaste` end some paths with a bare return. EditUndo's alert-cancel path is written `return 1` (D0 still holds the alert item); EditPaste's are written `return errNone` (D0 is left over). The only caller ignores the result.
