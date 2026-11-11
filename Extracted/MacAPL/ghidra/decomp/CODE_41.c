// ==== PrimIndexOf @ 00290000  size 2108  callers: jt_PrimIndexOf

/* A iota B: A must be a vector (errRank). For each element of B the first position in A, quad-IO +
   position, or
    quad-IO + count(A) when absent. Linear search; floats compared exactly (FOCMP, no quad-CT,
   unlike '='). */

APLError __consulair PrimIndexOf(void)

{
  int iVar1;
  char cVar2;
  APLType AVar3;
  int *piVar4;
  APLValueHandle ppAVar5;
  extended80 *peVar6;
  undefined1 *puVar7;
  extended80 *peVar8;
  undefined1 *puVar9;
  extended80 *peVar10;
  undefined1 *puVar11;
  extended80 *peVar12;
  undefined1 *puVar13;
  extended80 *peVar14;
  undefined1 *puVar15;
  extended80 *peVar16;
  bool bVar17;
  extended80 aeStack_60 [4];
  int *piStack_38;
  int *piStack_34;
  int *piStack_30;
  uint local_2c;
  uint local_28;
  int iStack_24;
  int local_20;
  APLError local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_1c = PeekValue(local_10,0);
  if ((local_1c == errNone) && (local_1c = PeekValue(&local_14,1), local_1c == errNone)) {
    if ((*local_10[0])->rank < 2) {
      local_18 = (APLValueHandle)0x0;
      local_28 = ValueCount(local_14);
      local_2c = (uint)(*local_14)->rank;
      local_1c = NewValue(&local_18,(char *)0x0,tInt,(*local_14)->rank,local_28);
      peVar16 = aeStack_60;
      if (local_1c == errNone) {
        for (local_20 = 0; local_20 < (int)local_2c; local_20 = local_20 + 1) {
          (&(*local_18)[1].size)[local_20] = (&(*local_14)[1].size)[local_20];
        }
        _HLock((Handle)local_10[0]);
        _HLock((Handle)local_14);
        _HLock((Handle)local_18);
        piStack_30 = (int *)((int)&(*local_18)[1].size + (uint)(byte)((*local_18)->rank << 2));
        piStack_34 = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        iStack_24 = ValueCount(local_10[0]);
        peVar6 = aeStack_60;
        peVar10 = aeStack_60;
        peVar14 = aeStack_60;
        peVar12 = aeStack_60;
        peVar8 = aeStack_60;
        peVar16 = aeStack_60;
        local_2c = gTasks[gCurTask].quadIO;
        AVar3 = (*local_14)->type;
        if (AVar3 == tChar) {
          if ((*local_10[0])->type == tChar) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              local_20 = 0;
              for (piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                       (uint)(byte)((*local_10[0])->rank << 2));
                  (local_20 < iStack_24 && (*(char *)piStack_38 != *(char *)piStack_34));
                  piStack_38 = (int *)((int)piStack_38 + 1)) {
                local_20 = local_20 + 1;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = (int *)((int)piStack_34 + 1);
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = aeStack_60;
          }
          else {
            local_1c = errDomain;
            peVar16 = aeStack_60;
          }
        }
        else if (AVar3 == tInt) {
          AVar3 = (*local_10[0])->type;
          if (AVar3 == tInt) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              local_20 = 0;
              for (piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                       (uint)(byte)((*local_10[0])->rank << 2));
                  (local_20 < iStack_24 && (*piStack_38 != *piStack_34));
                  piStack_38 = piStack_38 + 1) {
                local_20 = local_20 + 1;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = piStack_34 + 1;
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = aeStack_60;
          }
          else if (AVar3 == tFloat) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                  (uint)(byte)((*local_10[0])->rank << 2));
              for (local_20 = 0; piVar4 = piStack_38, local_20 < iStack_24; local_20 = local_20 + 1)
              {
                iVar1 = *piStack_34;
                *(undefined4 *)((int)peVar6 + -4) = 0x290384;
                _L2X(iVar1,aeStack_60);
                *(extended80 **)((int)peVar6 + -4) = aeStack_60;
                *(int **)((int)peVar6 + -8) = piVar4;
                *(undefined2 *)((int)peVar6 + -10) = 8;
                bVar17 = false;
                *(undefined4 *)((int)peVar6 + -0xe) = 0x29038e;
                _Pack4();
                puVar7 = (undefined1 *)((int)peVar6 + -10);
                peVar6 = (extended80 *)((int)peVar6 + -10);
                if (bVar17) break;
                piStack_38 = (int *)((int)piStack_38 + 10);
                peVar6 = (extended80 *)puVar7;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = piStack_34 + 1;
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = peVar6;
          }
          else if (AVar3 == tByteBool) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              local_20 = 0;
              for (piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                       (uint)(byte)((*local_10[0])->rank << 2));
                  (local_20 < iStack_24 && ((int)(short)*(char *)piStack_38 != *piStack_34));
                  piStack_38 = (int *)((int)piStack_38 + 1)) {
                local_20 = local_20 + 1;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = piStack_34 + 1;
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = aeStack_60;
          }
          else {
            local_1c = errDomain;
            peVar16 = aeStack_60;
          }
        }
        else if (AVar3 == tFloat) {
          AVar3 = (*local_10[0])->type;
          if (AVar3 == tInt) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                  (uint)(byte)((*local_10[0])->rank << 2));
              for (local_20 = 0; piVar4 = piStack_34, local_20 < iStack_24; local_20 = local_20 + 1)
              {
                iVar1 = *piStack_38;
                *(undefined4 *)((int)peVar10 + -4) = 0x290638;
                _L2X(iVar1,aeStack_60);
                *(extended80 **)((int)peVar10 + -4) = aeStack_60;
                *(int **)((int)peVar10 + -8) = piVar4;
                *(undefined2 *)((int)peVar10 + -10) = 8;
                bVar17 = false;
                *(undefined4 *)((int)peVar10 + -0xe) = 0x290642;
                _Pack4();
                puVar11 = (undefined1 *)((int)peVar10 + -10);
                peVar10 = (extended80 *)((int)peVar10 + -10);
                if (bVar17) break;
                piStack_38 = piStack_38 + 1;
                peVar10 = (extended80 *)puVar11;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = (int *)((int)piStack_34 + 10);
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = peVar10;
          }
          else if (AVar3 == tFloat) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                  (uint)(byte)((*local_10[0])->rank << 2));
              for (local_20 = 0; local_20 < iStack_24; local_20 = local_20 + 1) {
                *(int **)((int)peVar14 + -4) = piStack_34;
                *(int **)((int)peVar14 + -8) = piStack_38;
                *(undefined2 *)((int)peVar14 + -10) = 8;
                bVar17 = false;
                *(undefined4 *)((int)peVar14 + -0xe) = 0x29076c;
                _Pack4();
                puVar15 = (undefined1 *)((int)peVar14 + -10);
                peVar14 = (extended80 *)((int)peVar14 + -10);
                if (bVar17) break;
                piStack_38 = (int *)((int)piStack_38 + 10);
                peVar14 = (extended80 *)puVar15;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = (int *)((int)piStack_34 + 10);
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = peVar14;
          }
          else if (AVar3 == tByteBool) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                  (uint)(byte)((*local_10[0])->rank << 2));
              for (local_20 = 0; piVar4 = piStack_34, local_20 < iStack_24; local_20 = local_20 + 1)
              {
                cVar2 = *(char *)piStack_38;
                *(undefined4 *)((int)peVar12 + -4) = 0x2906d2;
                _C2X(cVar2,aeStack_60);
                *(extended80 **)((int)peVar12 + -4) = aeStack_60;
                *(int **)((int)peVar12 + -8) = piVar4;
                *(undefined2 *)((int)peVar12 + -10) = 8;
                bVar17 = false;
                *(undefined4 *)((int)peVar12 + -0xe) = 0x2906dc;
                _Pack4();
                puVar13 = (undefined1 *)((int)peVar12 + -10);
                peVar12 = (extended80 *)((int)peVar12 + -10);
                if (bVar17) break;
                piStack_38 = (int *)((int)piStack_38 + 1);
                peVar12 = (extended80 *)puVar13;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = (int *)((int)piStack_34 + 10);
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = peVar12;
          }
          else {
            local_1c = errDomain;
            peVar16 = aeStack_60;
          }
        }
        else if (AVar3 == tByteBool) {
          AVar3 = (*local_10[0])->type;
          if (AVar3 == tInt) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              local_20 = 0;
              for (piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                       (uint)(byte)((*local_10[0])->rank << 2));
                  (local_20 < iStack_24 && ((int)(short)*(char *)piStack_34 != *piStack_38));
                  piStack_38 = piStack_38 + 1) {
                local_20 = local_20 + 1;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = (int *)((int)piStack_34 + 1);
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
          }
          else if (AVar3 == tFloat) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                  (uint)(byte)((*local_10[0])->rank << 2));
              for (local_20 = 0; piVar4 = piStack_38, local_20 < iStack_24; local_20 = local_20 + 1)
              {
                cVar2 = *(char *)piStack_34;
                *(undefined4 *)((int)peVar8 + -4) = 0x290566;
                _C2X(cVar2,aeStack_60);
                *(extended80 **)((int)peVar8 + -4) = aeStack_60;
                *(int **)((int)peVar8 + -8) = piVar4;
                *(undefined2 *)((int)peVar8 + -10) = 8;
                bVar17 = false;
                *(undefined4 *)((int)peVar8 + -0xe) = 0x290570;
                _Pack4();
                puVar9 = (undefined1 *)((int)peVar8 + -10);
                peVar8 = (extended80 *)((int)peVar8 + -10);
                if (bVar17) break;
                piStack_38 = (int *)((int)piStack_38 + 10);
                peVar8 = (extended80 *)puVar9;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = (int *)((int)piStack_34 + 1);
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = peVar8;
          }
          else if (AVar3 == tByteBool) {
            while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
              local_20 = 0;
              for (piStack_38 = (int *)((int)&(*local_10[0])[1].size +
                                       (uint)(byte)((*local_10[0])->rank << 2));
                  (local_20 < iStack_24 && (*(char *)piStack_38 != *(char *)piStack_34));
                  piStack_38 = (int *)((int)piStack_38 + 1)) {
                local_20 = local_20 + 1;
              }
              *piStack_30 = local_2c + local_20;
              piStack_34 = (int *)((int)piStack_34 + 1);
              piStack_30 = piStack_30 + 1;
            }
            local_28 = 0xffffffff;
            peVar16 = aeStack_60;
          }
          else {
            local_1c = errDomain;
            peVar16 = aeStack_60;
          }
        }
        else {
          local_1c = errDomain;
          peVar16 = aeStack_60;
        }
      }
      *(undefined4 *)((int)peVar16 + -4) = 0x290804;
      _HUnlock((Handle)local_10[0]);
      *(undefined4 *)((int)peVar16 + -4) = 0x29080a;
      _HUnlock((Handle)local_14);
      ppAVar5 = local_18;
      if (local_18 != (APLValueHandle)0x0) {
        *(undefined4 *)((int)peVar16 + -4) = 0x290818;
        _HUnlock((Handle)ppAVar5);
        if (local_1c == errNone) {
          *(undefined4 *)((int)peVar16 + -4) = 0x290824;
          PopAndDispose();
          *(undefined4 *)((int)peVar16 + -4) = 0x290828;
          PopAndDispose();
          ppAVar5 = local_18;
          *(undefined4 *)((int)peVar16 + -4) = 0x290830;
          local_1c = PushValue(ppAVar5);
        }
      }
    }
    else {
      local_1c = errRank;
    }
  }
  return local_1c;
}


