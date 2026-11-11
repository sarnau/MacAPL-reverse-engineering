// ==== PrimCompress @ 00270000  size 1192  callers: jt_PrimCompress

/* / [high; C2_prims] */

APLError __consulair PrimCompress(void)

{
  APLType AVar1;
  byte rank;
  uint uVar2;
  APLError AVar3;
  int iVar4;
  int cnt;
  Ptr pcStack_54;
  void *pvStack_50;
  char *pcStack_4c;
  int local_40;
  int local_3c;
  uint local_38;
  uint local_34;
  int local_28;
  APLError local_24;
  APLValueHandle local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar3 = PeekValue(local_10,0);
  if (AVar3 != errNone) {
    return AVar3;
  }
  AVar3 = PeekValue(&local_14,1);
  if (AVar3 != errNone) {
    return AVar3;
  }
  if (1 < (*local_10[0])->rank) {
    return errRank;
  }
  if ((*local_14)->rank == 0) {
    return errRank;
  }
  local_18 = local_10[0];
  local_1c = (APLValueHandle)0x0;
  AVar3 = ObjToByteBool(local_10);
  if (AVar3 != errNone) {
    return AVar3;
  }
  AVar1 = (*local_14)->type;
  if (((AVar1 != tBits) && (AVar1 != tPictureBits)) ||
     (local_24 = ObjToByteBool(&local_14), local_24 == errNone)) {
    rank = (*local_14)->rank;
    uVar2 = (uint)rank;
    iVar4 = ValueCount(local_10[0]);
    if (iVar4 == 1) {
      local_28 = 0;
      if (*(char *)&(*local_10[0])[1].size == '\0') {
        local_38 = 0;
      }
      else {
        local_38 = *(uint *)(&(*local_14)->type + uVar2 * 4);
      }
    }
    else {
      if (iVar4 != *(int *)(&(*local_14)->type + uVar2 * 4)) {
        local_24 = errLength;
        goto LAB_002703ea;
      }
      _HLock((Handle)local_10[0]);
      local_38 = 0;
      pcStack_4c = (char *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
      local_28 = iVar4;
      while (local_28 = local_28 + -1, local_28 != -1) {
        local_38 = (int)(short)*pcStack_4c + local_38;
        pcStack_4c = pcStack_4c + 1;
      }
      local_28 = 1;
      _HUnlock((Handle)local_10[0]);
    }
    local_34 = local_38;
    for (local_3c = 0; local_3c < (int)(uVar2 - 1); local_3c = local_3c + 1) {
      local_34 = LMULU((&(*local_14)[1].size)[local_3c],local_34);
    }
    if (uVar2 == 0) {
      gScalarExtent = 1;
    }
    else {
      gScalarExtent = *(int *)(&(*local_14)->type + uVar2 * 4);
    }
    local_24 = NewValue(&local_1c,(char *)0x0,(*local_14)->type,rank,local_34);
    if (local_24 == errNone) {
      for (local_3c = 0; local_3c < (int)(uVar2 - 1); local_3c = local_3c + 1) {
        (&(*local_1c)[1].size)[local_3c] = (&(*local_14)[1].size)[local_3c];
      }
      (&(*local_1c)[1].size)[local_3c] = local_38;
      _HLock((Handle)local_10[0]);
      _HLock((Handle)local_14);
      _HLock((Handle)local_1c);
      cnt = (int)(short)(char)gElemSize[(*local_14)->type];
      pcStack_4c = (char *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
      pvStack_50 = (void *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
      pcStack_54 = (Ptr)((int)&(*local_1c)[1].size + (uint)(byte)((*local_1c)->rank << 2));
      local_34 = ValueCount(local_14);
      local_40 = iVar4;
      while (local_34 = local_34 + -1, local_34 != -1) {
        if (*pcStack_4c != '\0') {
          _BlockMove(pvStack_50,pcStack_54,cnt);
          pcStack_54 = pcStack_54 + cnt;
        }
        pcStack_4c = pcStack_4c + local_28;
        pvStack_50 = (void *)(cnt + (int)pvStack_50);
        local_40 = local_40 + -1;
        if (local_40 == 0) {
          pcStack_4c = (char *)((int)&(*local_10[0])[1].size +
                               (uint)(byte)((*local_10[0])->rank << 2));
          local_40 = iVar4;
        }
      }
    }
  }
LAB_002703ea:
  _HUnlock((Handle)local_10[0]);
  _HUnlock((Handle)local_14);
  if (local_1c != (APLValueHandle)0x0) {
    _HUnlock((Handle)local_1c);
  }
  if (local_18 != local_10[0]) {
    DisposeValue(local_10[0]);
  }
  if (local_24 != errNone) {
    if (local_1c == (APLValueHandle)0x0) {
      return local_24;
    }
    DisposeValue(local_1c);
    return local_24;
  }
  if (AVar1 == tByteBool) {
LAB_00270428:
    local_18 = local_1c;
    local_24 = ObjToPackedBool(&local_1c);
    DisposeIfTemp(local_1c);
  }
  else {
    if (AVar1 != tPict) {
      if (AVar1 == tBits) goto LAB_00270428;
      if (AVar1 != tPictureBits) goto LAB_00270480;
    }
    local_18 = local_1c;
    local_24 = ObjToPictureBitmap(&local_1c);
    DisposeIfTemp(local_1c);
  }
LAB_00270480:
  PopAndDispose();
  PopAndDispose();
  PushValue(local_1c);
  return local_24;
}


// ==== PrimExpand @ 002704ac  size 1088  callers: jt_PrimExpand

/* \ [high; C2_prims] */

APLError __consulair PrimExpand(void)

{
  APLType AVar1;
  undefined4 uStack_5c;
  extended80 eStack_58;
  void *pvStack_4c;
  Ptr pcStack_48;
  char *pcStack_44;
  uint local_40;
  uint local_3c;
  int iStack_38;
  uint uStack_34;
  uint uStack_30;
  uint local_2c;
  int iStack_28;
  uint local_24;
  APLError local_20;
  APLValueHandle local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_20 = PeekValue(local_10,0);
  if (local_20 != errNone) {
    return local_20;
  }
  local_20 = PeekValue(&local_14,1);
  if (local_20 != errNone) {
    return local_20;
  }
  if (1 < (*local_10[0])->rank) {
    return errRank;
  }
  if ((*local_14)->rank == 0) {
    return errRank;
  }
  local_18 = local_10[0];
  local_1c = (APLValueHandle)0x0;
  local_20 = ObjToByteBool(local_10);
  if (local_20 != errNone) {
    return local_20;
  }
  local_2c = (uint)(*local_14)->rank;
  local_40 = ValueCount(local_10[0]);
  local_3c = local_40;
  local_24 = local_40;
  _HLock((Handle)local_10[0]);
  uStack_34 = 0;
  pcStack_44 = (char *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  while (local_24 = local_24 - 1, local_24 != 0xffffffff) {
    uStack_34 = (int)(short)*pcStack_44 + uStack_34;
    pcStack_44 = pcStack_44 + 1;
  }
  local_24 = 1;
  _HUnlock((Handle)local_10[0]);
  if (uStack_34 != *(uint *)(&(*local_14)->type + local_2c * 4)) {
    local_20 = errLength;
    goto LAB_0027088e;
  }
  uStack_34 = local_3c;
  uStack_30 = local_3c;
  for (iStack_38 = 0; iStack_38 < (int)(local_2c - 1); iStack_38 = iStack_38 + 1) {
    uStack_30 = LMULU((&(*local_14)[1].size)[iStack_38],uStack_30);
  }
  if (local_2c == 0) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = *(int *)(&(*local_14)->type + local_2c * 4);
  }
  local_20 = NewValue(&local_1c,(char *)0x0,(*local_14)->type,(byte)local_2c,uStack_30);
  if (local_20 != errNone) goto LAB_0027088e;
  for (iStack_38 = 0; iStack_38 < (int)(local_2c - 1); iStack_38 = iStack_38 + 1) {
    (&(*local_1c)[1].size)[iStack_38] = (&(*local_14)[1].size)[iStack_38];
  }
  (&(*local_1c)[1].size)[iStack_38] = uStack_34;
  _HLock((Handle)local_10[0]);
  _HLock((Handle)local_14);
  _HLock((Handle)local_1c);
  iStack_28 = (int)(short)(char)gElemSize[(*local_14)->type];
  pcStack_44 = (char *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  pcStack_48 = (Ptr)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
  pvStack_4c = (void *)((int)&(*local_1c)[1].size + (uint)(byte)((*local_1c)->rank << 2));
  AVar1 = (*local_14)->type;
  if (AVar1 == tChar) {
    uStack_5c = 0x20202020;
  }
  else {
    if (AVar1 != tInt) {
      if (AVar1 == tFloat) {
        eStack_58._0_4_ = kZeroX_2708FE._0_4_;
        eStack_58.mantissa._2_4_ = kZeroX_2708FE.mantissa._2_4_;
        eStack_58.mantissa._6_2_ = kZeroX_2708FE.mantissa._6_2_;
        goto LAB_002707f2;
      }
      if (AVar1 != tByteBool) {
        local_20 = errDomain;
        goto LAB_0027088e;
      }
    }
    uStack_5c = 0;
  }
LAB_002707f2:
  uStack_30 = ValueCount(local_1c);
  while (uStack_30 = uStack_30 - 1, uStack_30 != 0xffffffff) {
    if (*pcStack_44 == '\0') {
      _BlockMove(&uStack_5c,pvStack_4c,iStack_28);
    }
    else {
      _BlockMove(pcStack_48,pvStack_4c,iStack_28);
      pcStack_48 = pcStack_48 + iStack_28;
    }
    pvStack_4c = (void *)(iStack_28 + (int)pvStack_4c);
    pcStack_44 = pcStack_44 + local_24;
    local_3c = local_3c - 1;
    if (local_3c == 0) {
      local_3c = local_40;
      pcStack_44 = (char *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
    }
  }
LAB_0027088e:
  _HUnlock((Handle)local_10[0]);
  _HUnlock((Handle)local_14);
  if (local_1c != (APLValueHandle)0x0) {
    _HUnlock((Handle)local_1c);
  }
  if (local_18 != local_10[0]) {
    DisposeValue(local_10[0]);
  }
  if (local_20 == errNone) {
    PopAndDispose();
    PopAndDispose();
    PushValue(local_1c);
  }
  else if (local_1c != (APLValueHandle)0x0) {
    DisposeValue(local_1c);
  }
  return local_20;
}


// ==== StubNotAvailable5 @ 002708f0  size 14  callers: 

/* returns errNotInThisVersion; unreferenced */

APLError __consulair StubNotAvailable5(void)

{
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


