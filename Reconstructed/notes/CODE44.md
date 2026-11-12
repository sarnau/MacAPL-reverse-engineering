# CODE 44 notes

## Headers
- `LoadWorkspaceFile` ($2C0484) copies the 74-byte `SFReply` to `TaskRecord.fileInfoValid` (+$D4), so TaskRecord +$D4..+$11D is an SFReply. MacAPLTypes.h declares its fields one by one (`fileInfoValid` = good, `pad_D5` = copy, `fileType`, `fileVRefNum`, `fileVersion`, `wsName` = fName); the C copies with `BlockMove(reply, &CurTask.fileInfoValid, sizeof(SFReply))`.

## Bugs
- `LoadWorkspaceFile` (wsRoot leak), `QuadLoadCommon` (reply.version): in ANALYSIS.md §9.
