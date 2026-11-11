// ==== ScalarKernelMultiply @ 001f0000  size 2266  callers: ScalarKernelMultiply

/* AxB, result always float (SelectScalarKernel): ints converted with L2X, then FOMUL (no overflow).
   The
    integer-result branches are unreachable. BUG: the float branch's bits x bits fast path
   (same-size bitmaps, all
    indices 0, steps 1) is copied from the bit-result code: it skips a 14-byte BitMap header in the
   float result
    and ANDs raw bitmap words into it ($1F07C4-$1F0808). Its entry test reads A6-$24, which is never
   written
    ($1F0764), and checks only the left bitmap's size ($1F0740). */

APLError __consulair ScalarKernelMultiply(ScalarKernelArgs *args)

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
  extended80 *peVar11;
  bool bVar12;
  bool bVar13;
  extended80 accX;
  extended80 rightX;
  extended80 leftX;
  extended80 tmpX;
  int wordCount;
  int count;
  int dstIndex;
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
      if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->rightData;
      rightIndex = args->rightIndex;
      while (count = count + -1, count != -1) {
        iVar4 = GetBit(pBVar1,rightIndex);
        iVar4 = LMULS(iVar4,*(int *)leftP);
        *(int *)dst = iVar4;
        dst = (void *)(args->unknown0C * 4 + (int)dst);
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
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
          iVar4 = LMULS(iVar4,*(int *)rightP);
          *(int *)dst = iVar4;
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
    peVar6 = &accX;
    dst = (void *)(iVar4 + (int)args->dst);
    iVar4 = args->leftType;
    if (iVar4 == 2) {
      leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
      if (args->rightType == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar4 = *(int *)rightP;
          *(undefined4 *)((int)peVar6 + -4) = 0x1f02d0;
          _L2X(iVar4,&tmpX);
          iVar4 = *(int *)leftP;
          *(undefined4 *)((int)peVar6 + -4) = 0x1f02de;
          _L2X(iVar4,&leftX);
          accX._0_4_ = leftX._0_4_;
          accX.mantissa._2_4_ = leftX.mantissa._2_4_;
          accX.mantissa._6_2_ = leftX.mantissa._6_2_;
          *(extended80 **)((int)peVar6 + -4) = &tmpX;
          *(extended80 **)((int)peVar6 + -8) = &accX;
          *(undefined2 *)((int)peVar6 + -10) = 4;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x1f02fe;
          _Pack4();
          *(undefined4 *)dst = accX._0_4_;
          *(undefined4 *)((int)dst + 4) = accX.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = accX.mantissa._6_2_;
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x1f0320;
          iVar4 = LMULS(10,iVar4);
          peVar6 = (extended80 *)((int)peVar6 + -10);
          dst = (void *)(iVar4 + (int)dst);
          leftP = (void *)(args->leftStep * 4 + (int)leftP);
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else {
        if (args->rightType != 3) {
          return errDomain;
        }
        iVar4 = LMULS(10,args->rightIndex);
        peVar7 = &accX;
        rightP = (void *)(iVar4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          tmpX._0_4_ = *(undefined4 *)rightP;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
          iVar4 = *(int *)leftP;
          *(undefined4 *)((int)peVar7 + -4) = 0x1f0396;
          _L2X(iVar4,&accX);
          *(extended80 **)((int)peVar7 + -4) = &tmpX;
          *(extended80 **)((int)peVar7 + -8) = &accX;
          *(undefined2 *)((int)peVar7 + -10) = 4;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1f03a2;
          puVar5 = (undefined4 *)_Pack4();
          *(undefined4 *)dst = *puVar5;
          *(undefined4 *)((int)dst + 4) = puVar5[1];
          *(undefined2 *)((int)dst + 8) = *(undefined2 *)(puVar5 + 2);
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1f03c2;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          leftP = (void *)(args->leftStep * 4 + (int)leftP);
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1f03e2;
          iVar4 = LMULS(10,iVar4);
          peVar7 = (extended80 *)((int)peVar7 + -10);
          rightP = (void *)(iVar4 + (int)rightP);
        }
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,args->leftIndex);
      peVar8 = &accX;
      peVar10 = &accX;
      leftP = (void *)(iVar4 + (int)args->leftData);
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          accX._0_4_ = *(undefined4 *)leftP;
          accX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          accX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          iVar4 = *(int *)rightP;
          *(undefined4 *)((int)peVar8 + -4) = 0x1f0492;
          tmpX._0_4_ = accX._0_4_;
          tmpX.mantissa._2_4_ = accX.mantissa._2_4_;
          tmpX.mantissa._6_2_ = accX.mantissa._6_2_;
          _L2X(iVar4,&rightX);
          *(extended80 **)((int)peVar8 + -4) = &rightX;
          *(extended80 **)((int)peVar8 + -8) = &accX;
          *(undefined2 *)((int)peVar8 + -10) = 4;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1f049e;
          _Pack4();
          *(undefined4 *)dst = accX._0_4_;
          *(undefined4 *)((int)dst + 4) = accX.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = accX.mantissa._6_2_;
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1f04c0;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1f04d2;
          iVar4 = LMULS(10,iVar4);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          leftP = (void *)(iVar4 + (int)leftP);
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar9 = &accX;
        rightP = (void *)(iVar4 + (int)args->rightData);
        while (count != 0) {
          tmpX._0_4_ = *(undefined4 *)rightP;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
          accX._0_4_ = *(undefined4 *)leftP;
          accX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          accX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          *(extended80 **)((int)peVar9 + -4) = &tmpX;
          *(extended80 **)((int)peVar9 + -8) = &accX;
          *(undefined2 *)((int)peVar9 + -10) = 4;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1f054e;
          _Pack4();
          *(undefined4 *)dst = accX._0_4_;
          *(undefined4 *)((int)dst + 4) = accX.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = accX.mantissa._6_2_;
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1f0570;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1f0582;
          iVar4 = LMULS(10,iVar4);
          leftP = (void *)(iVar4 + (int)leftP);
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1f0594;
          iVar4 = LMULS(10,iVar4);
          peVar9 = (extended80 *)((int)peVar9 + -10);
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
          *(undefined4 *)((int)peVar10 + -4) = 0x1f05d0;
          iVar4 = GetBit(pBVar1,rightIndex);
          accX._0_4_ = *(undefined4 *)leftP;
          accX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          accX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          *(undefined4 *)((int)peVar10 + -4) = 0x1f05ec;
          _L2X(iVar4,&rightX);
          *(extended80 **)((int)peVar10 + -4) = &rightX;
          *(extended80 **)((int)peVar10 + -8) = &accX;
          *(undefined2 *)((int)peVar10 + -10) = 4;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1f05f8;
          _Pack4();
          *(undefined4 *)dst = accX._0_4_;
          *(undefined4 *)((int)dst + 4) = accX.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = accX.mantissa._6_2_;
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1f061a;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1f062c;
          iVar4 = LMULS(10,iVar4);
          peVar10 = (extended80 *)((int)peVar10 + -10);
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
      if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar11 = &accX;
        rightP = (void *)(iVar4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar11 + -4) = 0x1f06cc;
          iVar4 = GetBit(pBVar1,leftIndex);
          *(undefined4 *)((int)peVar11 + -4) = 0x1f06da;
          _L2X(iVar4,&accX);
          *(void **)((int)peVar11 + -4) = rightP;
          *(extended80 **)((int)peVar11 + -8) = &accX;
          *(undefined2 *)((int)peVar11 + -10) = 4;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1f06e4;
          puVar5 = (undefined4 *)_Pack4();
          *(undefined4 *)dst = *puVar5;
          *(undefined4 *)((int)dst + 4) = puVar5[1];
          *(undefined2 *)((int)dst + 8) = *(undefined2 *)(puVar5 + 2);
          iVar4 = args->unknown0C;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1f0704;
          iVar4 = LMULS(10,iVar4);
          dst = (void *)(iVar4 + (int)dst);
          leftIndex = args->leftStep + leftIndex;
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1f0722;
          iVar4 = LMULS(10,iVar4);
          peVar11 = (extended80 *)((int)peVar11 + -10);
          rightP = (void *)(iVar4 + (int)rightP);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar2 = args->rightData;
        rightIndex = args->rightIndex;
        if ((int)(pBVar1->bounds).bottom * (int)(pBVar1->bounds).right == count) {
          bVar12 = false;
          if ((leftIndex == 0 && rightIndex == 0) && dstIndex == 0) {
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
            wordCount = LMULS((int)(pBVar1->bounds).bottom,(int)pBVar1->rowBytes >> 1);
            leftP = pBVar1 + 1;
            rightP = pBVar2 + 1;
            dst = (void *)((int)dst + 0xe);
            while (wordCount = wordCount + -1, wordCount != -1) {
              *(ushort *)dst = *(ushort *)rightP & *(ushort *)leftP;
              leftP = (void *)((int)leftP + 2);
              rightP = (void *)((int)rightP + 2);
              dst = (void *)((int)dst + 2);
            }
            return errNone;
          }
        }
        SetWatchCursor();
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar2,rightIndex);
          iVar3 = GetBit(pBVar1,leftIndex);
          iVar4 = LMULS(iVar3,iVar4);
          _L2X(iVar4,dst);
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


