// ==== ObjDeepCopy @ 00100000  size 352  callers: BitmapFlipVertical,BuildIndexList_Dead,MonRoll,ObjDeepCopy,PrimDyadicRotate,PrimReverse,PrimReverseFirst

/* Copy *value unless it is a temporary (then *value is unchanged). The copy: name 0, vfTemporary;
   tNested elements copied recursively and their vfTemporary cleared (so DisposeValue of the copy
   keeps them); types 7..12 -> errNotInThisVersion (copy kept). NewHandle checked; the original is
   not freed. */

APLError __consulair ObjDeepCopy(APLValueHandle *value)

{
  APLValue *pAVar1;
  undefined4 *puStack_2c;
  int iStack_28;
  APLError AStack_20;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_14 = *value;
  if (((*local_14)->flags & vfTemporary) == vfNone) {
    local_10 = value;
    _HLock((Handle)local_14);
    pAVar1 = *local_14;
    ppAStack_18 = (APLValueHandle)_NewHandle(pAVar1->size);
    if (ppAStack_18 == (APLValueHandle)0x0) {
      _HUnlock((Handle)local_14);
      AStack_20 = errWSFull;
    }
    else {
      _HLock((Handle)ppAStack_18);
      _BlockMove(pAVar1,*ppAStack_18,pAVar1->size);
      *local_10 = ppAStack_18;
      _HUnlock((Handle)local_14);
      local_14 = ppAStack_18;
      pAVar1 = *ppAStack_18;
      pAVar1->name = (Handle)0x0;
      pAVar1->flags = pAVar1->flags | vfTemporary;
      switch(pAVar1->type) {
      case tNested:
        iStack_28 = ValueCount(ppAStack_18);
        puStack_2c = (undefined4 *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
        while (iStack_28 = iStack_28 + -1, iStack_28 != -1) {
          ppAStack_18 = (APLValueHandle)*puStack_2c;
          AStack_20 = ObjDeepCopy(&ppAStack_18);
          (*ppAStack_18)->flags =
               (*ppAStack_18)->flags &
               (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
          if (AStack_20 != errNone) break;
          *puStack_2c = ppAStack_18;
          puStack_2c = puStack_2c + 1;
        }
        break;
      case tSymbolTable:
      case tFunction:
      case tWorkspace:
      case tValueStack:
      case tExecStack:
      case tPict:
        AStack_20 = errNotInThisVersion;
        break;
      default:
        AStack_20 = errNone;
      }
      _HUnlock((Handle)local_14);
    }
  }
  else {
    AStack_20 = errNone;
  }
  return AStack_20;
}


// ==== ObjCopyIntoVar @ 00100170  size 508  callers: AssignName,InterpStep,ObjCopyIntoVar

/* Copy the value *src into the variable dst; returns errNone, the copy in gTmpValue.
    dst 0: NewHandle(src size) (not checked for NULL), name 0, vfTemporary set, result/arg flags
   cleared; its sysId is
    read from the uninitialized new block. Otherwise SetHandleSize(dst, src size), not checked.
    Keeps dst's name, sysId and flags
   vfFnResult/vfFnLeftArg/vfFnRightArg/vfTemporary/vfHidden/vfLocked (saved in a
    bit-field byte around the BlockMove); everything else (type, rank, data, vfSystem,
   vfHasChildren, flags2) comes from
    src. A shallow copy: nested elements and other child handles are shared, and dst's old children
   are not freed. */

APLError __consulair ObjCopyIntoVar(APLValueHandle src,APLValueHandle dst)

{
  Size size;
  Handle ppcVar1;
  SysNameId SVar2;
  APLValue *d;
  byte savedBits;
  APLValueHandle srcArg;
  APLValueHandle dstVar;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  size = (*src)->size;
  srcArg = src;
  dstVar = dst;
  if (dst == (APLValueHandle)0x0) {
    dstVar = (APLValueHandle)_NewHandle(size);
    d = *dstVar;
    d->name = (Handle)0x0;
    d->flags = d->flags | vfTemporary;
    d->flags = d->flags &
               (vfTemporary|vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnRightArg|vfFnLeftArg);
    d->flags = d->flags &
               (vfTemporary|vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnLeftArg);
    d->flags = d->flags &
               (vfTemporary|vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg);
  }
  else {
    frameMarker = (undefined *)((int)register_SP + -4);
    _SetHandleSize((Handle)dst,size);
    d = *dstVar;
  }
  ppcVar1 = d->name;
  SVar2 = d->sysId;
  _SETBITS(&savedBits,0x101,(d->flags & vfFnResult) != vfNone);
  _SETBITS(&savedBits,0x201,(d->flags & vfFnLeftArg) != vfNone);
  _SETBITS(&savedBits,0x301,(d->flags & vfFnRightArg) != vfNone);
  _SETBITS(&savedBits,1,(d->flags & vfTemporary) != vfNone);
  _SETBITS(&savedBits,0x401,(d->flags & vfHidden) != vfNone);
  _SETBITS(&savedBits,0x501,(d->flags & vfLocked) != vfNone);
  _HLock((Handle)dstVar);
  _HLock((Handle)srcArg);
  _BlockMove(*srcArg,d,size);
  _HUnlock((Handle)srcArg);
  _HUnlock((Handle)dstVar);
  d->name = ppcVar1;
  d->sysId = SVar2;
  _SETBITS(&d->flags,0x501,(savedBits & 0x40) != 0);
  _SETBITS(&d->flags,0x701,(savedBits & 0x20) != 0);
  _SETBITS(&d->flags,0x601,(savedBits & 0x10) != 0);
  _SETBITS(&d->flags,1,(savedBits & 0x80) != 0);
  _SETBITS(&d->flags,0x301,(savedBits & 8) != 0);
  _SETBITS(&d->flags,0x201,(savedBits & 4) != 0);
  gTmpValue = dstVar;
  return errNone;
}


// ==== ObjToChar @ 0010036c  size 50  callers: 

/* Type 1 (tChar): no conversion; errNotInThisVersion unless *value is already tChar. Unreferenced.
    */

APLError __consulair ObjToChar(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tChar) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== ObjToInteger @ 0010039e  size 794  callers: AssignIndexed,CatenateAlongAxis,MonFactorial,MonRoll,ObjToInteger,PrimBranch,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicTake,PrimDyadicTranspose,PrimIndex,PrimMonadicIota,QuadIO_Set,QuadPICT_Set,QuadPP_Set,QuadPW_Set,QuadRL_Set,QuadUnnamed1D_Set,SysNL,SysSTOP,SysTRACE

/* *value -> tInt. tInt: unchanged. Otherwise a new temporary of the same shape: tByteBool / tBits /
    tPictureBits copied bit by bit; tFloat: |x| <= 2147483647 (constant at $102318), r = rint(x),
   accepted when
    trunc(x + (1 - quad-CT)) = r, then X2L(r). That accepts (n-0.5, n+CT) as n for n >= 0 (2.7 -> 3)
   and rejects every
    negative float, even -2.0 (truncation toward zero gives r+1): errDomain, new value freed. Other
   types errDomain.
    The original is not freed. */

APLError __consulair ObjToInteger(APLValueHandle *value)

{
  APLValue *pAVar1;
  APLType AVar2;
  APLValueHandle ppAVar3;
  APLError AVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  char cVar10;
  bool bVar11;
  char cVar12;
  undefined4 uStack_9e;
  undefined4 uStack_9a;
  undefined2 uStack_96;
  undefined4 uStack_84;
  undefined2 uStack_80;
  undefined4 uStack_7e;
  int iStack_7a;
  extended80 aeStack_76 [4];
  undefined4 uStack_4e;
  undefined4 uStack_4a;
  undefined2 uStack_46;
  extended80 rounded;
  extended80 tolerance;
  int *dstData;
  byte *srcData;
  uint i;
  uint count;
  APLError err;
  APLValue *srcPtr;
  APLValueHandle result;
  APLValueHandle src;
  APLValueHandle *valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)&aeStack_76[0xb].mantissa + 2);
  savedA5 = &A5;
  src = *value;
  if ((*src)->type == tInt) {
    AVar4 = errNone;
  }
  else {
    iStack_7a = 0x1003cc;
    valueArg = value;
    _HLock((Handle)src);
    pAVar1 = *src;
    iStack_7a = 0x1003dc;
    count = ValueCount(src);
    srcData = (byte *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
    iStack_7a = 0x100424;
    AVar4 = NewValue(&result,(char *)0x0,tInt,pAVar1->rank,count);
    if (AVar4 == errNone) {
      (*result)->flags = (*result)->flags | vfTemporary;
      for (i = 0; i < pAVar1->rank; i = i + 1) {
        (&(*result)[1].size)[i] = (&pAVar1[1].size)[i];
      }
      iStack_7a = 0x10048e;
      _HLock((Handle)result);
      peVar9 = aeStack_76;
      peVar8 = aeStack_76;
      dstData = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
      AVar2 = pAVar1->type;
      if (AVar2 == tFloat) {
        aeStack_76[0]._0_4_ = kOneX_10230E._0_4_;
        aeStack_76[0].mantissa._2_4_ = kOneX_10230E.mantissa._2_4_;
        aeStack_76[0].mantissa._6_2_ = kOneX_10230E.mantissa._6_2_;
        iStack_7a = gCurTask * 0x19a + 0x7ff272;
        uStack_7e = aeStack_76;
        uStack_80 = 2;
        uStack_84 = 0x1004f0;
        _Pack4();
        peVar9 = (extended80 *)&uStack_80;
        tolerance._0_4_ = aeStack_76[0]._0_4_;
        tolerance.mantissa._2_4_ = aeStack_76[0].mantissa._2_4_;
        tolerance.mantissa._6_2_ = aeStack_76[0].mantissa._6_2_;
        while (count != 0) {
          uStack_4e = *(undefined4 *)srcData;
          uStack_4a = *(undefined4 *)(srcData + 4);
          uStack_46 = *(undefined2 *)(srcData + 8);
          *(extended80 **)((int)peVar9 + -4) = &kMaxLongX;
          *(undefined4 **)((int)peVar9 + -8) = &uStack_4e;
          *(undefined2 *)((int)peVar9 + -10) = 10;
          cVar10 = '\0';
          bVar11 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)peVar9 + -0xe) = 0x100534;
          _Pack4();
          puVar6 = (undefined1 *)((int)peVar9 + -10);
          if (bVar11 || cVar12 != cVar10) {
            *(undefined4 *)((int)peVar9 + -0xe) = 0x100542;
            _NEGX(&kMaxLongX,aeStack_76);
            *(extended80 **)((int)peVar9 + -0xe) = aeStack_76;
            *(undefined4 **)((int)peVar9 + -0x12) = &uStack_4e;
            *(undefined2 *)((int)peVar9 + -0x14) = 10;
            bVar11 = false;
            *(undefined4 *)((int)peVar9 + -0x18) = 0x10054e;
            _Pack4();
            puVar6 = (undefined1 *)((int)peVar9 + -0x14);
            puVar7 = (undefined1 *)((int)peVar9 + -0x14);
            if (bVar11) goto LAB_00100550;
            bVar11 = false;
          }
          else {
LAB_00100550:
            bVar11 = true;
            puVar7 = puVar6;
          }
          peVar8 = (extended80 *)puVar7;
          if (bVar11) goto LAB_0010066a;
          *(extended80 **)(puVar7 + -4) = &rounded;
          uStack_84 = uStack_4e;
          uStack_80 = (undefined2)((uint)uStack_4a >> 0x10);
          uStack_7e._0_2_ = (undefined2)uStack_4a;
          uStack_7e._2_2_ = uStack_46;
          *(undefined4 *)(puVar7 + -0x12) = 0x100580;
          RintX(*(extended80 *)(puVar7 + -0xe),*(extended80 **)(puVar7 + -4));
          *(extended80 **)(puVar7 + -0x2c) = aeStack_76;
          uStack_9e = uStack_4e;
          uStack_9a = uStack_4a;
          uStack_96 = uStack_46;
          *(extended80 **)(puVar7 + -0x3a) = &tolerance;
          *(undefined4 **)(puVar7 + -0x3e) = &uStack_9e;
          *(undefined2 *)(puVar7 + -0x40) = 0;
          *(undefined4 *)(puVar7 + -0x44) = 0x1005ae;
          _Pack4();
          *(undefined4 *)(puVar7 + -0x44) = 0x1005c4;
          TruncX(*(extended80 *)(puVar7 + -0x40),*(extended80 **)(puVar7 + -0x36));
          *(extended80 **)(puVar7 + -0xe) = aeStack_76;
          *(extended80 **)(puVar7 + -0x12) = &rounded;
          *(undefined2 *)(puVar7 + -0x14) = 8;
          bVar11 = false;
          *(undefined4 *)(puVar7 + -0x18) = 0x1005d6;
          _Pack4();
          peVar8 = (extended80 *)(puVar7 + -0x14);
          if (!bVar11) goto LAB_0010066a;
          *(undefined4 *)(puVar7 + -0x18) = 0x1005ec;
          iVar5 = _X2L(&rounded);
          peVar9 = (extended80 *)(puVar7 + -0x14);
          *dstData = iVar5;
          srcData = srcData + 10;
          dstData = dstData + 1;
          count = count - 1;
        }
      }
      else if (AVar2 == tByteBool) {
        while( true ) {
          count = count - 1;
          if (count == 0xffffffff) break;
          *dstData = (int)(short)(char)*srcData;
          srcData = srcData + 1;
          dstData = dstData + 1;
        }
      }
      else {
        if ((AVar2 != tBits) && (AVar2 != tPictureBits)) {
LAB_0010066a:
          ppAVar3 = src;
          *(undefined4 *)((int)peVar8 + -4) = 0x100670;
          _HUnlock((Handle)ppAVar3);
          *(undefined4 *)((int)peVar8 + -4) = 0x100678;
          DisposeValue(result);
          return errDomain;
        }
        iStack_7a = 0x100634;
        SetWatchCursor();
        peVar9 = aeStack_76;
        i = 0;
        while( true ) {
          count = count - 1;
          if (count == 0xffffffff) break;
          iStack_7a = 0x10065a;
          iVar5 = GetBit((BitMap *)srcData,i);
          *dstData = iVar5;
          dstData = dstData + 1;
          i = i + 1;
        }
      }
      ppAVar3 = src;
      *(undefined4 *)((int)peVar9 + -4) = 0x1006a6;
      _HUnlock((Handle)ppAVar3);
      ppAVar3 = result;
      *(undefined4 *)((int)peVar9 + -4) = 0x1006ac;
      _HUnlock((Handle)ppAVar3);
      *valueArg = result;
    }
    else {
      iStack_7a = 0x100436;
      _HUnlock((Handle)src);
    }
  }
  return AVar4;
}


// ==== ObjToFloatInPlace @ 001006bc  size 148  callers: AssignIndexed,CatenateAlongAxis,ObjToFloatInPlace

/* *value -> tFloat. tFloat: unchanged. tInt: IntToFloatInPlace(*value); tByteBool:
   ByteBoolToFloatInPlace(*value)
    - both convert the caller's object itself, so a variable or a line constant passed in (catenate
   and AssignIndexed peek
    their operands) becomes float for good. tBits / tPictureBits: ObjToByteBool first (a new copy),
   then in place. Others
    errDomain. */

APLError __consulair ObjToFloatInPlace(APLValueHandle *value)

{
  APLType AVar1;
  APLError AVar2;
  APLError local_14;
  undefined *savedA5;
  undefined *frameMarker;
  
  AVar1 = (**value)->type;
  if (AVar1 == tInt) {
    local_14 = IntToFloatInPlace(*value);
  }
  else if (AVar1 == tFloat) {
    local_14 = errNone;
  }
  else {
    if (AVar1 != tByteBool) {
      if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
        return errDomain;
      }
      AVar2 = ObjToByteBool(value);
      if (AVar2 != errNone) {
        return AVar2;
      }
    }
    local_14 = ByteBoolToFloatInPlace(*value);
  }
  return local_14;
}


// ==== ObjToByteBool @ 00100754  size 856  callers: AssignIndexed,CatenateAlongAxis,ObjToByteBool,ObjToFloatInPlace,PrimCompress,PrimDyadicRotate,PrimExpand,PrimIndex,PrimMonadicTranspose,PrimReshape,PrimReverse,PrimReverseFirst

/* *value -> tByteBool (one byte per element). tByteBool: unchanged. Otherwise a new temporary of
   the same shape:
    tInt: 0 or 1 (else errDomain, new value freed); tFloat: r = rint(x) must be in 0..1 and trunc(x
   + (1 - quad-CT)) = r,
    which accepts (0.5, 1+CT) as 1 and (-0.5, CT) as 0 (so 0.7 and -0.3 pass); tBits / tPictureBits:
   GetBit each.
    tNested: errNotInThisVersion, other types errDomain - but *value is still replaced by the new
   value. The original
    is not freed. ObjToPackedBool uses the same float test. */

APLError __consulair ObjToByteBool(APLValueHandle *value)

{
  APLValue *pAVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined2 uVar4;
  APLType AVar5;
  APLValueHandle ppAVar6;
  int iVar7;
  extended80 *peVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  char cVar12;
  char cVar13;
  bool bVar14;
  undefined4 uStack_9e;
  undefined4 uStack_9a;
  undefined2 uStack_96;
  undefined4 uStack_84;
  undefined2 uStack_80;
  undefined4 uStack_7e;
  int iStack_7a;
  extended80 oneMinusCT;
  extended80 r;
  extended80 tolerance;
  byte *dst;
  void *srcData;
  uint i_or_elem;
  uint count;
  APLError err;
  APLValue *s;
  APLValueHandle bools;
  APLValueHandle src;
  APLValueHandle *valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  src = *value;
  if ((*src)->type == tByteBool) {
    err = errNone;
  }
  else {
    iStack_7a = 0x100782;
    valueArg = value;
    _HLock((Handle)src);
    pAVar1 = *src;
    iStack_7a = 0x100792;
    count = ValueCount(src);
    srcData = (void *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
    iStack_7a = 0x1007da;
    err = NewValue(&bools,(char *)0x0,tByteBool,pAVar1->rank,count);
    if (err == errNone) {
      (*bools)->flags = (*bools)->flags | vfTemporary;
      for (i_or_elem = 0; i_or_elem < pAVar1->rank; i_or_elem = i_or_elem + 1) {
        (&(*bools)[1].size)[i_or_elem] = (&pAVar1[1].size)[i_or_elem];
      }
      iStack_7a = 0x100844;
      _HLock((Handle)bools);
      peVar8 = &oneMinusCT;
      dst = (byte *)((int)&(*bools)[1].size + (uint)(byte)((*bools)->rank << 2));
      AVar5 = pAVar1->type;
      if (AVar5 == tInt) {
        while (count = count - 1, count != 0xffffffff) {
          if ((*(int *)srcData != 0) && (*(int *)srcData != 1)) {
            iStack_7a = 0x1008e2;
            _HUnlock((Handle)src);
            iStack_7a = 0x1008ea;
            DisposeValue(bools);
            return errDomain;
          }
          i_or_elem._3_1_ = (byte)*(undefined4 *)srcData;
          *dst = (byte)i_or_elem;
          srcData = (void *)((int)srcData + 4);
          dst = dst + 1;
        }
      }
      else if (AVar5 == tFloat) {
        oneMinusCT._0_4_ = kOneX_10230E._0_4_;
        oneMinusCT.mantissa._2_4_ = kOneX_10230E.mantissa._2_4_;
        oneMinusCT.mantissa._6_2_ = kOneX_10230E.mantissa._6_2_;
        iStack_7a = gCurTask * 0x19a + 0x7ff272;
        uStack_7e = &oneMinusCT;
        uStack_80 = 2;
        uStack_84 = 0x10093a;
        _Pack4();
        peVar8 = (extended80 *)&uStack_80;
        tolerance._0_4_ = oneMinusCT._0_4_;
        tolerance.mantissa._2_4_ = oneMinusCT.mantissa._2_4_;
        tolerance.mantissa._6_2_ = oneMinusCT.mantissa._6_2_;
        while (count = count - 1, count != 0xffffffff) {
          uVar2 = *(undefined4 *)srcData;
          uVar3 = *(undefined4 *)((int)srcData + 4);
          uVar4 = *(undefined2 *)((int)srcData + 8);
          *(extended80 **)((int)peVar8 + -4) = &r;
          uStack_84 = uVar2;
          uStack_80 = (undefined2)((uint)uVar3 >> 0x10);
          uStack_7e._0_2_ = (undefined2)uVar3;
          *(undefined4 *)((int)peVar8 + -0x12) = 0x10098e;
          uStack_7e._2_2_ = uVar4;
          RintX(*(extended80 *)((int)peVar8 + -0xe),*(extended80 **)((int)peVar8 + -4));
          *(extended80 **)((int)peVar8 + -4) = &kZeroX_102322;
          *(extended80 **)((int)peVar8 + -8) = &r;
          *(undefined2 *)((int)peVar8 + -10) = 10;
          bVar14 = false;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1009a0;
          _Pack4();
          puVar9 = (undefined1 *)((int)peVar8 + -10);
          if (bVar14) {
LAB_001009b2:
            bVar14 = true;
            puVar10 = puVar9;
          }
          else {
            *(extended80 **)((int)peVar8 + -0xe) = &kOneX_10230E;
            *(extended80 **)((int)peVar8 + -0x12) = &r;
            *(undefined2 *)((int)peVar8 + -0x14) = 10;
            cVar12 = '\0';
            bVar14 = false;
            cVar13 = '\0';
            *(undefined4 *)((int)peVar8 + -0x18) = 0x1009b0;
            _Pack4();
            puVar9 = (undefined1 *)((int)peVar8 + -0x14);
            puVar10 = (undefined1 *)((int)peVar8 + -0x14);
            if (!bVar14 && cVar13 == cVar12) goto LAB_001009b2;
            bVar14 = false;
          }
          puVar11 = puVar10;
          if (bVar14) {
LAB_00100a12:
            bVar14 = true;
            peVar8 = (extended80 *)puVar11;
          }
          else {
            *(extended80 **)(puVar10 + -0x2c) = &oneMinusCT;
            *(extended80 **)(puVar10 + -0x3a) = &tolerance;
            *(undefined4 **)(puVar10 + -0x3e) = &uStack_9e;
            *(undefined2 *)(puVar10 + -0x40) = 0;
            *(undefined4 *)(puVar10 + -0x44) = 0x1009e8;
            uStack_9e = uVar2;
            uStack_9a = uVar3;
            uStack_96 = uVar4;
            _Pack4();
            *(undefined4 *)(puVar10 + -0x44) = 0x1009fe;
            TruncX(*(extended80 *)(puVar10 + -0x40),*(extended80 **)(puVar10 + -0x36));
            *(extended80 **)(puVar10 + -0xe) = &oneMinusCT;
            *(extended80 **)(puVar10 + -0x12) = &r;
            *(undefined2 *)(puVar10 + -0x14) = 8;
            bVar14 = false;
            *(undefined4 *)(puVar10 + -0x18) = 0x100a10;
            _Pack4();
            puVar11 = puVar10 + -0x14;
            peVar8 = (extended80 *)(puVar10 + -0x14);
            if (!bVar14) goto LAB_00100a12;
            bVar14 = false;
          }
          if (bVar14) {
            *(undefined4 *)((int)peVar8 + -4) = 0x100a26;
            _HUnlock((Handle)src);
            *(undefined4 *)((int)peVar8 + -4) = 0x100a2e;
            DisposeValue(bools);
            return errDomain;
          }
          *(undefined4 *)((int)peVar8 + -4) = 0x100a42;
          iVar7 = _X2C(&r);
          *dst = (byte)iVar7;
          srcData = (void *)((int)srcData + 10);
          dst = dst + 1;
        }
      }
      else if (AVar5 == tNested) {
        err = errNotInThisVersion;
        peVar8 = &oneMinusCT;
        uStack_7e = (extended80 *)CONCAT22(uStack_7e._0_2_,uStack_7e._2_2_);
      }
      else if ((AVar5 == tBits) || (AVar5 == tPictureBits)) {
        iStack_7a = 0x10087c;
        SetWatchCursor();
        peVar8 = &oneMinusCT;
        i_or_elem = 0;
        while( true ) {
          count = count - 1;
          if (count == 0xffffffff) break;
          iStack_7a = 0x1008a2;
          iVar7 = GetBit(srcData,i_or_elem);
          *dst = (byte)iVar7;
          dst = dst + 1;
          i_or_elem = i_or_elem + 1;
        }
      }
      else {
        err = errDomain;
        peVar8 = &oneMinusCT;
        uStack_7e = (extended80 *)CONCAT22(uStack_7e._0_2_,uStack_7e._2_2_);
      }
      ppAVar6 = src;
      *(undefined4 *)((int)peVar8 + -4) = 0x100a9a;
      _HUnlock((Handle)ppAVar6);
      ppAVar6 = bools;
      *(undefined4 *)((int)peVar8 + -4) = 0x100aa0;
      _HUnlock((Handle)ppAVar6);
      *valueArg = bools;
    }
    else {
      iStack_7a = 0x1007ec;
      _HUnlock((Handle)src);
    }
  }
  return err;
}


// ==== TokenizeLine @ 00100ab0  size 1984  callers: CompileFunctionText,InterpStep,LoadWorkspaceFile,PrimExecute,ReportAPLError,TokenizeLine

/* Type 5 (tTokens): tokenize a char vector (rank <= 1) into *line; tTokens passes, other types
   errDomain. Optional leading label 'NAME:' kept as is. Blanks dropped; names -> &name&; numbers
   and strings -> [@]%handle% (@ pads to an even handle offset); comments -> (lamp)text(lamp); other
   symbol chars kept. Bytes go through gKeyMap. Errors: errLabel, errSyntax (unterminated string;
   parens+brackets sum != 0), errIllegalChar. */

APLError __consulair TokenizeLine(APLValueHandle *line)

{
  APLValueHandle h;
  APLValue *pAVar1;
  CharClass CVar2;
  byte bVar3;
  bool bVar4;
  byte *p0;
  byte *pbVar5;
  byte *pbVar6;
  uint handleBytes;
  APLValueHandle constant;
  int brackets;
  int parens;
  int n;
  uint cls;
  TokenByte ch;
  uchar *end;
  uchar *litStart;
  APLError err;
  APLValueHandle tokens;
  APLValueHandle *lineArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  brackets = 0;
  parens = 0;
  h = *line;
  if ((*h)->type != tChar) {
    if ((*h)->type == tTokens) {
      return errNone;
    }
    return errDomain;
  }
  if (1 < (*h)->rank) {
    return errRank;
  }
  lineArg = line;
  err = NewValue(&tokens,(char *)0x0,tTokens,1,0);
  if (err != errNone) {
    return err;
  }
  _HLock((Handle)h);
  p0 = (byte *)((int)&(*h)[1].size + (uint)(byte)((*h)->rank << 2));
  if (err != errIndex) {
    if (err != errNone) goto LAB_00101252;
    end = (uchar *)((int)&(*h)->size + (*h)->size);
    n = 0;
    while ((p0 < end && (ch = gKeyMap[*p0], ch != tokComment))) {
      CVar2 = gCharClass[ch];
      cls = (uint)CVar2;
      if ((CVar2 & ccBlank) == ccNone) {
        if (ch == tokLabel) {
          if (n != 0) {
            AppendData(tokens,&ch,1);
            p0 = p0 + 1;
            goto LAB_00100cc0;
          }
          err = errLabel;
          goto LAB_00101252;
        }
        if (n == 0) {
          if ((CVar2 & ccNameStart) == ccNone) goto LAB_00100cc0;
        }
        else if ((CVar2 & ccNameChar) == ccNone) break;
        AppendData(tokens,&ch,1);
        n = n + 1;
        p0 = p0 + 1;
      }
      else {
        p0 = p0 + 1;
      }
    }
    pAVar1 = *h;
    bVar3 = (*h)->rank;
    err = SetValueCount(tokens,0);
    (*tokens)[1].size = 0;
    p0 = (byte *)((int)&pAVar1[1].size + (uint)(byte)(bVar3 << 2));
LAB_00100cc0:
    if (p0 < end) {
      ch = gKeyMap[*p0];
      if (ch == tokLParen) {
        parens = parens + 1;
      }
      else if (ch == tokRParen) {
        parens = parens + -1;
      }
      else {
        if (ch == tokLabel) {
          err = errLabel;
          goto LAB_00101252;
        }
        if (ch == tokLBracket) {
          brackets = brackets + 1;
        }
        else if (ch == tokRBracket) {
          brackets = brackets + -1;
        }
      }
      CVar2 = gCharClass[ch];
      cls = (uint)CVar2;
      if ((CVar2 & ccBlank) == ccNone) {
        if ((CVar2 & (ccBracket|ccLeftOperand|ccScalar|ccDyadic|ccMonadic)) == ccNone) {
          if ((CVar2 & ccNameStart) == ccNone) {
            if (ch == 0x2e) {
              if (((gCharClass[p0[1]] & ccNumberChar) == ccNone) || (end <= p0 + 1)) {
                bVar4 = true;
              }
              else {
                bVar4 = false;
              }
              if (bVar4) goto LAB_00100d80;
LAB_00100ea4:
              if (((*tokens)->size & 1U) == 0) {
                AppendData(tokens,"@",1);
              }
              AppendData(tokens,"%",1);
              n = 1;
              pbVar5 = p0;
              while( true ) {
                pbVar5 = pbVar5 + 1;
                ch = gKeyMap[*pbVar5];
                if (((gCharClass[*pbVar5] & ccNumberChar) == ccNone) || (end <= pbVar5)) {
                  bVar4 = true;
                }
                else {
                  bVar4 = false;
                }
                if (bVar4) break;
                n = n + 1;
              }
              litStart = p0;
              err = ParseNumericLiteral(p0,n);
              if (err != errNone) goto LAB_00101252;
              err = PopValue(&constant);
              AppendData(tokens,&constant,4);
              (*constant)->flags =
                   (*constant)->flags &
                   (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
              AppendData(tokens,"%",1);
              p0 = pbVar5;
            }
            else {
              if ((CVar2 & ccNumberStart) != ccNone) goto LAB_00100ea4;
              if (ch == tokQuote) {
                if (((*tokens)->size & 1U) == 0) {
                  AppendData(tokens,"@",1);
                }
                n = 0;
                pbVar5 = p0;
                while( true ) {
                  while( true ) {
                    pbVar6 = pbVar5 + 1;
                    if (end <= pbVar6) {
                      err = errSyntax;
                      litStart = p0;
                      goto LAB_00101252;
                    }
                    ch = gKeyMap[*pbVar6];
                    if (ch == tokQuote) break;
                    n = n + 1;
                    pbVar5 = pbVar6;
                  }
                  pbVar5 = pbVar5 + 2;
                  ch = gKeyMap[*pbVar5];
                  if (ch != tokQuote) break;
                  n = n + 1;
                }
                litStart = p0;
                err = NewValue(&constant,(char *)0x0,tChar,n != 1,n);
                if (err != errNone) goto LAB_00101252;
                if (n != 1) {
                  (*constant)[1].size = n;
                }
                (*constant)->flags =
                     (*constant)->flags &
                     (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
                _HLock((Handle)constant);
                _BlockMove(litStart + 1,
                           (void *)((int)&(*constant)[1].size + (uint)(byte)((*constant)->rank << 2)
                                   ),n);
                _HUnlock((Handle)constant);
                handleBytes = (uint)constant & 0x7fffff;
                AppendData(tokens,"%",1);
                AppendData(tokens,&handleBytes,4);
                AppendData(tokens,"%",1);
                p0 = pbVar5;
              }
              else {
                if (ch != tokComment) {
                  err = errIllegalChar;
                  goto LAB_00101252;
                }
                AppendData(tokens,tokCommentMark,1);
                while( true ) {
                  pbVar5 = p0 + 1;
                  ch = gKeyMap[*pbVar5];
                  if ((pbVar5 < end) && (ch != tokComment)) {
                    bVar4 = false;
                  }
                  else {
                    bVar4 = true;
                  }
                  if (bVar4) break;
                  AppendData(tokens,&ch,1);
                  p0 = pbVar5;
                }
                AppendData(tokens,tokCommentMark,1);
                p0 = p0 + 2;
              }
            }
          }
          else {
            AppendData(tokens,"&",1);
            do {
              AppendData(tokens,&ch,1);
              p0 = p0 + 1;
              ch = gKeyMap[*p0];
              if (((gCharClass[*p0] & ccNameChar) == ccNone) || (end <= p0)) {
                bVar4 = true;
              }
              else {
                bVar4 = false;
              }
            } while (!bVar4);
            AppendData(tokens,"&",1);
          }
        }
        else {
LAB_00100d80:
          AppendData(tokens,&ch,1);
          p0 = p0 + 1;
        }
      }
      else {
        p0 = p0 + 1;
      }
      goto LAB_00100cc0;
    }
  }
  _HUnlock((Handle)h);
  if (brackets + parens == 0) {
    *lineArg = tokens;
    return errNone;
  }
  err = errSyntax;
LAB_00101252:
  _HUnlock((Handle)h);
  DisposeValue(tokens);
  return err;
}


// ==== ParseNumericLiteral @ 00101278  size 758  callers: TokenizeLine

/* number vector literal → int/float/bool, push [high; B_objects] */

APLError __consulair ParseNumericLiteral(byte *p0,int n1)

{
  APLError AVar1;
  APLType type;
  byte *pbVar2;
  bool bVar3;
  char local_88;
  char local_86;
  Decimal DStack_80;
  byte *pbStack_66;
  undefined4 *puStack_62;
  byte *pbStack_5e;
  byte local_5a;
  byte abStack_58 [30];
  extended80 eStack_3a;
  undefined4 uStack_30;
  int local_2c;
  uint local_28;
  int local_24;
  APLError local_20;
  APLValueHandle ppAStack_1c;
  APLValueHandle local_18;
  byte *local_14;
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = abStack_58 + 0x54;
  savedA5 = &A5;
  local_86 = '\0';
  local_88 = -1;
  local_28 = 0;
  for (local_24 = 0; local_24 < n1; local_24 = local_24 + 1) {
    local_5a = p0[local_24];
    bVar3 = local_5a == 0x2e || local_5a == 0x65;
    if (local_5a != 0x2e && local_5a != 0x65) {
      bVar3 = local_5a == 0x45;
    }
    if (bVar3) {
      local_86 = -1;
    }
    if (local_88 == '\0') {
      if ((gCharClass[local_5a] & ccBlank) != ccNone) {
        local_88 = -1;
      }
      local_2c = local_2c + 1;
      if (8 < local_2c) {
        local_86 = -1;
      }
    }
    else if ((gCharClass[local_5a] & ccBlank) == ccNone) {
      local_28 = local_28 + 1;
      local_88 = '\0';
      local_2c = 0;
    }
  }
  if (local_86 == '\0') {
    type = tInt;
  }
  else {
    type = tFloat;
  }
  local_14 = p0;
  local_10 = n1;
  local_20 = NewValue(&local_18,(char *)0x0,type,1 < (int)local_28,local_28);
  if (1 < (int)local_28) {
    (*local_18)[1].size = local_28;
  }
  _HLock((Handle)local_18);
  ElementPtr(*local_18,&puStack_62,0);
  pbStack_5e = local_14;
  pbStack_66 = local_14 + local_10;
  while (local_28 = local_28 - 1, local_28 != 0xffffffff) {
    while ((gCharClass[*pbStack_5e] & ccBlank) != ccNone) {
      pbStack_5e = pbStack_5e + 1;
    }
    local_2c = 0;
    while ((((gCharClass[*pbStack_5e] & ccNumberChar) != ccNone && (pbStack_5e < pbStack_66)) &&
           ((gCharClass[*pbStack_5e] & ccBlank) == ccNone))) {
      local_5a = *pbStack_5e;
      if (local_5a == 0xaa) {
        local_5a = 0x2d;
      }
      pbVar2 = abStack_58 + local_2c;
      local_2c = local_2c + 1;
      *pbVar2 = local_5a;
      pbStack_5e = pbStack_5e + 1;
    }
    abStack_58[local_2c] = 0;
    if (local_86 == '\0') {
      CtoPStr((char *)abStack_58);
      StringToNum();
      *puStack_62 = uStack_30;
      puStack_62 = puStack_62 + 1;
    }
    else {
      str2dec();
      Dec2X(&DStack_80,&eStack_3a);
      *puStack_62 = eStack_3a._0_4_;
      puStack_62[1] = eStack_3a.mantissa._2_4_;
      *(undefined2 *)(puStack_62 + 2) = eStack_3a.mantissa._6_2_;
      puStack_62 = (undefined4 *)((int)puStack_62 + 10);
    }
  }
  _HUnlock((Handle)local_18);
  ppAStack_1c = local_18;
  if ((local_86 == '\0') && (local_20 = ObjToPackedBool(&local_18), local_20 == errNone)) {
    DisposeValue(ppAStack_1c);
  }
  AVar1 = PushValue(local_18);
  return AVar1;
}


// ==== ObjToNested @ 0010156e  size 50  callers: 

/* Type 6 (tNested): no conversion; errNotInThisVersion unless already tNested. Unreferenced. */

APLError __consulair ObjToNested(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tNested) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== ObjToSymbolTable @ 001015a0  size 50  callers: 

/* Type 7 (tSymbolTable): identity only, else errNotInThisVersion. Unreferenced. */

APLError __consulair ObjToSymbolTable(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tSymbolTable) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== ObjToFunction @ 001015d2  size 50  callers: 

/* Type 8 (tFunction): identity only, else errNotInThisVersion. Unreferenced. */

APLError __consulair ObjToFunction(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tFunction) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== ObjToWorkspace @ 00101604  size 50  callers: 

/* Type 9 (tWorkspace): identity only, else errNotInThisVersion. Unreferenced. */

APLError __consulair ObjToWorkspace(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tWorkspace) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== ObjToValueStack @ 00101636  size 50  callers: 

/* Type 10 (tValueStack): identity only, else errNotInThisVersion. Unreferenced. */

APLError __consulair ObjToValueStack(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tValueStack) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== ObjToExecStack @ 00101668  size 50  callers: 

/* Type 11 (tExecStack): identity only, else errNotInThisVersion. Unreferenced. */

APLError __consulair ObjToExecStack(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tExecStack) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== ObjToPict @ 0010169a  size 50  callers: 

/* Type 12 (tPict): identity only, else errNotInThisVersion. Unreferenced. */

APLError __consulair ObjToPict(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type == tPict) {
    AVar1 = errNone;
  }
  else {
    AVar1 = errNotInThisVersion;
  }
  return AVar1;
}


// ==== IsValidAPLName @ 001016cc  size 126  callers: CmdEditObject,IsValidAPLName

/* Name syntax test: returns -1 (true) when name[0] has ccNameStart and every following byte has
   ccNameChar; 0 otherwise, also for len <= 0. A lone quad/quote-quad passes; a quad inside a name
   does not. */

int __consulair IsValidAPLName(uchar *name,int len)

{
  CharClass CVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (0 < len) {
    CVar1 = gCharClass[*name] & ccNameStart;
    while (CVar1 != ccNone) {
      len = len + -1;
      if (len == 0) {
        return -1;
      }
      name = name + 1;
      CVar1 = gCharClass[*name] & ccNameChar;
    }
  }
  return 0;
}


// ==== ByteBoolToIntInPlace @ 0010174a  size 224  callers: AssignIndexed,ByteBoolToIntInPlace

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; B_objects] */

APLError __consulair ByteBoolToIntInPlace(Handle h0)

{
  int *piVar1;
  int iVar2;
  OSErr OVar3;
  Size SVar4;
  APLError AVar5;
  int *local_20;
  char *local_1c;
  int local_14;
  undefined *savedA5;
  undefined *frameMarker;
  
  local_14 = ValueCount((APLValueHandle)h0);
  SVar4 = _GetHandleSize(h0);
  iVar2 = local_14 * 3 + SVar4;
  _SetHandleSize(h0,iVar2);
  OVar3 = ResErr;
  if (OVar3 == noErr) {
    _HLock(h0);
    piVar1 = (int *)*h0;
    *piVar1 = iVar2;
    *(undefined1 *)(piVar1 + 3) = 2;
    iVar2 = (byte)(*(char *)((int)piVar1 + 0xd) << 2) + 0x10;
    local_20 = (int *)((int)piVar1 + (local_14 + -1) * 4 + iVar2);
    local_1c = (char *)((int)piVar1 + local_14 + -1 + iVar2);
    while (local_14 = local_14 + -1, local_14 != -1) {
      *local_20 = (int)(short)*local_1c;
      local_20 = local_20 + -1;
      local_1c = local_1c + -1;
    }
    _HUnlock(h0);
    AVar5 = errNone;
  }
  else {
    AVar5 = errWSFull;
  }
  return AVar5;
}


// ==== ByteBoolToFloatInPlace @ 0010182a  size 240  callers: AssignIndexed,ByteBoolToFloatInPlace,ObjToFloatInPlace

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* Convert value's byte booleans to 10-byte extended in place: SetHandleSize(GetHandleSize + count *
   growth) (from the
    handle size, so slack from SetValueCount/AppendData is kept and counted in the size field;
   failure tested with ResErr),
    type = tFloat, then C2X from the last element backwards (no overlap). Shape unchanged. */

APLError __consulair ByteBoolToFloatInPlace(APLValueHandle value)

{
  APLValue *pAVar1;
  OSErr OVar2;
  uint uVar3;
  Size SVar4;
  APLError AVar5;
  int iVar6;
  extended80 *peStack_20;
  char *pcStack_1c;
  int local_14;
  undefined *savedA5;
  undefined *frameMarker;
  
  local_14 = ValueCount(value);
  SVar4 = _GetHandleSize((Handle)value);
  iVar6 = LMULS(10,local_14);
  iVar6 = (iVar6 - local_14) + SVar4;
  _SetHandleSize((Handle)value,iVar6);
  OVar2 = ResErr;
  if (OVar2 == noErr) {
    _HLock((Handle)value);
    pAVar1 = *value;
    pAVar1->size = iVar6;
    pAVar1->type = tFloat;
    uVar3 = (uint)(byte)(pAVar1->rank << 2);
    iVar6 = LMULS(local_14 + -1,10);
    peStack_20 = (extended80 *)((int)&pAVar1[1].size + iVar6 + uVar3);
    pcStack_1c = (char *)((int)&pAVar1->sysId + local_14 + uVar3 + 1);
    while (local_14 = local_14 + -1, local_14 != -1) {
      _C2X(*pcStack_1c,peStack_20);
      peStack_20 = peStack_20 + -1;
      pcStack_1c = pcStack_1c + -1;
    }
    _HUnlock((Handle)value);
    AVar5 = errNone;
  }
  else {
    AVar5 = errWSFull;
  }
  return AVar5;
}


// ==== IntToFloatInPlace @ 0010191a  size 246  callers: AssignIndexed,IntToFloatInPlace,ObjToFloatInPlace

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* Convert value's 4-byte ints to 10-byte extended in place: SetHandleSize(GetHandleSize + count *
   growth) (from the
    handle size, so slack from SetValueCount/AppendData is kept and counted in the size field;
   failure tested with ResErr),
    type = tFloat, then L2X from the last element backwards (no overlap). Shape unchanged. */

APLError __consulair IntToFloatInPlace(APLValueHandle value)

{
  APLValue *pAVar1;
  OSErr OVar2;
  uint uVar3;
  Size SVar4;
  APLError AVar5;
  int iVar6;
  extended80 *peStack_20;
  Handle *pppcStack_1c;
  int local_14;
  undefined *savedA5;
  undefined *frameMarker;
  
  local_14 = ValueCount(value);
  SVar4 = _GetHandleSize((Handle)value);
  iVar6 = LMULS(10,local_14);
  iVar6 = iVar6 + local_14 * -4 + SVar4;
  _SetHandleSize((Handle)value,iVar6);
  OVar2 = ResErr;
  if (OVar2 == noErr) {
    _HLock((Handle)value);
    pAVar1 = *value;
    pAVar1->size = iVar6;
    pAVar1->type = tFloat;
    uVar3 = (uint)(byte)(pAVar1->rank << 2);
    iVar6 = LMULS(local_14 + -1,10);
    peStack_20 = (extended80 *)((int)&pAVar1[1].size + iVar6 + uVar3);
    pppcStack_1c = (Handle *)(&pAVar1->type + local_14 * 4 + uVar3);
    while (local_14 = local_14 + -1, local_14 != -1) {
      _L2X((int)*pppcStack_1c,peStack_20);
      peStack_20 = peStack_20 + -1;
      pppcStack_1c = pppcStack_1c + -1;
    }
    _HUnlock((Handle)value);
    AVar5 = errNone;
  }
  else {
    AVar5 = errWSFull;
  }
  return AVar5;
}


// ==== TextToCharMatrix @ 00101a10  size 534  callers: PrimMonadicFormat,QuadPORTS_Get,SysCR,SysNL,TextToCharMatrix

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* split at CR, pad into a matrix [high; B_objects] */

APLError __consulair TextToCharMatrix(APLValueHandle aPLValue0)

{
  APLValue *pAVar1;
  OSErr OVar2;
  int iVar3;
  APLError AVar4;
  Size SVar5;
  int iVar6;
  char *pcVar7;
  char *pcStack_2c;
  char *pcStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  undefined *savedA5;
  undefined *frameMarker;
  
  _HLock((Handle)aPLValue0);
  iVar3 = ValueCount(aPLValue0);
  iStack_18 = 1;
  iStack_20 = 0;
  iStack_1c = 0;
  pcStack_28 = (char *)((int)&(*aPLValue0)[1].size + (uint)(byte)((*aPLValue0)->rank << 2));
  for (iStack_24 = 0; iStack_24 < iVar3; iStack_24 = iStack_24 + 1) {
    if (*pcStack_28 == '\r') {
      if (iStack_20 < iStack_1c) {
        iStack_20 = iStack_1c;
      }
      iStack_1c = 0;
      iStack_18 = iStack_18 + 1;
    }
    else {
      iStack_1c = iStack_1c + 1;
    }
    pcStack_28 = pcStack_28 + 1;
  }
  if (iStack_20 < iStack_1c) {
    iStack_20 = iStack_1c;
  }
  if (iVar3 == 0) {
    iStack_18 = 0;
  }
  _HUnlock((Handle)aPLValue0);
  iVar6 = LMULS(iStack_18,iStack_20);
  _SetHandleSize((Handle)aPLValue0,iVar6 + 0x18);
  OVar2 = ResErr;
  if (OVar2 == noErr) {
    SVar5 = _GetHandleSize((Handle)aPLValue0);
    (*aPLValue0)->size = SVar5;
    _HLock((Handle)aPLValue0);
    pcVar7 = (char *)((int)&(*aPLValue0)[1].size + (uint)(byte)((*aPLValue0)->rank << 2));
    iVar6 = LMULS(iStack_20,iStack_18);
    pcStack_2c = pcVar7 + iVar6 + 4;
    pcStack_28 = pcVar7 + iVar3 + -1;
    for (iStack_24 = iStack_18; iStack_24 != 0; iStack_24 = iStack_24 + -1) {
      iStack_1c = 0;
      for (; (*pcStack_28 != '\r' && (pcVar7 <= pcStack_28)); pcStack_28 = pcStack_28 + -1) {
        iStack_1c = iStack_1c + 1;
      }
      _BlockMove(pcStack_28 + 1,pcStack_2c + -iStack_20,iStack_1c);
      pcStack_2c = pcStack_2c + -iStack_20 + iStack_1c;
      iStack_1c = iStack_20 - iStack_1c;
      while (iStack_1c = iStack_1c + -1, iStack_1c != -1) {
        *pcStack_2c = ' ';
        pcStack_2c = pcStack_2c + 1;
      }
      pcStack_2c = pcStack_2c + -iStack_20;
      pcStack_28 = pcStack_28 + -1;
    }
    (*aPLValue0)->rank = 2;
    (*aPLValue0)[1].size = iStack_18;
    pAVar1 = *aPLValue0;
    pAVar1[1].flags = iStack_20._0_1_;
    pAVar1[1].flags2 = iStack_20._1_1_;
    pAVar1[1].reserved = iStack_20._2_2_;
    _HUnlock((Handle)aPLValue0);
    AVar4 = errNone;
  }
  else {
    AVar4 = errWSFull;
  }
  return AVar4;
}


// ==== ObjToPictureBitmap @ 00101c26  size 74  callers: ObjToPictureBitmap,PrimCompress,PrimDyadicRotate,PrimIndex,PrimMonadicTranspose,PrimRavel,PrimReshape,PrimReverse,PrimReverseFirst,PrimToPicture

/* Type 14 (tPictureBits): ObjToPackedBool, then relabel the type as 14. *value is in/out: replaced
   by a new temporary copy when a conversion is needed; the original is not freed. */

APLError __consulair ObjToPictureBitmap(APLValueHandle *value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((**value)->type != tPictureBits) {
    AVar1 = ObjToPackedBool(value);
    if (AVar1 != errNone) {
      return AVar1;
    }
    (**value)->type = tPictureBits;
  }
  return errNone;
}


// ==== ObjToPackedBool @ 00101c70  size 1044  callers: AssignIndexed,CatenateAlongAxis,MonConjugateIdentity,ObjToPackedBool,ObjToPictureBitmap,ParseNumericLiteral,PrimCompress,PrimDyadicRotate,PrimIndex,PrimMonadicNot,PrimMonadicTranspose,PrimReshape,PrimReverse,PrimReverseFirst,QuadCLIPBOARD_Set,ScalarDyadic

/* *value -> tBits (packed bits in an embedded BitMap). tBits: unchanged. tPictureBits: relabelled
   tBits IN PLACE
    (no copy). Otherwise a new temporary tBits of the same shape (gScalarExtent = last dimension, 1
   for a scalar) and:
    tInt: each element 0 or 1 (else errDomain, new value freed); tFloat: the ObjToByteBool test
   (rint in 0..1 and
    trunc(x + 1 - quad-CT) = rint: accepts (0.5, 1+CT) as 1 and (-0.5, CT) as 0);
    tByteBool: copied; tPict: OpenPort on a local GrafPort, SetPortBits(the BitMap, baseAddr set),
   DrawPicture into it
    (bits not erased first), ClosePort - the previous port is never restored. Other types:
   errDomain, but *value is
    still replaced by the empty new value. The original is not freed. */

APLError __consulair ObjToPackedBool(APLValueHandle *value)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined2 uVar3;
  APLType AVar4;
  uint bits_00;
  APLValueHandle ppAVar5;
  uint extraout_D1;
  uint extraout_D1_00;
  uint extraout_D1_01;
  uint uVar6;
  int extraout_D2;
  int extraout_D2_00;
  int extraout_D2_01;
  int on;
  extended80 *peVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  char cVar11;
  char cVar12;
  bool bVar13;
  undefined4 uStackY_10e;
  undefined4 uStackY_10a;
  undefined2 uStackY_106;
  undefined2 uStackY_f4;
  undefined2 uStackY_f2;
  uint16_t uStackY_f0;
  extended80 aeStack_e6 [4];
  GrafPort port;
  extended80 x;
  extended80 eStack_3e;
  BitMap *bitmap;
  void *srcData;
  uint bitIndex;
  uint i_or_elem;
  uint count;
  APLError err;
  APLValue *s;
  APLValueHandle bits;
  APLValueHandle src;
  APLValueHandle *valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  src = *value;
  s = *src;
  if (s->type == tBits) {
    err = errNone;
  }
  else if (s->type == tPictureBits) {
    s->type = tBits;
    err = errNone;
  }
  else {
    valueArg = value;
    _HLock((Handle)src);
    count = ValueCount(src);
    srcData = (void *)((int)&s[1].size + (uint)(byte)(s->rank << 2));
    if (s->rank == 0) {
      gScalarExtent = 1;
    }
    else {
      gScalarExtent = (&s[1].size)[(byte)(s->rank - 1)];
    }
    err = NewValue(&bits,(char *)0x0,tBits,s->rank,count);
    if (err == errNone) {
      (*bits)->flags = (*bits)->flags | vfTemporary;
      for (i_or_elem = 0; i_or_elem < s->rank; i_or_elem = i_or_elem + 1) {
        (&(*bits)[1].size)[i_or_elem] = (&s[1].size)[i_or_elem];
      }
      _HLock((Handle)bits);
      peVar7 = aeStack_e6;
      uVar6 = Lo3Bytes;
      bitmap = (BitMap *)((int)&(*bits)[1].size + (uint)(byte)((*bits)->rank << 2) & uVar6);
      bitIndex = 0;
      AVar4 = s->type;
      if (AVar4 == tInt) {
        while (uVar6 = bitIndex, count = count - 1, count != 0xffffffff) {
          i_or_elem = *(uint *)srcData;
          if ((*(int *)srcData != 0) && (*(int *)srcData != 1)) {
            _HUnlock((Handle)src);
            DisposeValue(bits);
            return errDomain;
          }
          bitIndex = bitIndex + 1;
          SetBit(bitmap,uVar6,i_or_elem);
          srcData = (void *)((int)srcData + 4);
        }
        count = 0xffffffff;
      }
      else if (AVar4 == tFloat) {
        aeStack_e6[0]._0_4_ = kOneX_10230E._0_4_;
        aeStack_e6[0].mantissa._2_4_ = kOneX_10230E.mantissa._2_4_;
        aeStack_e6[0].mantissa._6_2_ = kOneX_10230E.mantissa._6_2_;
        uStackY_f0 = 2;
        uStackY_f4 = 0x10;
        uStackY_f2 = 0x1ec2;
        _Pack4();
        peVar7 = (extended80 *)&uStackY_f0;
        eStack_3e._0_4_ = aeStack_e6[0]._0_4_;
        eStack_3e.mantissa._2_4_ = aeStack_e6[0].mantissa._2_4_;
        eStack_3e.mantissa._6_2_ = aeStack_e6[0].mantissa._6_2_;
        while (count = count - 1, count != 0xffffffff) {
          uVar1 = *(undefined4 *)srcData;
          uVar2 = *(undefined4 *)((int)srcData + 4);
          uVar3 = *(undefined2 *)((int)srcData + 8);
          *(extended80 **)((int)peVar7 + -4) = &x;
          uStackY_f4 = (undefined2)((uint)uVar1 >> 0x10);
          uStackY_f2 = (undefined2)uVar1;
          uStackY_f0 = (uint16_t)((uint)uVar2 >> 0x10);
          *(undefined4 *)((int)peVar7 + -0x12) = 0x101f16;
          RintX(*(extended80 *)((int)peVar7 + -0xe),*(extended80 **)((int)peVar7 + -4));
          *(extended80 **)((int)peVar7 + -4) = &kZeroX_102322;
          *(extended80 **)((int)peVar7 + -8) = &x;
          *(undefined2 *)((int)peVar7 + -10) = 10;
          bVar13 = false;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x101f28;
          _Pack4();
          puVar8 = (undefined1 *)((int)peVar7 + -10);
          uVar6 = extraout_D1;
          on = extraout_D2;
          if (bVar13) {
LAB_00101f3a:
            bVar13 = true;
            puVar9 = puVar8;
          }
          else {
            *(extended80 **)((int)peVar7 + -0xe) = &kOneX_10230E;
            *(extended80 **)((int)peVar7 + -0x12) = &x;
            *(undefined2 *)((int)peVar7 + -0x14) = 10;
            cVar11 = '\0';
            bVar13 = false;
            cVar12 = '\0';
            *(undefined4 *)((int)peVar7 + -0x18) = 0x101f38;
            _Pack4();
            puVar8 = (undefined1 *)((int)peVar7 + -0x14);
            puVar9 = (undefined1 *)((int)peVar7 + -0x14);
            uVar6 = extraout_D1_00;
            on = extraout_D2_00;
            if (!bVar13 && cVar12 == cVar11) goto LAB_00101f3a;
            bVar13 = false;
          }
          puVar10 = puVar9;
          if (bVar13) {
LAB_00101f9a:
            bVar13 = true;
            peVar7 = (extended80 *)puVar10;
          }
          else {
            *(extended80 **)(puVar9 + -0x2c) = aeStack_e6;
            *(extended80 **)(puVar9 + -0x3a) = &eStack_3e;
            *(undefined4 **)(puVar9 + -0x3e) = &uStackY_10e;
            *(undefined2 *)(puVar9 + -0x40) = 0;
            *(undefined4 *)(puVar9 + -0x44) = 0x101f70;
            uStackY_10e = uVar1;
            uStackY_10a = uVar2;
            uStackY_106 = uVar3;
            _Pack4();
            *(undefined4 *)(puVar9 + -0x44) = 0x101f86;
            TruncX(*(extended80 *)(puVar9 + -0x40),*(extended80 **)(puVar9 + -0x36));
            *(extended80 **)(puVar9 + -0xe) = aeStack_e6;
            *(extended80 **)(puVar9 + -0x12) = &x;
            *(undefined2 *)(puVar9 + -0x14) = 8;
            bVar13 = false;
            *(undefined4 *)(puVar9 + -0x18) = 0x101f98;
            _Pack4();
            puVar10 = puVar9 + -0x14;
            peVar7 = (extended80 *)(puVar9 + -0x14);
            uVar6 = extraout_D1_01;
            on = extraout_D2_01;
            if (!bVar13) goto LAB_00101f9a;
            bVar13 = false;
          }
          bits_00 = bitIndex;
          if (bVar13) {
            *(undefined4 *)((int)peVar7 + -4) = 0x101fae;
            _HUnlock((Handle)src);
            *(undefined4 *)((int)peVar7 + -4) = 0x101fb6;
            DisposeValue(bits);
            return errDomain;
          }
          uStackY_f0 = x.sgn_and_exp;
          *(uint *)((int)peVar7 + -0xe) = bitIndex;
          *(BitMap **)((int)peVar7 + -0x12) = bitmap;
          *(undefined4 *)((int)peVar7 + -0x16) = 0x101fe6;
          bitIndex = bitIndex + 1;
          SetBit((BitMap *)bits_00,uVar6,on);
          srcData = (void *)((int)srcData + 10);
        }
        count = 0xffffffff;
      }
      else if (AVar4 == tByteBool) {
        while (uVar6 = bitIndex, count = count - 1, count != 0xffffffff) {
          bitIndex = bitIndex + 1;
          SetBit(bitmap,uVar6,(int)(short)*(char *)srcData);
          srcData = (void *)((int)srcData + 1);
        }
        count = 0xffffffff;
        peVar7 = aeStack_e6;
      }
      else if (AVar4 == tPict) {
        bitmap->baseAddr = (Ptr)(bitmap + 1);
        _OpenPort(&port);
        _SetPortBits(bitmap);
        port.portRect.top = (bitmap->bounds).top;
        port.portRect.left = (bitmap->bounds).left;
        port.portRect.bottom = (bitmap->bounds).bottom;
        port.portRect.right = (bitmap->bounds).right;
        uStackY_f2 = 0x10;
        uStackY_f0 = 0x2032;
        _DrawPicture(*(PicHandle *)srcData,&port.portRect);
        _ClosePort(&port);
        err = errNone;
        peVar7 = aeStack_e6;
      }
      else {
        err = errDomain;
        peVar7 = aeStack_e6;
      }
      ppAVar5 = src;
      *(undefined4 *)((int)peVar7 + -4) = 0x102072;
      _HUnlock((Handle)ppAVar5);
      ppAVar5 = bits;
      *(undefined4 *)((int)peVar7 + -4) = 0x102078;
      _HUnlock((Handle)ppAVar5);
      *valueArg = bits;
    }
    else {
      _HUnlock((Handle)src);
    }
  }
  return err;
}


// ==== PackedBoolToIntInPlace @ 00102088  size 302  callers: AssignIndexed,PackedBoolToIntInPlace

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; B_objects] */

APLError __consulair PackedBoolToIntInPlace(Handle h0)

{
  OSErr OVar1;
  uint uVar2;
  APLError AVar3;
  int iVar4;
  BitMap local_30;
  char acStack_22 [2];
  Ptr local_20;
  int *piStack_1c;
  int local_18;
  uint local_14;
  Handle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = acStack_22 + 0x1e;
  savedA5 = &A5;
  local_10 = h0;
  local_14 = ValueCount((APLValueHandle)h0);
  local_20 = *local_10 + (byte)((*local_10)[0xd] << 2) + 0x10;
  _BlockMove(local_20,&local_30,0x10);
  local_30.baseAddr = local_20 + 0xe;
  local_18 = local_14 * 4 + (uint)(byte)((*local_10)[0xd] * '\x04' + 0x10);
  _SetHandleSize(local_10,local_18);
  OVar1 = ResErr;
  if (OVar1 == noErr) {
    *(int *)*local_10 = local_18;
    _HLock(local_10);
    piStack_1c = (int *)(*local_10 + local_18);
    local_14 = local_14 - 1;
    while (uVar2 = local_14, piStack_1c = piStack_1c + -1, 7 < (int)local_14) {
      local_14 = local_14 - 1;
      iVar4 = GetBit(&local_30,uVar2);
      *piStack_1c = iVar4;
    }
    local_30.baseAddr = acStack_22;
    while (uVar2 = local_14, -1 < (int)local_14) {
      local_14 = local_14 - 1;
      iVar4 = GetBit(&local_30,uVar2);
      *piStack_1c = iVar4;
      piStack_1c = piStack_1c + -1;
    }
    _HUnlock(local_10);
    (*local_10)[0xc] = '\x02';
    AVar3 = errNone;
  }
  else {
    AVar3 = errWSFull;
  }
  return AVar3;
}


// ==== PackedBoolToFloatInPlace @ 001021b6  size 336  callers: AssignIndexed,PackedBoolToFloatInPlace

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; B_objects] */

APLError __consulair PackedBoolToFloatInPlace(Handle h0)

{
  char cVar1;
  OSErr OVar2;
  extended80 *peVar3;
  uint uVar4;
  APLError AVar5;
  int iVar6;
  BitMap local_30;
  char acStack_22 [2];
  Ptr local_20;
  extended80 *peStack_1c;
  int local_18;
  uint local_14;
  Handle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = acStack_22 + 0x1e;
  savedA5 = &A5;
  local_10 = h0;
  local_14 = ValueCount((APLValueHandle)h0);
  local_20 = *local_10 + (byte)((*local_10)[0xd] << 2) + 0x10;
  _BlockMove(local_20,&local_30,0x10);
  local_30.baseAddr = local_20 + 0xe;
  cVar1 = (*local_10)[0xd];
  local_18 = LMULS(local_14,10);
  local_18 = local_18 + (uint)(byte)(cVar1 * '\x04' + 0x10);
  _SetHandleSize(local_10,local_18);
  OVar2 = ResErr;
  if (OVar2 == noErr) {
    *(int *)*local_10 = local_18;
    _HLock(local_10);
    peStack_1c = (extended80 *)(*local_10 + local_18 + -10);
    local_14 = local_14 - 1;
    while (uVar4 = local_14, 7 < (int)local_14) {
      local_14 = local_14 - 1;
      iVar6 = GetBit(&local_30,uVar4);
      peVar3 = peStack_1c;
      peStack_1c = peStack_1c + -1;
      _L2X(iVar6,peVar3);
    }
    local_30.baseAddr = acStack_22;
    while (uVar4 = local_14, -1 < (int)local_14) {
      local_14 = local_14 - 1;
      iVar6 = GetBit(&local_30,uVar4);
      peVar3 = peStack_1c;
      peStack_1c = peStack_1c + -1;
      _L2X(iVar6,peVar3);
    }
    _HUnlock(local_10);
    (*local_10)[0xc] = '\x03';
    AVar5 = errNone;
  }
  else {
    AVar5 = errWSFull;
  }
  return AVar5;
}


