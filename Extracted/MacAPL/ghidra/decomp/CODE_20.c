// ==== ScalarAnd @ 00140000  size 2940  callers: ScalarAnd

/* ∧ kernel [high; B_objects] */

APLError __consulair ScalarAnd(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined2 *puVar7;
  undefined1 *puVar8;
  char cVar9;
  bool bVar10;
  bool bVar11;
  char cVar12;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 local_7e [4];
  extended80 eStack_56;
  extended80 eStack_4c;
  extended80 eStack_42;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  BitMap *pBStack_1c;
  BitMap *pBStack_18;
  BitMap *pBStack_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&local_7e[0xc].mantissa;
  savedA5 = &A5;
  iVar4 = (int)gCurTask;
  eStack_42._0_4_ = *(undefined4 *)&gTasks[iVar4].quadCT;
  eStack_42.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar4].quadCT.mantissa + 2);
  eStack_42.mantissa._6_2_ = (undefined2)gTasks[iVar4].quadCT.mantissa;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &eStack_42;
  peStack_86 = local_7e;
  local_88 = 2;
  peStack_8c = (extended80 *)0x14004a;
  local_10 = args;
  _Pack4();
  eStack_4c._0_4_ = local_7e[0]._0_4_;
  eStack_4c.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_4c.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &eStack_42;
  peStack_90 = local_7e;
  uStack_92 = 0;
  _Pack4();
  pSVar2 = local_10;
  eStack_56._0_4_ = local_7e[0]._0_4_;
  eStack_56.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_56.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  iStack_2c = local_10->count;
  if ((local_10->resultType != 0xd) && (local_10->resultType != 0xe)) {
    return errDomain;
  }
  pBStack_1c = local_10->dst;
  uStack_28 = local_10->dstIndex;
  iVar4 = local_10->leftType;
  if (iVar4 == 2) {
    pBStack_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_14 == 0;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x1401f4;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x14020a;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x140214;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_0014021c;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_0014021c:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x14023c;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x14024e;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00140256;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00140256:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(*(int *)pBStack_14 != 0 && iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x140298;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x1402c0;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_14 == 0;
        if (!bVar10) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else if (iVar4 == 3) {
    iVar4 = LMULS(10,local_10->leftIndex);
    pSVar3 = local_10;
    puVar7 = &uStack_92;
    puVar6 = &uStack_92;
    pBStack_14 = (BitMap *)(iVar4 + (int)pSVar2->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar7 + -4) = &eStack_42;
        *(BitMap **)((int)puVar7 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar7 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar7 + -0xe) = 0x1403fc;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar7 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar7 + -0xe) = 0x140412;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar7 + -0xe) = local_7e;
          *(BitMap **)((int)puVar7 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar7 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar7 + -0x18) = 0x14041c;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00140424;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
        }
        else {
LAB_00140424:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar7 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x140444;
          _Pack4();
          puVar7 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x140456;
            _Pack4();
            puVar7 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_0014045e;
            bVar10 = true;
            puVar7 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_0014045e:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = iStack_30 == 0;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar7 + -4) = 0x1404bc;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar7 + -4) = 0x1404d6;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar3->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x14052c;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x140542;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x14054c;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00140554;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_00140554:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar8 = puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x140574;
          _Pack4();
          puVar8 = puVar5 + -10;
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x140586;
            _Pack4();
            puVar8 = puVar5 + -0x14;
            if (bVar10 || cVar12 != cVar9) goto LAB_0014058e;
            bVar10 = true;
            puVar8 = puVar5 + -0x14;
          }
          else {
LAB_0014058e:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        *(extended80 **)(puVar8 + -4) = &eStack_42;
        *(BitMap **)(puVar8 + -8) = pBStack_18;
        *(undefined2 *)(puVar8 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)(puVar8 + -0xe) = 0x1405b8;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = puVar8 + -10;
        if (bVar10) {
          *(undefined4 *)(puVar8 + -0xe) = 0x1405ce;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)(puVar8 + -0xe) = local_7e;
          *(BitMap **)(puVar8 + -0x12) = pBVar1;
          *(undefined2 *)(puVar8 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)(puVar8 + -0x18) = 0x1405d8;
          _Pack4();
          puVar5 = puVar8 + -0x14;
          if (bVar10 || cVar12 != cVar9) goto LAB_001405e0;
          bVar10 = true;
          puVar5 = puVar8 + -0x14;
        }
        else {
LAB_001405e0:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x140600;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x140612;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_0014061a;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_0014061a:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(iStack_30 != 0 && iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x14065a;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x140674;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x140686;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x1406c6;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x1406dc;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1406e6;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001406ee;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_001406ee:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x14070e;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x140720;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00140728;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00140728:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = iStack_30 == 0;
        if (!bVar10) {
          *(undefined4 *)((int)puVar6 + -4) = 0x140754;
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar6 + -4) = 0x140772;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x14078c;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else {
    if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
      return errDomain;
    }
    pBStack_14 = local_10->leftData;
    uStack_20 = local_10->leftIndex;
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = iVar4 == 0;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x1408d4;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x1408ea;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1408f4;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001408fc;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_001408fc:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x14091c;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x14092e;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00140936;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00140936:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        *(undefined4 *)((int)puVar6 + -4) = 0x14095c;
        iVar4 = GetBit(pBStack_14,uStack_20);
        iStack_38 = (int)(short)(iVar4 != 0 && iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x140980;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x1409a6;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      if ((int)(pBStack_14->bounds).bottom * (int)(pBStack_14->bounds).right == iStack_2c) {
        bVar10 = false;
        if ((uStack_20 == 0 && uStack_24 == 0) && uStack_28 == 0) {
          bVar10 = local_10->leftStep == 1;
        }
        bVar11 = false;
        if (bVar10) {
          bVar11 = local_10->rightStep == 1;
        }
        bVar10 = false;
        if (bVar11) {
          bVar10 = local_10->unknown0C == 1;
        }
        if (bVar10) {
          iStack_38 = (int)pBStack_14->rowBytes >> 1;
          iStack_38 = LMULS((int)(pBStack_14->bounds).bottom,iStack_38);
          pBStack_14 = pBStack_14 + 1;
          pBStack_18 = pBStack_18 + 1;
          pBStack_1c = pBStack_1c + 1;
          while (iStack_38 = iStack_38 + -1, iStack_38 != -1) {
            *(ushort *)&pBStack_1c->baseAddr =
                 *(ushort *)&pBStack_18->baseAddr & *(ushort *)&pBStack_14->baseAddr;
            pBStack_14 = (BitMap *)((int)&pBStack_14->baseAddr + 2);
            pBStack_18 = (BitMap *)((int)&pBStack_18->baseAddr + 2);
            pBStack_1c = (BitMap *)((int)&pBStack_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = iVar4 == 0;
        if (!bVar10) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        uStack_24 = local_10->rightStep + uStack_24;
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
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  extended80 *peVar7;
  extended80 *peVar8;
  extended80 *peVar9;
  extended80 *peVar10;
  extended80 *peVar11;
  char cVar12;
  bool bVar13;
  bool bVar14;
  char cVar15;
  extended80 local_62;
  extended80 aeStack_58 [3];
  undefined4 uStack_3a;
  undefined4 uStack_36;
  undefined2 uStack_32;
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
  iVar3 = (int)gCurTask;
  uStack_3a = *(undefined4 *)&gTasks[iVar3].quadCT;
  uStack_36 = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
  uStack_32 = (undefined2)gTasks[iVar3].quadCT.mantissa;
  local_2c = args->count;
  if ((args->resultType != 0xd) && (args->resultType != 0xe)) {
    return errDomain;
  }
  local_1c = args->dst;
  local_28 = args->dstIndex;
  iVar3 = args->leftType;
  local_10 = args;
  if (iVar3 == 1) {
    local_14 = (BitMap *)(args->leftIndex + (int)args->leftData);
    if (args->rightType != 1) {
      return errDomain;
    }
    local_18 = (BitMap *)(args->rightIndex + (int)args->rightData);
    SetBit(local_1c,local_28,(int)(short)(*(char *)local_14 == *(char *)local_18));
  }
  else if (iVar3 == 2) {
    local_14 = (BitMap *)(args->leftIndex * 4 + (int)args->leftData);
    iVar3 = args->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        SetBit(local_1c,local_28,(int)(short)(*(int *)local_14 <= *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      iVar3 = LMULS(10,args->rightIndex);
      peVar7 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_18->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        *(undefined4 **)((int)peVar7 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar7 + -8) = &local_62;
        *(undefined2 *)((int)peVar7 + -10) = 0;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x140d42;
        local_2c = local_2c + -1;
        piVar5 = (int *)_Pack4();
        iVar3 = *piVar5;
        *(undefined4 *)((int)peVar7 + -0xe) = 0x140d4c;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar7 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar7 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar7 + -0x14) = 10;
        cVar12 = '\0';
        cVar15 = '\0';
        *(undefined4 *)((int)peVar7 + -0x18) = 0x140d58;
        _Pack4();
        local_30 = (int)(short)(cVar15 == cVar12);
        *(undefined4 *)((int)peVar7 + -0x18) = 0x140d74;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar7 + -0x18) = 0x140d9c;
        iVar3 = LMULS(10,iVar3);
        peVar7 = (extended80 *)((int)peVar7 + -0x14);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = args->rightData;
      local_24 = args->rightIndex;
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = GetBit(local_18,local_24);
        SetBit(local_1c,local_28,(int)(short)(*(int *)local_14 <= iVar3));
        local_28 = local_10->unknown0C + local_28;
        local_14 = (BitMap *)((int)local_14 + local_10->leftStep * 4);
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  else if (iVar3 == 3) {
    frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
    iVar3 = LMULS(10,args->leftIndex);
    pSVar2 = local_10;
    peVar8 = &local_62;
    peVar10 = &local_62;
    local_14 = (BitMap *)(iVar3 + (int)args->leftData);
    iVar3 = local_10->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_14->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_14 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_14 + 8);
        *(undefined4 **)((int)peVar8 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar8 + -8) = &local_62;
        *(undefined2 *)((int)peVar8 + -10) = 0;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x140ec0;
        local_2c = local_2c + -1;
        _Pack4();
        iVar3 = *(int *)local_18;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x140ece;
        _L2X(iVar3,aeStack_58);
        *(extended80 **)((int)peVar8 + -0xe) = aeStack_58;
        *(extended80 **)((int)peVar8 + -0x12) = &local_62;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        bVar13 = false;
        bVar14 = false;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x140eda;
        _Pack4();
        local_30 = (int)(short)(bVar14 || bVar13);
        *(undefined4 *)((int)peVar8 + -0x18) = 0x140ef6;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar8 + -0x18) = 0x140f10;
        iVar3 = LMULS(10,iVar3);
        peVar8 = (extended80 *)((int)peVar8 + -0x14);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      iVar3 = LMULS(10,local_10->rightIndex);
      peVar9 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)pSVar2->rightData);
      while (local_2c != 0) {
        local_62._0_4_ = local_18->baseAddr;
        local_62.mantissa._2_4_ = *(undefined4 *)((int)local_18 + 4);
        local_62.mantissa._6_2_ = *(undefined2 *)((int)local_18 + 8);
        *(undefined4 **)((int)peVar9 + -4) = &uStack_3a;
        *(extended80 **)((int)peVar9 + -8) = &local_62;
        *(undefined2 *)((int)peVar9 + -10) = 0;
        *(undefined4 *)((int)peVar9 + -0xe) = 0x140f7a;
        local_2c = local_2c + -1;
        uVar6 = _Pack4();
        *(extended80 **)((int)peVar9 + -0xe) = &local_62;
        *(undefined4 *)((int)peVar9 + -0x12) = uVar6;
        *(undefined2 *)((int)peVar9 + -0x14) = 10;
        bVar13 = false;
        bVar14 = false;
        *(undefined4 *)((int)peVar9 + -0x18) = 0x140f86;
        _Pack4();
        local_30 = (int)(short)(bVar14 || bVar13);
        *(undefined4 *)((int)peVar9 + -0x18) = 0x140fa2;
        SetBit(local_1c,local_28,local_30);
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar9 + -0x18) = 0x140fbc;
        iVar3 = LMULS(10,iVar3);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar9 + -0x18) = 0x140fce;
        iVar3 = LMULS(10,iVar3);
        peVar9 = (extended80 *)((int)peVar9 + -0x14);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = local_10->rightData;
      local_24 = local_10->rightIndex;
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar10 + -4) = 0x14100a;
        iVar3 = GetBit(local_18,local_24);
        pBVar1 = local_14;
        *(undefined4 *)((int)peVar10 + -4) = 0x141018;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar10 + -4) = &local_62;
        *(BitMap **)((int)peVar10 + -8) = pBVar1;
        *(undefined2 *)((int)peVar10 + -10) = 10;
        bVar13 = false;
        bVar14 = false;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x141022;
        _Pack4();
        *(undefined4 *)((int)peVar10 + -0xe) = 0x141038;
        SetBit(local_1c,local_28,(int)(short)(bVar14 || bVar13));
        local_28 = local_10->unknown0C + local_28;
        iVar3 = local_10->leftStep;
        *(undefined4 *)((int)peVar10 + -0xe) = 0x141052;
        iVar3 = LMULS(10,iVar3);
        peVar10 = (extended80 *)((int)peVar10 + -10);
        local_14 = (BitMap *)(iVar3 + (int)local_14);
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
    iVar3 = args->rightType;
    if (iVar3 == 2) {
      local_18 = (BitMap *)(args->rightIndex * 4 + (int)args->rightData);
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = GetBit(local_14,local_20);
        SetBit(local_1c,local_28,(int)(short)(iVar3 <= *(int *)local_18));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_18 = (BitMap *)((int)local_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar3 == 3) {
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      iVar3 = LMULS(10,args->rightIndex);
      peVar11 = &local_62;
      local_18 = (BitMap *)(iVar3 + (int)args->rightData);
      while (local_2c = local_2c + -1, local_2c != -1) {
        *(undefined4 *)((int)peVar11 + -4) = 0x14116c;
        iVar3 = GetBit(local_14,local_20);
        pBVar1 = local_18;
        *(undefined4 *)((int)peVar11 + -4) = 0x14117a;
        _L2X(iVar3,&local_62);
        *(extended80 **)((int)peVar11 + -4) = &local_62;
        *(BitMap **)((int)peVar11 + -8) = pBVar1;
        *(undefined2 *)((int)peVar11 + -10) = 10;
        cVar12 = '\0';
        cVar15 = '\0';
        *(undefined4 *)((int)peVar11 + -0xe) = 0x141184;
        _Pack4();
        *(undefined4 *)((int)peVar11 + -0xe) = 0x14119a;
        SetBit(local_1c,local_28,(int)(short)(cVar15 == cVar12));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        iVar3 = local_10->rightStep;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x1411c0;
        iVar3 = LMULS(10,iVar3);
        peVar11 = (extended80 *)((int)peVar11 + -10);
        local_18 = (BitMap *)(iVar3 + (int)local_18);
      }
    }
    else {
      if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
        return errDomain;
      }
      local_18 = args->rightData;
      local_24 = args->rightIndex;
      if ((int)(local_14->bounds).bottom * (int)(local_14->bounds).right == local_2c) {
        bVar13 = false;
        if ((local_20 == 0 && local_24 == 0) && local_28 == 0) {
          bVar13 = args->leftStep == 1;
        }
        bVar14 = false;
        if (bVar13) {
          bVar14 = args->rightStep == 1;
        }
        bVar13 = false;
        if (bVar14) {
          bVar13 = args->unknown0C == 1;
        }
        if (bVar13) {
          local_30 = (int)local_14->rowBytes >> 1;
          frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
          local_30 = LMULS((int)(local_14->bounds).bottom,local_30);
          local_14 = local_14 + 1;
          local_18 = local_18 + 1;
          local_1c = local_1c + 1;
          while (local_30 = local_30 + -1, local_30 != -1) {
            *(ushort *)&local_1c->baseAddr =
                 ~(~*(ushort *)&local_18->baseAddr & *(ushort *)&local_14->baseAddr);
            local_14 = (BitMap *)((int)&local_14->baseAddr + 2);
            local_18 = (BitMap *)((int)&local_18->baseAddr + 2);
            local_1c = (BitMap *)((int)&local_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      frameMarker = (undefined *)((int)&aeStack_58[8].mantissa + 2);
      SetWatchCursor();
      while (local_2c = local_2c + -1, local_2c != -1) {
        iVar3 = GetBit(local_18,local_24);
        iVar4 = GetBit(local_14,local_20);
        SetBit(local_1c,local_28,(int)(short)(iVar4 <= iVar3));
        local_28 = local_10->unknown0C + local_28;
        local_20 = local_10->leftStep + local_20;
        local_24 = local_10->rightStep + local_24;
      }
    }
  }
  return errNone;
}


// ==== ScalarNand @ 001413ae  size 3014  callers: ScalarNand

/* ⍲ [high; B_objects] */

APLError __consulair ScalarNand(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined2 *puVar7;
  undefined1 *puVar8;
  char cVar9;
  bool bVar10;
  bool bVar11;
  char cVar12;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 local_7e [4];
  extended80 eStack_56;
  extended80 eStack_4c;
  extended80 eStack_42;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  BitMap *pBStack_1c;
  BitMap *pBStack_18;
  BitMap *pBStack_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&local_7e[0xc].mantissa;
  savedA5 = &A5;
  iVar4 = (int)gCurTask;
  eStack_42._0_4_ = *(undefined4 *)&gTasks[iVar4].quadCT;
  eStack_42.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar4].quadCT.mantissa + 2);
  eStack_42.mantissa._6_2_ = (undefined2)gTasks[iVar4].quadCT.mantissa;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &eStack_42;
  peStack_86 = local_7e;
  local_88 = 2;
  peStack_8c = (extended80 *)0x1413f8;
  local_10 = args;
  _Pack4();
  eStack_4c._0_4_ = local_7e[0]._0_4_;
  eStack_4c.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_4c.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &eStack_42;
  peStack_90 = local_7e;
  uStack_92 = 0;
  _Pack4();
  pSVar2 = local_10;
  eStack_56._0_4_ = local_7e[0]._0_4_;
  eStack_56.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_56.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  iStack_2c = local_10->count;
  if ((local_10->resultType != 0xd) && (local_10->resultType != 0xe)) {
    return errDomain;
  }
  pBStack_1c = local_10->dst;
  uStack_28 = local_10->dstIndex;
  iVar4 = local_10->leftType;
  if (iVar4 == 2) {
    pBStack_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_14 == 0;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x1415aa;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x1415c0;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1415ca;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001415d2;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_001415d2:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1415f2;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x141604;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_0014160c;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_0014160c:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(*(int *)pBStack_14 != 0 && iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x141656;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x14167e;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_14 == 0;
        if (!bVar10) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else if (iVar4 == 3) {
    iVar4 = LMULS(10,local_10->leftIndex);
    pSVar3 = local_10;
    puVar7 = &uStack_92;
    puVar6 = &uStack_92;
    pBStack_14 = (BitMap *)(iVar4 + (int)pSVar2->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar7 + -4) = &eStack_42;
        *(BitMap **)((int)puVar7 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar7 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar7 + -0xe) = 0x1417c2;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar7 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar7 + -0xe) = 0x1417d8;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar7 + -0xe) = local_7e;
          *(BitMap **)((int)puVar7 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar7 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar7 + -0x18) = 0x1417e2;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001417ea;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
        }
        else {
LAB_001417ea:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar7 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x14180a;
          _Pack4();
          puVar7 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x14181c;
            _Pack4();
            puVar7 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00141824;
            bVar10 = true;
            puVar7 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00141824:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = iStack_30 == 0;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar7 + -4) = 0x14188a;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar7 + -4) = 0x1418a4;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar3->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x1418fa;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x141910;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x14191a;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00141922;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_00141922:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar8 = puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x141942;
          _Pack4();
          puVar8 = puVar5 + -10;
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x141954;
            _Pack4();
            puVar8 = puVar5 + -0x14;
            if (bVar10 || cVar12 != cVar9) goto LAB_0014195c;
            bVar10 = true;
            puVar8 = puVar5 + -0x14;
          }
          else {
LAB_0014195c:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        *(extended80 **)(puVar8 + -4) = &eStack_42;
        *(BitMap **)(puVar8 + -8) = pBStack_18;
        *(undefined2 *)(puVar8 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)(puVar8 + -0xe) = 0x141986;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = puVar8 + -10;
        if (bVar10) {
          *(undefined4 *)(puVar8 + -0xe) = 0x14199c;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)(puVar8 + -0xe) = local_7e;
          *(BitMap **)(puVar8 + -0x12) = pBVar1;
          *(undefined2 *)(puVar8 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)(puVar8 + -0x18) = 0x1419a6;
          _Pack4();
          puVar5 = puVar8 + -0x14;
          if (bVar10 || cVar12 != cVar9) goto LAB_001419ae;
          bVar10 = true;
          puVar5 = puVar8 + -0x14;
        }
        else {
LAB_001419ae:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1419ce;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x1419e0;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_001419e8;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_001419e8:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(iStack_30 != 0 && iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x141a30;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x141a4a;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x141a5c;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x141a9c;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x141ab2;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x141abc;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00141ac4;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_00141ac4:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x141ae4;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x141af6;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00141afe;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00141afe:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = iStack_30 == 0;
        if (!bVar10) {
          *(undefined4 *)((int)puVar6 + -4) = 0x141b2a;
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar6 + -4) = 0x141b50;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x141b6a;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else {
    if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
      return errDomain;
    }
    pBStack_14 = local_10->leftData;
    uStack_20 = local_10->leftIndex;
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = iVar4 == 0;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x141cba;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x141cd0;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x141cda;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00141ce2;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_00141ce2:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x141d02;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x141d14;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00141d1c;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00141d1c:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        *(undefined4 *)((int)puVar6 + -4) = 0x141d42;
        iVar4 = GetBit(pBStack_14,uStack_20);
        iStack_38 = (int)(short)(iVar4 != 0 && iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x141d6e;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x141d94;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      if ((int)(pBStack_14->bounds).bottom * (int)(pBStack_14->bounds).right == iStack_2c) {
        bVar10 = false;
        if ((uStack_20 == 0 && uStack_24 == 0) && uStack_28 == 0) {
          bVar10 = local_10->leftStep == 1;
        }
        bVar11 = false;
        if (bVar10) {
          bVar11 = local_10->rightStep == 1;
        }
        bVar10 = false;
        if (bVar11) {
          bVar10 = local_10->unknown0C == 1;
        }
        if (bVar10) {
          iStack_38 = (int)pBStack_14->rowBytes >> 1;
          iStack_38 = LMULS((int)(pBStack_14->bounds).bottom,iStack_38);
          pBStack_14 = pBStack_14 + 1;
          pBStack_18 = pBStack_18 + 1;
          pBStack_1c = pBStack_1c + 1;
          while (iStack_38 = iStack_38 + -1, iStack_38 != -1) {
            *(ushort *)&pBStack_1c->baseAddr =
                 ~(*(ushort *)&pBStack_18->baseAddr & *(ushort *)&pBStack_14->baseAddr);
            pBStack_14 = (BitMap *)((int)&pBStack_14->baseAddr + 2);
            pBStack_18 = (BitMap *)((int)&pBStack_18->baseAddr + 2);
            pBStack_1c = (BitMap *)((int)&pBStack_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = iVar4 == 0;
        if (!bVar10) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  return errNone;
}


// ==== ScalarNor @ 00141f88  size 3014  callers: ScalarNor

/* ⍱ [high; B_objects] */

APLError __consulair ScalarNor(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined2 *puVar7;
  undefined1 *puVar8;
  char cVar9;
  bool bVar10;
  bool bVar11;
  char cVar12;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 local_7e [4];
  extended80 eStack_56;
  extended80 eStack_4c;
  extended80 eStack_42;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  BitMap *pBStack_1c;
  BitMap *pBStack_18;
  BitMap *pBStack_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&local_7e[0xc].mantissa;
  savedA5 = &A5;
  iVar4 = (int)gCurTask;
  eStack_42._0_4_ = *(undefined4 *)&gTasks[iVar4].quadCT;
  eStack_42.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar4].quadCT.mantissa + 2);
  eStack_42.mantissa._6_2_ = (undefined2)gTasks[iVar4].quadCT.mantissa;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &eStack_42;
  peStack_86 = local_7e;
  local_88 = 2;
  peStack_8c = (extended80 *)0x141fd2;
  local_10 = args;
  _Pack4();
  eStack_4c._0_4_ = local_7e[0]._0_4_;
  eStack_4c.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_4c.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &eStack_42;
  peStack_90 = local_7e;
  uStack_92 = 0;
  _Pack4();
  pSVar2 = local_10;
  eStack_56._0_4_ = local_7e[0]._0_4_;
  eStack_56.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_56.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  iStack_2c = local_10->count;
  if ((local_10->resultType != 0xd) && (local_10->resultType != 0xe)) {
    return errDomain;
  }
  pBStack_1c = local_10->dst;
  uStack_28 = local_10->dstIndex;
  iVar4 = local_10->leftType;
  if (iVar4 == 2) {
    pBStack_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = false;
        if (*(int *)pBStack_14 == 0) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x142184;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x14219a;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1421a4;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001421ac;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_001421ac:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1421cc;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x1421de;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_001421e6;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_001421e6:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(*(int *)pBStack_14 != 0 || iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x142230;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x142258;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = false;
        if (*(int *)pBStack_14 == 0) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else if (iVar4 == 3) {
    iVar4 = LMULS(10,local_10->leftIndex);
    pSVar3 = local_10;
    puVar7 = &uStack_92;
    puVar6 = &uStack_92;
    pBStack_14 = (BitMap *)(iVar4 + (int)pSVar2->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar7 + -4) = &eStack_42;
        *(BitMap **)((int)puVar7 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar7 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar7 + -0xe) = 0x14239c;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar7 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar7 + -0xe) = 0x1423b2;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar7 + -0xe) = local_7e;
          *(BitMap **)((int)puVar7 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar7 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar7 + -0x18) = 0x1423bc;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001423c4;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
        }
        else {
LAB_001423c4:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar7 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1423e4;
          _Pack4();
          puVar7 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x1423f6;
            _Pack4();
            puVar7 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_001423fe;
            bVar10 = true;
            puVar7 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_001423fe:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = false;
        if (iStack_30 == 0) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar7 + -4) = 0x142464;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar7 + -4) = 0x14247e;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar3->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x1424d4;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x1424ea;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1424f4;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001424fc;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_001424fc:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar8 = puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x14251c;
          _Pack4();
          puVar8 = puVar5 + -10;
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x14252e;
            _Pack4();
            puVar8 = puVar5 + -0x14;
            if (bVar10 || cVar12 != cVar9) goto LAB_00142536;
            bVar10 = true;
            puVar8 = puVar5 + -0x14;
          }
          else {
LAB_00142536:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        *(extended80 **)(puVar8 + -4) = &eStack_42;
        *(BitMap **)(puVar8 + -8) = pBStack_18;
        *(undefined2 *)(puVar8 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)(puVar8 + -0xe) = 0x142560;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = puVar8 + -10;
        if (bVar10) {
          *(undefined4 *)(puVar8 + -0xe) = 0x142576;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)(puVar8 + -0xe) = local_7e;
          *(BitMap **)(puVar8 + -0x12) = pBVar1;
          *(undefined2 *)(puVar8 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)(puVar8 + -0x18) = 0x142580;
          _Pack4();
          puVar5 = puVar8 + -0x14;
          if (bVar10 || cVar12 != cVar9) goto LAB_00142588;
          bVar10 = true;
          puVar5 = puVar8 + -0x14;
        }
        else {
LAB_00142588:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1425a8;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x1425ba;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_001425c2;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_001425c2:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(iStack_30 != 0 || iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x14260a;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x142624;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x142636;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x142676;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x14268c;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x142696;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_0014269e;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_0014269e:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1426be;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x1426d0;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_001426d8;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_001426d8:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = false;
        if (iStack_30 == 0) {
          *(undefined4 *)((int)puVar6 + -4) = 0x142704;
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar6 + -4) = 0x14272a;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x142744;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else {
    if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
      return errDomain;
    }
    pBStack_14 = local_10->leftData;
    uStack_20 = local_10->leftIndex;
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = false;
        if (iVar4 == 0) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x142894;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x1428aa;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1428b4;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001428bc;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_001428bc:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1428dc;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x1428ee;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_001428f6;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_001428f6:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        *(undefined4 *)((int)puVar6 + -4) = 0x14291c;
        iVar4 = GetBit(pBStack_14,uStack_20);
        iStack_38 = (int)(short)(iVar4 != 0 || iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x142948;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x14296e;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      if ((int)(pBStack_14->bounds).bottom * (int)(pBStack_14->bounds).right == iStack_2c) {
        bVar10 = false;
        if ((uStack_20 == 0 && uStack_24 == 0) && uStack_28 == 0) {
          bVar10 = local_10->leftStep == 1;
        }
        bVar11 = false;
        if (bVar10) {
          bVar11 = local_10->rightStep == 1;
        }
        bVar10 = false;
        if (bVar11) {
          bVar10 = local_10->unknown0C == 1;
        }
        if (bVar10) {
          iStack_38 = (int)pBStack_14->rowBytes >> 1;
          iStack_38 = LMULS((int)(pBStack_14->bounds).bottom,iStack_38);
          pBStack_14 = pBStack_14 + 1;
          pBStack_18 = pBStack_18 + 1;
          pBStack_1c = pBStack_1c + 1;
          while (iStack_38 = iStack_38 + -1, iStack_38 != -1) {
            *(ushort *)&pBStack_1c->baseAddr =
                 ~(*(ushort *)&pBStack_18->baseAddr | *(ushort *)&pBStack_14->baseAddr);
            pBStack_14 = (BitMap *)((int)&pBStack_14->baseAddr + 2);
            pBStack_18 = (BitMap *)((int)&pBStack_18->baseAddr + 2);
            pBStack_1c = (BitMap *)((int)&pBStack_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = false;
        if (iVar4 == 0) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,(int)(short)(iStack_38 == 0));
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  return errNone;
}


// ==== ScalarOr @ 00142b62  size 2940  callers: ScalarOr

/* ∨ [high; B_objects] */

APLError __consulair ScalarOr(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined2 *puVar7;
  undefined1 *puVar8;
  char cVar9;
  bool bVar10;
  bool bVar11;
  char cVar12;
  undefined2 uStack_92;
  extended80 *peStack_90;
  extended80 *peStack_8c;
  undefined2 local_88;
  extended80 *peStack_86;
  extended80 *peStack_82;
  extended80 local_7e [4];
  extended80 eStack_56;
  extended80 eStack_4c;
  extended80 eStack_42;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  BitMap *pBStack_1c;
  BitMap *pBStack_18;
  BitMap *pBStack_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&local_7e[0xc].mantissa;
  savedA5 = &A5;
  iVar4 = (int)gCurTask;
  eStack_42._0_4_ = *(undefined4 *)&gTasks[iVar4].quadCT;
  eStack_42.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar4].quadCT.mantissa + 2);
  eStack_42.mantissa._6_2_ = (undefined2)gTasks[iVar4].quadCT.mantissa;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_82 = &eStack_42;
  peStack_86 = local_7e;
  local_88 = 2;
  peStack_8c = (extended80 *)0x142bac;
  local_10 = args;
  _Pack4();
  eStack_4c._0_4_ = local_7e[0]._0_4_;
  eStack_4c.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_4c.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  local_7e[0]._0_4_ = kOneX_143BB6._0_4_;
  local_7e[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
  local_7e[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
  peStack_8c = &eStack_42;
  peStack_90 = local_7e;
  uStack_92 = 0;
  _Pack4();
  pSVar2 = local_10;
  eStack_56._0_4_ = local_7e[0]._0_4_;
  eStack_56.mantissa._2_4_ = local_7e[0].mantissa._2_4_;
  eStack_56.mantissa._6_2_ = local_7e[0].mantissa._6_2_;
  iStack_2c = local_10->count;
  if ((local_10->resultType != 0xd) && (local_10->resultType != 0xe)) {
    return errDomain;
  }
  pBStack_1c = local_10->dst;
  uStack_28 = local_10->dstIndex;
  iVar4 = local_10->leftType;
  if (iVar4 == 2) {
    pBStack_14 = (BitMap *)(local_10->leftIndex * 4 + (int)local_10->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = false;
        if (*(int *)pBStack_14 == 0) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x142d56;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x142d6c;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x142d76;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00142d7e;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_00142d7e:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x142d9e;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x142db0;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00142db8;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00142db8:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(*(int *)pBStack_14 != 0 || iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x142dfa;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x142e22;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_14 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_14 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = false;
        if (*(int *)pBStack_14 == 0) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        pBStack_14 = (BitMap *)((int)pBStack_14 + local_10->leftStep * 4);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else if (iVar4 == 3) {
    iVar4 = LMULS(10,local_10->leftIndex);
    pSVar3 = local_10;
    puVar7 = &uStack_92;
    puVar6 = &uStack_92;
    pBStack_14 = (BitMap *)(iVar4 + (int)pSVar2->leftData);
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar7 + -4) = &eStack_42;
        *(BitMap **)((int)puVar7 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar7 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar7 + -0xe) = 0x142f5e;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar7 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar7 + -0xe) = 0x142f74;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar7 + -0xe) = local_7e;
          *(BitMap **)((int)puVar7 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar7 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar7 + -0x18) = 0x142f7e;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00142f86;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar7 + -0x14);
        }
        else {
LAB_00142f86:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar7 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x142fa6;
          _Pack4();
          puVar7 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x142fb8;
            _Pack4();
            puVar7 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00142fc0;
            bVar10 = true;
            puVar7 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00142fc0:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        bVar10 = false;
        if (iStack_30 == 0) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar7 + -4) = 0x14301e;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar7 + -4) = 0x143038;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar3->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x14308e;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x1430a4;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1430ae;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_001430b6;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_001430b6:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar8 = puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x1430d6;
          _Pack4();
          puVar8 = puVar5 + -10;
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x1430e8;
            _Pack4();
            puVar8 = puVar5 + -0x14;
            if (bVar10 || cVar12 != cVar9) goto LAB_001430f0;
            bVar10 = true;
            puVar8 = puVar5 + -0x14;
          }
          else {
LAB_001430f0:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        *(extended80 **)(puVar8 + -4) = &eStack_42;
        *(BitMap **)(puVar8 + -8) = pBStack_18;
        *(undefined2 *)(puVar8 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)(puVar8 + -0xe) = 0x14311a;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = puVar8 + -10;
        if (bVar10) {
          *(undefined4 *)(puVar8 + -0xe) = 0x143130;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)(puVar8 + -0xe) = local_7e;
          *(BitMap **)(puVar8 + -0x12) = pBVar1;
          *(undefined2 *)(puVar8 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)(puVar8 + -0x18) = 0x14313a;
          _Pack4();
          puVar5 = puVar8 + -0x14;
          if (bVar10 || cVar12 != cVar9) goto LAB_00143142;
          bVar10 = true;
          puVar5 = puVar8 + -0x14;
        }
        else {
LAB_00143142:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x143162;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x143174;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_0014317c;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_0014317c:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        iStack_38 = (int)(short)(iStack_30 != 0 || iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x1431bc;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x1431d6;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x1431e8;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_14;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x143228;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_14;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x14323e;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x143248;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_00143250;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_00143250:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_30 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_14;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x143270;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_14;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x143282;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_0014328a;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_0014328a:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_30 = 1;
        }
        bVar10 = false;
        if (iStack_30 == 0) {
          *(undefined4 *)((int)puVar6 + -4) = 0x1432b6;
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        *(undefined4 *)((int)puVar6 + -4) = 0x1432d4;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        iVar4 = local_10->leftStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x1432ee;
        iVar4 = LMULS(10,iVar4);
        pBStack_14 = (BitMap *)(iVar4 + (int)pBStack_14);
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  else {
    if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
      return errDomain;
    }
    pBStack_14 = local_10->leftData;
    uStack_20 = local_10->leftIndex;
    iVar4 = local_10->rightType;
    if (iVar4 == 2) {
      pBStack_18 = (BitMap *)(local_10->rightIndex * 4 + (int)local_10->rightData);
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        bVar10 = *(int *)pBStack_18 == 1;
        if (!bVar10) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        if (!bVar10) {
          return errDomain;
        }
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = false;
        if (iVar4 == 0) {
          bVar10 = *(int *)pBStack_18 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        pBStack_18 = (BitMap *)((int)pBStack_18 + local_10->rightStep * 4);
      }
    }
    else if (iVar4 == 3) {
      iVar4 = LMULS(10,local_10->rightIndex);
      puVar6 = &uStack_92;
      pBStack_18 = (BitMap *)(iVar4 + (int)pSVar2->rightData);
      while (iStack_2c != 0) {
        *(extended80 **)((int)puVar6 + -4) = &eStack_42;
        *(BitMap **)((int)puVar6 + -8) = pBStack_18;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar10 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x143436;
        iStack_2c = iStack_2c + -1;
        _Pack4();
        pBVar1 = pBStack_18;
        puVar5 = (undefined1 *)((int)puVar6 + -10);
        if (bVar10) {
          *(undefined4 *)((int)puVar6 + -0xe) = 0x14344c;
          _NEGX(&eStack_42,local_7e);
          *(extended80 **)((int)puVar6 + -0xe) = local_7e;
          *(BitMap **)((int)puVar6 + -0x12) = pBVar1;
          *(undefined2 *)((int)puVar6 + -0x14) = 10;
          cVar9 = '\0';
          bVar10 = false;
          cVar12 = '\0';
          *(undefined4 *)((int)puVar6 + -0x18) = 0x143456;
          _Pack4();
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
          if (bVar10 || cVar12 != cVar9) goto LAB_0014345e;
          bVar10 = true;
          puVar5 = (undefined1 *)((int)puVar6 + -0x14);
        }
        else {
LAB_0014345e:
          bVar10 = false;
        }
        if (bVar10) {
          iStack_34 = 0;
          puVar6 = (undefined2 *)puVar5;
        }
        else {
          *(extended80 **)(puVar5 + -4) = &eStack_56;
          *(BitMap **)(puVar5 + -8) = pBStack_18;
          *(undefined2 *)(puVar5 + -10) = 10;
          bVar10 = false;
          *(undefined4 *)(puVar5 + -0xe) = 0x14347e;
          _Pack4();
          puVar6 = (undefined2 *)(puVar5 + -10);
          if (bVar10) {
            *(extended80 **)(puVar5 + -0xe) = &eStack_4c;
            *(BitMap **)(puVar5 + -0x12) = pBStack_18;
            *(undefined2 *)(puVar5 + -0x14) = 10;
            cVar9 = '\0';
            bVar10 = false;
            cVar12 = '\0';
            *(undefined4 *)(puVar5 + -0x18) = 0x143490;
            _Pack4();
            puVar6 = (undefined2 *)(puVar5 + -0x14);
            if (bVar10 || cVar12 != cVar9) goto LAB_00143498;
            bVar10 = true;
            puVar6 = (undefined2 *)(puVar5 + -0x14);
          }
          else {
LAB_00143498:
            bVar10 = false;
          }
          if (!bVar10) {
            return errDomain;
          }
          iStack_34 = 1;
        }
        *(undefined4 *)((int)puVar6 + -4) = 0x1434be;
        iVar4 = GetBit(pBStack_14,uStack_20);
        iStack_38 = (int)(short)(iVar4 != 0 || iStack_34 != 0);
        *(undefined4 *)((int)puVar6 + -4) = 0x1434e2;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        iVar4 = local_10->rightStep;
        *(undefined4 *)((int)puVar6 + -4) = 0x143508;
        iVar4 = LMULS(10,iVar4);
        pBStack_18 = (BitMap *)(iVar4 + (int)pBStack_18);
      }
    }
    else {
      if ((iVar4 != 0xd) && (iVar4 != 0xe)) {
        return errDomain;
      }
      pBStack_18 = local_10->rightData;
      uStack_24 = local_10->rightIndex;
      if ((int)(pBStack_14->bounds).bottom * (int)(pBStack_14->bounds).right == iStack_2c) {
        bVar10 = false;
        if ((uStack_20 == 0 && uStack_24 == 0) && uStack_28 == 0) {
          bVar10 = local_10->leftStep == 1;
        }
        bVar11 = false;
        if (bVar10) {
          bVar11 = local_10->rightStep == 1;
        }
        bVar10 = false;
        if (bVar11) {
          bVar10 = local_10->unknown0C == 1;
        }
        if (bVar10) {
          iStack_38 = (int)pBStack_14->rowBytes >> 1;
          iStack_38 = LMULS((int)(pBStack_14->bounds).bottom,iStack_38);
          pBStack_14 = pBStack_14 + 1;
          pBStack_18 = pBStack_18 + 1;
          pBStack_1c = pBStack_1c + 1;
          while (iStack_38 = iStack_38 + -1, iStack_38 != -1) {
            *(ushort *)&pBStack_1c->baseAddr =
                 *(ushort *)&pBStack_18->baseAddr | *(ushort *)&pBStack_14->baseAddr;
            pBStack_14 = (BitMap *)((int)&pBStack_14->baseAddr + 2);
            pBStack_18 = (BitMap *)((int)&pBStack_18->baseAddr + 2);
            pBStack_1c = (BitMap *)((int)&pBStack_1c->baseAddr + 2);
          }
          return errNone;
        }
      }
      SetWatchCursor();
      while (iStack_2c = iStack_2c + -1, iStack_2c != -1) {
        iVar4 = GetBit(pBStack_14,uStack_20);
        bVar10 = false;
        if (iVar4 == 0) {
          iVar4 = GetBit(pBStack_18,uStack_24);
          bVar10 = iVar4 == 0;
        }
        iStack_38 = (int)(short)!bVar10;
        SetBit(pBStack_1c,uStack_28,iStack_38);
        uStack_28 = local_10->unknown0C + uStack_28;
        uStack_20 = local_10->leftStep + uStack_20;
        uStack_24 = local_10->rightStep + uStack_24;
      }
    }
  }
  return errNone;
}


// ==== PrimMonadicNot @ 001436f2  size 1216  callers: PrimMonadicNot

/* ~B [high; B_objects] */

APLError __consulair PrimMonadicNot(void)

{
  APLValue *pAVar1;
  APLType AVar2;
  int iVar3;
  APLValueHandle ppAVar4;
  byte bVar6;
  byte bVar7;
  APLError AVar5;
  extended80 *peVar8;
  undefined1 *puVar9;
  extended80 *peVar10;
  char cVar11;
  char cVar12;
  bool bVar13;
  extended80 aeStack_6c [4];
  uint uStack_44;
  uint uStack_40;
  undefined2 uStack_3c;
  extended80 eStack_3a;
  BitMap *pBStack_30;
  uint *puStack_2c;
  uint local_24;
  uint local_20;
  uint local_1c;
  APLError local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_18 = PeekValue(local_10,0);
  if (local_18 != errNone) {
    return local_18;
  }
  _HLock((Handle)local_10[0]);
  local_1c = ValueCount(local_10[0]);
  local_20 = (uint)(*local_10[0])->rank;
  if (local_20 == 0) {
    gScalarExtent = 1;
  }
  else {
    gScalarExtent = *(int *)(&(*local_10[0])->type + local_20 * 4);
  }
  if (((*local_10[0])->type == tPict) || ((*local_10[0])->type == tPictureBits)) {
    local_24 = 0xe;
  }
  else {
    local_24 = 0xd;
  }
  local_18 = NewValue(&local_14,(char *)0x0,(APLType)local_24,(*local_10[0])->rank,local_1c);
  if (local_18 != errNone) {
    _HUnlock((Handle)local_10[0]);
    return local_18;
  }
  for (local_24 = 0; (int)local_24 < (int)local_20; local_24 = local_24 + 1) {
    (&(*local_14)[1].size)[local_24] = (&(*local_10[0])[1].size)[local_24];
  }
  _HLock((Handle)local_14);
  peVar8 = aeStack_6c;
  peVar10 = aeStack_6c;
  bVar6 = (*local_14)->rank << 2;
  pBStack_30 = (BitMap *)((int)&(*local_14)[1].size + (uint)bVar6);
  local_24 = 0;
  pAVar1 = *local_10[0];
  bVar7 = (*local_10[0])->rank << 2;
  puStack_2c = (uint *)((int)&pAVar1[1].size + (uint)bVar7);
  AVar2 = (*local_10[0])->type;
  if (AVar2 == tInt) {
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      if (*puStack_2c == 0) {
        SetBit(pBStack_30,local_24,1);
      }
      else {
        peVar8 = aeStack_6c;
        if (*puStack_2c != 1) goto LAB_00143b42;
        SetBit(pBStack_30,local_24,0);
      }
      local_24 = local_24 + 1;
      puStack_2c = puStack_2c + 1;
    }
    local_1c = -1;
  }
  else if (AVar2 == tFloat) {
    iVar3 = (int)gCurTask;
    eStack_3a._0_4_ = *(undefined4 *)&gTasks[iVar3].quadCT;
    eStack_3a.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
    eStack_3a.mantissa._6_2_ = (undefined2)gTasks[iVar3].quadCT.mantissa;
    peVar10 = aeStack_6c;
    while (local_1c != 0) {
      uStack_44 = *puStack_2c;
      uStack_40 = puStack_2c[1];
      uStack_3c = *(undefined2 *)(puStack_2c + 2);
      *(extended80 **)((int)peVar10 + -4) = &eStack_3a;
      *(uint **)((int)peVar10 + -8) = &uStack_44;
      *(undefined2 *)((int)peVar10 + -10) = 10;
      bVar13 = false;
      *(undefined4 *)((int)peVar10 + -0xe) = 0x143920;
      local_1c = local_1c - 1;
      _Pack4();
      peVar8 = (extended80 *)((int)peVar10 + -10);
      if (bVar13) {
        *(undefined4 *)((int)peVar10 + -0xe) = 0x14392e;
        _NEGX(&eStack_3a,aeStack_6c);
        *(extended80 **)((int)peVar10 + -0xe) = aeStack_6c;
        *(uint **)((int)peVar10 + -0x12) = &uStack_44;
        *(undefined2 *)((int)peVar10 + -0x14) = 10;
        cVar11 = '\0';
        bVar13 = false;
        cVar12 = '\0';
        *(undefined4 *)((int)peVar10 + -0x18) = 0x14393a;
        _Pack4();
        peVar8 = (extended80 *)((int)peVar10 + -0x14);
        if (bVar13 || cVar12 != cVar11) goto LAB_00143942;
        bVar13 = true;
        peVar8 = (extended80 *)((int)peVar10 + -0x14);
      }
      else {
LAB_00143942:
        bVar13 = false;
      }
      if (bVar13) {
        *(undefined4 *)((int)peVar8 + -4) = 0x143958;
        SetBit(pBStack_30,local_24,1);
      }
      else {
        aeStack_6c[0]._0_4_ = kOneX_143BB6._0_4_;
        aeStack_6c[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
        aeStack_6c[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
        *(extended80 **)((int)peVar8 + -4) = &eStack_3a;
        *(extended80 **)((int)peVar8 + -8) = aeStack_6c;
        *(undefined2 *)((int)peVar8 + -10) = 2;
        *(undefined4 *)((int)peVar8 + -0xe) = 0x14397c;
        _Pack4();
        *(extended80 **)((int)peVar8 + -0xe) = aeStack_6c;
        *(uint **)((int)peVar8 + -0x12) = &uStack_44;
        *(undefined2 *)((int)peVar8 + -0x14) = 10;
        cVar11 = '\0';
        bVar13 = false;
        cVar12 = '\0';
        *(undefined4 *)((int)peVar8 + -0x18) = 0x14398a;
        _Pack4();
        puVar9 = (undefined1 *)((int)peVar8 + -0x14);
        if (bVar13 || cVar12 != cVar11) {
LAB_001439c0:
          bVar13 = false;
          peVar8 = (extended80 *)puVar9;
        }
        else {
          aeStack_6c[0]._0_4_ = kOneX_143BB6._0_4_;
          aeStack_6c[0].mantissa._2_4_ = kOneX_143BB6.mantissa._2_4_;
          aeStack_6c[0].mantissa._6_2_ = kOneX_143BB6.mantissa._6_2_;
          *(extended80 **)((int)peVar8 + -0x18) = &eStack_3a;
          *(extended80 **)((int)peVar8 + -0x1c) = aeStack_6c;
          *(undefined2 *)((int)peVar8 + -0x1e) = 0;
          *(undefined4 *)((int)peVar8 + -0x22) = 0x1439aa;
          _Pack4();
          *(extended80 **)((int)peVar8 + -0x22) = aeStack_6c;
          *(uint **)((int)peVar8 + -0x26) = &uStack_44;
          *(undefined2 *)((int)peVar8 + -0x28) = 10;
          bVar13 = false;
          *(undefined4 *)((int)peVar8 + -0x2c) = 0x1439b8;
          _Pack4();
          puVar9 = (undefined1 *)((int)peVar8 + -0x28);
          if (!bVar13) goto LAB_001439c0;
          bVar13 = true;
          peVar8 = (extended80 *)((int)peVar8 + -0x28);
        }
        if (!bVar13) goto LAB_00143b42;
        *(undefined4 *)((int)peVar8 + -4) = 0x1439d6;
        SetBit(pBStack_30,local_24,0);
      }
      local_24 = local_24 + 1;
      puStack_2c = (uint *)((int)puStack_2c + 10);
      peVar10 = peVar8;
    }
    local_1c = -1;
  }
  else if (AVar2 == tByteBool) {
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      if (*(char *)puStack_2c == '\0') {
        SetBit(pBStack_30,local_24,1);
      }
      else {
        SetBit(pBStack_30,local_24,0);
      }
      local_24 = local_24 + 1;
      puStack_2c = (uint *)((int)puStack_2c + 1);
    }
    local_1c = -1;
    peVar10 = aeStack_6c;
  }
  else if (AVar2 == tPict) {
    local_18 = ObjToPackedBool(local_10);
    peVar8 = aeStack_6c;
    if (local_18 != errNone) goto LAB_00143b4a;
    _HLock((Handle)local_10[0]);
    pAVar1 = *local_10[0];
    bVar6 = (*local_10[0])->rank << 2;
    local_1c = (int)*(short *)(&pAVar1[1].flags + bVar6) *
               (int)*(short *)((int)&pAVar1[1].name + bVar6 + 2) >> 2;
    puStack_2c = (uint *)((int)&pAVar1[1].sysId + (uint)bVar6);
    pBStack_30 = pBStack_30 + 1;
    while (local_1c = local_1c + -1, local_1c != -1) {
      pBStack_30->baseAddr = (Ptr)~*puStack_2c;
      puStack_2c = puStack_2c + 1;
      pBStack_30 = (BitMap *)&pBStack_30->rowBytes;
    }
    DisposeValue(local_10[0]);
    local_10[0] = (APLValueHandle)0x0;
    peVar10 = aeStack_6c;
  }
  else {
    if ((AVar2 != tBits) && (AVar2 != tPictureBits)) {
LAB_00143b42:
      *(undefined4 *)((int)peVar8 + -4) = 0x143b4a;
      DisposeValue(local_14);
LAB_00143b4a:
      *(undefined4 *)((int)peVar8 + -4) = 0x143b50;
      _HUnlock((Handle)local_10[0]);
      return errDomain;
    }
    local_1c = (int)*(short *)(&pAVar1[1].flags + bVar7) *
               (int)*(short *)((int)&pAVar1[1].name + bVar7 + 2) >> 2;
    puStack_2c = (uint *)((int)&pAVar1[1].sysId + (uint)bVar7);
    pBStack_30 = (BitMap *)((int)&(*local_14)[1].sysId + (uint)bVar6);
    while (local_1c = local_1c + -1, local_1c != -1) {
      pBStack_30->baseAddr = (Ptr)~*puStack_2c;
      puStack_2c = puStack_2c + 1;
      pBStack_30 = (BitMap *)&pBStack_30->rowBytes;
    }
    local_1c = -1;
    peVar10 = aeStack_6c;
  }
  ppAVar4 = local_10[0];
  if (local_10[0] != (APLValueHandle)0x0) {
    *(undefined4 *)((int)peVar10 + -4) = 0x143b94;
    _HUnlock((Handle)ppAVar4);
  }
  ppAVar4 = local_14;
  *(undefined4 *)((int)peVar10 + -4) = 0x143b9a;
  _HUnlock((Handle)ppAVar4);
  *(undefined4 *)((int)peVar10 + -4) = 0x143b9e;
  local_18 = PopAndDispose();
  *(undefined4 *)((int)peVar10 + -4) = 0x143baa;
  AVar5 = PushValue(local_14);
  return AVar5;
}


