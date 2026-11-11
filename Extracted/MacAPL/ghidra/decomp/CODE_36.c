// ==== ScalarKernelLess @ 00240000  size 2054  callers: ScalarKernelLess

/* A<B into the bit result (SetBit per element). char-char: unsigned byte compare (no DOMAIN ERROR);
   int-int: signed.
    With ct = quad-CT (absolute): float-int  a + ct < b  (correct tolerant <); int-float and
   float-float  a < b + ct  (BUG:
    the tolerance is on the wrong side, so equal values give 1: 1.5<1.5, 2<2.0). Bits against
   int/float/bits: exact. */

APLError __consulair ScalarKernelLess(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  char cVar12;
  bool bVar13;
  bool bVar14;
  char cVar15;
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
    SetBit(local_1c,local_28,(int)(short)(*(byte *)local_14 < *(byte *)local_18));
  }
  else if (iVar3 == 2) {
    local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
    iVar3 = args->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        SetBit(local_1c,local_28,(int)(short)(*(int *)local_14 < *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      iVar3 = LMULS(10,args->rightIndex);
      peVar7 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_18->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        *(undefined4 **)((int)peVar7 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar7 + -8) = &local_62;
        *(undefined2 *)((int)peVar7 + -10) = 0;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x2401b2;
        local_2c = local_2c + -1;
        piVar5 = (int *)_Pack4();
        iVar3 = *piVar5;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x2401bc;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar7 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar7 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar7 + -0x14) = 10;
        cVar12 = '\0';
        bVar13 = false;
        cVar15 = '\0';
        *(undefined4 *)((int)peVar7 + -0x18) = 0x2401c8;
        _Pack4();
        local_30 = (int)(short)(!bVar13 && cVar15 == cVar12);
        *(undefined4 *)((int)peVar7 + -0x18) = 0x2401e4;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar7 + -0x18) = 0x24020c;
        iVar3 = LMULS(10,iVar3);
        peVar7 = (extended80 *)((int)peVar7 + -0x14);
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
        iVar3 = GetBit(local_18,local_24);
        SetBit(local_1c,local_28,(int)(short)(*(int *)local_14 < iVar3));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  else if (iVar3 == 3) {
    frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
    iVar3 = LMULS(10,args->leftIndex);
    pSVar2 = local_10;
    peVar8 = &local_62;
    peVar10 = &local_62;
    local_14 = (BitMap *)(iVar3 + (int)args->leftData);
    iVar3 = local_10->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_14->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
        *(undefined4 **)((int)peVar8 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar8 + -8) = &local_62;
        *(undefined2 *)((int)peVar8 + -10) = 0;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x240330;
        local_2c = local_2c + -1;
        _Pack4();
        iVar3 = *(int *)local_18;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x24033e;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar8 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar8 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        cVar12 = '\0';
        *(undefined4 *)((int)peVar8 + -0x18) = 0x24034a;
        _Pack4();
        local_30 = (int)(short)cVar12;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x240366;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x240380;
        iVar3 = LMULS(10,iVar3);
        peVar8 = (extended80 *)((int)peVar8 + -0x14);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar9 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar2->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_18->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        *(undefined4 **)((int)peVar9 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar9 + -8) = &local_62;
        *(undefined2 *)((int)peVar9 + -10) = 0;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x2403ea;
        local_2c = local_2c + -1;
        uVar6 = _Pack4();
        *(extended80 **)((int)peVar9 + -0xe) = &local_62;
        *(undefined4 *)((int)peVar9 + -0x12) = uVar6;
        *(undefined2 *)((int)peVar9 + -0x14) = 10;
        cVar12 = '\0';
        *(undefined4 *)((int)peVar9 + -0x18) = 0x2403f6;
        _Pack4();
        local_30 = (int)(short)cVar12;
        *(undefined4 *)((int)peVar9 + -0x18) = 0x240412;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar9 + -0x18) = 0x24042c;
        iVar3 = LMULS(10,iVar3);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar9 + -0x18) = 0x24043e;
        iVar3 = LMULS(10,iVar3);
        peVar9 = (extended80 *)((int)peVar9 + -0x14);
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
        *(undefined4 *)((int)peVar10 + -4) = 0x24047a;
        iVar3 = GetBit(local_18,local_24);
        pBVar1 = local_14;
        *(undefined4 *)((int)peVar10 + -4) = 0x240488;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar10 + -4) = &local_62;
        *(BitMap **)((int)peVar10 + -8) = pBVar1;
        *(undefined2 *)((int)peVar10 + -10) = 10;
        cVar12 = '\0';
        *(undefined4 *)((int)peVar10 + -0xe) = 0x240492;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x2404a8;
        SetBit(local_1c,local_28,(int)(short)cVar12);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x2404c2;
        iVar3 = LMULS(10,iVar3);
        peVar10 = (extended80 *)((int)peVar10 + -10);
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
        iVar3 = GetBit(local_14,local_20);
        SetBit(local_1c,local_28,(int)(short)(iVar3 < *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      iVar3 = LMULS(10,args->rightIndex);
      peVar11 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar11 + -4) = 0x2405dc;
        iVar3 = GetBit(local_14,local_20);
        pBVar1 = local_18;
        *(undefined4 *)((int)peVar11 + -4) = 0x2405ea;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar11 + -4) = &local_62;
        *(BitMap **)((int)peVar11 + -8) = pBVar1;
        *(undefined2 *)((int)peVar11 + -10) = 10;
        cVar12 = '\0';
        bVar13 = false;
        cVar15 = '\0';
        *(undefined4 *)((int)peVar11 + -0xe) = 0x2405f4;
        _Pack4();
        *(undefined4 *)((int)peVar11 + -0xe) = 0x24060a;
        SetBit(local_1c,local_28,(int)(short)(!bVar13 && cVar15 == cVar12));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x240630;
        iVar3 = LMULS(10,iVar3);
        peVar11 = (extended80 *)((int)peVar11 + -10);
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
        bVar13 = false;
        if ((local_20 == 0 && local_24 == 0) && local_28 == 0) {
          bVar13 = args->leftStep == 1;
        }
        bVar14 = false;
        if (bVar13) {
          bVar14 = args->rightStep == 1;
        }
        bVar13 = false;
        if (bVar14) {
          bVar13 = args->unknown0C == 1;
        }
        if (bVar13) {
          local_30 = (int)local_14->rowBytes >> 1;
          frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
          local_30 = LMULS((int)(local_14->bounds).bottom,local_30);
          local_14 = local_14 + 1;
          local_18 = local_18 + 1;
          local_1c = local_1c + 1;
          while (local_30 = local_30 + -1, local_30 != -1) {
            *(ushort *)&local_1c->baseAddr =
                 *(ushort *)&local_18->baseAddr & ~*(ushort *)&local_14->baseAddr;
            local_14 = (BitMap *)((int)&local_14->baseAddr + 2);
            local_18 = (BitMap *)((int)&local_18->baseAddr + 2);
            local_1c = (BitMap *)((int)&local_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      SetWatchCursor();
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = GetBit(local_18,local_24);
        iVar4 = GetBit(local_14,local_20);
        SetBit(local_1c,local_28,(int)(short)(iVar4 < iVar3));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  return errNone;
}


