// ==== PrimMembership @ 00260000  size 2082  callers: jt_PrimMembership

/* A epsilon B: byte-boolean result of A's shape; linear search in B; floats compared exactly
   (FOCMP, no quad-CT). */

APLError __consulair PrimMembership(void)

{
  int iVar1;
  char cVar2;
  APLType AVar3;
  APLValueHandle h;
  uint count;
  int iVar4;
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
  extended80 tmpX;
  int rightCount;
  int n;
  int i_or_count;
  APLError err;
  byte *dst;
  void *rightData;
  void *leftData;
  APLValueHandle result;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&left,0);
  if ((err == errNone) && (err = PeekValue(&right,1), err == errNone)) {
    count = ValueCount(left);
    err = NewValue(&result,(char *)0x0,tByteBool,(*left)->rank,count);
    if (err == errNone) {
      for (i_or_count = 0; (uint)i_or_count < (uint)(*left)->rank; i_or_count = i_or_count + 1) {
        (&(*result)[1].size)[i_or_count] = (&(*left)[1].size)[i_or_count];
      }
      _HLock((Handle)left);
      _HLock((Handle)right);
      _HLock((Handle)result);
      leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
      dst = (byte *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
      i_or_count = ValueCount(result);
      iVar4 = ValueCount(right);
      peVar7 = &tmpX;
      peVar9 = &tmpX;
      peVar13 = &tmpX;
      peVar11 = &tmpX;
      peVar5 = &tmpX;
      peVar15 = &tmpX;
      switch((*left)->type) {
      case tChar:
        if ((*right)->type == tChar) {
          while (i_or_count = i_or_count + -1, i_or_count != -1) {
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              if (*(char *)leftData == *(char *)rightData) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 1);
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 1);
          }
        }
        else {
          err = errDomain;
          peVar15 = &tmpX;
        }
        break;
      case tInt:
        AVar3 = (*right)->type;
        if (AVar3 == tInt) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = &tmpX;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              if (*(int *)leftData == *(int *)rightData) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 4);
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 4);
          }
        }
        else if (AVar3 == tFloat) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = peVar5;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              iVar1 = *(int *)leftData;
              *(undefined4 *)((int)peVar5 + -4) = 0x26036e;
              _L2X(iVar1,&tmpX);
              *(extended80 **)((int)peVar5 + -4) = &tmpX;
              *(void **)((int)peVar5 + -8) = rightData;
              *(undefined2 *)((int)peVar5 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar5 + -0xe) = 0x260378;
              _Pack4();
              puVar6 = (undefined1 *)((int)peVar5 + -10);
              peVar5 = (extended80 *)((int)peVar5 + -10);
              if (bVar16) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 10);
              peVar5 = (extended80 *)puVar6;
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 4);
          }
        }
        else if (AVar3 == tByteBool) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = &tmpX;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              if ((int)(short)*(char *)rightData == *(int *)leftData) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 1);
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 4);
          }
        }
        else {
          err = errDomain;
          peVar15 = &tmpX;
        }
        break;
      case tFloat:
        AVar3 = (*right)->type;
        if (AVar3 == tInt) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = peVar9;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              iVar1 = *(int *)rightData;
              *(undefined4 *)((int)peVar9 + -4) = 0x260622;
              _L2X(iVar1,&tmpX);
              *(extended80 **)((int)peVar9 + -4) = &tmpX;
              *(void **)((int)peVar9 + -8) = leftData;
              *(undefined2 *)((int)peVar9 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar9 + -0xe) = 0x26062c;
              _Pack4();
              puVar10 = (undefined1 *)((int)peVar9 + -10);
              peVar9 = (extended80 *)((int)peVar9 + -10);
              if (bVar16) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 4);
              peVar9 = (extended80 *)puVar10;
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 10);
          }
        }
        else if (AVar3 == tFloat) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = peVar13;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            for (n = iVar4; n != 0; n = n + -1) {
              *(void **)((int)peVar13 + -4) = rightData;
              *(void **)((int)peVar13 + -8) = leftData;
              *(undefined2 *)((int)peVar13 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar13 + -0xe) = 0x260758;
              _Pack4();
              puVar14 = (undefined1 *)((int)peVar13 + -10);
              peVar13 = (extended80 *)((int)peVar13 + -10);
              if (bVar16) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 10);
              peVar13 = (extended80 *)puVar14;
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 10);
          }
        }
        else if (AVar3 == tByteBool) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = peVar11;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              cVar2 = *(char *)rightData;
              *(undefined4 *)((int)peVar11 + -4) = 0x2606be;
              _C2X(cVar2,&tmpX);
              *(extended80 **)((int)peVar11 + -4) = &tmpX;
              *(void **)((int)peVar11 + -8) = leftData;
              *(undefined2 *)((int)peVar11 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar11 + -0xe) = 0x2606c8;
              _Pack4();
              puVar12 = (undefined1 *)((int)peVar11 + -10);
              peVar11 = (extended80 *)((int)peVar11 + -10);
              if (bVar16) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 1);
              peVar11 = (extended80 *)puVar12;
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 10);
          }
        }
        else {
          err = errDomain;
          peVar15 = &tmpX;
        }
        break;
      case tByteBool:
        AVar3 = (*right)->type;
        if (AVar3 == tInt) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = &tmpX;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              if ((int)(short)*(char *)leftData == *(int *)rightData) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 4);
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 1);
          }
        }
        else if (AVar3 == tFloat) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = peVar7;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              cVar2 = *(char *)leftData;
              *(undefined4 *)((int)peVar7 + -4) = 0x26054e;
              _C2X(cVar2,&tmpX);
              *(extended80 **)((int)peVar7 + -4) = &tmpX;
              *(void **)((int)peVar7 + -8) = rightData;
              *(undefined2 *)((int)peVar7 + -10) = 8;
              bVar16 = false;
              *(undefined4 *)((int)peVar7 + -0xe) = 0x260558;
              _Pack4();
              puVar8 = (undefined1 *)((int)peVar7 + -10);
              peVar7 = (extended80 *)((int)peVar7 + -10);
              if (bVar16) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 10);
              peVar7 = (extended80 *)puVar8;
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 1);
          }
        }
        else if (AVar3 == tByteBool) {
          while( true ) {
            i_or_count = i_or_count + -1;
            peVar15 = &tmpX;
            if (i_or_count == -1) break;
            rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            *dst = 0;
            n = iVar4;
            while (n = n + -1, n != -1) {
              if (*(char *)leftData == *(char *)rightData) {
                *dst = 1;
                break;
              }
              rightData = (void *)((int)rightData + 1);
            }
            dst = dst + 1;
            leftData = (void *)((int)leftData + 1);
          }
        }
        else {
          err = errDomain;
          peVar15 = &tmpX;
        }
        break;
      default:
        err = errDomain;
        peVar15 = &tmpX;
        break;
      case tNested:
        err = errNotInThisVersion;
        peVar15 = &tmpX;
      }
      *(undefined4 *)((int)peVar15 + -4) = 0x2607f4;
      _HUnlock((Handle)left);
      *(undefined4 *)((int)peVar15 + -4) = 0x2607fa;
      _HUnlock((Handle)right);
      h = result;
      *(undefined4 *)((int)peVar15 + -4) = 0x260800;
      _HUnlock((Handle)h);
      if (err == errNone) {
        *(undefined4 *)((int)peVar15 + -4) = 0x26080c;
        PopAndDispose();
        *(undefined4 *)((int)peVar15 + -4) = 0x260810;
        PopAndDispose();
        *(undefined4 *)((int)peVar15 + -4) = 0x260818;
        err = PushValue(result);
      }
      else {
        *(undefined4 *)((int)peVar15 + -4) = 0x260828;
        DisposeValue(result);
      }
    }
  }
  return err;
}


