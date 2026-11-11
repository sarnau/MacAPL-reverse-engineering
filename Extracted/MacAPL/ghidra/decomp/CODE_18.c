// ==== IntFactorial @ 00120000  size 62  callers: DyBinomialInt

/* 32-bit n!, returns 1 for n≤1 [high; C1_math] */

int __consulair IntFactorial(int n0)

{
  int local_14;
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  local_14 = 1;
  local_10 = n0;
  while (1 < local_10) {
    local_14 = LMULS(local_10,local_14);
    local_10 = local_10 + -1;
  }
  return local_14;
}


// ==== DyBinomialInt @ 0012003e  size 2512  callers: DyBinomialInt

/* A!B = B! / (A! x (B-A)!) with IntFactorial (32-bit) and LMULS/LDIVS: wrong as soon as B > 12 (13!
   overflows),
    e.g. 5!20. Non-integral floats -> errDomain. The integer test's tolerance is _X2L(quad-CT)
   ($12005C), which
    rounds to 0, so only exact integers pass ($1201A6/$1201C8). */

APLError __consulair DyBinomialInt(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  APLError AVar6;
  undefined1 *puVar7;
  extended80 *peVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  extended80 *peVar13;
  undefined1 *puVar14;
  extended80 *peVar15;
  undefined1 *puVar16;
  char cVar17;
  bool bVar18;
  char cVar19;
  DivResult DVar20;
  extended80 tmpX;
  int ctLong;
  int b;
  int a;
  int count;
  uint rightBit;
  uint leftBit;
  int *dst;
  void *right;
  void *left;
  ScalarKernelArgs *argsCopy;
  undefined *savedA5;
  undefined *frameMarker;
  
  iVar2 = _X2L(&gTasks[gCurTask].quadCT);
  count = args->count;
  if (args->resultType == 2) {
    dst = (int *)(args->dstIndex * 4 + (int)args->dst);
    iVar4 = args->leftType;
    if (iVar4 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar2 = *(int *)left;
          iVar4 = *(int *)right;
          iVar5 = IntFactorial(iVar4 - iVar2);
          iVar2 = IntFactorial(iVar2);
          iVar5 = LMULS(iVar2,iVar5);
          iVar2 = IntFactorial(iVar4);
          DVar20 = LDIVS(iVar5,iVar2);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          left = (void *)(args->leftStep * 4 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar15 = &tmpX;
        right = (void *)(iVar4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar4 = *(int *)left;
          *(undefined4 *)((int)peVar15 + -4) = 0x12019e;
          iVar5 = _X2L(right);
          *(undefined4 *)((int)peVar15 + -4) = 0x1201b8;
          _L2X(iVar2 + iVar5,&tmpX);
          *(extended80 **)((int)peVar15 + -4) = &tmpX;
          *(void **)((int)peVar15 + -8) = right;
          *(undefined2 *)((int)peVar15 + -10) = 10;
          cVar17 = '\0';
          bVar18 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar15 + -0xe) = 0x1201c2;
          _Pack4();
          puVar7 = (undefined1 *)((int)peVar15 + -10);
          if (bVar18 || cVar19 != cVar17) {
            *(undefined4 *)((int)peVar15 + -0xe) = 0x1201da;
            _L2X(iVar5 - iVar2,&tmpX);
            *(extended80 **)((int)peVar15 + -0xe) = &tmpX;
            *(void **)((int)peVar15 + -0x12) = right;
            *(undefined2 *)((int)peVar15 + -0x14) = 10;
            bVar18 = false;
            *(undefined4 *)((int)peVar15 + -0x18) = 0x1201e4;
            _Pack4();
            puVar7 = (undefined1 *)((int)peVar15 + -0x14);
            peVar15 = (extended80 *)((int)peVar15 + -0x14);
            if (bVar18) goto LAB_001201e6;
            bVar18 = false;
          }
          else {
LAB_001201e6:
            bVar18 = true;
            peVar15 = (extended80 *)puVar7;
          }
          if (bVar18) {
            return errDomain;
          }
          *(undefined4 *)((int)peVar15 + -4) = 0x120206;
          iVar3 = IntFactorial(iVar5 - iVar4);
          *(int *)((int)peVar15 + -4) = iVar3;
          *(undefined4 *)((int)peVar15 + -8) = 0x120210;
          iVar3 = IntFactorial(iVar4);
          iVar4 = *(int *)((int)peVar15 + -4);
          *(undefined4 *)((int)peVar15 + -4) = 0x120216;
          iVar4 = LMULS(iVar3,iVar4);
          *(int *)((int)peVar15 + -4) = iVar4;
          *(undefined4 *)((int)peVar15 + -8) = 0x120222;
          iVar5 = IntFactorial(iVar5);
          iVar4 = *(int *)((int)peVar15 + -4);
          *(undefined4 *)((int)peVar15 + -4) = 0x12022a;
          DVar20 = LDIVS(iVar4,iVar5);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          left = (void *)(args->leftStep * 4 + (int)left);
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar15 + -4) = 0x12025c;
          iVar4 = LMULS(10,iVar4);
          right = (void *)(iVar4 + (int)right);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar2 = *(int *)left;
          iVar4 = GetBit(pBVar1,rightBit);
          iVar5 = IntFactorial(iVar4 - iVar2);
          iVar2 = IntFactorial(iVar2);
          iVar5 = LMULS(iVar2,iVar5);
          iVar2 = IntFactorial(iVar4);
          DVar20 = LDIVS(iVar5,iVar2);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          left = (void *)(args->leftStep * 4 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,args->leftIndex);
      peVar8 = &tmpX;
      peVar15 = &tmpX;
      left = (void *)(iVar4 + (int)args->leftData);
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar8 + -4) = 0x120394;
          iVar4 = _X2L(left);
          *(undefined4 *)((int)peVar8 + -4) = 0x1203ae;
          _L2X(iVar2 + iVar4,&tmpX);
          *(extended80 **)((int)peVar8 + -4) = &tmpX;
          *(void **)((int)peVar8 + -8) = left;
          *(undefined2 *)((int)peVar8 + -10) = 10;
          cVar17 = '\0';
          bVar18 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1203b8;
          _Pack4();
          puVar9 = (undefined1 *)((int)peVar8 + -10);
          if (bVar18 || cVar19 != cVar17) {
            *(undefined4 *)((int)peVar8 + -0xe) = 0x1203d0;
            _L2X(iVar4 - iVar2,&tmpX);
            *(extended80 **)((int)peVar8 + -0xe) = &tmpX;
            *(void **)((int)peVar8 + -0x12) = left;
            *(undefined2 *)((int)peVar8 + -0x14) = 10;
            bVar18 = false;
            *(undefined4 *)((int)peVar8 + -0x18) = 0x1203da;
            _Pack4();
            puVar9 = (undefined1 *)((int)peVar8 + -0x14);
            peVar8 = (extended80 *)((int)peVar8 + -0x14);
            if (bVar18) goto LAB_001203dc;
            bVar18 = false;
          }
          else {
LAB_001203dc:
            bVar18 = true;
            peVar8 = (extended80 *)puVar9;
          }
          if (bVar18) {
            return errDomain;
          }
          iVar5 = *(int *)right;
          *(undefined4 *)((int)peVar8 + -4) = 0x120404;
          iVar3 = IntFactorial(iVar5 - iVar4);
          *(int *)((int)peVar8 + -4) = iVar3;
          *(undefined4 *)((int)peVar8 + -8) = 0x12040e;
          iVar3 = IntFactorial(iVar4);
          iVar4 = *(int *)((int)peVar8 + -4);
          *(undefined4 *)((int)peVar8 + -4) = 0x120414;
          iVar4 = LMULS(iVar3,iVar4);
          *(int *)((int)peVar8 + -4) = iVar4;
          *(undefined4 *)((int)peVar8 + -8) = 0x120420;
          iVar5 = IntFactorial(iVar5);
          iVar4 = *(int *)((int)peVar8 + -4);
          *(undefined4 *)((int)peVar8 + -4) = 0x120428;
          DVar20 = LDIVS(iVar4,iVar5);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar8 + -4) = 0x12044c;
          iVar4 = LMULS(10,iVar4);
          left = (void *)(iVar4 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar13 = &tmpX;
        right = (void *)(iVar4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar13 + -4) = 0x12049a;
          iVar4 = _X2L(left);
          *(undefined4 *)((int)peVar13 + -4) = 0x1204b4;
          _L2X(iVar2 + iVar4,&tmpX);
          *(extended80 **)((int)peVar13 + -4) = &tmpX;
          *(void **)((int)peVar13 + -8) = left;
          *(undefined2 *)((int)peVar13 + -10) = 10;
          cVar17 = '\0';
          bVar18 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar13 + -0xe) = 0x1204be;
          _Pack4();
          puVar10 = (undefined1 *)((int)peVar13 + -10);
          if (bVar18 || cVar19 != cVar17) {
            *(undefined4 *)((int)peVar13 + -0xe) = 0x1204d6;
            _L2X(iVar4 - iVar2,&tmpX);
            *(extended80 **)((int)peVar13 + -0xe) = &tmpX;
            *(void **)((int)peVar13 + -0x12) = left;
            *(undefined2 *)((int)peVar13 + -0x14) = 10;
            bVar18 = false;
            *(undefined4 *)((int)peVar13 + -0x18) = 0x1204e0;
            _Pack4();
            puVar10 = (undefined1 *)((int)peVar13 + -0x14);
            puVar12 = (undefined1 *)((int)peVar13 + -0x14);
            if (bVar18) goto LAB_001204e2;
            bVar18 = false;
          }
          else {
LAB_001204e2:
            bVar18 = true;
            puVar12 = puVar10;
          }
          if (bVar18) {
            return errDomain;
          }
          *(undefined4 *)(puVar12 + -4) = 0x1204fe;
          iVar5 = _X2L(right);
          *(undefined4 *)(puVar12 + -4) = 0x120518;
          _L2X(iVar2 + iVar5,&tmpX);
          *(extended80 **)(puVar12 + -4) = &tmpX;
          *(void **)(puVar12 + -8) = right;
          *(undefined2 *)(puVar12 + -10) = 10;
          cVar17 = '\0';
          bVar18 = false;
          cVar19 = '\0';
          *(undefined4 *)(puVar12 + -0xe) = 0x120522;
          _Pack4();
          puVar11 = puVar12 + -10;
          if (bVar18 || cVar19 != cVar17) {
            *(undefined4 *)(puVar12 + -0xe) = 0x12053a;
            _L2X(iVar5 - iVar2,&tmpX);
            *(extended80 **)(puVar12 + -0xe) = &tmpX;
            *(void **)(puVar12 + -0x12) = right;
            *(undefined2 *)(puVar12 + -0x14) = 10;
            bVar18 = false;
            *(undefined4 *)(puVar12 + -0x18) = 0x120544;
            _Pack4();
            puVar11 = puVar12 + -0x14;
            puVar12 = puVar12 + -0x14;
            if (bVar18) goto LAB_00120546;
            bVar18 = false;
          }
          else {
LAB_00120546:
            bVar18 = true;
            puVar12 = puVar11;
          }
          if (bVar18) {
            return errDomain;
          }
          *(undefined4 *)(puVar12 + -4) = 0x120566;
          iVar3 = IntFactorial(iVar5 - iVar4);
          *(int *)(puVar12 + -4) = iVar3;
          *(undefined4 *)(puVar12 + -8) = 0x120570;
          iVar3 = IntFactorial(iVar4);
          iVar4 = *(int *)(puVar12 + -4);
          *(undefined4 *)(puVar12 + -4) = 0x120576;
          iVar4 = LMULS(iVar3,iVar4);
          *(int *)(puVar12 + -4) = iVar4;
          *(undefined4 *)(puVar12 + -8) = 0x120582;
          iVar5 = IntFactorial(iVar5);
          iVar4 = *(int *)(puVar12 + -4);
          *(undefined4 *)(puVar12 + -4) = 0x12058a;
          DVar20 = LDIVS(iVar4,iVar5);
          *dst = DVar20.quot;
          tmpX._0_4_ = *(undefined4 *)left;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)left + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)left + 8);
          *(void **)(puVar12 + -4) = right;
          *(extended80 **)(puVar12 + -8) = &tmpX;
          *(undefined2 *)(puVar12 + -10) = 0;
          *(undefined4 *)(puVar12 + -0xe) = 0x1205b4;
          _Pack4();
          *(undefined4 *)(puVar12 + -0xe) = 0x1205c2;
          iVar4 = _X2L(&tmpX);
          *dst = iVar4;
          dst = dst + args->unknown0C;
          iVar4 = args->leftStep;
          *(undefined4 *)(puVar12 + -0xe) = 0x1205e0;
          iVar4 = LMULS(10,iVar4);
          left = (void *)(iVar4 + (int)left);
          iVar4 = args->rightStep;
          *(undefined4 *)(puVar12 + -0xe) = 0x1205f2;
          iVar4 = LMULS(10,iVar4);
          peVar13 = (extended80 *)(puVar12 + -10);
          right = (void *)(iVar4 + (int)right);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar15 + -4) = 0x12062a;
          iVar4 = _X2L(left);
          *(undefined4 *)((int)peVar15 + -4) = 0x120644;
          _L2X(iVar2 + iVar4,&tmpX);
          *(extended80 **)((int)peVar15 + -4) = &tmpX;
          *(void **)((int)peVar15 + -8) = left;
          *(undefined2 *)((int)peVar15 + -10) = 10;
          cVar17 = '\0';
          bVar18 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar15 + -0xe) = 0x12064e;
          _Pack4();
          puVar14 = (undefined1 *)((int)peVar15 + -10);
          if (bVar18 || cVar19 != cVar17) {
            *(undefined4 *)((int)peVar15 + -0xe) = 0x120666;
            _L2X(iVar4 - iVar2,&tmpX);
            *(extended80 **)((int)peVar15 + -0xe) = &tmpX;
            *(void **)((int)peVar15 + -0x12) = left;
            *(undefined2 *)((int)peVar15 + -0x14) = 10;
            bVar18 = false;
            *(undefined4 *)((int)peVar15 + -0x18) = 0x120670;
            _Pack4();
            puVar14 = (undefined1 *)((int)peVar15 + -0x14);
            peVar15 = (extended80 *)((int)peVar15 + -0x14);
            if (bVar18) goto LAB_00120672;
            bVar18 = false;
          }
          else {
LAB_00120672:
            bVar18 = true;
            peVar15 = (extended80 *)puVar14;
          }
          if (bVar18) {
            return errDomain;
          }
          *(undefined4 *)((int)peVar15 + -4) = 0x120692;
          iVar5 = GetBit(pBVar1,rightBit);
          *(undefined4 *)((int)peVar15 + -4) = 0x1206a2;
          iVar3 = IntFactorial(iVar5 - iVar4);
          *(int *)((int)peVar15 + -4) = iVar3;
          *(undefined4 *)((int)peVar15 + -8) = 0x1206ac;
          iVar3 = IntFactorial(iVar4);
          iVar4 = *(int *)((int)peVar15 + -4);
          *(undefined4 *)((int)peVar15 + -4) = 0x1206b2;
          iVar4 = LMULS(iVar3,iVar4);
          *(int *)((int)peVar15 + -4) = iVar4;
          *(undefined4 *)((int)peVar15 + -8) = 0x1206be;
          iVar5 = IntFactorial(iVar5);
          iVar4 = *(int *)((int)peVar15 + -4);
          *(undefined4 *)((int)peVar15 + -4) = 0x1206c6;
          DVar20 = LDIVS(iVar4,iVar5);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          iVar4 = args->leftStep;
          *(undefined4 *)((int)peVar15 + -4) = 0x1206ea;
          iVar4 = LMULS(10,iVar4);
          left = (void *)(iVar4 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      iVar4 = args->rightType;
      if (iVar4 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar4 = GetBit(pBVar1,leftBit);
          iVar2 = *(int *)right;
          iVar5 = IntFactorial(iVar2 - iVar4);
          iVar4 = IntFactorial(iVar4);
          iVar4 = LMULS(iVar4,iVar5);
          iVar2 = IntFactorial(iVar2);
          DVar20 = LDIVS(iVar4,iVar2);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          leftBit = args->leftStep + leftBit;
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,args->rightIndex);
        peVar15 = &tmpX;
        right = (void *)(iVar4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar15 + -4) = 0x120832;
          iVar4 = GetBit(pBVar1,leftBit);
          *(undefined4 *)((int)peVar15 + -4) = 0x12083e;
          iVar5 = _X2L(right);
          *(undefined4 *)((int)peVar15 + -4) = 0x120858;
          _L2X(iVar2 + iVar5,&tmpX);
          *(extended80 **)((int)peVar15 + -4) = &tmpX;
          *(void **)((int)peVar15 + -8) = right;
          *(undefined2 *)((int)peVar15 + -10) = 10;
          cVar17 = '\0';
          bVar18 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar15 + -0xe) = 0x120862;
          _Pack4();
          puVar16 = (undefined1 *)((int)peVar15 + -10);
          if (bVar18 || cVar19 != cVar17) {
            *(undefined4 *)((int)peVar15 + -0xe) = 0x12087a;
            _L2X(iVar5 - iVar2,&tmpX);
            *(extended80 **)((int)peVar15 + -0xe) = &tmpX;
            *(void **)((int)peVar15 + -0x12) = right;
            *(undefined2 *)((int)peVar15 + -0x14) = 10;
            bVar18 = false;
            *(undefined4 *)((int)peVar15 + -0x18) = 0x120884;
            _Pack4();
            puVar16 = (undefined1 *)((int)peVar15 + -0x14);
            peVar15 = (extended80 *)((int)peVar15 + -0x14);
            if (bVar18) goto LAB_00120886;
            bVar18 = false;
          }
          else {
LAB_00120886:
            bVar18 = true;
            peVar15 = (extended80 *)puVar16;
          }
          if (bVar18) {
            return errDomain;
          }
          *(undefined4 *)((int)peVar15 + -4) = 0x1208a6;
          iVar3 = IntFactorial(iVar5 - iVar4);
          *(int *)((int)peVar15 + -4) = iVar3;
          *(undefined4 *)((int)peVar15 + -8) = 0x1208b0;
          iVar3 = IntFactorial(iVar4);
          iVar4 = *(int *)((int)peVar15 + -4);
          *(undefined4 *)((int)peVar15 + -4) = 0x1208b6;
          iVar4 = LMULS(iVar3,iVar4);
          *(int *)((int)peVar15 + -4) = iVar4;
          *(undefined4 *)((int)peVar15 + -8) = 0x1208c2;
          iVar5 = IntFactorial(iVar5);
          iVar4 = *(int *)((int)peVar15 + -4);
          *(undefined4 *)((int)peVar15 + -4) = 0x1208ca;
          DVar20 = LDIVS(iVar4,iVar5);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          leftBit = args->leftStep + leftBit;
          iVar4 = args->rightStep;
          *(undefined4 *)((int)peVar15 + -4) = 0x1208fa;
          iVar4 = LMULS(10,iVar4);
          right = (void *)(iVar4 + (int)right);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        bits = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar2 = GetBit(pBVar1,leftBit);
          iVar4 = GetBit(bits,rightBit);
          iVar5 = IntFactorial(iVar4 - iVar2);
          iVar2 = IntFactorial(iVar2);
          iVar5 = LMULS(iVar2,iVar5);
          iVar2 = IntFactorial(iVar4);
          DVar20 = LDIVS(iVar5,iVar2);
          *dst = DVar20.quot;
          dst = dst + args->unknown0C;
          leftBit = args->leftStep + leftBit;
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    AVar6 = errNone;
  }
  else {
    AVar6 = errDomain;
  }
  return AVar6;
}


// ==== ReturnErrNone_120A26 @ 00120a26  size 6  callers: 

/* shared 'return errNone' tail (DyBinomialInt jumps here through a thunk) */

APLError __consulair ReturnErrNone_120A26(void)

{
  return errNone;
}


// ==== DyLogarithm @ 00120a2c  size 2550  callers: DyLogarithm

/* A log B = ln B / ln A for every type pair (ints and bits converted with L2X / GetBit, LnX twice,
   FODIV with ln A as divisor), result float. No domain or zero checks: A or B <= 0 gives NaN or
   -INF, 1 log B gives +-INF (ln 1 = 0) and 1 log 1 gives NAN, all without DOMAIN ERROR. Char or
   other types: errDomain. */

APLError __consulair DyLogarithm(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  APLError AVar2;
  int iVar3;
  extended80 *peVar4;
  extended80 *peVar5;
  extended80 *peVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  extended80 *peVar12;
  extended80 lnLeft;
  extended80 lnRight;
  extended80 leftX;
  extended80 rightX;
  int count;
  uint rightBit;
  uint leftBit;
  extended80 *dst;
  void *right;
  void *left;
  ScalarKernelArgs *argsCopy;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  if (args->resultType == 3) {
    iVar3 = LMULS(10,args->dstIndex);
    peVar4 = &lnLeft;
    peVar6 = &lnLeft;
    peVar10 = &lnLeft;
    peVar12 = &lnLeft;
    dst = (extended80 *)(iVar3 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar3 = *(int *)left;
          *(undefined4 *)((int)peVar4 + -4) = 0x120acc;
          _L2X(iVar3,&leftX);
          iVar3 = *(int *)right;
          *(undefined4 *)((int)peVar4 + -4) = 0x120ada;
          _L2X(iVar3,&rightX);
          *(extended80 **)((int)peVar4 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar4 + -0x3a) = 0x120afc;
          LnX(*(extended80 *)((int)peVar4 + -0x36),*(extended80 **)((int)peVar4 + -0x2c));
          *(extended80 **)((int)peVar4 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar4 + -0x3a) = 0x120b22;
          LnX(*(extended80 *)((int)peVar4 + -0x36),*(extended80 **)((int)peVar4 + -0x2c));
          *(extended80 **)((int)peVar4 + -4) = &lnLeft;
          *(extended80 **)((int)peVar4 + -8) = &lnRight;
          *(undefined2 *)((int)peVar4 + -10) = 6;
          *(undefined4 *)((int)peVar4 + -0xe) = 0x120b34;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar4 + -0xe) = 0x120b56;
          iVar3 = LMULS(10,iVar3);
          peVar4 = (extended80 *)((int)peVar4 + -10);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          left = (void *)(args->leftStep * 4 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,args->rightIndex);
        peVar5 = &lnLeft;
        right = (void *)(iVar3 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar3 = *(int *)left;
          *(undefined4 *)((int)peVar5 + -4) = 0x120bb8;
          _L2X(iVar3,&leftX);
          rightX._0_4_ = *(undefined4 *)right;
          rightX.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
          rightX.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
          *(extended80 **)((int)peVar5 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar5 + -0x3a) = 0x120bee;
          LnX(*(extended80 *)((int)peVar5 + -0x36),*(extended80 **)((int)peVar5 + -0x2c));
          *(extended80 **)((int)peVar5 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar5 + -0x3a) = 0x120c14;
          LnX(*(extended80 *)((int)peVar5 + -0x36),*(extended80 **)((int)peVar5 + -0x2c));
          *(extended80 **)((int)peVar5 + -4) = &lnLeft;
          *(extended80 **)((int)peVar5 + -8) = &lnRight;
          *(undefined2 *)((int)peVar5 + -10) = 6;
          *(undefined4 *)((int)peVar5 + -0xe) = 0x120c26;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar5 + -0xe) = 0x120c48;
          iVar3 = LMULS(10,iVar3);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          left = (void *)(args->leftStep * 4 + (int)left);
          iVar3 = args->rightStep;
          *(undefined4 *)((int)peVar5 + -0xe) = 0x120c68;
          iVar3 = LMULS(10,iVar3);
          peVar5 = (extended80 *)((int)peVar5 + -10);
          right = (void *)(iVar3 + (int)right);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar3 = *(int *)left;
          *(undefined4 *)((int)peVar6 + -4) = 0x120ca6;
          _L2X(iVar3,&leftX);
          *(undefined4 *)((int)peVar6 + -4) = 0x120cb2;
          iVar3 = GetBit(pBVar1,rightBit);
          *(undefined4 *)((int)peVar6 + -4) = 0x120cba;
          _L2X(iVar3,&rightX);
          *(extended80 **)((int)peVar6 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar6 + -0x3a) = 0x120cdc;
          LnX(*(extended80 *)((int)peVar6 + -0x36),*(extended80 **)((int)peVar6 + -0x2c));
          *(extended80 **)((int)peVar6 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar6 + -0x3a) = 0x120d02;
          LnX(*(extended80 *)((int)peVar6 + -0x36),*(extended80 **)((int)peVar6 + -0x2c));
          *(extended80 **)((int)peVar6 + -4) = &lnLeft;
          *(extended80 **)((int)peVar6 + -8) = &lnRight;
          *(undefined2 *)((int)peVar6 + -10) = 6;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x120d14;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x120d36;
          iVar3 = LMULS(10,iVar3);
          peVar6 = (extended80 *)((int)peVar6 + -10);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          left = (void *)(args->leftStep * 4 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,args->leftIndex);
      peVar7 = &lnLeft;
      peVar9 = &lnLeft;
      left = (void *)(iVar3 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          leftX._0_4_ = *(undefined4 *)left;
          leftX.mantissa._2_4_ = *(undefined4 *)((int)left + 4);
          leftX.mantissa._6_2_ = *(undefined2 *)((int)left + 8);
          iVar3 = *(int *)right;
          *(undefined4 *)((int)peVar7 + -4) = 0x120dfe;
          _L2X(iVar3,&rightX);
          *(extended80 **)((int)peVar7 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar7 + -0x3a) = 0x120e20;
          LnX(*(extended80 *)((int)peVar7 + -0x36),*(extended80 **)((int)peVar7 + -0x2c));
          *(extended80 **)((int)peVar7 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar7 + -0x3a) = 0x120e46;
          LnX(*(extended80 *)((int)peVar7 + -0x36),*(extended80 **)((int)peVar7 + -0x2c));
          *(extended80 **)((int)peVar7 + -4) = &lnLeft;
          *(extended80 **)((int)peVar7 + -8) = &lnRight;
          *(undefined2 *)((int)peVar7 + -10) = 6;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x120e58;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x120e7a;
          iVar3 = LMULS(10,iVar3);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x120e8c;
          iVar3 = LMULS(10,iVar3);
          peVar7 = (extended80 *)((int)peVar7 + -10);
          left = (void *)(iVar3 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,args->rightIndex);
        peVar8 = &lnLeft;
        right = (void *)(iVar3 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          leftX._0_4_ = *(undefined4 *)left;
          leftX.mantissa._2_4_ = *(undefined4 *)((int)left + 4);
          leftX.mantissa._6_2_ = *(undefined2 *)((int)left + 8);
          rightX._0_4_ = *(undefined4 *)right;
          rightX.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
          rightX.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
          *(extended80 **)((int)peVar8 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar8 + -0x3a) = 0x120f1c;
          LnX(*(extended80 *)((int)peVar8 + -0x36),*(extended80 **)((int)peVar8 + -0x2c));
          *(extended80 **)((int)peVar8 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar8 + -0x3a) = 0x120f42;
          LnX(*(extended80 *)((int)peVar8 + -0x36),*(extended80 **)((int)peVar8 + -0x2c));
          *(extended80 **)((int)peVar8 + -4) = &lnLeft;
          *(extended80 **)((int)peVar8 + -8) = &lnRight;
          *(undefined2 *)((int)peVar8 + -10) = 6;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x120f54;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x120f76;
          iVar3 = LMULS(10,iVar3);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x120f88;
          iVar3 = LMULS(10,iVar3);
          left = (void *)(iVar3 + (int)left);
          iVar3 = args->rightStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x120f9a;
          iVar3 = LMULS(10,iVar3);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          right = (void *)(iVar3 + (int)right);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          leftX._0_4_ = *(undefined4 *)left;
          leftX.mantissa._2_4_ = *(undefined4 *)((int)left + 4);
          leftX.mantissa._6_2_ = *(undefined2 *)((int)left + 8);
          *(undefined4 *)((int)peVar9 + -4) = 0x120fea;
          iVar3 = GetBit(pBVar1,rightBit);
          *(undefined4 *)((int)peVar9 + -4) = 0x120ff2;
          _L2X(iVar3,&rightX);
          *(extended80 **)((int)peVar9 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar9 + -0x3a) = 0x121014;
          LnX(*(extended80 *)((int)peVar9 + -0x36),*(extended80 **)((int)peVar9 + -0x2c));
          *(extended80 **)((int)peVar9 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar9 + -0x3a) = 0x12103a;
          LnX(*(extended80 *)((int)peVar9 + -0x36),*(extended80 **)((int)peVar9 + -0x2c));
          *(extended80 **)((int)peVar9 + -4) = &lnLeft;
          *(extended80 **)((int)peVar9 + -8) = &lnRight;
          *(undefined2 *)((int)peVar9 + -10) = 6;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x12104c;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x12106e;
          iVar3 = LMULS(10,iVar3);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x121080;
          iVar3 = LMULS(10,iVar3);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          left = (void *)(iVar3 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar10 + -4) = 0x12111c;
          iVar3 = GetBit(pBVar1,leftBit);
          *(undefined4 *)((int)peVar10 + -4) = 0x121124;
          _L2X(iVar3,&leftX);
          iVar3 = *(int *)right;
          *(undefined4 *)((int)peVar10 + -4) = 0x121132;
          _L2X(iVar3,&rightX);
          *(extended80 **)((int)peVar10 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar10 + -0x3a) = 0x121154;
          LnX(*(extended80 *)((int)peVar10 + -0x36),*(extended80 **)((int)peVar10 + -0x2c));
          *(extended80 **)((int)peVar10 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar10 + -0x3a) = 0x12117a;
          LnX(*(extended80 *)((int)peVar10 + -0x36),*(extended80 **)((int)peVar10 + -0x2c));
          *(extended80 **)((int)peVar10 + -4) = &lnLeft;
          *(extended80 **)((int)peVar10 + -8) = &lnRight;
          *(undefined2 *)((int)peVar10 + -10) = 6;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x12118c;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1211ae;
          iVar3 = LMULS(10,iVar3);
          peVar10 = (extended80 *)((int)peVar10 + -10);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          leftBit = args->leftStep + leftBit;
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,args->rightIndex);
        peVar11 = &lnLeft;
        right = (void *)(iVar3 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar11 + -4) = 0x12120c;
          iVar3 = GetBit(pBVar1,leftBit);
          *(undefined4 *)((int)peVar11 + -4) = 0x121214;
          _L2X(iVar3,&leftX);
          rightX._0_4_ = *(undefined4 *)right;
          rightX.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
          rightX.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
          *(extended80 **)((int)peVar11 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar11 + -0x3a) = 0x12124a;
          LnX(*(extended80 *)((int)peVar11 + -0x36),*(extended80 **)((int)peVar11 + -0x2c));
          *(extended80 **)((int)peVar11 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar11 + -0x3a) = 0x121270;
          LnX(*(extended80 *)((int)peVar11 + -0x36),*(extended80 **)((int)peVar11 + -0x2c));
          *(extended80 **)((int)peVar11 + -4) = &lnLeft;
          *(extended80 **)((int)peVar11 + -8) = &lnRight;
          *(undefined2 *)((int)peVar11 + -10) = 6;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x121282;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1212a4;
          iVar3 = LMULS(10,iVar3);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          leftBit = args->leftStep + leftBit;
          iVar3 = args->rightStep;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1212c2;
          iVar3 = LMULS(10,iVar3);
          peVar11 = (extended80 *)((int)peVar11 + -10);
          right = (void *)(iVar3 + (int)right);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        bits = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar12 + -4) = 0x1212fe;
          iVar3 = GetBit(pBVar1,leftBit);
          *(undefined4 *)((int)peVar12 + -4) = 0x121306;
          _L2X(iVar3,&leftX);
          *(undefined4 *)((int)peVar12 + -4) = 0x121312;
          iVar3 = GetBit(bits,rightBit);
          *(undefined4 *)((int)peVar12 + -4) = 0x12131a;
          _L2X(iVar3,&rightX);
          *(extended80 **)((int)peVar12 + -0x2c) = &lnLeft;
          *(undefined4 *)((int)peVar12 + -0x3a) = 0x12133c;
          LnX(*(extended80 *)((int)peVar12 + -0x36),*(extended80 **)((int)peVar12 + -0x2c));
          *(extended80 **)((int)peVar12 + -0x2c) = &lnRight;
          *(undefined4 *)((int)peVar12 + -0x3a) = 0x121362;
          LnX(*(extended80 *)((int)peVar12 + -0x36),*(extended80 **)((int)peVar12 + -0x2c));
          *(extended80 **)((int)peVar12 + -4) = &lnLeft;
          *(extended80 **)((int)peVar12 + -8) = &lnRight;
          *(undefined2 *)((int)peVar12 + -10) = 6;
          *(undefined4 *)((int)peVar12 + -0xe) = 0x121374;
          _Pack4();
          *(undefined4 *)dst = lnRight._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = lnRight.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = lnRight.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar12 + -0xe) = 0x121396;
          iVar3 = LMULS(10,iVar3);
          peVar12 = (extended80 *)((int)peVar12 + -10);
          dst = (extended80 *)((int)&dst->sgn_and_exp + iVar3);
          leftBit = args->leftStep + leftBit;
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    AVar2 = errNone;
  }
  else {
    AVar2 = errDomain;
  }
  return AVar2;
}


// ==== DyMaximum @ 00121436  size 2068  callers: DyMaximum

/* A⌈B [high; C1_math] */

APLError __consulair DyMaximum(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  BitMap *bits_00;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  extended80 *peVar5;
  undefined4 *puVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  char cVar12;
  char cVar13;
  bool bVar14;
  extended80 tmpX;
  int count;
  uint dstBit;
  uint rightBit;
  uint leftBit;
  void *dst;
  void *right;
  void *left;
  ScalarKernelArgs *argsCopy;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  iVar3 = args->resultType;
  if (iVar3 == 2) {
    dst = (void *)(args->dstIndex * 4 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          if (*(int *)right < *(int *)left) {
            uVar2 = *(undefined4 *)left;
          }
          else {
            uVar2 = *(undefined4 *)right;
          }
          *(undefined4 *)dst = uVar2;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          left = (void *)(args->leftStep * 4 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar3 = GetBit(pBVar1,rightBit);
          if (iVar3 < *(int *)left) {
            iVar3 = *(int *)left;
          }
          else {
            iVar3 = GetBit(pBVar1,rightBit);
          }
          *(int *)dst = iVar3;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          left = (void *)(args->leftStep * 4 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      if (args->rightType != 2) {
        return errDomain;
      }
      right = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar3 = GetBit(pBVar1,leftBit);
        if (*(int *)right < iVar3) {
          iVar3 = GetBit(pBVar1,leftBit);
        }
        else {
          iVar3 = *(int *)right;
        }
        *(int *)dst = iVar3;
        dst = (void *)(args->unknown0C * 4 + (int)dst);
        leftBit = args->leftStep + leftBit;
        right = (void *)(args->rightStep * 4 + (int)right);
      }
    }
  }
  else if (iVar3 == 3) {
    iVar3 = LMULS(10,args->dstIndex);
    dst = (void *)(iVar3 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,args->rightIndex);
      peVar7 = &tmpX;
      right = (void *)(iVar3 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar3 = *(int *)left;
        *(undefined4 *)((int)peVar7 + -4) = 0x121732;
        _L2X(iVar3,&tmpX);
        *(extended80 **)((int)peVar7 + -4) = &tmpX;
        *(void **)((int)peVar7 + -8) = right;
        *(undefined2 *)((int)peVar7 + -10) = 10;
        bVar14 = false;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x12173c;
        _Pack4();
        if (bVar14) {
          iVar3 = *(int *)left;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x12174c;
          _L2X(iVar3,&tmpX);
          peVar5 = &tmpX;
        }
        else {
          peVar5 = right;
        }
        *(undefined4 *)dst = *(undefined4 *)peVar5;
        *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
        *(short *)((int)dst + 8) = (short)peVar5->mantissa;
        iVar3 = args->unknown0C;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x121772;
        iVar3 = LMULS(10,iVar3);
        dst = (void *)(iVar3 + (int)dst);
        left = (void *)(args->leftStep * 4 + (int)left);
        iVar3 = args->rightStep;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x121792;
        iVar3 = LMULS(10,iVar3);
        peVar7 = (extended80 *)((int)peVar7 + -10);
        right = (void *)(iVar3 + (int)right);
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,args->leftIndex);
      peVar8 = &tmpX;
      peVar10 = &tmpX;
      left = (void *)(iVar3 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar3 = *(int *)right;
          *(undefined4 *)((int)peVar8 + -4) = 0x12181c;
          _L2X(iVar3,&tmpX);
          *(extended80 **)((int)peVar8 + -4) = &tmpX;
          *(void **)((int)peVar8 + -8) = left;
          *(undefined2 *)((int)peVar8 + -10) = 10;
          cVar12 = '\0';
          bVar14 = false;
          cVar13 = '\0';
          *(undefined4 *)((int)peVar8 + -0xe) = 0x121826;
          _Pack4();
          if (bVar14 || cVar13 != cVar12) {
            iVar3 = *(int *)right;
            peVar5 = &tmpX;
            *(undefined4 *)((int)peVar8 + -0xe) = 0x12183e;
            _L2X(iVar3,peVar5);
          }
          else {
            peVar5 = left;
          }
          *(undefined4 *)dst = *(undefined4 *)peVar5;
          *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
          *(short *)((int)dst + 8) = (short)peVar5->mantissa;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x121860;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x121872;
          iVar3 = LMULS(10,iVar3);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          left = (void *)(iVar3 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,args->rightIndex);
        peVar9 = &tmpX;
        right = (void *)(iVar3 + (int)args->rightData);
        while (count != 0) {
          *(void **)((int)peVar9 + -4) = right;
          *(void **)((int)peVar9 + -8) = left;
          *(undefined2 *)((int)peVar9 + -10) = 10;
          cVar12 = '\0';
          bVar14 = false;
          cVar13 = '\0';
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1218ca;
          _Pack4();
          if (bVar14 || cVar13 != cVar12) {
            puVar6 = right;
          }
          else {
            puVar6 = left;
          }
          *(undefined4 *)dst = *puVar6;
          *(undefined4 *)((int)dst + 4) = puVar6[1];
          *(undefined2 *)((int)dst + 8) = *(undefined2 *)(puVar6 + 2);
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1218fa;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x12190c;
          iVar3 = LMULS(10,iVar3);
          left = (void *)(iVar3 + (int)left);
          iVar3 = args->rightStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x12191e;
          iVar3 = LMULS(10,iVar3);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          right = (void *)(iVar3 + (int)right);
          count = count + -1;
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar10 + -4) = 0x121958;
          iVar3 = GetBit(pBVar1,rightBit);
          *(undefined4 *)((int)peVar10 + -4) = 0x121966;
          _L2X(iVar3,&tmpX);
          *(extended80 **)((int)peVar10 + -4) = &tmpX;
          *(void **)((int)peVar10 + -8) = left;
          *(undefined2 *)((int)peVar10 + -10) = 10;
          cVar12 = '\0';
          bVar14 = false;
          cVar13 = '\0';
          *(undefined4 *)((int)peVar10 + -0xe) = 0x121970;
          _Pack4();
          if (bVar14 || cVar13 != cVar12) {
            *(undefined4 *)((int)peVar10 + -0xe) = 0x121986;
            iVar3 = GetBit(pBVar1,rightBit);
            peVar5 = &tmpX;
            *(undefined4 *)((int)peVar10 + -0xe) = 0x12198e;
            _L2X(iVar3,peVar5);
          }
          else {
            peVar5 = left;
          }
          *(undefined4 *)dst = *(undefined4 *)peVar5;
          *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
          *(short *)((int)dst + 8) = (short)peVar5->mantissa;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1219b0;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1219c2;
          iVar3 = LMULS(10,iVar3);
          peVar10 = (extended80 *)((int)peVar10 + -10);
          left = (void *)(iVar3 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,args->rightIndex);
      peVar11 = &tmpX;
      right = (void *)(iVar3 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        *(undefined4 *)((int)peVar11 + -4) = 0x121a62;
        iVar3 = GetBit(pBVar1,leftBit);
        *(undefined4 *)((int)peVar11 + -4) = 0x121a70;
        _L2X(iVar3,&tmpX);
        *(extended80 **)((int)peVar11 + -4) = &tmpX;
        *(void **)((int)peVar11 + -8) = right;
        *(undefined2 *)((int)peVar11 + -10) = 10;
        bVar14 = false;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x121a7a;
        _Pack4();
        if (bVar14) {
          *(undefined4 *)((int)peVar11 + -0xe) = 0x121a88;
          iVar3 = GetBit(pBVar1,leftBit);
          *(undefined4 *)((int)peVar11 + -0xe) = 0x121a90;
          _L2X(iVar3,&tmpX);
          peVar5 = &tmpX;
        }
        else {
          peVar5 = right;
        }
        *(undefined4 *)dst = *(undefined4 *)peVar5;
        *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
        *(short *)((int)dst + 8) = (short)peVar5->mantissa;
        iVar3 = args->unknown0C;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x121ab6;
        iVar3 = LMULS(10,iVar3);
        dst = (void *)(iVar3 + (int)dst);
        leftBit = args->leftStep + leftBit;
        iVar3 = args->rightStep;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x121ad4;
        iVar3 = LMULS(10,iVar3);
        peVar11 = (extended80 *)((int)peVar11 + -10);
        right = (void *)(iVar3 + (int)right);
      }
    }
  }
  else {
    if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
      return errDomain;
    }
    pBVar1 = args->dst;
    dstBit = args->dstIndex;
    if ((args->leftType != 0xd) && (args->leftType != 0xe)) {
      return errDomain;
    }
    bits = args->leftData;
    leftBit = args->leftIndex;
    if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
      return errDomain;
    }
    bits_00 = args->rightData;
    rightBit = args->rightIndex;
    while (count = count + -1, count != -1) {
      iVar3 = GetBit(bits_00,rightBit);
      iVar4 = GetBit(bits,leftBit);
      if (iVar3 < iVar4) {
        iVar3 = GetBit(bits,leftBit);
      }
      else {
        iVar3 = GetBit(bits_00,rightBit);
      }
      SetBit(pBVar1,dstBit,iVar3);
      dstBit = args->unknown0C + dstBit;
      leftBit = args->leftStep + leftBit;
      rightBit = args->rightStep + rightBit;
    }
  }
  return errNone;
}


// ==== DyMinimum @ 00121c72  size 2068  callers: DyMinimum

/* A⌊B [high; C1_math] */

APLError __consulair DyMinimum(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  BitMap *bits_00;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  extended80 *peVar5;
  undefined4 *puVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  char cVar12;
  bool bVar13;
  char cVar14;
  extended80 tmpX;
  int count;
  uint dstBit;
  uint rightBit;
  uint leftBit;
  void *dst;
  void *right;
  void *left;
  ScalarKernelArgs *argsCopy;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  iVar3 = args->resultType;
  if (iVar3 == 2) {
    dst = (void *)(args->dstIndex * 4 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          if (*(int *)left < *(int *)right) {
            uVar2 = *(undefined4 *)left;
          }
          else {
            uVar2 = *(undefined4 *)right;
          }
          *(undefined4 *)dst = uVar2;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          left = (void *)(args->leftStep * 4 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          iVar3 = GetBit(pBVar1,rightBit);
          if (*(int *)left < iVar3) {
            iVar3 = *(int *)left;
          }
          else {
            iVar3 = GetBit(pBVar1,rightBit);
          }
          *(int *)dst = iVar3;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          left = (void *)(args->leftStep * 4 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      if (args->rightType != 2) {
        return errDomain;
      }
      right = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar3 = GetBit(pBVar1,leftBit);
        if (iVar3 < *(int *)right) {
          iVar3 = GetBit(pBVar1,leftBit);
        }
        else {
          iVar3 = *(int *)right;
        }
        *(int *)dst = iVar3;
        dst = (void *)(args->unknown0C * 4 + (int)dst);
        leftBit = args->leftStep + leftBit;
        right = (void *)(args->rightStep * 4 + (int)right);
      }
    }
  }
  else if (iVar3 == 3) {
    iVar3 = LMULS(10,args->dstIndex);
    dst = (void *)(iVar3 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,args->rightIndex);
      peVar7 = &tmpX;
      right = (void *)(iVar3 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar3 = *(int *)left;
        *(undefined4 *)((int)peVar7 + -4) = 0x121f6e;
        _L2X(iVar3,&tmpX);
        *(extended80 **)((int)peVar7 + -4) = &tmpX;
        *(void **)((int)peVar7 + -8) = right;
        *(undefined2 *)((int)peVar7 + -10) = 10;
        cVar12 = '\0';
        bVar13 = false;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar7 + -0xe) = 0x121f78;
        _Pack4();
        if (bVar13 || cVar14 != cVar12) {
          peVar5 = right;
        }
        else {
          iVar3 = *(int *)left;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x121f88;
          _L2X(iVar3,&tmpX);
          peVar5 = &tmpX;
        }
        *(undefined4 *)dst = *(undefined4 *)peVar5;
        *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
        *(short *)((int)dst + 8) = (short)peVar5->mantissa;
        iVar3 = args->unknown0C;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x121fae;
        iVar3 = LMULS(10,iVar3);
        dst = (void *)(iVar3 + (int)dst);
        left = (void *)(args->leftStep * 4 + (int)left);
        iVar3 = args->rightStep;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x121fce;
        iVar3 = LMULS(10,iVar3);
        peVar7 = (extended80 *)((int)peVar7 + -10);
        right = (void *)(iVar3 + (int)right);
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,args->leftIndex);
      peVar8 = &tmpX;
      peVar10 = &tmpX;
      left = (void *)(iVar3 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          iVar3 = *(int *)right;
          *(undefined4 *)((int)peVar8 + -4) = 0x122058;
          _L2X(iVar3,&tmpX);
          *(extended80 **)((int)peVar8 + -4) = &tmpX;
          *(void **)((int)peVar8 + -8) = left;
          *(undefined2 *)((int)peVar8 + -10) = 10;
          bVar13 = false;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x122062;
          _Pack4();
          if (bVar13) {
            peVar5 = left;
          }
          else {
            iVar3 = *(int *)right;
            peVar5 = &tmpX;
            *(undefined4 *)((int)peVar8 + -0xe) = 0x12207a;
            _L2X(iVar3,peVar5);
          }
          *(undefined4 *)dst = *(undefined4 *)peVar5;
          *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
          *(short *)((int)dst + 8) = (short)peVar5->mantissa;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x12209c;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1220ae;
          iVar3 = LMULS(10,iVar3);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          left = (void *)(iVar3 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,args->rightIndex);
        peVar9 = &tmpX;
        right = (void *)(iVar3 + (int)args->rightData);
        while (count != 0) {
          *(void **)((int)peVar9 + -4) = right;
          *(void **)((int)peVar9 + -8) = left;
          *(undefined2 *)((int)peVar9 + -10) = 10;
          bVar13 = false;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x122106;
          _Pack4();
          if (bVar13) {
            puVar6 = left;
          }
          else {
            puVar6 = right;
          }
          *(undefined4 *)dst = *puVar6;
          *(undefined4 *)((int)dst + 4) = puVar6[1];
          *(undefined2 *)((int)dst + 8) = *(undefined2 *)(puVar6 + 2);
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x122136;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x122148;
          iVar3 = LMULS(10,iVar3);
          left = (void *)(iVar3 + (int)left);
          iVar3 = args->rightStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x12215a;
          iVar3 = LMULS(10,iVar3);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          right = (void *)(iVar3 + (int)right);
          count = count + -1;
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          *(undefined4 *)((int)peVar10 + -4) = 0x122194;
          iVar3 = GetBit(pBVar1,rightBit);
          *(undefined4 *)((int)peVar10 + -4) = 0x1221a2;
          _L2X(iVar3,&tmpX);
          *(extended80 **)((int)peVar10 + -4) = &tmpX;
          *(void **)((int)peVar10 + -8) = left;
          *(undefined2 *)((int)peVar10 + -10) = 10;
          bVar13 = false;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1221ac;
          _Pack4();
          if (bVar13) {
            peVar5 = left;
          }
          else {
            *(undefined4 *)((int)peVar10 + -0xe) = 0x1221c2;
            iVar3 = GetBit(pBVar1,rightBit);
            peVar5 = &tmpX;
            *(undefined4 *)((int)peVar10 + -0xe) = 0x1221ca;
            _L2X(iVar3,peVar5);
          }
          *(undefined4 *)dst = *(undefined4 *)peVar5;
          *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
          *(short *)((int)dst + 8) = (short)peVar5->mantissa;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1221ec;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1221fe;
          iVar3 = LMULS(10,iVar3);
          peVar10 = (extended80 *)((int)peVar10 + -10);
          left = (void *)(iVar3 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,args->rightIndex);
      peVar11 = &tmpX;
      right = (void *)(iVar3 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        *(undefined4 *)((int)peVar11 + -4) = 0x12229e;
        iVar3 = GetBit(pBVar1,leftBit);
        *(undefined4 *)((int)peVar11 + -4) = 0x1222ac;
        _L2X(iVar3,&tmpX);
        *(extended80 **)((int)peVar11 + -4) = &tmpX;
        *(void **)((int)peVar11 + -8) = right;
        *(undefined2 *)((int)peVar11 + -10) = 10;
        cVar12 = '\0';
        bVar13 = false;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar11 + -0xe) = 0x1222b6;
        _Pack4();
        if (bVar13 || cVar14 != cVar12) {
          peVar5 = right;
        }
        else {
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1222c4;
          iVar3 = GetBit(pBVar1,leftBit);
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1222cc;
          _L2X(iVar3,&tmpX);
          peVar5 = &tmpX;
        }
        *(undefined4 *)dst = *(undefined4 *)peVar5;
        *(undefined4 *)((int)dst + 4) = *(undefined4 *)((int)&peVar5->mantissa + 2);
        *(short *)((int)dst + 8) = (short)peVar5->mantissa;
        iVar3 = args->unknown0C;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x1222f2;
        iVar3 = LMULS(10,iVar3);
        dst = (void *)(iVar3 + (int)dst);
        leftBit = args->leftStep + leftBit;
        iVar3 = args->rightStep;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x122310;
        iVar3 = LMULS(10,iVar3);
        peVar11 = (extended80 *)((int)peVar11 + -10);
        right = (void *)(iVar3 + (int)right);
      }
    }
  }
  else {
    if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
      return errDomain;
    }
    pBVar1 = args->dst;
    dstBit = args->dstIndex;
    if ((args->leftType != 0xd) && (args->leftType != 0xe)) {
      return errDomain;
    }
    bits = args->leftData;
    leftBit = args->leftIndex;
    if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
      return errDomain;
    }
    bits_00 = args->rightData;
    rightBit = args->rightIndex;
    while (count = count + -1, count != -1) {
      iVar3 = GetBit(bits_00,rightBit);
      iVar4 = GetBit(bits,leftBit);
      if (iVar4 < iVar3) {
        iVar3 = GetBit(bits,leftBit);
      }
      else {
        iVar3 = GetBit(bits_00,rightBit);
      }
      SetBit(pBVar1,dstBit,iVar3);
      dstBit = args->unknown0C + dstBit;
      leftBit = args->leftStep + leftBit;
      rightBit = args->rightStep + rightBit;
    }
  }
  return errNone;
}


// ==== DyResidue @ 001224ae  size 3816  callers: DyResidue

/* A|B. int: r = B rem A (LDIVS), then r += A if r is outside [0,A) (A>0) or (A,0] (A<=0). A=0: the
   remainder of a zero divisor is 0, so 0|B gives 0 instead of B. Floats via FOREM with sign
   fix-ups; bits/bits integer. */

APLError __consulair DyResidue(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  extended80 *peVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  extended80 *peVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  char cVar17;
  bool bVar18;
  char cVar19;
  bool bVar20;
  DivResult DVar21;
  extended80 tmpX;
  extended80 leftX;
  extended80 rem;
  int r;
  int count;
  uint dstBit;
  uint rightBit;
  uint leftBit;
  void *dst;
  void *right;
  void *left;
  ScalarKernelArgs *argsCopy;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  iVar3 = args->resultType;
  if (iVar3 == 2) {
    dst = (void *)(args->dstIndex * 4 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          if (*(int *)left == 0) {
            r = *(int *)right;
          }
          else {
            DVar21 = LDIVS(*(int *)left,*(int *)right);
            r = DVar21.rem;
          }
          if (*(int *)left < 1) {
            if ((r < 1) && (*(int *)left <= r)) {
              bVar20 = false;
            }
            else {
              bVar20 = true;
            }
            if (bVar20) {
              r = *(int *)left + r;
            }
          }
          else {
            if ((r < 0) || (*(int *)left < r)) {
              bVar20 = true;
            }
            else {
              bVar20 = false;
            }
            if (bVar20) {
              r = *(int *)left + r;
            }
          }
          *(int *)dst = r;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          left = (void *)(args->leftStep * 4 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while (count = count + -1, count != -1) {
          if (*(int *)left == 0) {
            r = GetBit(pBVar1,rightBit);
          }
          else {
            iVar3 = GetBit(pBVar1,rightBit);
            DVar21 = LDIVS(*(int *)left,iVar3);
            r = DVar21.rem;
          }
          if (*(int *)left < 1) {
            if ((r < 1) && (*(int *)left <= r)) {
              bVar20 = false;
            }
            else {
              bVar20 = true;
            }
            if (bVar20) {
              r = *(int *)left + r;
            }
          }
          else {
            if ((r < 0) || (*(int *)left < r)) {
              bVar20 = true;
            }
            else {
              bVar20 = false;
            }
            if (bVar20) {
              r = *(int *)left + r;
            }
          }
          *(int *)dst = r;
          dst = (void *)(args->unknown0C * 4 + (int)dst);
          left = (void *)(args->leftStep * 4 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      if (args->rightType != 2) {
        return errDomain;
      }
      right = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar3 = GetBit(pBVar1,leftBit);
        if (iVar3 == 0) {
          r = *(int *)right;
        }
        else {
          iVar3 = GetBit(pBVar1,leftBit);
          DVar21 = LDIVS(iVar3,*(int *)right);
          r = DVar21.rem;
        }
        iVar3 = GetBit(pBVar1,leftBit);
        if (iVar3 < 1) {
          bVar20 = r == 0;
          bVar18 = false;
          iVar3 = r;
          if (r < 1) {
            iVar2 = GetBit(pBVar1,leftBit);
            bVar18 = SBORROW4(iVar2,r);
            iVar3 = iVar2 - r;
            bVar20 = iVar2 == r;
          }
          if (!bVar20 && bVar18 == iVar3 < 0) {
            iVar3 = GetBit(pBVar1,leftBit);
            r = iVar3 + r;
          }
        }
        else {
          bVar20 = r < 0;
          bVar18 = false;
          if (!bVar20) {
            iVar3 = GetBit(pBVar1,leftBit);
            bVar18 = SBORROW4(iVar3,r);
            bVar20 = iVar3 - r < 0;
          }
          if (bVar18 != bVar20) {
            iVar3 = GetBit(pBVar1,leftBit);
            r = iVar3 + r;
          }
        }
        *(int *)dst = r;
        dst = (void *)(args->unknown0C * 4 + (int)dst);
        leftBit = args->leftStep + leftBit;
        right = (void *)(args->rightStep * 4 + (int)right);
      }
    }
  }
  else if (iVar3 == 3) {
    iVar3 = LMULS(10,args->dstIndex);
    dst = (void *)(iVar3 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      left = (void *)(args->leftIndex * 4 + (int)args->leftData);
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,args->rightIndex);
      peVar5 = &tmpX;
      right = (void *)(iVar3 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        if (*(int *)left == 0) {
          rem._0_4_ = *(undefined4 *)right;
          rem.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
          rem.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
        }
        else {
          tmpX._0_4_ = *(undefined4 *)right;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
          iVar3 = *(int *)left;
          *(undefined4 *)((int)peVar5 + -4) = 0x12294a;
          _L2X(iVar3,&leftX);
          *(extended80 **)((int)peVar5 + -4) = &leftX;
          *(extended80 **)((int)peVar5 + -8) = &tmpX;
          *(undefined2 *)((int)peVar5 + -10) = 0xc;
          *(undefined4 *)((int)peVar5 + -0xe) = 0x122956;
          _Pack4();
          peVar5 = (extended80 *)((int)peVar5 + -10);
          rem._0_4_ = tmpX._0_4_;
          rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
          rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
        }
        iVar3 = *(int *)left;
        *(undefined4 *)((int)peVar5 + -4) = 0x122976;
        _L2X(iVar3,&tmpX);
        *(extended80 **)((int)peVar5 + -4) = &tmpX;
        *(extended80 **)((int)peVar5 + -8) = &kZeroX_1239A8;
        *(undefined2 *)((int)peVar5 + -10) = 10;
        bVar20 = false;
        *(undefined4 *)((int)peVar5 + -0xe) = 0x122982;
        _Pack4();
        if (bVar20) {
          *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar5 + -0x12) = &rem;
          *(undefined2 *)((int)peVar5 + -0x14) = 10;
          bVar20 = false;
          *(undefined4 *)((int)peVar5 + -0x18) = 0x122994;
          _Pack4();
          puVar6 = (undefined1 *)((int)peVar5 + -0x14);
          if (bVar20) {
LAB_001229b2:
            bVar20 = true;
            peVar5 = (extended80 *)puVar6;
          }
          else {
            iVar3 = *(int *)left;
            *(undefined4 *)((int)peVar5 + -0x18) = 0x1229a4;
            _L2X(iVar3,&tmpX);
            *(extended80 **)((int)peVar5 + -0x18) = &tmpX;
            *(extended80 **)((int)peVar5 + -0x1c) = &rem;
            *(undefined2 *)((int)peVar5 + -0x1e) = 10;
            cVar17 = '\0';
            bVar20 = false;
            cVar19 = '\0';
            *(undefined4 *)((int)peVar5 + -0x22) = 0x1229b0;
            _Pack4();
            puVar6 = (undefined1 *)((int)peVar5 + -0x1e);
            peVar5 = (extended80 *)((int)peVar5 + -0x1e);
            if (!bVar20 && cVar19 == cVar17) goto LAB_001229b2;
            bVar20 = false;
          }
          if (bVar20) {
            tmpX._0_4_ = rem._0_4_;
            tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
            tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
            iVar3 = *(int *)left;
            *(undefined4 *)((int)peVar5 + -4) = 0x1229e0;
            _L2X(iVar3,&leftX);
            *(extended80 **)((int)peVar5 + -4) = &leftX;
            *(extended80 **)((int)peVar5 + -8) = &tmpX;
            *(undefined2 *)((int)peVar5 + -10) = 0;
            *(undefined4 *)((int)peVar5 + -0xe) = 0x1229ea;
            _Pack4();
            peVar5 = (extended80 *)((int)peVar5 + -10);
            rem._0_4_ = tmpX._0_4_;
            rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
            rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
          }
        }
        else {
          *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar5 + -0x12) = &rem;
          *(undefined2 *)((int)peVar5 + -0x14) = 10;
          cVar17 = '\0';
          bVar20 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar5 + -0x18) = 0x122a0e;
          _Pack4();
          puVar7 = (undefined1 *)((int)peVar5 + -0x14);
          if (bVar20 || cVar19 != cVar17) {
            iVar3 = *(int *)left;
            *(undefined4 *)((int)peVar5 + -0x18) = 0x122a1e;
            _L2X(iVar3,&tmpX);
            *(extended80 **)((int)peVar5 + -0x18) = &tmpX;
            *(extended80 **)((int)peVar5 + -0x1c) = &rem;
            *(undefined2 *)((int)peVar5 + -0x1e) = 10;
            bVar20 = false;
            *(undefined4 *)((int)peVar5 + -0x22) = 0x122a2a;
            _Pack4();
            puVar7 = (undefined1 *)((int)peVar5 + -0x1e);
            peVar5 = (extended80 *)((int)peVar5 + -0x1e);
            if (bVar20) goto LAB_00122a2c;
            bVar20 = false;
          }
          else {
LAB_00122a2c:
            bVar20 = true;
            peVar5 = (extended80 *)puVar7;
          }
          if (bVar20) {
            tmpX._0_4_ = rem._0_4_;
            tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
            tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
            iVar3 = *(int *)left;
            *(undefined4 *)((int)peVar5 + -4) = 0x122a5a;
            _L2X(iVar3,&leftX);
            *(extended80 **)((int)peVar5 + -4) = &leftX;
            *(extended80 **)((int)peVar5 + -8) = &tmpX;
            *(undefined2 *)((int)peVar5 + -10) = 0;
            *(undefined4 *)((int)peVar5 + -0xe) = 0x122a64;
            _Pack4();
            peVar5 = (extended80 *)((int)peVar5 + -10);
            rem._0_4_ = tmpX._0_4_;
            rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
            rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
          }
        }
        *(undefined4 *)dst = rem._0_4_;
        *(undefined4 *)((int)dst + 4) = rem.mantissa._2_4_;
        *(undefined2 *)((int)dst + 8) = rem.mantissa._6_2_;
        iVar3 = args->unknown0C;
        *(undefined4 *)((int)peVar5 + -4) = 0x122a98;
        iVar3 = LMULS(10,iVar3);
        dst = (void *)(iVar3 + (int)dst);
        left = (void *)(args->leftStep * 4 + (int)left);
        iVar3 = args->rightStep;
        *(undefined4 *)((int)peVar5 + -4) = 0x122ab8;
        iVar3 = LMULS(10,iVar3);
        right = (void *)(iVar3 + (int)right);
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,args->leftIndex);
      peVar8 = &tmpX;
      peVar5 = &tmpX;
      left = (void *)(iVar3 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        right = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while( true ) {
          count = count + -1;
          bVar20 = count == -1;
          if (bVar20) break;
          *(undefined4 *)((int)peVar8 + -4) = 0x122b36;
          _X2B();
          if (bVar20) {
            iVar3 = *(int *)right;
            *(undefined4 *)((int)peVar8 + -4) = 0x122b48;
            _L2X(iVar3,&rem);
          }
          else {
            iVar3 = *(int *)right;
            *(undefined4 *)((int)peVar8 + -4) = 0x122b5e;
            _L2X(iVar3,&tmpX);
            *(void **)((int)peVar8 + -4) = left;
            *(extended80 **)((int)peVar8 + -8) = &tmpX;
            *(undefined2 *)((int)peVar8 + -10) = 0xc;
            *(undefined4 *)((int)peVar8 + -0xe) = 0x122b68;
            puVar4 = (undefined4 *)_Pack4();
            peVar8 = (extended80 *)((int)peVar8 + -10);
            rem._0_4_ = *puVar4;
            rem.mantissa._2_4_ = puVar4[1];
            rem.mantissa._6_2_ = *(undefined2 *)(puVar4 + 2);
          }
          *(extended80 **)((int)peVar8 + -4) = &kZeroX_1239A8;
          *(void **)((int)peVar8 + -8) = left;
          *(undefined2 *)((int)peVar8 + -10) = 10;
          cVar17 = '\0';
          bVar20 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar8 + -0xe) = 0x122b88;
          _Pack4();
          if (bVar20 || cVar19 != cVar17) {
            *(extended80 **)((int)peVar8 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar8 + -0x12) = &rem;
            *(undefined2 *)((int)peVar8 + -0x14) = 10;
            cVar17 = '\0';
            bVar20 = false;
            cVar19 = '\0';
            *(undefined4 *)((int)peVar8 + -0x18) = 0x122c00;
            _Pack4();
            puVar10 = (undefined1 *)((int)peVar8 + -0x14);
            if (bVar20 || cVar19 != cVar17) {
              *(void **)((int)peVar8 + -0x18) = left;
              *(extended80 **)((int)peVar8 + -0x1c) = &rem;
              *(undefined2 *)((int)peVar8 + -0x1e) = 10;
              bVar20 = false;
              *(undefined4 *)((int)peVar8 + -0x22) = 0x122c12;
              _Pack4();
              puVar10 = (undefined1 *)((int)peVar8 + -0x1e);
              peVar8 = (extended80 *)((int)peVar8 + -0x1e);
              if (bVar20) goto LAB_00122c14;
              bVar20 = false;
            }
            else {
LAB_00122c14:
              bVar20 = true;
              peVar8 = (extended80 *)puVar10;
            }
            if (bVar20) {
              tmpX._0_4_ = rem._0_4_;
              tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
              tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
              *(void **)((int)peVar8 + -4) = left;
              *(extended80 **)((int)peVar8 + -8) = &tmpX;
              *(undefined2 *)((int)peVar8 + -10) = 0;
              *(undefined4 *)((int)peVar8 + -0xe) = 0x122c42;
              _Pack4();
              peVar8 = (extended80 *)((int)peVar8 + -10);
              rem._0_4_ = tmpX._0_4_;
              rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
              rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
            }
          }
          else {
            *(extended80 **)((int)peVar8 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar8 + -0x12) = &rem;
            *(undefined2 *)((int)peVar8 + -0x14) = 10;
            bVar20 = false;
            *(undefined4 *)((int)peVar8 + -0x18) = 0x122b9a;
            _Pack4();
            puVar9 = (undefined1 *)((int)peVar8 + -0x14);
            if (bVar20) {
LAB_00122bae:
              bVar20 = true;
              peVar8 = (extended80 *)puVar9;
            }
            else {
              *(void **)((int)peVar8 + -0x18) = left;
              *(extended80 **)((int)peVar8 + -0x1c) = &rem;
              *(undefined2 *)((int)peVar8 + -0x1e) = 10;
              cVar17 = '\0';
              bVar20 = false;
              cVar19 = '\0';
              *(undefined4 *)((int)peVar8 + -0x22) = 0x122bac;
              _Pack4();
              puVar9 = (undefined1 *)((int)peVar8 + -0x1e);
              peVar8 = (extended80 *)((int)peVar8 + -0x1e);
              if (!bVar20 && cVar19 == cVar17) goto LAB_00122bae;
              bVar20 = false;
            }
            if (bVar20) {
              tmpX._0_4_ = rem._0_4_;
              tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
              tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
              *(void **)((int)peVar8 + -4) = left;
              *(extended80 **)((int)peVar8 + -8) = &tmpX;
              *(undefined2 *)((int)peVar8 + -10) = 0;
              *(undefined4 *)((int)peVar8 + -0xe) = 0x122bdc;
              _Pack4();
              peVar8 = (extended80 *)((int)peVar8 + -10);
              rem._0_4_ = tmpX._0_4_;
              rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
              rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
            }
          }
          *(undefined4 *)dst = rem._0_4_;
          *(undefined4 *)((int)dst + 4) = rem.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = rem.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar8 + -4) = 0x122c76;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar8 + -4) = 0x122c88;
          iVar3 = LMULS(10,iVar3);
          left = (void *)(iVar3 + (int)left);
          right = (void *)(args->rightStep * 4 + (int)right);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,args->rightIndex);
        peVar5 = &tmpX;
        right = (void *)(iVar3 + (int)args->rightData);
        while( true ) {
          count = count + -1;
          bVar20 = count == -1;
          if (bVar20) break;
          *(undefined4 *)((int)peVar5 + -4) = 0x122cd6;
          _X2B();
          if (bVar20) {
            rem._0_4_ = *(undefined4 *)right;
            rem.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
            rem.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
          }
          else {
            tmpX._0_4_ = *(undefined4 *)right;
            tmpX.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
            tmpX.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
            *(void **)((int)peVar5 + -4) = left;
            *(extended80 **)((int)peVar5 + -8) = &tmpX;
            *(undefined2 *)((int)peVar5 + -10) = 0xc;
            *(undefined4 *)((int)peVar5 + -0xe) = 0x122d16;
            _Pack4();
            peVar5 = (extended80 *)((int)peVar5 + -10);
            rem._0_4_ = tmpX._0_4_;
            rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
            rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
          }
          *(extended80 **)((int)peVar5 + -4) = &kZeroX_1239A8;
          *(void **)((int)peVar5 + -8) = left;
          *(undefined2 *)((int)peVar5 + -10) = 10;
          cVar17 = '\0';
          bVar20 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar5 + -0xe) = 0x122d38;
          _Pack4();
          if (bVar20 || cVar19 != cVar17) {
            *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar5 + -0x12) = &rem;
            *(undefined2 *)((int)peVar5 + -0x14) = 10;
            cVar17 = '\0';
            bVar20 = false;
            cVar19 = '\0';
            *(undefined4 *)((int)peVar5 + -0x18) = 0x122db0;
            _Pack4();
            puVar12 = (undefined1 *)((int)peVar5 + -0x14);
            if (bVar20 || cVar19 != cVar17) {
              *(void **)((int)peVar5 + -0x18) = left;
              *(extended80 **)((int)peVar5 + -0x1c) = &rem;
              *(undefined2 *)((int)peVar5 + -0x1e) = 10;
              bVar20 = false;
              *(undefined4 *)((int)peVar5 + -0x22) = 0x122dc2;
              _Pack4();
              puVar12 = (undefined1 *)((int)peVar5 + -0x1e);
              peVar5 = (extended80 *)((int)peVar5 + -0x1e);
              if (bVar20) goto LAB_00122dc4;
              bVar20 = false;
            }
            else {
LAB_00122dc4:
              bVar20 = true;
              peVar5 = (extended80 *)puVar12;
            }
            if (bVar20) {
              tmpX._0_4_ = rem._0_4_;
              tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
              tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
              *(void **)((int)peVar5 + -4) = left;
              *(extended80 **)((int)peVar5 + -8) = &tmpX;
              *(undefined2 *)((int)peVar5 + -10) = 0;
              *(undefined4 *)((int)peVar5 + -0xe) = 0x122df2;
              _Pack4();
              peVar5 = (extended80 *)((int)peVar5 + -10);
              rem._0_4_ = tmpX._0_4_;
              rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
              rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
            }
          }
          else {
            *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar5 + -0x12) = &rem;
            *(undefined2 *)((int)peVar5 + -0x14) = 10;
            bVar20 = false;
            *(undefined4 *)((int)peVar5 + -0x18) = 0x122d4a;
            _Pack4();
            puVar11 = (undefined1 *)((int)peVar5 + -0x14);
            if (bVar20) {
LAB_00122d5e:
              bVar20 = true;
              peVar5 = (extended80 *)puVar11;
            }
            else {
              *(void **)((int)peVar5 + -0x18) = left;
              *(extended80 **)((int)peVar5 + -0x1c) = &rem;
              *(undefined2 *)((int)peVar5 + -0x1e) = 10;
              cVar17 = '\0';
              bVar20 = false;
              cVar19 = '\0';
              *(undefined4 *)((int)peVar5 + -0x22) = 0x122d5c;
              _Pack4();
              puVar11 = (undefined1 *)((int)peVar5 + -0x1e);
              peVar5 = (extended80 *)((int)peVar5 + -0x1e);
              if (!bVar20 && cVar19 == cVar17) goto LAB_00122d5e;
              bVar20 = false;
            }
            if (bVar20) {
              tmpX._0_4_ = rem._0_4_;
              tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
              tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
              *(void **)((int)peVar5 + -4) = left;
              *(extended80 **)((int)peVar5 + -8) = &tmpX;
              *(undefined2 *)((int)peVar5 + -10) = 0;
              *(undefined4 *)((int)peVar5 + -0xe) = 0x122d8c;
              _Pack4();
              peVar5 = (extended80 *)((int)peVar5 + -10);
              rem._0_4_ = tmpX._0_4_;
              rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
              rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
            }
          }
          *(undefined4 *)dst = rem._0_4_;
          *(undefined4 *)((int)dst + 4) = rem.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = rem.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar5 + -4) = 0x122e26;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar5 + -4) = 0x122e38;
          iVar3 = LMULS(10,iVar3);
          left = (void *)(iVar3 + (int)left);
          iVar3 = args->rightStep;
          *(undefined4 *)((int)peVar5 + -4) = 0x122e4a;
          iVar3 = LMULS(10,iVar3);
          right = (void *)(iVar3 + (int)right);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightBit = args->rightIndex;
        while( true ) {
          count = count + -1;
          bVar20 = count == -1;
          if (bVar20) break;
          *(undefined4 *)((int)peVar5 + -4) = 0x122e82;
          _X2B();
          if (bVar20) {
            *(undefined4 *)((int)peVar5 + -4) = 0x122e92;
            iVar3 = GetBit(pBVar1,rightBit);
            *(undefined4 *)((int)peVar5 + -4) = 0x122e9a;
            _L2X(iVar3,&rem);
          }
          else {
            *(undefined4 *)((int)peVar5 + -4) = 0x122eaa;
            iVar3 = GetBit(pBVar1,rightBit);
            *(undefined4 *)((int)peVar5 + -4) = 0x122eb8;
            _L2X(iVar3,&tmpX);
            *(void **)((int)peVar5 + -4) = left;
            *(extended80 **)((int)peVar5 + -8) = &tmpX;
            *(undefined2 *)((int)peVar5 + -10) = 0xc;
            *(undefined4 *)((int)peVar5 + -0xe) = 0x122ec2;
            puVar4 = (undefined4 *)_Pack4();
            peVar5 = (extended80 *)((int)peVar5 + -10);
            rem._0_4_ = *puVar4;
            rem.mantissa._2_4_ = puVar4[1];
            rem.mantissa._6_2_ = *(undefined2 *)(puVar4 + 2);
          }
          *(extended80 **)((int)peVar5 + -4) = &kZeroX_1239A8;
          *(void **)((int)peVar5 + -8) = left;
          *(undefined2 *)((int)peVar5 + -10) = 10;
          cVar17 = '\0';
          bVar20 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar5 + -0xe) = 0x122ee2;
          _Pack4();
          if (bVar20 || cVar19 != cVar17) {
            *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar5 + -0x12) = &rem;
            *(undefined2 *)((int)peVar5 + -0x14) = 10;
            cVar17 = '\0';
            bVar20 = false;
            cVar19 = '\0';
            *(undefined4 *)((int)peVar5 + -0x18) = 0x122f5a;
            _Pack4();
            puVar14 = (undefined1 *)((int)peVar5 + -0x14);
            if (bVar20 || cVar19 != cVar17) {
              *(void **)((int)peVar5 + -0x18) = left;
              *(extended80 **)((int)peVar5 + -0x1c) = &rem;
              *(undefined2 *)((int)peVar5 + -0x1e) = 10;
              bVar20 = false;
              *(undefined4 *)((int)peVar5 + -0x22) = 0x122f6c;
              _Pack4();
              puVar14 = (undefined1 *)((int)peVar5 + -0x1e);
              peVar5 = (extended80 *)((int)peVar5 + -0x1e);
              if (bVar20) goto LAB_00122f6e;
              bVar20 = false;
            }
            else {
LAB_00122f6e:
              bVar20 = true;
              peVar5 = (extended80 *)puVar14;
            }
            if (bVar20) {
              tmpX._0_4_ = rem._0_4_;
              tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
              tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
              *(void **)((int)peVar5 + -4) = left;
              *(extended80 **)((int)peVar5 + -8) = &tmpX;
              *(undefined2 *)((int)peVar5 + -10) = 0;
              *(undefined4 *)((int)peVar5 + -0xe) = 0x122f9c;
              _Pack4();
              peVar5 = (extended80 *)((int)peVar5 + -10);
              rem._0_4_ = tmpX._0_4_;
              rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
              rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
            }
          }
          else {
            *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar5 + -0x12) = &rem;
            *(undefined2 *)((int)peVar5 + -0x14) = 10;
            bVar20 = false;
            *(undefined4 *)((int)peVar5 + -0x18) = 0x122ef4;
            _Pack4();
            puVar13 = (undefined1 *)((int)peVar5 + -0x14);
            if (bVar20) {
LAB_00122f08:
              bVar20 = true;
              peVar5 = (extended80 *)puVar13;
            }
            else {
              *(void **)((int)peVar5 + -0x18) = left;
              *(extended80 **)((int)peVar5 + -0x1c) = &rem;
              *(undefined2 *)((int)peVar5 + -0x1e) = 10;
              cVar17 = '\0';
              bVar20 = false;
              cVar19 = '\0';
              *(undefined4 *)((int)peVar5 + -0x22) = 0x122f06;
              _Pack4();
              puVar13 = (undefined1 *)((int)peVar5 + -0x1e);
              peVar5 = (extended80 *)((int)peVar5 + -0x1e);
              if (!bVar20 && cVar19 == cVar17) goto LAB_00122f08;
              bVar20 = false;
            }
            if (bVar20) {
              tmpX._0_4_ = rem._0_4_;
              tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
              tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
              *(void **)((int)peVar5 + -4) = left;
              *(extended80 **)((int)peVar5 + -8) = &tmpX;
              *(undefined2 *)((int)peVar5 + -10) = 0;
              *(undefined4 *)((int)peVar5 + -0xe) = 0x122f36;
              _Pack4();
              peVar5 = (extended80 *)((int)peVar5 + -10);
              rem._0_4_ = tmpX._0_4_;
              rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
              rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
            }
          }
          *(undefined4 *)dst = rem._0_4_;
          *(undefined4 *)((int)dst + 4) = rem.mantissa._2_4_;
          *(undefined2 *)((int)dst + 8) = rem.mantissa._6_2_;
          iVar3 = args->unknown0C;
          *(undefined4 *)((int)peVar5 + -4) = 0x122fd0;
          iVar3 = LMULS(10,iVar3);
          dst = (void *)(iVar3 + (int)dst);
          iVar3 = args->leftStep;
          *(undefined4 *)((int)peVar5 + -4) = 0x122fe2;
          iVar3 = LMULS(10,iVar3);
          left = (void *)(iVar3 + (int)left);
          rightBit = args->rightStep + rightBit;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->leftData;
      leftBit = args->leftIndex;
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,args->rightIndex);
      peVar5 = &tmpX;
      right = (void *)(iVar3 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        *(undefined4 *)((int)peVar5 + -4) = 0x123082;
        iVar3 = GetBit(pBVar1,leftBit);
        if (iVar3 == 0) {
          rem._0_4_ = *(undefined4 *)right;
          rem.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
          rem.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
        }
        else {
          *(undefined4 *)((int)peVar5 + -4) = 0x1230ac;
          iVar3 = GetBit(pBVar1,leftBit);
          tmpX._0_4_ = *(undefined4 *)right;
          tmpX.mantissa._2_4_ = *(undefined4 *)((int)right + 4);
          tmpX.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
          *(undefined4 *)((int)peVar5 + -4) = 0x1230c8;
          _L2X(iVar3,&leftX);
          *(extended80 **)((int)peVar5 + -4) = &leftX;
          *(extended80 **)((int)peVar5 + -8) = &tmpX;
          *(undefined2 *)((int)peVar5 + -10) = 0xc;
          *(undefined4 *)((int)peVar5 + -0xe) = 0x1230d4;
          _Pack4();
          peVar5 = (extended80 *)((int)peVar5 + -10);
          rem._0_4_ = tmpX._0_4_;
          rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
          rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
        }
        *(undefined4 *)((int)peVar5 + -4) = 0x1230f2;
        iVar3 = GetBit(pBVar1,leftBit);
        *(undefined4 *)((int)peVar5 + -4) = 0x1230fa;
        _L2X(iVar3,&tmpX);
        *(extended80 **)((int)peVar5 + -4) = &tmpX;
        *(extended80 **)((int)peVar5 + -8) = &kZeroX_1239A8;
        *(undefined2 *)((int)peVar5 + -10) = 10;
        bVar20 = false;
        *(undefined4 *)((int)peVar5 + -0xe) = 0x123106;
        _Pack4();
        if (bVar20) {
          *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar5 + -0x12) = &rem;
          *(undefined2 *)((int)peVar5 + -0x14) = 10;
          bVar20 = false;
          *(undefined4 *)((int)peVar5 + -0x18) = 0x123118;
          _Pack4();
          puVar15 = (undefined1 *)((int)peVar5 + -0x14);
          if (bVar20) {
LAB_0012313c:
            bVar20 = true;
            peVar5 = (extended80 *)puVar15;
          }
          else {
            *(undefined4 *)((int)peVar5 + -0x18) = 0x123126;
            iVar3 = GetBit(pBVar1,leftBit);
            *(undefined4 *)((int)peVar5 + -0x18) = 0x12312e;
            _L2X(iVar3,&tmpX);
            *(extended80 **)((int)peVar5 + -0x18) = &tmpX;
            *(extended80 **)((int)peVar5 + -0x1c) = &rem;
            *(undefined2 *)((int)peVar5 + -0x1e) = 10;
            cVar17 = '\0';
            bVar20 = false;
            cVar19 = '\0';
            *(undefined4 *)((int)peVar5 + -0x22) = 0x12313a;
            _Pack4();
            puVar15 = (undefined1 *)((int)peVar5 + -0x1e);
            peVar5 = (extended80 *)((int)peVar5 + -0x1e);
            if (!bVar20 && cVar19 == cVar17) goto LAB_0012313c;
            bVar20 = false;
          }
          if (bVar20) {
            *(undefined4 *)((int)peVar5 + -4) = 0x123156;
            iVar3 = GetBit(pBVar1,leftBit);
            tmpX._0_4_ = rem._0_4_;
            tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
            tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
            *(undefined4 *)((int)peVar5 + -4) = 0x123170;
            _L2X(iVar3,&leftX);
            *(extended80 **)((int)peVar5 + -4) = &leftX;
            *(extended80 **)((int)peVar5 + -8) = &tmpX;
            *(undefined2 *)((int)peVar5 + -10) = 0;
            *(undefined4 *)((int)peVar5 + -0xe) = 0x12317a;
            _Pack4();
            peVar5 = (extended80 *)((int)peVar5 + -10);
            rem._0_4_ = tmpX._0_4_;
            rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
            rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
          }
        }
        else {
          *(extended80 **)((int)peVar5 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar5 + -0x12) = &rem;
          *(undefined2 *)((int)peVar5 + -0x14) = 10;
          cVar17 = '\0';
          bVar20 = false;
          cVar19 = '\0';
          *(undefined4 *)((int)peVar5 + -0x18) = 0x12319e;
          _Pack4();
          puVar16 = (undefined1 *)((int)peVar5 + -0x14);
          if (bVar20 || cVar19 != cVar17) {
            *(undefined4 *)((int)peVar5 + -0x18) = 0x1231ac;
            iVar3 = GetBit(pBVar1,leftBit);
            *(undefined4 *)((int)peVar5 + -0x18) = 0x1231b4;
            _L2X(iVar3,&tmpX);
            *(extended80 **)((int)peVar5 + -0x18) = &tmpX;
            *(extended80 **)((int)peVar5 + -0x1c) = &rem;
            *(undefined2 *)((int)peVar5 + -0x1e) = 10;
            bVar20 = false;
            *(undefined4 *)((int)peVar5 + -0x22) = 0x1231c0;
            _Pack4();
            puVar16 = (undefined1 *)((int)peVar5 + -0x1e);
            peVar5 = (extended80 *)((int)peVar5 + -0x1e);
            if (bVar20) goto LAB_001231c2;
            bVar20 = false;
          }
          else {
LAB_001231c2:
            bVar20 = true;
            peVar5 = (extended80 *)puVar16;
          }
          if (bVar20) {
            *(undefined4 *)((int)peVar5 + -4) = 0x1231dc;
            iVar3 = GetBit(pBVar1,leftBit);
            tmpX._0_4_ = rem._0_4_;
            tmpX.mantissa._2_4_ = rem.mantissa._2_4_;
            tmpX.mantissa._6_2_ = rem.mantissa._6_2_;
            *(undefined4 *)((int)peVar5 + -4) = 0x1231f6;
            _L2X(iVar3,&leftX);
            *(extended80 **)((int)peVar5 + -4) = &leftX;
            *(extended80 **)((int)peVar5 + -8) = &tmpX;
            *(undefined2 *)((int)peVar5 + -10) = 0;
            *(undefined4 *)((int)peVar5 + -0xe) = 0x123200;
            _Pack4();
            peVar5 = (extended80 *)((int)peVar5 + -10);
            rem._0_4_ = tmpX._0_4_;
            rem.mantissa._2_4_ = tmpX.mantissa._2_4_;
            rem.mantissa._6_2_ = tmpX.mantissa._6_2_;
          }
        }
        *(undefined4 *)dst = rem._0_4_;
        *(undefined4 *)((int)dst + 4) = rem.mantissa._2_4_;
        *(undefined2 *)((int)dst + 8) = rem.mantissa._6_2_;
        iVar3 = args->unknown0C;
        *(undefined4 *)((int)peVar5 + -4) = 0x123234;
        iVar3 = LMULS(10,iVar3);
        dst = (void *)(iVar3 + (int)dst);
        leftBit = args->leftStep + leftBit;
        iVar3 = args->rightStep;
        *(undefined4 *)((int)peVar5 + -4) = 0x123252;
        iVar3 = LMULS(10,iVar3);
        right = (void *)(iVar3 + (int)right);
      }
    }
  }
  else {
    if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
      return errDomain;
    }
    pBVar1 = args->dst;
    dstBit = args->dstIndex;
    if ((args->leftType != 0xd) && (args->leftType != 0xe)) {
      return errDomain;
    }
    if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
      return errDomain;
    }
    bits = args->rightData;
    rightBit = args->rightIndex;
    while (count = count + -1, count != -1) {
      iVar3 = GetBit(bits,rightBit);
      SetBit(pBVar1,dstBit,iVar3);
      dstBit = args->unknown0C + dstBit;
      rightBit = args->rightStep + rightBit;
    }
  }
  return errNone;
}


// ==== DyPower @ 001233be  size 1494  callers: DyPower

/* A*B, result float. Integer or boolean B: XpwrI (SANE FOXPWRI), which reads only the low 16 bits
   of the exponent as a signed INTEGER (the glue passes the address of the long's low word), so
   2*65536 = 1, 2*40000 = 0 and 1.0001*70000 = about 1.56. Float B: XpwrY (FOXPWRY). No domain
   checks: a negative base with a non-integral exponent gives NaN, 0*negative gives INF, instead of
   DOMAIN ERROR. Char or other types: errDomain. */

APLError __consulair DyPower(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  extended80 x;
  extended80 x_00;
  extended80 x_01;
  extended80 x_02;
  extended80 x_03;
  extended80 y;
  extended80 y_00;
  extended80 y_01;
  int iVar2;
  extended80 *peVar3;
  extended80 leftX;
  int count;
  uint rightBit;
  uint leftBit;
  extended80 *dst;
  void *right;
  void *left;
  ScalarKernelArgs *argsCopy;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  if (args->resultType != 3) {
    return errDomain;
  }
  iVar2 = LMULS(10,args->dstIndex);
  dst = (extended80 *)(iVar2 + (int)args->dst);
  iVar2 = args->leftType;
  if (iVar2 == 2) {
    left = (void *)(args->leftIndex * 4 + (int)args->leftData);
    if (args->rightType == 2) {
      right = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        _L2X(*(int *)left,&leftX);
        x_02._0_4_ = leftX._0_4_;
        x_02.mantissa._2_4_ = leftX.mantissa._2_4_;
        x_02.mantissa._6_2_ = leftX.mantissa._6_2_;
        XpwrI(x_02,*(int *)right,dst);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        left = (void *)(args->leftStep * 4 + (int)left);
        right = (void *)(args->rightStep * 4 + (int)right);
      }
    }
    else {
      if (args->rightType != 3) {
        return errDomain;
      }
      iVar2 = LMULS(10,args->rightIndex);
      right = (void *)(iVar2 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        _L2X(*(int *)left,&leftX);
        x._0_4_ = leftX._0_4_;
        x.mantissa._2_2_ = (short)((uint)leftX.mantissa._2_4_ >> 0x10);
        x.mantissa._4_2_ = (short)leftX.mantissa._2_4_;
        x.mantissa._6_2_ = leftX.mantissa._6_2_;
        y._0_4_ = *(undefined4 *)right;
        y.mantissa._2_2_ = (short)((uint)*(undefined4 *)((int)right + 4) >> 0x10);
        y.mantissa._4_2_ = (short)*(undefined4 *)((int)right + 4);
        y.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
        XpwrY(x,y,dst);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        left = (void *)(args->leftStep * 4 + (int)left);
        iVar2 = LMULS(10,args->rightStep);
        right = (void *)(iVar2 + (int)right);
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    left = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      right = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        XpwrI(*(extended80 *)left,*(int *)right,dst);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        iVar2 = LMULS(10,args->leftStep);
        left = (void *)(iVar2 + (int)left);
        right = (void *)(args->rightStep * 4 + (int)right);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      right = (void *)(iVar2 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        x_00._0_4_ = *(undefined4 *)left;
        x_00.mantissa._2_2_ = (short)((uint)*(undefined4 *)((int)left + 4) >> 0x10);
        x_00.mantissa._4_2_ = (short)*(undefined4 *)((int)left + 4);
        x_00.mantissa._6_2_ = *(undefined2 *)((int)left + 8);
        y_00._0_4_ = *(undefined4 *)right;
        y_00.mantissa._2_2_ = (short)((uint)*(undefined4 *)((int)right + 4) >> 0x10);
        y_00.mantissa._4_2_ = (short)*(undefined4 *)((int)right + 4);
        y_00.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
        XpwrY(x_00,y_00,dst);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        iVar2 = LMULS(10,args->leftStep);
        left = (void *)(iVar2 + (int)left);
        iVar2 = LMULS(10,args->rightStep);
        right = (void *)(iVar2 + (int)right);
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      pBVar1 = args->rightData;
      rightBit = args->rightIndex;
      while (count = count + -1, count != -1) {
        peVar3 = dst;
        iVar2 = GetBit(pBVar1,rightBit);
        XpwrI(*(extended80 *)left,iVar2,peVar3);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        iVar2 = LMULS(10,args->leftStep);
        left = (void *)(iVar2 + (int)left);
        rightBit = args->rightStep + rightBit;
      }
    }
  }
  else {
    if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
      return errDomain;
    }
    pBVar1 = args->leftData;
    leftBit = args->leftIndex;
    iVar2 = args->rightType;
    if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      right = (void *)(iVar2 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(pBVar1,leftBit);
        _L2X(iVar2,&leftX);
        x_01._0_4_ = leftX._0_4_;
        x_01.mantissa._2_2_ = (short)((uint)leftX.mantissa._2_4_ >> 0x10);
        x_01.mantissa._4_2_ = (short)leftX.mantissa._2_4_;
        x_01.mantissa._6_2_ = leftX.mantissa._6_2_;
        y_01._0_4_ = *(undefined4 *)right;
        y_01.mantissa._2_2_ = (short)((uint)*(undefined4 *)((int)right + 4) >> 0x10);
        y_01.mantissa._4_2_ = (short)*(undefined4 *)((int)right + 4);
        y_01.mantissa._6_2_ = *(undefined2 *)((int)right + 8);
        XpwrY(x_01,y_01,dst);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        leftBit = args->leftStep + leftBit;
        iVar2 = LMULS(10,args->rightStep);
        right = (void *)(iVar2 + (int)right);
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      bits = args->rightData;
      rightBit = args->rightIndex;
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(pBVar1,leftBit);
        _L2X(iVar2,&leftX);
        peVar3 = dst;
        iVar2 = GetBit(bits,rightBit);
        x_03._0_4_ = leftX._0_4_;
        x_03.mantissa._2_4_ = leftX.mantissa._2_4_;
        x_03.mantissa._6_2_ = leftX.mantissa._6_2_;
        XpwrI(x_03,iVar2,peVar3);
        iVar2 = LMULS(10,args->unknown0C);
        dst = (extended80 *)((int)&dst->sgn_and_exp + iVar2);
        leftBit = args->leftStep + leftBit;
        rightBit = args->rightStep + rightBit;
      }
    }
  }
  return errNone;
}


