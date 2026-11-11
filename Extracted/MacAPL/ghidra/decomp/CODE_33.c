// ==== DyEqual @ 00210000  size 2312  callers: DyEqual

/* A=B into the bit result args->dst (result type must be tBits/tPictureBits, else errDomain);
   SetBit per element.
    char-char, int-int, bits-int: exact. ct = quad-CT (absolute): float-float |a-b| < ct (FOSUB,
   AbsX, FOCPX);
    int-float y-ct < x < y+ct ($2101FE sgt, $21024C bcc). Strict '<': with quad-CT 0 equal floats
   compare unequal.
    BUG: float-int ($2103AE-$210422) tests x+ct < y (scs) and then x-ct > y (ble), which can't both
   hold, so
    (6 div 2)=3 and 1.0=1 give 0 (3=6 div 2 gives 1). float-bits and bits-float compare exactly
   (FOCMP + seq,
    $210592/$2106F4). bits-bits has a whole-bitmap fast path that checks only the left bitmap's size
   ($210754). */

APLError __consulair DyEqual(ScalarKernelArgs *args)

{
  BitMap *bits;
  BitMap *pBVar1;
  BitMap *bits_00;
  int iVar2;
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
  extended80 diffX;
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
    leftP = (void *)(args->leftIndex + (int)args->leftData);
    if (args->rightType != 1) {
      return errDomain;
    }
    rightP = (void *)(args->rightIndex + (int)args->rightData);
    while (count = count + -1, count != -1) {
      SetBit(bits,dstIndex,(int)(short)(*(char *)leftP == *(char *)rightP));
      dstIndex = args->unknown0C + dstIndex;
      leftP = (void *)(args->leftStep + (int)leftP);
      rightP = (void *)(args->rightStep + (int)rightP);
    }
  }
  else if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        SetBit(bits,dstIndex,(int)(short)(*(int *)leftP == *(int *)rightP));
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
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2101e8;
        piVar4 = (int *)_Pack4();
        iVar2 = *piVar4;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2101f2;
        _L2X(iVar2,&convX);
        *(extended80 **)((int)peVar6 + -0xe) = &convX;
        *(extended80 **)((int)peVar6 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar11 = '\0';
        bVar12 = false;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x2101fe;
        _Pack4();
        puVar5 = (undefined1 *)((int)peVar6 + -0x14);
        if (bVar12 || cVar14 != cVar11) {
LAB_00210254:
          cVar11 = '\0';
          peVar6 = (extended80 *)puVar5;
        }
        else {
          tmpX._0_4_ = *(undefined4 *)rightP;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
          *(extended80 **)((int)peVar6 + -0x18) = &ct;
          *(extended80 **)((int)peVar6 + -0x1c) = &tmpX;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210236;
          piVar4 = (int *)_Pack4();
          iVar2 = *piVar4;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210240;
          _L2X(iVar2,&convX);
          *(extended80 **)((int)peVar6 + -0x22) = &convX;
          *(extended80 **)((int)peVar6 + -0x26) = &tmpX;
          *(undefined2 *)((int)peVar6 + -0x28) = 10;
          bVar12 = false;
          *(undefined4 *)((int)peVar6 + -0x2c) = 0x21024c;
          _Pack4();
          puVar5 = (undefined1 *)((int)peVar6 + -0x28);
          if (!bVar12) goto LAB_00210254;
          cVar11 = '\x01';
          peVar6 = (extended80 *)((int)peVar6 + -0x28);
        }
        *(undefined4 *)((int)peVar6 + -4) = 0x21026e;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x210296;
        iVar2 = LMULS(10,iVar2);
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
        SetBit(bits,dstIndex,(int)(short)(iVar2 == *(int *)leftP));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    peVar6 = &tmpX;
    peVar9 = &tmpX;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count != 0) {
        tmpX._0_4_ = *(undefined4 *)leftP;
        tmpX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        tmpX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        *(extended80 **)((int)peVar6 + -4) = &ct;
        *(extended80 **)((int)peVar6 + -8) = &tmpX;
        *(undefined2 *)((int)peVar6 + -10) = 0;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2103ba;
        _Pack4();
        iVar2 = *(int *)rightP;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x2103c8;
        _L2X(iVar2,&convX);
        *(extended80 **)((int)peVar6 + -0xe) = &convX;
        *(extended80 **)((int)peVar6 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x2103d4;
        _Pack4();
        puVar7 = (undefined1 *)((int)peVar6 + -0x14);
        if (cVar11 == '\0') {
LAB_0021042a:
          cVar11 = '\0';
          peVar6 = (extended80 *)puVar7;
        }
        else {
          tmpX._0_4_ = *(undefined4 *)leftP;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          *(extended80 **)((int)peVar6 + -0x18) = &ct;
          *(extended80 **)((int)peVar6 + -0x1c) = &tmpX;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210408;
          _Pack4();
          iVar2 = *(int *)rightP;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210416;
          _L2X(iVar2,&convX);
          *(extended80 **)((int)peVar6 + -0x22) = &convX;
          *(extended80 **)((int)peVar6 + -0x26) = &tmpX;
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
        *(undefined4 *)((int)peVar6 + -4) = 0x210444;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x21045e;
        iVar2 = LMULS(10,iVar2);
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
        *(extended80 **)((int)peVar8 + -0x2c) = &tmpX;
        diffX._0_4_ = *(undefined4 *)leftP;
        diffX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        diffX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        *(void **)((int)peVar8 + -0x3a) = rightP;
        *(extended80 **)((int)peVar8 + -0x3e) = &diffX;
        *(undefined2 *)((int)peVar8 + -0x40) = 2;
        *(undefined4 *)((int)peVar8 + -0x44) = 0x2104d4;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x44) = 0x2104ea;
        AbsX(*(extended80 *)((int)peVar8 + -0x40),*(extended80 **)((int)peVar8 + -0x36));
        *(extended80 **)((int)peVar8 + -0xe) = &ct;
        *(extended80 **)((int)peVar8 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar8 + -0x18) = 0x2104fc;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210518;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210532;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210544;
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
        *(undefined4 *)((int)peVar9 + -4) = 0x210580;
        iVar2 = GetBit(pBVar1,rightIndex);
        *(undefined4 *)((int)peVar9 + -4) = 0x21058e;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar9 + -4) = &tmpX;
        *(void **)((int)peVar9 + -8) = leftP;
        *(undefined2 *)((int)peVar9 + -10) = 8;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210598;
        _Pack4();
        *(undefined4 *)((int)peVar9 + -0xe) = 0x2105ae;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x2105c8;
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
        SetBit(bits,dstIndex,(int)(short)(iVar2 == *(int *)rightP));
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
        *(undefined4 *)((int)peVar10 + -4) = 0x2106e2;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)peVar10 + -4) = 0x2106f0;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar10 + -4) = &tmpX;
        *(void **)((int)peVar10 + -8) = rightP;
        *(undefined2 *)((int)peVar10 + -10) = 8;
        cVar11 = '\0';
        *(undefined4 *)((int)peVar10 + -0xe) = 0x2106fa;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x210710;
        SetBit(bits,dstIndex,(int)(short)cVar11);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x210736;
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
            *(ushort *)&dst->baseAddr = ~(*(ushort *)rightP ^ *(ushort *)leftP);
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
        SetBit(bits,dstIndex,(int)(short)(iVar2 == iVar3));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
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
   Floats: the
    negation of DyEqual's tests; BUG: float-int has the same reversed pair as DyEqual ($210CFE scs,
   $210D4C ble)
    and then inverts, so a float compared with an int on its right is always unequal. Bits against
   floats exact.
    Result into args->dst with SetBit. */

APLError __consulair DyNotEqual(ScalarKernelArgs *args)

{
  BitMap *bits;
  BitMap *pBVar1;
  BitMap *bits_00;
  int iVar2;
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
  extended80 diffX;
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
    leftP = (void *)(args->leftIndex + (int)args->leftData);
    if (args->rightType != 1) {
      return errDomain;
    }
    rightP = (void *)(args->rightIndex + (int)args->rightData);
    while (count = count + -1, count != -1) {
      SetBit(bits,dstIndex,(int)(short)(*(char *)leftP == *(char *)rightP));
      dstIndex = args->unknown0C + dstIndex;
      leftP = (void *)(args->leftStep + (int)leftP);
      rightP = (void *)(args->rightStep + (int)rightP);
    }
  }
  else if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        SetBit(bits,dstIndex,(int)(short)(*(int *)leftP != *(int *)rightP));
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
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210b0a;
        piVar4 = (int *)_Pack4();
        iVar2 = *piVar4;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210b14;
        _L2X(iVar2,&convX);
        *(extended80 **)((int)peVar6 + -0xe) = &convX;
        *(extended80 **)((int)peVar6 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar14 = '\0';
        bVar11 = false;
        cVar13 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x210b20;
        _Pack4();
        puVar5 = (undefined1 *)((int)peVar6 + -0x14);
        if (bVar11 || cVar13 != cVar14) {
LAB_00210b76:
          bVar11 = false;
          peVar6 = (extended80 *)puVar5;
        }
        else {
          tmpX._0_4_ = *(undefined4 *)rightP;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
          *(extended80 **)((int)peVar6 + -0x18) = &ct;
          *(extended80 **)((int)peVar6 + -0x1c) = &tmpX;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210b58;
          piVar4 = (int *)_Pack4();
          iVar2 = *piVar4;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210b62;
          _L2X(iVar2,&convX);
          *(extended80 **)((int)peVar6 + -0x22) = &convX;
          *(extended80 **)((int)peVar6 + -0x26) = &tmpX;
          *(undefined2 *)((int)peVar6 + -0x28) = 10;
          bVar11 = false;
          *(undefined4 *)((int)peVar6 + -0x2c) = 0x210b6e;
          _Pack4();
          puVar5 = (undefined1 *)((int)peVar6 + -0x28);
          if (!bVar11) goto LAB_00210b76;
          bVar11 = true;
          peVar6 = (extended80 *)((int)peVar6 + -0x28);
        }
        *(undefined4 *)((int)peVar6 + -4) = 0x210b98;
        SetBit(bits,dstIndex,(int)(short)!bVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x210bc0;
        iVar2 = LMULS(10,iVar2);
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
        SetBit(bits,dstIndex,(int)(short)(iVar2 != *(int *)leftP));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    peVar6 = &tmpX;
    peVar9 = &tmpX;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count != 0) {
        tmpX._0_4_ = *(undefined4 *)leftP;
        tmpX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        tmpX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        *(extended80 **)((int)peVar6 + -4) = &ct;
        *(extended80 **)((int)peVar6 + -8) = &tmpX;
        *(undefined2 *)((int)peVar6 + -10) = 0;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210ce4;
        _Pack4();
        iVar2 = *(int *)rightP;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x210cf2;
        _L2X(iVar2,&convX);
        *(extended80 **)((int)peVar6 + -0xe) = &convX;
        *(extended80 **)((int)peVar6 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x210cfe;
        _Pack4();
        puVar7 = (undefined1 *)((int)peVar6 + -0x14);
        if (cVar14 == '\0') {
LAB_00210d54:
          bVar11 = false;
          peVar6 = (extended80 *)puVar7;
        }
        else {
          tmpX._0_4_ = *(undefined4 *)leftP;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
          *(extended80 **)((int)peVar6 + -0x18) = &ct;
          *(extended80 **)((int)peVar6 + -0x1c) = &tmpX;
          *(undefined2 *)((int)peVar6 + -0x1e) = 2;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210d32;
          _Pack4();
          iVar2 = *(int *)rightP;
          *(undefined4 *)((int)peVar6 + -0x22) = 0x210d40;
          _L2X(iVar2,&convX);
          *(extended80 **)((int)peVar6 + -0x22) = &convX;
          *(extended80 **)((int)peVar6 + -0x26) = &tmpX;
          *(undefined2 *)((int)peVar6 + -0x28) = 10;
          cVar14 = '\0';
          bVar11 = false;
          cVar13 = '\0';
          *(undefined4 *)((int)peVar6 + -0x2c) = 0x210d4c;
          _Pack4();
          puVar7 = (undefined1 *)((int)peVar6 + -0x28);
          if (bVar11 || cVar13 != cVar14) goto LAB_00210d54;
          bVar11 = true;
          peVar6 = (extended80 *)((int)peVar6 + -0x28);
        }
        *(undefined4 *)((int)peVar6 + -4) = 0x210d76;
        SetBit(bits,dstIndex,(int)(short)!bVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar6 + -4) = 0x210d90;
        iVar2 = LMULS(10,iVar2);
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
        *(extended80 **)((int)peVar8 + -0x2c) = &tmpX;
        diffX._0_4_ = *(undefined4 *)leftP;
        diffX.mantissa._2_4_ = *(undefined4 *)((int)leftP + 4);
        diffX.mantissa._6_2_ = *(undefined2 *)((int)leftP + 8);
        *(void **)((int)peVar8 + -0x3a) = rightP;
        *(extended80 **)((int)peVar8 + -0x3e) = &diffX;
        *(undefined2 *)((int)peVar8 + -0x40) = 2;
        *(undefined4 *)((int)peVar8 + -0x44) = 0x210e06;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x44) = 0x210e1c;
        AbsX(*(extended80 *)((int)peVar8 + -0x40),*(extended80 **)((int)peVar8 + -0x36));
        *(extended80 **)((int)peVar8 + -0xe) = &ct;
        *(extended80 **)((int)peVar8 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e2e;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e52;
        SetBit(bits,dstIndex,(int)(short)(cVar14 == '\0'));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e6c;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x210e7e;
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
        *(undefined4 *)((int)peVar9 + -4) = 0x210eba;
        iVar2 = GetBit(pBVar1,rightIndex);
        *(undefined4 *)((int)peVar9 + -4) = 0x210ec8;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar9 + -4) = &tmpX;
        *(void **)((int)peVar9 + -8) = leftP;
        *(undefined2 *)((int)peVar9 + -10) = 8;
        bVar11 = false;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210ed2;
        _Pack4();
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210ee8;
        SetBit(bits,dstIndex,(int)(short)!bVar11);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x210f02;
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
        SetBit(bits,dstIndex,(int)(short)(iVar2 != *(int *)rightP));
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
        *(undefined4 *)((int)peVar10 + -4) = 0x21101c;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)peVar10 + -4) = 0x21102a;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar10 + -4) = &tmpX;
        *(void **)((int)peVar10 + -8) = rightP;
        *(undefined2 *)((int)peVar10 + -10) = 8;
        bVar11 = false;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x211034;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x21104a;
        SetBit(bits,dstIndex,(int)(short)!bVar11);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x211070;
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
        bVar11 = false;
        if ((leftIndex == 0 && rightIndex == 0) && dstIndex == 0) {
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
          bit_or_wordCount = LMULS((int)(pBVar1->bounds).bottom,(int)pBVar1->rowBytes >> 1);
          leftP = pBVar1 + 1;
          rightP = bits_00 + 1;
          dst = bits + 1;
          while (bit_or_wordCount = bit_or_wordCount + -1, bit_or_wordCount != -1) {
            *(ushort *)&dst->baseAddr = *(ushort *)rightP ^ *(ushort *)leftP;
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
        SetBit(bits,dstIndex,(int)(short)(iVar2 != iVar3));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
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


