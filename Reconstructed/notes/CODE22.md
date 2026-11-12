# CODE 22 notes

## Reconstruction choices
- `SysMAC` is written as the intended code; the unloaded A4/A3 registers it really
  uses can't be expressed in C and are described in a BUG comment.

## Bugs
- `SysSTOP`/`SysTRACE`, `NLCollectFromSymtab`, `SysDL`, `SysNC`/`SysLOCK`/`SysHIDE`/`SysEX`,
  `CompileFunctionText`, `SysMAC`: in ANALYSIS.md §9.
