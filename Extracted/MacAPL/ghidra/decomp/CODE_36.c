// ==== ScalarKernelLess @ 00240000  size 2054  callers: ScalarKernelLess

/* A<B into the bit result (SetBit per element). char-char: unsigned byte compare (no DOMAIN ERROR);
   int-int: signed.
    With ct = quad-CT (absolute): float-int  a + ct < b  (correct tolerant <); int-float and
   float-float  a < b + ct  (BUG:
    the tolerance is on the wrong side, so equal values give 1: 1.5<1.5, 2<2.0). Bits against
   int/float/bits: exact. */

APLError __consulair ScalarKernelLess(ScalarKernelArgs *args)

{
  BitMap *bits;
  BitMap *pBVar1;
  BitMap *bits_00;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  extended80 *peVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  char cVar11;
  bool bVar12;
  bool bVar13;
  char cVar14;
  extended80 tmpX;
  extended80 convX;
  extended80 ct;
  int bit_or_wordCount;
  int count;
  int dstIndex;
  int rightIndex;
  int leftIndex;
  BitMap *dst;
  void *rightP;
  void *leftP;
  ScalarKernelArgs *argsSave;
  undefined *savedA5;
  undefined *frameMarker;
  
  iVar2 = (int)gCurTask;
  ct._0_4_ = *(undefined4 *)&gTasks[iVar2].quadCT;
  ct.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar2].quadCT.mantissa + 2);
  ct.mantissa._6_2_ = (undefined2)gTasks[iVar2].quadCT.mantissa;
  count = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  bits = args->dst;
  dstIndex = args->dstIndex;
  iVar2 = args->leftType;
  if (iVar2 == 1) {
    if (args->rightType != 1) {
      return errDomain;
    }
    SetBit(bits,dstIndex,
           (int)(short)(*(byte *)(args->leftIndex + (int)args->leftData) <
                       *(byte *)(args->rightIndex + (int)args->rightData)));
  }
  else if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        SetBit(bits,dstIndex,(int)(short)(*(int *)leftP < *(int *)rightP));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      peVar6 = &tmpX;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        tmpX._0_4_ = *(undefined4 *)rightP;
        tmpX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
        tmpX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
        *(extended80 **)((int)peVar6 + -4) = &ct;
        *(extended80 **)((int)peVar6 + -8) = &tmpX;
        *(undefined2 *)((int)peVar6 + -10) = 0;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2401b2;
        piVar4 = (int *)_Pack4();
        iVar2 = *piVar4;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2401bc;
        _L2X(iVar2,&convX);
        *(extended80 **)((int)peVar6 + -0xe) = &convX;
        *(extended80 **)((int)peVar6 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar11 = '\0';
        bVar12 = false;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x2401c8;
        _Pack4();
        *(undefined4 *)((int)peVar6 + -0x18) = 0x2401e4;
        SetBit(bits,dstIndex,(int)(short)(!bVar12 && cVar14 == cVar11));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar6 + -0x18) = 0x24020c;
        iVar2 = LMULS(10,iVar2);
        peVar6 = (extended80 *)((int)peVar6 + -0x14);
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
        iVar2 = GetBit(pBVar1,rightIndex);
        SetBit(bits,dstIndex,(int)(short)(*(int *)leftP < iVar2));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    peVar7 = &tmpX;
    peVar9 = &tmpX;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count != 0) {
        tmpX._0_4_ = *(undefined4 *)leftP;
        tmpX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        tmpX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        *(extended80 **)((int)peVar7 + -4) = &ct;
        *(extended80 **)((int)peVar7 + -8) = &tmpX;
        *(undefined2 *)((int)peVar7 + -10) = 0;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x240330;
        _Pack4();
        iVar2 = *(int *)rightP;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x24033e;
        _L2X(iVar2,&convX);
        *(extended80 **)((int)peVar7 + -0xe) = &convX;
        *(extended80 **)((int)peVar7 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar7 + -0x14) = 10;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar7 + -0x18) = 0x24034a;
        _Pack4();
        *(undefined4 *)((int)peVar7 + -0x18) = 0x240366;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar7 + -0x18) = 0x240380;
        iVar2 = LMULS(10,iVar2);
        peVar7 = (extended80 *)((int)peVar7 + -0x14);
        leftP = (void *)(iVar2 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
        count = count + -1;
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      peVar8 = &tmpX;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        tmpX._0_4_ = *(undefined4 *)rightP;
        tmpX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
        tmpX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
        *(extended80 **)((int)peVar8 + -4) = &ct;
        *(extended80 **)((int)peVar8 + -8) = &tmpX;
        *(undefined2 *)((int)peVar8 + -10) = 0;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x2403ea;
        uVar5 = _Pack4();
        *(extended80 **)((int)peVar8 + -0xe) = &tmpX;
        *(undefined4 *)((int)peVar8 + -0x12) = uVar5;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar8 + -0x18) = 0x2403f6;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x18) = 0x240412;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x24042c;
        LMULS(10,iVar2);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x24043e;
        iVar2 = LMULS(10,iVar2);
        peVar8 = (extended80 *)((int)peVar8 + -0x14);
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
        *(undefined4 *)((int)peVar9 + -4) = 0x24047a;
        iVar2 = GetBit(pBVar1,rightIndex);
        *(undefined4 *)((int)peVar9 + -4) = 0x240488;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar9 + -4) = &tmpX;
        *(void **)((int)peVar9 + -8) = leftP;
        *(undefined2 *)((int)peVar9 + -10) = 10;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar9 + -0xe) = 0x240492;
        _Pack4();
        *(undefined4 *)((int)peVar9 + -0xe) = 0x2404a8;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x2404c2;
        iVar2 = LMULS(10,iVar2);
        peVar9 = (extended80 *)((int)peVar9 + -10);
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
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(pBVar1,leftIndex);
        SetBit(bits,dstIndex,(int)(short)(iVar2 < *(int *)rightP));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      peVar10 = &tmpX;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        *(undefined4 *)((int)peVar10 + -4) = 0x2405dc;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)peVar10 + -4) = 0x2405ea;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar10 + -4) = &tmpX;
        *(void **)((int)peVar10 + -8) = rightP;
        *(undefined2 *)((int)peVar10 + -10) = 10;
        cVar11 = '\0';
        bVar12 = false;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar10 + -0xe) = 0x2405f4;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x24060a;
        SetBit(bits,dstIndex,(int)(short)(!bVar12 && cVar14 == cVar11));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x240630;
        iVar2 = LMULS(10,iVar2);
        peVar10 = (extended80 *)((int)peVar10 + -10);
        rightP = (void *)(iVar2 + (int)rightP);
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      bits_00 = args->rightData;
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
          bit_or_wordCount = LMULS((int)(pBVar1->bounds).bottom,(int)pBVar1->rowBytes >> 1);
          leftP = pBVar1 + 1;
          rightP = bits_00 + 1;
          dst = bits + 1;
          while (bit_or_wordCount = bit_or_wordCount + -1, bit_or_wordCount != -1) {
            *(ushort *)&dst->baseAddr = *(ushort *)rightP & ~*(ushort *)leftP;
            leftP = (void *)((int)leftP + 2);
            rightP = (void *)((int)rightP + 2);
            dst = (BitMap *)((int)&dst->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(bits_00,rightIndex);
        iVar3 = GetBit(pBVar1,leftIndex);
        SetBit(bits,dstIndex,(int)(short)(iVar3 < iVar2));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  return errNone;
}


