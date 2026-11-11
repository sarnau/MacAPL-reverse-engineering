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
  APLType AVar1;
  byte bVar2;
  bool bVar3;
  APLValue *pAVar4;
  APLError AVar5;
  uint cnt;
  int iVar6;
  int iVar7;
  int *piStack_74;
  int *piStack_70;
  uint uStack_64;
  int iStack_60;
  uint uStack_5c;
  uint uStack_58;
  int iStack_54;
  uint uStack_4c;
  APLError local_3c;
  void *pvStack_38;
  APLValue *pAStack_34;
  APLValue *pAStack_30;
  APLValue *pAStack_2c;
  APLValue *pAStack_28;
  APLValue *pAStack_24;
  APLValueHandle ppAStack_20;
  APLValueHandle ppAStack_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle appAStack_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(appAStack_10 + 3);
  AVar5 = PeekValue(&local_14,0);
  if (AVar5 != errNone) {
    return AVar5;
  }
  AVar1 = (*local_14)->type;
  if (AVar1 != tByteBool) {
    if (AVar1 == tPict) {
      AVar5 = ObjToPackedBool(&local_14);
      if (AVar5 != errNone) {
        return AVar5;
      }
      PopAndDispose();
      PushValue(local_14);
    }
    else if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
      AVar1 = tNone;
      goto LAB_001500ba;
    }
    AVar5 = ObjToByteBool(&local_14);
    if (AVar5 != errNone) {
      return AVar5;
    }
    PopAndDispose();
    PushValue(local_14);
  }
LAB_001500ba:
  _HLock((Handle)local_14);
  pAStack_28 = *local_14;
  AVar5 = PeekValue(appAStack_10,1);
  if (AVar5 != errNone) {
    return AVar5;
  }
  _HLock((Handle)appAStack_10[0]);
  pAStack_24 = *appAStack_10[0];
  if (pAStack_28->rank == 0) {
LAB_00150102:
    local_3c = errRank;
LAB_0015010a:
    _HUnlock((Handle)local_14);
    _HUnlock((Handle)appAStack_10[0]);
    return local_3c;
  }
  cnt = (uint)(short)(char)gElemSize[pAStack_28->type];
  if (pAStack_24->type == tNested) {
    if (pAStack_24->rank != 1) {
      local_3c = errDomain;
      goto LAB_0015010a;
    }
    uStack_4c = pAStack_24[1].size;
    if (pAStack_28->rank != uStack_4c) {
      local_3c = errRank;
      goto LAB_0015010a;
    }
    iVar6 = LMULS(0x14,uStack_4c);
    piStack_70 = (int *)_NewPtr(iVar6);
    if (piStack_70 == (int *)0x0) {
      local_3c = errWSFull;
      goto LAB_0015010a;
    }
    uStack_5c = 1;
    bVar2 = 0;
    ElementPtr(pAStack_24,&pAStack_30,uStack_4c - 1);
    iStack_54 = uStack_4c - 1;
    iVar6 = LMULS(iStack_54,0x14);
    piStack_74 = (int *)(iVar6 + (int)piStack_70);
    uStack_64 = cnt;
    for (; -1 < iStack_54; iStack_54 = iStack_54 + -1) {
      ppAStack_1c = (APLValueHandle)pAStack_30->size;
      piStack_74[3] = (int)ppAStack_1c;
      if (ppAStack_1c == (APLValueHandle)0x0) {
        *piStack_74 = 0;
        uStack_58 = (&pAStack_28[1].size)[iStack_54];
        bVar2 = bVar2 + 1;
      }
      else {
        local_3c = ObjToInteger(&ppAStack_1c);
        if (local_3c != errNone) {
          _DisposePtr((Ptr)piStack_70);
          goto LAB_0015010a;
        }
        _HLock((Handle)ppAStack_1c);
        *piStack_74 = (int)&(*ppAStack_1c)[1].size + (uint)(byte)((*ppAStack_1c)->rank << 2);
        uStack_58 = ValueCount(ppAStack_1c);
        bVar2 = (*ppAStack_1c)->rank + bVar2;
      }
      piStack_74[4] = uStack_64;
      uStack_64 = LMULU((&pAStack_28[1].size)[iStack_54],uStack_64);
      piStack_74[2] = 0;
      piStack_74[1] = uStack_58;
      uStack_5c = LMULS(uStack_58,uStack_5c);
      pAStack_30 = (APLValue *)&pAStack_30[-1].type;
      piStack_74 = piStack_74 + -5;
    }
  }
  else {
    uStack_4c = 1;
    if (pAStack_28->rank != 1) goto LAB_00150102;
    piStack_70 = (int *)_NewPtr(0x14);
    if (piStack_70 == (int *)0x0) {
      local_3c = errWSFull;
      goto LAB_0015010a;
    }
    pAStack_28 = *local_14;
    _HUnlock((Handle)appAStack_10[0]);
    AVar5 = ObjToInteger(appAStack_10);
    if (AVar5 != errNone) {
      _DisposePtr((Ptr)piStack_70);
      local_3c = errDomain;
      goto LAB_0015010a;
    }
    _HLock((Handle)appAStack_10[0]);
    pAStack_24 = *appAStack_10[0];
    piStack_70[3] = (int)appAStack_10[0];
    *piStack_70 = (int)&pAStack_24[1].size + (uint)(byte)(pAStack_24->rank << 2);
    piStack_70[4] = cnt;
    bVar2 = pAStack_24->rank;
    uStack_5c = ValueCount(appAStack_10[0]);
    piStack_70[1] = uStack_5c;
    piStack_70[2] = 0;
  }
  AVar5 = NewValue(&ppAStack_18,(char *)0x0,pAStack_28->type,bVar2,uStack_5c);
  if (AVar5 != errNone) {
    _DisposePtr((Ptr)piStack_70);
    return AVar5;
  }
  _HLock((Handle)ppAStack_18);
  pAStack_2c = *ppAStack_18;
  iStack_60 = ValueCount(local_14);
  pAStack_30 = (APLValue *)((int)&pAStack_2c[1].size + (uint)(byte)(pAStack_2c->rank << 2));
  bVar2 = pAStack_28->rank;
  pAVar4 = pAStack_28 + 1;
  iVar6 = gTasks[gCurTask].quadIO;
  if (iVar6 == 0) {
    iStack_60 = iStack_60 + -1;
  }
  while (uStack_5c = uStack_5c - 1, uStack_5c != 0xffffffff) {
    piStack_74 = piStack_70;
    pvStack_38 = (void *)((int)&pAVar4->size + (uint)(byte)(bVar2 << 2));
    for (iStack_54 = 0; iStack_54 < (int)uStack_4c; iStack_54 = iStack_54 + 1) {
      if (*piStack_74 == 0) {
        uStack_58 = piStack_74[2];
      }
      else {
        uStack_58 = *(int *)(piStack_74[2] * 4 + *piStack_74) - iVar6;
        if (((int)uStack_58 < 0) || (iStack_60 < (int)uStack_58)) {
          bVar3 = true;
        }
        else {
          bVar3 = false;
        }
        if (bVar3) {
          local_3c = errIndex;
          goto LAB_00150700;
        }
      }
      iVar7 = LMULS(piStack_74[4],uStack_58);
      pvStack_38 = (void *)(iVar7 + (int)pvStack_38);
      piStack_74 = piStack_74 + 5;
    }
    _BlockMove(pvStack_38,pAStack_30,cnt);
    pAStack_30 = (APLValue *)((int)&pAStack_30->size + cnt);
    iVar7 = LMULS(uStack_4c - 1,0x14);
    iStack_54 = 0;
    for (piStack_74 = (int *)(iVar7 + (int)piStack_70);
        (iStack_54 < (int)uStack_4c &&
        (*(int *)((int)piStack_74 + 8) = *(int *)((int)piStack_74 + 8) + 1,
        *(int *)((int)piStack_74 + 4) <= *(int *)((int)piStack_74 + 8)));
        piStack_74 = (int *)((int)piStack_74 + -0x14)) {
      *(undefined4 *)((int)piStack_74 + 8) = 0;
      iStack_54 = iStack_54 + 1;
    }
  }
  pAStack_34 = *ppAStack_18 + 1;
  piStack_74 = piStack_70;
  for (iStack_54 = 0; iStack_54 < (int)uStack_4c; iStack_54 = iStack_54 + 1) {
    if (piStack_74[3] == 0) {
      pAStack_30 = (APLValue *)(piStack_74 + 1);
      uStack_58 = 4;
    }
    else {
      pAStack_24 = *(APLValue **)piStack_74[3];
      pAStack_30 = pAStack_24 + 1;
      uStack_58 = (uint)(byte)(pAStack_24->rank << 2);
    }
    _BlockMove(pAStack_30,pAStack_34,uStack_58);
    piStack_74 = piStack_74 + 5;
    pAStack_34 = (APLValue *)((int)&pAStack_34->size + uStack_58);
  }
  ppAStack_20 = ppAStack_18;
  if (AVar1 == tByteBool) {
LAB_0015068a:
    local_3c = ObjToPackedBool(&ppAStack_18);
    if (local_3c != errNone) goto LAB_00150700;
    DisposeValue(ppAStack_20);
  }
  else if (AVar1 == tPict) {
LAB_001506b0:
    if ((*ppAStack_18)->rank != 2) goto LAB_0015068a;
    local_3c = ObjToPictureBitmap(&ppAStack_18);
    if (local_3c != errNone) goto LAB_00150700;
    DisposeValue(ppAStack_20);
  }
  else {
    if (AVar1 == tBits) goto LAB_0015068a;
    if (AVar1 == tPictureBits) goto LAB_001506b0;
  }
  local_3c = errNone;
LAB_00150700:
  piStack_74 = piStack_70;
  for (iStack_54 = 0; iStack_54 < (int)uStack_4c; iStack_54 = iStack_54 + 1) {
    ppAStack_1c = (APLValueHandle)piStack_74[3];
    if (ppAStack_1c != (APLValueHandle)0x0) {
      _HUnlock((Handle)ppAStack_1c);
    }
    piStack_74 = piStack_74 + 5;
  }
  _HUnlock((Handle)local_14);
  _HUnlock((Handle)appAStack_10[0]);
  _HUnlock((Handle)ppAStack_18);
  _DisposePtr((Ptr)piStack_70);
  if (local_3c == errNone) {
    PopAndDispose();
    PopAndDispose();
    PushValue(ppAStack_18);
  }
  return local_3c;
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
  uint uStack_90;
  uint uStack_8c;
  uint uStack_88;
  int local_84;
  uint uStack_7c;
  int iStack_78;
  uint uStack_74;
  int iStack_70;
  uint uStack_6c;
  int iStack_68;
  uint uStack_60;
  APLError local_50;
  BitMap *pBStack_4c;
  BitMap *pBStack_48;
  APLValue *pAStack_44;
  APLValue *pAStack_40;
  APLValue *pAStack_3c;
  APLValue *pAStack_38;
  APLValue *pAStack_34;
  APLValueHandle local_30;
  APLValueHandle local_2c;
  APLValueHandle ppAStack_28;
  APLValueHandle local_24;
  APLValueHandle ppAStack_20;
  APLValueHandle local_1c;
  APLValueHandle ppAStack_18;
  char *local_14;
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if ((n1 == 1) && ((*str0 == -0x4e || (*str0 == -0x3e)))) {
    return errIndex;
  }
  local_14 = str0;
  local_10 = n1;
  AVar4 = LookupName((HandleVectorHandle)0x0,str0,n1,&local_1c,(SymbolTableHandle *)0x0,(int *)0x0);
  if (AVar4 != errNone) {
    return AVar4;
  }
  if (((*local_1c)->sysId != sidNone) && (AVar4 = CallSystemName(local_1c,0), AVar4 != errNone)) {
    return AVar4;
  }
  AVar4 = PeekValue(&ppAStack_18,0);
  if (AVar4 != errNone) {
    return AVar4;
  }
  AVar4 = PeekValue(&local_24,1);
  if (AVar4 != errNone) {
    return AVar4;
  }
  local_2c = local_24;
  local_30 = local_1c;
  if ((*local_1c)->type != (*local_24)->type) {
    AVar2 = (*local_1c)->type;
    if (AVar2 == tInt) {
      AVar2 = (*local_24)->type;
      if (AVar2 == tFloat) {
        AVar4 = IntToFloatInPlace(local_1c);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
      else {
        if (((AVar2 != tByteBool) && (AVar2 != tBits)) && (AVar2 != tPictureBits)) {
          return errDomain;
        }
        AVar4 = ObjToInteger(&local_24);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
    }
    else if (AVar2 == tFloat) {
      AVar2 = (*local_24)->type;
      if (((AVar2 != tInt) && (AVar2 != tByteBool)) && ((AVar2 != tBits && (AVar2 != tPictureBits)))
         ) {
        return errDomain;
      }
      AVar4 = ObjToFloatInPlace(&local_24);
      if (AVar4 != errNone) {
        return AVar4;
      }
    }
    else if (AVar2 == tByteBool) {
      AVar2 = (*local_24)->type;
      if (AVar2 == tInt) {
        AVar4 = ByteBoolToIntInPlace((Handle)local_1c);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
      else if (AVar2 == tFloat) {
        AVar4 = ByteBoolToFloatInPlace(local_1c);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
      else {
        if ((AVar2 != tBits) && (AVar2 != tPictureBits)) {
          return errDomain;
        }
        AVar4 = ObjToByteBool(&local_24);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
    }
    else {
      if ((AVar2 != tBits) && (AVar2 != tPictureBits)) {
        return errDomain;
      }
      AVar2 = (*local_24)->type;
      if (AVar2 == tInt) {
        local_50 = ObjToPackedBool(&local_24);
        if (local_50 == errDomain) {
          local_50 = PackedBoolToIntInPlace((Handle)local_1c);
        }
        if (local_50 != errNone) {
          return local_50;
        }
      }
      else if (AVar2 == tFloat) {
        local_50 = ObjToPackedBool(&local_24);
        if (local_50 == errDomain) {
          local_50 = PackedBoolToFloatInPlace((Handle)local_1c);
        }
        if (local_50 != errNone) {
          return local_50;
        }
      }
      else {
        if (AVar2 != tByteBool) {
          return errDomain;
        }
        AVar4 = ObjToPackedBool(&local_24);
        if (AVar4 != errNone) {
          return AVar4;
        }
      }
    }
  }
  if (((*local_24)->type == tBits) || ((*local_24)->type == tPictureBits)) {
    local_84 = -1;
  }
  else {
    local_84 = 0;
  }
  _HLock((Handle)local_1c);
  pAStack_38 = *local_1c;
  _HLock((Handle)ppAStack_18);
  pAStack_34 = *ppAStack_18;
  _HLock((Handle)local_24);
  pAVar1 = *local_24;
  bVar7 = (*local_24)->rank << 2;
  pBStack_4c = (BitMap *)((int)&pAVar1[1].size + (uint)bVar7);
  iStack_70 = (int)(short)(char)gElemSize[(*local_24)->type];
  if (pAStack_38->rank != 0) {
    cnt = (uint)(short)(char)gElemSize[pAStack_38->type];
    if (pAStack_34->type == tNested) {
      if (pAStack_34->rank == 1) {
        uStack_60 = pAStack_34[1].size;
        if (pAStack_38->rank == uStack_60) {
          iVar5 = LMULS(0x14,uStack_60);
          p = (int *)_NewPtr(iVar5);
          if (p != (int *)0x0) {
            uStack_74 = 1;
            bVar8 = 0;
            ElementPtr(pAStack_34,&pAStack_40,uStack_60 - 1);
            iStack_68 = uStack_60 - 1;
            iVar5 = LMULS(iStack_68,0x14);
            piVar11 = (int *)(iVar5 + (int)p);
            gScalarExtent = -1;
            uStack_7c = cnt;
            for (; -1 < iStack_68; iStack_68 = iStack_68 + -1) {
              ppAStack_28 = (APLValueHandle)pAStack_40->size;
              piVar11[3] = (int)ppAStack_28;
              if (ppAStack_28 == (APLValueHandle)0x0) {
                *piVar11 = 0;
                uStack_6c = (&pAStack_38[1].size)[iStack_68];
                bVar8 = bVar8 + 1;
              }
              else {
                local_50 = ObjToInteger(&ppAStack_28);
                if (local_50 != errNone) {
                  _DisposePtr((Ptr)p);
                  goto LAB_00150efc;
                }
                _HLock((Handle)ppAStack_28);
                *piVar11 = (int)&(*ppAStack_28)[1].size + (uint)(byte)((*ppAStack_28)->rank << 2);
                uStack_6c = ValueCount(ppAStack_28);
                bVar8 = (*ppAStack_28)->rank + bVar8;
              }
              piVar11[4] = uStack_7c;
              uStack_7c = LMULU((&pAStack_38[1].size)[iStack_68],uStack_7c);
              piVar11[2] = 0;
              piVar11[1] = uStack_6c;
              uStack_74 = LMULS(uStack_6c,uStack_74);
              pAStack_40 = (APLValue *)&pAStack_40[-1].type;
              piVar11 = piVar11 + -5;
            }
            if (0x7fffffff < gScalarExtent) {
              gScalarExtent = uStack_6c;
            }
            goto LAB_00151274;
          }
          local_50 = errWSFull;
        }
        else {
          local_50 = errRank;
        }
      }
      else {
        local_50 = errDomain;
      }
      goto LAB_00150efc;
    }
    uStack_60 = 1;
    if (pAStack_38->rank == 1) {
      p = (int *)_NewPtr(0x14);
      if (p == (int *)0x0) {
        local_50 = errWSFull;
      }
      else {
        pAStack_38 = *local_1c;
        _HUnlock((Handle)ppAStack_18);
        AVar4 = ObjToInteger(&ppAStack_18);
        if (AVar4 == errNone) {
          _HLock((Handle)ppAStack_18);
          pAStack_34 = *ppAStack_18;
          p[3] = (int)ppAStack_18;
          *p = (int)&pAStack_34[1].size + (uint)(byte)(pAStack_34->rank << 2);
          p[4] = cnt;
          bVar8 = pAStack_34->rank;
          gScalarExtent = ValueCount(ppAStack_18);
          p[1] = gScalarExtent;
          p[2] = 0;
          uStack_74 = gScalarExtent;
LAB_00151274:
          iVar5 = ValueCount(local_24);
          if (iVar5 == 1) {
            iStack_70 = 0;
          }
          else {
            uVar6 = ValueCount(local_24);
            if (uVar6 != uStack_74) {
              _DisposePtr((Ptr)p);
              return errLength;
            }
          }
          AVar4 = NewValue(&ppAStack_20,(char *)0x0,pAStack_38->type,bVar8,uStack_74);
          if (AVar4 != errNone) {
            _DisposePtr((Ptr)p);
            return AVar4;
          }
          _HLock((Handle)ppAStack_20);
          pAStack_3c = *ppAStack_20;
          iStack_78 = ValueCount(local_1c);
          bVar8 = pAStack_3c->rank << 2;
          pAStack_40 = (APLValue *)((int)&pAStack_3c[1].size + (uint)bVar8);
          bVar9 = pAStack_38->rank << 2;
          bits = (BitMap *)((int)&pAStack_38[1].size + (uint)bVar9);
          iVar5 = gTasks[gCurTask].quadIO;
          if (iVar5 == 0) {
            iStack_78 = iStack_78 + -1;
          }
          if (local_84 == 0) {
            while (uStack_74 = uStack_74 - 1, uStack_74 != 0xffffffff) {
              piVar11 = p;
              pBStack_48 = bits;
              for (iStack_68 = 0; iStack_68 < (int)uStack_60; iStack_68 = iStack_68 + 1) {
                if (*piVar11 == 0) {
                  uStack_6c = piVar11[2];
                }
                else {
                  uStack_6c = *(int *)(piVar11[2] * 4 + *piVar11) - iVar5;
                  if (((int)uStack_6c < 0) || (iStack_78 < (int)uStack_6c)) {
                    bVar3 = true;
                  }
                  else {
                    bVar3 = false;
                  }
                  if (bVar3) {
                    local_50 = errIndex;
                    goto LAB_0015176a;
                  }
                }
                iVar10 = LMULS(piVar11[4],uStack_6c);
                pBStack_48 = (BitMap *)((int)&pBStack_48->baseAddr + iVar10);
                piVar11 = piVar11 + 5;
              }
              _BlockMove(pBStack_4c,pAStack_40,cnt);
              _BlockMove(pBStack_4c,pBStack_48,cnt);
              pBStack_4c = (BitMap *)((int)&pBStack_4c->baseAddr + iStack_70);
              pAStack_40 = (APLValue *)((int)&pAStack_40->size + cnt);
              iVar10 = LMULS(uStack_60 - 1,0x14);
              iStack_68 = 0;
              for (iVar10 = iVar10 + (int)p;
                  (iStack_68 < (int)uStack_60 &&
                  (*(int *)(iVar10 + 8) = *(int *)(iVar10 + 8) + 1,
                  *(int *)(iVar10 + 4) <= *(int *)(iVar10 + 8))); iVar10 = iVar10 + -0x14) {
                *(undefined4 *)(iVar10 + 8) = 0;
                iStack_68 = iStack_68 + 1;
              }
            }
          }
          else {
            bits->baseAddr = (Ptr)((int)&pAStack_38[1].sysId + (uint)bVar9);
            pAStack_40->size = (int)((int)&pAStack_3c[1].sysId + (uint)bVar8);
            pBStack_4c->baseAddr = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar7);
            uStack_90 = 0;
            uStack_8c = 0;
            while (uStack_74 = uStack_74 - 1, uStack_74 != 0xffffffff) {
              uStack_88 = 0;
              piVar11 = p;
              for (iStack_68 = 0; iStack_68 < (int)uStack_60; iStack_68 = iStack_68 + 1) {
                if (*piVar11 == 0) {
                  uStack_6c = piVar11[2];
                }
                else {
                  uStack_6c = *(int *)(piVar11[2] * 4 + *piVar11) - iVar5;
                  if (((int)uStack_6c < 0) || (iStack_78 < (int)uStack_6c)) {
                    bVar3 = true;
                  }
                  else {
                    bVar3 = false;
                  }
                  if (bVar3) {
                    local_50 = errIndex;
                    goto LAB_0015176a;
                  }
                }
                iVar10 = LMULS(piVar11[4],uStack_6c);
                uStack_88 = iVar10 + uStack_88;
                piVar11 = piVar11 + 5;
              }
              iVar10 = GetBit(pBStack_4c,uStack_90);
              SetBit((BitMap *)pAStack_40,uStack_8c,iVar10);
              SetBit(bits,uStack_88,iVar10);
              uStack_90 = iStack_70 + uStack_90;
              uStack_8c = uStack_8c + 1;
              iVar10 = LMULS(uStack_60 - 1,0x14);
              iStack_68 = 0;
              for (iVar10 = iVar10 + (int)p;
                  (iStack_68 < (int)uStack_60 &&
                  (*(int *)(iVar10 + 8) = *(int *)(iVar10 + 8) + 1,
                  *(int *)(iVar10 + 4) <= *(int *)(iVar10 + 8))); iVar10 = iVar10 + -0x14) {
                *(undefined4 *)(iVar10 + 8) = 0;
                iStack_68 = iStack_68 + 1;
              }
            }
          }
          pAStack_44 = *ppAStack_20 + 1;
          piVar11 = p;
          for (iStack_68 = 0; iStack_68 < (int)uStack_60; iStack_68 = iStack_68 + 1) {
            if (piVar11[3] == 0) {
              pAStack_40 = (APLValue *)(piVar11 + 1);
              uStack_6c = 4;
            }
            else {
              pAStack_34 = *(APLValue **)piVar11[3];
              pAStack_40 = pAStack_34 + 1;
              uStack_6c = (uint)(byte)(pAStack_34->rank << 2);
            }
            _BlockMove(pAStack_40,pAStack_44,uStack_6c);
            piVar11 = piVar11 + 5;
            pAStack_44 = (APLValue *)((int)&pAStack_44->size + uStack_6c);
          }
          if (local_1c == gPictBitmap) {
            if (((*local_1c)->type == tBits) || ((*local_1c)->type == tPictureBits)) {
              _SetPort(&gPictWindow->port);
              _InvalRect(&gPictWindowRec.port.portRect);
            }
            else {
              _CloseWindow(gPictWindow);
              gPictBitmap = (APLValueHandle)0x0;
              gPictWindow = (WindowPtr)0x0;
            }
          }
          if (((*local_1c)->sysId == sidNone) ||
             (local_50 = CallSystemName(local_1c,1), local_50 == errNone)) {
            local_50 = errNone;
          }
LAB_0015176a:
          piVar11 = p;
          for (iStack_68 = 0; iStack_68 < (int)uStack_60; iStack_68 = iStack_68 + 1) {
            ppAStack_28 = (APLValueHandle)piVar11[3];
            if (ppAStack_28 != (APLValueHandle)0x0) {
              _HUnlock((Handle)ppAStack_28);
            }
            piVar11 = piVar11 + 5;
          }
          _HUnlock((Handle)local_1c);
          _HUnlock((Handle)ppAStack_18);
          _HUnlock((Handle)ppAStack_20);
          _HUnlock((Handle)local_24);
          _DisposePtr((Ptr)p);
          if (local_2c != local_24) {
            DisposeValue(local_24);
          }
          if (local_50 == errNone) {
            if (((*ppAStack_20)->sysId != sidNone) &&
               (local_50 = CallSystemName(ppAStack_20,1), local_50 != errNone)) {
              DisposeValue(ppAStack_20);
              return local_50;
            }
            PopAndDispose();
            PopAndDispose();
            PushValue(ppAStack_20);
          }
          return local_50;
        }
        _DisposePtr((Ptr)p);
        local_50 = errDomain;
      }
      goto LAB_00150efc;
    }
  }
  local_50 = errRank;
LAB_00150efc:
  _HUnlock((Handle)local_1c);
  _HUnlock((Handle)ppAStack_18);
  _HUnlock((Handle)local_24);
  if (local_2c != local_24) {
    DisposeValue(local_24);
  }
  return local_50;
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
  APLError local_24;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar3 = PeekValue(local_10,0);
  if ((AVar3 == errNone) && (AVar3 = PeekValue(&local_14,1), AVar3 == errNone)) {
    pAVar1 = *local_14;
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
      local_18 = local_14;
      iVar4 = ValueCount(local_14);
      SetValueCount(local_14,iVar4 + 1);
      pAVar1 = *local_14;
      bVar6 = pAVar1->rank << 2;
      src = (undefined4 *)((int)&pAVar1[1].size + (uint)bVar6);
      _BlockMove(src,&pAVar1[1].flags + bVar6,iVar4 << 2);
      pAVar1[1].size = iVar4 + 1;
      ObjDeepCopy(local_10);
      *src = local_10[0];
      PopValue(local_10);
    }
    else {
      AVar5 = NewValue(&local_18,(char *)0x0,tNested,1,2);
      if (AVar5 != errNone) {
        return AVar5;
      }
      pAVar1 = *local_18;
      pAVar1[1].size = 2;
      ObjDeepCopy(local_10);
      ObjDeepCopy(&local_14);
      *(APLValueHandle *)&pAVar1[1].flags = local_10[0];
      pAVar1[1].name = (Handle)local_14;
      PopValue(local_10);
      PopValue(&local_14);
      AVar3 = PushValue(local_18);
    }
  }
  return AVar3;
}


// ==== PrimBranch @ 00151a24  size 438  callers: PrimBranch

/* →B [high; B_objects] */

APLError __consulair PrimBranch(void)

{
  int iVar1;
  byte bVar2;
  APLValueHandle local_18;
  int local_14;
  APLError local_10;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  local_10 = PopValue(&local_18);
  if ((local_10 == errNone) && (iVar1 = ValueCount(local_18), iVar1 != 0)) {
    local_10 = PeekExec(&gCurItem,0);
    local_10 = ObjToInteger(&local_18);
    if (local_10 == errNone) {
      if (gCurItem.code == ecImmediate) {
        local_10 = PeekExec(&gCurItem,1);
        if (local_10 == errInternalStack) {
          return errNone;
        }
        if (local_10 != errNone) {
          return local_10;
        }
        if (gCurItem.code < ecFirstLine) {
          return errNone;
        }
        if (-1 < gCurItem.pos.n) {
          return errNone;
        }
        local_10 = PopExec(&gCurItem);
        local_10 = PeekExec(&gCurItem,0);
        gCurItem.pos.n = 0;
      }
      else {
        local_10 = errNone;
        if (gCurItem.code < ecCallPending) {
          return errNone;
        }
      }
      _HLock((Handle)local_18);
      bVar2 = (*local_18)->rank << 2;
      local_14 = *(int *)((int)&(*local_18)[1].size + (uint)bVar2);
      gCurItem.code = *(ExecCode *)((int)&(*local_18)[1].size + bVar2 + 2);
      _HUnlock((Handle)local_18);
      gCurItem.a = 1;
      local_10 = PokeExec(&gCurItem,0);
      if (local_10 == errNone) {
        gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_NO_RESULT_DISPLAY;
        local_10 = PeekExec(&gCurItem,1);
        if ((*(byte *)(**(int **)(&(*gCurItem.handle)[1].flags + local_14 * 4) + 5) & 8) != 0) {
          local_10 = errStopPoint;
        }
      }
    }
  }
  return local_10;
}


// ==== NakedBranchUnwind @ 00151bda  size 282  callers: InterpStep,NakedBranchUnwind

/* bare → [medium; B_objects] */

APLError __consulair NakedBranchUnwind(void)

{
  APLError AVar1;
  APLError AVar2;
  APLError local_10;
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
        local_10 = PeekExec(&gCurItem,1);
        if (local_10 != errNone) {
          return local_10;
        }
        do {
          if (gTasks[gCurTask].valueDepth <= (short)(char)gCurItem.a) {
            return local_10;
          }
          local_10 = PopAndDispose();
        } while (local_10 == errNone);
        return local_10;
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


