// ==== PrimDyadicDeal_Dead @ 00110000  size 750  callers: 

/* unreachable A?B [high; B_objects] */

APLError __consulair PrimDyadicDeal_Dead(void)

{
  bool bVar1;
  int iVar2;
  DivResult DVar3;
  extended80 aeStack_64 [4];
  int *piStack_3c;
  int *piStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint uStack_28;
  APLError local_24;
  APLValueHandle local_20;
  APLValueHandle local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_24 = PeekValue(local_10,0);
  if ((local_24 == errNone) && (local_24 = PeekValue(&local_14,1), local_24 == errNone)) {
    iVar2 = ValueCount(local_10[0]);
    if (iVar2 == 1) {
      iVar2 = ValueCount(local_14);
      if (iVar2 == 1) {
        local_18 = local_10[0];
        local_1c = local_14;
        local_24 = ObjToInteger(local_10);
        if (local_24 == errNone) {
          local_24 = ObjToInteger(&local_14);
          local_20 = (APLValueHandle)0x0;
          if (local_24 == errNone) {
            _HLock((Handle)local_10[0]);
            _HLock((Handle)local_14);
            uStack_28 = *(uint *)((int)&(*local_10[0])[1].size +
                                 (uint)(byte)((*local_10[0])->rank << 2));
            iStack_2c = *(int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
            _HUnlock((Handle)local_10[0]);
            _HUnlock((Handle)local_14);
            iStack_30 = gTasks[gCurTask].quadIO;
            if ((iStack_2c < (int)uStack_28) || ((int)uStack_28 < 0)) {
              bVar1 = true;
            }
            else {
              bVar1 = false;
            }
            if ((bVar1) || (iStack_2c < iStack_30)) {
              bVar1 = true;
            }
            else {
              bVar1 = false;
            }
            if (bVar1) {
              local_24 = errDomain;
            }
            else {
              local_24 = NewValue(&local_20,(char *)0x0,tInt,1,uStack_28);
              if (local_24 == errNone) {
                (*local_20)[1].size = uStack_28;
                _HLock((Handle)local_20);
                piStack_38 = (int *)((int)&(*local_20)[1].size +
                                    (uint)(byte)((*local_20)->rank << 2));
LAB_001101d2:
                uStack_28 = uStack_28 - 1;
                if (uStack_28 != 0xffffffff) {
                  do {
                    RandomX(&gTasks[gCurTask].quadRL,aeStack_64);
                    iStack_34 = _X2L(aeStack_64);
                    DVar3 = LDIVS(iStack_2c,iStack_34 + -1);
                    iStack_34 = iStack_30 + DVar3.rem;
                    *piStack_38 = iStack_34;
                    piStack_3c = (int *)((int)&(*local_20)[1].size +
                                        (uint)(byte)((*local_20)->rank << 2));
                    while( true ) {
                      if (piStack_38 <= piStack_3c) {
                        piStack_38 = piStack_38 + 1;
                        goto LAB_001101d2;
                      }
                      if (iStack_34 == *piStack_3c) break;
                      piStack_3c = piStack_3c + 1;
                    }
                  } while( true );
                }
                _HUnlock((Handle)local_20);
              }
            }
          }
          if (local_10[0] != local_18) {
            DisposeValue(local_10[0]);
          }
          if (local_14 != local_1c) {
            DisposeValue(local_14);
          }
          if ((local_24 == errNone) && (local_20 != (APLValueHandle)0x0)) {
            bVar1 = true;
          }
          else {
            bVar1 = false;
          }
          if (bVar1) {
            PopAndDispose();
            PopAndDispose();
            local_24 = PushValue(local_20);
          }
        }
      }
      else {
        local_24 = errDomain;
      }
    }
    else {
      local_24 = errDomain;
    }
  }
  return local_24;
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

/* A⌽B [high; B_objects] */

APLError __consulair PrimDyadicRotate(void)

{
  int divisor;
  APLType AVar1;
  byte bVar2;
  APLValueHandle value;
  APLError AVar3;
  int iVar4;
  uint uVar5;
  int a;
  int iVar6;
  int iVar7;
  Ptr p;
  DivResult DVar8;
  int iStack_5c;
  int local_58;
  int iStack_54;
  int local_4c;
  int local_44;
  uint local_38;
  APLError local_34;
  Ptr pcStack_2c;
  int *piStack_24;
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
  local_18 = local_10[0];
  AVar3 = ObjToInteger(local_10);
  if (AVar3 != errNone) {
    return AVar3;
  }
  AVar1 = (*local_14)->type;
  if (AVar1 != tByteBool) {
    if (AVar1 == tPict) {
      AVar3 = ObjToPackedBool(&local_14);
      if (AVar3 != errNone) {
        return AVar3;
      }
      PopValue(local_10);
      PopAndDispose();
      PushValue(local_14);
      PushValue(local_10[0]);
    }
    else if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
      AVar1 = tNone;
      goto LAB_00110460;
    }
    AVar3 = ObjToByteBool(&local_14);
    if (AVar3 != errNone) {
      return AVar3;
    }
    PopValue(local_10);
    PopAndDispose();
    PushValue(local_14);
    PushValue(local_10[0]);
  }
LAB_00110460:
  iVar4 = ValueCount(local_14);
  if (iVar4 < 2) {
    local_34 = PopAndDispose();
    goto LAB_0011081e;
  }
  local_1c = local_14;
  local_34 = ObjDeepCopy(&local_1c);
  bVar2 = (*local_1c)->rank;
  divisor = *(int *)(&(*local_1c)->type + (uint)bVar2 * 4);
  uVar5 = ValueCount(local_10[0]);
  if ((int)uVar5 < 1) {
    local_34 = errLength;
    goto LAB_0011081e;
  }
  if (uVar5 == 1) {
    local_58 = 0;
  }
  else {
    local_58 = 1;
    local_38 = 1;
    for (local_44 = 0; local_44 < (int)(bVar2 - 1); local_44 = local_44 + 1) {
      local_38 = LMULU((&(*local_1c)[1].size)[local_44],local_38);
    }
    if (uVar5 != local_38) {
      local_34 = errLength;
      goto LAB_0011081e;
    }
  }
  a = (int)(short)(char)gElemSize[(*local_1c)->type];
  DVar8 = LDIVS(divisor,iVar4);
  local_4c = DVar8.quot;
  iVar4 = LMULS(a,divisor);
  _HLock((Handle)local_10[0]);
  _HLock((Handle)local_1c);
  piStack_24 = (int *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  pcStack_2c = (Ptr)((int)&(*local_1c)[1].size + (uint)(byte)((*local_1c)->rank << 2));
  while (local_4c = local_4c + -1, local_4c != -1) {
    DVar8 = LDIVS(divisor,*piStack_24);
    iStack_54 = DVar8.rem;
    if (iStack_54 != 0) {
      if (iStack_54 < 1) {
        iStack_5c = 0;
        iStack_54 = -iStack_54;
      }
      else {
        iStack_5c = -1;
      }
      iVar6 = LMULS(a,iStack_54);
      p = _NewPtr(iVar6);
      if (p == (Ptr)0x0) {
        local_34 = errWSFull;
        DisposeValue(local_1c);
        _HUnlock((Handle)local_10[0]);
        goto LAB_0011081e;
      }
      if (iStack_5c == 0) {
        iVar6 = LMULS(divisor - iStack_54,a);
        iVar7 = LMULS(a,iStack_54);
        _BlockMove(pcStack_2c + iVar6,p,iVar7);
        iVar6 = LMULS(a,iStack_54);
        iVar7 = LMULS(divisor - iStack_54,a);
        _BlockMove(pcStack_2c,pcStack_2c + iVar6,iVar7);
        iVar6 = LMULS(a,iStack_54);
        _BlockMove(p,pcStack_2c,iVar6);
      }
      else {
        iVar6 = LMULS(a,iStack_54);
        _BlockMove(pcStack_2c,p,iVar6);
        iVar6 = LMULS(a,iStack_54);
        iVar7 = LMULS(divisor - iStack_54,a);
        _BlockMove(pcStack_2c + iVar6,pcStack_2c,iVar7);
        iVar6 = LMULS(divisor - iStack_54,a);
        iVar7 = LMULS(a,iStack_54);
        _BlockMove(p,pcStack_2c + iVar6,iVar7);
      }
      _DisposePtr(p);
    }
    piStack_24 = piStack_24 + local_58;
    pcStack_2c = pcStack_2c + iVar4;
  }
  _HUnlock((Handle)local_10[0]);
  _HUnlock((Handle)local_1c);
  PopAndDispose();
  value = local_1c;
  if (AVar1 == tByteBool) {
LAB_001107a2:
    local_34 = ObjToPackedBool(&local_1c);
    if (local_34 != errNone) goto LAB_0011081e;
    DisposeValue(value);
  }
  else if (AVar1 == tPict) {
LAB_001107c8:
    local_34 = ObjToPictureBitmap(&local_1c);
    if (local_34 != errNone) goto LAB_0011081e;
    DisposeValue(value);
  }
  else {
    if (AVar1 == tBits) goto LAB_001107a2;
    if (AVar1 == tPictureBits) goto LAB_001107c8;
  }
  if (local_14 != local_1c) {
    PopAndDispose();
    local_34 = PushValue(local_1c);
  }
LAB_0011081e:
  if (local_10[0] != local_18) {
    local_34 = DisposeValue(local_10[0]);
  }
  return local_34;
}


// ==== PrimDyadicRotateFirst @ 0011083e  size 66  callers: jt_PrimDyadicRotateFirst

/* A⊖B (forwards to last-axis rotate) [high; B_objects] */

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

/* ⌽B [high; B_objects] */

APLError __consulair PrimReverse(void)

{
  int iVar1;
  void *pvStack_4a;
  void *pvStack_46;
  void *pvStack_42;
  undefined1 auStack_3e [10];
  APLError local_34;
  int local_30;
  uint local_2c;
  int local_28;
  int local_24;
  uint local_20;
  APLError local_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_1c = PeekValue(local_10,0);
  if (local_1c != errNone) {
    return local_1c;
  }
  iVar1 = ValueCount(local_10[0]);
  if (iVar1 < 1) {
    return errNone;
  }
  local_34 = (APLError)(*local_10[0])->type;
  if (local_34 != errDefn) {
    if (local_34 == errDomain) {
      local_1c = ObjToPackedBool(local_10);
      if (local_1c != errNone) {
        return local_1c;
      }
      PopAndDispose();
      PushValue(local_10[0]);
    }
    else if ((local_34 != errAttention) && (local_34 != errEndOfFile)) {
      local_34 = errNone;
      goto LAB_00110d88;
    }
    local_1c = ObjToByteBool(local_10);
    if (local_1c != errNone) {
      return local_1c;
    }
    PopAndDispose();
    PushValue(local_10[0]);
  }
LAB_00110d88:
  local_14 = local_10[0];
  local_1c = ObjDeepCopy(local_10);
  local_2c = (uint)(*local_10[0])->rank;
  local_20 = 1;
  for (local_28 = 0; local_28 < (int)(local_2c - 1); local_28 = local_28 + 1) {
    local_20 = LMULU((&(*local_10[0])[1].size)[local_28],local_20);
  }
  local_24 = (&(*local_10[0])[1].size)[local_28] + -1;
  local_30 = (int)(short)(char)gElemSize[(*local_10[0])->type];
  _HLock((Handle)local_10[0]);
  pvStack_42 = (void *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  while (local_20 = local_20 - 1, local_20 != 0xffffffff) {
    pvStack_46 = pvStack_42;
    iVar1 = LMULS(local_24,local_30);
    pvStack_4a = (void *)(iVar1 + (int)pvStack_42);
    for (; pvStack_46 < (void *)(local_30 + (int)pvStack_4a);
        pvStack_46 = (void *)(local_30 + (int)pvStack_46)) {
      _BlockMove(pvStack_46,auStack_3e,local_30);
      _BlockMove(pvStack_4a,pvStack_46,local_30);
      _BlockMove(auStack_3e,pvStack_4a,local_30);
      pvStack_4a = (void *)((int)pvStack_4a - local_30);
    }
    iVar1 = LMULS(local_24 + 1,local_30);
    pvStack_42 = (void *)(iVar1 + (int)pvStack_42);
  }
  _HUnlock((Handle)local_10[0]);
  ppAStack_18 = local_10[0];
  if (local_34 == errDefn) {
LAB_00110efc:
    local_1c = ObjToPackedBool(local_10);
    if (local_1c != errNone) goto LAB_0011081e;
    DisposeValue(ppAStack_18);
  }
  else {
    if (local_34 != errDomain) {
      if (local_34 == errAttention) goto LAB_00110efc;
      if (local_34 != errEndOfFile) goto LAB_00110f5c;
    }
    local_1c = ObjToPictureBitmap(local_10);
    if (local_1c != errNone) {
LAB_0011081e:
      if (local_10[0] != ppAStack_18) {
        local_34 = DisposeValue(local_10[0]);
      }
      return local_34;
    }
    DisposeValue(ppAStack_18);
  }
LAB_00110f5c:
  if (local_10[0] != local_14) {
    PopAndDispose();
    local_1c = PushValue(local_10[0]);
  }
  return local_1c;
}


// ==== PrimReverseFirst @ 00110f80  size 764  callers: PrimReverseFirst

/* ⊖B [high; B_objects] */

APLError __consulair PrimReverseFirst(void)

{
  int iVar1;
  APLError AVar2;
  void *local_4a;
  void *local_46;
  void *local_42;
  undefined1 auStack_3e [10];
  APLError local_34;
  int local_30;
  uint local_2c;
  int local_28;
  int local_24;
  uint local_20;
  APLError local_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_1c = PeekValue(local_10,0);
  if (local_1c != errNone) {
    return local_1c;
  }
  iVar1 = ValueCount(local_10[0]);
  if (iVar1 < 1) {
    return errNone;
  }
  local_34 = (APLError)(*local_10[0])->type;
  if (local_34 != errDefn) {
    if (local_34 == errDomain) {
      local_1c = ObjToPackedBool(local_10);
      if (local_1c != errNone) {
        return local_1c;
      }
      PopAndDispose();
      PushValue(local_10[0]);
    }
    else if ((local_34 != errAttention) && (local_34 != errEndOfFile)) {
      local_34 = errNone;
      goto LAB_0011106e;
    }
    if ((*local_10[0])->rank == 2) {
      AVar2 = BitmapFlipVertical((Handle)local_10[0]);
      return AVar2;
    }
    local_1c = ObjToByteBool(local_10);
    if (local_1c != errNone) {
      return local_1c;
    }
    PopAndDispose();
    PushValue(local_10[0]);
  }
LAB_0011106e:
  if (1 < (*local_10[0])->rank) {
    return errNotInThisVersion;
  }
  local_14 = local_10[0];
  local_1c = ObjDeepCopy(local_10);
  local_2c = (uint)(*local_10[0])->rank;
  local_20 = 1;
  for (local_28 = 0; local_28 < (int)(local_2c - 1); local_28 = local_28 + 1) {
    local_20 = LMULU((&(*local_10[0])[1].size)[local_28],local_20);
  }
  local_24 = (&(*local_10[0])[1].size)[local_28] + -1;
  local_30 = (int)(short)(char)gElemSize[(*local_10[0])->type];
  _HLock((Handle)local_10[0]);
  local_42 = (void *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  while (local_20 = local_20 - 1, local_20 != 0xffffffff) {
    local_46 = local_42;
    iVar1 = LMULS(local_24,local_30);
    local_4a = (void *)(iVar1 + (int)local_42);
    for (; local_46 < (void *)(local_30 + (int)local_4a);
        local_46 = (void *)(local_30 + (int)local_46)) {
      _BlockMove(local_46,auStack_3e,local_30);
      _BlockMove(local_4a,local_46,local_30);
      _BlockMove(auStack_3e,local_4a,local_30);
      local_4a = (void *)((int)local_4a - local_30);
    }
    iVar1 = LMULS(local_24 + 1,local_30);
    local_42 = (void *)(iVar1 + (int)local_42);
  }
  _HUnlock((Handle)local_10[0]);
  ppAStack_18 = local_10[0];
  if (local_34 == errDefn) {
LAB_001111f8:
    local_1c = ObjToPackedBool(local_10);
    if (local_1c != errNone) goto LAB_0011081e;
    DisposeValue(ppAStack_18);
  }
  else {
    if (local_34 != errDomain) {
      if (local_34 == errAttention) goto LAB_001111f8;
      if (local_34 != errEndOfFile) goto LAB_00111258;
    }
    local_1c = ObjToPictureBitmap(local_10);
    if (local_1c != errNone) {
LAB_0011081e:
      if (local_10[0] != ppAStack_18) {
        local_34 = DisposeValue(local_10[0]);
      }
      return local_34;
    }
    DisposeValue(ppAStack_18);
  }
LAB_00111258:
  if (local_10[0] != local_14) {
    PopAndDispose();
    local_1c = PushValue(local_10[0]);
  }
  return local_1c;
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


