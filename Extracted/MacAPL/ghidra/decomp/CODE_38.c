// ==== PrimMembership @ 00260000  size 2082  callers: jt_PrimMembership

/* A epsilon B: byte-boolean result of A's shape; linear search in B; floats compared exactly
   (FOCMP, no quad-CT). */

APLError __consulair PrimMembership(void)

{
  char cVar1;
  APLType AVar2;
  int iVar3;
  int *piVar4;
  APLValueHandle h;
  uint count;
  extended80 *peVar5;
  undefined1 *puVar6;
  extended80 *peVar7;
  undefined1 *puVar8;
  extended80 *peVar9;
  undefined1 *puVar10;
  extended80 *peVar11;
  undefined1 *puVar12;
  extended80 *peVar13;
  undefined1 *puVar14;
  extended80 *peVar15;
  bool bVar16;
  extended80 aeStack_5c [4];
  int iStack_34;
  int iStack_30;
  uint local_2c;
  APLError local_28;
  undefined1 *puStack_24;
  int *piStack_20;
  int *piStack_1c;
  APLValueHandle local_18;
  APLValueHandle ppAStack_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_28 = PeekValue(local_10,0);
  if ((local_28 == errNone) && (local_28 = PeekValue(&ppAStack_14,1), local_28 == errNone)) {
    count = ValueCount(local_10[0]);
    local_28 = NewValue(&local_18,(char *)0x0,tByteBool,(*local_10[0])->rank,count);
    if (local_28 == errNone) {
      for (local_2c = 0; local_2c < (*local_10[0])->rank; local_2c = local_2c + 1) {
        (&(*local_18)[1].size)[local_2c] = (&(*local_10[0])[1].size)[local_2c];
      }
      _HLock((Handle)local_10[0]);
      _HLock((Handle)ppAStack_14);
      _HLock((Handle)local_18);
      piStack_1c = (int *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
      puStack_24 = (undefined1 *)((int)&(*local_18)[1].size + (uint)(byte)((*local_18)->rank << 2));
      local_2c = ValueCount(local_18);
      iStack_34 = ValueCount(ppAStack_14);
      peVar7 = aeStack_5c;
      peVar9 = aeStack_5c;
      peVar13 = aeStack_5c;
      peVar11 = aeStack_5c;
      peVar5 = aeStack_5c;
      peVar15 = aeStack_5c;
      switch((*local_10[0])->type) {
      case tChar:
        if ((*ppAStack_14)->type == tChar) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            *puStack_24 = 0;
            iStack_30 = iStack_34;
            while (iStack_30 = iStack_30 + -1, iStack_30 != -1) {
              if (*(char *)piStack_1c == *(char *)piStack_20) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = (int *)((int)piStack_20 + 1);
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = (int *)((int)piStack_1c + 1);
          }
          local_2c = -1;
          peVar15 = aeStack_5c;
        }
        else {
          local_28 = errDomain;
          peVar15 = aeStack_5c;
        }
        break;
      case tInt:
        AVar2 = (*ppAStack_14)->type;
        if (AVar2 == tInt) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            *puStack_24 = 0;
            iStack_30 = iStack_34;
            while (iStack_30 = iStack_30 + -1, iStack_30 != -1) {
              if (*piStack_1c == *piStack_20) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = piStack_20 + 1;
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = piStack_1c + 1;
          }
          local_2c = -1;
        }
        else if (AVar2 == tFloat) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            iStack_30 = iStack_34;
            *puStack_24 = 0;
            while( true ) {
              piVar4 = piStack_20;
              iStack_30 = iStack_30 + -1;
              if (iStack_30 == -1) break;
              iVar3 = *piStack_1c;
              *(undefined4 *)((int)peVar5 + -4) = 0x26036e;
              _L2X(iVar3,aeStack_5c);
              *(extended80 **)((int)peVar5 + -4) = aeStack_5c;
              *(int **)((int)peVar5 + -8) = piVar4;
              *(undefined2 *)((int)peVar5 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar5 + -0xe) = 0x260378;
              _Pack4();
              puVar6 = (undefined1 *)((int)peVar5 + -10);
              peVar5 = (extended80 *)((int)peVar5 + -10);
              if (bVar16) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = (int *)((int)piStack_20 + 10);
              peVar5 = (extended80 *)puVar6;
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = piStack_1c + 1;
          }
          local_2c = -1;
          peVar15 = peVar5;
        }
        else if (AVar2 == tByteBool) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            *puStack_24 = 0;
            iStack_30 = iStack_34;
            while (iStack_30 = iStack_30 + -1, iStack_30 != -1) {
              if ((int)(short)*(char *)piStack_20 == *piStack_1c) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = (int *)((int)piStack_20 + 1);
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = piStack_1c + 1;
          }
          local_2c = -1;
          peVar15 = aeStack_5c;
        }
        else {
          local_28 = errDomain;
          peVar15 = aeStack_5c;
        }
        break;
      case tFloat:
        AVar2 = (*ppAStack_14)->type;
        if (AVar2 == tInt) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            iStack_30 = iStack_34;
            *puStack_24 = 0;
            while( true ) {
              piVar4 = piStack_1c;
              iStack_30 = iStack_30 + -1;
              if (iStack_30 == -1) break;
              iVar3 = *piStack_20;
              *(undefined4 *)((int)peVar9 + -4) = 0x260622;
              _L2X(iVar3,aeStack_5c);
              *(extended80 **)((int)peVar9 + -4) = aeStack_5c;
              *(int **)((int)peVar9 + -8) = piVar4;
              *(undefined2 *)((int)peVar9 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar9 + -0xe) = 0x26062c;
              _Pack4();
              puVar10 = (undefined1 *)((int)peVar9 + -10);
              peVar9 = (extended80 *)((int)peVar9 + -10);
              if (bVar16) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = piStack_20 + 1;
              peVar9 = (extended80 *)puVar10;
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = (int *)((int)piStack_1c + 10);
          }
          local_2c = -1;
          peVar15 = peVar9;
        }
        else if (AVar2 == tFloat) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            iStack_30 = iStack_34;
            *puStack_24 = 0;
            while (iVar3 = iStack_30 + -1, bVar16 = iStack_30 != 0, iStack_30 = iVar3, bVar16) {
              *(int **)((int)peVar13 + -4) = piStack_20;
              *(int **)((int)peVar13 + -8) = piStack_1c;
              *(undefined2 *)((int)peVar13 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar13 + -0xe) = 0x260758;
              _Pack4();
              puVar14 = (undefined1 *)((int)peVar13 + -10);
              peVar13 = (extended80 *)((int)peVar13 + -10);
              if (bVar16) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = (int *)((int)piStack_20 + 10);
              peVar13 = (extended80 *)puVar14;
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = (int *)((int)piStack_1c + 10);
          }
          local_2c = -1;
          peVar15 = peVar13;
        }
        else if (AVar2 == tByteBool) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            iStack_30 = iStack_34;
            *puStack_24 = 0;
            while( true ) {
              piVar4 = piStack_1c;
              iStack_30 = iStack_30 + -1;
              if (iStack_30 == -1) break;
              cVar1 = *(char *)piStack_20;
              *(undefined4 *)((int)peVar11 + -4) = 0x2606be;
              _C2X(cVar1,aeStack_5c);
              *(extended80 **)((int)peVar11 + -4) = aeStack_5c;
              *(int **)((int)peVar11 + -8) = piVar4;
              *(undefined2 *)((int)peVar11 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar11 + -0xe) = 0x2606c8;
              _Pack4();
              puVar12 = (undefined1 *)((int)peVar11 + -10);
              peVar11 = (extended80 *)((int)peVar11 + -10);
              if (bVar16) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = (int *)((int)piStack_20 + 1);
              peVar11 = (extended80 *)puVar12;
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = (int *)((int)piStack_1c + 10);
          }
          local_2c = -1;
          peVar15 = peVar11;
        }
        else {
          local_28 = errDomain;
          peVar15 = aeStack_5c;
        }
        break;
      case tByteBool:
        AVar2 = (*ppAStack_14)->type;
        if (AVar2 == tInt) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            *puStack_24 = 0;
            iStack_30 = iStack_34;
            while (iStack_30 = iStack_30 + -1, iStack_30 != -1) {
              if ((int)(short)*(char *)piStack_1c == *piStack_20) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = piStack_20 + 1;
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = (int *)((int)piStack_1c + 1);
          }
          local_2c = -1;
          peVar15 = aeStack_5c;
        }
        else if (AVar2 == tFloat) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            iStack_30 = iStack_34;
            *puStack_24 = 0;
            while( true ) {
              piVar4 = piStack_20;
              iStack_30 = iStack_30 + -1;
              if (iStack_30 == -1) break;
              cVar1 = *(char *)piStack_1c;
              *(undefined4 *)((int)peVar7 + -4) = 0x26054e;
              _C2X(cVar1,aeStack_5c);
              *(extended80 **)((int)peVar7 + -4) = aeStack_5c;
              *(int **)((int)peVar7 + -8) = piVar4;
              *(undefined2 *)((int)peVar7 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar7 + -0xe) = 0x260558;
              _Pack4();
              puVar8 = (undefined1 *)((int)peVar7 + -10);
              peVar7 = (extended80 *)((int)peVar7 + -10);
              if (bVar16) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = (int *)((int)piStack_20 + 10);
              peVar7 = (extended80 *)puVar8;
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = (int *)((int)piStack_1c + 1);
          }
          local_2c = -1;
          peVar15 = peVar7;
        }
        else if (AVar2 == tByteBool) {
          while (local_2c = local_2c + -1, local_2c != -1) {
            piStack_20 = (int *)((int)&(*ppAStack_14)[1].size +
                                (uint)(byte)((*ppAStack_14)->rank << 2));
            *puStack_24 = 0;
            iStack_30 = iStack_34;
            while (iStack_30 = iStack_30 + -1, iStack_30 != -1) {
              if (*(char *)piStack_1c == *(char *)piStack_20) {
                *puStack_24 = 1;
                break;
              }
              piStack_20 = (int *)((int)piStack_20 + 1);
            }
            puStack_24 = puStack_24 + 1;
            piStack_1c = (int *)((int)piStack_1c + 1);
          }
          local_2c = -1;
          peVar15 = aeStack_5c;
        }
        else {
          local_28 = errDomain;
          peVar15 = aeStack_5c;
        }
        break;
      default:
        local_28 = errDomain;
        peVar15 = aeStack_5c;
        break;
      case tNested:
        local_28 = errNotInThisVersion;
        peVar15 = aeStack_5c;
      }
      *(undefined4 *)((int)peVar15 + -4) = 0x2607f4;
      _HUnlock((Handle)local_10[0]);
      *(undefined4 *)((int)peVar15 + -4) = 0x2607fa;
      _HUnlock((Handle)ppAStack_14);
      h = local_18;
      *(undefined4 *)((int)peVar15 + -4) = 0x260800;
      _HUnlock((Handle)h);
      if (local_28 == errNone) {
        *(undefined4 *)((int)peVar15 + -4) = 0x26080c;
        PopAndDispose();
        *(undefined4 *)((int)peVar15 + -4) = 0x260810;
        PopAndDispose();
        *(undefined4 *)((int)peVar15 + -4) = 0x260818;
        local_28 = PushValue(local_18);
      }
      else {
        *(undefined4 *)((int)peVar15 + -4) = 0x260828;
        DisposeValue(local_18);
      }
    }
  }
  return local_28;
}


