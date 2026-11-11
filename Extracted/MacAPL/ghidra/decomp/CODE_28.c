// ==== PrimDyadicTake @ 001c0000  size 1802  callers: jt_PrimDyadicTake

/* A take B: A (depth 0) must be rank <= 1 with one count per axis of B (errRank); counts via
   ObjToInteger (negative
    floats rejected, see ObjToInteger); |count| per axis, a negative count takes from the end;
   over-take fills with
    blanks (char) or 0; bits/pict handled as bitmaps.
    BUG: for bitmaps the over-take fill uses a GrafPort at A6-$100..-$95, below the link -$94 frame,
   so the
    OpenPort/SetPortBits/EraseRect/ClosePort calls ($1C03BA-$1C03D0) push onto the port while
   QuickDraw uses it.
    The stride loop ($1C0470) reads B's shape[j] without a rank-0 guard. */

APLError __consulair PrimDyadicTake(void)

{
  APLValue *pAVar1;
  bool bVar2;
  APLError AVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  byte bVar8;
  int iVar7;
  uint uVar9;
  uint cnt;
  int iVar10;
  BitMap *bits;
  GrafPort port;
  int *counts;
  void *dst;
  void *src;
  uint srcBit;
  uint dstBit;
  int isBits;
  uint rightRank;
  int rows;
  int gap;
  uint rowBytes;
  int resultRank;
  int elemSize;
  int leftCount;
  int len_or_offset;
  int n_or_axis;
  uint i;
  uint stride;
  uint resultCount;
  APLError err;
  APLValueHandle result;
  APLValueHandle leftOrig;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  isBits = 0;
  port.grafProcs = (QDProcsPtr)0x1c0018;
  AVar3 = PeekValue(&left,0);
  if (AVar3 != errNone) {
    return AVar3;
  }
  port.grafProcs = (QDProcsPtr)0x1c0038;
  AVar3 = PeekValue(&right,1);
  if (AVar3 != errNone) {
    return AVar3;
  }
  if (1 < (*left)->rank) {
    return errRank;
  }
  bVar8 = (*right)->rank;
  port.grafProcs = (QDProcsPtr)0x1c007a;
  iVar4 = ValueCount(right);
  if (1 < iVar4) {
    port.grafProcs = (QDProcsPtr)0x1c008c;
    uVar5 = ValueCount(left);
    if (uVar5 != bVar8) {
      return errRank;
    }
  }
  leftOrig = left;
  port.grafProcs = (QDProcsPtr)0x1c00a8;
  AVar3 = ObjToInteger(&left);
  if (AVar3 != errNone) {
    return AVar3;
  }
  port.grafProcs = (QDProcsPtr)0x1c00c2;
  _HLock((Handle)left);
  pAVar1 = *left;
  uVar5 = (uint)(byte)((*left)->rank << 2);
  resultCount = 1;
  port.grafProcs = (QDProcsPtr)0x1c00fa;
  iVar4 = ValueCount(left);
  for (i = 0; (int)i < iVar4; i = i + 1) {
    n_or_axis = *(int *)((int)&pAVar1[1].size + i * 4 + uVar5);
    if (n_or_axis < 0) {
      n_or_axis = -n_or_axis;
    }
    port.grafProcs = (QDProcsPtr)0x1c013c;
    resultCount = LMULS(n_or_axis,resultCount);
  }
  rows = 1;
  for (i = 0; (int)i < (int)(bVar8 - 1); i = i + 1) {
    n_or_axis = *(int *)((int)&pAVar1[1].size + i * 4 + uVar5);
    if (n_or_axis < 0) {
      n_or_axis = -n_or_axis;
    }
    if ((*right)->rank == 0) {
      iVar4 = 1;
    }
    else {
      iVar4 = (&(*right)[1].size)[i];
    }
    if (iVar4 < n_or_axis) {
      n_or_axis = iVar4;
    }
    port.grafProcs = (QDProcsPtr)0x1c01c4;
    rows = LMULS(n_or_axis,rows);
  }
  port.grafProcs = (QDProcsPtr)0x1c01d6;
  iVar4 = ValueCount(left);
  if (iVar4 == 0) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = *(int *)(&pAVar1->type + iVar4 * 4 + uVar5);
    if (gScalarExtent < 0) {
      gScalarExtent = -gScalarExtent;
    }
  }
  port.grafProcs = (QDProcsPtr)0x1c0236;
  err = NewValue(&result,(char *)0x0,(*right)->type,(byte)iVar4,resultCount);
  if (err != errNone) goto LAB_001c06d0;
  port.grafProcs = (QDProcsPtr)0x1c024c;
  _HLock((Handle)right);
  port.grafProcs = (QDProcsPtr)0x1c0252;
  _HLock((Handle)result);
  for (i = 0; (int)i < iVar4; i = i + 1) {
    n_or_axis = *(int *)((int)&pAVar1[1].size + i * 4 + uVar5);
    if (n_or_axis < 0) {
      n_or_axis = -n_or_axis;
    }
    (&(*result)[1].size)[i] = n_or_axis;
  }
  if (resultCount == 0) goto LAB_001c06d0;
  iVar6 = (int)(short)(char)gElemSize[(*result)->type];
  i = resultCount;
  bVar8 = (*result)->rank << 2;
  dst = (void *)((int)&(*result)[1].size + (uint)bVar8);
  switch((*right)->type) {
  case tChar:
    while (i = i - 1, i != 0xffffffff) {
      *(undefined1 *)dst = 0x20;
      dst = (void *)((int)dst + 1);
    }
    break;
  case tInt:
    while (i = i - 1, i != 0xffffffff) {
      *(undefined4 *)dst = 0;
      dst = (void *)((int)dst + 4);
    }
    break;
  case tFloat:
    while (i = i - 1, i != 0xffffffff) {
      *(undefined4 *)dst = kZeroX_1C0C44._0_4_;
      *(undefined4 *)((int)dst + 4) = kZeroX_1C0C44.mantissa._2_4_;
      *(undefined2 *)((int)dst + 8) = kZeroX_1C0C44.mantissa._6_2_;
      dst = (void *)((int)dst + 10);
    }
    break;
  case tByteBool:
    while (i = i - 1, i != 0xffffffff) {
      *(undefined1 *)dst = 0;
      dst = (void *)((int)dst + 1);
    }
    break;
  default:
    err = errDomain;
    goto LAB_001c06d0;
  case tNested:
    err = errNotInThisVersion;
    goto LAB_001c06d0;
  case tBits:
  case tPictureBits:
    isBits = -1;
    ((BitMap *)dst)->baseAddr = (Ptr)((int)&(*result)[1].sysId + (uint)bVar8);
    _OpenPort(&port);
    _SetPortBits(dst);
    _EraseRect(&port.portRect);
    _ClosePort(&port);
  }
  len_or_offset = 0;
  for (n_or_axis = 0; n_or_axis < iVar4; n_or_axis = n_or_axis + 1) {
    stride = 1;
    uVar9 = n_or_axis;
    while (i = uVar9 + 1, (int)i < iVar4) {
      port.grafProcs = (QDProcsPtr)0x1c0478;
      stride = LMULU(*(uint *)(&(*right)[1].flags + uVar9 * 4),stride);
      uVar9 = i;
    }
    iVar10 = *(int *)((int)&pAVar1[1].size + n_or_axis * 4 + uVar5);
    if (iVar10 < 0) {
      if ((*right)->rank == 0) {
        iVar7 = 1;
      }
      else {
        iVar7 = (&(*right)[1].size)[n_or_axis];
      }
      port.grafProcs = (QDProcsPtr)0x1c04ce;
      uVar9 = LMULU(stride,iVar7 + iVar10);
      len_or_offset = uVar9 + len_or_offset;
    }
  }
  uVar5 = *(uint *)(&(*result)->type + iVar4 * 4);
  if ((*right)->rank == 0) {
    uVar9 = 1;
  }
  else {
    uVar9 = *(uint *)(&(*right)->type + iVar4 * 4);
  }
  rowBytes = uVar5;
  if ((int)uVar9 < (int)uVar5) {
    rowBytes = uVar9;
  }
  port.grafProcs = (QDProcsPtr)0x1c0544;
  cnt = LMULS(iVar6,rowBytes);
  port.grafProcs = (QDProcsPtr)0x1c0554;
  iVar4 = LMULS(iVar6,uVar9 - uVar5);
  dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
  bits = (BitMap *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
  if (isBits == 0) {
    if (len_or_offset < 0) {
      port.grafProcs = (QDProcsPtr)0x1c05c6;
      iVar10 = LMULS(-len_or_offset,iVar6);
      dst = (void *)((int)&((BitMap *)dst)->baseAddr + iVar10);
      len_or_offset = 0;
    }
    port.grafProcs = (QDProcsPtr)0x1c05da;
    iVar6 = LMULS(iVar6,len_or_offset);
    src = (void *)((int)&bits->baseAddr + iVar6);
    while (rows = rows + -1, rows != -1) {
      port.grafProcs = (QDProcsPtr)0x1c05fc;
      _BlockMove(src,dst,cnt);
      src = (void *)(cnt + (int)src);
      dst = (void *)(cnt + (int)dst);
      if (iVar4 < 1) {
        dst = (void *)((int)dst - iVar4);
      }
      else {
        src = (void *)(iVar4 + (int)src);
      }
    }
  }
  else {
    if (len_or_offset < 0) {
      port.grafProcs = (QDProcsPtr)0x1c0644;
      dstBit = LMULS(-len_or_offset,iVar6);
      len_or_offset = 0;
    }
    else {
      dstBit = 0;
    }
    port.grafProcs = (QDProcsPtr)0x1c0660;
    srcBit = LMULS(iVar6,len_or_offset);
    while (rows = rows + -1, rows != -1) {
      stride = cnt;
      while (stride = stride - 1, stride != 0xffffffff) {
        port.grafProcs = (QDProcsPtr)0x1c069c;
        iVar6 = GetBit(bits,srcBit);
        port.grafProcs = (QDProcsPtr)0x1c06b0;
        SetBit(dst,dstBit,iVar6);
        srcBit = srcBit + 1;
        dstBit = dstBit + 1;
      }
      if (iVar4 < 1) {
        dstBit = dstBit - iVar4;
      }
      else {
        srcBit = iVar4 + srcBit;
      }
    }
  }
LAB_001c06d0:
  port.grafProcs = (QDProcsPtr)0x1c06d6;
  _HUnlock((Handle)left);
  port.grafProcs = (QDProcsPtr)0x1c06dc;
  _HUnlock((Handle)right);
  port.grafProcs = (QDProcsPtr)0x1c06e2;
  _HUnlock((Handle)result);
  if (left != leftOrig) {
    port.grafProcs = (QDProcsPtr)0x1c06f6;
    DisposeValue(left);
  }
  if ((err == errNone) && (result != (APLValueHandle)0x0)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if (bVar2) {
    port.grafProcs = (QDProcsPtr)0x1c0714;
    PopAndDispose();
    port.grafProcs = (QDProcsPtr)0x1c0718;
    PopAndDispose();
    port.grafProcs = (QDProcsPtr)0x1c0720;
    err = PushValue(result);
  }
  return err;
}


// ==== PrimDyadicDrop @ 001c072c  size 1300  callers: jt_PrimDyadicDrop

/* A drop B: A (depth 0) rank <= 1 with one count per axis of B (errRank); counts via ObjToInteger.
    Result shape per axis max(0, shape - |count|), allocated with B's type. Copies rows with
   BlockMove (GetBit/SetBit for bits).
    BUG: the start offset is sum(stride * (count <= 0 ? count : 0)) ($1C0A08-$1C0A34; counts are not
   negated), so a
    positive count drops nothing from the front (2 drop 1 2 3 4 5 -> 1 2 3) and a negative count
   starts copying |count|
    elements before the data (header bytes). Only 0 drop is right. The between-rows skip ($1C0AB0)
   uses the result's
    shape[rank-2] instead of the difference of the last-axis lengths, so matrices are scrambled too.
    */

APLError __consulair PrimDyadicDrop(void)

{
  APLValue *pAVar1;
  byte bVar2;
  bool bVar3;
  APLError AVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint cnt;
  BitMap *bits;
  DivResult DVar8;
  uint dstBit;
  uint srcBit;
  int *counts;
  void *dst;
  void *src;
  int rows;
  uint skipBytes;
  int rowBytes;
  uint rank;
  int elemSize;
  int leftCount;
  int offset;
  int n_or_axis;
  int j;
  uint stride_or_n;
  uint resultCount;
  APLError err;
  APLValueHandle result;
  APLValueHandle leftOrig;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar4 = PeekValue(&left,0);
  if ((AVar4 == errNone) && (AVar4 = PeekValue(&right,1), AVar4 == errNone)) {
    if ((*left)->rank < 2) {
      uVar5 = ValueCount(left);
      if ((*right)->rank == uVar5) {
        leftOrig = left;
        AVar4 = ObjToInteger(&left);
        if (AVar4 == errNone) {
          _HLock((Handle)left);
          pAVar1 = *left;
          bVar2 = (*left)->rank;
          resultCount = 1;
          iVar6 = ValueCount(left);
          counts = (int *)((int)&pAVar1[1].size + (uint)(byte)(bVar2 << 2));
          for (j = 0; j < iVar6; j = j + 1) {
            n_or_axis = *counts;
            if (n_or_axis < 0) {
              n_or_axis = -n_or_axis;
            }
            n_or_axis = (&(*right)[1].size)[j] - n_or_axis;
            if (n_or_axis < 0) {
              n_or_axis = 0;
            }
            resultCount = LMULS(n_or_axis,resultCount);
            counts = counts + 1;
          }
          uVar5 = (uint)(*right)->rank;
          if (uVar5 == 0) {
            gScalarExtent = 1;
          }
          else {
            gScalarExtent = n_or_axis;
          }
          AVar4 = NewValue(&result,(char *)0x0,(*right)->type,(*right)->rank,resultCount);
          if (AVar4 == errNone) {
            _HLock((Handle)right);
            _HLock((Handle)result);
            counts = (int *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
            for (j = 0; j < iVar6; j = j + 1) {
              n_or_axis = *counts;
              if (n_or_axis < 0) {
                n_or_axis = -n_or_axis;
              }
              n_or_axis = (&(*right)[1].size)[j] - n_or_axis;
              if (n_or_axis < 0) {
                n_or_axis = 0;
              }
              (&(*result)[1].size)[j] = n_or_axis;
              counts = counts + 1;
            }
            if (resultCount != 0) {
              pAVar1 = *left;
              uVar7 = (uint)(byte)((*left)->rank << 2);
              offset = 0;
              for (n_or_axis = 0; n_or_axis < (int)uVar5; n_or_axis = n_or_axis + 1) {
                stride_or_n = 1;
                iVar6 = n_or_axis;
                while (j = iVar6 + 1, j < (int)uVar5) {
                  stride_or_n = LMULU(*(uint *)(&(*right)[1].flags + iVar6 * 4),stride_or_n);
                  iVar6 = j;
                }
                if (*(int *)((int)&pAVar1[1].size + n_or_axis * 4 + uVar7) < 1) {
                  iVar6 = *(int *)((int)&pAVar1[1].size + n_or_axis * 4 + uVar7);
                }
                else {
                  iVar6 = 0;
                }
                iVar6 = LMULS(iVar6,stride_or_n);
                offset = iVar6 + offset;
              }
              uVar7 = (uint)(short)(char)gElemSize[(*result)->type];
              iVar6 = *(int *)(&(*result)->type + uVar5 * 4);
              DVar8 = LDIVS(iVar6,resultCount);
              rows = DVar8.quot;
              cnt = LMULS(uVar7,iVar6);
              if (1 < uVar5) {
                skipBytes = LMULU((uint)(&(*result)->name)[uVar5],uVar7);
              }
              bits = (BitMap *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
              dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
              if (((*result)->type == tBits) || ((*result)->type == tPictureBits)) {
                dstBit = 0;
                srcBit = LMULS(uVar7,offset);
                while (rows = rows + -1, rows != -1) {
                  stride_or_n = cnt;
                  while (stride_or_n = stride_or_n - 1, stride_or_n != 0xffffffff) {
                    iVar6 = GetBit(bits,srcBit);
                    SetBit(dst,dstBit,iVar6);
                    dstBit = dstBit + 1;
                    srcBit = srcBit + 1;
                  }
                }
              }
              else {
                iVar6 = LMULS(uVar7,offset);
                src = (void *)((int)&bits->baseAddr + iVar6);
                while (rows = rows + -1, rows != -1) {
                  _BlockMove(src,dst,cnt);
                  src = (void *)(skipBytes + cnt + (int)src);
                  dst = (void *)(cnt + (int)dst);
                }
              }
            }
          }
          _HUnlock((Handle)left);
          _HUnlock((Handle)right);
          _HUnlock((Handle)result);
          if (left != leftOrig) {
            DisposeValue(left);
          }
          if ((AVar4 == errNone) && (result != (APLValueHandle)0x0)) {
            bVar3 = true;
          }
          else {
            bVar3 = false;
          }
          if (bVar3) {
            PopAndDispose();
            PopAndDispose();
            AVar4 = PushValue(result);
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


