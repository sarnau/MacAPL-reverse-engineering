// ==== ScalarKernelDivide @ 001e0000  size 1420  callers: ScalarKernelDivide

/* A/B, result float. No zero test: ints and floats via FODIV, so 1/0 = INF and 0/0 = NAN (SANE
   defaults) instead
    of DOMAIN ERROR and 1; bits/bits via LDIVS, whose zero divisor gives 2147483647.
    Type pairs: int with int/float; float with int/float/bits; bits with float/bits. BUG: int with
   bits (either
    order) gives errDomain ($1E0192, $1E052A). */

APLError __consulair ScalarKernelDivide(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  int dividend;
  int iVar2;
  undefined4 *puVar3;
  extended80 *peVar4;
  extended80 *peVar5;
  extended80 *peVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  DivResult DVar10;
  extended80 leftX;
  extended80 rightX;
  extended80 tmpX;
  int count;
  int rightIndex;
  int leftIndex;
  extended80 *dst;
  void *rightP;
  void *leftP;
  ScalarKernelArgs *argsSave;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  if (args->resultType != 3) {
    return errDomain;
  }
  iVar2 = LMULS(10,args->dstIndex);
  peVar4 = &leftX;
  dst = (extended80 *)(iVar2 + (int)args->dst);
  iVar2 = args->leftType;
  if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    if (args->rightType == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar2 = *(int *)rightP;
        *(undefined4 *)((int)peVar4 + -4) = 0x1e00a0;
        _L2X(iVar2,&tmpX);
        iVar2 = *(int *)leftP;
        *(undefined4 *)((int)peVar4 + -4) = 0x1e00ae;
        _L2X(iVar2,&leftX);
        *(extended80 **)((int)peVar4 + -4) = &tmpX;
        *(extended80 **)((int)peVar4 + -8) = &leftX;
        *(undefined2 *)((int)peVar4 + -10) = 6;
        *(undefined4 *)((int)peVar4 + -0xe) = 0x1e00ba;
        puVar3 = (undefined4 *)_Pack4();
        *(undefined4 *)dst = *puVar3;
        *(undefined4 *)((int)&dst->mantissa + 2) = puVar3[1];
        *(undefined2 *)((int)&dst->mantissa + 6) = *(undefined2 *)(puVar3 + 2);
        iVar2 = args->unknown0C;
        *(undefined4 *)((int)peVar4 + -0xe) = 0x1e00da;
        iVar2 = LMULS(10,iVar2);
        peVar4 = (extended80 *)((int)peVar4 + -10);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else {
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar2 = LMULS(10,args->rightIndex);
      peVar5 = &leftX;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar2 = *(int *)leftP;
        *(undefined4 *)((int)peVar5 + -4) = 0x1e013e;
        _L2X(iVar2,&leftX);
        *(void **)((int)peVar5 + -4) = rightP;
        *(extended80 **)((int)peVar5 + -8) = &leftX;
        *(undefined2 *)((int)peVar5 + -10) = 6;
        *(undefined4 *)((int)peVar5 + -0xe) = 0x1e0148;
        puVar3 = (undefined4 *)_Pack4();
        *(undefined4 *)dst = *puVar3;
        *(undefined4 *)((int)&dst->mantissa + 2) = puVar3[1];
        *(undefined2 *)((int)&dst->mantissa + 6) = *(undefined2 *)(puVar3 + 2);
        iVar2 = args->unknown0C;
        *(undefined4 *)((int)peVar5 + -0xe) = 0x1e0168;
        iVar2 = LMULS(10,iVar2);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar5 + -0xe) = 0x1e0188;
        iVar2 = LMULS(10,iVar2);
        peVar5 = (extended80 *)((int)peVar5 + -10);
        rightP = (void *)(iVar2 + (int)rightP);
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    peVar6 = &leftX;
    peVar8 = &leftX;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        leftX._0_4_ = *(undefined4 *)leftP;
        leftX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        leftX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        iVar2 = *(int *)rightP;
        *(undefined4 *)((int)peVar6 + -4) = 0x1e0224;
        _L2X(iVar2,&rightX);
        *(extended80 **)((int)peVar6 + -4) = &rightX;
        *(extended80 **)((int)peVar6 + -8) = &leftX;
        *(undefined2 *)((int)peVar6 + -10) = 6;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x1e0230;
        _Pack4();
        *(undefined4 *)dst = leftX._0_4_;
        *(undefined4 *)((int)&dst->mantissa + 2) = leftX.mantissa._2_4_;
        *(undefined2 *)((int)&dst->mantissa + 6) = leftX.mantissa._6_2_;
        iVar2 = args->unknown0C;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x1e0252;
        iVar2 = LMULS(10,iVar2);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x1e0264;
        iVar2 = LMULS(10,iVar2);
        peVar6 = (extended80 *)((int)peVar6 + -10);
        leftP = (void *)(iVar2 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      peVar7 = &leftX;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        leftX._0_4_ = *(undefined4 *)leftP;
        leftX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        leftX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        *(void **)((int)peVar7 + -4) = rightP;
        *(extended80 **)((int)peVar7 + -8) = &leftX;
        *(undefined2 *)((int)peVar7 + -10) = 6;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x1e02ce;
        _Pack4();
        *(undefined4 *)dst = leftX._0_4_;
        *(undefined4 *)((int)&dst->mantissa + 2) = leftX.mantissa._2_4_;
        *(undefined2 *)((int)&dst->mantissa + 6) = leftX.mantissa._6_2_;
        iVar2 = args->unknown0C;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x1e02f0;
        iVar2 = LMULS(10,iVar2);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x1e0302;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x1e0314;
        iVar2 = LMULS(10,iVar2);
        peVar7 = (extended80 *)((int)peVar7 + -10);
        rightP = (void *)(iVar2 + (int)rightP);
        count = count + -1;
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->rightData;
      rightIndex = args->rightIndex;
      while (count = count + -1, count != -1) {
        *(undefined4 *)((int)peVar8 + -4) = 0x1e034e;
        iVar2 = GetBit(pBVar1,rightIndex);
        leftX._0_4_ = *(undefined4 *)leftP;
        leftX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        leftX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        *(undefined4 *)((int)peVar8 + -4) = 0x1e036a;
        _L2X(iVar2,&rightX);
        *(extended80 **)((int)peVar8 + -4) = &rightX;
        *(extended80 **)((int)peVar8 + -8) = &leftX;
        *(undefined2 *)((int)peVar8 + -10) = 6;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x1e0376;
        _Pack4();
        *(undefined4 *)dst = leftX._0_4_;
        *(undefined4 *)((int)&dst->mantissa + 2) = leftX.mantissa._2_4_;
        *(undefined2 *)((int)&dst->mantissa + 6) = leftX.mantissa._6_2_;
        iVar2 = args->unknown0C;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x1e0398;
        iVar2 = LMULS(10,iVar2);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x1e03aa;
        iVar2 = LMULS(10,iVar2);
        peVar8 = (extended80 *)((int)peVar8 + -10);
        leftP = (void *)(iVar2 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else {
    if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
      return errDomain;
    }
    pBVar1 = args->leftData;
    leftIndex = args->leftIndex;
    iVar2 = args->rightType;
    if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      peVar9 = &leftX;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        *(undefined4 *)((int)peVar9 + -4) = 0x1e044a;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)peVar9 + -4) = 0x1e0458;
        _L2X(iVar2,&leftX);
        *(void **)((int)peVar9 + -4) = rightP;
        *(extended80 **)((int)peVar9 + -8) = &leftX;
        *(undefined2 *)((int)peVar9 + -10) = 6;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x1e0462;
        puVar3 = (undefined4 *)_Pack4();
        *(undefined4 *)dst = *puVar3;
        *(undefined4 *)((int)&dst->mantissa + 2) = puVar3[1];
        *(undefined2 *)((int)&dst->mantissa + 6) = *(undefined2 *)(puVar3 + 2);
        iVar2 = args->unknown0C;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x1e0482;
        iVar2 = LMULS(10,iVar2);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x1e04a0;
        iVar2 = LMULS(10,iVar2);
        peVar9 = (extended80 *)((int)peVar9 + -10);
        rightP = (void *)(iVar2 + (int)rightP);
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      bits = args->rightData;
      rightIndex = args->rightIndex;
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(bits,rightIndex);
        dividend = GetBit(pBVar1,leftIndex);
        DVar10 = LDIVS(iVar2,dividend);
        _L2X(DVar10.quot,dst);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  return errNone;
}


