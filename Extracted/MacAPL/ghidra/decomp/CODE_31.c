// ==== ScalarKernelMultiply @ 001f0000  size 2266  callers: ScalarKernelMultiply

/* AxB, result always float (SelectScalarKernel): ints converted with L2X, then FOMUL (no overflow).
   The integer-result branches are unreachable. */

APLError __consulair ScalarKernelMultiply(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  extended80 *peVar12;
  bool bVar13;
  bool bVar14;
  extended80 local_6c;
  extended80 aeStack_62 [3];
  extended80 local_44;
  extended80 local_3a;
  int local_30;
  int local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  extended80 *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
  savedA5 = &A5;
  local_2c = args->count;
  local_10 = args;
  if (args->resultType == 2) {
    local_1c = (extended80 *)(args->dstIndex * 4 + (int)args->dst);
    iVar5 = args->leftType;
    if (iVar5 == 2) {
      local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
      if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
        return errDomain;
      }
      local_18 = args->rightData;
      local_24 = args->rightIndex;
      frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar5 = GetBit(local_18,local_24);
        iVar5 = LMULS(iVar5,*(int *)local_14);
        *(int *)local_1c = iVar5;
        local_1c = (extended80 *)((int)local_1c + local_10->unknown0C * 4);
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_24 = local_10->rightStep + local_24;
      }
    }
    else {
      if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
        return errDomain;
      }
      local_14 = args->leftData;
      local_20 = args->leftIndex;
      iVar5 = args->rightType;
      if (iVar5 == 2) {
        local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
        frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_14,local_20);
          iVar5 = LMULS(iVar5,*(int *)local_18);
          *(int *)local_1c = iVar5;
          local_1c = (extended80 *)((int)local_1c + local_10->unknown0C * 4);
          local_20 = local_10->leftStep + local_20;
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = args->rightData;
        local_24 = args->rightIndex;
        frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_18,local_24);
          iVar4 = GetBit(local_14,local_20);
          *(int *)local_1c = iVar5 + iVar4;
          local_1c = (extended80 *)((int)local_1c + local_10->unknown0C * 4);
          local_20 = local_10->leftStep + local_20;
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
  }
  else {
    if (args->resultType != 3) {
      return errDomain;
    }
    iVar5 = LMULS(10,args->dstIndex);
    pSVar2 = local_10;
    peVar7 = &local_6c;
    local_1c = (extended80 *)(iVar5 + (int)args->dst);
    iVar5 = local_10->leftType;
    if (iVar5 == 2) {
      local_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
      if (local_10->rightType == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = *(int *)local_18;
          *(undefined4 *)((int)peVar7 + -4) = 0x1f02d0;
          _L2X(iVar5,&local_3a);
          iVar5 = *(int *)local_14;
          *(undefined4 *)((int)peVar7 + -4) = 0x1f02de;
          _L2X(iVar5,&local_44);
          local_6c._0_4_ = local_44._0_4_;
          local_6c.mantissa._2_4_ = local_44.mantissa._2_4_;
          local_6c.mantissa._6_2_ = local_44.mantissa._6_2_;
          *(extended80 **)((int)peVar7 + -4) = &local_3a;
          *(extended80 **)((int)peVar7 + -8) = &local_6c;
          *(undefined2 *)((int)peVar7 + -10) = 4;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1f02fe;
          _Pack4();
          *(undefined4 *)local_1c = local_6c._0_4_;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = local_6c.mantissa._2_4_;
          *(undefined2 *)((int)&local_1c->mantissa + 6) = local_6c.mantissa._6_2_;
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1f0320;
          iVar5 = LMULS(10,iVar5);
          peVar7 = (extended80 *)((int)peVar7 + -10);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else {
        if (local_10->rightType != 3) {
          return errDomain;
        }
        iVar5 = LMULS(10,local_10->rightIndex);
        peVar8 = &local_6c;
        local_18 = (BitMap *)(iVar5 + (int)pSVar2->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_3a._0_4_ = local_18->baseAddr;
          local_3a.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_3a.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          iVar5 = *(int *)local_14;
          *(undefined4 *)((int)peVar8 + -4) = 0x1f0396;
          _L2X(iVar5,&local_6c);
          *(extended80 **)((int)peVar8 + -4) = &local_3a;
          *(extended80 **)((int)peVar8 + -8) = &local_6c;
          *(undefined2 *)((int)peVar8 + -10) = 4;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1f03a2;
          puVar6 = (undefined4 *)_Pack4();
          *(undefined4 *)local_1c = *puVar6;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = puVar6[1];
          *(undefined2 *)((int)&local_1c->mantissa + 6) = *(undefined2 *)(puVar6 + 2);
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1f03c2;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          iVar5 = local_10->rightStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1f03e2;
          iVar5 = LMULS(10,iVar5);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          local_18 = (BitMap *)(iVar5 + (int)local_18);
        }
      }
    }
    else if (iVar5 == 3) {
      iVar5 = LMULS(10,local_10->leftIndex);
      pSVar3 = local_10;
      peVar9 = &local_6c;
      peVar11 = &local_6c;
      local_14 = (BitMap *)(iVar5 + (int)pSVar2->leftData);
      iVar5 = local_10->rightType;
      if (iVar5 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_6c._0_4_ = local_14->baseAddr;
          local_6c.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_6c.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          iVar5 = *(int *)local_18;
          *(undefined4 *)((int)peVar9 + -4) = 0x1f0492;
          local_3a._0_4_ = local_6c._0_4_;
          local_3a.mantissa._2_4_ = local_6c.mantissa._2_4_;
          local_3a.mantissa._6_2_ = local_6c.mantissa._6_2_;
          _L2X(iVar5,aeStack_62);
          *(extended80 **)((int)peVar9 + -4) = aeStack_62;
          *(extended80 **)((int)peVar9 + -8) = &local_6c;
          *(undefined2 *)((int)peVar9 + -10) = 4;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1f049e;
          _Pack4();
          *(undefined4 *)local_1c = local_6c._0_4_;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = local_6c.mantissa._2_4_;
          *(undefined2 *)((int)&local_1c->mantissa + 6) = local_6c.mantissa._6_2_;
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1f04c0;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1f04d2;
          iVar5 = LMULS(10,iVar5);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,local_10->rightIndex);
        peVar10 = &local_6c;
        local_18 = (BitMap *)(iVar5 + (int)pSVar3->rightData);
        while (local_2c != 0) {
          local_3a._0_4_ = local_18->baseAddr;
          local_3a.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_3a.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          local_6c._0_4_ = local_14->baseAddr;
          local_6c.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_6c.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          *(extended80 **)((int)peVar10 + -4) = &local_3a;
          *(extended80 **)((int)peVar10 + -8) = &local_6c;
          *(undefined2 *)((int)peVar10 + -10) = 4;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1f054e;
          local_2c = local_2c + -1;
          _Pack4();
          *(undefined4 *)local_1c = local_6c._0_4_;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = local_6c.mantissa._2_4_;
          *(undefined2 *)((int)&local_1c->mantissa + 6) = local_6c.mantissa._6_2_;
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1f0570;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1f0582;
          iVar5 = LMULS(10,iVar5);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          iVar5 = local_10->rightStep;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1f0594;
          iVar5 = LMULS(10,iVar5);
          peVar10 = (extended80 *)((int)peVar10 + -10);
          local_18 = (BitMap *)(iVar5 + (int)local_18);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar11 + -4) = 0x1f05d0;
          iVar5 = GetBit(local_18,local_24);
          local_6c._0_4_ = local_14->baseAddr;
          local_6c.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_6c.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          *(undefined4 *)((int)peVar11 + -4) = 0x1f05ec;
          _L2X(iVar5,aeStack_62);
          *(extended80 **)((int)peVar11 + -4) = aeStack_62;
          *(extended80 **)((int)peVar11 + -8) = &local_6c;
          *(undefined2 *)((int)peVar11 + -10) = 4;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1f05f8;
          _Pack4();
          *(undefined4 *)local_1c = local_6c._0_4_;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = local_6c.mantissa._2_4_;
          *(undefined2 *)((int)&local_1c->mantissa + 6) = local_6c.mantissa._6_2_;
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1f061a;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1f062c;
          iVar5 = LMULS(10,iVar5);
          peVar11 = (extended80 *)((int)peVar11 + -10);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    else {
      if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
        return errDomain;
      }
      local_14 = local_10->leftData;
      local_20 = local_10->leftIndex;
      iVar5 = local_10->rightType;
      if (iVar5 == 3) {
        iVar5 = LMULS(10,local_10->rightIndex);
        peVar12 = &local_6c;
        local_18 = (BitMap *)(iVar5 + (int)pSVar2->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar12 + -4) = 0x1f06cc;
          iVar5 = GetBit(local_14,local_20);
          pBVar1 = local_18;
          *(undefined4 *)((int)peVar12 + -4) = 0x1f06da;
          _L2X(iVar5,&local_6c);
          *(BitMap **)((int)peVar12 + -4) = pBVar1;
          *(extended80 **)((int)peVar12 + -8) = &local_6c;
          *(undefined2 *)((int)peVar12 + -10) = 4;
          *(undefined4 *)((int)peVar12 + -0xe) = 0x1f06e4;
          puVar6 = (undefined4 *)_Pack4();
          *(undefined4 *)local_1c = *puVar6;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = puVar6[1];
          *(undefined2 *)((int)&local_1c->mantissa + 6) = *(undefined2 *)(puVar6 + 2);
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar12 + -0xe) = 0x1f0704;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_20 = local_10->leftStep + local_20;
          iVar5 = local_10->rightStep;
          *(undefined4 *)((int)peVar12 + -0xe) = 0x1f0722;
          iVar5 = LMULS(10,iVar5);
          peVar12 = (extended80 *)((int)peVar12 + -10);
          local_18 = (BitMap *)(iVar5 + (int)local_18);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        if ((int)(local_14->bounds).bottom * (int)(local_14->bounds).right == local_2c) {
          bVar13 = false;
          if ((local_20 == 0 && local_24 == 0) && local_28 == 0) {
            bVar13 = local_10->leftStep == 1;
          }
          bVar14 = false;
          if (bVar13) {
            bVar14 = local_10->rightStep == 1;
          }
          bVar13 = false;
          if (bVar14) {
            bVar13 = local_10->unknown0C == 1;
          }
          if (bVar13) {
            local_30 = (int)local_14->rowBytes >> 1;
            local_30 = LMULS((int)(local_14->bounds).bottom,local_30);
            local_14 = local_14 + 1;
            local_18 = local_18 + 1;
            local_1c = (extended80 *)((int)&local_1c[1].mantissa + 2);
            while (local_30 = local_30 + -1, local_30 != -1) {
              local_1c->sgn_and_exp =
                   *(ushort *)&local_18->baseAddr & *(ushort *)&local_14->baseAddr;
              local_14 = (BitMap *)((int)&local_14->baseAddr + 2);
              local_18 = (BitMap *)((int)&local_18->baseAddr + 2);
              local_1c = (extended80 *)((int)local_1c + 2);
            }
            return errNone;
          }
        }
        SetWatchCursor();
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_18,local_24);
          iVar4 = GetBit(local_14,local_20);
          iVar5 = LMULS(iVar4,iVar5);
          _L2X(iVar5,local_1c);
          iVar5 = LMULS(10,local_10->unknown0C);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_20 = local_10->leftStep + local_20;
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
  }
  return errNone;
}


