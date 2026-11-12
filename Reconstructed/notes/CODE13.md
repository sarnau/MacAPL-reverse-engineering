# CODE 13 notes
## Not fully certain
- `EditUndo` ($D0034) and `EditPaste` end some paths with a bare return. EditUndo's alert-cancel path is written `return 1` (D0 still holds the alert item); EditPaste's are written `return errNone` (D0 is left over). The only caller ignores the result.
## Bugs
- `EditUndo` (exec stack of `gCurTask`): in ANALYSIS.md §9.
