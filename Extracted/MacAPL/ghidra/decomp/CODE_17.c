// ==== PrimDyadicDeal_Dead @ 00110000  size 750  callers: 

/* unreachable A?B [high; B_objects] */

APLError __consulair PrimDyadicDeal_Dead(void)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  DivResult DVar5;
  extended80 rnd;
  int *scan;
  int *dst;
  int pick;
  int io;
  int range;
  uint count;
  APLError err;
  APLValueHandle result;
  APLValueHandle rightOrig;
  APLValueHandle leftOrig;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&left,0);
  if ((err == errNone) && (err = PeekValue(&right,1), err == errNone)) {
    iVar3 = ValueCount(left);
    if (iVar3 == 1) {
      iVar3 = ValueCount(right);
      if (iVar3 == 1) {
        leftOrig = left;
        rightOrig = right;
        err = ObjToInteger(&left);
        if (err == errNone) {
          err = ObjToInteger(&right);
          result = (APLValueHandle)0x0;
          if (err == errNone) {
            _HLock((Handle)left);
            _HLock((Handle)right);
            count = *(uint *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
            iVar3 = *(int *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
            _HUnlock((Handle)left);
            _HUnlock((Handle)right);
            iVar1 = gTasks[gCurTask].quadIO;
            if ((iVar3 < (int)count) || ((int)count < 0)) {
              bVar2 = true;
            }
            else {
              bVar2 = false;
            }
            if ((bVar2) || (iVar3 < iVar1)) {
              bVar2 = true;
            }
            else {
              bVar2 = false;
            }
            if (bVar2) {
              err = errDomain;
            }
            else {
              err = NewValue(&result,(char *)0x0,tInt,1,count);
              if (err == errNone) {
                (*result)[1].size = count;
                _HLock((Handle)result);
                dst = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
LAB_001101d2:
                count = count - 1;
                if (count != 0xffffffff) {
                  do {
                    RandomX(&gTasks[gCurTask].quadRL,&rnd);
                    iVar4 = _X2L(&rnd);
                    DVar5 = LDIVS(iVar3,iVar4 + -1);
                    iVar4 = iVar1 + DVar5.rem;
                    *dst = iVar4;
                    scan = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
                    while( true ) {
                      if (dst <= scan) {
                        dst = dst + 1;
                        goto LAB_001101d2;
                      }
                      if (iVar4 == *scan) break;
                      scan = scan + 1;
                    }
                  } while( true );
                }
                _HUnlock((Handle)result);
              }
            }
          }
          if (left != leftOrig) {
            DisposeValue(left);
          }
          if (right != rightOrig) {
            DisposeValue(right);
          }
          if ((err == errNone) && (result != (APLValueHandle)0x0)) {
            bVar2 = true;
          }
          else {
            bVar2 = false;
          }
          if (bVar2) {
            PopAndDispose();
            PopAndDispose();
            err = PushValue(result);
          }
        }
      }
      else {
        err = errDomain;
      }
    }
    else {
      err = errDomain;
    }
  }
  return err;
}


// ==== PrimDecode_NA @ 001102ee  size 14  callers: jt_PrimDecode_NA

/* ⊥ → 17 [high; B_objects] */

APLError __consulair PrimDecode_NA(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== PrimEncode_NA @ 001102fc  size 14  callers: jt_PrimEncode_NA

/* ⊤ → 17 [high; B_objects] */

APLError __consulair PrimEncode_NA(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== StubNotAvailable1 @ 0011030a  size 14  callers: 

/* returns errNotInThisVersion; unreferenced */

APLError __consulair StubNotAvailable1(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== StubNotAvailable2 @ 00110318  size 14  callers: 

/* returns errNotInThisVersion; unreferenced */

APLError __consulair StubNotAvailable2(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== PrimDyadicRotate @ 00110326  size 1304  callers: PrimDyadicRotateFirst,jt_PrimDyadicRotate

/* A rotate B along the last axis: A (depth 0) rank <= 1 (errRank), counts via ObjToInteger, B via
   ObjDeepCopy;
    byte booleans/pictures converted to and from bits. BUGS: with a bits/pict B, PopValue(&left)
   ($1103E4/$110420)
    replaces A's integer copy with the original (float counts read as ints; the copy leaks); the
   ObjDeepCopy error
    is not checked ($110492); the LENGTH ERROR exits ($1104D8, $11054A) leak the copy. */

APLError __consulair PrimDyadicRotate(void)

{
  int divisor;
  byte bVar1;
  APLValueHandle value;
  APLError AVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  Ptr p;
  DivResult DVar7;
  uint origType;
  int leftward;
  int leftStep;
  int shift;
  uint rank;
  int rows;
  int rowLen;
  int i_or_rowBytes;
  uint leftCount;
  int count;
  int prod_or_elemSize;
  APLError err;
  void *tmp;
  void *row;
  int *amounts;
  APLValueHandle unpacked;
  APLValueHandle copy;
  APLValueHandle leftOrig;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&left,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  AVar2 = PeekValue(&right,1);
  if (AVar2 != errNone) {
    return AVar2;
  }
  if (1 < (*left)->rank) {
    return errRank;
  }
  leftOrig = left;
  AVar2 = ObjToInteger(&left);
  if (AVar2 != errNone) {
    return AVar2;
  }
  origType = (uint)(*right)->type;
  if (origType != 4) {
    if (origType == 0xc) {
      AVar2 = ObjToPackedBool(&right);
      if (AVar2 != errNone) {
        return AVar2;
      }
      PopValue(&left);
      PopAndDispose();
      PushValue(right);
      PushValue(left);
    }
    else if ((origType != 0xd) && (origType != 0xe)) {
      origType = 0;
      goto LAB_00110460;
    }
    AVar2 = ObjToByteBool(&right);
    if (AVar2 != errNone) {
      return AVar2;
    }
    PopValue(&left);
    PopAndDispose();
    PushValue(right);
    PushValue(left);
  }
LAB_00110460:
  iVar3 = ValueCount(right);
  if (iVar3 < 2) {
    err = PopAndDispose();
    goto LAB_0011081e;
  }
  copy = right;
  err = ObjDeepCopy(&copy);
  bVar1 = (*copy)->rank;
  divisor = *(int *)(&(*copy)->type + (uint)bVar1 * 4);
  iVar4 = ValueCount(left);
  if (iVar4 < 1) {
    err = errLength;
    goto LAB_0011081e;
  }
  if (iVar4 == 1) {
    leftStep = 0;
  }
  else {
    leftStep = 1;
    prod_or_elemSize = 1;
    for (i_or_rowBytes = 0; i_or_rowBytes < (int)(bVar1 - 1); i_or_rowBytes = i_or_rowBytes + 1) {
      prod_or_elemSize = LMULU((&(*copy)[1].size)[i_or_rowBytes],prod_or_elemSize);
    }
    if (iVar4 != prod_or_elemSize) {
      err = errLength;
      goto LAB_0011081e;
    }
  }
  iVar4 = (int)(short)(char)gElemSize[(*copy)->type];
  DVar7 = LDIVS(divisor,iVar3);
  rows = DVar7.quot;
  iVar3 = LMULS(iVar4,divisor);
  _HLock((Handle)left);
  _HLock((Handle)copy);
  amounts = (int *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
  row = (void *)((int)&(*copy)[1].size + (uint)(byte)((*copy)->rank << 2));
  while (rows = rows + -1, rows != -1) {
    DVar7 = LDIVS(divisor,*amounts);
    shift = DVar7.rem;
    if (shift != 0) {
      if (shift < 1) {
        leftward = 0;
        shift = -shift;
      }
      else {
        leftward = -1;
      }
      iVar5 = LMULS(iVar4,shift);
      p = _NewPtr(iVar5);
      if (p == (Ptr)0x0) {
        err = errWSFull;
        DisposeValue(copy);
        _HUnlock((Handle)left);
        goto LAB_0011081e;
      }
      if (leftward == 0) {
        iVar5 = LMULS(divisor - shift,iVar4);
        iVar6 = LMULS(iVar4,shift);
        _BlockMove((void *)(iVar5 + (int)row),p,iVar6);
        iVar5 = LMULS(iVar4,shift);
        iVar6 = LMULS(divisor - shift,iVar4);
        _BlockMove(row,(void *)(iVar5 + (int)row),iVar6);
        iVar5 = LMULS(iVar4,shift);
        _BlockMove(p,row,iVar5);
      }
      else {
        iVar5 = LMULS(iVar4,shift);
        _BlockMove(row,p,iVar5);
        iVar5 = LMULS(iVar4,shift);
        iVar6 = LMULS(divisor - shift,iVar4);
        _BlockMove((void *)(iVar5 + (int)row),row,iVar6);
        iVar5 = LMULS(divisor - shift,iVar4);
        iVar6 = LMULS(iVar4,shift);
        _BlockMove(p,(void *)(iVar5 + (int)row),iVar6);
      }
      _DisposePtr(p);
    }
    amounts = amounts + leftStep;
    row = (void *)(iVar3 + (int)row);
  }
  _HUnlock((Handle)left);
  _HUnlock((Handle)copy);
  PopAndDispose();
  value = copy;
  if (origType == 4) {
LAB_001107a2:
    err = ObjToPackedBool(&copy);
    if (err != errNone) goto LAB_0011081e;
    DisposeValue(value);
  }
  else if (origType == 0xc) {
LAB_001107c8:
    err = ObjToPictureBitmap(&copy);
    if (err != errNone) goto LAB_0011081e;
    DisposeValue(value);
  }
  else {
    if (origType == 0xd) goto LAB_001107a2;
    if (origType == 0xe) goto LAB_001107c8;
  }
  if (right != copy) {
    PopAndDispose();
    err = PushValue(copy);
  }
LAB_0011081e:
  if (left != leftOrig) {
    err = DisposeValue(left);
  }
  return err;
}


// ==== PrimDyadicRotateFirst @ 0011083e  size 66  callers: jt_PrimDyadicRotateFirst

/* A first-axis-rotate B: checks only that A (depth 0) has rank <= 1 (else errNotInThisVersion),
   then calls
    PrimDyadicRotate, the last-axis code. So 1 rotate-first M rotates each row; on a vector it is
   right. */

APLError __consulair PrimDyadicRotateFirst(void)

{
  APLError AVar1;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar1 = PeekValue(local_10,0);
  if (AVar1 == errNone) {
    if ((*local_10[0])->rank < 2) {
      AVar1 = PrimDyadicRotate();
    }
    else {
      AVar1 = errNotInThisVersion;
    }
  }
  return AVar1;
}


// ==== PrimMonadicFormat @ 00110880  size 270  callers: PrimMonadicFormat

/* ⍕B [high; B_objects] */

APLError __consulair PrimMonadicFormat(void)

{
  int iVar1;
  Handle ppcVar2;
  APLError AVar3;
  Size SVar4;
  APLValueHandle local_14 [3];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_14 + 4);
  AVar3 = NewValue(local_14,(char *)0x0,tChar,1,0);
  if (AVar3 == errNone) {
    iVar1 = gTasks[gCurTask].outputMode;
    ppcVar2 = gTasks[gCurTask].captureHandle;
    gTasks[gCurTask].outputMode = 6;
    gTasks[gCurTask].captureHandle = (Handle)local_14[0];
    AVar3 = DisplayValue();
    PopAndDispose();
    if (AVar3 == errNone) {
      SVar4 = _GetHandleSize((Handle)local_14[0]);
      (*local_14[0])->size = SVar4;
      SVar4 = _GetHandleSize((Handle)local_14[0]);
      (*local_14[0])[1].size = SVar4 + -0x14;
      gTasks[gCurTask].outputMode = iVar1;
      gTasks[gCurTask].captureHandle = ppcVar2;
      TextToCharMatrix(local_14[0]);
      AVar3 = PushValue(local_14[0]);
    }
    else {
      DisposeValue(local_14[0]);
    }
  }
  return AVar3;
}


// ==== PrimMonadicIota @ 0011098e  size 328  callers: PrimMonadicIota

/* ⍳B [high; B_objects] */

APLError __consulair PrimMonadicIota(void)

{
  APLError AVar1;
  int iVar2;
  int local_20;
  uint local_1c;
  int *local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar1 = PeekValue(local_10,0);
  if (AVar1 == errNone) {
    iVar2 = ValueCount(local_10[0]);
    if (iVar2 == 1) {
      local_14 = local_10[0];
      AVar1 = ObjToInteger(&local_14);
      if (AVar1 == errNone) {
        local_1c = *(uint *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        if (local_14 != local_10[0]) {
          DisposeValue(local_14);
        }
        AVar1 = NewValue(&local_14,(char *)0x0,tInt,1,local_1c);
        if (AVar1 == errNone) {
          (*local_14)[1].size = local_1c;
          local_20 = gTasks[gCurTask].quadIO;
          local_18 = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
          while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
            *local_18 = local_20;
            local_20 = local_20 + 1;
            local_18 = local_18 + 1;
          }
          PopAndDispose();
          PushValue(local_14);
        }
      }
    }
    else {
      AVar1 = errDomain;
    }
  }
  return AVar1;
}


// ==== PrimDomino_NA @ 00110ad6  size 14  callers: PrimDomino_NA

/* ⌹ → 17 [high; B_objects] */

APLError __consulair PrimDomino_NA(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== PrimRavel @ 00110ae4  size 468  callers: PrimRavel

/* ,B [high; B_objects] */

APLError __consulair PrimRavel(void)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  APLType type;
  APLError AVar3;
  uint uVar4;
  byte bVar5;
  undefined2 uStack_22;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar3 = PeekValue(local_10,0);
  if (AVar3 == errNone) {
    type = (*local_10[0])->type;
    if (type == tPict) {
      local_14 = local_10[0];
      AVar3 = ObjToPictureBitmap(local_10);
      if (AVar3 != errNone) {
        return AVar3;
      }
      PopAndDispose();
      PushValue(local_10[0]);
    }
    uVar4 = ValueCount(local_10[0]);
    gScalarExtent = uVar4;
    AVar3 = NewValue(&local_14,(char *)0x0,type,1,uVar4);
    if (AVar3 == errNone) {
      pAVar1 = *local_10[0];
      pAVar2 = *local_14;
      pAVar2[1].size = uVar4;
      _BlockMove((void *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2)),
                 (void *)((int)&pAVar2[1].size + (uint)(byte)(pAVar2->rank << 2)),
                 pAVar2->size + -0x14);
      if ((type == tBits) || (type == tPictureBits)) {
        bVar5 = pAVar2->rank << 2;
        *(undefined2 *)((int)&pAVar2[1].name + bVar5 + 2) = 1;
        uStack_22 = (undefined2)uVar4;
        *(undefined2 *)(&pAVar2[1].type + bVar5) = uStack_22;
        uVar4 = ((int)(short)((gScalarExtent & 0xfU) != 0) + ((uint)gScalarExtent >> 4)) * 2;
        if (0x7fff < uVar4) {
          DisposeValue(local_14);
          return errLength;
        }
        uStack_22 = (undefined2)uVar4;
        *(undefined2 *)(&pAVar2[1].flags + bVar5) = uStack_22;
      }
      PopAndDispose();
      PushValue(local_14);
      AVar3 = errNone;
    }
  }
  return AVar3;
}


// ==== PrimReverse @ 00110cb8  size 712  callers: PrimReverse

/* reverse B along the last axis: ObjDeepCopy, then swap elements in each row (bits: via byte
   booleans and back).
    BUG: no rank-0 case: the last-axis length is read from shape slot 0 ($110DFC), which for a
   scalar is the data,
    so reverse 5 swaps 5 elements in a 1-element block. The ObjDeepCopy error is not checked
   ($110D98). A failing
    ObjToPackedBool/ObjToPictureBitmap branches to PrimDyadicRotate's exit ($11081E), which returns
   the original
    type number as the error and leaks the copy. */

APLError __consulair PrimReverse(void)

{
  byte bVar1;
  APLValueHandle ppAVar2;
  APLValueHandle value_00;
  APLError AVar3;
  int iVar4;
  int b;
  int iVar5;
  void *hi;
  void *lo;
  void *row;
  byte tmpElem [10];
  uint origType;
  int elemSize;
  uint rank;
  int i;
  int lastIndex;
  uint rows;
  APLError err;
  APLValueHandle unpacked;
  APLValueHandle orig;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = tmpElem + 0x3a;
  AVar3 = PeekValue(&value,0);
  if (AVar3 != errNone) {
    return AVar3;
  }
  iVar4 = ValueCount(value);
  if (iVar4 < 1) {
    return errNone;
  }
  origType = (uint)(*value)->type;
  if (origType != 4) {
    if (origType == 0xc) {
      AVar3 = ObjToPackedBool(&value);
      if (AVar3 != errNone) {
        return AVar3;
      }
      PopAndDispose();
      PushValue(value);
    }
    else if ((origType != 0xd) && (origType != 0xe)) {
      origType = 0;
      goto LAB_00110d88;
    }
    AVar3 = ObjToByteBool(&value);
    if (AVar3 != errNone) {
      return AVar3;
    }
    PopAndDispose();
    PushValue(value);
  }
LAB_00110d88:
  ppAVar2 = value;
  err = ObjDeepCopy(&value);
  bVar1 = (*value)->rank;
  rows = 1;
  for (i = 0; i < (int)(bVar1 - 1); i = i + 1) {
    rows = LMULU((&(*value)[1].size)[i],rows);
  }
  iVar4 = (&(*value)[1].size)[i];
  b = (int)(short)(char)gElemSize[(*value)->type];
  _HLock((Handle)value);
  row = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  while (rows = rows - 1, rows != 0xffffffff) {
    lo = row;
    iVar5 = LMULS(iVar4 + -1,b);
    hi = (void *)(iVar5 + (int)row);
    for (; lo < (void *)(b + (int)hi); lo = (void *)(b + (int)lo)) {
      _BlockMove(lo,tmpElem,b);
      _BlockMove(hi,lo,b);
      _BlockMove(tmpElem,hi,b);
      hi = (void *)((int)hi - b);
    }
    iVar5 = LMULS(iVar4,b);
    row = (void *)(iVar5 + (int)row);
  }
  _HUnlock((Handle)value);
  value_00 = value;
  if (origType == 4) {
LAB_00110efc:
    AVar3 = ObjToPackedBool(&value);
    if (AVar3 != errNone) goto LAB_0011081e;
    DisposeValue(value_00);
    err = errNone;
  }
  else {
    if (origType != 0xc) {
      if (origType == 0xd) goto LAB_00110efc;
      if (origType != 0xe) goto LAB_00110f5c;
    }
    AVar3 = ObjToPictureBitmap(&value);
    if (AVar3 != errNone) {
LAB_0011081e:
      if (value != value_00) {
        origType = DisposeValue(value);
      }
      return origType;
    }
    DisposeValue(value_00);
    err = errNone;
  }
LAB_00110f5c:
  if (value != ppAVar2) {
    PopAndDispose();
    err = PushValue(value);
  }
  return err;
}


// ==== PrimReverseFirst @ 00110f80  size 764  callers: PrimReverseFirst

/* reverse B along the first axis; the same code as PrimReverse with a different stride.
    BUG: no rank-0 case (the scalar's data is read as its length, $1110EA); ObjDeepCopy error
   unchecked ($111094);
    conversion failures branch to PrimDyadicRotate's exit ($11081E): wrong error code, the copy
   leaks. */

APLError __consulair PrimReverseFirst(void)

{
  byte bVar1;
  APLValueHandle ppAVar2;
  APLValueHandle value_00;
  APLError AVar3;
  int iVar4;
  int b;
  int iVar5;
  void *hi;
  void *lo;
  void *row;
  byte tmpElem [10];
  uint origType;
  int elemSize;
  uint rank;
  int i;
  int lastIndex;
  uint rows;
  APLError err;
  APLValueHandle unpacked;
  APLValueHandle orig;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = tmpElem + 0x3a;
  AVar3 = PeekValue(&value,0);
  if (AVar3 != errNone) {
    return AVar3;
  }
  iVar4 = ValueCount(value);
  if (iVar4 < 1) {
    return errNone;
  }
  origType = (uint)(*value)->type;
  if (origType != 4) {
    if (origType == 0xc) {
      AVar3 = ObjToPackedBool(&value);
      if (AVar3 != errNone) {
        return AVar3;
      }
      PopAndDispose();
      PushValue(value);
    }
    else if ((origType != 0xd) && (origType != 0xe)) {
      origType = 0;
      goto LAB_0011106e;
    }
    if ((*value)->rank == 2) {
      AVar3 = BitmapFlipVertical((Handle)value);
      return AVar3;
    }
    AVar3 = ObjToByteBool(&value);
    if (AVar3 != errNone) {
      return AVar3;
    }
    PopAndDispose();
    PushValue(value);
  }
LAB_0011106e:
  ppAVar2 = value;
  if (1 < (*value)->rank) {
    return errNotInThisVersion;
  }
  err = ObjDeepCopy(&value);
  bVar1 = (*value)->rank;
  rows = 1;
  for (i = 0; i < (int)(bVar1 - 1); i = i + 1) {
    rows = LMULU((&(*value)[1].size)[i],rows);
  }
  iVar4 = (&(*value)[1].size)[i];
  b = (int)(short)(char)gElemSize[(*value)->type];
  _HLock((Handle)value);
  row = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  while (rows = rows - 1, rows != 0xffffffff) {
    lo = row;
    iVar5 = LMULS(iVar4 + -1,b);
    hi = (void *)(iVar5 + (int)row);
    for (; lo < (void *)(b + (int)hi); lo = (void *)(b + (int)lo)) {
      _BlockMove(lo,tmpElem,b);
      _BlockMove(hi,lo,b);
      _BlockMove(tmpElem,hi,b);
      hi = (void *)((int)hi - b);
    }
    iVar5 = LMULS(iVar4,b);
    row = (void *)(iVar5 + (int)row);
  }
  _HUnlock((Handle)value);
  value_00 = value;
  if (origType == 4) {
LAB_001111f8:
    AVar3 = ObjToPackedBool(&value);
    if (AVar3 != errNone) goto LAB_0011081e;
    DisposeValue(value_00);
    err = errNone;
  }
  else {
    if (origType != 0xc) {
      if (origType == 0xd) goto LAB_001111f8;
      if (origType != 0xe) goto LAB_00111258;
    }
    AVar3 = ObjToPictureBitmap(&value);
    if (AVar3 != errNone) {
LAB_0011081e:
      if (value != value_00) {
        origType = DisposeValue(value);
      }
      return origType;
    }
    DisposeValue(value_00);
    err = errNone;
  }
LAB_00111258:
  if (value != ppAVar2) {
    PopAndDispose();
    err = PushValue(value);
  }
  return err;
}


// ==== BitmapFlipVertical @ 0011127c  size 330  callers: PrimReverseFirst

/* row swap [high; B_objects] */

APLError __consulair BitmapFlipVertical(Handle h0)

{
  APLValue *pAVar1;
  APLError AVar2;
  byte bVar3;
  int b;
  int iVar4;
  Ptr p;
  void *local_30;
  void *local_2c;
  int local_24;
  APLError local_1c;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = (APLValueHandle)h0;
  AVar2 = ObjDeepCopy(&local_10);
  if (AVar2 == errNone) {
    _HLock((Handle)local_10);
    pAVar1 = *local_10;
    bVar3 = (*local_10)->rank << 2;
    local_2c = (void *)((int)&pAVar1[1].sysId + (uint)bVar3);
    b = (int)*(short *)(&pAVar1[1].flags + bVar3);
    local_24 = (int)(short)(*(short *)((int)&pAVar1[1].name + bVar3 + 2) -
                           *(short *)((int)&pAVar1[1].reserved + (uint)bVar3));
    iVar4 = LMULS(local_24 + -1,b);
    local_30 = (void *)((int)local_2c + iVar4);
    p = _NewPtr(b);
    if (p == (Ptr)0x0) {
      _HUnlock((Handle)local_10);
      AVar2 = errWSFull;
    }
    else {
      local_24 = local_24 >> 1;
      while (local_24 = local_24 + -1, local_24 != -1) {
        _BlockMove(local_2c,p,b);
        _BlockMove(local_30,local_2c,b);
        _BlockMove(p,local_30,b);
        local_2c = (void *)((int)local_2c + b);
        local_30 = (void *)((int)local_30 - b);
      }
      _HUnlock((Handle)local_10);
      _DisposePtr(p);
      if ((APLValueHandle)h0 != local_10) {
        PopAndDispose();
        AVar2 = PushValue(local_10);
      }
    }
  }
  return AVar2;
}


// ==== PrimExecute @ 001113c6  size 306  callers: PrimExecute

/* ⍎B [high; B_objects] */

APLError __consulair PrimExecute(void)

{
  int iVar1;
  ExecItem local_20;
  APLError local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_14 = PeekValue(local_10,0);
  if ((local_14 == errNone) && (local_14 = TokenizeLine(local_10), local_14 == errNone)) {
    local_14 = PopAndDispose();
    local_20.code = ecExecute;
    local_20.handle = local_10[0];
    (*local_10[0])->flags =
         (*local_10[0])->flags &
         (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
    _HLock((Handle)local_10[0]);
    iVar1 = (*local_10[0])[1].size;
    local_20.pos.w.hi = (short)((uint)iVar1 >> 0x10);
    local_20.pos.w.lo = (short)iVar1;
    gTasks[gCurTask].lineCur =
         (byte *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
    gTasks[gCurTask].lineEnd = gTasks[gCurTask].lineCur + iVar1 + -1;
    local_20.a = (byte)gTasks[gCurTask].valueDepth;
    PushExec(&local_20);
    gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
    iVar1 = (int)gCurTask;
    gTasks[iVar1].latentItem.handle = local_20.handle;
    *(uint *)&gTasks[iVar1].latentItem.code = CONCAT22(local_20.code,local_20.pos.w.hi);
    *(uint *)&gTasks[iVar1].latentItem.pos.w.lo =
         CONCAT31(CONCAT21(local_20.pos.w.lo,local_20.a),local_20.b);
    local_14 = errNone;
  }
  return local_14;
}


// ==== PrimMonadicTranspose @ 001114f8  size 848  callers: PrimDyadicTranspose,PrimMonadicTranspose

/* ⍉B [high; B_objects] */

APLError __consulair PrimMonadicTranspose(void)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  int a;
  APLType AVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  APLValueHandle value;
  APLError AVar7;
  int iVar8;
  int iVar9;
  Ptr dst;
  int iStack_44;
  int iStack_3c;
  APLError local_34;
  uint local_30;
  Ptr pcStack_20;
  void *pvStack_1c;
  APLValueHandle ppAStack_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar7 = PeekValue(local_10,0);
  if (AVar7 != errNone) {
    return AVar7;
  }
  AVar3 = (*local_10[0])->type;
  if (AVar3 != tByteBool) {
    if (AVar3 == tPict) {
      AVar7 = ObjToPackedBool(local_10);
      if (AVar7 != errNone) {
        return AVar7;
      }
    }
    else if ((AVar3 != tBits) && (AVar3 != tPictureBits)) {
      AVar3 = tNone;
      goto LAB_001115a6;
    }
    AVar7 = ObjToByteBool(local_10);
    if (AVar7 != errNone) {
      return AVar7;
    }
    PopAndDispose();
    PushValue(local_10[0]);
  }
LAB_001115a6:
  bVar4 = (*local_10[0])->rank;
  if (bVar4 == 0) {
    return errNone;
  }
  if (2 < bVar4) {
    return errNotInThisVersion;
  }
  local_30 = ValueCount(local_10[0]);
  local_34 = (APLError)(short)(char)gElemSize[(*local_10[0])->type];
  if (bVar4 == 1) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = (*local_10[0])[1].size;
  }
  AVar7 = NewValue(&ppAStack_14,(char *)0x0,(*local_10[0])->type,2,local_30);
  if (AVar7 != errNone) {
    return AVar7;
  }
  _HLock((Handle)local_10[0]);
  _HLock((Handle)ppAStack_14);
  pvStack_1c = (void *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  dst = (Ptr)((int)&(*ppAStack_14)[1].size + (uint)(byte)((*ppAStack_14)->rank << 2));
  if (bVar4 == 1) {
    (*ppAStack_14)[1].size = (*local_10[0])[1].size;
    pAVar1 = *ppAStack_14;
    pAVar1[1].flags = vfNone;
    pAVar1[1].flags2 = vf2None;
    pAVar1[1].reserved = 1;
    iVar8 = LMULS(local_34,local_30);
    _BlockMove(pvStack_1c,dst,iVar8);
    goto LAB_00111824;
  }
  pAVar1 = *local_10[0];
  (*ppAStack_14)[1].size = *(int *)&pAVar1[1].flags;
  iVar8._0_1_ = pAVar1[1].flags;
  iVar8._1_1_ = pAVar1[1].flags2;
  iVar8._2_2_ = pAVar1[1].reserved;
  pAVar1 = *local_10[0];
  pAVar2 = *ppAStack_14;
  uVar5 = *(undefined1 *)((int)&pAVar1[1].size + 1);
  uVar6 = *(undefined2 *)((int)&pAVar1[1].size + 2);
  pAVar2[1].flags = *(undefined1 *)&pAVar1[1].size;
  pAVar2[1].flags2 = uVar5;
  pAVar2[1].reserved = uVar6;
  a = pAVar1[1].size;
  iStack_44 = 0;
  iStack_3c = 0;
  pcStack_20 = dst;
  while (value = ppAStack_14, local_30 = local_30 - 1, local_30 != 0xffffffff) {
    _BlockMove(pvStack_1c,pcStack_20,local_34);
    pvStack_1c = (void *)(local_34 + (int)pvStack_1c);
    iStack_3c = iStack_3c + 1;
    if (iVar8 <= iStack_3c) {
      iStack_3c = 0;
      iStack_44 = iStack_44 + 1;
    }
    iVar9 = LMULS(a,iStack_3c);
    iVar9 = LMULS(local_34,iStack_44 + iVar9);
    pcStack_20 = dst + iVar9;
  }
  if (AVar3 == tByteBool) {
LAB_001117b8:
    _HUnlock((Handle)ppAStack_14);
    AVar7 = ObjToPackedBool(&ppAStack_14);
    if (AVar7 != errNone) goto LAB_0011081e;
    DisposeValue(value);
  }
  else {
    if (AVar3 != tPict) {
      if (AVar3 == tBits) goto LAB_001117b8;
      if (AVar3 != tPictureBits) goto LAB_00111824;
    }
    _HUnlock((Handle)ppAStack_14);
    AVar7 = ObjToPictureBitmap(&ppAStack_14);
    if (AVar7 != errNone) {
LAB_0011081e:
      if (local_10[0] != value) {
        local_34 = DisposeValue(local_10[0]);
      }
      return local_34;
    }
    DisposeValue(value);
  }
LAB_00111824:
  _HUnlock((Handle)local_10[0]);
  _HUnlock((Handle)ppAStack_14);
  PopAndDispose();
  AVar7 = PushValue(ppAStack_14);
  return AVar7;
}


// ==== PrimDyadicTranspose @ 00111848  size 416  callers: jt_PrimDyadicTranspose

/* A⍉B [high; B_objects] */

APLError __consulair PrimDyadicTranspose(void)

{
  APLValue *pAVar1;
  Handle ppcVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  APLError local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_1c = PeekValue(local_10,0);
  if (local_1c == errNone) {
    if ((*local_10[0])->rank == 1) {
      uVar4 = ValueCount(local_10[0]);
      local_1c = PeekValue(&local_18,1);
      if (local_1c == errNone) {
        if ((*local_18)->rank == uVar4) {
          if ((int)uVar4 < 3) {
            local_14 = local_10[0];
            local_1c = ObjToInteger(local_10);
            if (local_1c == errNone) {
              local_1c = PopAndDispose();
              if (local_1c == errNone) {
                ppcVar2 = (Handle)gTasks[gCurTask].quadIO;
                if (uVar4 == 2) {
                  bVar5 = false;
                  if (*(Handle *)&(*local_10[0])[1].flags == ppcVar2) {
                    bVar5 = (Handle)((int)ppcVar2 + 1) == (*local_10[0])[1].name;
                  }
                  if (bVar5) {
                    local_1c = errNone;
                  }
                  else {
                    pAVar1 = *local_10[0];
                    iVar3._0_1_ = pAVar1[1].flags;
                    iVar3._1_1_ = pAVar1[1].flags2;
                    iVar3._2_2_ = pAVar1[1].reserved;
                    bVar5 = false;
                    if ((int)ppcVar2 + 1 == iVar3) {
                      bVar5 = (*local_10[0])[1].name == ppcVar2;
                    }
                    if (bVar5) {
                      local_1c = PrimMonadicTranspose();
                    }
                    else {
                      local_1c = errDomain;
                    }
                  }
                }
                else if (uVar4 == 1) {
                  if (*(Handle *)&(*local_10[0])[1].flags == ppcVar2) {
                    local_1c = PrimMonadicTranspose();
                  }
                  else {
                    local_1c = errDomain;
                  }
                }
              }
              if (local_14 != local_10[0]) {
                DisposeValue(local_10[0]);
              }
            }
          }
          else {
            local_1c = errNotInThisVersion;
          }
        }
        else {
          local_1c = errLength;
        }
      }
    }
    else {
      local_1c = errRank;
    }
  }
  return local_1c;
}


// ==== PrimToPicture @ 001119e8  size 144  callers: PrimToPicture

/* ⌻B [high; B_objects] */

APLError __consulair PrimToPicture(void)

{
  APLType AVar1;
  APLError AVar2;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar2 = PeekValue(local_10,0);
  if (AVar2 == errNone) {
    AVar1 = (*local_10[0])->type;
    if (AVar1 != tPict) {
      if (AVar1 == tBits) {
        (*local_10[0])->type = tPictureBits;
      }
      else if (AVar1 != tPictureBits) {
        AVar2 = ObjToPictureBitmap(local_10);
        if (AVar2 == errNone) {
          PopAndDispose();
          AVar2 = PushValue(local_10[0]);
          return AVar2;
        }
        return AVar2;
      }
    }
    AVar2 = errNone;
  }
  return AVar2;
}


