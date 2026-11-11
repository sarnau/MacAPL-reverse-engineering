// ==== ScalarAnd @ 00140000  size 2940  callers: ScalarAnd

/* ∧ kernel [high; B_objects] */

APLError __consulair ScalarAnd(ScalarKernelArgs *args)

{
  BitMap *bits;
  BitMap *pBVar1;
  BitMap *bits_00;
  int iVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  char cVar7;
  bool bVar8;
  bool bVar9;
  char cVar10;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 tmpX;
  extended80 onePlusCT;
  extended80 oneMinusCT;
  extended80 ct;
  int bit_or_wordCount;
  int rightBool;
  int leftBool;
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
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &ct;
  peStack_86 = &tmpX;
  local_88 = 2;
  peStack_8c = (extended80 *)0x14004a;
  _Pack4();
  oneMinusCT._0_4_ = tmpX._0_4_;
  oneMinusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  oneMinusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &ct;
  peStack_90 = &tmpX;
  uStack_92 = 0;
  _Pack4();
  onePlusCT._0_4_ = tmpX._0_4_;
  onePlusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  onePlusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  count = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  bits = args->dst;
  dstIndex = args->dstIndex;
  iVar2 = args->leftType;
  if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)leftP == 0;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x1401f4;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x14020a;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x140214;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_0014021c;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_0014021c:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x14023c;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x14024e;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00140256;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00140256:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        iVar2 = *(int *)leftP;
        *(undefined4 *)((int)puVar4 + -4) = 0x140298;
        SetBit(bits,dstIndex,(int)(short)(iVar2 != 0 && bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x1402c0;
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
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)leftP == 0;
        if (!bVar8) {
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    puVar5 = &uStack_92;
    puVar4 = &uStack_92;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar5 + -4) = &ct;
        *(void **)((int)puVar5 + -8) = leftP;
        *(undefined2 *)((int)puVar5 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar5 + -0xe) = 0x1403fc;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar5 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar5 + -0xe) = 0x140412;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar5 + -0xe) = &tmpX;
          *(void **)((int)puVar5 + -0x12) = leftP;
          *(undefined2 *)((int)puVar5 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar5 + -0x18) = 0x14041c;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00140424;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
        }
        else {
LAB_00140424:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar5 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x140444;
          _Pack4();
          puVar5 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x140456;
            _Pack4();
            puVar5 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_0014045e;
            bVar8 = true;
            puVar5 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_0014045e:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar9 = *(int *)rightP == 1;
        if (!bVar9) {
          bVar9 = *(int *)rightP == 0;
        }
        if (!bVar9) {
          return errDomain;
        }
        bVar8 = !bVar8;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        *(undefined4 *)((int)puVar5 + -4) = 0x1404bc;
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar5 + -4) = 0x1404d6;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
        count = count + -1;
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x14052c;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x140542;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x14054c;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00140554;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_00140554:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar6 = puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x140574;
          _Pack4();
          puVar6 = puVar3 + -10;
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x140586;
            _Pack4();
            puVar6 = puVar3 + -0x14;
            if (bVar8 || cVar10 != cVar7) goto LAB_0014058e;
            bVar8 = true;
            puVar6 = puVar3 + -0x14;
          }
          else {
LAB_0014058e:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(extended80 **)(puVar6 + -4) = &ct;
        *(void **)(puVar6 + -8) = rightP;
        *(undefined2 *)(puVar6 + -10) = 10;
        bVar9 = false;
        *(undefined4 *)(puVar6 + -0xe) = 0x1405b8;
        _Pack4();
        puVar3 = puVar6 + -10;
        if (bVar9) {
          *(undefined4 *)(puVar6 + -0xe) = 0x1405ce;
          _NEGX(&ct,&tmpX);
          *(extended80 **)(puVar6 + -0xe) = &tmpX;
          *(void **)(puVar6 + -0x12) = rightP;
          *(undefined2 *)(puVar6 + -0x14) = 10;
          cVar7 = '\0';
          bVar9 = false;
          cVar10 = '\0';
          *(undefined4 *)(puVar6 + -0x18) = 0x1405d8;
          _Pack4();
          puVar3 = puVar6 + -0x14;
          if (bVar9 || cVar10 != cVar7) goto LAB_001405e0;
          bVar9 = true;
          puVar3 = puVar6 + -0x14;
        }
        else {
LAB_001405e0:
          bVar9 = false;
        }
        if (bVar9) {
          bVar9 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar9 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x140600;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar9) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar9 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x140612;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar9 || cVar10 != cVar7) goto LAB_0014061a;
            bVar9 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_0014061a:
            bVar9 = false;
          }
          if (!bVar9) {
            return errDomain;
          }
          bVar9 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x14065a;
        SetBit(bits,dstIndex,(int)(short)(bVar8 && bVar9));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x140674;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x140686;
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
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x1406c6;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x1406dc;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x1406e6;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001406ee;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_001406ee:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x14070e;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x140720;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00140728;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00140728:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar8 = !bVar8;
        if (!bVar8) {
          *(undefined4 *)((int)puVar4 + -4) = 0x140754;
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar8 = iVar2 == 0;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x140772;
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x14078c;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
        count = count + -1;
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
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = iVar2 == 0;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x1408d4;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x1408ea;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x1408f4;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001408fc;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_001408fc:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x14091c;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x14092e;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00140936;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00140936:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x14095c;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)puVar4 + -4) = 0x140980;
        SetBit(bits,dstIndex,(int)(short)(iVar2 != 0 && bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x1409a6;
        iVar2 = LMULS(10,iVar2);
        rightP = (void *)(iVar2 + (int)rightP);
        count = count + -1;
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      bits_00 = args->rightData;
      rightIndex = args->rightIndex;
      if ((int)(pBVar1->bounds).bottom * (int)(pBVar1->bounds).right == count) {
        bVar8 = false;
        if ((leftIndex == 0 && rightIndex == 0) && dstIndex == 0) {
          bVar8 = args->leftStep == 1;
        }
        bVar9 = false;
        if (bVar8) {
          bVar9 = args->rightStep == 1;
        }
        bVar8 = false;
        if (bVar9) {
          bVar8 = args->unknown0C == 1;
        }
        if (bVar8) {
          bit_or_wordCount = LMULS((int)(pBVar1->bounds).bottom,(int)pBVar1->rowBytes >> 1);
          leftP = pBVar1 + 1;
          rightP = bits_00 + 1;
          dst = bits + 1;
          while (bit_or_wordCount = bit_or_wordCount + -1, bit_or_wordCount != -1) {
            *(ushort *)&dst->baseAddr = *(ushort *)rightP & *(ushort *)leftP;
            leftP = (void *)((int)leftP + 2);
            rightP = (void *)((int)rightP + 2);
            dst = (BitMap *)((int)&dst->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = iVar2 == 0;
        if (!bVar8) {
          iVar2 = GetBit(bits_00,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  return errNone;
}


// ==== ScalarLessEq @ 00140b90  size 2058  callers: ScalarLessEq

/* A<=B. BUGS: char-char tests '=' (copied); float<=int is a+ct <= b, so equal values give 0
   (2.0<=2). int-float a <= b+ct and float-float a <= b+ct are tolerant <=. Bits against
   int/float/bits: exact. Result into args->dst with SetBit. */

APLError __consulair ScalarLessEq(ScalarKernelArgs *args)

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
  extended80 intX;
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
           (int)(short)(*(char *)(args->leftIndex + (int)args->leftData) ==
                       *(char *)(args->rightIndex + (int)args->rightData)));
  }
  else if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        SetBit(bits,dstIndex,(int)(short)(*(int *)leftP <= *(int *)rightP));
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
        *(undefined4 *)((int)peVar6 + -0xe) = 0x140d42;
        piVar4 = (int *)_Pack4();
        iVar2 = *piVar4;
        *(undefined4 *)((int)peVar6 + -0xe) = 0x140d4c;
        _L2X(iVar2,&intX);
        *(extended80 **)((int)peVar6 + -0xe) = &intX;
        *(extended80 **)((int)peVar6 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar6 + -0x14) = 10;
        cVar11 = '\0';
        cVar14 = '\0';
        *(undefined4 *)((int)peVar6 + -0x18) = 0x140d58;
        _Pack4();
        *(undefined4 *)((int)peVar6 + -0x18) = 0x140d74;
        SetBit(bits,dstIndex,(int)(short)(cVar14 == cVar11));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar6 + -0x18) = 0x140d9c;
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
        SetBit(bits,dstIndex,(int)(short)(*(int *)leftP <= iVar2));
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
        *(undefined4 *)((int)peVar7 + -0xe) = 0x140ec0;
        _Pack4();
        iVar2 = *(int *)rightP;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x140ece;
        _L2X(iVar2,&intX);
        *(extended80 **)((int)peVar7 + -0xe) = &intX;
        *(extended80 **)((int)peVar7 + -0x12) = &tmpX;
        *(undefined2 *)((int)peVar7 + -0x14) = 10;
        bVar12 = false;
        bVar13 = false;
        *(undefined4 *)((int)peVar7 + -0x18) = 0x140eda;
        _Pack4();
        *(undefined4 *)((int)peVar7 + -0x18) = 0x140ef6;
        SetBit(bits,dstIndex,(int)(short)(bVar13 || bVar12));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar7 + -0x18) = 0x140f10;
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
        *(undefined4 *)((int)peVar8 + -0xe) = 0x140f7a;
        uVar5 = _Pack4();
        *(extended80 **)((int)peVar8 + -0xe) = &tmpX;
        *(undefined4 *)((int)peVar8 + -0x12) = uVar5;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        bVar12 = false;
        bVar13 = false;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x140f86;
        _Pack4();
        *(undefined4 *)((int)peVar8 + -0x18) = 0x140fa2;
        SetBit(bits,dstIndex,(int)(short)(bVar13 || bVar12));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x140fbc;
        LMULS(10,iVar2);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x140fce;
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
        *(undefined4 *)((int)peVar9 + -4) = 0x14100a;
        iVar2 = GetBit(pBVar1,rightIndex);
        *(undefined4 *)((int)peVar9 + -4) = 0x141018;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar9 + -4) = &tmpX;
        *(void **)((int)peVar9 + -8) = leftP;
        *(undefined2 *)((int)peVar9 + -10) = 10;
        bVar12 = false;
        bVar13 = false;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x141022;
        _Pack4();
        *(undefined4 *)((int)peVar9 + -0xe) = 0x141038;
        SetBit(bits,dstIndex,(int)(short)(bVar13 || bVar12));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x141052;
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
        SetBit(bits,dstIndex,(int)(short)(iVar2 <= *(int *)rightP));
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
        *(undefined4 *)((int)peVar10 + -4) = 0x14116c;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)peVar10 + -4) = 0x14117a;
        _L2X(iVar2,&tmpX);
        *(extended80 **)((int)peVar10 + -4) = &tmpX;
        *(void **)((int)peVar10 + -8) = rightP;
        *(undefined2 *)((int)peVar10 + -10) = 10;
        cVar11 = '\0';
        cVar14 = '\0';
        *(undefined4 *)((int)peVar10 + -0xe) = 0x141184;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x14119a;
        SetBit(bits,dstIndex,(int)(short)(cVar14 == cVar11));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x1411c0;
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
            *(ushort *)&dst->baseAddr = ~(~*(ushort *)rightP & *(ushort *)leftP);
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
        SetBit(bits,dstIndex,(int)(short)(iVar3 <= iVar2));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  return errNone;
}


// ==== ScalarNand @ 001413ae  size 3014  callers: ScalarNand

/* ⍲ [high; B_objects] */

APLError __consulair ScalarNand(ScalarKernelArgs *args)

{
  BitMap *bits;
  BitMap *pBVar1;
  BitMap *bits_00;
  int iVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  char cVar7;
  bool bVar8;
  bool bVar9;
  char cVar10;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 tmpX;
  extended80 onePlusCT;
  extended80 oneMinusCT;
  extended80 ct;
  int bit_or_wordCount;
  int rightBool;
  int leftBool;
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
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &ct;
  peStack_86 = &tmpX;
  local_88 = 2;
  peStack_8c = (extended80 *)0x1413f8;
  _Pack4();
  oneMinusCT._0_4_ = tmpX._0_4_;
  oneMinusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  oneMinusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &ct;
  peStack_90 = &tmpX;
  uStack_92 = 0;
  _Pack4();
  onePlusCT._0_4_ = tmpX._0_4_;
  onePlusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  onePlusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  count = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  bits = args->dst;
  dstIndex = args->dstIndex;
  iVar2 = args->leftType;
  if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)leftP == 0;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x1415aa;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x1415c0;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x1415ca;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001415d2;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_001415d2:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1415f2;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x141604;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_0014160c;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_0014160c:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        iVar2 = *(int *)leftP;
        *(undefined4 *)((int)puVar4 + -4) = 0x141656;
        SetBit(bits,dstIndex,(int)(short)(iVar2 == 0 || !bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x14167e;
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
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)leftP == 0;
        if (!bVar8) {
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    puVar5 = &uStack_92;
    puVar4 = &uStack_92;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar5 + -4) = &ct;
        *(void **)((int)puVar5 + -8) = leftP;
        *(undefined2 *)((int)puVar5 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar5 + -0xe) = 0x1417c2;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar5 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar5 + -0xe) = 0x1417d8;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar5 + -0xe) = &tmpX;
          *(void **)((int)puVar5 + -0x12) = leftP;
          *(undefined2 *)((int)puVar5 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar5 + -0x18) = 0x1417e2;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001417ea;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
        }
        else {
LAB_001417ea:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar5 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x14180a;
          _Pack4();
          puVar5 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x14181c;
            _Pack4();
            puVar5 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00141824;
            bVar8 = true;
            puVar5 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00141824:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar9 = *(int *)rightP == 1;
        if (!bVar9) {
          bVar9 = *(int *)rightP == 0;
        }
        if (!bVar9) {
          return errDomain;
        }
        bVar8 = !bVar8;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        *(undefined4 *)((int)puVar5 + -4) = 0x14188a;
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar5 + -4) = 0x1418a4;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
        count = count + -1;
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x1418fa;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x141910;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x14191a;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00141922;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_00141922:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar6 = puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x141942;
          _Pack4();
          puVar6 = puVar3 + -10;
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x141954;
            _Pack4();
            puVar6 = puVar3 + -0x14;
            if (bVar8 || cVar10 != cVar7) goto LAB_0014195c;
            bVar8 = true;
            puVar6 = puVar3 + -0x14;
          }
          else {
LAB_0014195c:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(extended80 **)(puVar6 + -4) = &ct;
        *(void **)(puVar6 + -8) = rightP;
        *(undefined2 *)(puVar6 + -10) = 10;
        bVar9 = false;
        *(undefined4 *)(puVar6 + -0xe) = 0x141986;
        _Pack4();
        puVar3 = puVar6 + -10;
        if (bVar9) {
          *(undefined4 *)(puVar6 + -0xe) = 0x14199c;
          _NEGX(&ct,&tmpX);
          *(extended80 **)(puVar6 + -0xe) = &tmpX;
          *(void **)(puVar6 + -0x12) = rightP;
          *(undefined2 *)(puVar6 + -0x14) = 10;
          cVar7 = '\0';
          bVar9 = false;
          cVar10 = '\0';
          *(undefined4 *)(puVar6 + -0x18) = 0x1419a6;
          _Pack4();
          puVar3 = puVar6 + -0x14;
          if (bVar9 || cVar10 != cVar7) goto LAB_001419ae;
          bVar9 = true;
          puVar3 = puVar6 + -0x14;
        }
        else {
LAB_001419ae:
          bVar9 = false;
        }
        if (bVar9) {
          bVar9 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar9 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1419ce;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar9) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar9 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x1419e0;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar9 || cVar10 != cVar7) goto LAB_001419e8;
            bVar9 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_001419e8:
            bVar9 = false;
          }
          if (!bVar9) {
            return errDomain;
          }
          bVar9 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x141a30;
        SetBit(bits,dstIndex,(int)(short)(!bVar8 || !bVar9));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x141a4a;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x141a5c;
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
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x141a9c;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x141ab2;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x141abc;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00141ac4;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_00141ac4:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x141ae4;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x141af6;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00141afe;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00141afe:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar8 = !bVar8;
        if (!bVar8) {
          *(undefined4 *)((int)puVar4 + -4) = 0x141b2a;
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar8 = iVar2 == 0;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x141b50;
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x141b6a;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
        count = count + -1;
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
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = iVar2 == 0;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x141cba;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x141cd0;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x141cda;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00141ce2;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_00141ce2:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x141d02;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x141d14;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00141d1c;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00141d1c:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x141d42;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)puVar4 + -4) = 0x141d6e;
        SetBit(bits,dstIndex,(int)(short)(iVar2 == 0 || !bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x141d94;
        iVar2 = LMULS(10,iVar2);
        rightP = (void *)(iVar2 + (int)rightP);
        count = count + -1;
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      bits_00 = args->rightData;
      rightIndex = args->rightIndex;
      if ((int)(pBVar1->bounds).bottom * (int)(pBVar1->bounds).right == count) {
        bVar8 = false;
        if ((leftIndex == 0 && rightIndex == 0) && dstIndex == 0) {
          bVar8 = args->leftStep == 1;
        }
        bVar9 = false;
        if (bVar8) {
          bVar9 = args->rightStep == 1;
        }
        bVar8 = false;
        if (bVar9) {
          bVar8 = args->unknown0C == 1;
        }
        if (bVar8) {
          bit_or_wordCount = LMULS((int)(pBVar1->bounds).bottom,(int)pBVar1->rowBytes >> 1);
          leftP = pBVar1 + 1;
          rightP = bits_00 + 1;
          dst = bits + 1;
          while (bit_or_wordCount = bit_or_wordCount + -1, bit_or_wordCount != -1) {
            *(ushort *)&dst->baseAddr = ~(*(ushort *)rightP & *(ushort *)leftP);
            leftP = (void *)((int)leftP + 2);
            rightP = (void *)((int)rightP + 2);
            dst = (BitMap *)((int)&dst->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = iVar2 == 0;
        if (!bVar8) {
          iVar2 = GetBit(bits_00,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  return errNone;
}


// ==== ScalarNor @ 00141f88  size 3014  callers: ScalarNor

/* ⍱ [high; B_objects] */

APLError __consulair ScalarNor(ScalarKernelArgs *args)

{
  BitMap *bits;
  BitMap *pBVar1;
  BitMap *bits_00;
  int iVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  char cVar7;
  bool bVar8;
  bool bVar9;
  char cVar10;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 tmpX;
  extended80 onePlusCT;
  extended80 oneMinusCT;
  extended80 ct;
  int bit_or_wordCount;
  int rightBool;
  int leftBool;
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
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &ct;
  peStack_86 = &tmpX;
  local_88 = 2;
  peStack_8c = (extended80 *)0x141fd2;
  _Pack4();
  oneMinusCT._0_4_ = tmpX._0_4_;
  oneMinusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  oneMinusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &ct;
  peStack_90 = &tmpX;
  uStack_92 = 0;
  _Pack4();
  onePlusCT._0_4_ = tmpX._0_4_;
  onePlusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  onePlusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  count = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  bits = args->dst;
  dstIndex = args->dstIndex;
  iVar2 = args->leftType;
  if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = false;
        if (*(int *)leftP == 0) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x142184;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x14219a;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x1421a4;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001421ac;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_001421ac:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1421cc;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x1421de;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_001421e6;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_001421e6:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        iVar2 = *(int *)leftP;
        *(undefined4 *)((int)puVar4 + -4) = 0x142230;
        SetBit(bits,dstIndex,(int)(short)(iVar2 == 0 && !bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x142258;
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
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = false;
        if (*(int *)leftP == 0) {
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    puVar5 = &uStack_92;
    puVar4 = &uStack_92;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar5 + -4) = &ct;
        *(void **)((int)puVar5 + -8) = leftP;
        *(undefined2 *)((int)puVar5 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar5 + -0xe) = 0x14239c;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar5 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar5 + -0xe) = 0x1423b2;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar5 + -0xe) = &tmpX;
          *(void **)((int)puVar5 + -0x12) = leftP;
          *(undefined2 *)((int)puVar5 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar5 + -0x18) = 0x1423bc;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001423c4;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
        }
        else {
LAB_001423c4:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar5 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1423e4;
          _Pack4();
          puVar5 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x1423f6;
            _Pack4();
            puVar5 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_001423fe;
            bVar8 = true;
            puVar5 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_001423fe:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar9 = *(int *)rightP == 1;
        if (!bVar9) {
          bVar9 = *(int *)rightP == 0;
        }
        if (!bVar9) {
          return errDomain;
        }
        bVar9 = false;
        if (!bVar8) {
          bVar9 = *(int *)rightP == 0;
        }
        *(undefined4 *)((int)puVar5 + -4) = 0x142464;
        SetBit(bits,dstIndex,(int)(short)bVar9);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar5 + -4) = 0x14247e;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
        count = count + -1;
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x1424d4;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x1424ea;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x1424f4;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001424fc;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_001424fc:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar6 = puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x14251c;
          _Pack4();
          puVar6 = puVar3 + -10;
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x14252e;
            _Pack4();
            puVar6 = puVar3 + -0x14;
            if (bVar8 || cVar10 != cVar7) goto LAB_00142536;
            bVar8 = true;
            puVar6 = puVar3 + -0x14;
          }
          else {
LAB_00142536:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(extended80 **)(puVar6 + -4) = &ct;
        *(void **)(puVar6 + -8) = rightP;
        *(undefined2 *)(puVar6 + -10) = 10;
        bVar9 = false;
        *(undefined4 *)(puVar6 + -0xe) = 0x142560;
        _Pack4();
        puVar3 = puVar6 + -10;
        if (bVar9) {
          *(undefined4 *)(puVar6 + -0xe) = 0x142576;
          _NEGX(&ct,&tmpX);
          *(extended80 **)(puVar6 + -0xe) = &tmpX;
          *(void **)(puVar6 + -0x12) = rightP;
          *(undefined2 *)(puVar6 + -0x14) = 10;
          cVar7 = '\0';
          bVar9 = false;
          cVar10 = '\0';
          *(undefined4 *)(puVar6 + -0x18) = 0x142580;
          _Pack4();
          puVar3 = puVar6 + -0x14;
          if (bVar9 || cVar10 != cVar7) goto LAB_00142588;
          bVar9 = true;
          puVar3 = puVar6 + -0x14;
        }
        else {
LAB_00142588:
          bVar9 = false;
        }
        if (bVar9) {
          bVar9 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar9 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1425a8;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar9) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar9 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x1425ba;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar9 || cVar10 != cVar7) goto LAB_001425c2;
            bVar9 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_001425c2:
            bVar9 = false;
          }
          if (!bVar9) {
            return errDomain;
          }
          bVar9 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x14260a;
        SetBit(bits,dstIndex,(int)(short)(!bVar8 && !bVar9));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x142624;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x142636;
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
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x142676;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x14268c;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x142696;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_0014269e;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_0014269e:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1426be;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x1426d0;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_001426d8;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_001426d8:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar9 = false;
        if (!bVar8) {
          *(undefined4 *)((int)puVar4 + -4) = 0x142704;
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar9 = iVar2 == 0;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x14272a;
        SetBit(bits,dstIndex,(int)(short)bVar9);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x142744;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
        count = count + -1;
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
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = false;
        if (iVar2 == 0) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x142894;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x1428aa;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x1428b4;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001428bc;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_001428bc:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1428dc;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x1428ee;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_001428f6;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_001428f6:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x14291c;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)puVar4 + -4) = 0x142948;
        SetBit(bits,dstIndex,(int)(short)(iVar2 == 0 && !bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x14296e;
        iVar2 = LMULS(10,iVar2);
        rightP = (void *)(iVar2 + (int)rightP);
        count = count + -1;
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      bits_00 = args->rightData;
      rightIndex = args->rightIndex;
      if ((int)(pBVar1->bounds).bottom * (int)(pBVar1->bounds).right == count) {
        bVar8 = false;
        if ((leftIndex == 0 && rightIndex == 0) && dstIndex == 0) {
          bVar8 = args->leftStep == 1;
        }
        bVar9 = false;
        if (bVar8) {
          bVar9 = args->rightStep == 1;
        }
        bVar8 = false;
        if (bVar9) {
          bVar8 = args->unknown0C == 1;
        }
        if (bVar8) {
          bit_or_wordCount = LMULS((int)(pBVar1->bounds).bottom,(int)pBVar1->rowBytes >> 1);
          leftP = pBVar1 + 1;
          rightP = bits_00 + 1;
          dst = bits + 1;
          while (bit_or_wordCount = bit_or_wordCount + -1, bit_or_wordCount != -1) {
            *(ushort *)&dst->baseAddr = ~(*(ushort *)rightP | *(ushort *)leftP);
            leftP = (void *)((int)leftP + 2);
            rightP = (void *)((int)rightP + 2);
            dst = (BitMap *)((int)&dst->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = false;
        if (iVar2 == 0) {
          iVar2 = GetBit(bits_00,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  return errNone;
}


// ==== ScalarOr @ 00142b62  size 2940  callers: ScalarOr

/* ∨ [high; B_objects] */

APLError __consulair ScalarOr(ScalarKernelArgs *args)

{
  BitMap *bits;
  BitMap *pBVar1;
  BitMap *bits_00;
  int iVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  char cVar7;
  bool bVar8;
  bool bVar9;
  char cVar10;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 tmpX;
  extended80 onePlusCT;
  extended80 oneMinusCT;
  extended80 ct;
  int bit_or_wordCount;
  int rightBool;
  int leftBool;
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
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &ct;
  peStack_86 = &tmpX;
  local_88 = 2;
  peStack_8c = (extended80 *)0x142bac;
  _Pack4();
  oneMinusCT._0_4_ = tmpX._0_4_;
  oneMinusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  oneMinusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  tmpX._0_4_ = kOneX_143BB6._0_4_;
  tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &ct;
  peStack_90 = &tmpX;
  uStack_92 = 0;
  _Pack4();
  onePlusCT._0_4_ = tmpX._0_4_;
  onePlusCT.mantissa._2_4_ = tmpX.mantissa._2_4_;
  onePlusCT.mantissa._6_2_ = tmpX.mantissa._6_2_;
  count = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  bits = args->dst;
  dstIndex = args->dstIndex;
  iVar2 = args->leftType;
  if (iVar2 == 2) {
    leftP = (void *)(args->leftIndex * 4 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count = count + -1, count != -1) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = false;
        if (*(int *)leftP == 0) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x142d56;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x142d6c;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x142d76;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00142d7e;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_00142d7e:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x142d9e;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x142db0;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00142db8;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00142db8:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        iVar2 = *(int *)leftP;
        *(undefined4 *)((int)puVar4 + -4) = 0x142dfa;
        SetBit(bits,dstIndex,(int)(short)(iVar2 != 0 || bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x142e22;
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
        bVar8 = *(int *)leftP == 1;
        if (!bVar8) {
          bVar8 = *(int *)leftP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        bVar8 = false;
        if (*(int *)leftP == 0) {
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftP = (void *)(args->leftStep * 4 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  else if (iVar2 == 3) {
    iVar2 = LMULS(10,args->leftIndex);
    puVar5 = &uStack_92;
    puVar4 = &uStack_92;
    leftP = (void *)(iVar2 + (int)args->leftData);
    iVar2 = args->rightType;
    if (iVar2 == 2) {
      rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar5 + -4) = &ct;
        *(void **)((int)puVar5 + -8) = leftP;
        *(undefined2 *)((int)puVar5 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar5 + -0xe) = 0x142f5e;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar5 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar5 + -0xe) = 0x142f74;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar5 + -0xe) = &tmpX;
          *(void **)((int)puVar5 + -0x12) = leftP;
          *(undefined2 *)((int)puVar5 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar5 + -0x18) = 0x142f7e;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00142f86;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar5 + -0x14);
        }
        else {
LAB_00142f86:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar5 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x142fa6;
          _Pack4();
          puVar5 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x142fb8;
            _Pack4();
            puVar5 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00142fc0;
            bVar8 = true;
            puVar5 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00142fc0:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar9 = *(int *)rightP == 1;
        if (!bVar9) {
          bVar9 = *(int *)rightP == 0;
        }
        if (!bVar9) {
          return errDomain;
        }
        bVar9 = false;
        if (!bVar8) {
          bVar9 = *(int *)rightP == 0;
        }
        *(undefined4 *)((int)puVar5 + -4) = 0x14301e;
        SetBit(bits,dstIndex,(int)(short)!bVar9);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar5 + -4) = 0x143038;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
        count = count + -1;
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x14308e;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x1430a4;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x1430ae;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_001430b6;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_001430b6:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar6 = puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x1430d6;
          _Pack4();
          puVar6 = puVar3 + -10;
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x1430e8;
            _Pack4();
            puVar6 = puVar3 + -0x14;
            if (bVar8 || cVar10 != cVar7) goto LAB_001430f0;
            bVar8 = true;
            puVar6 = puVar3 + -0x14;
          }
          else {
LAB_001430f0:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(extended80 **)(puVar6 + -4) = &ct;
        *(void **)(puVar6 + -8) = rightP;
        *(undefined2 *)(puVar6 + -10) = 10;
        bVar9 = false;
        *(undefined4 *)(puVar6 + -0xe) = 0x14311a;
        _Pack4();
        puVar3 = puVar6 + -10;
        if (bVar9) {
          *(undefined4 *)(puVar6 + -0xe) = 0x143130;
          _NEGX(&ct,&tmpX);
          *(extended80 **)(puVar6 + -0xe) = &tmpX;
          *(void **)(puVar6 + -0x12) = rightP;
          *(undefined2 *)(puVar6 + -0x14) = 10;
          cVar7 = '\0';
          bVar9 = false;
          cVar10 = '\0';
          *(undefined4 *)(puVar6 + -0x18) = 0x14313a;
          _Pack4();
          puVar3 = puVar6 + -0x14;
          if (bVar9 || cVar10 != cVar7) goto LAB_00143142;
          bVar9 = true;
          puVar3 = puVar6 + -0x14;
        }
        else {
LAB_00143142:
          bVar9 = false;
        }
        if (bVar9) {
          bVar9 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar9 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x143162;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar9) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar9 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x143174;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar9 || cVar10 != cVar7) goto LAB_0014317c;
            bVar9 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_0014317c:
            bVar9 = false;
          }
          if (!bVar9) {
            return errDomain;
          }
          bVar9 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x1431bc;
        SetBit(bits,dstIndex,(int)(short)(bVar8 || bVar9));
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x1431d6;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x1431e8;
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
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = leftP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x143228;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x14323e;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = leftP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x143248;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_00143250;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_00143250:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = leftP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x143270;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = leftP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x143282;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_0014328a;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_0014328a:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        bVar9 = false;
        if (!bVar8) {
          *(undefined4 *)((int)puVar4 + -4) = 0x1432b6;
          iVar2 = GetBit(pBVar1,rightIndex);
          bVar9 = iVar2 == 0;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x1432d4;
        SetBit(bits,dstIndex,(int)(short)!bVar9);
        dstIndex = args->unknown0C + dstIndex;
        iVar2 = args->leftStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x1432ee;
        iVar2 = LMULS(10,iVar2);
        leftP = (void *)(iVar2 + (int)leftP);
        rightIndex = args->rightStep + rightIndex;
        count = count + -1;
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
        bVar8 = *(int *)rightP == 1;
        if (!bVar8) {
          bVar8 = *(int *)rightP == 0;
        }
        if (!bVar8) {
          return errDomain;
        }
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = false;
        if (iVar2 == 0) {
          bVar8 = *(int *)rightP == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightP = (void *)(args->rightStep * 4 + (int)rightP);
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->rightIndex);
      puVar4 = &uStack_92;
      rightP = (void *)(iVar2 + (int)args->rightData);
      while (count != 0) {
        *(extended80 **)((int)puVar4 + -4) = &ct;
        *(void **)((int)puVar4 + -8) = rightP;
        *(undefined2 *)((int)puVar4 + -10) = 10;
        bVar8 = false;
        *(undefined4 *)((int)puVar4 + -0xe) = 0x143436;
        _Pack4();
        puVar3 = (undefined1 *)((int)puVar4 + -10);
        if (bVar8) {
          *(undefined4 *)((int)puVar4 + -0xe) = 0x14344c;
          _NEGX(&ct,&tmpX);
          *(extended80 **)((int)puVar4 + -0xe) = &tmpX;
          *(void **)((int)puVar4 + -0x12) = rightP;
          *(undefined2 *)((int)puVar4 + -0x14) = 10;
          cVar7 = '\0';
          bVar8 = false;
          cVar10 = '\0';
          *(undefined4 *)((int)puVar4 + -0x18) = 0x143456;
          _Pack4();
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
          if (bVar8 || cVar10 != cVar7) goto LAB_0014345e;
          bVar8 = true;
          puVar3 = (undefined1 *)((int)puVar4 + -0x14);
        }
        else {
LAB_0014345e:
          bVar8 = false;
        }
        if (bVar8) {
          bVar8 = false;
          puVar4 = (undefined2 *)puVar3;
        }
        else {
          *(extended80 **)(puVar3 + -4) = &onePlusCT;
          *(void **)(puVar3 + -8) = rightP;
          *(undefined2 *)(puVar3 + -10) = 10;
          bVar8 = false;
          *(undefined4 *)(puVar3 + -0xe) = 0x14347e;
          _Pack4();
          puVar4 = (undefined2 *)(puVar3 + -10);
          if (bVar8) {
            *(extended80 **)(puVar3 + -0xe) = &oneMinusCT;
            *(void **)(puVar3 + -0x12) = rightP;
            *(undefined2 *)(puVar3 + -0x14) = 10;
            cVar7 = '\0';
            bVar8 = false;
            cVar10 = '\0';
            *(undefined4 *)(puVar3 + -0x18) = 0x143490;
            _Pack4();
            puVar4 = (undefined2 *)(puVar3 + -0x14);
            if (bVar8 || cVar10 != cVar7) goto LAB_00143498;
            bVar8 = true;
            puVar4 = (undefined2 *)(puVar3 + -0x14);
          }
          else {
LAB_00143498:
            bVar8 = false;
          }
          if (!bVar8) {
            return errDomain;
          }
          bVar8 = true;
        }
        *(undefined4 *)((int)puVar4 + -4) = 0x1434be;
        iVar2 = GetBit(pBVar1,leftIndex);
        *(undefined4 *)((int)puVar4 + -4) = 0x1434e2;
        SetBit(bits,dstIndex,(int)(short)(iVar2 != 0 || bVar8));
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        iVar2 = args->rightStep;
        *(undefined4 *)((int)puVar4 + -4) = 0x143508;
        iVar2 = LMULS(10,iVar2);
        rightP = (void *)(iVar2 + (int)rightP);
        count = count + -1;
      }
    }
    else {
      if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
        return errDomain;
      }
      bits_00 = args->rightData;
      rightIndex = args->rightIndex;
      if ((int)(pBVar1->bounds).bottom * (int)(pBVar1->bounds).right == count) {
        bVar8 = false;
        if ((leftIndex == 0 && rightIndex == 0) && dstIndex == 0) {
          bVar8 = args->leftStep == 1;
        }
        bVar9 = false;
        if (bVar8) {
          bVar9 = args->rightStep == 1;
        }
        bVar8 = false;
        if (bVar9) {
          bVar8 = args->unknown0C == 1;
        }
        if (bVar8) {
          bit_or_wordCount = LMULS((int)(pBVar1->bounds).bottom,(int)pBVar1->rowBytes >> 1);
          leftP = pBVar1 + 1;
          rightP = bits_00 + 1;
          dst = bits + 1;
          while (bit_or_wordCount = bit_or_wordCount + -1, bit_or_wordCount != -1) {
            *(ushort *)&dst->baseAddr = *(ushort *)rightP | *(ushort *)leftP;
            leftP = (void *)((int)leftP + 2);
            rightP = (void *)((int)rightP + 2);
            dst = (BitMap *)((int)&dst->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (count = count + -1, count != -1) {
        iVar2 = GetBit(pBVar1,leftIndex);
        bVar8 = false;
        if (iVar2 == 0) {
          iVar2 = GetBit(bits_00,rightIndex);
          bVar8 = iVar2 == 0;
        }
        SetBit(bits,dstIndex,(int)(short)!bVar8);
        dstIndex = args->unknown0C + dstIndex;
        leftIndex = args->leftStep + leftIndex;
        rightIndex = args->rightStep + rightIndex;
      }
    }
  }
  return errNone;
}


// ==== PrimMonadicNot @ 001436f2  size 1216  callers: PrimMonadicNot

/* not B. Int: 0/1 else errDomain; byte booleans: any non-zero byte -> 0 (no domain check);
   bits/pictures (pictures
    via ObjToPackedBool): complement the bitmap as longs.
    BUGS: the long count is rowBytes*rows >> 2 ($143A9A/$143B00) while rowBytes = 2*ceil(width/16)
   and NewValue
    doesn't clear the block: a one-row bitmap up to 16 wide gets nothing complemented (not (1 2 3=1
   5 3) returns
    uncleared memory), and when rowBytes*rows = 2 mod 4 the last word is left out. A failing
   ObjToPackedBool
    ($143A50 -> $143B4A) skips DisposeValue(result) and returns errDomain instead of the error. */

APLError __consulair PrimMonadicNot(void)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  APLType AVar3;
  int iVar4;
  uint uVar5;
  APLValueHandle ppAVar6;
  APLError AVar7;
  byte bVar8;
  byte bVar9;
  BitMap *bits;
  undefined1 *puVar10;
  undefined1 *puVar11;
  extended80 *peVar12;
  extended80 *peVar13;
  char cVar14;
  char cVar15;
  bool bVar16;
  extended80 tmpX;
  extended80 srcX;
  extended80 ct;
  BitMap *dst;
  void *src;
  int resultType_or_i;
  int rank;
  int count;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar7 = PeekValue(&value,0);
  if (AVar7 != errNone) {
    return AVar7;
  }
  _HLock((Handle)value);
  count = ValueCount(value);
  uVar5 = (uint)(*value)->rank;
  if (uVar5 == 0) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = *(int *)(&(*value)->type + uVar5 * 4);
  }
  if (((*value)->type == tPict) || ((*value)->type == tPictureBits)) {
    resultType_or_i._3_1_ = tPictureBits;
  }
  else {
    resultType_or_i._3_1_ = tBits;
  }
  AVar7 = NewValue(&result,(char *)0x0,(APLType)resultType_or_i,(*value)->rank,count);
  if (AVar7 != errNone) {
    _HUnlock((Handle)value);
    return AVar7;
  }
  for (resultType_or_i = 0; resultType_or_i < (int)uVar5; resultType_or_i = resultType_or_i + 1) {
    (&(*result)[1].size)[resultType_or_i] = (&(*value)[1].size)[resultType_or_i];
  }
  _HLock((Handle)result);
  peVar12 = &tmpX;
  peVar13 = &tmpX;
  pAVar1 = *result;
  bVar8 = (*result)->rank << 2;
  bits = (BitMap *)((int)&pAVar1[1].size + (uint)bVar8);
  resultType_or_i = 0;
  pAVar2 = *value;
  bVar9 = (*value)->rank << 2;
  src = (void *)((int)&pAVar2[1].size + (uint)bVar9);
  AVar3 = (*value)->type;
  if (AVar3 == tInt) {
    while (count = count + -1, peVar13 = &tmpX, count != -1) {
      if (*(int *)src == 0) {
        SetBit(bits,resultType_or_i,1);
      }
      else {
        peVar12 = &tmpX;
        if (*(int *)src != 1) goto LAB_00143b42;
        SetBit(bits,resultType_or_i,0);
      }
      resultType_or_i = resultType_or_i + 1;
      src = (void *)((int)src + 4);
    }
  }
  else if (AVar3 == tFloat) {
    iVar4 = (int)gCurTask;
    ct._0_4_ = *(undefined4 *)&gTasks[iVar4].quadCT;
    ct.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar4].quadCT.mantissa + 2);
    ct.mantissa._6_2_ = (undefined2)gTasks[iVar4].quadCT.mantissa;
    peVar12 = &tmpX;
    while (peVar13 = peVar12, count != 0) {
      srcX._0_4_ = *(undefined4 *)src;
      srcX.mantissa._2_4_ = *(undefined4 *)((int)src + 4);
      srcX.mantissa._6_2_ = *(undefined2 *)((int)src + 8);
      *(extended80 **)((int)peVar12 + -4) = &ct;
      *(extended80 **)((int)peVar12 + -8) = &srcX;
      *(undefined2 *)((int)peVar12 + -10) = 10;
      bVar16 = false;
      *(undefined4 *)((int)peVar12 + -0xe) = 0x143920;
      _Pack4();
      puVar10 = (undefined1 *)((int)peVar12 + -10);
      if (bVar16) {
        *(undefined4 *)((int)peVar12 + -0xe) = 0x14392e;
        _NEGX(&ct,&tmpX);
        *(extended80 **)((int)peVar12 + -0xe) = &tmpX;
        *(extended80 **)((int)peVar12 + -0x12) = &srcX;
        *(undefined2 *)((int)peVar12 + -0x14) = 10;
        cVar14 = '\0';
        bVar16 = false;
        cVar15 = '\0';
        *(undefined4 *)((int)peVar12 + -0x18) = 0x14393a;
        _Pack4();
        puVar10 = (undefined1 *)((int)peVar12 + -0x14);
        if (bVar16 || cVar15 != cVar14) goto LAB_00143942;
        bVar16 = true;
        peVar12 = (extended80 *)((int)peVar12 + -0x14);
      }
      else {
LAB_00143942:
        bVar16 = false;
        peVar12 = (extended80 *)puVar10;
      }
      if (bVar16) {
        *(undefined4 *)((int)peVar12 + -4) = 0x143958;
        SetBit(bits,resultType_or_i,1);
      }
      else {
        tmpX._0_4_ = kOneX_143BB6._0_4_;
        tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
        tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
        *(extended80 **)((int)peVar12 + -4) = &ct;
        *(extended80 **)((int)peVar12 + -8) = &tmpX;
        *(undefined2 *)((int)peVar12 + -10) = 2;
        *(undefined4 *)((int)peVar12 + -0xe) = 0x14397c;
        _Pack4();
        *(extended80 **)((int)peVar12 + -0xe) = &tmpX;
        *(extended80 **)((int)peVar12 + -0x12) = &srcX;
        *(undefined2 *)((int)peVar12 + -0x14) = 10;
        cVar14 = '\0';
        bVar16 = false;
        cVar15 = '\0';
        *(undefined4 *)((int)peVar12 + -0x18) = 0x14398a;
        _Pack4();
        puVar11 = (undefined1 *)((int)peVar12 + -0x14);
        if (bVar16 || cVar15 != cVar14) {
LAB_001439c0:
          bVar16 = false;
          peVar12 = (extended80 *)puVar11;
        }
        else {
          tmpX._0_4_ = kOneX_143BB6._0_4_;
          tmpX.mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
          tmpX.mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
          *(extended80 **)((int)peVar12 + -0x18) = &ct;
          *(extended80 **)((int)peVar12 + -0x1c) = &tmpX;
          *(undefined2 *)((int)peVar12 + -0x1e) = 0;
          *(undefined4 *)((int)peVar12 + -0x22) = 0x1439aa;
          _Pack4();
          *(extended80 **)((int)peVar12 + -0x22) = &tmpX;
          *(extended80 **)((int)peVar12 + -0x26) = &srcX;
          *(undefined2 *)((int)peVar12 + -0x28) = 10;
          bVar16 = false;
          *(undefined4 *)((int)peVar12 + -0x2c) = 0x1439b8;
          _Pack4();
          puVar11 = (undefined1 *)((int)peVar12 + -0x28);
          if (!bVar16) goto LAB_001439c0;
          bVar16 = true;
          peVar12 = (extended80 *)((int)peVar12 + -0x28);
        }
        if (!bVar16) goto LAB_00143b42;
        *(undefined4 *)((int)peVar12 + -4) = 0x1439d6;
        SetBit(bits,resultType_or_i,0);
      }
      resultType_or_i = resultType_or_i + 1;
      src = (void *)((int)src + 10);
      count = count + -1;
    }
  }
  else if (AVar3 == tByteBool) {
    while (count = count + -1, count != -1) {
      if (*(char *)src == '\0') {
        SetBit(bits,resultType_or_i,1);
      }
      else {
        SetBit(bits,resultType_or_i,0);
      }
      resultType_or_i = resultType_or_i + 1;
      src = (void *)((int)src + 1);
    }
  }
  else if (AVar3 == tPict) {
    AVar7 = ObjToPackedBool(&value);
    peVar12 = &tmpX;
    if (AVar7 != errNone) goto LAB_00143b4a;
    _HLock((Handle)value);
    pAVar2 = *value;
    bVar9 = (*value)->rank << 2;
    count = (int)*(short *)(&pAVar2[1].flags + bVar9) *
            (int)*(short *)((int)&pAVar2[1].name + bVar9 + 2) >> 2;
    src = (void *)((int)&pAVar2[1].sysId + (uint)bVar9);
    dst = (BitMap *)((int)&pAVar1[1].sysId + (uint)bVar8);
    while (count = count + -1, count != -1) {
      dst->baseAddr = (Ptr)~*(uint *)src;
      src = (void *)((int)src + 4);
      dst = (BitMap *)&dst->rowBytes;
    }
    DisposeValue(value);
    value = (APLValueHandle)0x0;
    peVar13 = &tmpX;
  }
  else {
    if ((AVar3 != tBits) && (AVar3 != tPictureBits)) {
LAB_00143b42:
      *(undefined4 *)((int)peVar12 + -4) = 0x143b4a;
      DisposeValue(result);
LAB_00143b4a:
      *(undefined4 *)((int)peVar12 + -4) = 0x143b50;
      _HUnlock((Handle)value);
      return errDomain;
    }
    count = (int)*(short *)(&pAVar2[1].flags + bVar9) *
            (int)*(short *)((int)&pAVar2[1].name + bVar9 + 2) >> 2;
    src = (void *)((int)&pAVar2[1].sysId + (uint)bVar9);
    dst = (BitMap *)((int)&pAVar1[1].sysId + (uint)bVar8);
    while (count = count + -1, peVar13 = &tmpX, count != -1) {
      dst->baseAddr = (Ptr)~*(uint *)src;
      src = (void *)((int)src + 4);
      dst = (BitMap *)&dst->rowBytes;
    }
  }
  ppAVar6 = value;
  if (value != (APLValueHandle)0x0) {
    *(undefined4 *)((int)peVar13 + -4) = 0x143b94;
    _HUnlock((Handle)ppAVar6);
  }
  ppAVar6 = result;
  *(undefined4 *)((int)peVar13 + -4) = 0x143b9a;
  _HUnlock((Handle)ppAVar6);
  *(undefined4 *)((int)peVar13 + -4) = 0x143b9e;
  PopAndDispose();
  *(undefined4 *)((int)peVar13 + -4) = 0x143baa;
  AVar7 = PushValue(result);
  return AVar7;
}


