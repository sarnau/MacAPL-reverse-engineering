// ==== PrimIndex @ 00150000  size 1908  callers: jt_PrimIndex

/* A[I] (top of stack = A, below it the index: one value or a ';' list). Bits/pict A converted to
   byte booleans (and back).
    One 20-byte descriptor per axis {data, count, pos, element stride, index handle}; elided axes
   run 0..n-1.
    BUG: the bound is 0 <= i - quad-IO <= ValueCount(A) (minus 1 only when quad-IO = 0) - the whole
   array's count, not the
    axis length, and off by one for quad-IO 1: V[1+rho V] and M[5;1] (2x3) read past the data. Index
   values that need
    ObjToInteger leave their copy locked and undisposed (only the original handle is unlocked). */

APLError __consulair PrimIndex(void)

{
  byte bVar1;
  bool bVar2;
  APLValue *pAVar3;
  APLError AVar4;
  uint cnt;
  int iVar5;
  int iVar6;
  int *ax;
  int *axes;
  uint origType;
  int io;
  uint stride;
  int bound;
  uint resultCount;
  int len_or_pos;
  int axis;
  uint resultRank;
  uint axisCount;
  uint indexType;
  int elemSize;
  APLError err;
  void *src;
  void *srcBase_or_shapeDst;
  void *item_or_dst;
  APLValue *resultPtr;
  APLValue *arrayPtr;
  APLValue *indexPtr;
  APLValueHandle unpacked;
  APLValueHandle axisIndex;
  APLValueHandle result;
  APLValueHandle array;
  APLValueHandle index;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar4 = PeekValue(&array,0);
  if (AVar4 != errNone) {
    return AVar4;
  }
  origType = (uint)(*array)->type;
  if (origType != 4) {
    if (origType == 0xc) {
      AVar4 = ObjToPackedBool(&array);
      if (AVar4 != errNone) {
        return AVar4;
      }
      PopAndDispose();
      PushValue(array);
    }
    else if ((origType != 0xd) && (origType != 0xe)) {
      origType = 0;
      goto LAB_001500ba;
    }
    AVar4 = ObjToByteBool(&array);
    if (AVar4 != errNone) {
      return AVar4;
    }
    PopAndDispose();
    PushValue(array);
  }
LAB_001500ba:
  _HLock((Handle)array);
  arrayPtr = *array;
  AVar4 = PeekValue(&index,1);
  if (AVar4 != errNone) {
    return AVar4;
  }
  _HLock((Handle)index);
  indexPtr = *index;
  if (arrayPtr->rank == 0) {
LAB_00150102:
    err = errRank;
LAB_0015010a:
    _HUnlock((Handle)array);
    _HUnlock((Handle)index);
    return err;
  }
  cnt = (uint)(short)(char)gElemSize[arrayPtr->type];
  if (indexPtr->type == tNested) {
    if (indexPtr->rank != 1) {
      err = errDomain;
      goto LAB_0015010a;
    }
    axisCount = indexPtr[1].size;
    if (arrayPtr->rank != axisCount) {
      err = errRank;
      goto LAB_0015010a;
    }
    iVar5 = LMULS(0x14,axisCount);
    axes = (int *)_NewPtr(iVar5);
    if (axes == (int *)0x0) {
      err = errWSFull;
      goto LAB_0015010a;
    }
    resultCount = 1;
    resultRank = 0;
    ElementPtr(indexPtr,&item_or_dst,axisCount - 1);
    axis = axisCount - 1;
    iVar5 = LMULS(axis,0x14);
    ax = (int *)(iVar5 + (int)axes);
    stride = cnt;
    for (; -1 < axis; axis = axis + -1) {
      axisIndex = *(APLValueHandle *)item_or_dst;
      ax[3] = (int)axisIndex;
      if (axisIndex == (APLValueHandle)0x0) {
        *ax = 0;
        len_or_pos = (&arrayPtr[1].size)[axis];
        resultRank = resultRank + 1;
      }
      else {
        err = ObjToInteger(&axisIndex);
        if (err != errNone) {
          _DisposePtr((Ptr)axes);
          goto LAB_0015010a;
        }
        _HLock((Handle)axisIndex);
        *ax = (int)&(*axisIndex)[1].size + (uint)(byte)((*axisIndex)->rank << 2);
        len_or_pos = ValueCount(axisIndex);
        resultRank = (*axisIndex)->rank + resultRank;
      }
      ax[4] = stride;
      stride = LMULU((&arrayPtr[1].size)[axis],stride);
      ax[2] = 0;
      ax[1] = len_or_pos;
      resultCount = LMULS(len_or_pos,resultCount);
      item_or_dst = (void *)((int)item_or_dst + -4);
      ax = ax + -5;
    }
  }
  else {
    axisCount = 1;
    if (arrayPtr->rank != 1) goto LAB_00150102;
    axes = (int *)_NewPtr(0x14);
    if (axes == (int *)0x0) {
      err = errWSFull;
      goto LAB_0015010a;
    }
    arrayPtr = *array;
    _HUnlock((Handle)index);
    AVar4 = ObjToInteger(&index);
    if (AVar4 != errNone) {
      _DisposePtr((Ptr)axes);
      err = errDomain;
      goto LAB_0015010a;
    }
    _HLock((Handle)index);
    indexPtr = *index;
    axes[3] = (int)index;
    *axes = (int)&indexPtr[1].size + (uint)(byte)(indexPtr->rank << 2);
    axes[4] = cnt;
    resultRank._3_1_ = indexPtr->rank;
    resultCount = ValueCount(index);
    axes[1] = resultCount;
    axes[2] = 0;
  }
  AVar4 = NewValue(&result,(char *)0x0,arrayPtr->type,(byte)resultRank,resultCount);
  if (AVar4 != errNone) {
    _DisposePtr((Ptr)axes);
    return AVar4;
  }
  _HLock((Handle)result);
  resultPtr = *result;
  bound = ValueCount(array);
  item_or_dst = (void *)((int)&resultPtr[1].size + (uint)(byte)(resultPtr->rank << 2));
  bVar1 = arrayPtr->rank;
  pAVar3 = arrayPtr + 1;
  iVar5 = gTasks[gCurTask].quadIO;
  if (iVar5 == 0) {
    bound = bound + -1;
  }
  while (resultCount = resultCount - 1, resultCount != 0xffffffff) {
    ax = axes;
    src = (void *)((int)&pAVar3->size + (uint)(byte)(bVar1 << 2));
    for (axis = 0; axis < (int)axisCount; axis = axis + 1) {
      if (*ax == 0) {
        len_or_pos = ax[2];
      }
      else {
        len_or_pos = *(int *)(ax[2] * 4 + *ax) - iVar5;
        if ((len_or_pos < 0) || (bound < len_or_pos)) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        if (bVar2) {
          err = errIndex;
          goto LAB_00150700;
        }
      }
      iVar6 = LMULS(ax[4],len_or_pos);
      src = (void *)(iVar6 + (int)src);
      ax = ax + 5;
    }
    _BlockMove(src,item_or_dst,cnt);
    item_or_dst = (void *)(cnt + (int)item_or_dst);
    iVar6 = LMULS(axisCount - 1,0x14);
    axis = 0;
    for (ax = (int *)(iVar6 + (int)axes);
        (axis < (int)axisCount && (ax[2] = ax[2] + 1, ax[1] <= ax[2])); ax = ax + -5) {
      ax[2] = 0;
      axis = axis + 1;
    }
  }
  srcBase_or_shapeDst = *result + 1;
  ax = axes;
  for (axis = 0; axis < (int)axisCount; axis = axis + 1) {
    if (ax[3] == 0) {
      item_or_dst = ax + 1;
      len_or_pos = 4;
    }
    else {
      indexPtr = *(APLValue **)ax[3];
      item_or_dst = indexPtr + 1;
      len_or_pos = (int)(byte)(indexPtr->rank << 2);
    }
    _BlockMove(item_or_dst,srcBase_or_shapeDst,len_or_pos);
    ax = ax + 5;
    srcBase_or_shapeDst = (void *)(len_or_pos + (int)srcBase_or_shapeDst);
  }
  unpacked = result;
  if (origType == 4) {
LAB_0015068a:
    err = ObjToPackedBool(&result);
    if (err != errNone) goto LAB_00150700;
    DisposeValue(unpacked);
  }
  else if (origType == 0xc) {
LAB_001506b0:
    if ((*result)->rank != 2) goto LAB_0015068a;
    err = ObjToPictureBitmap(&result);
    if (err != errNone) goto LAB_00150700;
    DisposeValue(unpacked);
  }
  else {
    if (origType == 0xd) goto LAB_0015068a;
    if (origType == 0xe) goto LAB_001506b0;
  }
  err = errNone;
LAB_00150700:
  ax = axes;
  for (axis = 0; axis < (int)axisCount; axis = axis + 1) {
    axisIndex = (APLValueHandle)ax[3];
    if (axisIndex != (APLValueHandle)0x0) {
      _HUnlock((Handle)axisIndex);
    }
    ax = ax + 5;
  }
  _HUnlock((Handle)array);
  _HUnlock((Handle)index);
  _HUnlock((Handle)result);
  _DisposePtr((Ptr)axes);
  if (err == errNone) {
    PopAndDispose();
    PopAndDispose();
    PushValue(result);
  }
  return err;
}


// ==== AssignName @ 00150774  size 734  callers: AssignName,InterpStep

/* name<-V, V = top of the value stack (peeked, stays there as the result).
    quad<-V: DisplayValueLine; quote-quad<-V: DisplayValue (no CR).
    LookupName(0, name) (dynamic scope). Found (with or without a value):
      vfLocked -> errNone and nothing happens (labels, system functions, locked functions);
   tFunction -> errSyntax;
      system name -> its get handler first (CallSystemName(var, 0)); the picture variable
   (gPictBitmap): a bitmap value
      invalidates the picture window, any other value closes it.
    Not found: len must be 1..255 (errSymbolName); a new global of V's type/rank/count is created
   and DefineName'd.
    System name: the set handler runs with V temporarily carrying the target's sysId
   (CallSystemName(V, 1)).
    Then ObjCopyIntoVar(V, var) copies the value; TF_MODIFIED is set. */

APLError __consulair AssignName(char *name,int len)

{
  SysNameId SVar1;
  bool bVar2;
  uint count;
  APLError AVar3;
  char cName [258];
  SysNameId savedSysId;
  int index;
  APLError err;
  SymbolTableHandle table;
  APLValueHandle value;
  APLValueHandle var;
  char *nameArg;
  int lenArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = cName + 0x132;
  savedA5 = &A5;
  nameArg = name;
  lenArg = len;
  err = PeekValue(&value,0);
  if (err != errNone) {
    return err;
  }
  if (lenArg == 1) {
    if (*nameArg == -0x4e) {
      AVar3 = DisplayValue();
      return AVar3;
    }
    if (*nameArg == -0x3e) {
      AVar3 = DisplayValueLine();
      return AVar3;
    }
  }
  err = LookupName((HandleVectorHandle)0x0,nameArg,lenArg,&var,&table,&index);
  if (err != errNone && err != errValue) {
    return err;
  }
  if ((err == errNone) || (var != (APLValueHandle)0x0)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if (bVar2) {
    if (((*var)->flags & vfLocked) != vfNone) {
      return errNone;
    }
    if ((*var)->type == tFunction) {
      return errSyntax;
    }
    if (((*var)->sysId != sidNone) && (err = CallSystemName(var,0), err != errNone)) {
      return err;
    }
    if (var == gPictBitmap) {
      if (((*value)->type == tBits) || ((*value)->type == tPictureBits)) {
        _SetPort(&gPictWindow->port);
        _InvalRect(&gPictWindowRec.port.portRect);
      }
      else {
        _CloseWindow(gPictWindow);
        gPictBitmap = (APLValueHandle)0x0;
        gPictWindow = (WindowPtr)0x0;
      }
    }
  }
  else {
    if ((lenArg < 1) || (0xff < lenArg)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (bVar2) {
      return errSymbolName;
    }
    _BlockMove(nameArg,cName,lenArg);
    cName[lenArg] = '\0';
    if ((*value)->rank == 0) {
      gScalarExtent = 1;
    }
    else {
      gScalarExtent = (&(*value)[1].size)[(byte)((*value)->rank - 1)];
    }
    count = ValueCount(value);
    err = NewValue(&var,cName,(*value)->type,(*value)->rank,count);
    if (err != errNone) {
      return err;
    }
    err = DefineName((HandleVectorHandle)(*gTasks[gCurTask].wsRoot)->symbols,var,
                     (SymbolTableHandle *)0x0,(int *)0x0);
    if (err != errNone) {
      DisposeValue(var);
      return err;
    }
  }
  if ((*var)->sysId != sidNone) {
    SVar1 = (*value)->sysId;
    (*value)->sysId = (*var)->sysId;
    err = CallSystemName(value,1);
    (*value)->sysId = SVar1;
    if (err != errNone) {
      return err;
    }
  }
  AVar3 = ObjCopyIntoVar(value,var);
  gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_MODIFIED;
  return AVar3;
}


// ==== AssignIndexed @ 00150a56  size 3604  callers: AssignIndexed,InterpStep

/* N[I] <- V. Same per-axis descriptors and the same bound as PrimIndex (BUG: total count, off by
   one for quad-IO 1),
    so V[1+rho V] <- X writes one element past the variable and M[9;1] <- X writes far past it.
   Float V into an int N
    converts N in place (IntToFloatInPlace); the source goes through ObjToFloatInPlace. */

APLError __consulair AssignIndexed(char *str0,int n1)

{
  APLValue *pAVar1;
  APLType AVar2;
  bool bVar3;
  APLError AVar4;
  byte bVar7;
  uint cnt;
  int iVar5;
  uint uVar6;
  byte bVar8;
  byte bVar9;
  int iVar10;
  int *p;
  BitMap *bits;
  int *piVar11;
  uint srcBit;
  uint resultBit;
  uint dstBit;
  int isBits;
  int io;
  uint stride;
  int bound;
  uint resultCount;
  int srcStep;
  int len_or_pos;
  int axis;
  uint resultRank;
  uint axisCount;
  uint indexType;
  int elemSize;
  APLError err;
  void *srcData;
  void *dst;
  void *varData_or_shapeDst;
  void *item_or_dst;
  APLValue *resultPtr;
  APLValue *varPtr;
  APLValue *indexPtr;
  APLValueHandle varOrig;
  APLValueHandle srcOrig;
  APLValueHandle axisIndex;
  APLValueHandle src;
  APLValueHandle result;
  APLValueHandle var;
  APLValueHandle index;
  char *name;
  int nameLen;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if ((n1 == 1) && ((*str0 == -0x4e || (*str0 == -0x3e)))) {
    return errIndex;
  }
  name = str0;
  nameLen = n1;
  AVar4 = LookupName((HandleVectorHandle)0x0,str0,n1,&var,(SymbolTableHandle *)0x0,(int *)0x0);
  if (AVar4 != errNone) {
    return AVar4;
  }
  if (((*var)->sysId != sidNone) && (AVar4 = CallSystemName(var,0), AVar4 != errNone)) {
    return AVar4;
  }
  AVar4 = PeekValue(&index,0);
  if (AVar4 != errNone) {
    return AVar4;
  }
  AVar4 = PeekValue(&src,1);
  if (AVar4 != errNone) {
    return AVar4;
  }
  srcOrig = src;
  varOrig = var;
  if ((*var)->type != (*src)->type) {
    AVar2 = (*var)->type;
    if (AVar2 == tInt) {
      AVar2 = (*src)->type;
      if (AVar2 == tFloat) {
        AVar4 = IntToFloatInPlace(var);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
      else {
        if (((AVar2 != tByteBool) && (AVar2 != tBits)) && (AVar2 != tPictureBits)) {
          return errDomain;
        }
        AVar4 = ObjToInteger(&src);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
    }
    else if (AVar2 == tFloat) {
      AVar2 = (*src)->type;
      if (((AVar2 != tInt) && (AVar2 != tByteBool)) && ((AVar2 != tBits && (AVar2 != tPictureBits)))
         ) {
        return errDomain;
      }
      AVar4 = ObjToFloatInPlace(&src);
      if (AVar4 != errNone) {
        return AVar4;
      }
    }
    else if (AVar2 == tByteBool) {
      AVar2 = (*src)->type;
      if (AVar2 == tInt) {
        AVar4 = ByteBoolToIntInPlace((Handle)var);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
      else if (AVar2 == tFloat) {
        AVar4 = ByteBoolToFloatInPlace(var);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
      else {
        if ((AVar2 != tBits) && (AVar2 != tPictureBits)) {
          return errDomain;
        }
        AVar4 = ObjToByteBool(&src);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
    }
    else {
      if ((AVar2 != tBits) && (AVar2 != tPictureBits)) {
        return errDomain;
      }
      AVar2 = (*src)->type;
      if (AVar2 == tInt) {
        err = ObjToPackedBool(&src);
        if (err == errDomain) {
          err = PackedBoolToIntInPlace((Handle)var);
        }
        if (err != errNone) {
          return err;
        }
      }
      else if (AVar2 == tFloat) {
        err = ObjToPackedBool(&src);
        if (err == errDomain) {
          err = PackedBoolToFloatInPlace((Handle)var);
        }
        if (err != errNone) {
          return err;
        }
      }
      else {
        if (AVar2 != tByteBool) {
          return errDomain;
        }
        AVar4 = ObjToPackedBool(&src);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
    }
  }
  if (((*src)->type == tBits) || ((*src)->type == tPictureBits)) {
    isBits = -1;
  }
  else {
    isBits = 0;
  }
  _HLock((Handle)var);
  varPtr = *var;
  _HLock((Handle)index);
  indexPtr = *index;
  _HLock((Handle)src);
  pAVar1 = *src;
  bVar7 = (*src)->rank << 2;
  srcData = (void *)((int)&pAVar1[1].size + (uint)bVar7);
  srcStep = (int)(short)(char)gElemSize[(*src)->type];
  if (varPtr->rank != 0) {
    cnt = (uint)(short)(char)gElemSize[varPtr->type];
    if (indexPtr->type == tNested) {
      if (indexPtr->rank == 1) {
        axisCount = indexPtr[1].size;
        if (varPtr->rank == axisCount) {
          iVar5 = LMULS(0x14,axisCount);
          p = (int *)_NewPtr(iVar5);
          if (p != (int *)0x0) {
            resultCount = 1;
            resultRank = 0;
            ElementPtr(indexPtr,&item_or_dst,axisCount - 1);
            axis = axisCount - 1;
            iVar5 = LMULS(axis,0x14);
            piVar11 = (int *)(iVar5 + (int)p);
            gScalarExtent = -1;
            stride = cnt;
            for (; -1 < axis; axis = axis + -1) {
              axisIndex = *(APLValueHandle *)item_or_dst;
              piVar11[3] = (int)axisIndex;
              if (axisIndex == (APLValueHandle)0x0) {
                *piVar11 = 0;
                len_or_pos = (&varPtr[1].size)[axis];
                resultRank = resultRank + 1;
              }
              else {
                err = ObjToInteger(&axisIndex);
                if (err != errNone) {
                  _DisposePtr((Ptr)p);
                  goto LAB_00150efc;
                }
                _HLock((Handle)axisIndex);
                *piVar11 = (int)&(*axisIndex)[1].size + (uint)(byte)((*axisIndex)->rank << 2);
                len_or_pos = ValueCount(axisIndex);
                resultRank = (*axisIndex)->rank + resultRank;
              }
              piVar11[4] = stride;
              stride = LMULU((&varPtr[1].size)[axis],stride);
              piVar11[2] = 0;
              piVar11[1] = len_or_pos;
              resultCount = LMULS(len_or_pos,resultCount);
              item_or_dst = (void *)((int)item_or_dst + -4);
              piVar11 = piVar11 + -5;
            }
            if (0x7fffffff < gScalarExtent) {
              gScalarExtent = len_or_pos;
            }
            goto LAB_00151274;
          }
          err = errWSFull;
        }
        else {
          err = errRank;
        }
      }
      else {
        err = errDomain;
      }
      goto LAB_00150efc;
    }
    axisCount = 1;
    if (varPtr->rank == 1) {
      p = (int *)_NewPtr(0x14);
      if (p == (int *)0x0) {
        err = errWSFull;
      }
      else {
        varPtr = *var;
        _HUnlock((Handle)index);
        AVar4 = ObjToInteger(&index);
        if (AVar4 == errNone) {
          _HLock((Handle)index);
          indexPtr = *index;
          p[3] = (int)index;
          *p = (int)&indexPtr[1].size + (uint)(byte)(indexPtr->rank << 2);
          p[4] = cnt;
          resultRank._3_1_ = indexPtr->rank;
          gScalarExtent = ValueCount(index);
          p[1] = gScalarExtent;
          p[2] = 0;
          resultCount = gScalarExtent;
LAB_00151274:
          iVar5 = ValueCount(src);
          if (iVar5 == 1) {
            srcStep = 0;
          }
          else {
            uVar6 = ValueCount(src);
            if (uVar6 != resultCount) {
              _DisposePtr((Ptr)p);
              return errLength;
            }
          }
          AVar4 = NewValue(&result,(char *)0x0,varPtr->type,(byte)resultRank,resultCount);
          if (AVar4 != errNone) {
            _DisposePtr((Ptr)p);
            return AVar4;
          }
          _HLock((Handle)result);
          resultPtr = *result;
          bound = ValueCount(var);
          bVar8 = resultPtr->rank << 2;
          item_or_dst = (void *)((int)&resultPtr[1].size + (uint)bVar8);
          bVar9 = varPtr->rank << 2;
          bits = (BitMap *)((int)&varPtr[1].size + (uint)bVar9);
          iVar5 = gTasks[gCurTask].quadIO;
          if (iVar5 == 0) {
            bound = bound + -1;
          }
          if (isBits == 0) {
            while (resultCount = resultCount - 1, resultCount != 0xffffffff) {
              piVar11 = p;
              dst = bits;
              for (axis = 0; axis < (int)axisCount; axis = axis + 1) {
                if (*piVar11 == 0) {
                  len_or_pos = piVar11[2];
                }
                else {
                  len_or_pos = *(int *)(piVar11[2] * 4 + *piVar11) - iVar5;
                  if ((len_or_pos < 0) || (bound < len_or_pos)) {
                    bVar3 = true;
                  }
                  else {
                    bVar3 = false;
                  }
                  if (bVar3) {
                    err = errIndex;
                    goto LAB_0015176a;
                  }
                }
                iVar10 = LMULS(piVar11[4],len_or_pos);
                dst = (void *)(iVar10 + (int)dst);
                piVar11 = piVar11 + 5;
              }
              _BlockMove(srcData,item_or_dst,cnt);
              _BlockMove(srcData,dst,cnt);
              srcData = (void *)(srcStep + (int)srcData);
              item_or_dst = (void *)(cnt + (int)item_or_dst);
              iVar10 = LMULS(axisCount - 1,0x14);
              axis = 0;
              for (iVar10 = iVar10 + (int)p;
                  (axis < (int)axisCount &&
                  (*(int *)(iVar10 + 8) = *(int *)(iVar10 + 8) + 1,
                  *(int *)(iVar10 + 4) <= *(int *)(iVar10 + 8))); iVar10 = iVar10 + -0x14) {
                *(undefined4 *)(iVar10 + 8) = 0;
                axis = axis + 1;
              }
            }
          }
          else {
            bits->baseAddr = (Ptr)((int)&varPtr[1].sysId + (uint)bVar9);
            *(uint *)item_or_dst = (int)&resultPtr[1].sysId + (uint)bVar8;
            ((BitMap *)srcData)->baseAddr = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar7);
            srcBit = 0;
            resultBit = 0;
            while (resultCount = resultCount - 1, resultCount != 0xffffffff) {
              dstBit = 0;
              piVar11 = p;
              for (axis = 0; axis < (int)axisCount; axis = axis + 1) {
                if (*piVar11 == 0) {
                  len_or_pos = piVar11[2];
                }
                else {
                  len_or_pos = *(int *)(piVar11[2] * 4 + *piVar11) - iVar5;
                  if ((len_or_pos < 0) || (bound < len_or_pos)) {
                    bVar3 = true;
                  }
                  else {
                    bVar3 = false;
                  }
                  if (bVar3) {
                    err = errIndex;
                    goto LAB_0015176a;
                  }
                }
                iVar10 = LMULS(piVar11[4],len_or_pos);
                dstBit = iVar10 + dstBit;
                piVar11 = piVar11 + 5;
              }
              iVar10 = GetBit(srcData,srcBit);
              SetBit(item_or_dst,resultBit,iVar10);
              SetBit(bits,dstBit,iVar10);
              srcBit = srcStep + srcBit;
              resultBit = resultBit + 1;
              iVar10 = LMULS(axisCount - 1,0x14);
              axis = 0;
              for (iVar10 = iVar10 + (int)p;
                  (axis < (int)axisCount &&
                  (*(int *)(iVar10 + 8) = *(int *)(iVar10 + 8) + 1,
                  *(int *)(iVar10 + 4) <= *(int *)(iVar10 + 8))); iVar10 = iVar10 + -0x14) {
                *(undefined4 *)(iVar10 + 8) = 0;
                axis = axis + 1;
              }
            }
          }
          varData_or_shapeDst = *result + 1;
          piVar11 = p;
          for (axis = 0; axis < (int)axisCount; axis = axis + 1) {
            if (piVar11[3] == 0) {
              item_or_dst = piVar11 + 1;
              len_or_pos = 4;
            }
            else {
              indexPtr = *(APLValue **)piVar11[3];
              item_or_dst = indexPtr + 1;
              len_or_pos = (int)(byte)(indexPtr->rank << 2);
            }
            _BlockMove(item_or_dst,varData_or_shapeDst,len_or_pos);
            piVar11 = piVar11 + 5;
            varData_or_shapeDst = (void *)(len_or_pos + (int)varData_or_shapeDst);
          }
          if (var == gPictBitmap) {
            if (((*var)->type == tBits) || ((*var)->type == tPictureBits)) {
              _SetPort(&gPictWindow->port);
              _InvalRect(&gPictWindowRec.port.portRect);
            }
            else {
              _CloseWindow(gPictWindow);
              gPictBitmap = (APLValueHandle)0x0;
              gPictWindow = (WindowPtr)0x0;
            }
          }
          if (((*var)->sysId == sidNone) || (err = CallSystemName(var,1), err == errNone)) {
            err = errNone;
          }
LAB_0015176a:
          piVar11 = p;
          for (axis = 0; axis < (int)axisCount; axis = axis + 1) {
            axisIndex = (APLValueHandle)piVar11[3];
            if (axisIndex != (APLValueHandle)0x0) {
              _HUnlock((Handle)axisIndex);
            }
            piVar11 = piVar11 + 5;
          }
          _HUnlock((Handle)var);
          _HUnlock((Handle)index);
          _HUnlock((Handle)result);
          _HUnlock((Handle)src);
          _DisposePtr((Ptr)p);
          if (srcOrig != src) {
            DisposeValue(src);
          }
          if (err == errNone) {
            if (((*result)->sysId != sidNone) && (err = CallSystemName(result,1), err != errNone)) {
              DisposeValue(result);
              return err;
            }
            PopAndDispose();
            PopAndDispose();
            PushValue(result);
          }
          return err;
        }
        _DisposePtr((Ptr)p);
        err = errDomain;
      }
      goto LAB_00150efc;
    }
  }
  err = errRank;
LAB_00150efc:
  _HUnlock((Handle)var);
  _HUnlock((Handle)index);
  _HUnlock((Handle)src);
  if (srcOrig != src) {
    DisposeValue(src);
  }
  return err;
}


// ==== BuildIndexList_Dead @ 00151882  size 418  callers: jt_BuildIndexList_Dead

/* Dyadic ';' (CallDyadicPrim char $3B -> JT225), unreachable: the line scanner turns ';' into an
   ecSemicolon marker
    and CollectIndexList builds the list instead, so no ecPendingDyadic item ever carries ';'.
    L;R (L = depth 0, R = depth 1): R a temporary rank-1 tNested -> L is prepended (SetValueCount
   not checked; a nested
    R from parentheses or a function would be flattened); else a new 2-element tNested [L, R].
   Operands go through
    ObjDeepCopy (variables copied, temporaries kept) and stay vfTemporary. */

APLError __consulair BuildIndexList_Dead(void)

{
  APLValue *pAVar1;
  bool bVar2;
  APLError AVar3;
  int iVar4;
  byte bVar6;
  APLError AVar5;
  undefined4 *src;
  int count;
  APLError err;
  APLValueHandle *elems;
  APLValue *obj;
  APLValueHandle result;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar3 = PeekValue(&left,0);
  if ((AVar3 == errNone) && (AVar3 = PeekValue(&right,1), AVar3 == errNone)) {
    pAVar1 = *right;
    if (((pAVar1->flags & vfTemporary) == vfNone) || (pAVar1->type != tNested)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if ((!bVar2) || (pAVar1->rank != 1)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      result = right;
      iVar4 = ValueCount(right);
      SetValueCount(right,iVar4 + 1);
      pAVar1 = *right;
      bVar6 = pAVar1->rank << 2;
      src = (undefined4 *)((int)&pAVar1[1].size + (uint)bVar6);
      _BlockMove(src,&pAVar1[1].flags + bVar6,iVar4 << 2);
      pAVar1[1].size = iVar4 + 1;
      ObjDeepCopy(&left);
      *src = left;
      PopValue(&left);
    }
    else {
      AVar5 = NewValue(&result,(char *)0x0,tNested,1,2);
      if (AVar5 != errNone) {
        return AVar5;
      }
      pAVar1 = *result;
      pAVar1[1].size = 2;
      ObjDeepCopy(&left);
      ObjDeepCopy(&right);
      *(APLValueHandle *)&pAVar1[1].flags = left;
      pAVar1[1].name = (Handle)right;
      PopValue(&left);
      PopValue(&right);
      AVar3 = PushValue(result);
    }
  }
  return AVar3;
}


// ==== PrimBranch @ 00151a24  size 438  callers: PrimBranch

/* branch B (JT224): an empty B is a no-op. Otherwise N = the first element (ObjToInteger); from
   immediate
    execution it resumes the suspended function below; it stores N as the frame's line (code = low
   word of N),
    sets a = 1 (entered by branch) and TF_NO_RESULT_DISPLAY, and returns errStopPoint when that
   line's stop bit is set.
    BUG: function elements are [0] locals, [1] header, [k+1] line k (SysSTOP uses (k+2)*4+$10,
   InterpStep code+1),
    but this reads element N ((N+1)*4+$10, $151BAA-$151BC0) = line N-1. InterpStep skips its own
   stop test for
    branched lines (a == 1), so after ->N a stop on line N is missed and one on line N-1 fires.
    BUG: N is not range-checked: N above the line count + 1 (the usual ->100 exit) or negative reads
   a long past the
    element array and dereferences it as a handle: an address error on an odd value, else a random
   STOP POINT.
    B and its integer copy are never disposed. */

APLError __consulair PrimBranch(void)

{
  int iVar1;
  byte bVar2;
  APLValueHandle target;
  int lineNo;
  APLError err;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PopValue(&target);
  if ((err == errNone) && (iVar1 = ValueCount(target), iVar1 != 0)) {
    err = PeekExec(&gCurItem,0);
    err = ObjToInteger(&target);
    if (err == errNone) {
      if (gCurItem.code == ecImmediate) {
        err = PeekExec(&gCurItem,1);
        if (err == errInternalStack) {
          return errNone;
        }
        if (err != errNone) {
          return err;
        }
        if (gCurItem.code < ecFirstLine) {
          return errNone;
        }
        if (-1 < gCurItem.pos.n) {
          return errNone;
        }
        err = PopExec(&gCurItem);
        err = PeekExec(&gCurItem,0);
        gCurItem.pos.n = 0;
      }
      else {
        err = errNone;
        if (gCurItem.code < ecCallPending) {
          return errNone;
        }
      }
      _HLock((Handle)target);
      bVar2 = (*target)->rank << 2;
      lineNo = *(int *)((int)&(*target)[1].size + (uint)bVar2);
      gCurItem.code = *(ExecCode *)((int)&(*target)[1].size + bVar2 + 2);
      _HUnlock((Handle)target);
      gCurItem.a = 1;
      err = PokeExec(&gCurItem,0);
      if (err == errNone) {
        gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_NO_RESULT_DISPLAY;
        err = PeekExec(&gCurItem,1);
        if ((*(byte *)(**(int **)(&(*gCurItem.handle)[1].flags + lineNo * 4) + 5) & 8) != 0) {
          err = errStopPoint;
        }
      }
    }
  }
  return err;
}


// ==== NakedBranchUnwind @ 00151bda  size 282  callers: InterpStep,NakedBranchUnwind

/* bare → [medium; B_objects] */

APLError __consulair NakedBranchUnwind(void)

{
  APLError AVar1;
  APLError AVar2;
  APLError err;
  undefined *frameMarker;
  
  gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
  PeekExec(&gCurItem,0);
  if (gCurItem.code == ecImmediate) {
    PopExec(&gCurItem);
    PopExec(&gCurItem);
  }
  while (AVar1 = PeekExec(&gCurItem,0), AVar1 == errNone) {
    if (gCurItem.code < ecFirstLine) {
      PopExec(&gCurItem);
    }
    else {
      if (gCurItem.pos.n < 0) {
        err = PeekExec(&gCurItem,1);
        if (err != errNone) {
          return err;
        }
        do {
          if (gTasks[gCurTask].valueDepth <= (short)(char)gCurItem.a) {
            return err;
          }
          err = PopAndDispose();
        } while (err == errNone);
        return err;
      }
      PopExec(&gCurItem);
    }
  }
  do {
    AVar2 = PopAndDispose();
  } while (AVar2 == errNone);
  if (AVar1 == errInternalStack) {
    return errNone;
  }
  return AVar1;
}


// ==== StubNotAvailable3 @ 00151cf4  size 14  callers: 

/* returns errNotInThisVersion; unreferenced */

APLError __consulair StubNotAvailable3(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== StubNotAvailable4 @ 00151d02  size 14  callers: 

/* returns errNotInThisVersion; unreferenced */

APLError __consulair StubNotAvailable4(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


