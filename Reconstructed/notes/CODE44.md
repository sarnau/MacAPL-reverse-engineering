# CODE 44 notes

## Header problems
- `LoadWorkspaceFile` ($2C0484) copies the 74-byte `SFReply` to `TaskRecord.fileInfoValid` (+$D4), which means TaskRecord +$D4..+$11D is an SFReply (good, copy, fType, vRefNum, version, fName). MacAPLTypes.h still declares only a byte there.

## New bugs
- `LoadWorkspaceFile` $2C0658: `NewWorkspaceTask` has just stored a new tWorkspace value (with its three children) in `wsRoot`. `WS_ReadValueTree(&pb, &wsRoot)` then overwrites the slot with the loaded root without freeing that value, so every load leaks it.
- `QuadLoadCommon` $2C0DC0: for a named load, the SFReply on the stack gets only `vRefNum` and `fName`. `version` stays uninitialised; LoadWorkspaceFile passes its low byte to `_GetFileInfo`/`_Open` as `ioVersNum` and copies it into `fileVersion`.
