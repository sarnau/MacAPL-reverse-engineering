// ==== ScalarKernelAdd @ 001b0000  size 2284  callers: ScalarKernelAdd

/* A+B. int+int is a plain add.l (result tInt): no overflow check, 2147483647+1 wraps to
   -2147483648. Floats via FOADD. */

APLError __consulair ScalarKernelAdd(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *pBVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  extended80 *peVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 leftX;
  extended80 rightX;
  int count;
  int rightIndex;
  int leftIndex;
  void *dst;
  void *rightP;
  void *leftP;
  ScalarKernelArgs *argsSave;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  if (args->resultType == 2) {
    dst = (void *)(args->dstIndex * 4 + (int)args->dst);
    iVar4 = args->leftType;
    if (iVar4 == 2) {
      leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(int *)dst = *(int *)rightP + *(int *)leftP;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          leftP = (void *)(args->leftStep * 4 + (int)leftP);
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightIndex = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar1,rightIndex);
          *(int *)dst = iVar4 + *(int *)leftP;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          leftP = (void *)(args->leftStep * 4 + (int)leftP);
          rightIndex = args->rightStep + rightIndex;
        }
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftIndex = args->leftIndex;
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar1,leftIndex);
          *(int *)dst = *(int *)rightP + iVar4;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          leftIndex = args->leftStep + leftIndex;
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar2 = args->rightData;
        rightIndex = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar2,rightIndex);
          iVar3 = GetBit(pBVar1,leftIndex);
          *(int *)dst = iVar4 + iVar3;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          leftIndex = args->leftStep + leftIndex;
          rightIndex = args->rightStep + rightIndex;
        }
      }
    }
  }
  else {
    if (args->resultType != 3) {
      return errDomain;
    }
    iVar4 = LMULS(10,args->dstIndex);
    dst = (void *)(iVar4 + (int)args->dst);
    iVar4 = args->leftType;
    if (iVar4 == 2) {
      leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          _L2X(*(int *)rightP + *(int *)leftP,dst);
          iVar4 = LMULS(10,args->unknown0C);
          dst = (void *)(iVar4 + (int)dst);
          leftP = (void *)(args->leftStep * 4 + (int)leftP);
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar6 = &leftX;
        rightP = (void *)(iVar4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar4 = *(int *)leftP;
          *(undefined4 *)((int)peVar6 + -4) = 0x1b03b6;
          _L2X(iVar4,&leftX);
          *(void **)((int)peVar6 + -4) = rightP;
          *(extended80 **)((int)peVar6 + -8) = &leftX;
          *(undefined2 *)((int)peVar6 + -10) = 0;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x1b03be;
          puVar5 = (undefined4 *)_Pack4();
          *(undefined4 *)dst = *puVar5;
          *(undefined4 *)((int)dst + 4) = puVar5[1];
          *(undefined2 *)((int)dst + 8) = *(undefined2 *)(puVar5 + 2);
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x1b03de;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          leftP = (void *)(args->leftStep * 4 + (int)leftP);
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x1b03fe;
          iVar4 = LMULS(10,iVar4);
          peVar6 = (extended80 *)((int)peVar6 + -10);
          rightP = (void *)(iVar4 + (int)rightP);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightIndex = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar1,rightIndex);
          _L2X(iVar4 + *(int *)leftP,dst);
          iVar4 = LMULS(10,args->unknown0C);
          dst = (void *)(iVar4 + (int)dst);
          leftP = (void *)(args->leftStep * 4 + (int)leftP);
          rightIndex = args->rightStep + rightIndex;
        }
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,args->leftIndex);
      peVar7 = &leftX;
      peVar9 = &leftX;
      leftP = (void *)(iVar4 + (int)args->leftData);
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          leftX._0_4_ = *(undefined4 *)leftP;
          leftX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          leftX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          iVar4 = *(int *)rightP;
          *(undefined4 *)((int)peVar7 + -4) = 0x1b051e;
          _L2X(iVar4,&rightX);
          *(extended80 **)((int)peVar7 + -4) = &rightX;
          *(extended80 **)((int)peVar7 + -8) = &leftX;
          *(undefined2 *)((int)peVar7 + -10) = 0;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1b0528;
          _Pack4();
          *(undefined4 *)dst = leftX._0_4_;
          *(undefined4 *)((int)dst + 4) = leftX.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = leftX.mantissa._6_2_;
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1b054a;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1b055c;
          iVar4 = LMULS(10,iVar4);
          peVar7 = (extended80 *)((int)peVar7 + -10);
          leftP = (void *)(iVar4 + (int)leftP);
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar8 = &leftX;
        rightP = (void *)(iVar4 + (int)args->rightData);
        while (count != 0) {
          leftX._0_4_ = *(undefined4 *)leftP;
          leftX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          leftX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          *(void **)((int)peVar8 + -4) = rightP;
          *(extended80 **)((int)peVar8 + -8) = &leftX;
          *(undefined2 *)((int)peVar8 + -10) = 0;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1b05c4;
          _Pack4();
          *(undefined4 *)dst = leftX._0_4_;
          *(undefined4 *)((int)dst + 4) = leftX.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = leftX.mantissa._6_2_;
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1b05e6;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1b05f8;
          iVar4 = LMULS(10,iVar4);
          leftP = (void *)(iVar4 + (int)leftP);
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1b060a;
          iVar4 = LMULS(10,iVar4);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          rightP = (void *)(iVar4 + (int)rightP);
          count = count + -1;
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightIndex = args->rightIndex;
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar9 + -4) = 0x1b0644;
          iVar4 = GetBit(pBVar1,rightIndex);
          leftX._0_4_ = *(undefined4 *)leftP;
          leftX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          leftX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          *(undefined4 *)((int)peVar9 + -4) = 0x1b0660;
          _L2X(iVar4,&rightX);
          *(extended80 **)((int)peVar9 + -4) = &rightX;
          *(extended80 **)((int)peVar9 + -8) = &leftX;
          *(undefined2 *)((int)peVar9 + -10) = 0;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1b066a;
          _Pack4();
          *(undefined4 *)dst = leftX._0_4_;
          *(undefined4 *)((int)dst + 4) = leftX.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = leftX.mantissa._6_2_;
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1b068c;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1b069e;
          iVar4 = LMULS(10,iVar4);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          leftP = (void *)(iVar4 + (int)leftP);
          rightIndex = args->rightStep + rightIndex;
        }
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftIndex = args->leftIndex;
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar1,leftIndex);
          _L2X(*(int *)rightP + iVar4,dst);
          iVar4 = LMULS(10,args->unknown0C);
          dst = (void *)(iVar4 + (int)dst);
          leftIndex = args->leftStep + leftIndex;
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar10 = &leftX;
        rightP = (void *)(iVar4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar10 + -4) = 0x1b07b2;
          iVar4 = GetBit(pBVar1,leftIndex);
          *(undefined4 *)((int)peVar10 + -4) = 0x1b07c0;
          _L2X(iVar4,&leftX);
          *(void **)((int)peVar10 + -4) = rightP;
          *(extended80 **)((int)peVar10 + -8) = &leftX;
          *(undefined2 *)((int)peVar10 + -10) = 0;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1b07c8;
          puVar5 = (undefined4 *)_Pack4();
          *(undefined4 *)dst = *puVar5;
          *(undefined4 *)((int)dst + 4) = puVar5[1];
          *(undefined2 *)((int)dst + 8) = *(undefined2 *)(puVar5 + 2);
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1b07e8;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          leftIndex = args->leftStep + leftIndex;
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1b0806;
          iVar4 = LMULS(10,iVar4);
          peVar10 = (extended80 *)((int)peVar10 + -10);
          rightP = (void *)(iVar4 + (int)rightP);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar2 = args->rightData;
        rightIndex = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar2,rightIndex);
          iVar3 = GetBit(pBVar1,leftIndex);
          _L2X(iVar4 + iVar3,dst);
          iVar4 = LMULS(10,args->unknown0C);
          dst = (void *)(iVar4 + (int)dst);
          leftIndex = args->leftStep + leftIndex;
          rightIndex = args->rightStep + rightIndex;
        }
      }
    }
  }
  return errNone;
}


