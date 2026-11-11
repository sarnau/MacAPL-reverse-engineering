// ==== OpScan @ 00190000  size 862  callers: CallMonadicOperator,OpScan

/* f\B [high; C1_math] */

APLError __consulair OpScan(void)

{
  int iVar1;
  DivResult DVar2;
  int iStack_96;
  code *pcStack_92;
  ScalarKernelArgs SStack_8e;
  int iStack_42;
  int iStack_3e;
  int iStack_36;
  uint uStack_32;
  uint uStack_2e;
  APLError local_2a;
  int iStack_26;
  APLValue *pAStack_18;
  APLValueHandle ppAStack_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_2a = PeekValue(local_10,0);
  if (local_2a == errNone) {
    _HLock((Handle)local_10[0]);
    pAStack_18 = *local_10[0];
    if (pAStack_18->rank == 0) {
      iStack_36 = 1;
      uStack_32 = 1;
      iStack_26 = 0;
      uStack_2e = 0;
    }
    else {
      iVar1 = ValueCount(local_10[0]);
      if (iVar1 == 0) {
        uStack_2e = 1;
        iStack_36 = 0;
        iStack_26 = 0;
        uStack_32 = 0;
      }
      else {
        uStack_2e = (uint)pAStack_18->rank;
        iStack_26 = *(int *)(&pAStack_18->type + uStack_2e * 4);
        uStack_32 = ValueCount(local_10[0]);
        DVar2 = LDIVS(iStack_26,uStack_32);
        iStack_36 = DVar2.quot;
        iStack_26 = iStack_26 + -1;
      }
    }
    SStack_8e.leftType = (int)pAStack_18->type;
    SStack_8e.rightType = SStack_8e.leftType;
    local_2a = SelectScalarKernel(&SStack_8e,&pcStack_92,&iStack_96,gCurItem.pos.op.left);
    if (local_2a == errNone) {
      if (uStack_2e == 0) {
        gScalarExtent = 1;
      }
      else {
        gScalarExtent = *(int *)(&pAStack_18->type + uStack_2e * 4);
      }
      local_2a = NewValue(&ppAStack_14,(char *)0x0,(APLType)SStack_8e.resultType,(byte)uStack_2e,
                          uStack_32);
      if (local_2a == errNone) {
        for (iStack_3e = 0; iStack_3e < (int)uStack_2e; iStack_3e = iStack_3e + 1) {
          (&(*ppAStack_14)[1].size)[iStack_3e] = (&pAStack_18[1].size)[iStack_3e];
        }
        _HLock((Handle)ppAStack_14);
        SStack_8e.dst =
             (void *)((int)&(*ppAStack_14)[1].size + (uint)(byte)((*ppAStack_14)->rank << 2));
        SStack_8e.leftData =
             (void *)((int)&pAStack_18[1].size + (uint)(byte)(pAStack_18->rank << 2));
        SStack_8e.dstIndex = uStack_32 - 1;
        SStack_8e.leftIndex = ValueCount(local_10[0]);
        SStack_8e.leftIndex = SStack_8e.leftIndex + -1;
        SStack_8e.unknown0C = 0;
        SStack_8e.rightStep = 0;
        SStack_8e.leftStep = -1;
        while (iStack_36 = iStack_36 + -1, iStack_36 != -1) {
          SStack_8e.count = 1;
          if (iStack_26 == 0) {
            local_2a = CopyScalarConvert(&SStack_8e);
            if (local_2a != errNone) {
LAB_00190242:
              DisposeValue(ppAStack_14);
              _UnloadSeg(pcStack_92);
              goto LAB_00190338;
            }
            SStack_8e.leftIndex = SStack_8e.leftIndex + -1;
            SStack_8e.dstIndex = SStack_8e.dstIndex + -1;
            iStack_42 = 1;
          }
          else {
            for (iStack_42 = iStack_26; 0 < iStack_42; iStack_42 = iStack_42 + -1) {
              SStack_8e.rightData = SStack_8e.leftData;
              SStack_8e.rightType = SStack_8e.leftType;
              SStack_8e.rightIndex = SStack_8e.leftIndex;
              SStack_8e.leftIndex = SStack_8e.leftIndex + -1;
              SStack_8e.count = 1;
              local_2a = (*pcStack_92)(&SStack_8e);
              if (local_2a != errNone) goto LAB_00190242;
              SStack_8e.count = iStack_42 + -1;
              if (0 < SStack_8e.count) {
                SStack_8e.leftIndex = SStack_8e.leftIndex + -1;
                SStack_8e.rightType = SStack_8e.resultType;
                SStack_8e.rightData = SStack_8e.dst;
                SStack_8e.rightIndex = SStack_8e.dstIndex;
                local_2a = (*pcStack_92)(&SStack_8e);
                if (local_2a != errNone) goto LAB_00190242;
                SStack_8e.leftIndex = SStack_8e.leftIndex + 1;
              }
              SStack_8e.dstIndex = SStack_8e.dstIndex + -1;
            }
          }
          if (iStack_42 == 0) {
            SStack_8e.count = 1;
            local_2a = CopyScalarConvert(&SStack_8e);
            SStack_8e.leftIndex = SStack_8e.leftIndex + -1;
            SStack_8e.dstIndex = SStack_8e.dstIndex + -1;
          }
        }
        _UnloadSeg(pcStack_92);
        _HUnlock((Handle)ppAStack_14);
      }
    }
LAB_00190338:
    _HUnlock((Handle)local_10[0]);
    if (local_2a == errNone) {
      PopAndDispose();
      local_2a = PushValue(ppAStack_14);
    }
  }
  return local_2a;
}


// ==== OpReduce @ 0019035e  size 766  callers: CallMonadicOperator,OpInnerProduct,OpReduce

/* f/B [high; C1_math] */

APLError __consulair OpReduce(void)

{
  int iVar1;
  DivResult DVar2;
  int iStack_92;
  code *pcStack_8e;
  ScalarKernelArgs SStack_8a;
  int iStack_3e;
  uint uStack_32;
  uint uStack_2e;
  APLError local_2a;
  int iStack_26;
  APLValue *pAStack_18;
  APLValueHandle ppAStack_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_2a = PeekValue(local_10,0);
  if (local_2a == errNone) {
    _HLock((Handle)local_10[0]);
    pAStack_18 = *local_10[0];
    if (pAStack_18->rank == 0) {
      uStack_32 = 1;
      iStack_26 = 0;
      uStack_2e = 0;
    }
    else {
      iVar1 = ValueCount(local_10[0]);
      if (iVar1 == 0) {
        uStack_2e = 1;
        iStack_26 = 0;
        uStack_32 = 0;
      }
      else {
        uStack_2e = (uint)(byte)(pAStack_18->rank - 1);
        iStack_26 = (&pAStack_18[1].size)[uStack_2e];
        iVar1 = ValueCount(local_10[0]);
        DVar2 = LDIVS(iStack_26,iVar1);
        uStack_32 = DVar2.quot;
        iStack_26 = iStack_26 + -1;
      }
    }
    SStack_8a.leftType = (int)pAStack_18->type;
    SStack_8a.rightType = SStack_8a.leftType;
    local_2a = SelectScalarKernel(&SStack_8a,&pcStack_8e,&iStack_92,gCurItem.pos.op.left);
    if (local_2a == errNone) {
      if (uStack_2e == 0) {
        gScalarExtent = 1;
      }
      else {
        gScalarExtent = *(int *)(&pAStack_18->type + uStack_2e * 4);
      }
      local_2a = NewValue(&ppAStack_14,(char *)0x0,(APLType)SStack_8a.resultType,(byte)uStack_2e,
                          uStack_32);
      if (local_2a == errNone) {
        for (iStack_3e = 0; iStack_3e < (int)uStack_2e; iStack_3e = iStack_3e + 1) {
          (&(*ppAStack_14)[1].size)[iStack_3e] = (&pAStack_18[1].size)[iStack_3e];
        }
        _HLock((Handle)ppAStack_14);
        SStack_8a.dst =
             (void *)((int)&(*ppAStack_14)[1].size + (uint)(byte)((*ppAStack_14)->rank << 2));
        SStack_8a.leftData =
             (void *)((int)&pAStack_18[1].size + (uint)(byte)(pAStack_18->rank << 2));
        SStack_8a.dstIndex = uStack_32 - 1;
        SStack_8a.leftIndex = ValueCount(local_10[0]);
        SStack_8a.leftIndex = SStack_8a.leftIndex + -1;
        SStack_8a.unknown0C = 0;
        SStack_8a.rightStep = 0;
        SStack_8a.leftStep = -1;
        while (uStack_32 = uStack_32 - 1, uStack_32 != 0xffffffff) {
          SStack_8a.count = 1;
          if (iStack_26 == 0) {
            local_2a = CopyScalarConvert(&SStack_8a);
            if (local_2a == errNone) goto LAB_00190622;
LAB_00190590:
            DisposeValue(ppAStack_14);
            _UnloadSeg(pcStack_8e);
            goto LAB_00190636;
          }
          SStack_8a.rightData = SStack_8a.leftData;
          SStack_8a.rightIndex = SStack_8a.leftIndex;
          SStack_8a.rightType = SStack_8a.leftType;
          SStack_8a.leftIndex = SStack_8a.leftIndex + -1;
          local_2a = (*pcStack_8e)(&SStack_8a);
          if (local_2a != errNone) goto LAB_00190590;
          SStack_8a.count = iStack_26 + -1;
          if (SStack_8a.count != 0) {
            SStack_8a.leftIndex = SStack_8a.leftIndex + -1;
            SStack_8a.rightType = SStack_8a.resultType;
            SStack_8a.rightData = SStack_8a.dst;
            SStack_8a.rightIndex = SStack_8a.dstIndex;
            local_2a = (*pcStack_8e)(&SStack_8a);
            if (local_2a != errNone) goto LAB_00190590;
            SStack_8a.leftIndex = SStack_8a.leftIndex - SStack_8a.count;
          }
LAB_00190622:
          SStack_8a.dstIndex = SStack_8a.dstIndex + -1;
        }
        _UnloadSeg(pcStack_8e);
        _HUnlock((Handle)ppAStack_14);
      }
    }
LAB_00190636:
    _HUnlock((Handle)local_10[0]);
    if (local_2a == errNone) {
      PopAndDispose();
      local_2a = PushValue(ppAStack_14);
    }
  }
  return local_2a;
}


// ==== CopyScalarConvert @ 0019065c  size 1636  callers: CopyScalarConvert,OpInnerProduct,OpReduce,OpScan

/* Copy elements with type conversion (the reduce/scan identity path), using the ScalarKernelArgs
   block; float to int with the quad-CT integer check */

APLError __consulair CopyScalarConvert(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  ScalarKernelArgs *pSVar2;
  ScalarKernelArgs *pSVar3;
  uint uVar4;
  int iVar5;
  int on;
  uint *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  extended80 *peVar12;
  char cVar13;
  char cVar14;
  bool bVar15;
  extended80 local_64;
  extended80 aeStack_5a [3];
  extended80 eStack_3c;
  extended80 local_32;
  undefined4 local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  extended80 *local_18;
  uint *local_14;
  ScalarKernelArgs *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)&aeStack_5a[8].mantissa + 4);
  peVar12 = &local_64;
  savedA5 = &A5;
  iVar5 = (int)gCurTask;
  eStack_3c._0_4_ = *(undefined4 *)&gTasks[iVar5].quadCT;
  eStack_3c.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar5].quadCT.mantissa + 2);
  eStack_3c.mantissa._6_2_ = (undefined2)gTasks[iVar5].quadCT.mantissa;
  local_1c = args->count;
  local_20 = args->leftIndex;
  local_24 = args->dstIndex;
  local_10 = args;
  do {
    pSVar2 = local_10;
    iVar5 = local_10->resultType;
    if (iVar5 == 2) {
      local_18 = (extended80 *)(local_24 * 4 + (int)local_10->dst);
      iVar5 = local_10->leftType;
      if (iVar5 == 2) {
        local_14 = (uint *)(local_20 * 4 + (int)local_10->leftData);
        *(uint *)local_18 = *local_14;
      }
      else if (iVar5 == 3) {
        *(undefined4 *)((int)peVar12 + -4) = 0x190722;
        iVar5 = LMULS(10,local_20);
        local_14 = (uint *)(iVar5 + (int)pSVar2->leftData);
        local_32._0_4_ = *local_14;
        local_32.mantissa._2_4_ = local_14[1];
        local_32.mantissa._6_2_ = *(undefined2 *)(local_14 + 2);
        *(undefined4 *)((int)peVar12 + -4) = 0x190748;
        local_28 = _X2L(&local_32);
        local_64._0_4_ = local_32._0_4_;
        local_64.mantissa._2_4_ = local_32.mantissa._2_4_;
        local_64.mantissa._6_2_ = local_32.mantissa._6_2_;
        *(undefined4 *)((int)peVar12 + -4) = 0x19076a;
        _L2X(local_28,aeStack_5a);
        *(extended80 **)((int)peVar12 + -4) = aeStack_5a;
        *(extended80 **)((int)peVar12 + -8) = &local_64;
        *(undefined2 *)((int)peVar12 + -10) = 2;
        *(undefined4 *)((int)peVar12 + -0xe) = 0x190776;
        _Pack4();
        local_32._0_4_ = local_64._0_4_;
        local_32.mantissa._2_4_ = local_64.mantissa._2_4_;
        local_32.mantissa._6_2_ = local_64.mantissa._6_2_;
        *(extended80 **)((int)peVar12 + -0xe) = &eStack_3c;
        *(extended80 **)((int)peVar12 + -0x12) = &local_32;
        *(undefined2 *)((int)peVar12 + -0x14) = 10;
        cVar13 = '\0';
        bVar15 = false;
        cVar14 = '\0';
        *(undefined4 *)((int)peVar12 + -0x18) = 0x190796;
        _Pack4();
        puVar7 = (undefined1 *)((int)peVar12 + -0x14);
        if (bVar15 || cVar14 != cVar13) {
          *(undefined4 *)((int)peVar12 + -0x18) = 0x1907a4;
          _NEGX(&eStack_3c,&local_64);
          *(extended80 **)((int)peVar12 + -0x18) = &local_64;
          *(extended80 **)((int)peVar12 + -0x1c) = &local_32;
          *(undefined2 *)((int)peVar12 + -0x1e) = 10;
          bVar15 = false;
          *(undefined4 *)((int)peVar12 + -0x22) = 0x1907b0;
          _Pack4();
          puVar7 = (undefined1 *)((int)peVar12 + -0x1e);
          peVar12 = (extended80 *)((int)peVar12 + -0x1e);
          if (bVar15) goto LAB_001907b2;
          bVar15 = false;
        }
        else {
LAB_001907b2:
          bVar15 = true;
          peVar12 = (extended80 *)puVar7;
        }
        if (bVar15) {
          return errDomain;
        }
        *(uint *)local_18 = local_28;
      }
      else if (iVar5 == 4) {
        local_14 = (uint *)(local_20 + (int)local_10->leftData);
        *(int *)local_18 = (int)(short)*(char *)local_14;
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        pBVar1 = local_10->leftData;
        *(undefined4 *)((int)peVar12 + -4) = 0x1907e2;
        uVar4 = GetBit(pBVar1,local_20);
        *(uint *)local_18 = uVar4;
      }
    }
    else {
      if (iVar5 == 3) {
        *(undefined4 *)((int)peVar12 + -4) = 0x1909aa;
        iVar5 = LMULS(10,local_24);
        pSVar3 = local_10;
        local_18 = (extended80 *)(iVar5 + (int)pSVar2->dst);
        iVar5 = local_10->leftType;
        if (iVar5 == 2) {
          local_14 = (uint *)(local_20 * 4 + (int)local_10->leftData);
          uVar4 = *local_14;
          *(undefined4 *)((int)peVar12 + -4) = 0x1909e4;
          _L2X(uVar4,local_18);
        }
        else if (iVar5 == 3) {
          *(undefined4 *)((int)peVar12 + -4) = 0x190a1a;
          iVar5 = LMULS(10,local_20);
          local_14 = (uint *)(iVar5 + (int)pSVar3->leftData);
          *(uint *)local_18 = *local_14;
          *(uint *)((int)&local_18->mantissa + 2) = local_14[1];
          *(undefined2 *)((int)&local_18->mantissa + 6) = *(undefined2 *)(local_14 + 2);
        }
        else if (iVar5 == 4) {
          local_14 = (uint *)(local_20 + (int)local_10->leftData);
          cVar13 = *(char *)local_14;
          *(undefined4 *)((int)peVar12 + -4) = 0x190a08;
          _C2X(cVar13,local_18);
        }
        else {
          if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
            return errDomain;
          }
          pBVar1 = local_10->leftData;
          *(undefined4 *)((int)peVar12 + -4) = 0x190a4e;
          iVar5 = GetBit(pBVar1,local_20);
          *(undefined4 *)((int)peVar12 + -4) = 0x190a56;
          _L2X(iVar5,local_18);
        }
        goto LAB_00190ca6;
      }
      if (iVar5 == 4) {
        local_18 = (extended80 *)(local_24 + (int)local_10->dst);
        iVar5 = local_10->leftType;
        if (iVar5 == 2) {
          local_14 = (uint *)(local_20 * 4 + (int)local_10->leftData);
          *(char *)&local_18->sgn_and_exp = (char)*local_14;
        }
        else if (iVar5 == 3) {
          *(undefined4 *)((int)peVar12 + -4) = 0x190888;
          iVar5 = LMULS(10,local_20);
          local_14 = (uint *)(iVar5 + (int)pSVar2->leftData);
          local_32._0_4_ = *local_14;
          local_32.mantissa._2_4_ = local_14[1];
          local_32.mantissa._6_2_ = *(undefined2 *)(local_14 + 2);
          *(undefined4 *)((int)peVar12 + -4) = 0x1908ae;
          local_28 = _X2L(&local_32);
          local_64._0_4_ = local_32._0_4_;
          local_64.mantissa._2_4_ = local_32.mantissa._2_4_;
          local_64.mantissa._6_2_ = local_32.mantissa._6_2_;
          *(undefined4 *)((int)peVar12 + -4) = 0x1908d0;
          _L2X(local_28,aeStack_5a);
          *(extended80 **)((int)peVar12 + -4) = aeStack_5a;
          *(extended80 **)((int)peVar12 + -8) = &local_64;
          *(undefined2 *)((int)peVar12 + -10) = 2;
          *(undefined4 *)((int)peVar12 + -0xe) = 0x1908dc;
          _Pack4();
          local_32._0_4_ = local_64._0_4_;
          local_32.mantissa._2_4_ = local_64.mantissa._2_4_;
          local_32.mantissa._6_2_ = local_64.mantissa._6_2_;
          *(extended80 **)((int)peVar12 + -0xe) = &eStack_3c;
          *(extended80 **)((int)peVar12 + -0x12) = &local_32;
          *(undefined2 *)((int)peVar12 + -0x14) = 10;
          cVar13 = '\0';
          bVar15 = false;
          cVar14 = '\0';
          *(undefined4 *)((int)peVar12 + -0x18) = 0x1908fc;
          _Pack4();
          puVar8 = (undefined1 *)((int)peVar12 + -0x14);
          if (bVar15 || cVar14 != cVar13) {
            *(undefined4 *)((int)peVar12 + -0x18) = 0x19090a;
            _NEGX(&eStack_3c,&local_64);
            *(extended80 **)((int)peVar12 + -0x18) = &local_64;
            *(extended80 **)((int)peVar12 + -0x1c) = &local_32;
            *(undefined2 *)((int)peVar12 + -0x1e) = 10;
            bVar15 = false;
            *(undefined4 *)((int)peVar12 + -0x22) = 0x190916;
            _Pack4();
            puVar8 = (undefined1 *)((int)peVar12 + -0x1e);
            peVar12 = (extended80 *)((int)peVar12 + -0x1e);
            if (bVar15) goto LAB_00190918;
            bVar15 = false;
          }
          else {
LAB_00190918:
            bVar15 = true;
            peVar12 = (extended80 *)puVar8;
          }
          if (bVar15) {
            return errDomain;
          }
          if (1 < local_28) {
            return errDomain;
          }
          *(undefined1 *)&local_18->sgn_and_exp = (undefined1)local_28;
        }
        else if (iVar5 == 4) {
          local_14 = (uint *)(local_20 + (int)local_10->leftData);
          *(undefined1 *)&local_18->sgn_and_exp = *(undefined1 *)local_14;
        }
        else {
          if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
            return errDomain;
          }
          pBVar1 = local_10->leftData;
          *(undefined4 *)((int)peVar12 + -4) = 0x190960;
          iVar5 = GetBit(pBVar1,local_20);
          *(char *)&local_18->sgn_and_exp = (char)iVar5;
        }
      }
      else {
        if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
          return errDomain;
        }
        iVar5 = local_10->leftType;
        if (iVar5 == 2) {
          local_28 = *(uint *)(local_20 * 4 + (int)local_10->leftData);
          if (1 < local_28) {
            return errDomain;
          }
          pBVar1 = local_10->dst;
          *(undefined4 *)((int)peVar12 + -4) = 0x190ad6;
          SetBit(pBVar1,local_24,local_28);
        }
        else if (iVar5 == 3) {
          *(undefined4 *)((int)peVar12 + -4) = 0x190b30;
          iVar5 = LMULS(10,local_20);
          puVar6 = (uint *)(iVar5 + (int)pSVar2->leftData);
          local_32._0_4_ = *puVar6;
          local_32.mantissa._2_4_ = puVar6[1];
          local_32.mantissa._6_2_ = *(undefined2 *)(puVar6 + 2);
          *(undefined4 *)((int)peVar12 + -4) = 0x190b52;
          _NEGX(&eStack_3c,&local_64);
          *(extended80 **)((int)peVar12 + -4) = &local_64;
          *(extended80 **)((int)peVar12 + -8) = &local_32;
          *(undefined2 *)((int)peVar12 + -10) = 10;
          bVar15 = false;
          *(undefined4 *)((int)peVar12 + -0xe) = 0x190b5e;
          _Pack4();
          puVar9 = (undefined1 *)((int)peVar12 + -10);
          if (bVar15) {
LAB_00190b8e:
            bVar15 = true;
            puVar10 = puVar9;
          }
          else {
            local_64._0_4_ = kOneX_190CD4._0_4_;
            local_64.mantissa._2_4_ = kOneX_190CD4.mantissa._2_4_;
            local_64.mantissa._6_2_ = kOneX_190CD4.mantissa._6_2_;
            *(extended80 **)((int)peVar12 + -0xe) = &eStack_3c;
            *(extended80 **)((int)peVar12 + -0x12) = &local_64;
            *(undefined2 *)((int)peVar12 + -0x14) = 0;
            *(undefined4 *)((int)peVar12 + -0x18) = 0x190b7e;
            _Pack4();
            *(extended80 **)((int)peVar12 + -0x18) = &local_64;
            *(extended80 **)((int)peVar12 + -0x1c) = &local_32;
            *(undefined2 *)((int)peVar12 + -0x1e) = 10;
            cVar13 = '\0';
            bVar15 = false;
            cVar14 = '\0';
            *(undefined4 *)((int)peVar12 + -0x22) = 0x190b8c;
            _Pack4();
            puVar9 = (undefined1 *)((int)peVar12 + -0x1e);
            puVar10 = (undefined1 *)((int)peVar12 + -0x1e);
            if (!bVar15 && cVar14 == cVar13) goto LAB_00190b8e;
            bVar15 = false;
          }
          if (bVar15) {
            return errDomain;
          }
          *(extended80 **)(puVar10 + -4) = &eStack_3c;
          *(extended80 **)(puVar10 + -8) = &local_32;
          *(undefined2 *)(puVar10 + -10) = 10;
          cVar13 = '\0';
          bVar15 = false;
          cVar14 = '\0';
          *(undefined4 *)(puVar10 + -0xe) = 0x190bb0;
          _Pack4();
          puVar11 = puVar10 + -10;
          if (bVar15 || cVar14 != cVar13) {
LAB_00190be8:
            bVar15 = false;
          }
          else {
            local_64._0_4_ = kOneX_190CD4._0_4_;
            local_64.mantissa._2_4_ = kOneX_190CD4.mantissa._2_4_;
            local_64.mantissa._6_2_ = kOneX_190CD4.mantissa._6_2_;
            *(extended80 **)(puVar10 + -0xe) = &eStack_3c;
            *(extended80 **)(puVar10 + -0x12) = &local_64;
            *(undefined2 *)(puVar10 + -0x14) = 2;
            *(undefined4 *)(puVar10 + -0x18) = 0x190bd2;
            _Pack4();
            *(extended80 **)(puVar10 + -0x18) = &local_64;
            *(extended80 **)(puVar10 + -0x1c) = &local_32;
            *(undefined2 *)(puVar10 + -0x1e) = 10;
            bVar15 = false;
            *(undefined4 *)(puVar10 + -0x22) = 0x190be0;
            _Pack4();
            puVar11 = puVar10 + -0x1e;
            if (!bVar15) goto LAB_00190be8;
            bVar15 = true;
            puVar11 = puVar10 + -0x1e;
          }
          if (bVar15) {
            return errDomain;
          }
          *(extended80 **)(puVar11 + -4) = &eStack_3c;
          *(extended80 **)(puVar11 + -8) = &local_32;
          *(undefined2 *)(puVar11 + -10) = 10;
          cVar13 = '\0';
          bVar15 = false;
          cVar14 = '\0';
          *(undefined4 *)(puVar11 + -0xe) = 0x190c04;
          _Pack4();
          pBVar1 = local_10->dst;
          *(undefined4 *)(puVar11 + -0xe) = 0x190c18;
          SetBit(pBVar1,(int)(short)(!bVar15 && cVar14 == cVar13),on);
          peVar12 = (extended80 *)(puVar11 + -10);
        }
        else if (iVar5 == 4) {
          local_28 = (uint)*(byte *)(local_20 + (int)local_10->leftData);
          if (1 < local_28) {
            return errDomain;
          }
          pBVar1 = local_10->dst;
          *(undefined4 *)((int)peVar12 + -4) = 0x190b1e;
          SetBit(pBVar1,local_24,local_28);
        }
        else {
          if ((iVar5 != 0xd) && (iVar5 != 0xe)) {
            return errDomain;
          }
          pBVar1 = local_10->leftData;
          *(undefined4 *)((int)peVar12 + -4) = 0x190c2c;
          iVar5 = GetBit(pBVar1,local_20);
          pBVar1 = local_10->dst;
          *(undefined4 *)((int)peVar12 + -4) = 0x190c3e;
          SetBit(pBVar1,local_24,iVar5);
        }
      }
    }
LAB_00190ca6:
    local_1c = local_1c + -1;
    if (local_1c < 1) {
      return errNone;
    }
    local_20 = local_10->rightStep + local_20;
    local_24 = local_10->unknown0C + local_24;
  } while( true );
}


