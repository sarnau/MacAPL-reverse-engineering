// ==== PrimReshape @ 002a0000  size 1134  callers: jt_PrimReshape

/* S rho R (S = top of the value stack, R below). R tBits/tPictureBits -> ObjToByteBool first (stack
   rearranged).
    S rank <= 1 (errRank); tInt (negative -> errDomain), tByteBool, tBits or tPictureBits; tFloat ->
   errNotInThisVersion
    (even 2.0); other types errDomain. Result: NewValue(R's type, rank = (byte)count(S), 0), shape
   copied from S,
    total = product (LMULU; only a negative result -> errDomain), SetValueCount(total). Fill: n =
   min(total, count(R));
    while total > 0 { BlockMove(n * elemSize); total -= n } - the last pass copies a full n
   (overrun) and n = 0 never
    ends. A shallow copy (nested elements repeated and shared with R). R byte-bool or bits ->
   ObjToPackedBool;
    picture bits of rank 2 -> ObjToPictureBitmap. Pops S and R (PopAndDispose), pushes the result.
    */

APLError __consulair PrimReshape(void)

{
  APLValue *pAVar1;
  APLType AVar2;
  APLType AVar3;
  byte bVar4;
  APLValueHandle value;
  APLError AVar5;
  int iVar6;
  uint a;
  bool bVar7;
  uint n;
  uint total;
  uint i_or_chunkBytes;
  void *shapeCursor;
  void *dst;
  APLValueHandle result;
  APLValueHandle data;
  APLValueHandle shape;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar5 = PeekValue(&shape,0);
  if (AVar5 != errNone) {
    return AVar5;
  }
  AVar5 = PeekValue(&data,1);
  if (AVar5 != errNone) {
    return AVar5;
  }
  AVar2 = (*data)->type;
  if (AVar2 != tByteBool) {
    if ((AVar2 == tBits) || (AVar2 == tPictureBits)) {
      AVar5 = ObjToByteBool(&data);
      if (AVar5 != errNone) {
        return AVar5;
      }
      PopValue(&shape);
      PopAndDispose();
      PushValue(data);
      PushValue(shape);
    }
    else {
      AVar2 = tNone;
    }
  }
  pAVar1 = *shape;
  if (1 < pAVar1->rank) {
    return errRank;
  }
  AVar3 = pAVar1->type;
  bVar7 = AVar3 == tInt || AVar3 == tFloat;
  if (AVar3 != tInt && AVar3 != tFloat) {
    bVar7 = AVar3 == tByteBool;
  }
  if (!bVar7) {
    bVar7 = AVar3 == tBits;
  }
  if (!bVar7) {
    bVar7 = AVar3 == tPictureBits;
  }
  if (!bVar7) {
    return errDomain;
  }
  iVar6 = ValueCount(shape);
  AVar5 = NewValue(&result,(char *)0x0,(*data)->type,(byte)iVar6,0);
  if (AVar5 != errNone) {
    return AVar5;
  }
  shapeCursor = (void *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
  pAVar1 = *result;
  total = 1;
  if (AVar3 == tInt) {
    for (i_or_chunkBytes = 0; (int)i_or_chunkBytes < iVar6; i_or_chunkBytes = i_or_chunkBytes + 1) {
      if (*(int *)shapeCursor < 0) {
        DisposeValue(result);
        return errDomain;
      }
      (&pAVar1[1].size)[i_or_chunkBytes] = *(int *)shapeCursor;
      total = LMULU(*(uint *)shapeCursor,total);
      shapeCursor = (void *)((int)shapeCursor + 4);
    }
  }
  else {
    if (AVar3 == tFloat) {
      DisposeValue(result);
      return errNotInThisVersion;
    }
    if (AVar3 == tByteBool) {
      for (i_or_chunkBytes = 0; (int)i_or_chunkBytes < iVar6; i_or_chunkBytes = i_or_chunkBytes + 1)
      {
        bVar4 = *(byte *)shapeCursor;
        (&pAVar1[1].size)[i_or_chunkBytes] = (uint)bVar4;
        total = LMULU((uint)bVar4,total);
        shapeCursor = (void *)((int)shapeCursor + 1);
      }
    }
    else if ((AVar3 == tBits) || (AVar3 == tPictureBits)) {
      for (i_or_chunkBytes = 0; (int)i_or_chunkBytes < iVar6; i_or_chunkBytes = i_or_chunkBytes + 1)
      {
        a = GetBit(shapeCursor,i_or_chunkBytes);
        (&pAVar1[1].size)[i_or_chunkBytes] = a;
        total = LMULU(a,total);
      }
    }
  }
  if ((int)total < 0) {
    DisposeValue(result);
    return errDomain;
  }
  AVar5 = SetValueCount(result,total);
  if (AVar5 != errNone) {
    DisposeValue(result);
    return AVar5;
  }
  pAVar1 = *data;
  bVar4 = (*data)->rank;
  dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
  n = ValueCount(data);
  if ((int)total < (int)n) {
    n = total;
  }
  iVar6 = LMULS((int)(short)(char)gElemSize[(*data)->type],n);
  for (; value = result, 0 < (int)total; total = total - n) {
    _BlockMove((void *)((int)&pAVar1[1].size + (uint)(byte)(bVar4 << 2)),dst,iVar6);
    dst = (void *)(iVar6 + (int)dst);
  }
  if ((AVar2 != tByteBool) && (AVar2 != tBits)) {
    if (AVar2 != tPictureBits) goto LAB_002a045c;
    if ((*result)->rank == 2) {
      AVar5 = ObjToPictureBitmap(&result);
      if (AVar5 != errNone) {
        return AVar5;
      }
      DisposeValue(value);
      goto LAB_002a045c;
    }
  }
  AVar5 = ObjToPackedBool(&result);
  if (AVar5 != errNone) {
    return AVar5;
  }
  DisposeValue(value);
LAB_002a045c:
  PopAndDispose();
  PopAndDispose();
  PushValue(result);
  return errNone;
}


// ==== PrimShape @ 002a0472  size 198  callers: PrimShape

/* monadic ⍴ [high; C2_prims] */

APLError __consulair PrimShape(void)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  uint count;
  APLError AVar3;
  int local_28;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar3 = PeekValue(local_10,0);
  if (AVar3 == errNone) {
    count = (uint)(*local_10[0])->rank;
    AVar3 = NewValue(&local_14,(char *)0x0,tInt,1,count);
    if (AVar3 == errNone) {
      pAVar1 = *local_10[0];
      pAVar2 = *local_14;
      for (local_28 = 0; local_28 < (int)count; local_28 = local_28 + 1) {
        *(int *)(&pAVar2[1].flags + local_28 * 4) = (&pAVar1[1].size)[local_28];
      }
      pAVar2[1].size = count;
      PopAndDispose();
      PushValue(local_14);
    }
  }
  return AVar3;
}


