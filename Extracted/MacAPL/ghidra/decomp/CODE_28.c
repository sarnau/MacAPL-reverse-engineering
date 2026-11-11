// ==== PrimDyadicTake @ 001c0000  size 1802  callers: jt_PrimDyadicTake

/* A take B: A (depth 0) must be rank <= 1 with one count per axis of B (errRank); counts via
   ObjToInteger (negative
    floats rejected, see ObjToInteger); |count| per axis, a negative count takes from the end;
   over-take fills with
    blanks (char) or 0; bits/pict handled as bitmaps. */

APLError __consulair PrimDyadicTake(void)

{
  bool bVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  byte bVar5;
  GrafPort GStack_104;
  int iStack_70;
  BitMap *pBStack_6c;
  BitMap *pBStack_68;
  uint uStack_64;
  uint uStack_60;
  int local_5c;
  uint local_58;
  int iStack_54;
  int iStack_50;
  uint uStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  int iStack_38;
  uint uStack_34;
  uint uStack_30;
  uint uStack_28;
  APLError local_24;
  APLValueHandle appAStack_20 [2];
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_5c = 0;
  GStack_104.grafProcs = (QDProcsPtr)0x1c0018;
  local_24 = PeekValue(local_10,0);
  if (local_24 != errNone) {
    return local_24;
  }
  GStack_104.grafProcs = (QDProcsPtr)0x1c0038;
  local_24 = PeekValue(&local_14,1);
  if (local_24 != errNone) {
    return local_24;
  }
  if (1 < (*local_10[0])->rank) {
    return errRank;
  }
  local_58 = (uint)(*local_14)->rank;
  GStack_104.grafProcs = (QDProcsPtr)0x1c007a;
  iVar3 = ValueCount(local_14);
  if (1 < iVar3) {
    GStack_104.grafProcs = (QDProcsPtr)0x1c008c;
    uVar4 = ValueCount(local_10[0]);
    if (uVar4 != local_58) {
      return errRank;
    }
  }
  local_18 = local_10[0];
  GStack_104.grafProcs = (QDProcsPtr)0x1c00a8;
  local_24 = ObjToInteger(local_10);
  if (local_24 != errNone) {
    return local_24;
  }
  GStack_104.grafProcs = (QDProcsPtr)0x1c00c2;
  _HLock((Handle)local_10[0]);
  iStack_70 = (int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2);
  uStack_28 = 1;
  GStack_104.grafProcs = (QDProcsPtr)0x1c00fa;
  iStack_40 = ValueCount(local_10[0]);
  for (uStack_34 = 0; (int)uStack_34 < iStack_40; uStack_34 = uStack_34 + 1) {
    iStack_38 = *(int *)(uStack_34 * 4 + iStack_70);
    if (iStack_38 < 0) {
      iStack_38 = -iStack_38;
    }
    GStack_104.grafProcs = (QDProcsPtr)0x1c013c;
    uStack_28 = LMULS(iStack_38,uStack_28);
  }
  iStack_54 = 1;
  for (uStack_34 = 0; (int)uStack_34 < (int)(local_58 - 1); uStack_34 = uStack_34 + 1) {
    iStack_38 = *(int *)(uStack_34 * 4 + iStack_70);
    if (iStack_38 < 0) {
      iStack_38 = -iStack_38;
    }
    if ((*local_14)->rank == 0) {
      iStack_3c = 1;
    }
    else {
      iStack_3c = (&(*local_14)[1].size)[uStack_34];
    }
    if (iStack_3c < iStack_38) {
      iVar3 = iStack_3c;
    }
    else {
      iVar3 = iStack_38;
    }
    GStack_104.grafProcs = (QDProcsPtr)0x1c01c4;
    iStack_54 = LMULS(iVar3,iStack_54);
  }
  GStack_104.grafProcs = (QDProcsPtr)0x1c01d6;
  iStack_48 = ValueCount(local_10[0]);
  if (iStack_48 == 0) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = *(int *)((iStack_48 + -1) * 4 + iStack_70);
    if (gScalarExtent < 0) {
      gScalarExtent = -gScalarExtent;
    }
  }
  GStack_104.grafProcs = (QDProcsPtr)0x1c0236;
  local_24 = NewValue(appAStack_20,(char *)0x0,(*local_14)->type,(byte)iStack_48,uStack_28);
  if (local_24 != errNone) goto LAB_001c06d0;
  GStack_104.grafProcs = (QDProcsPtr)0x1c024c;
  _HLock((Handle)local_14);
  GStack_104.grafProcs = (QDProcsPtr)0x1c0252;
  _HLock((Handle)appAStack_20[0]);
  for (uStack_34 = 0; (int)uStack_34 < iStack_48; uStack_34 = uStack_34 + 1) {
    iStack_38 = *(int *)(uStack_34 * 4 + iStack_70);
    if (iStack_38 < 0) {
      iStack_38 = -iStack_38;
    }
    (&(*appAStack_20[0])[1].size)[uStack_34] = iStack_38;
  }
  if (uStack_28 == 0) goto LAB_001c06d0;
  iStack_44 = (int)(short)(char)gElemSize[(*appAStack_20[0])->type];
  uStack_34 = uStack_28;
  bVar5 = (*appAStack_20[0])->rank << 2;
  pBStack_6c = (BitMap *)((int)&(*appAStack_20[0])[1].size + (uint)bVar5);
  switch((*local_14)->type) {
  case tChar:
    while (uStack_34 = uStack_34 - 1, uStack_34 != 0xffffffff) {
      *(undefined1 *)&pBStack_6c->baseAddr = 0x20;
      pBStack_6c = (BitMap *)((int)&pBStack_6c->baseAddr + 1);
    }
    break;
  case tInt:
    while (uStack_34 = uStack_34 - 1, uStack_34 != 0xffffffff) {
      pBStack_6c->baseAddr = (Ptr)0x0;
      pBStack_6c = (BitMap *)&pBStack_6c->rowBytes;
    }
    break;
  case tFloat:
    while (uStack_34 = uStack_34 - 1, uStack_34 != 0xffffffff) {
      pBStack_6c->baseAddr = (Ptr)kZeroX_1C0C44._0_4_;
      uVar2 = kZeroX_1C0C44.mantissa._4_2_;
      pBStack_6c->rowBytes = kZeroX_1C0C44.mantissa._2_2_;
      (pBStack_6c->bounds).top = uVar2;
      (pBStack_6c->bounds).left = kZeroX_1C0C44.mantissa._6_2_;
      pBStack_6c = (BitMap *)&(pBStack_6c->bounds).bottom;
    }
    break;
  case tByteBool:
    while (uStack_34 = uStack_34 - 1, uStack_34 != 0xffffffff) {
      *(undefined1 *)&pBStack_6c->baseAddr = 0;
      pBStack_6c = (BitMap *)((int)&pBStack_6c->baseAddr + 1);
    }
    break;
  default:
    local_24 = errDomain;
    goto LAB_001c06d0;
  case tNested:
    local_24 = errNotInThisVersion;
    goto LAB_001c06d0;
  case tBits:
  case tPictureBits:
    local_5c = -1;
    pBStack_6c->baseAddr = (Ptr)((int)&(*appAStack_20[0])[1].sysId + (uint)bVar5);
    _OpenPort(&GStack_104);
    _SetPortBits(pBStack_6c);
    _EraseRect(&GStack_104.portRect);
    _ClosePort(&GStack_104);
  }
  iStack_3c = 0;
  for (iStack_38 = 0; iStack_38 < iStack_48; iStack_38 = iStack_38 + 1) {
    uStack_30 = 1;
    uVar4 = iStack_38;
    while (uStack_34 = uVar4 + 1, (int)uStack_34 < iStack_48) {
      GStack_104.grafProcs = (QDProcsPtr)0x1c0478;
      uStack_30 = LMULU(*(uint *)(&(*local_14)[1].flags + uVar4 * 4),uStack_30);
      uVar4 = uStack_34;
    }
    uStack_34 = *(int *)(iStack_38 * 4 + iStack_70);
    if ((int)uStack_34 < 0) {
      if ((*local_14)->rank == 0) {
        iVar3 = 1;
      }
      else {
        iVar3 = (&(*local_14)[1].size)[iStack_38];
      }
      GStack_104.grafProcs = (QDProcsPtr)0x1c04ce;
      uVar4 = LMULU(uStack_30,iVar3 + uStack_34);
      iStack_3c = uVar4 + iStack_3c;
    }
  }
  uStack_4c = *(uint *)(&(*appAStack_20[0])->type + iStack_48 * 4);
  if ((*local_14)->rank == 0) {
    uStack_34 = 1;
  }
  else {
    uStack_34 = *(uint *)(&(*local_14)->type + iStack_48 * 4);
  }
  iStack_50 = uStack_34 - uStack_4c;
  if ((int)uStack_34 < (int)uStack_4c) {
    uStack_4c = uStack_34;
  }
  GStack_104.grafProcs = (QDProcsPtr)0x1c0544;
  uStack_4c = LMULS(iStack_44,uStack_4c);
  GStack_104.grafProcs = (QDProcsPtr)0x1c0554;
  iStack_50 = LMULS(iStack_44,iStack_50);
  pBStack_6c = (BitMap *)
               ((int)&(*appAStack_20[0])[1].size + (uint)(byte)((*appAStack_20[0])->rank << 2));
  pBStack_68 = (BitMap *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
  if (local_5c == 0) {
    if (iStack_3c < 0) {
      GStack_104.grafProcs = (QDProcsPtr)0x1c05c6;
      iVar3 = LMULS(-iStack_3c,iStack_44);
      pBStack_6c = (BitMap *)((int)&pBStack_6c->baseAddr + iVar3);
      iStack_3c = 0;
    }
    GStack_104.grafProcs = (QDProcsPtr)0x1c05da;
    iVar3 = LMULS(iStack_44,iStack_3c);
    pBStack_68 = (BitMap *)((int)&pBStack_68->baseAddr + iVar3);
    while (iStack_54 = iStack_54 + -1, iStack_54 != -1) {
      GStack_104.grafProcs = (QDProcsPtr)0x1c05fc;
      _BlockMove(pBStack_68,pBStack_6c,uStack_4c);
      pBStack_68 = (BitMap *)((int)&pBStack_68->baseAddr + uStack_4c);
      pBStack_6c = (BitMap *)((int)&pBStack_6c->baseAddr + uStack_4c);
      if (iStack_50 < 1) {
        pBStack_6c = (BitMap *)((int)pBStack_6c - iStack_50);
      }
      else {
        pBStack_68 = (BitMap *)((int)&pBStack_68->baseAddr + iStack_50);
      }
    }
    iStack_54 = -1;
  }
  else {
    if (iStack_3c < 0) {
      GStack_104.grafProcs = (QDProcsPtr)0x1c0644;
      uStack_60 = LMULS(-iStack_3c,iStack_44);
      iStack_3c = 0;
    }
    else {
      uStack_60 = 0;
    }
    GStack_104.grafProcs = (QDProcsPtr)0x1c0660;
    uStack_64 = LMULS(iStack_44,iStack_3c);
    while (iStack_54 = iStack_54 + -1, iStack_54 != -1) {
      uStack_30 = uStack_4c;
      while (uVar4 = uStack_64, uStack_30 = uStack_30 + -1, uStack_30 != -1) {
        uStack_64 = uStack_64 + 1;
        GStack_104.grafProcs = (QDProcsPtr)0x1c069c;
        iVar3 = GetBit(pBStack_68,uVar4);
        uVar4 = uStack_60;
        uStack_60 = uStack_60 + 1;
        GStack_104.grafProcs = (QDProcsPtr)0x1c06b0;
        SetBit(pBStack_6c,uVar4,iVar3);
      }
      if (iStack_50 < 1) {
        uStack_60 = uStack_60 - iStack_50;
      }
      else {
        uStack_64 = iStack_50 + uStack_64;
      }
      uStack_30 = 0xffffffff;
    }
  }
LAB_001c06d0:
  GStack_104.grafProcs = (QDProcsPtr)0x1c06d6;
  _HUnlock((Handle)local_10[0]);
  GStack_104.grafProcs = (QDProcsPtr)0x1c06dc;
  _HUnlock((Handle)local_14);
  GStack_104.grafProcs = (QDProcsPtr)0x1c06e2;
  _HUnlock((Handle)appAStack_20[0]);
  if (local_10[0] != local_18) {
    GStack_104.grafProcs = (QDProcsPtr)0x1c06f6;
    DisposeValue(local_10[0]);
  }
  if ((local_24 == errNone) && (appAStack_20[0] != (APLValueHandle)0x0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    GStack_104.grafProcs = (QDProcsPtr)0x1c0714;
    PopAndDispose();
    GStack_104.grafProcs = (QDProcsPtr)0x1c0718;
    PopAndDispose();
    GStack_104.grafProcs = (QDProcsPtr)0x1c0720;
    local_24 = PushValue(appAStack_20[0]);
  }
  return local_24;
}


// ==== PrimDyadicDrop @ 001c072c  size 1300  callers: jt_PrimDyadicDrop

/* ↓ [high; C2_prims] */

APLError __consulair PrimDyadicDrop(void)

{
  APLValue *pAVar1;
  byte bVar2;
  bool bVar3;
  APLError AVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  BitMap *bits;
  DivResult DVar9;
  uint uStack_68;
  uint uStack_64;
  int *piStack_60;
  BitMap *pBStack_5c;
  void *pvStack_58;
  int iStack_54;
  uint uStack_50;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  uint uStack_30;
  uint uStack_28;
  APLError local_24;
  APLValueHandle appAStack_20 [2];
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar4 = PeekValue(local_10,0);
  if ((AVar4 == errNone) && (AVar4 = PeekValue(&local_14,1), AVar4 == errNone)) {
    if ((*local_10[0])->rank < 2) {
      uVar5 = ValueCount(local_10[0]);
      if ((*local_14)->rank == uVar5) {
        local_18 = local_10[0];
        AVar4 = ObjToInteger(local_10);
        if (AVar4 == errNone) {
          _HLock((Handle)local_10[0]);
          pAVar1 = *local_10[0];
          bVar2 = (*local_10[0])->rank;
          uStack_28 = 1;
          iVar6 = ValueCount(local_10[0]);
          piStack_60 = (int *)((int)&pAVar1[1].size + (uint)(byte)(bVar2 << 2));
          for (iStack_34 = 0; iStack_34 < iVar6; iStack_34 = iStack_34 + 1) {
            iStack_38 = *piStack_60;
            if (iStack_38 < 0) {
              iStack_38 = -iStack_38;
            }
            iStack_38 = (&(*local_14)[1].size)[iStack_34] - iStack_38;
            if (iStack_38 < 0) {
              iStack_38 = 0;
            }
            uStack_28 = LMULS(iStack_38,uStack_28);
            piStack_60 = piStack_60 + 1;
          }
          uVar5 = (uint)(*local_14)->rank;
          if (uVar5 == 0) {
            gScalarExtent = 1;
          }
          else {
            gScalarExtent = iStack_38;
          }
          AVar4 = NewValue(appAStack_20,(char *)0x0,(*local_14)->type,(*local_14)->rank,uStack_28);
          if (AVar4 == errNone) {
            _HLock((Handle)local_14);
            _HLock((Handle)appAStack_20[0]);
            piStack_60 = (int *)((int)&(*local_10[0])[1].size +
                                (uint)(byte)((*local_10[0])->rank << 2));
            for (iStack_34 = 0; iStack_34 < iVar6; iStack_34 = iStack_34 + 1) {
              iStack_38 = *piStack_60;
              if (iStack_38 < 0) {
                iStack_38 = -iStack_38;
              }
              iStack_38 = (&(*local_14)[1].size)[iStack_34] - iStack_38;
              if (iStack_38 < 0) {
                iStack_38 = 0;
              }
              (&(*appAStack_20[0])[1].size)[iStack_34] = iStack_38;
              piStack_60 = piStack_60 + 1;
            }
            if (uStack_28 != 0) {
              pAVar1 = *local_10[0];
              uVar7 = (uint)(byte)((*local_10[0])->rank << 2);
              iStack_3c = 0;
              for (iStack_38 = 0; iStack_38 < (int)uVar5; iStack_38 = iStack_38 + 1) {
                uStack_30 = 1;
                iVar6 = iStack_38;
                while (iStack_34 = iVar6 + 1, iStack_34 < (int)uVar5) {
                  uStack_30 = LMULU(*(uint *)(&(*local_14)[1].flags + iVar6 * 4),uStack_30);
                  iVar6 = iStack_34;
                }
                if (*(int *)((int)&pAVar1[1].size + iStack_38 * 4 + uVar7) < 1) {
                  iVar6 = *(int *)((int)&pAVar1[1].size + iStack_38 * 4 + uVar7);
                }
                else {
                  iVar6 = 0;
                }
                iVar6 = LMULS(iVar6,uStack_30);
                iStack_3c = iVar6 + iStack_3c;
              }
              uVar7 = (uint)(short)(char)gElemSize[(*appAStack_20[0])->type];
              iVar6 = *(int *)(&(*appAStack_20[0])->type + uVar5 * 4);
              DVar9 = LDIVS(iVar6,uStack_28);
              iStack_54 = DVar9.quot;
              iVar6 = LMULS(uVar7,iVar6);
              if (1 < uVar5) {
                uStack_50 = LMULU((uint)(&(*appAStack_20[0])->name)[uVar5],uVar7);
              }
              bits = (BitMap *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
              pBStack_5c = (BitMap *)
                           ((int)&(*appAStack_20[0])[1].size +
                           (uint)(byte)((*appAStack_20[0])->rank << 2));
              if (((*appAStack_20[0])->type == tBits) || ((*appAStack_20[0])->type == tPictureBits))
              {
                uStack_68 = 0;
                uStack_64 = LMULS(uVar7,iStack_3c);
                while (iStack_54 = iStack_54 + -1, iStack_54 != -1) {
                  uStack_30 = iVar6;
                  while (uStack_30 = uStack_30 + -1, uStack_30 != -1) {
                    iVar8 = GetBit(bits,uStack_64);
                    SetBit(pBStack_5c,uStack_68,iVar8);
                    uStack_68 = uStack_68 + 1;
                    uStack_64 = uStack_64 + 1;
                  }
                }
              }
              else {
                iVar8 = LMULS(uVar7,iStack_3c);
                pvStack_58 = (void *)((int)&bits->baseAddr + iVar8);
                while (iStack_54 = iStack_54 + -1, iStack_54 != -1) {
                  _BlockMove(pvStack_58,pBStack_5c,iVar6);
                  pvStack_58 = (void *)(uStack_50 + iVar6 + (int)pvStack_58);
                  pBStack_5c = (BitMap *)((int)&pBStack_5c->baseAddr + iVar6);
                }
              }
            }
          }
          _HUnlock((Handle)local_10[0]);
          _HUnlock((Handle)local_14);
          _HUnlock((Handle)appAStack_20[0]);
          if (local_10[0] != local_18) {
            DisposeValue(local_10[0]);
          }
          if ((AVar4 == errNone) && (appAStack_20[0] != (APLValueHandle)0x0)) {
            bVar3 = true;
          }
          else {
            bVar3 = false;
          }
          if (bVar3) {
            PopAndDispose();
            PopAndDispose();
            AVar4 = PushValue(appAStack_20[0]);
          }
        }
      }
      else {
        AVar4 = errRank;
      }
    }
    else {
      AVar4 = errRank;
    }
  }
  return AVar4;
}


