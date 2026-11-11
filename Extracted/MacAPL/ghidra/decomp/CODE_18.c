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
   overflows), e.g. 5!20. Non-integral floats -> errDomain. */

APLError __consulair DyBinomialInt(ScalarKernelArgs *args)

{
  int *piVar1;
  BitMap *pBVar2;
  ScalarKernelArgs *pSVar3;
  ScalarKernelArgs *pSVar4;
  int iVar5;
  int iVar6;
  APLError AVar7;
  undefined1 *puVar8;
  extended80 *peVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  extended80 *peVar14;
  undefined1 *puVar15;
  extended80 *peVar16;
  undefined1 *puVar17;
  char cVar18;
  bool bVar19;
  char cVar20;
  DivResult DVar21;
  extended80 aeStack_60 [4];
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  uint local_24;
  uint local_20;
  int *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&aeStack_60[9].mantissa;
  savedA5 = &A5;
  local_10 = args;
  local_38 = _X2L(&gTasks[gCurTask].quadCT);
  pSVar3 = local_10;
  local_2c = local_10->count;
  if (local_10->resultType == 2) {
    local_1c = (int *)(local_10->dstIndex * 4 + (int)local_10->dst);
    iVar5 = local_10->leftType;
    if (iVar5 == 2) {
      local_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
      iVar5 = local_10->rightType;
      if (iVar5 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_30 = *(int *)local_14;
          local_34 = *(int *)local_18;
          iVar5 = IntFactorial(local_34 - local_30);
          iVar6 = IntFactorial(local_30);
          iVar6 = LMULS(iVar6,iVar5);
          iVar5 = IntFactorial(local_34);
          DVar21 = LDIVS(iVar6,iVar5);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,local_10->rightIndex);
        peVar16 = aeStack_60;
        local_18 = (BitMap *)(iVar5 + (int)pSVar3->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_30 = *(int *)local_14;
          *(undefined4 *)((int)peVar16 + -4) = 0x12019e;
          local_34 = _X2L((extended80 *)local_18);
          pBVar2 = local_18;
          *(undefined4 *)((int)peVar16 + -4) = 0x1201b8;
          _L2X(local_38 + local_34,aeStack_60);
          *(extended80 **)((int)peVar16 + -4) = aeStack_60;
          *(BitMap **)((int)peVar16 + -8) = pBVar2;
          *(undefined2 *)((int)peVar16 + -10) = 10;
          cVar18 = '\0';
          bVar19 = false;
          cVar20 = '\0';
          *(undefined4 *)((int)peVar16 + -0xe) = 0x1201c2;
          _Pack4();
          pBVar2 = local_18;
          puVar8 = (undefined1 *)((int)peVar16 + -10);
          if (bVar19 || cVar20 != cVar18) {
            *(undefined4 *)((int)peVar16 + -0xe) = 0x1201da;
            _L2X(local_34 - local_38,aeStack_60);
            *(extended80 **)((int)peVar16 + -0xe) = aeStack_60;
            *(BitMap **)((int)peVar16 + -0x12) = pBVar2;
            *(undefined2 *)((int)peVar16 + -0x14) = 10;
            bVar19 = false;
            *(undefined4 *)((int)peVar16 + -0x18) = 0x1201e4;
            _Pack4();
            puVar8 = (undefined1 *)((int)peVar16 + -0x14);
            peVar16 = (extended80 *)((int)peVar16 + -0x14);
            if (bVar19) goto LAB_001201e6;
            bVar19 = false;
          }
          else {
LAB_001201e6:
            bVar19 = true;
            peVar16 = (extended80 *)puVar8;
          }
          if (bVar19) {
            return errDomain;
          }
          *(undefined4 *)((int)peVar16 + -4) = 0x120206;
          iVar5 = IntFactorial(local_34 - local_30);
          *(int *)((int)peVar16 + -4) = iVar5;
          *(undefined4 *)((int)peVar16 + -8) = 0x120210;
          iVar6 = IntFactorial(local_30);
          iVar5 = *(int *)((int)peVar16 + -4);
          *(undefined4 *)((int)peVar16 + -4) = 0x120216;
          iVar5 = LMULS(iVar6,iVar5);
          *(int *)((int)peVar16 + -4) = iVar5;
          *(undefined4 *)((int)peVar16 + -8) = 0x120222;
          iVar6 = IntFactorial(local_34);
          iVar5 = *(int *)((int)peVar16 + -4);
          *(undefined4 *)((int)peVar16 + -4) = 0x12022a;
          DVar21 = LDIVS(iVar5,iVar6);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          iVar5 = local_10->rightStep;
          *(undefined4 *)((int)peVar16 + -4) = 0x12025c;
          iVar5 = LMULS(10,iVar5);
          local_18 = (BitMap *)((int)&local_18->baseAddr + iVar5);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_30 = *(int *)local_14;
          local_34 = GetBit(local_18,local_24);
          iVar5 = IntFactorial(local_34 - local_30);
          iVar6 = IntFactorial(local_30);
          iVar6 = LMULS(iVar6,iVar5);
          iVar5 = IntFactorial(local_34);
          DVar21 = LDIVS(iVar6,iVar5);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    else if (iVar5 == 3) {
      iVar5 = LMULS(10,local_10->leftIndex);
      pSVar4 = local_10;
      peVar9 = aeStack_60;
      peVar16 = aeStack_60;
      local_14 = (BitMap *)(iVar5 + (int)pSVar3->leftData);
      iVar5 = local_10->rightType;
      if (iVar5 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar9 + -4) = 0x120394;
          local_30 = _X2L((extended80 *)local_14);
          pBVar2 = local_14;
          *(undefined4 *)((int)peVar9 + -4) = 0x1203ae;
          _L2X(local_38 + local_30,aeStack_60);
          *(extended80 **)((int)peVar9 + -4) = aeStack_60;
          *(BitMap **)((int)peVar9 + -8) = pBVar2;
          *(undefined2 *)((int)peVar9 + -10) = 10;
          cVar18 = '\0';
          bVar19 = false;
          cVar20 = '\0';
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1203b8;
          _Pack4();
          pBVar2 = local_14;
          puVar10 = (undefined1 *)((int)peVar9 + -10);
          if (bVar19 || cVar20 != cVar18) {
            *(undefined4 *)((int)peVar9 + -0xe) = 0x1203d0;
            _L2X(local_30 - local_38,aeStack_60);
            *(extended80 **)((int)peVar9 + -0xe) = aeStack_60;
            *(BitMap **)((int)peVar9 + -0x12) = pBVar2;
            *(undefined2 *)((int)peVar9 + -0x14) = 10;
            bVar19 = false;
            *(undefined4 *)((int)peVar9 + -0x18) = 0x1203da;
            _Pack4();
            puVar10 = (undefined1 *)((int)peVar9 + -0x14);
            peVar9 = (extended80 *)((int)peVar9 + -0x14);
            if (bVar19) goto LAB_001203dc;
            bVar19 = false;
          }
          else {
LAB_001203dc:
            bVar19 = true;
            peVar9 = (extended80 *)puVar10;
          }
          if (bVar19) {
            return errDomain;
          }
          local_34 = *(int *)local_18;
          *(undefined4 *)((int)peVar9 + -4) = 0x120404;
          iVar5 = IntFactorial(local_34 - local_30);
          *(int *)((int)peVar9 + -4) = iVar5;
          *(undefined4 *)((int)peVar9 + -8) = 0x12040e;
          iVar6 = IntFactorial(local_30);
          iVar5 = *(int *)((int)peVar9 + -4);
          *(undefined4 *)((int)peVar9 + -4) = 0x120414;
          iVar5 = LMULS(iVar6,iVar5);
          *(int *)((int)peVar9 + -4) = iVar5;
          *(undefined4 *)((int)peVar9 + -8) = 0x120420;
          iVar6 = IntFactorial(local_34);
          iVar5 = *(int *)((int)peVar9 + -4);
          *(undefined4 *)((int)peVar9 + -4) = 0x120428;
          DVar21 = LDIVS(iVar5,iVar6);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar9 + -4) = 0x12044c;
          iVar5 = LMULS(10,iVar5);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar5);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,local_10->rightIndex);
        peVar14 = aeStack_60;
        local_18 = (BitMap *)(iVar5 + (int)pSVar4->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar14 + -4) = 0x12049a;
          local_30 = _X2L((extended80 *)local_14);
          pBVar2 = local_14;
          *(undefined4 *)((int)peVar14 + -4) = 0x1204b4;
          _L2X(local_38 + local_30,aeStack_60);
          *(extended80 **)((int)peVar14 + -4) = aeStack_60;
          *(BitMap **)((int)peVar14 + -8) = pBVar2;
          *(undefined2 *)((int)peVar14 + -10) = 10;
          cVar18 = '\0';
          bVar19 = false;
          cVar20 = '\0';
          *(undefined4 *)((int)peVar14 + -0xe) = 0x1204be;
          _Pack4();
          pBVar2 = local_14;
          puVar11 = (undefined1 *)((int)peVar14 + -10);
          if (bVar19 || cVar20 != cVar18) {
            *(undefined4 *)((int)peVar14 + -0xe) = 0x1204d6;
            _L2X(local_30 - local_38,aeStack_60);
            *(extended80 **)((int)peVar14 + -0xe) = aeStack_60;
            *(BitMap **)((int)peVar14 + -0x12) = pBVar2;
            *(undefined2 *)((int)peVar14 + -0x14) = 10;
            bVar19 = false;
            *(undefined4 *)((int)peVar14 + -0x18) = 0x1204e0;
            _Pack4();
            puVar11 = (undefined1 *)((int)peVar14 + -0x14);
            puVar13 = (undefined1 *)((int)peVar14 + -0x14);
            if (bVar19) goto LAB_001204e2;
            bVar19 = false;
          }
          else {
LAB_001204e2:
            bVar19 = true;
            puVar13 = puVar11;
          }
          if (bVar19) {
            return errDomain;
          }
          *(undefined4 *)(puVar13 + -4) = 0x1204fe;
          local_34 = _X2L((extended80 *)local_18);
          pBVar2 = local_18;
          *(undefined4 *)(puVar13 + -4) = 0x120518;
          _L2X(local_38 + local_34,aeStack_60);
          *(extended80 **)(puVar13 + -4) = aeStack_60;
          *(BitMap **)(puVar13 + -8) = pBVar2;
          *(undefined2 *)(puVar13 + -10) = 10;
          cVar18 = '\0';
          bVar19 = false;
          cVar20 = '\0';
          *(undefined4 *)(puVar13 + -0xe) = 0x120522;
          _Pack4();
          pBVar2 = local_18;
          puVar12 = puVar13 + -10;
          if (bVar19 || cVar20 != cVar18) {
            *(undefined4 *)(puVar13 + -0xe) = 0x12053a;
            _L2X(local_34 - local_38,aeStack_60);
            *(extended80 **)(puVar13 + -0xe) = aeStack_60;
            *(BitMap **)(puVar13 + -0x12) = pBVar2;
            *(undefined2 *)(puVar13 + -0x14) = 10;
            bVar19 = false;
            *(undefined4 *)(puVar13 + -0x18) = 0x120544;
            _Pack4();
            puVar12 = puVar13 + -0x14;
            puVar13 = puVar13 + -0x14;
            if (bVar19) goto LAB_00120546;
            bVar19 = false;
          }
          else {
LAB_00120546:
            bVar19 = true;
            puVar13 = puVar12;
          }
          if (bVar19) {
            return errDomain;
          }
          *(undefined4 *)(puVar13 + -4) = 0x120566;
          iVar5 = IntFactorial(local_34 - local_30);
          *(int *)(puVar13 + -4) = iVar5;
          *(undefined4 *)(puVar13 + -8) = 0x120570;
          iVar6 = IntFactorial(local_30);
          iVar5 = *(int *)(puVar13 + -4);
          *(undefined4 *)(puVar13 + -4) = 0x120576;
          iVar5 = LMULS(iVar6,iVar5);
          *(int *)(puVar13 + -4) = iVar5;
          *(undefined4 *)(puVar13 + -8) = 0x120582;
          iVar6 = IntFactorial(local_34);
          iVar5 = *(int *)(puVar13 + -4);
          *(undefined4 *)(puVar13 + -4) = 0x12058a;
          DVar21 = LDIVS(iVar5,iVar6);
          *local_1c = DVar21.quot;
          aeStack_60[0]._0_4_ = local_14->baseAddr;
          aeStack_60[0].mantissa._2_4_ = *(undefined4 *)((int)((int)local_14 + 2) + 2);
          aeStack_60[0].mantissa._6_2_ = (undefined2)*(uint64_t *)((int)local_14 + 2);
          *(BitMap **)(puVar13 + -4) = local_18;
          *(extended80 **)(puVar13 + -8) = aeStack_60;
          *(undefined2 *)(puVar13 + -10) = 0;
          *(undefined4 *)(puVar13 + -0xe) = 0x1205b4;
          _Pack4();
          piVar1 = local_1c;
          *(undefined4 *)(puVar13 + -0xe) = 0x1205c2;
          iVar5 = _X2L(aeStack_60);
          *piVar1 = iVar5;
          local_1c = local_1c + local_10->unknown0C;
          iVar5 = local_10->leftStep;
          *(undefined4 *)(puVar13 + -0xe) = 0x1205e0;
          iVar5 = LMULS(10,iVar5);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar5);
          iVar5 = local_10->rightStep;
          *(undefined4 *)(puVar13 + -0xe) = 0x1205f2;
          iVar5 = LMULS(10,iVar5);
          peVar14 = (extended80 *)(puVar13 + -10);
          local_18 = (BitMap *)((int)&local_18->baseAddr + iVar5);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar16 + -4) = 0x12062a;
          local_30 = _X2L((extended80 *)local_14);
          pBVar2 = local_14;
          *(undefined4 *)((int)peVar16 + -4) = 0x120644;
          _L2X(local_38 + local_30,aeStack_60);
          *(extended80 **)((int)peVar16 + -4) = aeStack_60;
          *(BitMap **)((int)peVar16 + -8) = pBVar2;
          *(undefined2 *)((int)peVar16 + -10) = 10;
          cVar18 = '\0';
          bVar19 = false;
          cVar20 = '\0';
          *(undefined4 *)((int)peVar16 + -0xe) = 0x12064e;
          _Pack4();
          pBVar2 = local_14;
          puVar15 = (undefined1 *)((int)peVar16 + -10);
          if (bVar19 || cVar20 != cVar18) {
            *(undefined4 *)((int)peVar16 + -0xe) = 0x120666;
            _L2X(local_30 - local_38,aeStack_60);
            *(extended80 **)((int)peVar16 + -0xe) = aeStack_60;
            *(BitMap **)((int)peVar16 + -0x12) = pBVar2;
            *(undefined2 *)((int)peVar16 + -0x14) = 10;
            bVar19 = false;
            *(undefined4 *)((int)peVar16 + -0x18) = 0x120670;
            _Pack4();
            puVar15 = (undefined1 *)((int)peVar16 + -0x14);
            peVar16 = (extended80 *)((int)peVar16 + -0x14);
            if (bVar19) goto LAB_00120672;
            bVar19 = false;
          }
          else {
LAB_00120672:
            bVar19 = true;
            peVar16 = (extended80 *)puVar15;
          }
          if (bVar19) {
            return errDomain;
          }
          *(undefined4 *)((int)peVar16 + -4) = 0x120692;
          local_34 = GetBit(local_18,local_24);
          *(undefined4 *)((int)peVar16 + -4) = 0x1206a2;
          iVar5 = IntFactorial(local_34 - local_30);
          *(int *)((int)peVar16 + -4) = iVar5;
          *(undefined4 *)((int)peVar16 + -8) = 0x1206ac;
          iVar6 = IntFactorial(local_30);
          iVar5 = *(int *)((int)peVar16 + -4);
          *(undefined4 *)((int)peVar16 + -4) = 0x1206b2;
          iVar5 = LMULS(iVar6,iVar5);
          *(int *)((int)peVar16 + -4) = iVar5;
          *(undefined4 *)((int)peVar16 + -8) = 0x1206be;
          iVar6 = IntFactorial(local_34);
          iVar5 = *(int *)((int)peVar16 + -4);
          *(undefined4 *)((int)peVar16 + -4) = 0x1206c6;
          DVar21 = LDIVS(iVar5,iVar6);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar16 + -4) = 0x1206ea;
          iVar5 = LMULS(10,iVar5);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar5);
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
      if (iVar5 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_30 = GetBit(local_14,local_20);
          local_34 = *(int *)local_18;
          iVar5 = IntFactorial(local_34 - local_30);
          iVar6 = IntFactorial(local_30);
          iVar6 = LMULS(iVar6,iVar5);
          iVar5 = IntFactorial(local_34);
          DVar21 = LDIVS(iVar6,iVar5);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          local_20 = local_10->leftStep + local_20;
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,local_10->rightIndex);
        peVar16 = aeStack_60;
        local_18 = (BitMap *)(iVar5 + (int)pSVar3->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar16 + -4) = 0x120832;
          local_30 = GetBit(local_14,local_20);
          *(undefined4 *)((int)peVar16 + -4) = 0x12083e;
          local_34 = _X2L((extended80 *)local_18);
          pBVar2 = local_18;
          *(undefined4 *)((int)peVar16 + -4) = 0x120858;
          _L2X(local_38 + local_34,aeStack_60);
          *(extended80 **)((int)peVar16 + -4) = aeStack_60;
          *(BitMap **)((int)peVar16 + -8) = pBVar2;
          *(undefined2 *)((int)peVar16 + -10) = 10;
          cVar18 = '\0';
          bVar19 = false;
          cVar20 = '\0';
          *(undefined4 *)((int)peVar16 + -0xe) = 0x120862;
          _Pack4();
          pBVar2 = local_18;
          puVar17 = (undefined1 *)((int)peVar16 + -10);
          if (bVar19 || cVar20 != cVar18) {
            *(undefined4 *)((int)peVar16 + -0xe) = 0x12087a;
            _L2X(local_34 - local_38,aeStack_60);
            *(extended80 **)((int)peVar16 + -0xe) = aeStack_60;
            *(BitMap **)((int)peVar16 + -0x12) = pBVar2;
            *(undefined2 *)((int)peVar16 + -0x14) = 10;
            bVar19 = false;
            *(undefined4 *)((int)peVar16 + -0x18) = 0x120884;
            _Pack4();
            puVar17 = (undefined1 *)((int)peVar16 + -0x14);
            peVar16 = (extended80 *)((int)peVar16 + -0x14);
            if (bVar19) goto LAB_00120886;
            bVar19 = false;
          }
          else {
LAB_00120886:
            bVar19 = true;
            peVar16 = (extended80 *)puVar17;
          }
          if (bVar19) {
            return errDomain;
          }
          *(undefined4 *)((int)peVar16 + -4) = 0x1208a6;
          iVar5 = IntFactorial(local_34 - local_30);
          *(int *)((int)peVar16 + -4) = iVar5;
          *(undefined4 *)((int)peVar16 + -8) = 0x1208b0;
          iVar6 = IntFactorial(local_30);
          iVar5 = *(int *)((int)peVar16 + -4);
          *(undefined4 *)((int)peVar16 + -4) = 0x1208b6;
          iVar5 = LMULS(iVar6,iVar5);
          *(int *)((int)peVar16 + -4) = iVar5;
          *(undefined4 *)((int)peVar16 + -8) = 0x1208c2;
          iVar6 = IntFactorial(local_34);
          iVar5 = *(int *)((int)peVar16 + -4);
          *(undefined4 *)((int)peVar16 + -4) = 0x1208ca;
          DVar21 = LDIVS(iVar5,iVar6);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          local_20 = local_10->leftStep + local_20;
          iVar5 = local_10->rightStep;
          *(undefined4 *)((int)peVar16 + -4) = 0x1208fa;
          iVar5 = LMULS(10,iVar5);
          local_18 = (BitMap *)((int)&local_18->baseAddr + iVar5);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_30 = GetBit(local_14,local_20);
          local_34 = GetBit(local_18,local_24);
          iVar5 = IntFactorial(local_34 - local_30);
          iVar6 = IntFactorial(local_30);
          iVar6 = LMULS(iVar6,iVar5);
          iVar5 = IntFactorial(local_34);
          DVar21 = LDIVS(iVar6,iVar5);
          *local_1c = DVar21.quot;
          local_1c = local_1c + local_10->unknown0C;
          local_20 = local_10->leftStep + local_20;
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    AVar7 = errNone;
  }
  else {
    AVar7 = errDomain;
  }
  return AVar7;
}


// ==== ReturnErrNone_120A26 @ 00120a26  size 6  callers: 

/* shared 'return errNone' tail (DyBinomialInt jumps here through a thunk) */

APLError __consulair ReturnErrNone_120A26(void)

{
  return errNone;
}


// ==== DyLogarithm @ 00120a2c  size 2550  callers: DyLogarithm

/* A⍟B = ln B / ln A [high; C1_math] */

APLError __consulair DyLogarithm(ScalarKernelArgs *args)

{
  ScalarKernelArgs *pSVar1;
  ScalarKernelArgs *pSVar2;
  APLError AVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  undefined1 auStack_68 [10];
  undefined4 uStack_5e;
  undefined4 uStack_5a;
  undefined2 uStack_56;
  extended80 local_40;
  extended80 local_36;
  int local_2c;
  uint local_24;
  uint local_20;
  undefined4 *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_68 + 100;
  savedA5 = &A5;
  local_2c = args->count;
  if (args->resultType == 3) {
    local_10 = args;
    iVar4 = LMULS(10,args->dstIndex);
    pSVar1 = local_10;
    puVar5 = auStack_68;
    puVar7 = auStack_68;
    puVar11 = auStack_68;
    puVar13 = auStack_68;
    local_1c = (undefined4 *)(iVar4 + (int)args->dst);
    iVar4 = local_10->leftType;
    if (iVar4 == 2) {
      local_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
      iVar4 = local_10->rightType;
      if (iVar4 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar4 = *(int *)local_14;
          *(undefined4 *)(puVar5 + -4) = 0x120acc;
          _L2X(iVar4,&local_40);
          iVar4 = *(int *)local_18;
          *(undefined4 *)(puVar5 + -4) = 0x120ada;
          _L2X(iVar4,&local_36);
          *(undefined1 **)(puVar5 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar5 + -0x3a) = 0x120afc;
          LnX(*(extended80 *)(puVar5 + -0x36),*(extended80 **)(puVar5 + -0x2c));
          *(undefined4 **)(puVar5 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar5 + -0x3a) = 0x120b22;
          LnX(*(extended80 *)(puVar5 + -0x36),*(extended80 **)(puVar5 + -0x2c));
          *(undefined1 **)(puVar5 + -4) = auStack_68;
          *(undefined4 **)(puVar5 + -8) = &uStack_5e;
          *(undefined2 *)(puVar5 + -10) = 6;
          *(undefined4 *)(puVar5 + -0xe) = 0x120b34;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar5 + -0xe) = 0x120b56;
          iVar4 = LMULS(10,iVar4);
          puVar5 = puVar5 + -10;
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,local_10->rightIndex);
        puVar6 = auStack_68;
        local_18 = (BitMap *)(iVar4 + (int)pSVar1->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar4 = *(int *)local_14;
          *(undefined4 *)(puVar6 + -4) = 0x120bb8;
          _L2X(iVar4,&local_40);
          local_36._0_4_ = local_18->baseAddr;
          local_36.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_36.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          *(undefined1 **)(puVar6 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar6 + -0x3a) = 0x120bee;
          LnX(*(extended80 *)(puVar6 + -0x36),*(extended80 **)(puVar6 + -0x2c));
          *(undefined4 **)(puVar6 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar6 + -0x3a) = 0x120c14;
          LnX(*(extended80 *)(puVar6 + -0x36),*(extended80 **)(puVar6 + -0x2c));
          *(undefined1 **)(puVar6 + -4) = auStack_68;
          *(undefined4 **)(puVar6 + -8) = &uStack_5e;
          *(undefined2 *)(puVar6 + -10) = 6;
          *(undefined4 *)(puVar6 + -0xe) = 0x120c26;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar6 + -0xe) = 0x120c48;
          iVar4 = LMULS(10,iVar4);
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          iVar4 = local_10->rightStep;
          *(undefined4 *)(puVar6 + -0xe) = 0x120c68;
          iVar4 = LMULS(10,iVar4);
          puVar6 = puVar6 + -10;
          local_18 = (BitMap *)(iVar4 + (int)local_18);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar4 = *(int *)local_14;
          *(undefined4 *)(puVar7 + -4) = 0x120ca6;
          _L2X(iVar4,&local_40);
          *(undefined4 *)(puVar7 + -4) = 0x120cb2;
          iVar4 = GetBit(local_18,local_24);
          *(undefined4 *)(puVar7 + -4) = 0x120cba;
          _L2X(iVar4,&local_36);
          *(undefined1 **)(puVar7 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar7 + -0x3a) = 0x120cdc;
          LnX(*(extended80 *)(puVar7 + -0x36),*(extended80 **)(puVar7 + -0x2c));
          *(undefined4 **)(puVar7 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar7 + -0x3a) = 0x120d02;
          LnX(*(extended80 *)(puVar7 + -0x36),*(extended80 **)(puVar7 + -0x2c));
          *(undefined1 **)(puVar7 + -4) = auStack_68;
          *(undefined4 **)(puVar7 + -8) = &uStack_5e;
          *(undefined2 *)(puVar7 + -10) = 6;
          *(undefined4 *)(puVar7 + -0xe) = 0x120d14;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar7 + -0xe) = 0x120d36;
          iVar4 = LMULS(10,iVar4);
          puVar7 = puVar7 + -10;
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->leftIndex);
      pSVar2 = local_10;
      puVar8 = auStack_68;
      puVar10 = auStack_68;
      local_14 = (BitMap *)(iVar4 + (int)pSVar1->leftData);
      iVar4 = local_10->rightType;
      if (iVar4 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_40._0_4_ = local_14->baseAddr;
          local_40.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_40.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          iVar4 = *(int *)local_18;
          *(undefined4 *)(puVar8 + -4) = 0x120dfe;
          _L2X(iVar4,&local_36);
          *(undefined1 **)(puVar8 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar8 + -0x3a) = 0x120e20;
          LnX(*(extended80 *)(puVar8 + -0x36),*(extended80 **)(puVar8 + -0x2c));
          *(undefined4 **)(puVar8 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar8 + -0x3a) = 0x120e46;
          LnX(*(extended80 *)(puVar8 + -0x36),*(extended80 **)(puVar8 + -0x2c));
          *(undefined1 **)(puVar8 + -4) = auStack_68;
          *(undefined4 **)(puVar8 + -8) = &uStack_5e;
          *(undefined2 *)(puVar8 + -10) = 6;
          *(undefined4 *)(puVar8 + -0xe) = 0x120e58;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar8 + -0xe) = 0x120e7a;
          iVar4 = LMULS(10,iVar4);
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          iVar4 = local_10->leftStep;
          *(undefined4 *)(puVar8 + -0xe) = 0x120e8c;
          iVar4 = LMULS(10,iVar4);
          puVar8 = puVar8 + -10;
          local_14 = (BitMap *)(iVar4 + (int)local_14);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,local_10->rightIndex);
        puVar9 = auStack_68;
        local_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_40._0_4_ = local_14->baseAddr;
          local_40.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_40.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          local_36._0_4_ = local_18->baseAddr;
          local_36.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_36.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          *(undefined1 **)(puVar9 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar9 + -0x3a) = 0x120f1c;
          LnX(*(extended80 *)(puVar9 + -0x36),*(extended80 **)(puVar9 + -0x2c));
          *(undefined4 **)(puVar9 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar9 + -0x3a) = 0x120f42;
          LnX(*(extended80 *)(puVar9 + -0x36),*(extended80 **)(puVar9 + -0x2c));
          *(undefined1 **)(puVar9 + -4) = auStack_68;
          *(undefined4 **)(puVar9 + -8) = &uStack_5e;
          *(undefined2 *)(puVar9 + -10) = 6;
          *(undefined4 *)(puVar9 + -0xe) = 0x120f54;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar9 + -0xe) = 0x120f76;
          iVar4 = LMULS(10,iVar4);
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          iVar4 = local_10->leftStep;
          *(undefined4 *)(puVar9 + -0xe) = 0x120f88;
          iVar4 = LMULS(10,iVar4);
          local_14 = (BitMap *)(iVar4 + (int)local_14);
          iVar4 = local_10->rightStep;
          *(undefined4 *)(puVar9 + -0xe) = 0x120f9a;
          iVar4 = LMULS(10,iVar4);
          puVar9 = puVar9 + -10;
          local_18 = (BitMap *)(iVar4 + (int)local_18);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          local_40._0_4_ = local_14->baseAddr;
          local_40.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
          local_40.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
          *(undefined4 *)(puVar10 + -4) = 0x120fea;
          iVar4 = GetBit(local_18,local_24);
          *(undefined4 *)(puVar10 + -4) = 0x120ff2;
          _L2X(iVar4,&local_36);
          *(undefined1 **)(puVar10 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar10 + -0x3a) = 0x121014;
          LnX(*(extended80 *)(puVar10 + -0x36),*(extended80 **)(puVar10 + -0x2c));
          *(undefined4 **)(puVar10 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar10 + -0x3a) = 0x12103a;
          LnX(*(extended80 *)(puVar10 + -0x36),*(extended80 **)(puVar10 + -0x2c));
          *(undefined1 **)(puVar10 + -4) = auStack_68;
          *(undefined4 **)(puVar10 + -8) = &uStack_5e;
          *(undefined2 *)(puVar10 + -10) = 6;
          *(undefined4 *)(puVar10 + -0xe) = 0x12104c;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar10 + -0xe) = 0x12106e;
          iVar4 = LMULS(10,iVar4);
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          iVar4 = local_10->leftStep;
          *(undefined4 *)(puVar10 + -0xe) = 0x121080;
          iVar4 = LMULS(10,iVar4);
          puVar10 = puVar10 + -10;
          local_14 = (BitMap *)(iVar4 + (int)local_14);
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      local_14 = local_10->leftData;
      local_20 = local_10->leftIndex;
      iVar4 = local_10->rightType;
      if (iVar4 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)(puVar11 + -4) = 0x12111c;
          iVar4 = GetBit(local_14,local_20);
          *(undefined4 *)(puVar11 + -4) = 0x121124;
          _L2X(iVar4,&local_40);
          iVar4 = *(int *)local_18;
          *(undefined4 *)(puVar11 + -4) = 0x121132;
          _L2X(iVar4,&local_36);
          *(undefined1 **)(puVar11 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar11 + -0x3a) = 0x121154;
          LnX(*(extended80 *)(puVar11 + -0x36),*(extended80 **)(puVar11 + -0x2c));
          *(undefined4 **)(puVar11 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar11 + -0x3a) = 0x12117a;
          LnX(*(extended80 *)(puVar11 + -0x36),*(extended80 **)(puVar11 + -0x2c));
          *(undefined1 **)(puVar11 + -4) = auStack_68;
          *(undefined4 **)(puVar11 + -8) = &uStack_5e;
          *(undefined2 *)(puVar11 + -10) = 6;
          *(undefined4 *)(puVar11 + -0xe) = 0x12118c;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar11 + -0xe) = 0x1211ae;
          iVar4 = LMULS(10,iVar4);
          puVar11 = puVar11 + -10;
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          local_20 = local_10->leftStep + local_20;
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar4 == 3) {
        iVar4 = LMULS(10,local_10->rightIndex);
        puVar12 = auStack_68;
        local_18 = (BitMap *)(iVar4 + (int)pSVar1->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)(puVar12 + -4) = 0x12120c;
          iVar4 = GetBit(local_14,local_20);
          *(undefined4 *)(puVar12 + -4) = 0x121214;
          _L2X(iVar4,&local_40);
          local_36._0_4_ = local_18->baseAddr;
          local_36.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_36.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          *(undefined1 **)(puVar12 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar12 + -0x3a) = 0x12124a;
          LnX(*(extended80 *)(puVar12 + -0x36),*(extended80 **)(puVar12 + -0x2c));
          *(undefined4 **)(puVar12 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar12 + -0x3a) = 0x121270;
          LnX(*(extended80 *)(puVar12 + -0x36),*(extended80 **)(puVar12 + -0x2c));
          *(undefined1 **)(puVar12 + -4) = auStack_68;
          *(undefined4 **)(puVar12 + -8) = &uStack_5e;
          *(undefined2 *)(puVar12 + -10) = 6;
          *(undefined4 *)(puVar12 + -0xe) = 0x121282;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar12 + -0xe) = 0x1212a4;
          iVar4 = LMULS(10,iVar4);
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          local_20 = local_10->leftStep + local_20;
          iVar4 = local_10->rightStep;
          *(undefined4 *)(puVar12 + -0xe) = 0x1212c2;
          iVar4 = LMULS(10,iVar4);
          puVar12 = puVar12 + -10;
          local_18 = (BitMap *)(iVar4 + (int)local_18);
        }
      }
      else {
        if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)(puVar13 + -4) = 0x1212fe;
          iVar4 = GetBit(local_14,local_20);
          *(undefined4 *)(puVar13 + -4) = 0x121306;
          _L2X(iVar4,&local_40);
          *(undefined4 *)(puVar13 + -4) = 0x121312;
          iVar4 = GetBit(local_18,local_24);
          *(undefined4 *)(puVar13 + -4) = 0x12131a;
          _L2X(iVar4,&local_36);
          *(undefined1 **)(puVar13 + -0x2c) = auStack_68;
          *(undefined4 *)(puVar13 + -0x3a) = 0x12133c;
          LnX(*(extended80 *)(puVar13 + -0x36),*(extended80 **)(puVar13 + -0x2c));
          *(undefined4 **)(puVar13 + -0x2c) = &uStack_5e;
          *(undefined4 *)(puVar13 + -0x3a) = 0x121362;
          LnX(*(extended80 *)(puVar13 + -0x36),*(extended80 **)(puVar13 + -0x2c));
          *(undefined1 **)(puVar13 + -4) = auStack_68;
          *(undefined4 **)(puVar13 + -8) = &uStack_5e;
          *(undefined2 *)(puVar13 + -10) = 6;
          *(undefined4 *)(puVar13 + -0xe) = 0x121374;
          _Pack4();
          *local_1c = uStack_5e;
          local_1c[1] = uStack_5a;
          *(undefined2 *)(local_1c + 2) = uStack_56;
          iVar4 = local_10->unknown0C;
          *(undefined4 *)(puVar13 + -0xe) = 0x121396;
          iVar4 = LMULS(10,iVar4);
          puVar13 = puVar13 + -10;
          local_1c = (undefined4 *)(iVar4 + (int)local_1c);
          local_20 = local_10->leftStep + local_20;
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    AVar3 = errNone;
  }
  else {
    AVar3 = errDomain;
  }
  return AVar3;
}


// ==== DyMaximum @ 00121436  size 2068  callers: DyMaximum

/* A⌈B [high; C1_math] */

APLError __consulair DyMaximum(ScalarKernelArgs *args)

{
  ScalarKernelArgs *pSVar1;
  ScalarKernelArgs *pSVar2;
  int iVar3;
  int iVar4;
  BitMap *pBVar5;
  extended80 *peVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  char cVar11;
  char cVar12;
  bool bVar13;
  extended80 aeStack_62 [5];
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
  
  frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
  savedA5 = &A5;
  local_2c = args->count;
  iVar3 = args->resultType;
  local_10 = args;
  if (iVar3 == 2) {
    local_1c = (BitMap *)(args->dstIndex * 4 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          if (*(int *)local_18 < *(int *)local_14) {
            iVar3 = *(int *)local_14;
          }
          else {
            iVar3 = *(int *)local_18;
          }
          *(int *)local_1c = iVar3;
          local_1c = (BitMap *)((int)local_1c + args->unknown0C * 4);
          local_14 = (BitMap *)((int)local_14 + args->leftStep * 4);
          local_18 = (BitMap *)((int)local_18 + args->rightStep * 4);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        local_18 = args->rightData;
        local_24 = args->rightIndex;
        frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar3 = GetBit(local_18,local_24);
          if (iVar3 < *(int *)local_14) {
            iVar3 = *(int *)local_14;
          }
          else {
            iVar3 = GetBit(local_18,local_24);
          }
          *(int *)local_1c = iVar3;
          local_1c = (BitMap *)((int)local_1c + local_10->unknown0C * 4);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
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
      if (args->rightType != 2) {
        return errDomain;
      }
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = GetBit(local_14,local_20);
        if (*(int *)local_18 < iVar3) {
          iVar3 = GetBit(local_14,local_20);
        }
        else {
          iVar3 = *(int *)local_18;
        }
        *(int *)local_1c = iVar3;
        local_1c = (BitMap *)((int)local_1c + local_10->unknown0C * 4);
        local_20 = local_10->leftStep + local_20;
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
  }
  else if (iVar3 == 3) {
    iVar3 = LMULS(10,args->dstIndex);
    pSVar1 = local_10;
    local_1c = (BitMap *)(iVar3 + (int)args->dst);
    iVar3 = local_10->leftType;
    if (iVar3 == 2) {
      local_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
      if (local_10->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar6 = aeStack_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar1->rightData);
      while (pBVar5 = local_18, local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = *(int *)local_14;
        *(undefined4 *)((int)peVar6 + -4) = 0x121732;
        _L2X(iVar3,aeStack_62);
        *(extended80 **)((int)peVar6 + -4) = aeStack_62;
        *(BitMap **)((int)peVar6 + -8) = pBVar5;
        *(undefined2 *)((int)peVar6 + -10) = 10;
        bVar13 = false;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x12173c;
        _Pack4();
        if (bVar13) {
          iVar3 = *(int *)local_14;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x12174c;
          _L2X(iVar3,aeStack_62);
          pBVar5 = (BitMap *)aeStack_62;
        }
        else {
          pBVar5 = local_18;
        }
        local_1c->baseAddr = pBVar5->baseAddr;
        *(undefined4 *)((int)local_1c + 4) =
             *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
        *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
        iVar3 = local_10->unknown0C;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x121772;
        iVar3 = LMULS(10,iVar3);
        local_1c = (BitMap *)(iVar3 + (int)local_1c);
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x121792;
        iVar3 = LMULS(10,iVar3);
        peVar6 = (extended80 *)((int)peVar6 + -10);
        local_18 = (BitMap *)((int)&local_18->baseAddr + iVar3);
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,local_10->leftIndex);
      pSVar2 = local_10;
      peVar7 = aeStack_62;
      peVar9 = aeStack_62;
      local_14 = (BitMap *)(iVar3 + (int)pSVar1->leftData);
      iVar3 = local_10->rightType;
      if (iVar3 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (pBVar5 = local_14, local_2c = local_2c + -1, local_2c != -1) {
          iVar3 = *(int *)local_18;
          *(undefined4 *)((int)peVar7 + -4) = 0x12181c;
          _L2X(iVar3,aeStack_62);
          *(extended80 **)((int)peVar7 + -4) = aeStack_62;
          *(BitMap **)((int)peVar7 + -8) = pBVar5;
          *(undefined2 *)((int)peVar7 + -10) = 10;
          cVar11 = '\0';
          bVar13 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)peVar7 + -0xe) = 0x121826;
          _Pack4();
          if (bVar13 || cVar12 != cVar11) {
            iVar3 = *(int *)local_18;
            pBVar5 = (BitMap *)aeStack_62;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x12183e;
            _L2X(iVar3,(extended80 *)pBVar5);
          }
          else {
            pBVar5 = local_14;
          }
          local_1c->baseAddr = pBVar5->baseAddr;
          *(undefined4 *)((int)local_1c + 4) =
               *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
          *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
          iVar3 = local_10->unknown0C;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x121860;
          iVar3 = LMULS(10,iVar3);
          local_1c = (BitMap *)(iVar3 + (int)local_1c);
          iVar3 = local_10->leftStep;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x121872;
          iVar3 = LMULS(10,iVar3);
          peVar7 = (extended80 *)((int)peVar7 + -10);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar3);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,local_10->rightIndex);
        peVar8 = aeStack_62;
        local_18 = (BitMap *)(iVar3 + (int)pSVar2->rightData);
        while (local_2c != 0) {
          *(BitMap **)((int)peVar8 + -4) = local_18;
          *(BitMap **)((int)peVar8 + -8) = local_14;
          *(undefined2 *)((int)peVar8 + -10) = 10;
          cVar11 = '\0';
          bVar13 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1218ca;
          local_2c = local_2c + -1;
          _Pack4();
          if (bVar13 || cVar12 != cVar11) {
            pBVar5 = local_18;
          }
          else {
            pBVar5 = local_14;
          }
          local_1c->baseAddr = pBVar5->baseAddr;
          *(undefined4 *)((int)local_1c + 4) =
               *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
          *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
          iVar3 = local_10->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x1218fa;
          iVar3 = LMULS(10,iVar3);
          local_1c = (BitMap *)(iVar3 + (int)local_1c);
          iVar3 = local_10->leftStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x12190c;
          iVar3 = LMULS(10,iVar3);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar3);
          iVar3 = local_10->rightStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x12191e;
          iVar3 = LMULS(10,iVar3);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          local_18 = (BitMap *)((int)&local_18->baseAddr + iVar3);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar9 + -4) = 0x121958;
          iVar3 = GetBit(local_18,local_24);
          pBVar5 = local_14;
          *(undefined4 *)((int)peVar9 + -4) = 0x121966;
          _L2X(iVar3,aeStack_62);
          *(extended80 **)((int)peVar9 + -4) = aeStack_62;
          *(BitMap **)((int)peVar9 + -8) = pBVar5;
          *(undefined2 *)((int)peVar9 + -10) = 10;
          cVar11 = '\0';
          bVar13 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)peVar9 + -0xe) = 0x121970;
          _Pack4();
          if (bVar13 || cVar12 != cVar11) {
            *(undefined4 *)((int)peVar9 + -0xe) = 0x121986;
            iVar3 = GetBit(local_18,local_24);
            pBVar5 = (BitMap *)aeStack_62;
            *(undefined4 *)((int)peVar9 + -0xe) = 0x12198e;
            _L2X(iVar3,(extended80 *)pBVar5);
          }
          else {
            pBVar5 = local_14;
          }
          local_1c->baseAddr = pBVar5->baseAddr;
          *(undefined4 *)((int)local_1c + 4) =
               *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
          *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
          iVar3 = local_10->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1219b0;
          iVar3 = LMULS(10,iVar3);
          local_1c = (BitMap *)(iVar3 + (int)local_1c);
          iVar3 = local_10->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1219c2;
          iVar3 = LMULS(10,iVar3);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar3);
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_14 = local_10->leftData;
      local_20 = local_10->leftIndex;
      if (local_10->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar10 = aeStack_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar1->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar10 + -4) = 0x121a62;
        iVar3 = GetBit(local_14,local_20);
        pBVar5 = local_18;
        *(undefined4 *)((int)peVar10 + -4) = 0x121a70;
        _L2X(iVar3,aeStack_62);
        *(extended80 **)((int)peVar10 + -4) = aeStack_62;
        *(BitMap **)((int)peVar10 + -8) = pBVar5;
        *(undefined2 *)((int)peVar10 + -10) = 10;
        bVar13 = false;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x121a7a;
        _Pack4();
        if (bVar13) {
          *(undefined4 *)((int)peVar10 + -0xe) = 0x121a88;
          iVar3 = GetBit(local_14,local_20);
          *(undefined4 *)((int)peVar10 + -0xe) = 0x121a90;
          _L2X(iVar3,aeStack_62);
          pBVar5 = (BitMap *)aeStack_62;
        }
        else {
          pBVar5 = local_18;
        }
        local_1c->baseAddr = pBVar5->baseAddr;
        *(undefined4 *)((int)local_1c + 4) =
             *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
        *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
        iVar3 = local_10->unknown0C;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x121ab6;
        iVar3 = LMULS(10,iVar3);
        local_1c = (BitMap *)(iVar3 + (int)local_1c);
        local_20 = local_10->leftStep + local_20;
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x121ad4;
        iVar3 = LMULS(10,iVar3);
        peVar10 = (extended80 *)((int)peVar10 + -10);
        local_18 = (BitMap *)((int)&local_18->baseAddr + iVar3);
      }
    }
  }
  else {
    if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
      return errDomain;
    }
    local_1c = args->dst;
    local_28 = args->dstIndex;
    if ((args->leftType != 0xd) && (args->leftType != 0xe)) {
      return errDomain;
    }
    local_14 = args->leftData;
    local_20 = args->leftIndex;
    if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
      return errDomain;
    }
    local_18 = args->rightData;
    local_24 = args->rightIndex;
    frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
    while (local_2c = local_2c + -1, local_2c != -1) {
      iVar3 = GetBit(local_18,local_24);
      iVar4 = GetBit(local_14,local_20);
      if (iVar3 < iVar4) {
        iVar3 = GetBit(local_14,local_20);
      }
      else {
        iVar3 = GetBit(local_18,local_24);
      }
      SetBit(local_1c,local_28,iVar3);
      local_28 = local_10->unknown0C + local_28;
      local_20 = local_10->leftStep + local_20;
      local_24 = local_10->rightStep + local_24;
    }
  }
  return errNone;
}


// ==== DyMinimum @ 00121c72  size 2068  callers: DyMinimum

/* A⌊B [high; C1_math] */

APLError __consulair DyMinimum(ScalarKernelArgs *args)

{
  ScalarKernelArgs *pSVar1;
  ScalarKernelArgs *pSVar2;
  int iVar3;
  int iVar4;
  BitMap *pBVar5;
  extended80 *peVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  char cVar11;
  bool bVar12;
  char cVar13;
  extended80 aeStack_62 [5];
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
  
  frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
  savedA5 = &A5;
  local_2c = args->count;
  iVar3 = args->resultType;
  local_10 = args;
  if (iVar3 == 2) {
    local_1c = (BitMap *)(args->dstIndex * 4 + (int)args->dst);
    iVar3 = args->leftType;
    if (iVar3 == 2) {
      local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
      iVar3 = args->rightType;
      if (iVar3 == 2) {
        local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
        while (local_2c = local_2c + -1, local_2c != -1) {
          if (*(int *)local_14 < *(int *)local_18) {
            iVar3 = *(int *)local_14;
          }
          else {
            iVar3 = *(int *)local_18;
          }
          *(int *)local_1c = iVar3;
          local_1c = (BitMap *)((int)local_1c + args->unknown0C * 4);
          local_14 = (BitMap *)((int)local_14 + args->leftStep * 4);
          local_18 = (BitMap *)((int)local_18 + args->rightStep * 4);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        local_18 = args->rightData;
        local_24 = args->rightIndex;
        frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
        while (local_2c = local_2c + -1, local_2c != -1) {
          iVar3 = GetBit(local_18,local_24);
          if (*(int *)local_14 < iVar3) {
            iVar3 = *(int *)local_14;
          }
          else {
            iVar3 = GetBit(local_18,local_24);
          }
          *(int *)local_1c = iVar3;
          local_1c = (BitMap *)((int)local_1c + local_10->unknown0C * 4);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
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
      if (args->rightType != 2) {
        return errDomain;
      }
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = GetBit(local_14,local_20);
        if (iVar3 < *(int *)local_18) {
          iVar3 = GetBit(local_14,local_20);
        }
        else {
          iVar3 = *(int *)local_18;
        }
        *(int *)local_1c = iVar3;
        local_1c = (BitMap *)((int)local_1c + local_10->unknown0C * 4);
        local_20 = local_10->leftStep + local_20;
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
  }
  else if (iVar3 == 3) {
    iVar3 = LMULS(10,args->dstIndex);
    pSVar1 = local_10;
    local_1c = (BitMap *)(iVar3 + (int)args->dst);
    iVar3 = local_10->leftType;
    if (iVar3 == 2) {
      local_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
      if (local_10->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar6 = aeStack_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar1->rightData);
      while (pBVar5 = local_18, local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = *(int *)local_14;
        *(undefined4 *)((int)peVar6 + -4) = 0x121f6e;
        _L2X(iVar3,aeStack_62);
        *(extended80 **)((int)peVar6 + -4) = aeStack_62;
        *(BitMap **)((int)peVar6 + -8) = pBVar5;
        *(undefined2 *)((int)peVar6 + -10) = 10;
        cVar11 = '\0';
        bVar12 = false;
        cVar13 = '\0';
        *(undefined4 *)((int)peVar6 + -0xe) = 0x121f78;
        _Pack4();
        if (bVar12 || cVar13 != cVar11) {
          pBVar5 = local_18;
        }
        else {
          iVar3 = *(int *)local_14;
          *(undefined4 *)((int)peVar6 + -0xe) = 0x121f88;
          _L2X(iVar3,aeStack_62);
          pBVar5 = (BitMap *)aeStack_62;
        }
        local_1c->baseAddr = pBVar5->baseAddr;
        *(undefined4 *)((int)local_1c + 4) =
             *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
        *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
        iVar3 = local_10->unknown0C;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x121fae;
        iVar3 = LMULS(10,iVar3);
        local_1c = (BitMap *)(iVar3 + (int)local_1c);
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x121fce;
        iVar3 = LMULS(10,iVar3);
        peVar6 = (extended80 *)((int)peVar6 + -10);
        local_18 = (BitMap *)((int)&local_18->baseAddr + iVar3);
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,local_10->leftIndex);
      pSVar2 = local_10;
      peVar7 = aeStack_62;
      peVar9 = aeStack_62;
      local_14 = (BitMap *)(iVar3 + (int)pSVar1->leftData);
      iVar3 = local_10->rightType;
      if (iVar3 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while (pBVar5 = local_14, local_2c = local_2c + -1, local_2c != -1) {
          iVar3 = *(int *)local_18;
          *(undefined4 *)((int)peVar7 + -4) = 0x122058;
          _L2X(iVar3,aeStack_62);
          *(extended80 **)((int)peVar7 + -4) = aeStack_62;
          *(BitMap **)((int)peVar7 + -8) = pBVar5;
          *(undefined2 *)((int)peVar7 + -10) = 10;
          bVar12 = false;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x122062;
          _Pack4();
          if (bVar12) {
            pBVar5 = local_14;
          }
          else {
            iVar3 = *(int *)local_18;
            pBVar5 = (BitMap *)aeStack_62;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x12207a;
            _L2X(iVar3,(extended80 *)pBVar5);
          }
          local_1c->baseAddr = pBVar5->baseAddr;
          *(undefined4 *)((int)local_1c + 4) =
               *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
          *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
          iVar3 = local_10->unknown0C;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x12209c;
          iVar3 = LMULS(10,iVar3);
          local_1c = (BitMap *)(iVar3 + (int)local_1c);
          iVar3 = local_10->leftStep;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1220ae;
          iVar3 = LMULS(10,iVar3);
          peVar7 = (extended80 *)((int)peVar7 + -10);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar3);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar3 == 3) {
        iVar3 = LMULS(10,local_10->rightIndex);
        peVar8 = aeStack_62;
        local_18 = (BitMap *)(iVar3 + (int)pSVar2->rightData);
        while (local_2c != 0) {
          *(BitMap **)((int)peVar8 + -4) = local_18;
          *(BitMap **)((int)peVar8 + -8) = local_14;
          *(undefined2 *)((int)peVar8 + -10) = 10;
          bVar12 = false;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x122106;
          local_2c = local_2c + -1;
          _Pack4();
          if (bVar12) {
            pBVar5 = local_14;
          }
          else {
            pBVar5 = local_18;
          }
          local_1c->baseAddr = pBVar5->baseAddr;
          *(undefined4 *)((int)local_1c + 4) =
               *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
          *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
          iVar3 = local_10->unknown0C;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x122136;
          iVar3 = LMULS(10,iVar3);
          local_1c = (BitMap *)(iVar3 + (int)local_1c);
          iVar3 = local_10->leftStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x122148;
          iVar3 = LMULS(10,iVar3);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar3);
          iVar3 = local_10->rightStep;
          *(undefined4 *)((int)peVar8 + -0xe) = 0x12215a;
          iVar3 = LMULS(10,iVar3);
          peVar8 = (extended80 *)((int)peVar8 + -10);
          local_18 = (BitMap *)((int)&local_18->baseAddr + iVar3);
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while (local_2c = local_2c + -1, local_2c != -1) {
          *(undefined4 *)((int)peVar9 + -4) = 0x122194;
          iVar3 = GetBit(local_18,local_24);
          pBVar5 = local_14;
          *(undefined4 *)((int)peVar9 + -4) = 0x1221a2;
          _L2X(iVar3,aeStack_62);
          *(extended80 **)((int)peVar9 + -4) = aeStack_62;
          *(BitMap **)((int)peVar9 + -8) = pBVar5;
          *(undefined2 *)((int)peVar9 + -10) = 10;
          bVar12 = false;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1221ac;
          _Pack4();
          if (bVar12) {
            pBVar5 = local_14;
          }
          else {
            *(undefined4 *)((int)peVar9 + -0xe) = 0x1221c2;
            iVar3 = GetBit(local_18,local_24);
            pBVar5 = (BitMap *)aeStack_62;
            *(undefined4 *)((int)peVar9 + -0xe) = 0x1221ca;
            _L2X(iVar3,(extended80 *)pBVar5);
          }
          local_1c->baseAddr = pBVar5->baseAddr;
          *(undefined4 *)((int)local_1c + 4) =
               *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
          *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
          iVar3 = local_10->unknown0C;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1221ec;
          iVar3 = LMULS(10,iVar3);
          local_1c = (BitMap *)(iVar3 + (int)local_1c);
          iVar3 = local_10->leftStep;
          *(undefined4 *)((int)peVar9 + -0xe) = 0x1221fe;
          iVar3 = LMULS(10,iVar3);
          peVar9 = (extended80 *)((int)peVar9 + -10);
          local_14 = (BitMap *)((int)&local_14->baseAddr + iVar3);
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_14 = local_10->leftData;
      local_20 = local_10->leftIndex;
      if (local_10->rightType != 3) {
        return errDomain;
      }
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar10 = aeStack_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar1->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar10 + -4) = 0x12229e;
        iVar3 = GetBit(local_14,local_20);
        pBVar5 = local_18;
        *(undefined4 *)((int)peVar10 + -4) = 0x1222ac;
        _L2X(iVar3,aeStack_62);
        *(extended80 **)((int)peVar10 + -4) = aeStack_62;
        *(BitMap **)((int)peVar10 + -8) = pBVar5;
        *(undefined2 *)((int)peVar10 + -10) = 10;
        cVar11 = '\0';
        bVar12 = false;
        cVar13 = '\0';
        *(undefined4 *)((int)peVar10 + -0xe) = 0x1222b6;
        _Pack4();
        if (bVar12 || cVar13 != cVar11) {
          pBVar5 = local_18;
        }
        else {
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1222c4;
          iVar3 = GetBit(local_14,local_20);
          *(undefined4 *)((int)peVar10 + -0xe) = 0x1222cc;
          _L2X(iVar3,aeStack_62);
          pBVar5 = (BitMap *)aeStack_62;
        }
        local_1c->baseAddr = pBVar5->baseAddr;
        *(undefined4 *)((int)local_1c + 4) =
             *(undefined4 *)((int)&((extended80 *)pBVar5)->mantissa + 2);
        *(short *)((int)local_1c + 8) = (short)((extended80 *)pBVar5)->mantissa;
        iVar3 = local_10->unknown0C;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x1222f2;
        iVar3 = LMULS(10,iVar3);
        local_1c = (BitMap *)(iVar3 + (int)local_1c);
        local_20 = local_10->leftStep + local_20;
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x122310;
        iVar3 = LMULS(10,iVar3);
        peVar10 = (extended80 *)((int)peVar10 + -10);
        local_18 = (BitMap *)((int)&local_18->baseAddr + iVar3);
      }
    }
  }
  else {
    if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
      return errDomain;
    }
    local_1c = args->dst;
    local_28 = args->dstIndex;
    if ((args->leftType != 0xd) && (args->leftType != 0xe)) {
      return errDomain;
    }
    local_14 = args->leftData;
    local_20 = args->leftIndex;
    if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
      return errDomain;
    }
    local_18 = args->rightData;
    local_24 = args->rightIndex;
    frameMarker = (undefined *)((int)&aeStack_62[9].mantissa + 2);
    while (local_2c = local_2c + -1, local_2c != -1) {
      iVar3 = GetBit(local_18,local_24);
      iVar4 = GetBit(local_14,local_20);
      if (iVar4 < iVar3) {
        iVar3 = GetBit(local_14,local_20);
      }
      else {
        iVar3 = GetBit(local_18,local_24);
      }
      SetBit(local_1c,local_28,iVar3);
      local_28 = local_10->unknown0C + local_28;
      local_20 = local_10->leftStep + local_20;
      local_24 = local_10->rightStep + local_24;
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
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  extended80 *peVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  extended80 *peVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  char cVar19;
  bool bVar20;
  char cVar21;
  bool bVar22;
  DivResult DVar23;
  extended80 local_62;
  extended80 aeStack_58 [3];
  extended80 local_3a;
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
  local_2c = args->count;
  iVar5 = args->resultType;
  local_10 = args;
  if (iVar5 == 2) {
    local_1c = (BitMap *)(args->dstIndex * 4 + (int)args->dst);
    iVar5 = args->leftType;
    if (iVar5 == 2) {
      local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
      iVar5 = args->rightType;
      if (iVar5 == 2) {
        local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
        frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
        while (local_2c = local_2c + -1, local_2c != -1) {
          if (*(int *)local_14 == 0) {
            local_30 = *(int *)local_18;
          }
          else {
            DVar23 = LDIVS(*(int *)local_14,*(int *)local_18);
            local_30 = DVar23.rem;
          }
          if (*(int *)local_14 < 1) {
            if ((local_30 < 1) && (*(int *)local_14 <= local_30)) {
              bVar22 = false;
            }
            else {
              bVar22 = true;
            }
            if (bVar22) {
              local_30 = *(int *)local_14 + local_30;
            }
          }
          else {
            if ((local_30 < 0) || (*(int *)local_14 < local_30)) {
              bVar22 = true;
            }
            else {
              bVar22 = false;
            }
            if (bVar22) {
              local_30 = *(int *)local_14 + local_30;
            }
          }
          *(int *)local_1c = local_30;
          local_1c = (BitMap *)((int)local_1c + local_10->unknown0C * 4);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = args->rightData;
        local_24 = args->rightIndex;
        frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
        while (local_2c = local_2c + -1, local_2c != -1) {
          if (*(int *)local_14 == 0) {
            local_30 = GetBit(local_18,local_24);
          }
          else {
            iVar5 = GetBit(local_18,local_24);
            DVar23 = LDIVS(*(int *)local_14,iVar5);
            local_30 = DVar23.rem;
          }
          if (*(int *)local_14 < 1) {
            if ((local_30 < 1) && (*(int *)local_14 <= local_30)) {
              bVar22 = false;
            }
            else {
              bVar22 = true;
            }
            if (bVar22) {
              local_30 = *(int *)local_14 + local_30;
            }
          }
          else {
            if ((local_30 < 0) || (*(int *)local_14 < local_30)) {
              bVar22 = true;
            }
            else {
              bVar22 = false;
            }
            if (bVar22) {
              local_30 = *(int *)local_14 + local_30;
            }
          }
          *(int *)local_1c = local_30;
          local_1c = (BitMap *)((int)local_1c + local_10->unknown0C * 4);
          local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
          local_24 = local_10->rightStep + local_24;
        }
      }
    }
    else {
      if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
        return errDomain;
      }
      local_14 = args->leftData;
      local_20 = args->leftIndex;
      if (args->rightType != 2) {
        return errDomain;
      }
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar5 = GetBit(local_14,local_20);
        if (iVar5 == 0) {
          local_30 = *(int *)local_18;
        }
        else {
          iVar5 = GetBit(local_14,local_20);
          DVar23 = LDIVS(iVar5,*(int *)local_18);
          local_30 = DVar23.rem;
        }
        iVar5 = GetBit(local_14,local_20);
        if (iVar5 < 1) {
          bVar22 = local_30 == 0;
          bVar20 = false;
          iVar5 = local_30;
          if (local_30 < 1) {
            iVar4 = GetBit(local_14,local_20);
            bVar20 = SBORROW4(iVar4,local_30);
            iVar5 = iVar4 - local_30;
            bVar22 = iVar4 == local_30;
          }
          if (!bVar22 && bVar20 == iVar5 < 0) {
            iVar5 = GetBit(local_14,local_20);
            local_30 = iVar5 + local_30;
          }
        }
        else {
          bVar22 = local_30 < 0;
          bVar20 = false;
          if (!bVar22) {
            iVar5 = GetBit(local_14,local_20);
            bVar20 = SBORROW4(iVar5,local_30);
            bVar22 = iVar5 - local_30 < 0;
          }
          if (bVar20 != bVar22) {
            iVar5 = GetBit(local_14,local_20);
            local_30 = iVar5 + local_30;
          }
        }
        *(int *)local_1c = local_30;
        local_1c = (BitMap *)((int)local_1c + local_10->unknown0C * 4);
        local_20 = local_10->leftStep + local_20;
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
  }
  else if (iVar5 == 3) {
    iVar5 = LMULS(10,args->dstIndex);
    pSVar2 = local_10;
    local_1c = (BitMap *)(iVar5 + (int)args->dst);
    iVar5 = local_10->leftType;
    if (iVar5 == 2) {
      local_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
      if (local_10->rightType != 3) {
        return errDomain;
      }
      iVar5 = LMULS(10,local_10->rightIndex);
      peVar7 = &local_62;
      local_18 = (BitMap *)(iVar5 + (int)pSVar2->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        if (*(int *)local_14 == 0) {
          local_3a._0_4_ = local_18->baseAddr;
          local_3a.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_3a.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        }
        else {
          local_62._0_4_ = local_18->baseAddr;
          local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          iVar5 = *(int *)local_14;
          *(undefined4 *)((int)peVar7 + -4) = 0x12294a;
          _L2X(iVar5,aeStack_58);
          *(extended80 **)((int)peVar7 + -4) = aeStack_58;
          *(extended80 **)((int)peVar7 + -8) = &local_62;
          *(undefined2 *)((int)peVar7 + -10) = 0xc;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x122956;
          _Pack4();
          peVar7 = (extended80 *)((int)peVar7 + -10);
          local_3a._0_4_ = local_62._0_4_;
          local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
          local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
        }
        iVar5 = *(int *)local_14;
        *(undefined4 *)((int)peVar7 + -4) = 0x122976;
        _L2X(iVar5,&local_62);
        *(extended80 **)((int)peVar7 + -4) = &local_62;
        *(extended80 **)((int)peVar7 + -8) = &kZeroX_1239A8;
        *(undefined2 *)((int)peVar7 + -10) = 10;
        bVar22 = false;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x122982;
        _Pack4();
        if (bVar22) {
          *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
          *(undefined2 *)((int)peVar7 + -0x14) = 10;
          bVar22 = false;
          *(undefined4 *)((int)peVar7 + -0x18) = 0x122994;
          _Pack4();
          puVar8 = (undefined1 *)((int)peVar7 + -0x14);
          if (bVar22) {
LAB_001229b2:
            bVar22 = true;
            peVar7 = (extended80 *)puVar8;
          }
          else {
            iVar5 = *(int *)local_14;
            *(undefined4 *)((int)peVar7 + -0x18) = 0x1229a4;
            _L2X(iVar5,&local_62);
            *(extended80 **)((int)peVar7 + -0x18) = &local_62;
            *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x1e) = 10;
            cVar19 = '\0';
            bVar22 = false;
            cVar21 = '\0';
            *(undefined4 *)((int)peVar7 + -0x22) = 0x1229b0;
            _Pack4();
            puVar8 = (undefined1 *)((int)peVar7 + -0x1e);
            peVar7 = (extended80 *)((int)peVar7 + -0x1e);
            if (!bVar22 && cVar21 == cVar19) goto LAB_001229b2;
            bVar22 = false;
          }
          if (bVar22) {
            local_62._0_4_ = local_3a._0_4_;
            local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
            local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
            iVar5 = *(int *)local_14;
            *(undefined4 *)((int)peVar7 + -4) = 0x1229e0;
            _L2X(iVar5,aeStack_58);
            *(extended80 **)((int)peVar7 + -4) = aeStack_58;
            *(extended80 **)((int)peVar7 + -8) = &local_62;
            *(undefined2 *)((int)peVar7 + -10) = 0;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x1229ea;
            _Pack4();
            peVar7 = (extended80 *)((int)peVar7 + -10);
            local_3a._0_4_ = local_62._0_4_;
            local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
            local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
          }
        }
        else {
          *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
          *(undefined2 *)((int)peVar7 + -0x14) = 10;
          cVar19 = '\0';
          bVar22 = false;
          cVar21 = '\0';
          *(undefined4 *)((int)peVar7 + -0x18) = 0x122a0e;
          _Pack4();
          puVar9 = (undefined1 *)((int)peVar7 + -0x14);
          if (bVar22 || cVar21 != cVar19) {
            iVar5 = *(int *)local_14;
            *(undefined4 *)((int)peVar7 + -0x18) = 0x122a1e;
            _L2X(iVar5,&local_62);
            *(extended80 **)((int)peVar7 + -0x18) = &local_62;
            *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x1e) = 10;
            bVar22 = false;
            *(undefined4 *)((int)peVar7 + -0x22) = 0x122a2a;
            _Pack4();
            puVar9 = (undefined1 *)((int)peVar7 + -0x1e);
            peVar7 = (extended80 *)((int)peVar7 + -0x1e);
            if (bVar22) goto LAB_00122a2c;
            bVar22 = false;
          }
          else {
LAB_00122a2c:
            bVar22 = true;
            peVar7 = (extended80 *)puVar9;
          }
          if (bVar22) {
            local_62._0_4_ = local_3a._0_4_;
            local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
            local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
            iVar5 = *(int *)local_14;
            *(undefined4 *)((int)peVar7 + -4) = 0x122a5a;
            _L2X(iVar5,aeStack_58);
            *(extended80 **)((int)peVar7 + -4) = aeStack_58;
            *(extended80 **)((int)peVar7 + -8) = &local_62;
            *(undefined2 *)((int)peVar7 + -10) = 0;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x122a64;
            _Pack4();
            peVar7 = (extended80 *)((int)peVar7 + -10);
            local_3a._0_4_ = local_62._0_4_;
            local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
            local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
          }
        }
        local_1c->baseAddr = local_3a._0_4_;
        *(undefined4 *)((int)local_1c + 4) = local_3a.mantissa._2_4_;
        *(undefined2 *)((int)local_1c + 8) = local_3a.mantissa._6_2_;
        iVar5 = local_10->unknown0C;
        *(undefined4 *)((int)peVar7 + -4) = 0x122a98;
        iVar5 = LMULS(10,iVar5);
        local_1c = (BitMap *)(iVar5 + (int)local_1c);
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar5 = local_10->rightStep;
        *(undefined4 *)((int)peVar7 + -4) = 0x122ab8;
        iVar5 = LMULS(10,iVar5);
        local_18 = (BitMap *)(iVar5 + (int)local_18);
      }
    }
    else if (iVar5 == 3) {
      iVar5 = LMULS(10,local_10->leftIndex);
      pSVar3 = local_10;
      peVar10 = &local_62;
      peVar7 = &local_62;
      local_14 = (BitMap *)(iVar5 + (int)pSVar2->leftData);
      iVar5 = local_10->rightType;
      if (iVar5 == 2) {
        local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
        while( true ) {
          local_2c = local_2c + -1;
          bVar22 = local_2c == -1;
          if (bVar22) break;
          *(undefined4 *)((int)peVar10 + -4) = 0x122b36;
          _X2B();
          pBVar1 = local_14;
          if (bVar22) {
            iVar5 = *(int *)local_18;
            *(undefined4 *)((int)peVar10 + -4) = 0x122b48;
            _L2X(iVar5,&local_3a);
          }
          else {
            iVar5 = *(int *)local_18;
            *(undefined4 *)((int)peVar10 + -4) = 0x122b5e;
            _L2X(iVar5,&local_62);
            *(BitMap **)((int)peVar10 + -4) = pBVar1;
            *(extended80 **)((int)peVar10 + -8) = &local_62;
            *(undefined2 *)((int)peVar10 + -10) = 0xc;
            *(undefined4 *)((int)peVar10 + -0xe) = 0x122b68;
            puVar6 = (undefined4 *)_Pack4();
            peVar10 = (extended80 *)((int)peVar10 + -10);
            local_3a._0_4_ = *puVar6;
            local_3a.mantissa._2_4_ = puVar6[1];
            local_3a.mantissa._6_2_ = *(undefined2 *)(puVar6 + 2);
          }
          *(extended80 **)((int)peVar10 + -4) = &kZeroX_1239A8;
          *(BitMap **)((int)peVar10 + -8) = local_14;
          *(undefined2 *)((int)peVar10 + -10) = 10;
          cVar19 = '\0';
          bVar22 = false;
          cVar21 = '\0';
          *(undefined4 *)((int)peVar10 + -0xe) = 0x122b88;
          _Pack4();
          if (bVar22 || cVar21 != cVar19) {
            *(extended80 **)((int)peVar10 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar10 + -0x12) = &local_3a;
            *(undefined2 *)((int)peVar10 + -0x14) = 10;
            cVar19 = '\0';
            bVar22 = false;
            cVar21 = '\0';
            *(undefined4 *)((int)peVar10 + -0x18) = 0x122c00;
            _Pack4();
            puVar12 = (undefined1 *)((int)peVar10 + -0x14);
            if (bVar22 || cVar21 != cVar19) {
              *(BitMap **)((int)peVar10 + -0x18) = local_14;
              *(extended80 **)((int)peVar10 + -0x1c) = &local_3a;
              *(undefined2 *)((int)peVar10 + -0x1e) = 10;
              bVar22 = false;
              *(undefined4 *)((int)peVar10 + -0x22) = 0x122c12;
              _Pack4();
              puVar12 = (undefined1 *)((int)peVar10 + -0x1e);
              peVar10 = (extended80 *)((int)peVar10 + -0x1e);
              if (bVar22) goto LAB_00122c14;
              bVar22 = false;
            }
            else {
LAB_00122c14:
              bVar22 = true;
              peVar10 = (extended80 *)puVar12;
            }
            if (bVar22) {
              local_62._0_4_ = local_3a._0_4_;
              local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
              local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
              *(BitMap **)((int)peVar10 + -4) = local_14;
              *(extended80 **)((int)peVar10 + -8) = &local_62;
              *(undefined2 *)((int)peVar10 + -10) = 0;
              *(undefined4 *)((int)peVar10 + -0xe) = 0x122c42;
              _Pack4();
              peVar10 = (extended80 *)((int)peVar10 + -10);
              local_3a._0_4_ = local_62._0_4_;
              local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
              local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
            }
          }
          else {
            *(extended80 **)((int)peVar10 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar10 + -0x12) = &local_3a;
            *(undefined2 *)((int)peVar10 + -0x14) = 10;
            bVar22 = false;
            *(undefined4 *)((int)peVar10 + -0x18) = 0x122b9a;
            _Pack4();
            puVar11 = (undefined1 *)((int)peVar10 + -0x14);
            if (bVar22) {
LAB_00122bae:
              bVar22 = true;
              peVar10 = (extended80 *)puVar11;
            }
            else {
              *(BitMap **)((int)peVar10 + -0x18) = local_14;
              *(extended80 **)((int)peVar10 + -0x1c) = &local_3a;
              *(undefined2 *)((int)peVar10 + -0x1e) = 10;
              cVar19 = '\0';
              bVar22 = false;
              cVar21 = '\0';
              *(undefined4 *)((int)peVar10 + -0x22) = 0x122bac;
              _Pack4();
              puVar11 = (undefined1 *)((int)peVar10 + -0x1e);
              peVar10 = (extended80 *)((int)peVar10 + -0x1e);
              if (!bVar22 && cVar21 == cVar19) goto LAB_00122bae;
              bVar22 = false;
            }
            if (bVar22) {
              local_62._0_4_ = local_3a._0_4_;
              local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
              local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
              *(BitMap **)((int)peVar10 + -4) = local_14;
              *(extended80 **)((int)peVar10 + -8) = &local_62;
              *(undefined2 *)((int)peVar10 + -10) = 0;
              *(undefined4 *)((int)peVar10 + -0xe) = 0x122bdc;
              _Pack4();
              peVar10 = (extended80 *)((int)peVar10 + -10);
              local_3a._0_4_ = local_62._0_4_;
              local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
              local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
            }
          }
          local_1c->baseAddr = local_3a._0_4_;
          *(undefined4 *)((int)local_1c + 4) = local_3a.mantissa._2_4_;
          *(undefined2 *)((int)local_1c + 8) = local_3a.mantissa._6_2_;
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar10 + -4) = 0x122c76;
          iVar5 = LMULS(10,iVar5);
          local_1c = (BitMap *)(iVar5 + (int)local_1c);
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar10 + -4) = 0x122c88;
          iVar5 = LMULS(10,iVar5);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
        }
      }
      else if (iVar5 == 3) {
        iVar5 = LMULS(10,local_10->rightIndex);
        peVar7 = &local_62;
        local_18 = (BitMap *)(iVar5 + (int)pSVar3->rightData);
        while( true ) {
          local_2c = local_2c + -1;
          bVar22 = local_2c == -1;
          if (bVar22) break;
          *(undefined4 *)((int)peVar7 + -4) = 0x122cd6;
          _X2B();
          if (bVar22) {
            local_3a._0_4_ = local_18->baseAddr;
            local_3a.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
            local_3a.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          }
          else {
            local_62._0_4_ = local_18->baseAddr;
            local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
            local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
            *(BitMap **)((int)peVar7 + -4) = local_14;
            *(extended80 **)((int)peVar7 + -8) = &local_62;
            *(undefined2 *)((int)peVar7 + -10) = 0xc;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x122d16;
            _Pack4();
            peVar7 = (extended80 *)((int)peVar7 + -10);
            local_3a._0_4_ = local_62._0_4_;
            local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
            local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
          }
          *(extended80 **)((int)peVar7 + -4) = &kZeroX_1239A8;
          *(BitMap **)((int)peVar7 + -8) = local_14;
          *(undefined2 *)((int)peVar7 + -10) = 10;
          cVar19 = '\0';
          bVar22 = false;
          cVar21 = '\0';
          *(undefined4 *)((int)peVar7 + -0xe) = 0x122d38;
          _Pack4();
          if (bVar22 || cVar21 != cVar19) {
            *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x14) = 10;
            cVar19 = '\0';
            bVar22 = false;
            cVar21 = '\0';
            *(undefined4 *)((int)peVar7 + -0x18) = 0x122db0;
            _Pack4();
            puVar14 = (undefined1 *)((int)peVar7 + -0x14);
            if (bVar22 || cVar21 != cVar19) {
              *(BitMap **)((int)peVar7 + -0x18) = local_14;
              *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
              *(undefined2 *)((int)peVar7 + -0x1e) = 10;
              bVar22 = false;
              *(undefined4 *)((int)peVar7 + -0x22) = 0x122dc2;
              _Pack4();
              puVar14 = (undefined1 *)((int)peVar7 + -0x1e);
              peVar7 = (extended80 *)((int)peVar7 + -0x1e);
              if (bVar22) goto LAB_00122dc4;
              bVar22 = false;
            }
            else {
LAB_00122dc4:
              bVar22 = true;
              peVar7 = (extended80 *)puVar14;
            }
            if (bVar22) {
              local_62._0_4_ = local_3a._0_4_;
              local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
              local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
              *(BitMap **)((int)peVar7 + -4) = local_14;
              *(extended80 **)((int)peVar7 + -8) = &local_62;
              *(undefined2 *)((int)peVar7 + -10) = 0;
              *(undefined4 *)((int)peVar7 + -0xe) = 0x122df2;
              _Pack4();
              peVar7 = (extended80 *)((int)peVar7 + -10);
              local_3a._0_4_ = local_62._0_4_;
              local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
              local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
            }
          }
          else {
            *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x14) = 10;
            bVar22 = false;
            *(undefined4 *)((int)peVar7 + -0x18) = 0x122d4a;
            _Pack4();
            puVar13 = (undefined1 *)((int)peVar7 + -0x14);
            if (bVar22) {
LAB_00122d5e:
              bVar22 = true;
              peVar7 = (extended80 *)puVar13;
            }
            else {
              *(BitMap **)((int)peVar7 + -0x18) = local_14;
              *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
              *(undefined2 *)((int)peVar7 + -0x1e) = 10;
              cVar19 = '\0';
              bVar22 = false;
              cVar21 = '\0';
              *(undefined4 *)((int)peVar7 + -0x22) = 0x122d5c;
              _Pack4();
              puVar13 = (undefined1 *)((int)peVar7 + -0x1e);
              peVar7 = (extended80 *)((int)peVar7 + -0x1e);
              if (!bVar22 && cVar21 == cVar19) goto LAB_00122d5e;
              bVar22 = false;
            }
            if (bVar22) {
              local_62._0_4_ = local_3a._0_4_;
              local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
              local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
              *(BitMap **)((int)peVar7 + -4) = local_14;
              *(extended80 **)((int)peVar7 + -8) = &local_62;
              *(undefined2 *)((int)peVar7 + -10) = 0;
              *(undefined4 *)((int)peVar7 + -0xe) = 0x122d8c;
              _Pack4();
              peVar7 = (extended80 *)((int)peVar7 + -10);
              local_3a._0_4_ = local_62._0_4_;
              local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
              local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
            }
          }
          local_1c->baseAddr = local_3a._0_4_;
          *(undefined4 *)((int)local_1c + 4) = local_3a.mantissa._2_4_;
          *(undefined2 *)((int)local_1c + 8) = local_3a.mantissa._6_2_;
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar7 + -4) = 0x122e26;
          iVar5 = LMULS(10,iVar5);
          local_1c = (BitMap *)(iVar5 + (int)local_1c);
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar7 + -4) = 0x122e38;
          iVar5 = LMULS(10,iVar5);
          local_14 = (BitMap *)(iVar5 + (int)local_14);
          iVar5 = local_10->rightStep;
          *(undefined4 *)((int)peVar7 + -4) = 0x122e4a;
          iVar5 = LMULS(10,iVar5);
          local_18 = (BitMap *)(iVar5 + (int)local_18);
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        local_18 = local_10->rightData;
        local_24 = local_10->rightIndex;
        while( true ) {
          local_2c = local_2c + -1;
          bVar22 = local_2c == -1;
          if (bVar22) break;
          *(undefined4 *)((int)peVar7 + -4) = 0x122e82;
          _X2B();
          if (bVar22) {
            *(undefined4 *)((int)peVar7 + -4) = 0x122e92;
            iVar5 = GetBit(local_18,local_24);
            *(undefined4 *)((int)peVar7 + -4) = 0x122e9a;
            _L2X(iVar5,&local_3a);
          }
          else {
            *(undefined4 *)((int)peVar7 + -4) = 0x122eaa;
            iVar5 = GetBit(local_18,local_24);
            pBVar1 = local_14;
            *(undefined4 *)((int)peVar7 + -4) = 0x122eb8;
            _L2X(iVar5,&local_62);
            *(BitMap **)((int)peVar7 + -4) = pBVar1;
            *(extended80 **)((int)peVar7 + -8) = &local_62;
            *(undefined2 *)((int)peVar7 + -10) = 0xc;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x122ec2;
            puVar6 = (undefined4 *)_Pack4();
            peVar7 = (extended80 *)((int)peVar7 + -10);
            local_3a._0_4_ = *puVar6;
            local_3a.mantissa._2_4_ = puVar6[1];
            local_3a.mantissa._6_2_ = *(undefined2 *)(puVar6 + 2);
          }
          *(extended80 **)((int)peVar7 + -4) = &kZeroX_1239A8;
          *(BitMap **)((int)peVar7 + -8) = local_14;
          *(undefined2 *)((int)peVar7 + -10) = 10;
          cVar19 = '\0';
          bVar22 = false;
          cVar21 = '\0';
          *(undefined4 *)((int)peVar7 + -0xe) = 0x122ee2;
          _Pack4();
          if (bVar22 || cVar21 != cVar19) {
            *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x14) = 10;
            cVar19 = '\0';
            bVar22 = false;
            cVar21 = '\0';
            *(undefined4 *)((int)peVar7 + -0x18) = 0x122f5a;
            _Pack4();
            puVar16 = (undefined1 *)((int)peVar7 + -0x14);
            if (bVar22 || cVar21 != cVar19) {
              *(BitMap **)((int)peVar7 + -0x18) = local_14;
              *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
              *(undefined2 *)((int)peVar7 + -0x1e) = 10;
              bVar22 = false;
              *(undefined4 *)((int)peVar7 + -0x22) = 0x122f6c;
              _Pack4();
              puVar16 = (undefined1 *)((int)peVar7 + -0x1e);
              peVar7 = (extended80 *)((int)peVar7 + -0x1e);
              if (bVar22) goto LAB_00122f6e;
              bVar22 = false;
            }
            else {
LAB_00122f6e:
              bVar22 = true;
              peVar7 = (extended80 *)puVar16;
            }
            if (bVar22) {
              local_62._0_4_ = local_3a._0_4_;
              local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
              local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
              *(BitMap **)((int)peVar7 + -4) = local_14;
              *(extended80 **)((int)peVar7 + -8) = &local_62;
              *(undefined2 *)((int)peVar7 + -10) = 0;
              *(undefined4 *)((int)peVar7 + -0xe) = 0x122f9c;
              _Pack4();
              peVar7 = (extended80 *)((int)peVar7 + -10);
              local_3a._0_4_ = local_62._0_4_;
              local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
              local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
            }
          }
          else {
            *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
            *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x14) = 10;
            bVar22 = false;
            *(undefined4 *)((int)peVar7 + -0x18) = 0x122ef4;
            _Pack4();
            puVar15 = (undefined1 *)((int)peVar7 + -0x14);
            if (bVar22) {
LAB_00122f08:
              bVar22 = true;
              peVar7 = (extended80 *)puVar15;
            }
            else {
              *(BitMap **)((int)peVar7 + -0x18) = local_14;
              *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
              *(undefined2 *)((int)peVar7 + -0x1e) = 10;
              cVar19 = '\0';
              bVar22 = false;
              cVar21 = '\0';
              *(undefined4 *)((int)peVar7 + -0x22) = 0x122f06;
              _Pack4();
              puVar15 = (undefined1 *)((int)peVar7 + -0x1e);
              peVar7 = (extended80 *)((int)peVar7 + -0x1e);
              if (!bVar22 && cVar21 == cVar19) goto LAB_00122f08;
              bVar22 = false;
            }
            if (bVar22) {
              local_62._0_4_ = local_3a._0_4_;
              local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
              local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
              *(BitMap **)((int)peVar7 + -4) = local_14;
              *(extended80 **)((int)peVar7 + -8) = &local_62;
              *(undefined2 *)((int)peVar7 + -10) = 0;
              *(undefined4 *)((int)peVar7 + -0xe) = 0x122f36;
              _Pack4();
              peVar7 = (extended80 *)((int)peVar7 + -10);
              local_3a._0_4_ = local_62._0_4_;
              local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
              local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
            }
          }
          local_1c->baseAddr = local_3a._0_4_;
          *(undefined4 *)((int)local_1c + 4) = local_3a.mantissa._2_4_;
          *(undefined2 *)((int)local_1c + 8) = local_3a.mantissa._6_2_;
          iVar5 = local_10->unknown0C;
          *(undefined4 *)((int)peVar7 + -4) = 0x122fd0;
          iVar5 = LMULS(10,iVar5);
          local_1c = (BitMap *)(iVar5 + (int)local_1c);
          iVar5 = local_10->leftStep;
          *(undefined4 *)((int)peVar7 + -4) = 0x122fe2;
          iVar5 = LMULS(10,iVar5);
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
      if (local_10->rightType != 3) {
        return errDomain;
      }
      iVar5 = LMULS(10,local_10->rightIndex);
      peVar7 = &local_62;
      local_18 = (BitMap *)(iVar5 + (int)pSVar2->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar7 + -4) = 0x123082;
        iVar5 = GetBit(local_14,local_20);
        if (iVar5 == 0) {
          local_3a._0_4_ = local_18->baseAddr;
          local_3a.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_3a.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        }
        else {
          *(undefined4 *)((int)peVar7 + -4) = 0x1230ac;
          iVar5 = GetBit(local_14,local_20);
          local_62._0_4_ = local_18->baseAddr;
          local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
          local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
          *(undefined4 *)((int)peVar7 + -4) = 0x1230c8;
          _L2X(iVar5,aeStack_58);
          *(extended80 **)((int)peVar7 + -4) = aeStack_58;
          *(extended80 **)((int)peVar7 + -8) = &local_62;
          *(undefined2 *)((int)peVar7 + -10) = 0xc;
          *(undefined4 *)((int)peVar7 + -0xe) = 0x1230d4;
          _Pack4();
          peVar7 = (extended80 *)((int)peVar7 + -10);
          local_3a._0_4_ = local_62._0_4_;
          local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
          local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
        }
        *(undefined4 *)((int)peVar7 + -4) = 0x1230f2;
        iVar5 = GetBit(local_14,local_20);
        *(undefined4 *)((int)peVar7 + -4) = 0x1230fa;
        _L2X(iVar5,&local_62);
        *(extended80 **)((int)peVar7 + -4) = &local_62;
        *(extended80 **)((int)peVar7 + -8) = &kZeroX_1239A8;
        *(undefined2 *)((int)peVar7 + -10) = 10;
        bVar22 = false;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x123106;
        _Pack4();
        if (bVar22) {
          *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
          *(undefined2 *)((int)peVar7 + -0x14) = 10;
          bVar22 = false;
          *(undefined4 *)((int)peVar7 + -0x18) = 0x123118;
          _Pack4();
          puVar17 = (undefined1 *)((int)peVar7 + -0x14);
          if (bVar22) {
LAB_0012313c:
            bVar22 = true;
            peVar7 = (extended80 *)puVar17;
          }
          else {
            *(undefined4 *)((int)peVar7 + -0x18) = 0x123126;
            iVar5 = GetBit(local_14,local_20);
            *(undefined4 *)((int)peVar7 + -0x18) = 0x12312e;
            _L2X(iVar5,&local_62);
            *(extended80 **)((int)peVar7 + -0x18) = &local_62;
            *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x1e) = 10;
            cVar19 = '\0';
            bVar22 = false;
            cVar21 = '\0';
            *(undefined4 *)((int)peVar7 + -0x22) = 0x12313a;
            _Pack4();
            puVar17 = (undefined1 *)((int)peVar7 + -0x1e);
            peVar7 = (extended80 *)((int)peVar7 + -0x1e);
            if (!bVar22 && cVar21 == cVar19) goto LAB_0012313c;
            bVar22 = false;
          }
          if (bVar22) {
            *(undefined4 *)((int)peVar7 + -4) = 0x123156;
            iVar5 = GetBit(local_14,local_20);
            local_62._0_4_ = local_3a._0_4_;
            local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
            local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
            *(undefined4 *)((int)peVar7 + -4) = 0x123170;
            _L2X(iVar5,aeStack_58);
            *(extended80 **)((int)peVar7 + -4) = aeStack_58;
            *(extended80 **)((int)peVar7 + -8) = &local_62;
            *(undefined2 *)((int)peVar7 + -10) = 0;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x12317a;
            _Pack4();
            peVar7 = (extended80 *)((int)peVar7 + -10);
            local_3a._0_4_ = local_62._0_4_;
            local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
            local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
          }
        }
        else {
          *(extended80 **)((int)peVar7 + -0xe) = &kZeroX_1239A8;
          *(extended80 **)((int)peVar7 + -0x12) = &local_3a;
          *(undefined2 *)((int)peVar7 + -0x14) = 10;
          cVar19 = '\0';
          bVar22 = false;
          cVar21 = '\0';
          *(undefined4 *)((int)peVar7 + -0x18) = 0x12319e;
          _Pack4();
          puVar18 = (undefined1 *)((int)peVar7 + -0x14);
          if (bVar22 || cVar21 != cVar19) {
            *(undefined4 *)((int)peVar7 + -0x18) = 0x1231ac;
            iVar5 = GetBit(local_14,local_20);
            *(undefined4 *)((int)peVar7 + -0x18) = 0x1231b4;
            _L2X(iVar5,&local_62);
            *(extended80 **)((int)peVar7 + -0x18) = &local_62;
            *(extended80 **)((int)peVar7 + -0x1c) = &local_3a;
            *(undefined2 *)((int)peVar7 + -0x1e) = 10;
            bVar22 = false;
            *(undefined4 *)((int)peVar7 + -0x22) = 0x1231c0;
            _Pack4();
            puVar18 = (undefined1 *)((int)peVar7 + -0x1e);
            peVar7 = (extended80 *)((int)peVar7 + -0x1e);
            if (bVar22) goto LAB_001231c2;
            bVar22 = false;
          }
          else {
LAB_001231c2:
            bVar22 = true;
            peVar7 = (extended80 *)puVar18;
          }
          if (bVar22) {
            *(undefined4 *)((int)peVar7 + -4) = 0x1231dc;
            iVar5 = GetBit(local_14,local_20);
            local_62._0_4_ = local_3a._0_4_;
            local_62.mantissa._2_4_ = local_3a.mantissa._2_4_;
            local_62.mantissa._6_2_ = local_3a.mantissa._6_2_;
            *(undefined4 *)((int)peVar7 + -4) = 0x1231f6;
            _L2X(iVar5,aeStack_58);
            *(extended80 **)((int)peVar7 + -4) = aeStack_58;
            *(extended80 **)((int)peVar7 + -8) = &local_62;
            *(undefined2 *)((int)peVar7 + -10) = 0;
            *(undefined4 *)((int)peVar7 + -0xe) = 0x123200;
            _Pack4();
            peVar7 = (extended80 *)((int)peVar7 + -10);
            local_3a._0_4_ = local_62._0_4_;
            local_3a.mantissa._2_4_ = local_62.mantissa._2_4_;
            local_3a.mantissa._6_2_ = local_62.mantissa._6_2_;
          }
        }
        local_1c->baseAddr = local_3a._0_4_;
        *(undefined4 *)((int)local_1c + 4) = local_3a.mantissa._2_4_;
        *(undefined2 *)((int)local_1c + 8) = local_3a.mantissa._6_2_;
        iVar5 = local_10->unknown0C;
        *(undefined4 *)((int)peVar7 + -4) = 0x123234;
        iVar5 = LMULS(10,iVar5);
        local_1c = (BitMap *)(iVar5 + (int)local_1c);
        local_20 = local_10->leftStep + local_20;
        iVar5 = local_10->rightStep;
        *(undefined4 *)((int)peVar7 + -4) = 0x123252;
        iVar5 = LMULS(10,iVar5);
        local_18 = (BitMap *)(iVar5 + (int)local_18);
      }
    }
  }
  else {
    if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
      return errDomain;
    }
    local_1c = args->dst;
    local_28 = args->dstIndex;
    if ((args->leftType != 0xd) && (args->leftType != 0xe)) {
      return errDomain;
    }
    local_14 = args->leftData;
    local_20 = args->leftIndex;
    if ((args->rightType != 0xd) && (args->rightType != 0xe)) {
      return errDomain;
    }
    local_18 = args->rightData;
    local_24 = args->rightIndex;
    frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
    while (local_2c = local_2c + -1, local_2c != -1) {
      iVar5 = GetBit(local_18,local_24);
      SetBit(local_1c,local_28,iVar5);
      local_28 = local_10->unknown0C + local_28;
      local_20 = local_10->leftStep + local_20;
      local_24 = local_10->rightStep + local_24;
    }
  }
  return errNone;
}


// ==== DyPower @ 001233be  size 1494  callers: DyPower

/* A*B (FOXPWRI / FOXPWRY) [high; C1_math] */

APLError __consulair DyPower(ScalarKernelArgs *args)

{
  undefined4 uVar1;
  extended80 x;
  extended80 x_00;
  extended80 x_01;
  extended80 x_02;
  extended80 x_03;
  extended80 y;
  extended80 y_00;
  extended80 y_01;
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  int iVar4;
  extended80 *peVar5;
  extended80 local_36;
  int local_2c;
  uint local_24;
  uint local_20;
  extended80 *local_1c;
  BitMap *local_18;
  BitMap *local_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_2c = args->count;
  if (args->resultType != 3) {
    return errDomain;
  }
  local_10 = args;
  iVar4 = LMULS(10,args->dstIndex);
  pSVar2 = local_10;
  local_1c = (extended80 *)(iVar4 + (int)args->dst);
  iVar4 = local_10->leftType;
  if (iVar4 == 2) {
    local_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
    if (local_10->rightType == 2) {
      local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        _L2X(*(int *)local_14,&local_36);
        x_02._0_4_ = local_36._0_4_;
        x_02.mantissa._2_4_ = local_36.mantissa._2_4_;
        x_02.mantissa._6_2_ = local_36.mantissa._6_2_;
        XpwrI(x_02,*(int *)local_18,local_1c);
        iVar4 = LMULS(10,local_10->unknown0C);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else {
      if (local_10->rightType != 3) {
        return errDomain;
      }
      iVar4 = LMULS(10,local_10->rightIndex);
      local_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        _L2X(*(int *)local_14,&local_36);
        x._0_4_ = local_36._0_4_;
        x.mantissa._2_2_ = (short)((uint)local_36.mantissa._2_4_ >> 0x10);
        x.mantissa._4_2_ = (short)local_36.mantissa._2_4_;
        x.mantissa._6_2_ = local_36.mantissa._6_2_;
        y._0_4_ = local_18->baseAddr;
        y.mantissa._2_2_ = (short)((uint)*(undefined4 *)((int)local_18 + 4) >> 0x10);
        y.mantissa._4_2_ = (short)*(undefined4 *)((int)local_18 + 4);
        y.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        XpwrY(x,y,local_1c);
        iVar4 = LMULS(10,local_10->unknown0C);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar4 = LMULS(10,local_10->rightStep);
        local_18 = (BitMap *)(iVar4 + (int)local_18);
      }
    }
  }
  else if (iVar4 == 3) {
    iVar4 = LMULS(10,local_10->leftIndex);
    pSVar3 = local_10;
    local_14 = (BitMap *)(iVar4 + (int)pSVar2->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        XpwrI(*(extended80 *)local_14,*(int *)local_18,local_1c);
        iVar4 = LMULS(10,local_10->unknown0C);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        iVar4 = LMULS(10,local_10->leftStep);
        local_14 = (BitMap *)((int)&local_14->baseAddr + iVar4);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      local_18 = (BitMap *)(iVar4 + (int)pSVar3->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        uVar1 = *(undefined4 *)((int)((int)local_14 + 2) + 2);
        x_00._0_4_ = local_14->baseAddr;
        x_00.mantissa._2_2_ = (short)((uint)uVar1 >> 0x10);
        x_00.mantissa._4_2_ = (short)uVar1;
        x_00.mantissa._6_2_ = (short)*(uint64_t *)((int)local_14 + 2);
        y_00._0_4_ = local_18->baseAddr;
        y_00.mantissa._2_2_ = (short)((uint)*(undefined4 *)((int)local_18 + 4) >> 0x10);
        y_00.mantissa._4_2_ = (short)*(undefined4 *)((int)local_18 + 4);
        y_00.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        XpwrY(x_00,y_00,local_1c);
        iVar4 = LMULS(10,local_10->unknown0C);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        iVar4 = LMULS(10,local_10->leftStep);
        local_14 = (BitMap *)((int)&local_14->baseAddr + iVar4);
        iVar4 = LMULS(10,local_10->rightStep);
        local_18 = (BitMap *)(iVar4 + (int)local_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      local_18 = local_10->rightData;
      local_24 = local_10->rightIndex;
      while (local_2c = local_2c + -1, local_2c != -1) {
        peVar5 = local_1c;
        iVar4 = GetBit(local_18,local_24);
        XpwrI(*(extended80 *)local_14,iVar4,peVar5);
        iVar4 = LMULS(10,local_10->unknown0C);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        iVar4 = LMULS(10,local_10->leftStep);
        local_14 = (BitMap *)((int)&local_14->baseAddr + iVar4);
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  else {
    if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
      return errDomain;
    }
    local_14 = local_10->leftData;
    local_20 = local_10->leftIndex;
    iVar4 = local_10->rightType;
    if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      local_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar4 = GetBit(local_14,local_20);
        _L2X(iVar4,&local_36);
        x_01._0_4_ = local_36._0_4_;
        x_01.mantissa._2_2_ = (short)((uint)local_36.mantissa._2_4_ >> 0x10);
        x_01.mantissa._4_2_ = (short)local_36.mantissa._2_4_;
        x_01.mantissa._6_2_ = local_36.mantissa._6_2_;
        y_01._0_4_ = local_18->baseAddr;
        y_01.mantissa._2_2_ = (short)((uint)*(undefined4 *)((int)local_18 + 4) >> 0x10);
        y_01.mantissa._4_2_ = (short)*(undefined4 *)((int)local_18 + 4);
        y_01.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        XpwrY(x_01,y_01,local_1c);
        iVar4 = LMULS(10,local_10->unknown0C);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_20 = local_10->leftStep + local_20;
        iVar4 = LMULS(10,local_10->rightStep);
        local_18 = (BitMap *)(iVar4 + (int)local_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      local_18 = local_10->rightData;
      local_24 = local_10->rightIndex;
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar4 = GetBit(local_14,local_20);
        _L2X(iVar4,&local_36);
        peVar5 = local_1c;
        iVar4 = GetBit(local_18,local_24);
        x_03._0_4_ = local_36._0_4_;
        x_03.mantissa._2_4_ = local_36.mantissa._2_4_;
        x_03.mantissa._6_2_ = local_36.mantissa._6_2_;
        XpwrI(x_03,iVar4,peVar5);
        iVar4 = LMULS(10,local_10->unknown0C);
        local_1c = (extended80 *)((int)&local_1c->sgn_and_exp + iVar4);
        local_20 = local_10->leftStep + local_20;
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  return errNone;
}


