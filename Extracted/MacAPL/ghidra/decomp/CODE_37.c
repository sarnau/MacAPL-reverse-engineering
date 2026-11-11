// ==== PrimGradeDown @ 00250000  size 860  callers: PrimGradeDown

/* ⍒ [high; C2_prims] */

APLError __consulair PrimGradeDown(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  bool bVar7;
  undefined1 auStack_60 [40];
  uint uStack_38;
  int iStack_34;
  int iStack_30;
  uint local_2c;
  uint local_28;
  int iStack_24;
  APLError local_20;
  int *piStack_1c;
  int iStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_20 = PeekValue(local_10,0);
  if (local_20 == errNone) {
    if ((*local_10[0])->rank == 1) {
      local_2c = (uint)(*local_10[0])->type;
      local_28 = ValueCount(local_10[0]);
      local_20 = NewValue(&local_14,(char *)0x0,tInt,1,local_28);
      if (local_20 == errNone) {
        (*local_14)[1].size = local_28;
        _HLock((Handle)local_14);
        _HLock((Handle)local_10[0]);
        puVar6 = auStack_60;
        iStack_18 = (int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2);
        piStack_1c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        for (iStack_24 = 0; iStack_24 < (int)local_28; iStack_24 = iStack_24 + 1) {
          *piStack_1c = iStack_24;
          piStack_1c = piStack_1c + 1;
        }
        local_28 = local_28 - 1;
        piStack_1c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        do {
          iStack_24 = 0;
          for (iStack_34 = 0; iVar1 = iStack_18, iStack_34 < (int)local_28;
              iStack_34 = iStack_34 + 1) {
            uStack_38 = 0;
            if (local_2c == 1) {
              uStack_38 = (uint)(*(byte *)(piStack_1c[iStack_34] + iStack_18) <
                                *(byte *)(piStack_1c[iStack_34 + 1] + iStack_18));
            }
            else if (local_2c == 2) {
              uStack_38 = (uint)(*(int *)(piStack_1c[iStack_34] * 4 + iStack_18) <
                                *(int *)(piStack_1c[iStack_34 + 1] * 4 + iStack_18));
            }
            else if (local_2c == 3) {
              iVar4 = piStack_1c[iStack_34];
              *(undefined4 *)(puVar6 + -4) = 0x2501e6;
              iVar3 = LMULS(iVar4,10);
              iVar2 = iStack_18;
              iVar4 = piStack_1c[iStack_34 + 1];
              *(undefined4 *)(puVar6 + -4) = 0x250202;
              iVar4 = LMULS(iVar4,10);
              *(int *)(puVar6 + -4) = iVar4 + iVar2;
              *(int *)(puVar6 + -8) = iVar3 + iVar1;
              *(undefined2 *)(puVar6 + -10) = 10;
              bVar7 = false;
              *(undefined4 *)(puVar6 + -0xe) = 0x25020e;
              _Pack4();
              puVar5 = puVar6 + -10;
              puVar6 = puVar6 + -10;
              if (bVar7) {
                uStack_38 = uStack_38 + 1;
                puVar6 = puVar5;
              }
            }
            else {
              if (local_2c != 4) {
                *(undefined4 *)(puVar6 + -4) = 0x250258;
                DisposeValue(local_14);
                return errDomain;
              }
              uStack_38 = (uint)(*(char *)(piStack_1c[iStack_34] + iStack_18) <
                                *(char *)(piStack_1c[iStack_34 + 1] + iStack_18));
            }
            if (uStack_38 != 0) {
              iStack_24 = iStack_24 + 1;
              iStack_30 = piStack_1c[iStack_34];
              piStack_1c[iStack_34] = piStack_1c[iStack_34 + 1];
              piStack_1c[iStack_34 + 1] = iStack_30;
            }
          }
        } while (iStack_24 != 0);
        if (gTasks[gCurTask].quadIO != 0) {
          local_28 = local_28 + 1;
          piStack_1c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
          for (iStack_24 = 0; iStack_24 < (int)local_28; iStack_24 = iStack_24 + 1) {
            *piStack_1c = *piStack_1c + 1;
            piStack_1c = piStack_1c + 1;
          }
        }
        *(undefined4 *)(puVar6 + -4) = 0x250342;
        _HUnlock((Handle)local_10[0]);
        *(undefined4 *)(puVar6 + -4) = 0x250348;
        _HUnlock((Handle)local_14);
        *(undefined4 *)(puVar6 + -4) = 0x25034c;
        PopAndDispose();
        *(undefined4 *)(puVar6 + -4) = 0x250354;
        local_20 = PushValue(local_14);
      }
    }
    else {
      local_20 = errRank;
    }
  }
  return local_20;
}


// ==== PrimGradeUp @ 00250360  size 860  callers: PrimGradeUp

/* ⍋ [high; C2_prims] */

APLError __consulair PrimGradeUp(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  char cVar7;
  bool bVar8;
  char cVar9;
  undefined1 auStack_60 [40];
  uint uStack_38;
  int iStack_34;
  int iStack_30;
  uint local_2c;
  uint local_28;
  int iStack_24;
  APLError local_20;
  int *piStack_1c;
  int iStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_20 = PeekValue(local_10,0);
  if (local_20 == errNone) {
    if ((*local_10[0])->rank == 1) {
      local_2c = (uint)(*local_10[0])->type;
      local_28 = ValueCount(local_10[0]);
      local_20 = NewValue(&local_14,(char *)0x0,tInt,1,local_28);
      if (local_20 == errNone) {
        (*local_14)[1].size = local_28;
        _HLock((Handle)local_14);
        _HLock((Handle)local_10[0]);
        puVar6 = auStack_60;
        iStack_18 = (int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2);
        piStack_1c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        for (iStack_24 = 0; iStack_24 < (int)local_28; iStack_24 = iStack_24 + 1) {
          *piStack_1c = iStack_24;
          piStack_1c = piStack_1c + 1;
        }
        local_28 = local_28 - 1;
        piStack_1c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        do {
          iStack_24 = 0;
          for (iStack_34 = 0; iVar1 = iStack_18, iStack_34 < (int)local_28;
              iStack_34 = iStack_34 + 1) {
            uStack_38 = 0;
            if (local_2c == 1) {
              uStack_38 = (uint)(*(byte *)(piStack_1c[iStack_34 + 1] + iStack_18) <
                                *(byte *)(piStack_1c[iStack_34] + iStack_18));
            }
            else if (local_2c == 2) {
              uStack_38 = (uint)(*(int *)(piStack_1c[iStack_34 + 1] * 4 + iStack_18) <
                                *(int *)(piStack_1c[iStack_34] * 4 + iStack_18));
            }
            else if (local_2c == 3) {
              iVar4 = piStack_1c[iStack_34];
              *(undefined4 *)(puVar6 + -4) = 0x250546;
              iVar3 = LMULS(iVar4,10);
              iVar2 = iStack_18;
              iVar4 = piStack_1c[iStack_34 + 1];
              *(undefined4 *)(puVar6 + -4) = 0x250562;
              iVar4 = LMULS(iVar4,10);
              *(int *)(puVar6 + -4) = iVar4 + iVar2;
              *(int *)(puVar6 + -8) = iVar3 + iVar1;
              *(undefined2 *)(puVar6 + -10) = 10;
              cVar7 = '\0';
              bVar8 = false;
              cVar9 = '\0';
              *(undefined4 *)(puVar6 + -0xe) = 0x25056e;
              _Pack4();
              puVar5 = puVar6 + -10;
              puVar6 = puVar6 + -10;
              if (!bVar8 && cVar9 == cVar7) {
                uStack_38 = uStack_38 + 1;
                puVar6 = puVar5;
              }
            }
            else {
              if (local_2c != 4) {
                *(undefined4 *)(puVar6 + -4) = 0x2505b8;
                DisposeValue(local_14);
                return errDomain;
              }
              uStack_38 = (uint)(*(char *)(piStack_1c[iStack_34 + 1] + iStack_18) <
                                *(char *)(piStack_1c[iStack_34] + iStack_18));
            }
            if (uStack_38 != 0) {
              iStack_24 = iStack_24 + 1;
              iStack_30 = piStack_1c[iStack_34];
              piStack_1c[iStack_34] = piStack_1c[iStack_34 + 1];
              piStack_1c[iStack_34 + 1] = iStack_30;
            }
          }
        } while (iStack_24 != 0);
        if (gTasks[gCurTask].quadIO != 0) {
          local_28 = local_28 + 1;
          piStack_1c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
          for (iStack_24 = 0; iStack_24 < (int)local_28; iStack_24 = iStack_24 + 1) {
            *piStack_1c = *piStack_1c + 1;
            piStack_1c = piStack_1c + 1;
          }
        }
        *(undefined4 *)(puVar6 + -4) = 0x2506a2;
        _HUnlock((Handle)local_10[0]);
        *(undefined4 *)(puVar6 + -4) = 0x2506a8;
        _HUnlock((Handle)local_14);
        *(undefined4 *)(puVar6 + -4) = 0x2506ac;
        PopAndDispose();
        *(undefined4 *)(puVar6 + -4) = 0x2506b4;
        local_20 = PushValue(local_14);
      }
    }
    else {
      local_20 = errRank;
    }
  }
  return local_20;
}


