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
  APLError err;
  APLValueHandle a;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar1 = PeekValue(&a,0);
  if (AVar1 == errNone) {
    if ((*a)->rank < 2) {
      AVar1 = PrimDyadicRotate();
    }
    else {
      AVar1 = errNotInThisVersion;
    }
  }
  return AVar1;
}


// ==== PrimMonadicFormat @ 00110880  size 270  callers: PrimMonadicFormat

/* format B: outputMode 6 with captureHandle = a new char value, DisplayValue, then the captured
   text becomes a
    character matrix (TextToCharMatrix). BUG: when DisplayValue fails ($110910 -> $110914) the text
   is disposed but
    outputMode and captureHandle are not restored, so later output goes into the freed handle. */

APLError __consulair PrimMonadicFormat(void)

{
  int iVar1;
  Handle ppcVar2;
  APLError AVar3;
  Size SVar4;
  Handle savedCapture;
  int savedOutputMode;
  APLError err;
  APLValueHandle text;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar3 = NewValue(&text,(char *)0x0,tChar,1,0);
  if (AVar3 == errNone) {
    iVar1 = gTasks[gCurTask].outputMode;
    ppcVar2 = gTasks[gCurTask].captureHandle;
    gTasks[gCurTask].outputMode = 6;
    gTasks[gCurTask].captureHandle = (Handle)text;
    AVar3 = DisplayValue();
    PopAndDispose();
    if (AVar3 == errNone) {
      SVar4 = _GetHandleSize((Handle)text);
      (*text)->size = SVar4;
      SVar4 = _GetHandleSize((Handle)text);
      (*text)[1].size = SVar4 + -0x14;
      gTasks[gCurTask].outputMode = iVar1;
      gTasks[gCurTask].captureHandle = ppcVar2;
      TextToCharMatrix(text);
      AVar3 = PushValue(text);
    }
    else {
      DisposeValue(text);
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
  APLError err;
  int v;
  uint n;
  int *dst;
  APLValueHandle bInt_or_result;
  APLValueHandle b;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar1 = PeekValue(&b,0);
  if (AVar1 == errNone) {
    iVar2 = ValueCount(b);
    if (iVar2 == 1) {
      bInt_or_result = b;
      AVar1 = ObjToInteger(&bInt_or_result);
      if (AVar1 == errNone) {
        n = *(uint *)((int)&(*bInt_or_result)[1].size + (uint)(byte)((*bInt_or_result)->rank << 2));
        if (bInt_or_result != b) {
          DisposeValue(bInt_or_result);
        }
        AVar1 = NewValue(&bInt_or_result,(char *)0x0,tInt,1,n);
        if (AVar1 == errNone) {
          (*bInt_or_result)[1].size = n;
          v = gTasks[gCurTask].quadIO;
          dst = (int *)((int)&(*bInt_or_result)[1].size + (uint)(byte)((*bInt_or_result)->rank << 2)
                       );
          while (n = n - 1, n != 0xffffffff) {
            *dst = v;
            v = v + 1;
            dst = dst + 1;
          }
          PopAndDispose();
          PushValue(bInt_or_result);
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

/* ravel B: a rank-1 copy (pictures via ObjToPictureBitmap, bitmaps get a 1 x N BitMap, rowBytes <=
   $7FFF).
    BUGS: the type is read ($110B1C) before the picture conversion, so ravel of a picture is a tPict
   holding bitmap
    data and skips the bitmap fix-up; a bit matrix is copied with its rowBytes padding and then read
   as one row. */

APLError __consulair PrimRavel(void)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  APLType type;
  APLError AVar3;
  uint uVar4;
  byte bVar5;
  BitMap *bmHdr;
  int srcType;
  int count_or_rowBytes;
  APLError err;
  APLValue *dstObj;
  APLValue *srcObj;
  APLValueHandle bOrig_or_result;
  APLValueHandle b;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar3 = PeekValue(&b,0);
  if (AVar3 == errNone) {
    type = (*b)->type;
    if (type == tPict) {
      bOrig_or_result = b;
      AVar3 = ObjToPictureBitmap(&b);
      if (AVar3 != errNone) {
        return AVar3;
      }
      PopAndDispose();
      PushValue(b);
    }
    uVar4 = ValueCount(b);
    gScalarExtent = uVar4;
    AVar3 = NewValue(&bOrig_or_result,(char *)0x0,type,1,uVar4);
    if (AVar3 == errNone) {
      pAVar1 = *b;
      pAVar2 = *bOrig_or_result;
      pAVar2[1].size = uVar4;
      _BlockMove((void *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2)),
                 (void *)((int)&pAVar2[1].size + (uint)(byte)(pAVar2->rank << 2)),
                 pAVar2->size + -0x14);
      if ((type == tBits) || (type == tPictureBits)) {
        bVar5 = pAVar2->rank << 2;
        *(undefined2 *)((int)&pAVar2[1].name + bVar5 + 2) = 1;
        count_or_rowBytes._2_2_ = (undefined2)uVar4;
        *(undefined2 *)(&pAVar2[1].type + bVar5) = count_or_rowBytes._2_2_;
        uVar4 = ((int)(short)((gScalarExtent & 0xfU) != 0) + ((uint)gScalarExtent >> 4)) * 2;
        if (0x7fff < uVar4) {
          DisposeValue(bOrig_or_result);
          return errLength;
        }
        count_or_rowBytes._2_2_ = (undefined2)uVar4;
        *(undefined2 *)(&pAVar2[1].flags + bVar5) = count_or_rowBytes._2_2_;
      }
      PopAndDispose();
      PushValue(bOrig_or_result);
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
  byte bVar4;
  int b;
  int iVar3;
  int iVar5;
  Ptr p;
  Ptr bottomRow;
  Ptr topRow;
  Ptr rowBuf;
  int rows_or_half;
  int rowBytes;
  APLError err;
  APLValue *obj;
  APLValueHandle orig;
  APLValueHandle value;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  value = (APLValueHandle)h0;
  AVar2 = ObjDeepCopy(&value);
  if (AVar2 == errNone) {
    _HLock((Handle)value);
    pAVar1 = *value;
    bVar4 = (*value)->rank << 2;
    topRow = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar4);
    b = (int)*(short *)(&pAVar1[1].flags + bVar4);
    iVar3 = (int)(short)(*(short *)((int)&pAVar1[1].name + bVar4 + 2) -
                        *(short *)((int)&pAVar1[1].reserved + (uint)bVar4));
    iVar5 = LMULS(iVar3 + -1,b);
    bottomRow = topRow + iVar5;
    p = _NewPtr(b);
    if (p == (Ptr)0x0) {
      _HUnlock((Handle)value);
      AVar2 = errWSFull;
    }
    else {
      rows_or_half = iVar3 >> 1;
      while (rows_or_half = rows_or_half + -1, rows_or_half != -1) {
        _BlockMove(topRow,p,b);
        _BlockMove(bottomRow,topRow,b);
        _BlockMove(p,bottomRow,b);
        topRow = topRow + b;
        bottomRow = bottomRow + -b;
      }
      _HUnlock((Handle)value);
      _DisposePtr(p);
      if ((APLValueHandle)h0 != value) {
        PopAndDispose();
        AVar2 = PushValue(value);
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
  APLError AVar2;
  ExecItem item;
  APLError err;
  APLValueHandle b;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&b,0);
  if ((AVar2 == errNone) && (AVar2 = TokenizeLine(&b), AVar2 == errNone)) {
    PopAndDispose();
    item.code = ecExecute;
    item.handle = b;
    (*b)->flags = (*b)->flags &
                  (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
    _HLock((Handle)b);
    iVar1 = (*b)[1].size;
    item.pos.w.hi = (short)((uint)iVar1 >> 0x10);
    item.pos.w.lo = (short)iVar1;
    gTasks[gCurTask].lineCur = (byte *)((int)&(*b)[1].size + (uint)(byte)((*b)->rank << 2));
    gTasks[gCurTask].lineEnd = gTasks[gCurTask].lineCur + iVar1 + -1;
    item.a = (byte)gTasks[gCurTask].valueDepth;
    PushExec(&item);
    gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
    iVar1 = (int)gCurTask;
    gTasks[iVar1].latentItem.handle = item.handle;
    *(uint *)&gTasks[iVar1].latentItem.code = CONCAT22(item.code,item.pos.w.hi);
    *(uint *)&gTasks[iVar1].latentItem.pos.w.lo = CONCAT31(CONCAT21(item.pos.w.lo,item.a),item.b);
    AVar2 = errNone;
  }
  return AVar2;
}


// ==== PrimMonadicTranspose @ 001114f8  size 848  callers: PrimDyadicTranspose,PrimMonadicTranspose

/* transpose B: rank 0 returned as is, rank > 2 errNotInThisVersion; bits/pictures via byte
   booleans.
    BUG: a vector becomes an n x 1 matrix (shape (n,1), data copied); APL's transpose of a vector is
   the vector. */

APLError __consulair PrimMonadicTranspose(void)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  int a;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  APLValueHandle value;
  APLError AVar6;
  int iVar7;
  int iVar8;
  Ptr dst;
  int origType;
  int row;
  int srcRows;
  int col;
  int srcCols;
  int elemSize;
  int count;
  int rankB;
  APLError err;
  Ptr dstBase;
  Ptr dstCur;
  Ptr src;
  APLValueHandle unpackedResult;
  APLValueHandle result;
  APLValueHandle b;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar6 = PeekValue(&b,0);
  if (AVar6 != errNone) {
    return AVar6;
  }
  origType = (int)(*b)->type;
  if (origType != 4) {
    if (origType == 0xc) {
      AVar6 = ObjToPackedBool(&b);
      if (AVar6 != errNone) {
        return AVar6;
      }
    }
    else if ((origType != 0xd) && (origType != 0xe)) {
      origType = 0;
      goto LAB_001115a6;
    }
    AVar6 = ObjToByteBool(&b);
    if (AVar6 != errNone) {
      return AVar6;
    }
    PopAndDispose();
    PushValue(b);
  }
LAB_001115a6:
  bVar3 = (*b)->rank;
  if (bVar3 == 0) {
    return errNone;
  }
  if (2 < bVar3) {
    return errNotInThisVersion;
  }
  count = ValueCount(b);
  elemSize = (int)(short)(char)gElemSize[(*b)->type];
  if (bVar3 == 1) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = (*b)[1].size;
  }
  AVar6 = NewValue(&result,(char *)0x0,(*b)->type,2,count);
  if (AVar6 != errNone) {
    return AVar6;
  }
  _HLock((Handle)b);
  _HLock((Handle)result);
  src = (Ptr)((int)&(*b)[1].size + (uint)(byte)((*b)->rank << 2));
  dst = (Ptr)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
  if (bVar3 == 1) {
    (*result)[1].size = (*b)[1].size;
    pAVar1 = *result;
    pAVar1[1].flags = vfNone;
    pAVar1[1].flags2 = vf2None;
    pAVar1[1].reserved = 1;
    iVar7 = LMULS(elemSize,count);
    _BlockMove(src,dst,iVar7);
    goto LAB_00111824;
  }
  pAVar1 = *b;
  (*result)[1].size = *(int *)&pAVar1[1].flags;
  iVar7._0_1_ = pAVar1[1].flags;
  iVar7._1_1_ = pAVar1[1].flags2;
  iVar7._2_2_ = pAVar1[1].reserved;
  pAVar1 = *b;
  pAVar2 = *result;
  uVar4 = *(undefined1 *)((int)&pAVar1[1].size + 1);
  uVar5 = *(undefined2 *)((int)&pAVar1[1].size + 2);
  pAVar2[1].flags = *(undefined1 *)&pAVar1[1].size;
  pAVar2[1].flags2 = uVar4;
  pAVar2[1].reserved = uVar5;
  a = pAVar1[1].size;
  row = 0;
  col = 0;
  dstCur = dst;
  while (value = result, count = count + -1, count != -1) {
    _BlockMove(src,dstCur,elemSize);
    src = src + elemSize;
    col = col + 1;
    if (iVar7 <= col) {
      col = 0;
      row = row + 1;
    }
    iVar8 = LMULS(a,col);
    iVar8 = LMULS(elemSize,row + iVar8);
    dstCur = dst + iVar8;
  }
  if (origType == 4) {
LAB_001117b8:
    _HUnlock((Handle)result);
    AVar6 = ObjToPackedBool(&result);
    if (AVar6 != errNone) goto LAB_0011081e;
    DisposeValue(value);
  }
  else {
    if (origType != 0xc) {
      if (origType == 0xd) goto LAB_001117b8;
      if (origType != 0xe) goto LAB_00111824;
    }
    _HUnlock((Handle)result);
    AVar6 = ObjToPictureBitmap(&result);
    if (AVar6 != errNone) {
LAB_0011081e:
      if (b != value) {
        elemSize = DisposeValue(b);
      }
      return elemSize;
    }
    DisposeValue(value);
  }
LAB_00111824:
  _HUnlock((Handle)b);
  _HUnlock((Handle)result);
  PopAndDispose();
  AVar6 = PushValue(result);
  return AVar6;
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
  int io;
  int n;
  APLError err;
  APLValueHandle b;
  APLValueHandle aOrig;
  APLValueHandle a;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&a,0);
  if (err == errNone) {
    if ((*a)->rank == 1) {
      uVar4 = ValueCount(a);
      err = PeekValue(&b,1);
      if (err == errNone) {
        if ((*b)->rank == uVar4) {
          if ((int)uVar4 < 3) {
            aOrig = a;
            err = ObjToInteger(&a);
            if (err == errNone) {
              err = PopAndDispose();
              if (err == errNone) {
                ppcVar2 = (Handle)gTasks[gCurTask].quadIO;
                if (uVar4 == 2) {
                  bVar5 = false;
                  if (*(Handle *)&(*a)[1].flags == ppcVar2) {
                    bVar5 = (Handle)((int)ppcVar2 + 1) == (*a)[1].name;
                  }
                  if (bVar5) {
                    err = errNone;
                  }
                  else {
                    pAVar1 = *a;
                    iVar3._0_1_ = pAVar1[1].flags;
                    iVar3._1_1_ = pAVar1[1].flags2;
                    iVar3._2_2_ = pAVar1[1].reserved;
                    bVar5 = false;
                    if ((int)ppcVar2 + 1 == iVar3) {
                      bVar5 = (*a)[1].name == ppcVar2;
                    }
                    if (bVar5) {
                      err = PrimMonadicTranspose();
                    }
                    else {
                      err = errDomain;
                    }
                  }
                }
                else if (uVar4 == 1) {
                  if (*(Handle *)&(*a)[1].flags == ppcVar2) {
                    err = PrimMonadicTranspose();
                  }
                  else {
                    err = errDomain;
                  }
                }
              }
              if (aOrig != a) {
                DisposeValue(a);
              }
            }
          }
          else {
            err = errNotInThisVersion;
          }
        }
        else {
          err = errLength;
        }
      }
    }
    else {
      err = errRank;
    }
  }
  return err;
}


// ==== PrimToPicture @ 001119e8  size 144  callers: PrimToPicture

/* ⌻B [high; B_objects] */

APLError __consulair PrimToPicture(void)

{
  APLType AVar1;
  APLError AVar2;
  APLError err;
  APLValueHandle bOrig;
  APLValueHandle b;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&b,0);
  if (AVar2 == errNone) {
    AVar1 = (*b)->type;
    if (AVar1 != tPict) {
      if (AVar1 == tBits) {
        (*b)->type = tPictureBits;
      }
      else if (AVar1 != tPictureBits) {
        AVar2 = ObjToPictureBitmap(&b);
        if (AVar2 == errNone) {
          PopAndDispose();
          AVar2 = PushValue(b);
          return AVar2;
        }
        return AVar2;
      }
    }
    AVar2 = errNone;
  }
  return AVar2;
}


