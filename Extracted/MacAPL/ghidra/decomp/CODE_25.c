// ==== OpScan @ 00190000  size 862  callers: CallMonadicOperator,OpScan

/* f\B [high; C1_math] */

APLError __consulair OpScan(void)

{
  APLValue *pAVar1;
  int iVar2;
  DivResult DVar3;
  int elemSize;
  void *kernel;
  ScalarKernelArgs args;
  int j;
  int i;
  int rows;
  uint count;
  int rank;
  APLError err;
  int axisLen;
  APLValue *v;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&value,0);
  if (err == errNone) {
    _HLock((Handle)value);
    pAVar1 = *value;
    if (pAVar1->rank == 0) {
      rows = 1;
      count = 1;
      axisLen = 0;
      rank = 0;
    }
    else {
      iVar2 = ValueCount(value);
      if (iVar2 == 0) {
        rank = 1;
        rows = 0;
        axisLen = 0;
        count = 0;
      }
      else {
        rank = (int)pAVar1->rank;
        iVar2 = *(int *)(&pAVar1->type + rank * 4);
        count = ValueCount(value);
        DVar3 = LDIVS(iVar2,count);
        rows = DVar3.quot;
        axisLen = iVar2 + -1;
      }
    }
    args.leftType = (int)pAVar1->type;
    args.rightType = args.leftType;
    err = SelectScalarKernel(&args,&kernel,&elemSize,gCurItem.pos.op.left);
    if (err == errNone) {
      if (rank == 0) {
        gScalarExtent = 1;
      }
      else {
        gScalarExtent = *(int *)(&pAVar1->type + rank * 4);
      }
      err = NewValue(&result,(char *)0x0,(APLType)args.resultType,(byte)rank,count);
      if (err == errNone) {
        for (i = 0; i < rank; i = i + 1) {
          (&(*result)[1].size)[i] = (&pAVar1[1].size)[i];
        }
        _HLock((Handle)result);
        args.dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        args.leftData = (void *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
        args.dstIndex = count - 1;
        iVar2 = ValueCount(value);
        args.leftIndex = iVar2 + -1;
        args.unknown0C = 0;
        args.rightStep = 0;
        args.leftStep = -1;
        while (rows = rows + -1, rows != -1) {
          args.count = 1;
          if (axisLen == 0) {
            err = CopyScalarConvert(&args);
            if (err != errNone) {
LAB_00190242:
              DisposeValue(result);
              _UnloadSeg(kernel);
              goto LAB_00190338;
            }
            args.leftIndex = args.leftIndex + -1;
            args.dstIndex = args.dstIndex + -1;
            j = 1;
          }
          else {
            for (j = axisLen; 0 < j; j = j + -1) {
              args.rightData = args.leftData;
              args.rightType = args.leftType;
              args.rightIndex = args.leftIndex;
              args.leftIndex = args.leftIndex + -1;
              args.count = 1;
              err = (*kernel)(&args);
              if (err != errNone) goto LAB_00190242;
              args.count = j + -1;
              if (0 < args.count) {
                args.leftIndex = args.leftIndex + -1;
                args.rightType = args.resultType;
                args.rightData = args.dst;
                args.rightIndex = args.dstIndex;
                err = (*kernel)(&args);
                if (err != errNone) goto LAB_00190242;
                args.leftIndex = args.leftIndex + 1;
              }
              args.dstIndex = args.dstIndex + -1;
            }
          }
          if (j == 0) {
            args.count = 1;
            err = CopyScalarConvert(&args);
            args.leftIndex = args.leftIndex + -1;
            args.dstIndex = args.dstIndex + -1;
          }
        }
        _UnloadSeg(kernel);
        _HUnlock((Handle)result);
      }
    }
LAB_00190338:
    _HUnlock((Handle)value);
    if (err == errNone) {
      PopAndDispose();
      err = PushValue(result);
    }
  }
  return err;
}


// ==== OpReduce @ 0019035e  size 766  callers: CallMonadicOperator,OpInnerProduct,OpReduce

/* f/B along the last axis, right to left (correct order): the last two elements with f, then f of
   each earlier
    element with the running result. Result rank-1 lower; an axis of length 1 is copied
   (CopyScalarConvert).
    BUG: when B has no elements it forces rank 1 and 0 rows but copies shape[0] from B ($1903C2):
   +/iota 0 gives an
    empty vector (APL: 0), and +/3 0 rho 0 gives a vector whose header says 3 elements with no data.
    */

APLError __consulair OpReduce(void)

{
  APLValue *pAVar1;
  int dividend;
  int iVar2;
  DivResult DVar3;
  int elemSize;
  void *kernel;
  ScalarKernelArgs args;
  int i;
  int rows;
  int rank;
  APLError err;
  int axisLen;
  APLValue *v;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&value,0);
  if (err == errNone) {
    _HLock((Handle)value);
    pAVar1 = *value;
    if (pAVar1->rank == 0) {
      rows = 1;
      axisLen = 0;
      rank = 0;
    }
    else {
      iVar2 = ValueCount(value);
      if (iVar2 == 0) {
        rank = 1;
        axisLen = 0;
        rows = 0;
      }
      else {
        rank = (int)(byte)(pAVar1->rank - 1);
        iVar2 = (&pAVar1[1].size)[rank];
        dividend = ValueCount(value);
        DVar3 = LDIVS(iVar2,dividend);
        rows = DVar3.quot;
        axisLen = iVar2 + -1;
      }
    }
    args.leftType = (int)pAVar1->type;
    args.rightType = args.leftType;
    err = SelectScalarKernel(&args,&kernel,&elemSize,gCurItem.pos.op.left);
    if (err == errNone) {
      if (rank == 0) {
        gScalarExtent = 1;
      }
      else {
        gScalarExtent = *(int *)(&pAVar1->type + rank * 4);
      }
      err = NewValue(&result,(char *)0x0,(APLType)args.resultType,(byte)rank,rows);
      if (err == errNone) {
        for (i = 0; i < rank; i = i + 1) {
          (&(*result)[1].size)[i] = (&pAVar1[1].size)[i];
        }
        _HLock((Handle)result);
        args.dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        args.leftData = (void *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
        args.dstIndex = rows + -1;
        iVar2 = ValueCount(value);
        args.leftIndex = iVar2 + -1;
        args.unknown0C = 0;
        args.rightStep = 0;
        args.leftStep = -1;
        while (rows = rows + -1, rows != -1) {
          args.count = 1;
          if (axisLen == 0) {
            err = CopyScalarConvert(&args);
            if (err == errNone) goto LAB_00190622;
LAB_00190590:
            DisposeValue(result);
            _UnloadSeg(kernel);
            goto LAB_00190636;
          }
          args.rightData = args.leftData;
          args.rightIndex = args.leftIndex;
          args.rightType = args.leftType;
          args.leftIndex = args.leftIndex + -1;
          err = (*kernel)(&args);
          if (err != errNone) goto LAB_00190590;
          args.count = axisLen + -1;
          if (args.count != 0) {
            args.leftIndex = args.leftIndex + -1;
            args.rightType = args.resultType;
            args.rightData = args.dst;
            args.rightIndex = args.dstIndex;
            err = (*kernel)(&args);
            if (err != errNone) goto LAB_00190590;
            args.leftIndex = args.leftIndex - args.count;
          }
LAB_00190622:
          args.dstIndex = args.dstIndex + -1;
        }
        _UnloadSeg(kernel);
        _HUnlock((Handle)result);
      }
    }
LAB_00190636:
    _HUnlock((Handle)value);
    if (err == errNone) {
      PopAndDispose();
      err = PushValue(result);
    }
  }
  return err;
}


// ==== CopyScalarConvert @ 0019065c  size 1636  callers: CopyScalarConvert,OpInnerProduct,OpReduce,OpScan

/* Copy elements with type conversion (the reduce/scan identity path), using the ScalarKernelArgs
   block; float to int with the quad-CT integer check */

APLError __consulair CopyScalarConvert(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  uint uVar2;
  int iVar3;
  int on;
  int *piVar4;
  undefined1 *puVar5;
  extended80 *dst_00;
  undefined4 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  extended80 *peVar11;
  char cVar12;
  char cVar13;
  bool bVar14;
  extended80 tmp;
  extended80 tmp2;
  extended80 ct;
  extended80 x;
  int n;
  int dstIndex;
  int srcIndex;
  int count;
  void *dst;
  void *src;
  ScalarKernelArgs *argsArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  peVar11 = &tmp;
  iVar3 = (int)gCurTask;
  ct._0_4_ = *(undefined4 *)&gTasks[iVar3].quadCT;
  ct.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
  ct.mantissa._6_2_ = (undefined2)gTasks[iVar3].quadCT.mantissa;
  count = args->count;
  srcIndex = args->leftIndex;
  dstIndex = args->dstIndex;
  do {
    iVar3 = args->resultType;
    if (iVar3 == 2) {
      piVar4 = (int *)(dstIndex * 4 + (int)args->dst);
      iVar3 = args->leftType;
      if (iVar3 == 2) {
        *piVar4 = *(int *)(srcIndex * 4 + (int)args->leftData);
      }
      else if (iVar3 == 3) {
        *(undefined4 *)((int)peVar11 + -4) = 0x190722;
        iVar3 = LMULS(10,srcIndex);
        puVar6 = (undefined4 *)(iVar3 + (int)args->leftData);
        x._0_4_ = *puVar6;
        x.mantissa._2_4_ = puVar6[1];
        x.mantissa._6_2_ = *(undefined2 *)(puVar6 + 2);
        *(undefined4 *)((int)peVar11 + -4) = 0x190748;
        iVar3 = _X2L(&x);
        tmp._0_4_ = x._0_4_;
        tmp.mantissa._2_4_ = x.mantissa._2_4_;
        tmp.mantissa._6_2_ = x.mantissa._6_2_;
        *(undefined4 *)((int)peVar11 + -4) = 0x19076a;
        _L2X(iVar3,&tmp2);
        *(extended80 **)((int)peVar11 + -4) = &tmp2;
        *(extended80 **)((int)peVar11 + -8) = &tmp;
        *(undefined2 *)((int)peVar11 + -10) = 2;
        *(undefined4 *)((int)peVar11 + -0xe) = 0x190776;
        _Pack4();
        x._0_4_ = tmp._0_4_;
        x.mantissa._2_4_ = tmp.mantissa._2_4_;
        x.mantissa._6_2_ = tmp.mantissa._6_2_;
        *(extended80 **)((int)peVar11 + -0xe) = &ct;
        *(extended80 **)((int)peVar11 + -0x12) = &x;
        *(undefined2 *)((int)peVar11 + -0x14) = 10;
        cVar12 = '\0';
        bVar14 = false;
        cVar13 = '\0';
        *(undefined4 *)((int)peVar11 + -0x18) = 0x190796;
        _Pack4();
        puVar7 = (undefined1 *)((int)peVar11 + -0x14);
        if (bVar14 || cVar13 != cVar12) {
          *(undefined4 *)((int)peVar11 + -0x18) = 0x1907a4;
          _NEGX(&ct,&tmp);
          *(extended80 **)((int)peVar11 + -0x18) = &tmp;
          *(extended80 **)((int)peVar11 + -0x1c) = &x;
          *(undefined2 *)((int)peVar11 + -0x1e) = 10;
          bVar14 = false;
          *(undefined4 *)((int)peVar11 + -0x22) = 0x1907b0;
          _Pack4();
          puVar7 = (undefined1 *)((int)peVar11 + -0x1e);
          peVar11 = (extended80 *)((int)peVar11 + -0x1e);
          if (bVar14) goto LAB_001907b2;
          bVar14 = false;
        }
        else {
LAB_001907b2:
          bVar14 = true;
          peVar11 = (extended80 *)puVar7;
        }
        if (bVar14) {
          return errDomain;
        }
        *piVar4 = iVar3;
      }
      else if (iVar3 == 4) {
        *piVar4 = (int)(short)*(char *)(srcIndex + (int)args->leftData);
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->leftData;
        *(undefined4 *)((int)peVar11 + -4) = 0x1907e2;
        iVar3 = GetBit(pBVar1,srcIndex);
        *piVar4 = iVar3;
      }
    }
    else {
      if (iVar3 == 3) {
        *(undefined4 *)((int)peVar11 + -4) = 0x1909aa;
        iVar3 = LMULS(10,dstIndex);
        dst_00 = (extended80 *)(iVar3 + (int)args->dst);
        iVar3 = args->leftType;
        if (iVar3 == 2) {
          iVar3 = *(int *)(srcIndex * 4 + (int)args->leftData);
          *(undefined4 *)((int)peVar11 + -4) = 0x1909e4;
          _L2X(iVar3,dst_00);
        }
        else if (iVar3 == 3) {
          *(undefined4 *)((int)peVar11 + -4) = 0x190a1a;
          iVar3 = LMULS(10,srcIndex);
          puVar6 = (undefined4 *)(iVar3 + (int)args->leftData);
          *(undefined4 *)dst_00 = *puVar6;
          *(undefined4 *)((int)&dst_00->mantissa + 2) = puVar6[1];
          *(undefined2 *)((int)&dst_00->mantissa + 6) = *(undefined2 *)(puVar6 + 2);
        }
        else if (iVar3 == 4) {
          cVar12 = *(char *)(srcIndex + (int)args->leftData);
          *(undefined4 *)((int)peVar11 + -4) = 0x190a08;
          _C2X(cVar12,dst_00);
        }
        else {
          if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
            return errDomain;
          }
          pBVar1 = args->leftData;
          *(undefined4 *)((int)peVar11 + -4) = 0x190a4e;
          iVar3 = GetBit(pBVar1,srcIndex);
          *(undefined4 *)((int)peVar11 + -4) = 0x190a56;
          _L2X(iVar3,dst_00);
        }
        goto LAB_00190ca6;
      }
      if (iVar3 == 4) {
        puVar5 = (undefined1 *)(dstIndex + (int)args->dst);
        iVar3 = args->leftType;
        if (iVar3 == 2) {
          *puVar5 = *(undefined1 *)((int)args->leftData + srcIndex * 4 + 3);
        }
        else if (iVar3 == 3) {
          *(undefined4 *)((int)peVar11 + -4) = 0x190888;
          iVar3 = LMULS(10,srcIndex);
          puVar6 = (undefined4 *)(iVar3 + (int)args->leftData);
          x._0_4_ = *puVar6;
          x.mantissa._2_4_ = puVar6[1];
          x.mantissa._6_2_ = *(undefined2 *)(puVar6 + 2);
          *(undefined4 *)((int)peVar11 + -4) = 0x1908ae;
          uVar2 = _X2L(&x);
          tmp._0_4_ = x._0_4_;
          tmp.mantissa._2_4_ = x.mantissa._2_4_;
          tmp.mantissa._6_2_ = x.mantissa._6_2_;
          *(undefined4 *)((int)peVar11 + -4) = 0x1908d0;
          _L2X(uVar2,&tmp2);
          *(extended80 **)((int)peVar11 + -4) = &tmp2;
          *(extended80 **)((int)peVar11 + -8) = &tmp;
          *(undefined2 *)((int)peVar11 + -10) = 2;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x1908dc;
          _Pack4();
          x._0_4_ = tmp._0_4_;
          x.mantissa._2_4_ = tmp.mantissa._2_4_;
          x.mantissa._6_2_ = tmp.mantissa._6_2_;
          *(extended80 **)((int)peVar11 + -0xe) = &ct;
          *(extended80 **)((int)peVar11 + -0x12) = &x;
          *(undefined2 *)((int)peVar11 + -0x14) = 10;
          cVar12 = '\0';
          bVar14 = false;
          cVar13 = '\0';
          *(undefined4 *)((int)peVar11 + -0x18) = 0x1908fc;
          _Pack4();
          puVar8 = (undefined1 *)((int)peVar11 + -0x14);
          if (bVar14 || cVar13 != cVar12) {
            *(undefined4 *)((int)peVar11 + -0x18) = 0x19090a;
            _NEGX(&ct,&tmp);
            *(extended80 **)((int)peVar11 + -0x18) = &tmp;
            *(extended80 **)((int)peVar11 + -0x1c) = &x;
            *(undefined2 *)((int)peVar11 + -0x1e) = 10;
            bVar14 = false;
            *(undefined4 *)((int)peVar11 + -0x22) = 0x190916;
            _Pack4();
            puVar8 = (undefined1 *)((int)peVar11 + -0x1e);
            peVar11 = (extended80 *)((int)peVar11 + -0x1e);
            if (bVar14) goto LAB_00190918;
            bVar14 = false;
          }
          else {
LAB_00190918:
            bVar14 = true;
            peVar11 = (extended80 *)puVar8;
          }
          if (bVar14) {
            return errDomain;
          }
          if (1 < uVar2) {
            return errDomain;
          }
          n._3_1_ = (undefined1)uVar2;
          *puVar5 = (undefined1)n;
        }
        else if (iVar3 == 4) {
          *puVar5 = *(undefined1 *)(srcIndex + (int)args->leftData);
        }
        else {
          if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
            return errDomain;
          }
          pBVar1 = args->leftData;
          *(undefined4 *)((int)peVar11 + -4) = 0x190960;
          iVar3 = GetBit(pBVar1,srcIndex);
          *puVar5 = (char)iVar3;
        }
      }
      else {
        if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
          return errDomain;
        }
        iVar3 = args->leftType;
        if (iVar3 == 2) {
          uVar2 = *(uint *)(srcIndex * 4 + (int)args->leftData);
          if (1 < uVar2) {
            return errDomain;
          }
          pBVar1 = args->dst;
          *(undefined4 *)((int)peVar11 + -4) = 0x190ad6;
          SetBit(pBVar1,dstIndex,uVar2);
        }
        else if (iVar3 == 3) {
          *(undefined4 *)((int)peVar11 + -4) = 0x190b30;
          iVar3 = LMULS(10,srcIndex);
          puVar6 = (undefined4 *)(iVar3 + (int)args->leftData);
          x._0_4_ = *puVar6;
          x.mantissa._2_4_ = puVar6[1];
          x.mantissa._6_2_ = *(undefined2 *)(puVar6 + 2);
          *(undefined4 *)((int)peVar11 + -4) = 0x190b52;
          _NEGX(&ct,&tmp);
          *(extended80 **)((int)peVar11 + -4) = &tmp;
          *(extended80 **)((int)peVar11 + -8) = &x;
          *(undefined2 *)((int)peVar11 + -10) = 10;
          bVar14 = false;
          *(undefined4 *)((int)peVar11 + -0xe) = 0x190b5e;
          _Pack4();
          puVar9 = (undefined1 *)((int)peVar11 + -10);
          if (bVar14) {
LAB_00190b8e:
            bVar14 = true;
            puVar5 = puVar9;
          }
          else {
            tmp._0_4_ = kOneX_190CD4._0_4_;
            tmp.mantissa._2_4_ = kOneX_190CD4.mantissa._2_4_;
            tmp.mantissa._6_2_ = kOneX_190CD4.mantissa._6_2_;
            *(extended80 **)((int)peVar11 + -0xe) = &ct;
            *(extended80 **)((int)peVar11 + -0x12) = &tmp;
            *(undefined2 *)((int)peVar11 + -0x14) = 0;
            *(undefined4 *)((int)peVar11 + -0x18) = 0x190b7e;
            _Pack4();
            *(extended80 **)((int)peVar11 + -0x18) = &tmp;
            *(extended80 **)((int)peVar11 + -0x1c) = &x;
            *(undefined2 *)((int)peVar11 + -0x1e) = 10;
            cVar12 = '\0';
            bVar14 = false;
            cVar13 = '\0';
            *(undefined4 *)((int)peVar11 + -0x22) = 0x190b8c;
            _Pack4();
            puVar9 = (undefined1 *)((int)peVar11 + -0x1e);
            puVar5 = (undefined1 *)((int)peVar11 + -0x1e);
            if (!bVar14 && cVar13 == cVar12) goto LAB_00190b8e;
            bVar14 = false;
          }
          if (bVar14) {
            return errDomain;
          }
          *(extended80 **)(puVar5 + -4) = &ct;
          *(extended80 **)(puVar5 + -8) = &x;
          *(undefined2 *)(puVar5 + -10) = 10;
          cVar12 = '\0';
          bVar14 = false;
          cVar13 = '\0';
          *(undefined4 *)(puVar5 + -0xe) = 0x190bb0;
          _Pack4();
          puVar10 = puVar5 + -10;
          if (bVar14 || cVar13 != cVar12) {
LAB_00190be8:
            bVar14 = false;
          }
          else {
            tmp._0_4_ = kOneX_190CD4._0_4_;
            tmp.mantissa._2_4_ = kOneX_190CD4.mantissa._2_4_;
            tmp.mantissa._6_2_ = kOneX_190CD4.mantissa._6_2_;
            *(extended80 **)(puVar5 + -0xe) = &ct;
            *(extended80 **)(puVar5 + -0x12) = &tmp;
            *(undefined2 *)(puVar5 + -0x14) = 2;
            *(undefined4 *)(puVar5 + -0x18) = 0x190bd2;
            _Pack4();
            *(extended80 **)(puVar5 + -0x18) = &tmp;
            *(extended80 **)(puVar5 + -0x1c) = &x;
            *(undefined2 *)(puVar5 + -0x1e) = 10;
            bVar14 = false;
            *(undefined4 *)(puVar5 + -0x22) = 0x190be0;
            _Pack4();
            puVar10 = puVar5 + -0x1e;
            if (!bVar14) goto LAB_00190be8;
            bVar14 = true;
            puVar10 = puVar5 + -0x1e;
          }
          if (bVar14) {
            return errDomain;
          }
          *(extended80 **)(puVar10 + -4) = &ct;
          *(extended80 **)(puVar10 + -8) = &x;
          *(undefined2 *)(puVar10 + -10) = 10;
          cVar12 = '\0';
          bVar14 = false;
          cVar13 = '\0';
          *(undefined4 *)(puVar10 + -0xe) = 0x190c04;
          _Pack4();
          pBVar1 = args->dst;
          *(undefined4 *)(puVar10 + -0xe) = 0x190c18;
          SetBit(pBVar1,(int)(short)(!bVar14 && cVar13 == cVar12),on);
          peVar11 = (extended80 *)(puVar10 + -10);
        }
        else if (iVar3 == 4) {
          uVar2 = (uint)*(byte *)(srcIndex + (int)args->leftData);
          if (1 < uVar2) {
            return errDomain;
          }
          pBVar1 = args->dst;
          *(undefined4 *)((int)peVar11 + -4) = 0x190b1e;
          SetBit(pBVar1,dstIndex,uVar2);
        }
        else {
          if ((iVar3 != 0xd) && (iVar3 != 0xe)) {
            return errDomain;
          }
          pBVar1 = args->leftData;
          *(undefined4 *)((int)peVar11 + -4) = 0x190c2c;
          iVar3 = GetBit(pBVar1,srcIndex);
          pBVar1 = args->dst;
          *(undefined4 *)((int)peVar11 + -4) = 0x190c3e;
          SetBit(pBVar1,dstIndex,iVar3);
        }
      }
    }
LAB_00190ca6:
    count = count + -1;
    if (count < 1) {
      return errNone;
    }
    srcIndex = args->rightStep + srcIndex;
    dstIndex = args->unknown0C + dstIndex;
  } while( true );
}


