# CODE 10 notes
- `InitApplication` calls `LoadWorkspaceFile(&reply, n1)` with D1 never loaded ($A02A4). D1 still holds whatever the code before left there: 3*$D2 from the gEdits loop on the first file, later the entry-skip byte (1 or 2), so it is never 0 and ⎕LX always runs (in ANALYSIS.md §9). The reconstruction passes -1.
- The SFReply built for each Finder file sets only vRefNum and fName (64 bytes copied). good, copy, fType and version stay uninitialized.
