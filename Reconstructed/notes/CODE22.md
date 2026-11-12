# CODE 22 notes

## Unsure
- `SysMAC` ($161068): the asm dereferences A4 (code value) and A3 (result) as
  handles, but those registers are never loaded in the function: PeekValue and
  NewValue write to A6-$40/-$44 (which HLock/HUnlock/PushValue use), and every
  call is bracketed by `movem.l A3/A4` saves, as for register variables whose
  address was taken. On entry A4 is CallSystemName's jump-table pointer
  (`lea jt_SysMAC,A4` at $80DE2, preserved around the `jsr`), so the code
  address is computed from the JMP opcode of the jump-table entry, and D0 is
  stored through the caller's A3. This contradicts ANALYSIS's "it locks the
  argument, points A0 at its first data byte" (✔︎ rechecked). The C is written
  as the intended code with the register behaviour in a BUG comment, since it
  can't be expressed in C. Worth a second look.

## New bugs (not in ANALYSIS.md)
- `SysSTOP` $161404/$1614F4 and `SysTRACE` $161730/$161820: the result's data
  pointer is computed from the handle itself, not `*result` (no dereference), so
  the 0/1 flags are written into the master-pointer block (corrupting other
  handles' master pointers) and the result's own data is never set.
- `SysSTOP` $1615E0 / `SysTRACE` $16190C: `origLines` is only set when A is
  non-empty; with an empty A the exit compares with an uninitialized slot and
  normally disposes A while it is still on the value stack (it may be a named
  variable).
- `SysSTOP`/`SysTRACE`: the looked-up object isn't checked to be a function; a
  variable's shape and data are read as a line count and line handles.
- `NLCollectFromSymtab` $162638: always returns errNone, so SysNL's checks after
  it never fire and AppendData errors are lost.
- `SysDL` $161242: a non-numeric B returns errDomain with B left locked.
- `SysNC` $160D44, `SysLOCK` $16195A, `SysHIDE` $161A78, `SysEX` $161B96: the
  PeekValue error isn't checked before `*name` is used.
- `CompileFunctionText` $160318: the NewValue error for a local is not checked
  (DefineName then gets a stale handle).
