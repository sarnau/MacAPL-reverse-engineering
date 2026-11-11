// ==== PrimCatenate @ 00280000  size 18  callers: jt_PrimCatenate

/* L,R: CatenateAlongAxis(-1) (last axis); returns its error in D0 */

APLError __consulair PrimCatenate(void)

{
  APLError AVar1;
  undefined *frameMarker;
  
  AVar1 = CatenateAlongAxis(-1);
  return AVar1;
}


// ==== PrimCatenateFirst @ 00280012  size 18  callers: jt_PrimCatenateFirst

/* L comma-bar R (CallDyadicPrim char $F8): CatenateAlongAxis(0) (first axis); returns its error in
   D0. Correct for
    vectors and scalars; for rank-2+ operands the general copy loop scrambles the data, M comma-bar
   V reads V's data as a
    dimension, and two packed-bit matrices go through CatenateBitMatrices (garbage result type) -
   see ANALYSIS.md. */

APLError __consulair PrimCatenateFirst(void)

{
  APLError AVar1;
  undefined *frameMarker;
  
  AVar1 = CatenateAlongAxis(0);
  return AVar1;
}


// ==== CatenateAlongAxis @ 00280024  size 3112  callers: PrimCatenate,PrimCatenateFirst

/* L,R (L = depth 0, R = depth 1) along axis (-1 = last; PrimCatenate -1, PrimCatenateFirst 0).
   Types unified:
    char only with char; int/float/byte-bool widened (ObjToFloatInPlace in place, ObjToInteger
   copies); packed bits:
    the other operand is tried as bits (ObjToPackedBool - accepts 0.7 as 1) and CatenateBitMatrices
   (CopyBits), else
    both as byte booleans. Shapes: scalar,scalar -> 2-vector; a scalar is repeated along the axis;
   ranks may differ by 1
    (the smaller must be a vector, else errNotInThisVersion); the other dimensions must match index
   by index (errLength).
    Copy: for each of (product of ALL non-axis dimensions) rows, axisLen(L)*elem bytes of L then of
   R - only correct
    for the last axis. Pops L and R, pushes the result; converted copies are freed. */

APLError __consulair CatenateAlongAxis(int axis)

{
  APLType AVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  uint uVar6;
  APLValueHandle ppAVar7;
  APLValueHandle ppAVar8;
  APLError AVar9;
  int iVar10;
  int iVar11;
  uint resultCount;
  APLType AStack_4d;
  uint rows;
  uint rightChunk;
  uint leftChunk;
  uint rightStride;
  uint leftStride;
  uint i;
  APLError err;
  void *dst;
  void *rightSrc;
  void *leftSrc;
  APLValueHandle result;
  APLValueHandle right;
  APLValueHandle left;
  int axisArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  axisArg = axis;
  AVar9 = PeekValue(&left,0);
  if (AVar9 != errNone) {
    return AVar9;
  }
  AVar9 = PeekValue(&right,1);
  ppAVar8 = left;
  ppAVar7 = right;
  if (AVar9 != errNone) {
    return AVar9;
  }
  result = (APLValueHandle)0x0;
  AVar1 = (*left)->type;
  err = errNone;
  if (AVar1 == tChar) {
    if ((*right)->type != tChar) {
      return errDomain;
    }
    rightStride = 1;
    leftStride = 1;
    AStack_4d = tChar;
  }
  else if (AVar1 == tInt) {
    AVar1 = (*right)->type;
    if (AVar1 == tInt) {
      rightStride = 4;
      leftStride = 4;
      AStack_4d = tInt;
    }
    else if (AVar1 == tFloat) {
      rightStride = 10;
      leftStride = 10;
      err = ObjToFloatInPlace(&left);
      AStack_4d = tFloat;
    }
    else if (AVar1 == tByteBool) {
      rightStride = 4;
      leftStride = 4;
      err = ObjToInteger(&right);
      AStack_4d = tInt;
    }
    else {
      if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
        return errDomain;
      }
      rightStride = 4;
      leftStride = 4;
      err = ObjToInteger(&right);
      AStack_4d = tInt;
    }
  }
  else if (AVar1 == tFloat) {
    rightStride = 10;
    leftStride = 10;
    err = ObjToFloatInPlace(&right);
    AStack_4d = tFloat;
  }
  else if (AVar1 == tByteBool) {
    AVar1 = (*right)->type;
    if (AVar1 == tInt) {
      rightStride = 4;
      leftStride = 4;
      err = ObjToInteger(&left);
      AStack_4d = tInt;
    }
    else if (AVar1 == tFloat) {
      rightStride = 10;
      leftStride = 10;
      err = ObjToFloatInPlace(&left);
      AStack_4d = tFloat;
    }
    else if (AVar1 == tByteBool) {
      rightStride = 1;
      leftStride = 1;
      AStack_4d = tByteBool;
    }
    else {
      if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
        return errDomain;
      }
      rightStride = 1;
      leftStride = 1;
      err = ObjToByteBool(&right);
      AStack_4d = tByteBool;
    }
  }
  else {
    if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
      return errDomain;
    }
    AVar1 = (*right)->type;
    if (AVar1 == tInt) {
      err = ObjToPackedBool(&right);
      if (err != errNone) {
        if (err == errDomain) {
          err = ObjToInteger(&left);
          rightStride = 4;
          leftStride = 4;
          AStack_4d = tInt;
        }
        goto LAB_00280446;
      }
    }
    else if (AVar1 == tFloat) {
      err = ObjToPackedBool(&right);
      if (err != errNone) {
        if (err == errDomain) {
          err = ObjToFloatInPlace(&left);
          rightStride = 10;
          leftStride = 10;
          AStack_4d = tFloat;
        }
        goto LAB_00280446;
      }
    }
    else if (AVar1 == tByteBool) {
      err = ObjToPackedBool(&right);
      if (err != errNone) goto LAB_00280446;
    }
    else if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
      return errDomain;
    }
    AVar9 = CatenateBitMatrices(left,right,axisArg,&result);
    if (AVar9 == errNone) {
      err = errNone;
      goto LAB_00280bfc;
    }
    rightStride = 1;
    leftStride = 1;
    err = ObjToByteBool(&left);
    if (err != errNone) goto LAB_00280bfc;
    err = ObjToByteBool(&right);
    AStack_4d = tByteBool;
    SetWatchCursor();
  }
LAB_00280446:
  uVar6 = leftStride;
  if (err != errNone) goto LAB_00280bfc;
  if ((*left)->rank == 0) {
    if ((*right)->rank == 0) {
      rightChunk = leftStride;
      rows = 1;
      axisArg = 0;
      rightStride = 0;
      err = NewValue(&result,(char *)0x0,AStack_4d,1,2);
      if (err != errNone) goto LAB_00280bfc;
      (*result)[1].size = 2;
    }
    else {
      if (axisArg < 0) {
        axisArg = (int)(byte)((*right)->rank - 1);
      }
      rightChunk = LMULU((&(*right)[1].size)[axisArg],rightStride);
      resultCount = 1;
      rows = 1;
      bVar2 = (*right)->rank;
      for (i = 0; (int)i < (int)(uint)bVar2; i = i + 1) {
        if (i == axisArg) {
          resultCount = LMULU((&(*right)[1].size)[i] + 1,resultCount);
        }
        else {
          rows = LMULU((&(*right)[1].size)[i],rows);
          resultCount = LMULU((&(*right)[1].size)[i],resultCount);
        }
      }
      err = NewValue(&result,(char *)0x0,AStack_4d,bVar2,resultCount);
      if (err != errNone) goto LAB_00280bfc;
      for (i = 0; rightStride = rightChunk, (int)i < (int)(uint)bVar2; i = i + 1) {
        if (i == axisArg) {
          (&(*result)[1].size)[i] = (&(*right)[1].size)[i] + 1;
        }
        else {
          (&(*result)[1].size)[i] = (&(*right)[1].size)[i];
        }
      }
    }
    leftStride = 0;
    leftChunk = uVar6;
  }
  else if ((*right)->rank == 0) {
    if (axisArg < 0) {
      axisArg = (int)(byte)((*left)->rank - 1);
    }
    rightChunk = rightStride;
    rightStride = 0;
    leftChunk = LMULU((&(*left)[1].size)[axisArg],leftStride);
    resultCount = 1;
    rows = 1;
    bVar2 = (*left)->rank;
    for (i = 0; (int)i < (int)(uint)bVar2; i = i + 1) {
      if (i == axisArg) {
        resultCount = LMULU((&(*left)[1].size)[i] + 1,resultCount);
      }
      else {
        rows = LMULU((&(*left)[1].size)[i],rows);
        resultCount = LMULU((&(*left)[1].size)[i],resultCount);
      }
    }
    err = NewValue(&result,(char *)0x0,AStack_4d,bVar2,resultCount);
    if (err != errNone) goto LAB_00280bfc;
    for (i = 0; leftStride = leftChunk, (int)i < (int)(uint)bVar2; i = i + 1) {
      if (i == axisArg) {
        (&(*result)[1].size)[i] = (&(*left)[1].size)[i] + 1;
      }
      else {
        (&(*result)[1].size)[i] = (&(*left)[1].size)[i];
      }
    }
  }
  else {
    iVar10 = (uint)(*left)->rank - (uint)(*right)->rank;
    if ((iVar10 < -1) || (1 < iVar10)) {
      bVar5 = true;
    }
    else {
      bVar5 = false;
    }
    if (bVar5) {
      err = errRank;
      goto LAB_00280bfc;
    }
    bVar2 = (0 < iVar10) + (*right)->rank;
    if (axisArg < 0) {
      axisArg = bVar2 - 1;
    }
    iVar10 = ValueCount(right);
    iVar11 = ValueCount(left);
    err = NewValue(&result,(char *)0x0,AStack_4d,bVar2,iVar10 + iVar11);
    if (err != errNone) goto LAB_00280bfc;
    rows = 1;
    for (i = 0; (int)i < (int)(uint)bVar2; i = i + 1) {
      if (i == axisArg) {
        bVar3 = (*left)->rank;
        bVar4 = (*right)->rank;
        if (bVar4 < bVar3) {
          if (bVar4 != 1) {
            err = errNotInThisVersion;
            goto LAB_00280bfc;
          }
          (&(*result)[1].size)[i] = (&(*left)[1].size)[i] + 1;
          leftChunk = LMULU((&(*left)[1].size)[i],leftStride);
          rightChunk = rightStride;
        }
        else if (bVar3 < bVar4) {
          if (bVar3 != 1) {
            err = errNotInThisVersion;
            goto LAB_00280bfc;
          }
          (&(*result)[1].size)[i] = (&(*right)[1].size)[i] + 1;
          rightChunk = LMULU((&(*right)[1].size)[i],rightStride);
          leftChunk = leftStride;
        }
        else {
          (&(*result)[1].size)[i] = (&(*right)[1].size)[i] + (&(*left)[1].size)[i];
          leftChunk = LMULU((&(*left)[1].size)[i],leftStride);
          rightChunk = LMULU((&(*right)[1].size)[i],rightStride);
        }
      }
      else {
        if ((&(*left)[1].size)[i] != (&(*right)[1].size)[i]) {
          err = errLength;
          goto LAB_00280bfc;
        }
        (&(*result)[1].size)[i] = (&(*left)[1].size)[i];
        rows = LMULU((&(*left)[1].size)[i],rows);
      }
    }
    leftStride = leftChunk;
    rightStride = rightChunk;
  }
  if (err == errNone) {
    _HLock((Handle)left);
    _HLock((Handle)right);
    _HLock((Handle)result);
    leftSrc = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
    rightSrc = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
    dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (rows = rows - 1, rows != 0xffffffff) {
      _BlockMove(leftSrc,dst,leftChunk);
      leftSrc = (void *)(leftStride + (int)leftSrc);
      _BlockMove(rightSrc,(void *)(leftChunk + (int)dst),rightChunk);
      rightSrc = (void *)(rightStride + (int)rightSrc);
      dst = (void *)(rightChunk + (int)(leftChunk + (int)dst));
    }
    _HUnlock((Handle)left);
    _HUnlock((Handle)right);
    _HUnlock((Handle)result);
  }
LAB_00280bfc:
  if (err == errNone) {
    PopAndDispose();
    PopAndDispose();
    err = PushValue(result);
  }
  else if (result != (APLValueHandle)0x0) {
    DisposeValue(result);
  }
  if (left != ppAVar8) {
    DisposeValue(left);
  }
  if (right != ppAVar7) {
    DisposeValue(right);
  }
  return err;
}


// ==== CatenateBitMatrices @ 00280c5c  size 1026  callers: CatenateAlongAxis

/* Catenate two rank-2 packed-bit matrices with CopyBits (else errNotInThisVersion, and the caller
   falls back to byte
    booleans). Result type = tPictureBits if either operand is one - otherwise the type variable is
   never set and NewValue
    gets stack garbage (bug). axis 0: columns must match (errLength), rows added, right copied
   below; axis -1/1: rows must
    match, columns added, right copied to the right; other axes errRank. Sets baseAddr of all three
   BitMaps, OpenPort on a
    local GrafPort, CopyBits (srcCopy) twice, ClosePort - the previous port isn't restored. Row
   padding bits are not cleared. */

APLError __consulair
CatenateBitMatrices(APLValueHandle left,APLValueHandle right,int axis,APLValueHandle *resultOut)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  APLValue *pAVar3;
  int iVar4;
  int iVar5;
  APLError AVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  uint uVar10;
  BitMap *pBVar11;
  bool bVar12;
  Rect rect;
  GrafPort port;
  BitMap *resultBits;
  BitMap *rightBits;
  BitMap *leftBits;
  int resultType;
  int rows;
  int cols;
  APLError err;
  APLValueHandle result;
  APLValueHandle leftArg;
  APLValueHandle rightArg;
  int axisArg;
  APLValueHandle *resultOutArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&(&port)[1].pnMode;
  savedA5 = &A5;
  bVar12 = false;
  if ((*left)->rank == 2) {
    bVar12 = (*right)->rank == 2;
  }
  if (!bVar12) {
    return errNotInThisVersion;
  }
  bVar12 = (*left)->type == tPictureBits;
  if (!bVar12) {
    bVar12 = (*right)->type == tPictureBits;
  }
  if (bVar12) {
    resultType._3_1_ = tPictureBits;
  }
  leftArg = left;
  rightArg = right;
  axisArg = axis;
  resultOutArg = resultOut;
  if (axis != -1) {
    if (axis == 0) {
      pAVar1 = *left;
      iVar4._0_1_ = pAVar1[1].flags;
      iVar4._1_1_ = pAVar1[1].flags2;
      iVar4._2_2_ = pAVar1[1].reserved;
      pAVar1 = *right;
      iVar5._0_1_ = pAVar1[1].flags;
      iVar5._1_1_ = pAVar1[1].flags2;
      iVar5._2_2_ = pAVar1[1].reserved;
      if (iVar4 != iVar5) {
        return errLength;
      }
      iVar5 = (*right)[1].size + (*left)[1].size;
      gScalarExtent = iVar4;
      uVar10 = LMULS(iVar4,iVar5);
      AVar6 = NewValue(&result,(char *)0x0,(APLType)resultType,2,uVar10);
      if (AVar6 != errNone) {
        return AVar6;
      }
      (*result)[1].size = iVar5;
      pAVar1 = *result;
      pAVar1[1].flags = iVar4._0_1_;
      pAVar1[1].flags2 = iVar4._1_1_;
      pAVar1[1].reserved = iVar4._2_2_;
      _HLock((Handle)leftArg);
      _HLock((Handle)rightArg);
      _HLock((Handle)result);
      pAVar1 = *leftArg;
      bVar7 = (*leftArg)->rank << 2;
      pBVar11 = (BitMap *)((int)&pAVar1[1].size + (uint)bVar7);
      pAVar2 = *rightArg;
      bVar8 = (*rightArg)->rank << 2;
      rightBits = (BitMap *)((int)&pAVar2[1].size + (uint)bVar8);
      pAVar3 = *result;
      bVar9 = (*result)->rank << 2;
      resultBits = (BitMap *)((int)&pAVar3[1].size + (uint)bVar9);
      pBVar11->baseAddr = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar7);
      rightBits->baseAddr = (Ptr)((int)&pAVar2[1].sysId + (uint)bVar8);
      resultBits->baseAddr = (Ptr)((int)&pAVar3[1].sysId + (uint)bVar9);
      _OpenPort(&port);
      rect._0_4_ = *(undefined4 *)((int)&pAVar1[1].reserved + (uint)bVar7);
      rect._4_4_ = *(undefined4 *)((int)&pAVar1[1].name + bVar7 + 2);
      _CopyBits(pBVar11,resultBits,&rect,&rect,0,(RgnHandle)0x0);
      rect._0_4_ = *(undefined4 *)((int)&pAVar2[1].reserved + (uint)bVar8);
      rect._4_4_ = *(undefined4 *)((int)&pAVar2[1].name + bVar8 + 2);
      _OffsetRect(&rect,0,*(INTEGER *)((int)&pAVar1[1].name + bVar7 + 2));
      goto LAB_00280ff8;
    }
    if (axis != 1) {
      return errRank;
    }
  }
  iVar4 = (*left)[1].size;
  if (iVar4 != (*right)[1].size) {
    return errLength;
  }
  iVar5 = *(int *)&(*right)[1].flags + *(int *)&(*left)[1].flags;
  gScalarExtent = iVar5;
  frameMarker = (undefined *)&(&port)[1].pnMode;
  uVar10 = LMULS(iVar5,iVar4);
  AVar6 = NewValue(&result,(char *)0x0,(APLType)resultType,2,uVar10);
  if (AVar6 != errNone) {
    return AVar6;
  }
  (*result)[1].size = iVar4;
  *(int *)&(*result)[1].flags = iVar5;
  _HLock((Handle)leftArg);
  _HLock((Handle)rightArg);
  _HLock((Handle)result);
  pAVar1 = *leftArg;
  bVar7 = (*leftArg)->rank << 2;
  pBVar11 = (BitMap *)((int)&pAVar1[1].size + (uint)bVar7);
  pAVar2 = *rightArg;
  bVar8 = (*rightArg)->rank << 2;
  rightBits = (BitMap *)((int)&pAVar2[1].size + (uint)bVar8);
  pAVar3 = *result;
  bVar9 = (*result)->rank << 2;
  resultBits = (BitMap *)((int)&pAVar3[1].size + (uint)bVar9);
  pBVar11->baseAddr = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar7);
  rightBits->baseAddr = (Ptr)((int)&pAVar2[1].sysId + (uint)bVar8);
  resultBits->baseAddr = (Ptr)((int)&pAVar3[1].sysId + (uint)bVar9);
  _OpenPort(&port);
  rect._0_4_ = *(undefined4 *)((int)&pAVar1[1].reserved + (uint)bVar7);
  rect._4_4_ = *(undefined4 *)((int)&pAVar1[1].name + bVar7 + 2);
  _CopyBits(pBVar11,resultBits,&rect,&rect,0,(RgnHandle)0x0);
  rect._0_4_ = *(undefined4 *)((int)&pAVar2[1].reserved + (uint)bVar8);
  rect._4_4_ = *(undefined4 *)((int)&pAVar2[1].name + bVar8 + 2);
  _OffsetRect(&rect,*(INTEGER *)(&pAVar1[1].type + bVar7),0);
LAB_00280ff8:
  _CopyBits(rightBits,resultBits,&rightBits->bounds,&rect,0,(RgnHandle)0x0);
  _ClosePort(&port);
  _HUnlock((Handle)leftArg);
  _HUnlock((Handle)rightArg);
  _HUnlock((Handle)result);
  *resultOutArg = result;
  return errNone;
}


