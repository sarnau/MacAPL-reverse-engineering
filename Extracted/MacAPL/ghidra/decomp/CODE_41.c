// ==== PrimIndexOf @ 00290000  size 2108  callers: jt_PrimIndexOf

/* A iota B: A must be a vector (errRank). For each element of B the first position in A, quad-IO +
   position, or
    quad-IO + count(A) when absent. Linear search; floats compared exactly (FOCMP, no quad-CT,
   unlike '=').
    The errDomain exit unlocks the result but never disposes it ($290818-$290834). */

APLError __consulair PrimIndexOf(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  byte rank;
  APLType AVar4;
  APLValueHandle ppAVar5;
  int iVar6;
  extended80 *peVar7;
  undefined1 *puVar8;
  extended80 *peVar9;
  undefined1 *puVar10;
  extended80 *peVar11;
  undefined1 *puVar12;
  extended80 *peVar13;
  undefined1 *puVar14;
  extended80 *peVar15;
  undefined1 *puVar16;
  extended80 *peVar17;
  bool bVar18;
  extended80 tmpX;
  void *leftData;
  void *rightData;
  int *dst;
  uint rank_or_io;
  uint count;
  int leftCount;
  int i;
  APLError err;
  APLValueHandle result;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&left,0);
  if ((err == errNone) && (err = PeekValue(&right,1), err == errNone)) {
    if ((*left)->rank < 2) {
      result = (APLValueHandle)0x0;
      count = ValueCount(right);
      rank = (*right)->rank;
      err = NewValue(&result,(char *)0x0,tInt,rank,count);
      peVar17 = &tmpX;
      if (err == errNone) {
        for (i = 0; i < (int)(uint)rank; i = i + 1) {
          (&(*result)[1].size)[i] = (&(*right)[1].size)[i];
        }
        _HLock((Handle)left);
        _HLock((Handle)right);
        _HLock((Handle)result);
        dst = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
        iVar6 = ValueCount(left);
        peVar7 = &tmpX;
        peVar11 = &tmpX;
        peVar15 = &tmpX;
        peVar13 = &tmpX;
        peVar9 = &tmpX;
        peVar17 = &tmpX;
        iVar2 = gTasks[gCurTask].quadIO;
        AVar4 = (*right)->type;
        if (AVar4 == tChar) {
          if ((*left)->type == tChar) {
            while( true ) {
              count = count - 1;
              peVar17 = &tmpX;
              if (count == 0xffffffff) break;
              i = 0;
              for (leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
                  (i < iVar6 && (*(char *)leftData != *(char *)rightData));
                  leftData = (void *)((int)leftData + 1)) {
                i = i + 1;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 1);
              dst = dst + 1;
            }
          }
          else {
            err = errDomain;
            peVar17 = &tmpX;
          }
        }
        else if (AVar4 == tInt) {
          AVar4 = (*left)->type;
          if (AVar4 == tInt) {
            while( true ) {
              count = count - 1;
              peVar17 = &tmpX;
              if (count == 0xffffffff) break;
              i = 0;
              for (leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
                  (i < iVar6 && (*(int *)leftData != *(int *)rightData));
                  leftData = (void *)((int)leftData + 4)) {
                i = i + 1;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 4);
              dst = dst + 1;
            }
          }
          else if (AVar4 == tFloat) {
            while( true ) {
              count = count - 1;
              peVar17 = peVar7;
              if (count == 0xffffffff) break;
              leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
              for (i = 0; i < iVar6; i = i + 1) {
                iVar1 = *(int *)rightData;
                *(undefined4 *)((int)peVar7 + -4) = 0x290384;
                _L2X(iVar1,&tmpX);
                *(extended80 **)((int)peVar7 + -4) = &tmpX;
                *(void **)((int)peVar7 + -8) = leftData;
                *(undefined2 *)((int)peVar7 + -10) = 8;
                bVar18 = false;
                *(undefined4 *)((int)peVar7 + -0xe) = 0x29038e;
                _Pack4();
                puVar8 = (undefined1 *)((int)peVar7 + -10);
                peVar7 = (extended80 *)((int)peVar7 + -10);
                if (bVar18) break;
                leftData = (void *)((int)leftData + 10);
                peVar7 = (extended80 *)puVar8;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 4);
              dst = dst + 1;
            }
          }
          else if (AVar4 == tByteBool) {
            while( true ) {
              count = count - 1;
              peVar17 = &tmpX;
              if (count == 0xffffffff) break;
              i = 0;
              for (leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
                  (i < iVar6 && ((int)(short)*(char *)leftData != *(int *)rightData));
                  leftData = (void *)((int)leftData + 1)) {
                i = i + 1;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 4);
              dst = dst + 1;
            }
          }
          else {
            err = errDomain;
            peVar17 = &tmpX;
          }
        }
        else if (AVar4 == tFloat) {
          AVar4 = (*left)->type;
          if (AVar4 == tInt) {
            while( true ) {
              count = count - 1;
              peVar17 = peVar11;
              if (count == 0xffffffff) break;
              leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
              for (i = 0; i < iVar6; i = i + 1) {
                iVar1 = *(int *)leftData;
                *(undefined4 *)((int)peVar11 + -4) = 0x290638;
                _L2X(iVar1,&tmpX);
                *(extended80 **)((int)peVar11 + -4) = &tmpX;
                *(void **)((int)peVar11 + -8) = rightData;
                *(undefined2 *)((int)peVar11 + -10) = 8;
                bVar18 = false;
                *(undefined4 *)((int)peVar11 + -0xe) = 0x290642;
                _Pack4();
                puVar12 = (undefined1 *)((int)peVar11 + -10);
                peVar11 = (extended80 *)((int)peVar11 + -10);
                if (bVar18) break;
                leftData = (void *)((int)leftData + 4);
                peVar11 = (extended80 *)puVar12;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 10);
              dst = dst + 1;
            }
          }
          else if (AVar4 == tFloat) {
            while( true ) {
              count = count - 1;
              peVar17 = peVar15;
              if (count == 0xffffffff) break;
              leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
              for (i = 0; i < iVar6; i = i + 1) {
                *(void **)((int)peVar15 + -4) = rightData;
                *(void **)((int)peVar15 + -8) = leftData;
                *(undefined2 *)((int)peVar15 + -10) = 8;
                bVar18 = false;
                *(undefined4 *)((int)peVar15 + -0xe) = 0x29076c;
                _Pack4();
                puVar16 = (undefined1 *)((int)peVar15 + -10);
                peVar15 = (extended80 *)((int)peVar15 + -10);
                if (bVar18) break;
                leftData = (void *)((int)leftData + 10);
                peVar15 = (extended80 *)puVar16;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 10);
              dst = dst + 1;
            }
          }
          else if (AVar4 == tByteBool) {
            while( true ) {
              count = count - 1;
              peVar17 = peVar13;
              if (count == 0xffffffff) break;
              leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
              for (i = 0; i < iVar6; i = i + 1) {
                cVar3 = *(char *)leftData;
                *(undefined4 *)((int)peVar13 + -4) = 0x2906d2;
                _C2X(cVar3,&tmpX);
                *(extended80 **)((int)peVar13 + -4) = &tmpX;
                *(void **)((int)peVar13 + -8) = rightData;
                *(undefined2 *)((int)peVar13 + -10) = 8;
                bVar18 = false;
                *(undefined4 *)((int)peVar13 + -0xe) = 0x2906dc;
                _Pack4();
                puVar14 = (undefined1 *)((int)peVar13 + -10);
                peVar13 = (extended80 *)((int)peVar13 + -10);
                if (bVar18) break;
                leftData = (void *)((int)leftData + 1);
                peVar13 = (extended80 *)puVar14;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 10);
              dst = dst + 1;
            }
          }
          else {
            err = errDomain;
            peVar17 = &tmpX;
          }
        }
        else if (AVar4 == tByteBool) {
          AVar4 = (*left)->type;
          if (AVar4 == tInt) {
            while( true ) {
              count = count - 1;
              peVar17 = &tmpX;
              if (count == 0xffffffff) break;
              i = 0;
              for (leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
                  (i < iVar6 && ((int)(short)*(char *)rightData != *(int *)leftData));
                  leftData = (void *)((int)leftData + 4)) {
                i = i + 1;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 1);
              dst = dst + 1;
            }
          }
          else if (AVar4 == tFloat) {
            while( true ) {
              count = count - 1;
              peVar17 = peVar9;
              if (count == 0xffffffff) break;
              leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
              for (i = 0; i < iVar6; i = i + 1) {
                cVar3 = *(char *)rightData;
                *(undefined4 *)((int)peVar9 + -4) = 0x290566;
                _C2X(cVar3,&tmpX);
                *(extended80 **)((int)peVar9 + -4) = &tmpX;
                *(void **)((int)peVar9 + -8) = leftData;
                *(undefined2 *)((int)peVar9 + -10) = 8;
                bVar18 = false;
                *(undefined4 *)((int)peVar9 + -0xe) = 0x290570;
                _Pack4();
                puVar10 = (undefined1 *)((int)peVar9 + -10);
                peVar9 = (extended80 *)((int)peVar9 + -10);
                if (bVar18) break;
                leftData = (void *)((int)leftData + 10);
                peVar9 = (extended80 *)puVar10;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 1);
              dst = dst + 1;
            }
          }
          else if (AVar4 == tByteBool) {
            while (count = count - 1, count != 0xffffffff) {
              i = 0;
              for (leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
                  (i < iVar6 && (*(char *)leftData != *(char *)rightData));
                  leftData = (void *)((int)leftData + 1)) {
                i = i + 1;
              }
              *dst = iVar2 + i;
              rightData = (void *)((int)rightData + 1);
              dst = dst + 1;
            }
          }
          else {
            err = errDomain;
            peVar17 = &tmpX;
          }
        }
        else {
          err = errDomain;
          peVar17 = &tmpX;
        }
      }
      *(undefined4 *)((int)peVar17 + -4) = 0x290804;
      _HUnlock((Handle)left);
      *(undefined4 *)((int)peVar17 + -4) = 0x29080a;
      _HUnlock((Handle)right);
      ppAVar5 = result;
      if (result != (APLValueHandle)0x0) {
        *(undefined4 *)((int)peVar17 + -4) = 0x290818;
        _HUnlock((Handle)ppAVar5);
        if (err == errNone) {
          *(undefined4 *)((int)peVar17 + -4) = 0x290824;
          PopAndDispose();
          *(undefined4 *)((int)peVar17 + -4) = 0x290828;
          PopAndDispose();
          ppAVar5 = result;
          *(undefined4 *)((int)peVar17 + -4) = 0x290830;
          err = PushValue(ppAVar5);
        }
      }
    }
    else {
      err = errRank;
    }
  }
  return err;
}


