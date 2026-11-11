// ==== ScalarKernelDivide @ 001e0000  size 1420  callers: ScalarKernelDivide

/* A/B, result float. No zero test: ints and floats via FODIV, so 1/0 = INF and 0/0 = NAN (SANE
   defaults) instead of DOMAIN ERROR and 1; bits/bits via LDIVS, whose zero divisor gives
   2147483647. */

APLError __consulair ScalarKernelDivide(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  undefined1 auVar2 [4];
  undefined1 auVar3 [4];
  int dividend;
  int iVar4;
  undefined4 *puVar5;
  extended80 *peVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  DivResult DVar12;
  extended80 local_5e;
  extended80 aeStack_54 [3];
  extended80 eStack_36;
  int local_2c;
  uint local_24;
  uint local_20;
  extended80 *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  undefined1 local_10 [4];
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)(aeStack_54 + 8);
  savedA5 = &A5;
  local_2c = args->count;
  if (args->resultType != 3) {
    return errDomain;
  }
  local_10 = (undefined1  [4])args;
  iVar4 = LMULS(10,args->dstIndex);
  auVar2 = local_10;
  peVar6 = &local_5e;
  local_1c = (extended80 *)(iVar4 + (int)args->dst);
  iVar4 = *(int *)((int)local_10 + 0x10);
  if (iVar4 == 2) {
    local_14 = (BitMap *)
               (*(int *)((int)local_10 + 0x18) * 4 + (int)*(void **)((int)local_10 + 0x14));
    if (*(int *)((int)local_10 + 0x20) == 2) {
      local_18 = (BitMap *)
                 (*(int *)((int)local_10 + 0x28) * 4 + (int)*(void **)((int)local_10 + 0x24));
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar4 = *(int *)local_18;
        *(undefined4 *)((int)peVar6 + -4) = 0x1e00a0;
        _L2X(iVar4,&eStack_36);
        iVar4 = *(int *)local_14;
        *(undefined4 *)((int)peVar6 + -4) = 0x1e00ae;
        _L2X(iVar4,&local_5e);
        *(extended80 **)((int)peVar6 + -4) = &eStack_36;
        *(extended80 **)((int)peVar6 + -8) = &local_5e;
        *(undefined2 *)((int)peVar6 + -10) = 6;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x1e00ba;
        puVar5 = (undefined4 *)_Pack4();
        *(undefined4 *)local_1c = *puVar5;
        *(undefined4 *)((int)&local_1c->mantissa + 2) = puVar5[1];
        *(undefined2 *)((int)&local_1c->mantissa + 6) = *(undefined2 *)(puVar5 + 2);
        iVar4 = *(int *)((int)local_10 + 0xc);
        *(undefined4 *)((int)peVar6 + -0xe) = 0x1e00da;
        iVar4 = LMULS(10,iVar4);
        peVar6 = (extended80 *)((int)peVar6 + -10);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_14 = (BitMap *)((int)local_14 + *(int *)((int)local_10 + 0x1c) * 4);
        local_18 = (BitMap *)((int)local_18 + *(int *)((int)local_10 + 0x2c) * 4);
      }
    }
    else {
      if (*(int *)((int)local_10 + 0x20) != 3) {
        return errDomain;
      }
      iVar4 = LMULS(10,*(int *)((int)local_10 + 0x28));
      peVar7 = &local_5e;
      local_18 = (BitMap *)(iVar4 + (int)*(void **)((int)auVar2 + 0x24));
      while (pBVar1 = local_18, local_2c = local_2c + -1, local_2c != -1) {
        iVar4 = *(int *)local_14;
        *(undefined4 *)((int)peVar7 + -4) = 0x1e013e;
        _L2X(iVar4,&local_5e);
        *(BitMap **)((int)peVar7 + -4) = pBVar1;
        *(extended80 **)((int)peVar7 + -8) = &local_5e;
        *(undefined2 *)((int)peVar7 + -10) = 6;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x1e0148;
        puVar5 = (undefined4 *)_Pack4();
        *(undefined4 *)local_1c = *puVar5;
        *(undefined4 *)((int)&local_1c->mantissa + 2) = puVar5[1];
        *(undefined2 *)((int)&local_1c->mantissa + 6) = *(undefined2 *)(puVar5 + 2);
        iVar4 = *(int *)((int)local_10 + 0xc);
        *(undefined4 *)((int)peVar7 + -0xe) = 0x1e0168;
        iVar4 = LMULS(10,iVar4);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_14 = (BitMap *)((int)local_14 + *(int *)((int)local_10 + 0x1c) * 4);
        iVar4 = *(int *)((int)local_10 + 0x2c);
        *(undefined4 *)((int)peVar7 + -0xe) = 0x1e0188;
        iVar4 = LMULS(10,iVar4);
        peVar7 = (extended80 *)((int)peVar7 + -10);
        local_18 = (BitMap *)(iVar4 + (int)local_18);
      }
    }
  }
  else if (iVar4 == 3) {
    iVar4 = LMULS(10,*(int *)((int)local_10 + 0x18));
    auVar3 = local_10;
    peVar8 = &local_5e;
    peVar10 = &local_5e;
    local_14 = (BitMap *)(iVar4 + (int)*(void **)((int)auVar2 + 0x14));
    iVar4 = *(int *)((int)local_10 + 0x20);
    if (iVar4 == 2) {
      local_18 = (BitMap *)
                 (*(int *)((int)local_10 + 0x28) * 4 + (int)*(void **)((int)local_10 + 0x24));
      while (local_2c = local_2c + -1, local_2c != -1) {
        local_5e._0_4_ = local_14->baseAddr;
        local_5e.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
        local_5e.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
        iVar4 = *(int *)local_18;
        *(undefined4 *)((int)peVar8 + -4) = 0x1e0224;
        _L2X(iVar4,aeStack_54);
        *(extended80 **)((int)peVar8 + -4) = aeStack_54;
        *(extended80 **)((int)peVar8 + -8) = &local_5e;
        *(undefined2 *)((int)peVar8 + -10) = 6;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x1e0230;
        _Pack4();
        *(undefined4 *)local_1c = local_5e._0_4_;
        *(undefined4 *)((int)&local_1c->mantissa + 2) = local_5e.mantissa._2_4_;
        *(undefined2 *)((int)&local_1c->mantissa + 6) = local_5e.mantissa._6_2_;
        iVar4 = *(int *)((int)local_10 + 0xc);
        *(undefined4 *)((int)peVar8 + -0xe) = 0x1e0252;
        iVar4 = LMULS(10,iVar4);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        iVar4 = *(int *)((int)local_10 + 0x1c);
        *(undefined4 *)((int)peVar8 + -0xe) = 0x1e0264;
        iVar4 = LMULS(10,iVar4);
        peVar8 = (extended80 *)((int)peVar8 + -10);
        local_14 = (BitMap *)(iVar4 + (int)local_14);
        local_18 = (BitMap *)((int)local_18 + *(int *)((int)local_10 + 0x2c) * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,*(int *)((int)local_10 + 0x28));
      peVar9 = &local_5e;
      local_18 = (BitMap *)(iVar4 + (int)*(void **)((int)auVar3 + 0x24));
      while (local_2c != 0) {
        local_5e._0_4_ = local_14->baseAddr;
        local_5e.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
        local_5e.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
        *(BitMap **)((int)peVar9 + -4) = local_18;
        *(extended80 **)((int)peVar9 + -8) = &local_5e;
        *(undefined2 *)((int)peVar9 + -10) = 6;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x1e02ce;
        local_2c = local_2c + -1;
        _Pack4();
        *(undefined4 *)local_1c = local_5e._0_4_;
        *(undefined4 *)((int)&local_1c->mantissa + 2) = local_5e.mantissa._2_4_;
        *(undefined2 *)((int)&local_1c->mantissa + 6) = local_5e.mantissa._6_2_;
        iVar4 = *(int *)((int)local_10 + 0xc);
        *(undefined4 *)((int)peVar9 + -0xe) = 0x1e02f0;
        iVar4 = LMULS(10,iVar4);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        iVar4 = *(int *)((int)local_10 + 0x1c);
        *(undefined4 *)((int)peVar9 + -0xe) = 0x1e0302;
        iVar4 = LMULS(10,iVar4);
        local_14 = (BitMap *)(iVar4 + (int)local_14);
        iVar4 = *(int *)((int)local_10 + 0x2c);
        *(undefined4 *)((int)peVar9 + -0xe) = 0x1e0314;
        iVar4 = LMULS(10,iVar4);
        peVar9 = (extended80 *)((int)peVar9 + -10);
        local_18 = (BitMap *)(iVar4 + (int)local_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      local_18 = *(void **)((int)local_10 + 0x24);
      local_24 = *(int *)((int)local_10 + 0x28);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar10 + -4) = 0x1e034e;
        iVar4 = GetBit(local_18,local_24);
        local_5e._0_4_ = local_14->baseAddr;
        local_5e.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
        local_5e.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
        *(undefined4 *)((int)peVar10 + -4) = 0x1e036a;
        _L2X(iVar4,aeStack_54);
        *(extended80 **)((int)peVar10 + -4) = aeStack_54;
        *(extended80 **)((int)peVar10 + -8) = &local_5e;
        *(undefined2 *)((int)peVar10 + -10) = 6;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x1e0376;
        _Pack4();
        *(undefined4 *)local_1c = local_5e._0_4_;
        *(undefined4 *)((int)&local_1c->mantissa + 2) = local_5e.mantissa._2_4_;
        *(undefined2 *)((int)&local_1c->mantissa + 6) = local_5e.mantissa._6_2_;
        iVar4 = *(int *)((int)local_10 + 0xc);
        *(undefined4 *)((int)peVar10 + -0xe) = 0x1e0398;
        iVar4 = LMULS(10,iVar4);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        iVar4 = *(int *)((int)local_10 + 0x1c);
        *(undefined4 *)((int)peVar10 + -0xe) = 0x1e03aa;
        iVar4 = LMULS(10,iVar4);
        peVar10 = (extended80 *)((int)peVar10 + -10);
        local_14 = (BitMap *)(iVar4 + (int)local_14);
        local_24 = *(int *)((int)local_10 + 0x2c) + local_24;
      }
    }
  }
  else {
    if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
      return errDomain;
    }
    local_14 = *(void **)((int)local_10 + 0x14);
    local_20 = *(int *)((int)local_10 + 0x18);
    iVar4 = *(int *)((int)local_10 + 0x20);
    if (iVar4 == 3) {
      iVar4 = LMULS(10,*(int *)((int)local_10 + 0x28));
      peVar11 = &local_5e;
      local_18 = (BitMap *)(iVar4 + (int)*(void **)((int)auVar2 + 0x24));
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar11 + -4) = 0x1e044a;
        iVar4 = GetBit(local_14,local_20);
        pBVar1 = local_18;
        *(undefined4 *)((int)peVar11 + -4) = 0x1e0458;
        _L2X(iVar4,&local_5e);
        *(BitMap **)((int)peVar11 + -4) = pBVar1;
        *(extended80 **)((int)peVar11 + -8) = &local_5e;
        *(undefined2 *)((int)peVar11 + -10) = 6;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x1e0462;
        puVar5 = (undefined4 *)_Pack4();
        *(undefined4 *)local_1c = *puVar5;
        *(undefined4 *)((int)&local_1c->mantissa + 2) = puVar5[1];
        *(undefined2 *)((int)&local_1c->mantissa + 6) = *(undefined2 *)(puVar5 + 2);
        iVar4 = *(int *)((int)local_10 + 0xc);
        *(undefined4 *)((int)peVar11 + -0xe) = 0x1e0482;
        iVar4 = LMULS(10,iVar4);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_20 = *(int *)((int)local_10 + 0x1c) + local_20;
        iVar4 = *(int *)((int)local_10 + 0x2c);
        *(undefined4 *)((int)peVar11 + -0xe) = 0x1e04a0;
        iVar4 = LMULS(10,iVar4);
        peVar11 = (extended80 *)((int)peVar11 + -10);
        local_18 = (BitMap *)(iVar4 + (int)local_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      local_18 = *(void **)((int)local_10 + 0x24);
      local_24 = *(int *)((int)local_10 + 0x28);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar4 = GetBit(local_18,local_24);
        dividend = GetBit(local_14,local_20);
        DVar12 = LDIVS(iVar4,dividend);
        _L2X(DVar12.quot,local_1c);
        iVar4 = LMULS(10,*(int *)((int)local_10 + 0xc));
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_20 = *(int *)((int)local_10 + 0x1c) + local_20;
        local_24 = *(int *)((int)local_10 + 0x2c) + local_24;
      }
    }
  }
  return errNone;
}


