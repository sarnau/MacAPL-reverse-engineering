// ==== DyEqual @ 00210000  size 2312  callers: DyEqual

/* A=B into the bit result args->dst (result type must be tBits/tPictureBits, else errDomain);
   SetBit per element.
    char-char, int-int, bits-int: exact. Float involved, with ct = quad-CT (absolute): float-float
   |a-b| < ct (FOSUB, AbsX,
    FOCPX); int-float y-ct < x < y+ct. Strict '<': with quad-CT 0 equal floats compare unequal.
   bits-bits has a
    whole-bitmap fast path when both are full and unit-stepped. */

APLError __consulair DyEqual(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  int iVar3;
  int *piVar4;
  undefined1 *puVar5;
  extended80 *peVar6;
  undefined1 *puVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  char cVar11;
  bool bVar12;
  bool bVar13;
  char cVar14;
  undefined4 local_8a;
  undefined4 local_86;
  undefined2 local_82;
  undefined4 uStack_6a;
  int local_66;
  extended80 local_62;
  extended80 aeStack_58 [3];
  undefined4 uStack_3a;
  undefined4 uStack_36;
  undefined2 uStack_32;
  int local_30;
  int local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  BitMap *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
  savedA5 = &A5;
  iVar3 = (int)gCurTask;
  uStack_3a = *(undefined4 *)&gTasks[iVar3].quadCT;
  uStack_36 = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
  uStack_32 = (undefined2)gTasks[iVar3].quadCT.mantissa;
  local_2c = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  local_1c = args->dst;
  local_28 = args->dstIndex;
  iVar3 = args->leftType;
  local_10 = args;
  if (iVar3 == 1) {
    local_14 = (BitMap *)(args->leftIndex + (int)args->leftData);
    if (args->rightType != 1) {
      return errDomain;
    }
    local_18 = (BitMap *)(args->rightIndex + (int)args->rightData);
    frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
    while (local_2c = local_2c + -1, local_2c != -1) {
      local_66 = 0x2100d0;
      SetBit(local_1c,local_28,(int)(short)(*(char *)local_14 == *(char *)local_18));
      local_28 = local_10->unknown0C + local_28;
      local_14 = (BitMap *)((int)local_14 + local_10->leftStep);
      local_18 = (BitMap *)((int)local_18 + local_10->rightStep);
    }
  }
  else if (iVar3 == 2) {
    local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
    iVar3 = args->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x21016a;
        SetBit(local_1c,local_28,(int)(short)(*(int *)local_14 == *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      local_66 = 0x2101aa;
      iVar3 = LMULS(10,args->rightIndex);
      peVar6 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_18->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        *(undefined4 **)((int)peVar6 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar6 + -8) = &local_62;
        *(undefined2 *)((int)peVar6 + -10) = 0;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2101e8;
        local_2c = local_2c + -1;
        piVar4 = (int *)_Pack4();
        iVar3 = *piVar4;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2101f2;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar6 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar6 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar11 = '\0';
        bVar12 = false;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x2101fe;
        _Pack4();
        puVar5 = (undefined1 *)((int)peVar6 + -0x14);
        local_30 = (int)(short)(!bVar12 && cVar14 == cVar11);
        if (local_30 == 0) {
LAB_00210254:
          cVar11 = '\0';
          peVar6 = (extended80 *)puVar5;
        }
        else {
          local_62._0_4_ = local_18->baseAddr;
          local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          *(undefined4 **)((int)peVar6 + -0x18) = &uStack_3a;
          *(extended80 **)((int)peVar6 + -0x1c) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210236;
          piVar4 = (int *)_Pack4();
          iVar3 = *piVar4;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210240;
          _L2X(iVar3,aeStack_58);
          *(extended80 **)((int)peVar6 + -0x22) = aeStack_58;
          *(extended80 **)((int)peVar6 + -0x26) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x28) = 10;
          bVar12 = false;
          *(undefined4 *)((int)peVar6 + -0x2c) = 0x21024c;
          _Pack4();
          puVar5 = (undefined1 *)((int)peVar6 + -0x28);
          if (!bVar12) goto LAB_00210254;
          cVar11 = '\x01';
          peVar6 = (extended80 *)((int)peVar6 + -0x28);
        }
        local_30 = (int)(short)cVar11;
        *(undefined4 *)((int)peVar6 + -4) = 0x21026e;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x210296;
        iVar3 = LMULS(10,iVar3);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = args->rightData;
      local_24 = args->rightIndex;
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x2102d2;
        iVar3 = GetBit(local_18,local_24);
        local_66 = 0x2102ee;
        SetBit(local_1c,local_28,(int)(short)(iVar3 == *(int *)local_14));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  else if (iVar3 == 3) {
    local_66 = 0x21035c;
    frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
    iVar3 = LMULS(10,args->leftIndex);
    pSVar2 = local_10;
    peVar6 = &local_62;
    peVar9 = &local_62;
    local_14 = (BitMap *)(iVar3 + (int)args->leftData);
    iVar3 = local_10->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_14->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
        *(undefined4 **)((int)peVar6 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar6 + -8) = &local_62;
        *(undefined2 *)((int)peVar6 + -10) = 0;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2103ba;
        local_2c = local_2c + -1;
        _Pack4();
        iVar3 = *(int *)local_18;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2103c8;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar6 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar6 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x2103d4;
        _Pack4();
        puVar7 = (undefined1 *)((int)peVar6 + -0x14);
        local_30 = (int)(short)cVar11;
        if (local_30 == 0) {
LAB_0021042a:
          cVar11 = '\0';
          peVar6 = (extended80 *)puVar7;
        }
        else {
          local_62._0_4_ = local_14->baseAddr;
          local_62.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_62.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          *(undefined4 **)((int)peVar6 + -0x18) = &uStack_3a;
          *(extended80 **)((int)peVar6 + -0x1c) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210408;
          _Pack4();
          iVar3 = *(int *)local_18;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210416;
          _L2X(iVar3,aeStack_58);
          *(extended80 **)((int)peVar6 + -0x22) = aeStack_58;
          *(extended80 **)((int)peVar6 + -0x26) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x28) = 10;
          cVar11 = '\0';
          bVar12 = false;
          cVar14 = '\0';
          *(undefined4 *)((int)peVar6 + -0x2c) = 0x210422;
          _Pack4();
          puVar7 = (undefined1 *)((int)peVar6 + -0x28);
          if (bVar12 || cVar14 != cVar11) goto LAB_0021042a;
          cVar11 = '\x01';
          peVar6 = (extended80 *)((int)peVar6 + -0x28);
        }
        local_30 = (int)(short)cVar11;
        *(undefined4 *)((int)peVar6 + -4) = 0x210444;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x21045e;
        iVar3 = LMULS(10,iVar3);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      local_66 = 0x21048a;
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar8 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar2->rightData);
      while (local_2c != 0) {
        *(extended80 **)((int)peVar8 + -0x2c) = &local_62;
        local_8a = local_14->baseAddr;
        local_86 = *(undefined4 *)((int)local_14 + 4);
        local_82 = *(undefined2 *)((int)local_14 + 8);
        *(BitMap **)((int)peVar8 + -0x3a) = local_18;
        *(undefined4 **)((int)peVar8 + -0x3e) = &local_8a;
        *(undefined2 *)((int)peVar8 + -0x40) = 2;
        *(undefined4 *)((int)peVar8 + -0x44) = 0x2104d4;
        local_2c = local_2c + -1;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x44) = 0x2104ea;
        AbsX(*(extended80 *)((int)peVar8 + -0x40),*(extended80 **)((int)peVar8 + -0x36));
        *(undefined4 **)((int)peVar8 + -0xe) = &uStack_3a;
        *(extended80 **)((int)peVar8 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar8 + -0x18) = 0x2104fc;
        _Pack4();
        local_30 = (int)(short)cVar11;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210518;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210532;
        iVar3 = LMULS(10,iVar3);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210544;
        iVar3 = LMULS(10,iVar3);
        peVar8 = (extended80 *)((int)peVar8 + -0x14);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = local_10->rightData;
      local_24 = local_10->rightIndex;
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar9 + -4) = 0x210580;
        iVar3 = GetBit(local_18,local_24);
        pBVar1 = local_14;
        *(undefined4 *)((int)peVar9 + -4) = 0x21058e;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar9 + -4) = &local_62;
        *(BitMap **)((int)peVar9 + -8) = pBVar1;
        *(undefined2 *)((int)peVar9 + -10) = 8;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210598;
        _Pack4();
        *(undefined4 *)((int)peVar9 + -0xe) = 0x2105ae;
        SetBit(local_1c,local_28,(int)(short)cVar11);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x2105c8;
        iVar3 = LMULS(10,iVar3);
        peVar9 = (extended80 *)((int)peVar9 + -10);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  else {
    if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
      return errDomain;
    }
    local_14 = args->leftData;
    local_20 = args->leftIndex;
    iVar3 = args->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x210662;
        iVar3 = GetBit(local_14,local_20);
        local_66 = 0x21067e;
        SetBit(local_1c,local_28,(int)(short)(iVar3 == *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      local_66 = 0x2106bc;
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      iVar3 = LMULS(10,args->rightIndex);
      peVar10 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar10 + -4) = 0x2106e2;
        iVar3 = GetBit(local_14,local_20);
        pBVar1 = local_18;
        *(undefined4 *)((int)peVar10 + -4) = 0x2106f0;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar10 + -4) = &local_62;
        *(BitMap **)((int)peVar10 + -8) = pBVar1;
        *(undefined2 *)((int)peVar10 + -10) = 8;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar10 + -0xe) = 0x2106fa;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x210710;
        SetBit(local_1c,local_28,(int)(short)cVar11);
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x210736;
        iVar3 = LMULS(10,iVar3);
        peVar10 = (extended80 *)((int)peVar10 + -10);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = args->rightData;
      local_24 = args->rightIndex;
      if ((int)(local_14->bounds).bottom * (int)(local_14->bounds).right == local_2c) {
        bVar12 = false;
        if ((local_20 == 0 && local_24 == 0) && local_28 == 0) {
          bVar12 = args->leftStep == 1;
        }
        bVar13 = false;
        if (bVar12) {
          bVar13 = args->rightStep == 1;
        }
        bVar12 = false;
        if (bVar13) {
          bVar12 = args->unknown0C == 1;
        }
        if (bVar12) {
          local_30 = (int)local_14->rowBytes >> 1;
          local_66 = 0x2107d4;
          frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
          local_30 = LMULS((int)(local_14->bounds).bottom,local_30);
          local_14 = local_14 + 1;
          local_18 = local_18 + 1;
          local_1c = local_1c + 1;
          while (local_30 = local_30 + -1, local_30 != -1) {
            *(ushort *)&local_1c->baseAddr =
                 ~(*(ushort *)&local_18->baseAddr ^ *(ushort *)&local_14->baseAddr);
            local_14 = (BitMap *)((int)&local_14->baseAddr + 2);
            local_18 = (BitMap *)((int)&local_18->baseAddr + 2);
            local_1c = (BitMap *)((int)&local_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      local_66 = 0x21082c;
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      SetWatchCursor();
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x210848;
        local_66 = GetBit(local_18,local_24);
        uStack_6a = 0x210856;
        iVar3 = GetBit(local_14,local_20);
        bVar12 = local_66 == iVar3;
        local_66 = 0x210870;
        SetBit(local_1c,local_28,(int)(short)bVar12);
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  return errNone;
}


// ==== DyEqualReturnOK @ 0021091c  size 6  callers: 

/* DyEqual's shared 'return errNone' exit */

APLError __consulair DyEqualReturnOK(void)

{
  return errNone;
}


// ==== DyNotEqual @ 00210922  size 2334  callers: DyNotEqual

/* A!=B. BUG: char-char tests '=' (seq, copied from DyEqual), so 'a'!='b' is 0 and 'a'!='a' is 1.
   Floats: not (y-ct < x < y+ct) / |a-b| >= ct, i.e. the negation of DyEqual; bits against floats
   exact. Bits against int/float/bits: exact. Result into args->dst with SetBit. */

APLError __consulair DyNotEqual(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  int iVar3;
  int *piVar4;
  undefined1 *puVar5;
  extended80 *peVar6;
  undefined1 *puVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  bool bVar11;
  bool bVar12;
  char cVar13;
  char cVar14;
  undefined4 local_8a;
  undefined4 local_86;
  undefined2 local_82;
  undefined4 uStack_6a;
  int local_66;
  extended80 local_62;
  extended80 aeStack_58 [3];
  undefined4 uStack_3a;
  undefined4 uStack_36;
  undefined2 uStack_32;
  int local_30;
  int local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  BitMap *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
  savedA5 = &A5;
  iVar3 = (int)gCurTask;
  uStack_3a = *(undefined4 *)&gTasks[iVar3].quadCT;
  uStack_36 = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
  uStack_32 = (undefined2)gTasks[iVar3].quadCT.mantissa;
  local_2c = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  local_1c = args->dst;
  local_28 = args->dstIndex;
  iVar3 = args->leftType;
  local_10 = args;
  if (iVar3 == 1) {
    local_14 = (BitMap *)(args->leftIndex + (int)args->leftData);
    if (args->rightType != 1) {
      return errDomain;
    }
    local_18 = (BitMap *)(args->rightIndex + (int)args->rightData);
    frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
    while (local_2c = local_2c + -1, local_2c != -1) {
      local_66 = 0x2109f2;
      SetBit(local_1c,local_28,(int)(short)(*(char *)local_14 == *(char *)local_18));
      local_28 = local_10->unknown0C + local_28;
      local_14 = (BitMap *)((int)local_14 + local_10->leftStep);
      local_18 = (BitMap *)((int)local_18 + local_10->rightStep);
    }
  }
  else if (iVar3 == 2) {
    local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
    iVar3 = args->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x210a8c;
        SetBit(local_1c,local_28,(int)(short)(*(int *)local_14 != *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      local_66 = 0x210acc;
      iVar3 = LMULS(10,args->rightIndex);
      peVar6 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_18->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        *(undefined4 **)((int)peVar6 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar6 + -8) = &local_62;
        *(undefined2 *)((int)peVar6 + -10) = 0;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210b0a;
        local_2c = local_2c + -1;
        piVar4 = (int *)_Pack4();
        iVar3 = *piVar4;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210b14;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar6 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar6 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar14 = '\0';
        bVar11 = false;
        cVar13 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x210b20;
        _Pack4();
        puVar5 = (undefined1 *)((int)peVar6 + -0x14);
        local_30 = (int)(short)(!bVar11 && cVar13 == cVar14);
        if (local_30 == 0) {
LAB_00210b76:
          cVar14 = '\0';
          peVar6 = (extended80 *)puVar5;
        }
        else {
          local_62._0_4_ = local_18->baseAddr;
          local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          *(undefined4 **)((int)peVar6 + -0x18) = &uStack_3a;
          *(extended80 **)((int)peVar6 + -0x1c) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210b58;
          piVar4 = (int *)_Pack4();
          iVar3 = *piVar4;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210b62;
          _L2X(iVar3,aeStack_58);
          *(extended80 **)((int)peVar6 + -0x22) = aeStack_58;
          *(extended80 **)((int)peVar6 + -0x26) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x28) = 10;
          bVar11 = false;
          *(undefined4 *)((int)peVar6 + -0x2c) = 0x210b6e;
          _Pack4();
          puVar5 = (undefined1 *)((int)peVar6 + -0x28);
          if (!bVar11) goto LAB_00210b76;
          cVar14 = '\x01';
          peVar6 = (extended80 *)((int)peVar6 + -0x28);
        }
        local_30 = (int)(short)cVar14;
        *(undefined4 *)((int)peVar6 + -4) = 0x210b98;
        SetBit(local_1c,local_28,(int)(short)(local_30 == 0));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x210bc0;
        iVar3 = LMULS(10,iVar3);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = args->rightData;
      local_24 = args->rightIndex;
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x210bfc;
        iVar3 = GetBit(local_18,local_24);
        local_66 = 0x210c18;
        SetBit(local_1c,local_28,(int)(short)(iVar3 != *(int *)local_14));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  else if (iVar3 == 3) {
    local_66 = 0x210c86;
    frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
    iVar3 = LMULS(10,args->leftIndex);
    pSVar2 = local_10;
    peVar6 = &local_62;
    peVar9 = &local_62;
    local_14 = (BitMap *)(iVar3 + (int)args->leftData);
    iVar3 = local_10->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_14->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
        *(undefined4 **)((int)peVar6 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar6 + -8) = &local_62;
        *(undefined2 *)((int)peVar6 + -10) = 0;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210ce4;
        local_2c = local_2c + -1;
        _Pack4();
        iVar3 = *(int *)local_18;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210cf2;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar6 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar6 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x210cfe;
        _Pack4();
        puVar7 = (undefined1 *)((int)peVar6 + -0x14);
        local_30 = (int)(short)cVar14;
        if (local_30 == 0) {
LAB_00210d54:
          cVar14 = '\0';
          peVar6 = (extended80 *)puVar7;
        }
        else {
          local_62._0_4_ = local_14->baseAddr;
          local_62.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_62.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          *(undefined4 **)((int)peVar6 + -0x18) = &uStack_3a;
          *(extended80 **)((int)peVar6 + -0x1c) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210d32;
          _Pack4();
          iVar3 = *(int *)local_18;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210d40;
          _L2X(iVar3,aeStack_58);
          *(extended80 **)((int)peVar6 + -0x22) = aeStack_58;
          *(extended80 **)((int)peVar6 + -0x26) = &local_62;
          *(undefined2 *)((int)peVar6 + -0x28) = 10;
          cVar14 = '\0';
          bVar11 = false;
          cVar13 = '\0';
          *(undefined4 *)((int)peVar6 + -0x2c) = 0x210d4c;
          _Pack4();
          puVar7 = (undefined1 *)((int)peVar6 + -0x28);
          if (bVar11 || cVar13 != cVar14) goto LAB_00210d54;
          cVar14 = '\x01';
          peVar6 = (extended80 *)((int)peVar6 + -0x28);
        }
        local_30 = (int)(short)cVar14;
        *(undefined4 *)((int)peVar6 + -4) = 0x210d76;
        SetBit(local_1c,local_28,(int)(short)(local_30 == 0));
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x210d90;
        iVar3 = LMULS(10,iVar3);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      local_66 = 0x210dbc;
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar8 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar2->rightData);
      while (local_2c != 0) {
        *(extended80 **)((int)peVar8 + -0x2c) = &local_62;
        local_8a = local_14->baseAddr;
        local_86 = *(undefined4 *)((int)local_14 + 4);
        local_82 = *(undefined2 *)((int)local_14 + 8);
        *(BitMap **)((int)peVar8 + -0x3a) = local_18;
        *(undefined4 **)((int)peVar8 + -0x3e) = &local_8a;
        *(undefined2 *)((int)peVar8 + -0x40) = 2;
        *(undefined4 *)((int)peVar8 + -0x44) = 0x210e06;
        local_2c = local_2c + -1;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x44) = 0x210e1c;
        AbsX(*(extended80 *)((int)peVar8 + -0x40),*(extended80 **)((int)peVar8 + -0x36));
        *(undefined4 **)((int)peVar8 + -0xe) = &uStack_3a;
        *(extended80 **)((int)peVar8 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e2e;
        _Pack4();
        local_30 = (int)(short)cVar14;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e52;
        SetBit(local_1c,local_28,(int)(short)(local_30 == 0));
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e6c;
        iVar3 = LMULS(10,iVar3);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e7e;
        iVar3 = LMULS(10,iVar3);
        peVar8 = (extended80 *)((int)peVar8 + -0x14);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = local_10->rightData;
      local_24 = local_10->rightIndex;
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar9 + -4) = 0x210eba;
        iVar3 = GetBit(local_18,local_24);
        pBVar1 = local_14;
        *(undefined4 *)((int)peVar9 + -4) = 0x210ec8;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar9 + -4) = &local_62;
        *(BitMap **)((int)peVar9 + -8) = pBVar1;
        *(undefined2 *)((int)peVar9 + -10) = 8;
        bVar11 = false;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210ed2;
        _Pack4();
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210ee8;
        SetBit(local_1c,local_28,(int)(short)!bVar11);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210f02;
        iVar3 = LMULS(10,iVar3);
        peVar9 = (extended80 *)((int)peVar9 + -10);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  else {
    if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
      return errDomain;
    }
    local_14 = args->leftData;
    local_20 = args->leftIndex;
    iVar3 = args->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x210f9c;
        iVar3 = GetBit(local_14,local_20);
        local_66 = 0x210fb8;
        SetBit(local_1c,local_28,(int)(short)(iVar3 != *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      local_66 = 0x210ff6;
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      iVar3 = LMULS(10,args->rightIndex);
      peVar10 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar10 + -4) = 0x21101c;
        iVar3 = GetBit(local_14,local_20);
        pBVar1 = local_18;
        *(undefined4 *)((int)peVar10 + -4) = 0x21102a;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar10 + -4) = &local_62;
        *(BitMap **)((int)peVar10 + -8) = pBVar1;
        *(undefined2 *)((int)peVar10 + -10) = 8;
        bVar11 = false;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x211034;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x21104a;
        SetBit(local_1c,local_28,(int)(short)!bVar11);
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x211070;
        iVar3 = LMULS(10,iVar3);
        peVar10 = (extended80 *)((int)peVar10 + -10);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = args->rightData;
      local_24 = args->rightIndex;
      if ((int)(local_14->bounds).bottom * (int)(local_14->bounds).right == local_2c) {
        bVar11 = false;
        if ((local_20 == 0 && local_24 == 0) && local_28 == 0) {
          bVar11 = args->leftStep == 1;
        }
        bVar12 = false;
        if (bVar11) {
          bVar12 = args->rightStep == 1;
        }
        bVar11 = false;
        if (bVar12) {
          bVar11 = args->unknown0C == 1;
        }
        if (bVar11) {
          local_30 = (int)local_14->rowBytes >> 1;
          local_66 = 0x21110e;
          frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
          local_30 = LMULS((int)(local_14->bounds).bottom,local_30);
          local_14 = local_14 + 1;
          local_18 = local_18 + 1;
          local_1c = local_1c + 1;
          while (local_30 = local_30 + -1, local_30 != -1) {
            *(ushort *)&local_1c->baseAddr =
                 *(ushort *)&local_18->baseAddr ^ *(ushort *)&local_14->baseAddr;
            local_14 = (BitMap *)((int)&local_14->baseAddr + 2);
            local_18 = (BitMap *)((int)&local_18->baseAddr + 2);
            local_1c = (BitMap *)((int)&local_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      local_66 = 0x211164;
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      SetWatchCursor();
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_66 = 0x211180;
        local_66 = GetBit(local_18,local_24);
        uStack_6a = 0x21118e;
        iVar3 = GetBit(local_14,local_20);
        bVar11 = local_66 != iVar3;
        local_66 = 0x2111a8;
        SetBit(local_1c,local_28,(int)(short)bVar11);
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  return errNone;
}


// ==== DyNotEqualReturnOK @ 00211254  size 6  callers: 

/* DyNotEqual's shared 'return errNone' exit */

APLError __consulair DyNotEqualReturnOK(void)

{
  return errNone;
}


