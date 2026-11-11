// ==== ScalarKernelAdd @ 001b0000  size 2284  callers: ScalarKernelAdd

/* A+B. int+int is a plain add.l (result tInt): no overflow check, 2147483647+1 wraps to
   -2147483648. Floats via FOADD. */

APLError __consulair ScalarKernelAdd(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  undefined1 auVar2 [4];
  undefined1 auVar3 [4];
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  extended80 local_54;
  extended80 aeStack_4a [3];
  int local_2c;
  uint local_24;
  uint local_20;
  extended80 *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  undefined1 local_10 [4];
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)(aeStack_4a + 7);
  savedA5 = &A5;
  local_2c = args->count;
  local_10 = (undefined1  [4])args;
  if (args->resultType == 2) {
    local_1c = (extended80 *)(args->dstIndex * 4 + (int)args->dst);
    iVar5 = args->leftType;
    if (iVar5 == 2) {
      local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
      iVar5 = args->rightType;
      if (iVar5 == 2) {
        local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(int *)local_1c = *(int *)local_18 + *(int *)local_14;
          local_1c = (extended80 *)((int)local_1c + args->unknown0C * 4);
          local_14 = (BitMap *)((int)local_14 + args->leftStep * 4);
          local_18 = (BitMap *)((int)local_18 + args->rightStep * 4);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = args->rightData;
        local_24 = args->rightIndex;
        frameMarker = (undefined *)(aeStack_4a + 7);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_18,local_24);
          *(int *)local_1c = iVar5 + *(int *)local_14;
          local_1c = (extended80 *)((int)local_1c + *(int *)((int)local_10 + 0xc) * 4);
          local_14 = (BitMap *)((int)local_14 + *(int *)((int)local_10 + 0x1c) * 4);
          local_24 = *(int *)((int)local_10 + 0x2c) + local_24;
        }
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
        frameMarker = (undefined *)(aeStack_4a + 7);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_14,local_20);
          *(int *)local_1c = *(int *)local_18 + iVar5;
          local_1c = (extended80 *)((int)local_1c + *(int *)((int)local_10 + 0xc) * 4);
          local_20 = *(int *)((int)local_10 + 0x1c) + local_20;
          local_18 = (BitMap *)((int)local_18 + *(int *)((int)local_10 + 0x2c) * 4);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = args->rightData;
        local_24 = args->rightIndex;
        frameMarker = (undefined *)(aeStack_4a + 7);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_18,local_24);
          iVar4 = GetBit(local_14,local_20);
          *(int *)local_1c = iVar5 + iVar4;
          local_1c = (extended80 *)((int)local_1c + *(int *)((int)local_10 + 0xc) * 4);
          local_20 = *(int *)((int)local_10 + 0x1c) + local_20;
          local_24 = *(int *)((int)local_10 + 0x2c) + local_24;
        }
      }
    }
  }
  else {
    if (args->resultType != 3) {
      return errDomain;
    }
    iVar5 = LMULS(10,args->dstIndex);
    auVar2 = local_10;
    local_1c = (extended80 *)(iVar5 + (int)args->dst);
    iVar5 = *(int *)((int)local_10 + 0x10);
    if (iVar5 == 2) {
      local_14 = (BitMap *)
                 (*(int *)((int)local_10 + 0x18) * 4 + (int)*(void **)((int)local_10 + 0x14));
      iVar5 = *(int *)((int)local_10 + 0x20);
      if (iVar5 == 2) {
        local_18 = (BitMap *)
                   (*(int *)((int)local_10 + 0x28) * 4 + (int)*(void **)((int)local_10 + 0x24));
        while (local_2c = local_2c + -1, local_2c != -1) {
          _L2X(*(int *)local_18 + *(int *)local_14,local_1c);
          iVar5 = LMULS(10,*(int *)((int)local_10 + 0xc));
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_14 = (BitMap *)((int)local_14 + *(int *)((int)local_10 + 0x1c) * 4);
          local_18 = (BitMap *)((int)local_18 + *(int *)((int)local_10 + 0x2c) * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,*(int *)((int)local_10 + 0x28));
        peVar7 = &local_54;
        local_18 = (BitMap *)(iVar5 + (int)*(void **)((int)auVar2 + 0x24));
        while (pBVar1 = local_18, local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = *(int *)local_14;
          *(undefined4 *)((int)peVar7 + -4) = 0x1b03b6;
          _L2X(iVar5,&local_54);
          *(BitMap **)((int)peVar7 + -4) = pBVar1;
          *(extended80 **)((int)peVar7 + -8) = &local_54;
          *(undefined2 *)((int)peVar7 + -10) = 0;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1b03be;
          puVar6 = (undefined4 *)_Pack4();
          *(undefined4 *)local_1c = *puVar6;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = puVar6[1];
          *(undefined2 *)((int)&local_1c->mantissa + 6) = *(undefined2 *)(puVar6 + 2);
          iVar5 = *(int *)((int)local_10 + 0xc);
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1b03de;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_14 = (BitMap *)((int)local_14 + *(int *)((int)local_10 + 0x1c) * 4);
          iVar5 = *(int *)((int)local_10 + 0x2c);
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1b03fe;
          iVar5 = LMULS(10,iVar5);
          peVar7 = (extended80 *)((int)peVar7 + -10);
          local_18 = (BitMap *)(iVar5 + (int)local_18);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = *(void **)((int)local_10 + 0x24);
        local_24 = *(int *)((int)local_10 + 0x28);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_18,local_24);
          _L2X(iVar5 + *(int *)local_14,local_1c);
          iVar5 = LMULS(10,*(int *)((int)local_10 + 0xc));
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_14 = (BitMap *)((int)local_14 + *(int *)((int)local_10 + 0x1c) * 4);
          local_24 = *(int *)((int)local_10 + 0x2c) + local_24;
        }
      }
    }
    else if (iVar5 == 3) {
      iVar5 = LMULS(10,*(int *)((int)local_10 + 0x18));
      auVar3 = local_10;
      peVar8 = &local_54;
      peVar10 = &local_54;
      local_14 = (BitMap *)(iVar5 + (int)*(void **)((int)auVar2 + 0x14));
      iVar5 = *(int *)((int)local_10 + 0x20);
      if (iVar5 == 2) {
        local_18 = (BitMap *)
                   (*(int *)((int)local_10 + 0x28) * 4 + (int)*(void **)((int)local_10 + 0x24));
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_54._0_4_ = local_14->baseAddr;
          local_54.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_54.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          iVar5 = *(int *)local_18;
          *(undefined4 *)((int)peVar8 + -4) = 0x1b051e;
          _L2X(iVar5,aeStack_4a);
          *(extended80 **)((int)peVar8 + -4) = aeStack_4a;
          *(extended80 **)((int)peVar8 + -8) = &local_54;
          *(undefined2 *)((int)peVar8 + -10) = 0;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1b0528;
          _Pack4();
          *(undefined4 *)local_1c = local_54._0_4_;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = local_54.mantissa._2_4_;
          *(undefined2 *)((int)&local_1c->mantissa + 6) = local_54.mantissa._6_2_;
          iVar5 = *(int *)((int)local_10 + 0xc);
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1b054a;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          iVar5 = *(int *)((int)local_10 + 0x1c);
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1b055c;
          iVar5 = LMULS(10,iVar5);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          local_18 = (BitMap *)((int)local_18 + *(int *)((int)local_10 + 0x2c) * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,*(int *)((int)local_10 + 0x28));
        peVar9 = &local_54;
        local_18 = (BitMap *)(iVar5 + (int)*(void **)((int)auVar3 + 0x24));
        while (local_2c != 0) {
          local_54._0_4_ = local_14->baseAddr;
          local_54.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_54.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          *(BitMap **)((int)peVar9 + -4) = local_18;
          *(extended80 **)((int)peVar9 + -8) = &local_54;
          *(undefined2 *)((int)peVar9 + -10) = 0;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1b05c4;
          local_2c = local_2c + -1;
          _Pack4();
          *(undefined4 *)local_1c = local_54._0_4_;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = local_54.mantissa._2_4_;
          *(undefined2 *)((int)&local_1c->mantissa + 6) = local_54.mantissa._6_2_;
          iVar5 = *(int *)((int)local_10 + 0xc);
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1b05e6;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          iVar5 = *(int *)((int)local_10 + 0x1c);
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1b05f8;
          iVar5 = LMULS(10,iVar5);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          iVar5 = *(int *)((int)local_10 + 0x2c);
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1b060a;
          iVar5 = LMULS(10,iVar5);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          local_18 = (BitMap *)(iVar5 + (int)local_18);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = *(void **)((int)local_10 + 0x24);
        local_24 = *(int *)((int)local_10 + 0x28);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar10 + -4) = 0x1b0644;
          iVar5 = GetBit(local_18,local_24);
          local_54._0_4_ = local_14->baseAddr;
          local_54.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_54.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          *(undefined4 *)((int)peVar10 + -4) = 0x1b0660;
          _L2X(iVar5,aeStack_4a);
          *(extended80 **)((int)peVar10 + -4) = aeStack_4a;
          *(extended80 **)((int)peVar10 + -8) = &local_54;
          *(undefined2 *)((int)peVar10 + -10) = 0;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1b066a;
          _Pack4();
          *(undefined4 *)local_1c = local_54._0_4_;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = local_54.mantissa._2_4_;
          *(undefined2 *)((int)&local_1c->mantissa + 6) = local_54.mantissa._6_2_;
          iVar5 = *(int *)((int)local_10 + 0xc);
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1b068c;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          iVar5 = *(int *)((int)local_10 + 0x1c);
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1b069e;
          iVar5 = LMULS(10,iVar5);
          peVar10 = (extended80 *)((int)peVar10 + -10);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          local_24 = *(int *)((int)local_10 + 0x2c) + local_24;
        }
      }
    }
    else {
      if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
        return errDomain;
      }
      local_14 = *(void **)((int)local_10 + 0x14);
      local_20 = *(int *)((int)local_10 + 0x18);
      iVar5 = *(int *)((int)local_10 + 0x20);
      if (iVar5 == 2) {
        local_18 = (BitMap *)
                   (*(int *)((int)local_10 + 0x28) * 4 + (int)*(void **)((int)local_10 + 0x24));
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_14,local_20);
          _L2X(*(int *)local_18 + iVar5,local_1c);
          iVar5 = LMULS(10,*(int *)((int)local_10 + 0xc));
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_20 = *(int *)((int)local_10 + 0x1c) + local_20;
          local_18 = (BitMap *)((int)local_18 + *(int *)((int)local_10 + 0x2c) * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,*(int *)((int)local_10 + 0x28));
        peVar11 = &local_54;
        local_18 = (BitMap *)(iVar5 + (int)*(void **)((int)auVar2 + 0x24));
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar11 + -4) = 0x1b07b2;
          iVar5 = GetBit(local_14,local_20);
          pBVar1 = local_18;
          *(undefined4 *)((int)peVar11 + -4) = 0x1b07c0;
          _L2X(iVar5,&local_54);
          *(BitMap **)((int)peVar11 + -4) = pBVar1;
          *(extended80 **)((int)peVar11 + -8) = &local_54;
          *(undefined2 *)((int)peVar11 + -10) = 0;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1b07c8;
          puVar6 = (undefined4 *)_Pack4();
          *(undefined4 *)local_1c = *puVar6;
          *(undefined4 *)((int)&local_1c->mantissa + 2) = puVar6[1];
          *(undefined2 *)((int)&local_1c->mantissa + 6) = *(undefined2 *)(puVar6 + 2);
          iVar5 = *(int *)((int)local_10 + 0xc);
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1b07e8;
          iVar5 = LMULS(10,iVar5);
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_20 = *(int *)((int)local_10 + 0x1c) + local_20;
          iVar5 = *(int *)((int)local_10 + 0x2c);
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1b0806;
          iVar5 = LMULS(10,iVar5);
          peVar11 = (extended80 *)((int)peVar11 + -10);
          local_18 = (BitMap *)(iVar5 + (int)local_18);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = *(void **)((int)local_10 + 0x24);
        local_24 = *(int *)((int)local_10 + 0x28);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar5 = GetBit(local_18,local_24);
          iVar4 = GetBit(local_14,local_20);
          _L2X(iVar5 + iVar4,local_1c);
          iVar5 = LMULS(10,*(int *)((int)local_10 + 0xc));
          local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar5);
          local_20 = *(int *)((int)local_10 + 0x1c) + local_20;
          local_24 = *(int *)((int)local_10 + 0x2c) + local_24;
        }
      }
    }
  }
  return errNone;
}


