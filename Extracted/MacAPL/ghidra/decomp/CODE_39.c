// ==== PrimCompress @ 00270000  size 1192  callers: jt_PrimCompress

/* A compress B along the last axis: A booleans (ObjToByteBool), one per element of the axis; bits B
   via byte
    booleans. BUGS: DisposeIfTemp is applied to the new packed/picture result instead of the old
   value
    ($27043C/$270460), which is then pushed (freed while in use, or the old value leaks), and the
   conversion's
    error is ignored; a bits B's byte-boolean copy is never freed ($2700B0). */

APLError __consulair PrimCompress(void)

{
  APLType AVar1;
  byte rank;
  uint uVar2;
  APLError AVar3;
  int iVar4;
  int cnt;
  void *dst;
  void *src;
  char *mask;
  uint origType;
  int leftCount;
  int cycle;
  int i;
  uint ones;
  uint count;
  uint rightRank;
  int elemSize;
  int step_or_n;
  APLError err;
  APLValueHandle rightOrig;
  APLValueHandle result;
  APLValueHandle leftOrig_or_unpacked;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar3 = PeekValue(&left,0);
  if (AVar3 != errNone) {
    return AVar3;
  }
  AVar3 = PeekValue(&right,1);
  if (AVar3 != errNone) {
    return AVar3;
  }
  if (1 < (*left)->rank) {
    return errRank;
  }
  if ((*right)->rank == 0) {
    return errRank;
  }
  leftOrig_or_unpacked = left;
  result = (APLValueHandle)0x0;
  AVar3 = ObjToByteBool(&left);
  if (AVar3 != errNone) {
    return AVar3;
  }
  AVar1 = (*right)->type;
  if (((AVar1 != tBits) && (AVar1 != tPictureBits)) || (err = ObjToByteBool(&right), err == errNone)
     ) {
    rank = (*right)->rank;
    uVar2 = (uint)rank;
    iVar4 = ValueCount(left);
    if (iVar4 == 1) {
      step_or_n = 0;
      if (*(char *)&(*left)[1].size == '\0') {
        ones = 0;
      }
      else {
        ones = *(uint *)(&(*right)->type + uVar2 * 4);
      }
    }
    else {
      if (iVar4 != *(int *)(&(*right)->type + uVar2 * 4)) {
        err = errLength;
        goto LAB_002703ea;
      }
      _HLock((Handle)left);
      ones = 0;
      mask = (char *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
      step_or_n = iVar4;
      while (step_or_n = step_or_n + -1, step_or_n != -1) {
        ones = (int)(short)*mask + ones;
        mask = mask + 1;
      }
      step_or_n = 1;
      _HUnlock((Handle)left);
    }
    count = ones;
    for (i = 0; i < (int)(uVar2 - 1); i = i + 1) {
      count = LMULU((&(*right)[1].size)[i],count);
    }
    if (uVar2 == 0) {
      gScalarExtent = 1;
    }
    else {
      gScalarExtent = *(int *)(&(*right)->type + uVar2 * 4);
    }
    err = NewValue(&result,(char *)0x0,(*right)->type,rank,count);
    if (err == errNone) {
      for (i = 0; i < (int)(uVar2 - 1); i = i + 1) {
        (&(*result)[1].size)[i] = (&(*right)[1].size)[i];
      }
      (&(*result)[1].size)[i] = ones;
      _HLock((Handle)left);
      _HLock((Handle)right);
      _HLock((Handle)result);
      cnt = (int)(short)(char)gElemSize[(*right)->type];
      mask = (char *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
      src = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
      dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
      count = ValueCount(right);
      cycle = iVar4;
      while (count = count - 1, count != 0xffffffff) {
        if (*mask != '\0') {
          _BlockMove(src,dst,cnt);
          dst = (void *)(cnt + (int)dst);
        }
        mask = mask + step_or_n;
        src = (void *)(cnt + (int)src);
        cycle = cycle + -1;
        if (cycle == 0) {
          mask = (char *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
          cycle = iVar4;
        }
      }
    }
  }
LAB_002703ea:
  _HUnlock((Handle)left);
  _HUnlock((Handle)right);
  if (result != (APLValueHandle)0x0) {
    _HUnlock((Handle)result);
  }
  if (leftOrig_or_unpacked != left) {
    DisposeValue(left);
  }
  if (err != errNone) {
    if (result == (APLValueHandle)0x0) {
      return err;
    }
    DisposeValue(result);
    return err;
  }
  if (AVar1 == tByteBool) {
LAB_00270428:
    leftOrig_or_unpacked = result;
    err = ObjToPackedBool(&result);
    DisposeIfTemp(result);
  }
  else {
    if (AVar1 != tPict) {
      if (AVar1 == tBits) goto LAB_00270428;
      if (AVar1 != tPictureBits) goto LAB_00270480;
    }
    leftOrig_or_unpacked = result;
    err = ObjToPictureBitmap(&result);
    DisposeIfTemp(result);
  }
LAB_00270480:
  PopAndDispose();
  PopAndDispose();
  PushValue(result);
  return err;
}


// ==== PrimExpand @ 002704ac  size 1088  callers: jt_PrimExpand

/* A expand B: A boolean vector, one 1 per element of B's last axis; 0s insert a fill element (blank
   for char, 0).
    BUG: the fill is BlockMove'd from A6-$58 with elemSize bytes ($270832), but the float zero is
   stored at A6-$54
    ($2707A6), so a float fill is 4 uninitialized bytes + 6 zero bytes: 1 0 1 expand 1.5 2.5 has a
   garbage middle. */

APLError __consulair PrimExpand(void)

{
  byte rank;
  APLType AVar1;
  uint uVar2;
  APLError AVar3;
  uint uVar4;
  int cnt;
  uint fill;
  extended80 zeroX;
  void *dst;
  void *src;
  char *mask;
  uint leftCount;
  uint cycle;
  int i;
  uint ones_or_len;
  uint count;
  uint rightRank;
  int elemSize;
  int step_or_n;
  APLError err;
  APLValueHandle result;
  APLValueHandle leftOrig;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar3 = PeekValue(&left,0);
  if (AVar3 != errNone) {
    return AVar3;
  }
  AVar3 = PeekValue(&right,1);
  if (AVar3 != errNone) {
    return AVar3;
  }
  if (1 < (*left)->rank) {
    return errRank;
  }
  if ((*right)->rank == 0) {
    return errRank;
  }
  leftOrig = left;
  result = (APLValueHandle)0x0;
  AVar3 = ObjToByteBool(&left);
  if (AVar3 != errNone) {
    return AVar3;
  }
  rank = (*right)->rank;
  uVar2 = (uint)rank;
  uVar4 = ValueCount(left);
  _HLock((Handle)left);
  ones_or_len = 0;
  mask = (char *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
  step_or_n = uVar4;
  while (step_or_n = step_or_n + -1, step_or_n != -1) {
    ones_or_len = (int)(short)*mask + ones_or_len;
    mask = mask + 1;
  }
  _HUnlock((Handle)left);
  if (ones_or_len != *(uint *)(&(*right)->type + uVar2 * 4)) {
    err = errLength;
    goto LAB_0027088e;
  }
  count = uVar4;
  for (i = 0; i < (int)(uVar2 - 1); i = i + 1) {
    count = LMULU((&(*right)[1].size)[i],count);
  }
  if (uVar2 == 0) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = *(int *)(&(*right)->type + uVar2 * 4);
  }
  err = NewValue(&result,(char *)0x0,(*right)->type,rank,count);
  if (err != errNone) goto LAB_0027088e;
  for (i = 0; i < (int)(uVar2 - 1); i = i + 1) {
    (&(*result)[1].size)[i] = (&(*right)[1].size)[i];
  }
  (&(*result)[1].size)[i] = uVar4;
  _HLock((Handle)left);
  _HLock((Handle)right);
  _HLock((Handle)result);
  cnt = (int)(short)(char)gElemSize[(*right)->type];
  mask = (char *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
  src = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
  dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
  AVar1 = (*right)->type;
  if (AVar1 == tChar) {
    fill = 0x20202020;
  }
  else {
    if (AVar1 != tInt) {
      if (AVar1 == tFloat) {
        zeroX._0_4_ = kZeroX_2708FE._0_4_;
        zeroX.mantissa._2_4_ = kZeroX_2708FE.mantissa._2_4_;
        zeroX.mantissa._6_2_ = kZeroX_2708FE.mantissa._6_2_;
        goto LAB_002707f2;
      }
      if (AVar1 != tByteBool) {
        err = errDomain;
        goto LAB_0027088e;
      }
    }
    fill = 0;
  }
LAB_002707f2:
  count = ValueCount(result);
  cycle = uVar4;
  while (count = count - 1, count != 0xffffffff) {
    if (*mask == '\0') {
      _BlockMove(&fill,dst,cnt);
    }
    else {
      _BlockMove(src,dst,cnt);
      src = (void *)(cnt + (int)src);
    }
    dst = (void *)(cnt + (int)dst);
    mask = mask + 1;
    cycle = cycle - 1;
    if (cycle == 0) {
      mask = (char *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
      cycle = uVar4;
    }
  }
LAB_0027088e:
  _HUnlock((Handle)left);
  _HUnlock((Handle)right);
  if (result != (APLValueHandle)0x0) {
    _HUnlock((Handle)result);
  }
  if (leftOrig != left) {
    DisposeValue(left);
  }
  if (err == errNone) {
    PopAndDispose();
    PopAndDispose();
    PushValue(result);
  }
  else if (result != (APLValueHandle)0x0) {
    DisposeValue(result);
  }
  return err;
}


// ==== StubNotAvailable5 @ 002708f0  size 14  callers: 

/* returns errNotInThisVersion; unreferenced */

APLError __consulair StubNotAvailable5(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


