// ==== ScalarKernelCircle @ 001d0000  size 2028  callers: ScalarKernelCircle

/* A circle B driver: for each element pair, the selector from A (int as is, float via _X2L -
   rounded to
    nearest with no integrality check, so 1.7 selects 2 - bits via GetBit) and B as an extended,
   then CircleFunctionEval;
    result always float. Char or other types: errDomain. */

APLError __consulair ScalarKernelCircle(ScalarKernelArgs *args)

{
  BitMap *pBVar1;
  BitMap *bits;
  int iVar2;
  APLError AVar3;
  extended80 rightX;
  APLError err;
  int selector;
  int count;
  int rightIndex;
  int leftIndex;
  extended80 *dst;
  void *rightP;
  void *leftP;
  ScalarKernelArgs *argsSave;
  undefined *savedA5;
  undefined *frameMarker;
  
  count = args->count;
  if (args->resultType == 3) {
    LMULS(10,args->dstIndex);
    iVar2 = args->leftType;
    if (iVar2 == 2) {
      iVar2 = args->rightType;
      if (iVar2 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          _L2X(*(int *)rightP,&rightX);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else if (iVar2 == 3) {
        iVar2 = LMULS(10,args->rightIndex);
        rightP = (void *)(iVar2 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          rightX._0_4_ = *(undefined4 *)rightP;
          rightX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
          rightX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          iVar2 = LMULS(10,args->rightStep);
          rightP = (void *)(iVar2 + (int)rightP);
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
          _L2X(iVar2,&rightX);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          rightIndex = args->rightStep + rightIndex;
        }
      }
    }
    else if (iVar2 == 3) {
      iVar2 = LMULS(10,args->leftIndex);
      leftP = (void *)(iVar2 + (int)args->leftData);
      iVar2 = args->rightType;
      if (iVar2 == 2) {
        rightP = (void *)(args->rightIndex * 4 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          _X2L(leftP);
          _L2X(*(int *)rightP,&rightX);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          iVar2 = LMULS(10,args->leftStep);
          leftP = (void *)(iVar2 + (int)leftP);
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else if (iVar2 == 3) {
        iVar2 = LMULS(10,args->rightIndex);
        rightP = (void *)(iVar2 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          _X2L(leftP);
          rightX._0_4_ = *(undefined4 *)rightP;
          rightX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
          rightX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          iVar2 = LMULS(10,args->leftStep);
          leftP = (void *)(iVar2 + (int)leftP);
          iVar2 = LMULS(10,args->rightStep);
          rightP = (void *)(iVar2 + (int)rightP);
        }
      }
      else {
        if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
          return errDomain;
        }
        pBVar1 = args->rightData;
        rightIndex = args->rightIndex;
        while (count = count + -1, count != -1) {
          _X2L(leftP);
          iVar2 = GetBit(pBVar1,rightIndex);
          _L2X(iVar2,&rightX);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          iVar2 = LMULS(10,args->leftStep);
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
          GetBit(pBVar1,leftIndex);
          _L2X(*(int *)rightP,&rightX);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          leftIndex = args->leftStep + leftIndex;
          rightP = (void *)(args->rightStep * 4 + (int)rightP);
        }
      }
      else if (iVar2 == 3) {
        iVar2 = LMULS(10,args->rightIndex);
        rightP = (void *)(iVar2 + (int)args->rightData);
        while (count = count + -1, count != -1) {
          GetBit(pBVar1,leftIndex);
          rightX._0_4_ = *(undefined4 *)rightP;
          rightX.mantissa._2_4_ = *(undefined4 *)((int)rightP + 4);
          rightX.mantissa._6_2_ = *(undefined2 *)((int)rightP + 8);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          leftIndex = args->leftStep + leftIndex;
          iVar2 = LMULS(10,args->rightStep);
          rightP = (void *)(iVar2 + (int)rightP);
        }
      }
      else {
        if ((iVar2 != 0xd) && (iVar2 != 0xe)) {
          return errDomain;
        }
        bits = args->rightData;
        rightIndex = args->rightIndex;
        while (count = count + -1, count != -1) {
          GetBit(pBVar1,leftIndex);
          iVar2 = GetBit(bits,rightIndex);
          _L2X(iVar2,&rightX);
          AVar3 = CircleFunctionEval();
          if (AVar3 != errNone) {
            return AVar3;
          }
          LMULS(10,args->unknown0C);
          leftIndex = args->leftStep + leftIndex;
          rightIndex = args->rightStep + rightIndex;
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


// ==== CircleFunctionEval @ 001d0800  size 2992  callers: ScalarKernelCircle

/* sel circle x on SANE extended (selector and x on the stack). Jump table at $1D13B0 for -7..7:
    0 sqrt(1-x^2) | 1 sin | 2 cos | 3 tan | 4 sqrt(1+x^2) | 5 sinh (Exp1X) | 6 cosh (ExpX,
   (e+1/e)/2) | 7 tanh (Exp1X(-2|x|))
    -1 asin = atan(x/sqrt(1-x^2)) | -2 acos = 2 atan(sqrt((1-x)/(1+x))) | -3 atan | -4 sqrt(x^2-1) |
   -5 asinh, -6 acosh,
    -7 atanh (Ln1X forms). 2^-33 (ScalbX) is the small-|x| threshold. Only an unknown selector gives
   errDomain: arguments
    outside a function's domain (-1 circle 2, -6 circle 0.5, -7 circle 2, 0 circle 2) return SANE
   NaN instead. */

APLError __consulair CircleFunctionEval(void)

{
  extended80 x;
  extended80 x_00;
  extended80 x_01;
  extended80 x_02;
  extended80 x_03;
  extended80 x_04;
  extended80 x_05;
  extended80 x_06;
  extended80 x_07;
  extended80 x_08;
  extended80 x_09;
  extended80 x_10;
  extended80 x_11;
  extended80 x_12;
  extended80 x_13;
  extended80 x_14;
  extended80 x_15;
  extended80 x_16;
  extended80 x_17;
  extended80 x_18;
  extended80 x_19;
  extended80 x_20;
  extended80 x_21;
  extended80 x_22;
  extended80 x_23;
  extended80 x_24;
  extended80 x_25;
  extended80 x_26;
  extended80 x_27;
  extended80 x_28;
  extended80 x_29;
  extended80 x_30;
  extended80 x_31;
  extended80 x_32;
  extended80 x_33;
  extended80 x_34;
  extended80 x_35;
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 extraout_A1;
  undefined4 extraout_A1_00;
  undefined4 extraout_A1_01;
  undefined4 extraout_A1_02;
  undefined4 *extraout_A1_03;
  undefined4 extraout_A2;
  int extraout_A2_00;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  uint16_t *puVar6;
  char cVar7;
  bool bVar8;
  char cVar9;
  extended80 *in_stack_00000004;
  undefined4 in_stack_00000008;
  extended80 *in_stack_0000000c;
  extended80 *in_stack_00000010;
  undefined2 in_stack_00000014;
  extended80 aeStackY_5e2 [128];
  undefined4 in_stack_ffffff26;
  undefined2 in_stack_ffffff2a;
  undefined2 in_stack_ffffff2c;
  undefined2 in_stack_ffffff2e;
  undefined4 in_stack_ffffff30;
  undefined4 in_stack_ffffff34;
  undefined2 in_stack_ffffff38;
  undefined2 uVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  undefined2 in_stack_ffffff52;
  undefined2 in_stack_ffffff54;
  uint16_t *puVar13;
  extended80 *dst;
  undefined2 in_stack_ffffff60;
  undefined1 *puVar14;
  undefined2 in_stack_ffffff62;
  undefined2 in_stack_ffffff64;
  undefined2 uVar15;
  undefined2 in_stack_ffffff66;
  undefined2 uVar16;
  undefined2 in_stack_ffffff68;
  undefined1 *puVar17;
  undefined2 in_stack_ffffff6a;
  undefined1 *puVar18;
  undefined2 in_stack_ffffff6c;
  undefined2 in_stack_ffffff6e;
  undefined2 in_stack_ffffff70;
  undefined2 uVar19;
  undefined2 in_stack_ffffff8c;
  undefined2 in_stack_ffffff8e;
  uint16_t uStack_70;
  undefined4 uStack_6e;
  undefined2 uVar20;
  undefined2 in_stack_ffffffa0;
  undefined2 in_stack_ffffffa2;
  undefined2 in_stack_ffffffa4;
  undefined4 uVar21;
  extended80 *peVar22;
  extended80 *in_stack_ffffffb8;
  extended80 *in_stack_ffffffbc;
  undefined2 in_stack_ffffffc0;
  extended80 *in_stack_ffffffc2;
  undefined1 auStack_38 [4];
  extended80 aeStack_34 [2];
  undefined1 auStack_20 [8];
  undefined2 uStack_18;
  undefined1 auStack_16 [14];
  undefined *frameMarker;
  
  frameMarker = auStack_16 + 0x12;
  x_35._0_4_ = in_stack_ffffffb8;
  x_35.mantissa._2_4_ = in_stack_ffffffbc;
  x_35.mantissa._6_2_ = in_stack_ffffffc0;
  ScalbX((int)auStack_16,x_35,in_stack_ffffffc2);
  uVar10 = SUB42(in_stack_00000010,0);
  uVar20 = (undefined2)((uint)in_stack_00000010 >> 0x10);
  switch(in_stack_00000008) {
  case 0:
    x_13._0_4_ = in_stack_0000000c;
    x_13.mantissa._2_2_ = uVar20;
    x_13.mantissa._4_2_ = uVar10;
    x_13.mantissa._6_2_ = in_stack_00000014;
    XpwrI(x_13,2,(extended80 *)(auStack_38 + -0x10));
    peVar22 = (extended80 *)(auStack_38 + -6);
    _L2X(1,peVar22);
    puVar18 = auStack_38 + -0x10;
    uVar20 = 2;
    puVar2 = (undefined4 *)_Pack4();
    x_21.sgn_and_exp = uVar20;
    x_21.mantissa._0_2_ = (short)((uint)peVar22 >> 0x10);
    x_21.mantissa._2_2_ = (short)peVar22;
    x_21.mantissa._4_2_ = (short)((uint)puVar18 >> 0x10);
    x_21.mantissa._6_2_ = (short)puVar18;
    SqrtX(x_21,(extended80 *)*puVar2);
    break;
  case 1:
    x_25._0_4_ = in_stack_0000000c;
    x_25.mantissa._2_4_ = in_stack_00000010;
    x_25.mantissa._6_2_ = in_stack_00000014;
    SinX(x_25,in_stack_00000004);
    break;
  case 2:
    x_26._0_4_ = in_stack_0000000c;
    x_26.mantissa._2_4_ = in_stack_00000010;
    x_26.mantissa._6_2_ = in_stack_00000014;
    CosX(x_26,in_stack_00000004);
    break;
  case 3:
    x_27._0_4_ = in_stack_0000000c;
    x_27.mantissa._2_4_ = in_stack_00000010;
    x_27.mantissa._6_2_ = in_stack_00000014;
    TanX(x_27,in_stack_00000004);
    break;
  case 4:
    x_14._0_4_ = in_stack_0000000c;
    x_14.mantissa._2_2_ = uVar20;
    x_14.mantissa._4_2_ = uVar10;
    x_14.mantissa._6_2_ = in_stack_00000014;
    XpwrI(x_14,2,(extended80 *)(auStack_38 + -0x10));
    peVar22 = (extended80 *)(auStack_38 + -6);
    _L2X(1,peVar22);
    puVar18 = auStack_38 + -0x10;
    uVar20 = 0;
    _Pack4();
    x_22.sgn_and_exp = uVar20;
    x_22.mantissa._0_2_ = (short)((uint)puVar18 >> 0x10);
    x_22.mantissa._2_2_ = (short)puVar18;
    x_22.mantissa._4_2_ = (short)((uint)peVar22 >> 0x10);
    x_22.mantissa._6_2_ = (short)peVar22;
    SqrtX(x_22,in_stack_ffffffb8);
    break;
  case 5:
    uVar21 = 0x1d10b4;
    x_32._0_4_ = in_stack_0000000c;
    x_32.mantissa._2_2_ = uVar20;
    x_32.mantissa._4_2_ = uVar10;
    x_32.mantissa._6_2_ = in_stack_00000014;
    AbsX(x_32,(extended80 *)auStack_20);
    cVar7 = '\0';
    cVar9 = '\0';
    _Pack4();
    puVar5 = auStack_38 + -0x1a;
    if (cVar9 == cVar7) {
      x_23.sgn_and_exp = in_stack_ffffffa0;
      x_23.mantissa._0_2_ = in_stack_ffffffa2;
      x_23.mantissa._2_2_ = in_stack_ffffffa4;
      x_23.mantissa._4_4_ = uVar21;
      Exp1X(x_23,(extended80 *)auStack_20._0_4_);
      InfX((extended80 *)(auStack_38 + -0x10));
      bVar8 = false;
      _Pack4();
      puVar5 = auStack_38 + -0x24;
      if (!bVar8) {
        _L2X(1,(extended80 *)(auStack_38 + -0x10));
        _Pack4();
        uStack_6e = auStack_38 + -6;
        uStack_70 = 6;
        _Pack4();
        _Pack4();
        _Pack4();
        puVar5 = auStack_38 + -0x4c;
      }
    }
    *(undefined1 **)(puVar5 + -0x2c) = auStack_38 + -0x10;
    *(undefined4 *)(puVar5 + -0x44) = 0x1d119e;
    CopySignX(*(extended80 *)(puVar5 + -0x40),*(extended80 *)(puVar5 + -0x36),
              *(extended80 **)(puVar5 + -0x2c));
    *(undefined4 *)in_stack_00000004 = auStack_20._0_4_;
    *(undefined4 *)((int)&in_stack_00000004->mantissa + 2) = auStack_20._4_4_;
    *(undefined2 *)((int)&in_stack_00000004->mantissa + 6) = uStack_18;
    break;
  case 6:
    peVar22 = (extended80 *)auStack_20;
    x_17._0_4_ = in_stack_0000000c;
    x_17.mantissa._2_2_ = uVar20;
    x_17.mantissa._4_2_ = uVar10;
    x_17.mantissa._6_2_ = in_stack_00000014;
    AbsX(x_17,(extended80 *)(auStack_38 + -0x10));
    x_33._0_4_ = in_stack_ffffffb8;
    x_33.mantissa._2_2_ = (short)((uint)in_stack_ffffffbc >> 0x10);
    x_33.mantissa._4_2_ = (short)in_stack_ffffffbc;
    x_33.mantissa._6_2_ = in_stack_ffffffc0;
    ExpX(x_33,peVar22);
    uVar21 = kHalfX._0_4_;
    uVar1 = kHalfX.mantissa._2_4_;
    uVar20 = kHalfX.mantissa._6_2_;
    _Pack4();
    _Pack4();
    _Pack4();
    uStack_6e = auStack_38 + -0x10;
    uStack_70 = 0;
    _Pack4();
    *(undefined4 *)in_stack_00000004 = uVar21;
    *(undefined4 *)((int)&in_stack_00000004->mantissa + 2) = uVar1;
    *(undefined2 *)((int)&in_stack_00000004->mantissa + 6) = uVar20;
    break;
  case 7:
    x_34._0_4_ = in_stack_0000000c;
    x_34.mantissa._2_2_ = uVar20;
    x_34.mantissa._4_2_ = uVar10;
    x_34.mantissa._6_2_ = in_stack_00000014;
    AbsX(x_34,(extended80 *)auStack_20);
    cVar7 = '\0';
    cVar9 = '\0';
    _Pack4();
    puVar6 = (uint16_t *)(auStack_38 + -0x1a);
    if (cVar9 == cVar7) {
      peVar22 = (extended80 *)(auStack_38 + -6);
      _L2X(-2,peVar22);
      puVar18 = auStack_38 + -0x10;
      uVar20 = 4;
      uStack_6e._0_2_ = 0x1d;
      uStack_6e._2_2_ = 0x12ea;
      _Pack4();
      uStack_6e._0_2_ = 0x1d;
      uStack_6e._2_2_ = 0x1300;
      x_19.sgn_and_exp = uVar20;
      x_19.mantissa._0_2_ = (short)((uint)puVar18 >> 0x10);
      x_19.mantissa._2_2_ = (short)puVar18;
      x_19.mantissa._4_2_ = (short)((uint)peVar22 >> 0x10);
      x_19.mantissa._6_2_ = (short)peVar22;
      Exp1X(x_19,(extended80 *)CONCAT22(in_stack_ffffffa0,in_stack_ffffffa2));
      _NEGX((extended80 *)auStack_20,(extended80 *)(auStack_38 + -0x10));
      _L2X(2,(extended80 *)(auStack_38 + -6));
      _Pack4();
      uStack_6e._0_2_ = (undefined2)((uint)extraout_A1_02 >> 0x10);
      uStack_6e._2_2_ = (undefined2)extraout_A1_02;
      uStack_70 = 6;
      _Pack4();
      puVar6 = &uStack_70;
      auStack_20._0_4_ = *extraout_A1_03;
      auStack_20._4_4_ = extraout_A1_03[1];
      uStack_18 = *(undefined2 *)(extraout_A1_03 + 2);
    }
    *(undefined1 **)((int)puVar6 + -0x2c) = auStack_38 + -0x10;
    *(undefined4 *)((int)puVar6 + -0x44) = 0x1d1376;
    CopySignX(*(extended80 *)((int)puVar6 + -0x40),*(extended80 *)((int)puVar6 + -0x36),
              *(extended80 **)((int)puVar6 + -0x2c));
    *(undefined4 *)in_stack_00000004 = auStack_20._0_4_;
    *(undefined4 *)((int)&in_stack_00000004->mantissa + 2) = auStack_20._4_4_;
    *(undefined2 *)((int)&in_stack_00000004->mantissa + 6) = uStack_18;
    break;
  case 0xfffffff9:
    x_28._0_4_ = in_stack_0000000c;
    x_28.mantissa._2_2_ = uVar20;
    x_28.mantissa._4_2_ = uVar10;
    x_28.mantissa._6_2_ = in_stack_00000014;
    AbsX(x_28,(extended80 *)auStack_20);
    cVar7 = '\0';
    cVar9 = '\0';
    _Pack4();
    puVar3 = auStack_38 + -0x1a;
    if (cVar9 == cVar7) {
      _L2X(2,(extended80 *)&uStack_70);
      _Pack4();
      peVar22 = (extended80 *)(auStack_38 + -0x2e);
      _L2X(1,peVar22);
      uVar15 = 2;
      uVar21 = _Pack4();
      uVar11 = (undefined2)((uint)uVar21 >> 0x10);
      uVar12 = (undefined2)uVar21;
      uVar10 = (undefined2)((uint)extraout_A1 >> 0x10);
      uVar16 = (undefined2)extraout_A1;
      uVar20 = 6;
      _Pack4();
      x_07.sgn_and_exp = uVar20;
      x_07.mantissa._0_2_ = uVar10;
      x_07.mantissa._2_2_ = uVar16;
      x_07.mantissa._4_2_ = uVar11;
      x_07.mantissa._6_2_ = uVar12;
      Ln1X(x_07,(extended80 *)CONCAT22(uVar15,(short)((uint)peVar22 >> 0x10)));
      _Pack4();
      puVar3 = auStack_38 + -0x42;
      auStack_20._0_4_ = in_stack_ffffffb8;
      auStack_20._4_4_ = in_stack_ffffffbc;
      uStack_18 = in_stack_ffffffc0;
    }
    *(undefined1 **)(puVar3 + -0x2c) = auStack_38 + -0x10;
    *(undefined4 *)(puVar3 + -0x44) = 0x1d0906;
    CopySignX(*(extended80 *)(puVar3 + -0x40),*(extended80 *)(puVar3 + -0x36),
              *(extended80 **)(puVar3 + -0x2c));
    *(undefined4 *)in_stack_00000004 = auStack_20._0_4_;
    *(undefined4 *)((int)&in_stack_00000004->mantissa + 2) = auStack_20._4_4_;
    *(undefined2 *)((int)&in_stack_00000004->mantissa + 6) = uStack_18;
    break;
  case 0xfffffffa:
    x_29._0_4_ = in_stack_0000000c;
    x_29.mantissa._2_2_ = uVar20;
    x_29.mantissa._4_2_ = uVar10;
    x_29.mantissa._6_2_ = in_stack_00000014;
    AbsX(x_29,(extended80 *)auStack_20);
    uVar20 = auStack_20._0_2_;
    uVar10 = auStack_20._2_2_;
    peVar22 = (extended80 *)(auStack_38 + -0x40);
    _L2X(1,peVar22);
    puVar18 = auStack_38 + -0x4a;
    uVar16 = 0;
    _Pack4();
    x_11.sgn_and_exp = uVar16;
    x_11.mantissa._0_2_ = (short)((uint)puVar18 >> 0x10);
    x_11.mantissa._2_2_ = (short)puVar18;
    x_11.mantissa._4_2_ = (short)((uint)peVar22 >> 0x10);
    x_11.mantissa._6_2_ = (short)peVar22;
    SqrtX(x_11,(extended80 *)CONCAT22(uVar20,uVar10));
    peVar22 = (extended80 *)(auStack_38 + -0x40);
    _L2X(1,peVar22);
    puVar14 = auStack_38 + -0x4a;
    uVar20 = 2;
    _Pack4();
    uVar10 = 0x1d;
    x_08.sgn_and_exp = uVar20;
    x_08.mantissa._0_2_ = (short)((uint)puVar14 >> 0x10);
    x_08.mantissa._2_2_ = (short)puVar14;
    x_08.mantissa._4_2_ = (short)((uint)peVar22 >> 0x10);
    x_08.mantissa._6_2_ = (short)peVar22;
    SqrtX(x_08,(extended80 *)CONCAT22(uVar16,(short)((uint)puVar18 >> 0x10)));
    uStack_70 = (uint16_t)(auStack_38 + -0x10);
    _Pack4();
    uVar16 = auStack_20._0_2_;
    uVar11 = auStack_20._2_2_;
    peVar22 = (extended80 *)(auStack_38 + -0x40);
    _L2X(1,peVar22);
    puVar18 = auStack_38 + -0x4a;
    uVar20 = 2;
    _Pack4(uVar10);
    x_04.sgn_and_exp = uVar20;
    x_04.mantissa._0_2_ = (short)((uint)puVar18 >> 0x10);
    x_04.mantissa._2_2_ = (short)puVar18;
    x_04.mantissa._4_2_ = (short)((uint)peVar22 >> 0x10);
    x_04.mantissa._6_2_ = (short)peVar22;
    SqrtX(x_04,(extended80 *)CONCAT22(in_stack_ffffff52,in_stack_ffffff54));
    puVar18 = auStack_38 + -6;
    puVar14 = auStack_38 + -0x10;
    uVar20 = 4;
    _Pack4();
    x_16.sgn_and_exp = uVar20;
    x_16.mantissa._0_2_ = (short)((uint)puVar14 >> 0x10);
    x_16.mantissa._2_2_ = (short)puVar14;
    x_16.mantissa._4_2_ = (short)((uint)puVar18 >> 0x10);
    x_16.mantissa._6_2_ = (short)puVar18;
    Ln1X(x_16,(extended80 *)CONCAT22(uVar16,uVar11));
    break;
  case 0xfffffffb:
    x_30._0_4_ = in_stack_0000000c;
    x_30.mantissa._2_2_ = uVar20;
    x_30.mantissa._4_2_ = uVar10;
    x_30.mantissa._6_2_ = in_stack_00000014;
    AbsX(x_30,(extended80 *)auStack_20);
    cVar7 = '\0';
    cVar9 = '\0';
    _Pack4();
    puVar4 = auStack_38 + -0x1a;
    if (cVar9 == cVar7) {
      x_01._0_4_ = in_stack_ffffff30;
      x_01.mantissa._2_4_ = in_stack_ffffff34;
      x_01.mantissa._6_2_ = in_stack_ffffff38;
      XpwrI(x_01,auStack_20._0_4_,(extended80 *)auStack_20._4_4_);
      peVar22 = (extended80 *)(auStack_38 + -0x3c);
      _L2X(1,peVar22);
      uVar11 = 6;
      uVar21 = _Pack4();
      dst = (extended80 *)(auStack_38 + -0x46);
      _L2X(1,dst);
      uVar10 = (undefined2)((uint)uVar21 >> 0x10);
      uVar16 = (undefined2)uVar21;
      uVar20 = 0;
      _Pack4();
      x_05.sgn_and_exp = uVar20;
      x_05.mantissa._0_2_ = uVar10;
      x_05.mantissa._2_2_ = uVar16;
      x_05.mantissa._4_2_ = (short)((uint)dst >> 0x10);
      x_05.mantissa._6_2_ = (short)dst;
      SqrtX(x_05,(extended80 *)CONCAT22(uVar11,(short)((uint)peVar22 >> 0x10)));
      _L2X(1,(extended80 *)(auStack_38 + -6));
      _Pack4();
      _Pack4();
      puVar18 = auStack_38 + -0x10;
      uVar10 = 6;
      _Pack4();
      puVar14 = auStack_20;
      puVar17 = auStack_38 + -0x10;
      uVar20 = 0;
      _Pack4();
      x_09.sgn_and_exp = uVar20;
      x_09.mantissa._0_2_ = (short)((uint)puVar17 >> 0x10);
      x_09.mantissa._2_2_ = (short)puVar17;
      x_09.mantissa._4_2_ = (short)((uint)puVar14 >> 0x10);
      x_09.mantissa._6_2_ = (short)puVar14;
      Ln1X(x_09,(extended80 *)CONCAT22(uVar10,(short)((uint)puVar18 >> 0x10)));
      puVar4 = (undefined1 *)((int)&aeStackY_5e2[0x88].mantissa + 2);
    }
    *(undefined1 **)(puVar4 + -0x2c) = auStack_38 + -0x10;
    *(undefined4 *)(puVar4 + -0x44) = 0x1d0bc4;
    CopySignX(*(extended80 *)(puVar4 + -0x40),*(extended80 *)(puVar4 + -0x36),
              *(extended80 **)(puVar4 + -0x2c));
    *(undefined4 *)in_stack_00000004 = auStack_20._0_4_;
    *(undefined4 *)((int)&in_stack_00000004->mantissa + 2) = auStack_20._4_4_;
    *(undefined2 *)((int)&in_stack_00000004->mantissa + 6) = uStack_18;
    break;
  case 0xfffffffc:
    x_12._0_4_ = in_stack_0000000c;
    x_12.mantissa._2_2_ = uVar20;
    x_12.mantissa._4_2_ = uVar10;
    x_12.mantissa._6_2_ = in_stack_00000014;
    XpwrI(x_12,2,(extended80 *)(auStack_38 + -0x10));
    peVar22 = (extended80 *)(auStack_38 + -6);
    _L2X(1,peVar22);
    puVar18 = auStack_38 + -0x10;
    uVar20 = 2;
    _Pack4();
    x_20.sgn_and_exp = uVar20;
    x_20.mantissa._0_2_ = (short)((uint)puVar18 >> 0x10);
    x_20.mantissa._2_2_ = (short)puVar18;
    x_20.mantissa._4_2_ = (short)((uint)peVar22 >> 0x10);
    x_20.mantissa._6_2_ = (short)peVar22;
    SqrtX(x_20,in_stack_ffffffb8);
    break;
  case 0xfffffffd:
    x_24._0_4_ = in_stack_0000000c;
    x_24.mantissa._2_4_ = in_stack_00000010;
    x_24.mantissa._6_2_ = in_stack_00000014;
    AtanX(x_24,in_stack_00000004);
    break;
  case 0xfffffffe:
    puVar13 = &uStack_70;
    _L2X(1,aeStackY_5e2 + 0x86);
    _Pack4(2,aeStackY_5e2 + 0x86,auStack_20,puVar13);
    peVar22 = aeStackY_5e2 + 0x87;
    _L2X(1,peVar22);
    uVar10 = 0;
    uVar1 = _Pack4((short)peVar22,auStack_20);
    uVar20 = 6;
    uVar21 = extraout_A1_00;
    _Pack4();
    x_00.sgn_and_exp = uVar20;
    x_00.mantissa._0_4_ = uVar21;
    x_00.mantissa._4_4_ = uVar1;
    SqrtX(x_00,(extended80 *)CONCAT22(uVar10,(short)((uint)peVar22 >> 0x10)));
    x_10.sgn_and_exp = in_stack_ffffff64;
    x_10.mantissa._0_2_ = in_stack_ffffff66;
    x_10.mantissa._2_2_ = in_stack_ffffff68;
    x_10.mantissa._4_2_ = in_stack_ffffff6a;
    x_10.mantissa._6_2_ = in_stack_ffffff6c;
    AtanX(x_10,(extended80 *)CONCAT22(in_stack_ffffff6e,in_stack_ffffff70));
    _L2X(2,(extended80 *)(auStack_38 + -6));
    uStack_6e = auStack_38 + -0x10;
    uStack_70 = 4;
    _Pack4();
    *(extended80 **)in_stack_00000004 = in_stack_ffffffb8;
    *(extended80 **)((int)&in_stack_00000004->mantissa + 2) = in_stack_ffffffbc;
    *(undefined2 *)((int)&in_stack_00000004->mantissa + 6) = in_stack_ffffffc0;
    break;
  case 0xffffffff:
    x_31._0_4_ = in_stack_0000000c;
    x_31.mantissa._2_2_ = uVar20;
    x_31.mantissa._4_2_ = uVar10;
    x_31.mantissa._6_2_ = in_stack_00000014;
    AbsX(x_31,(extended80 *)auStack_20);
    cVar7 = '\0';
    cVar9 = '\0';
    _Pack4();
    if (cVar9 == cVar7) {
      x_02._0_4_ = in_stack_ffffff30;
      x_02.mantissa._2_4_ = in_stack_ffffff34;
      x_02.mantissa._6_2_ = in_stack_ffffff38;
      XpwrI(x_02,auStack_20._0_4_,(extended80 *)auStack_20._4_4_);
      _L2X(1,(extended80 *)(auStack_38 + -0x3c));
      _Pack4();
      _L2X(1,(extended80 *)(auStack_38 + -0x46));
      uVar21 = _Pack4(2,(short)((uint)(auStack_38 + -0x46) >> 0x10));
      _L2X(2,(extended80 *)(auStack_38 + -0x32));
      uVar12 = (undefined2)((uint)uVar21 >> 0x10);
      uVar11 = 4;
      _Pack4((short)uVar21,(extended80 *)(auStack_38 + -0x32));
      uVar10 = (undefined2)((uint)extraout_A1_01 >> 0x10);
      uVar16 = (undefined2)extraout_A1_01;
      uVar20 = 2;
      uVar21 = extraout_A2;
      _Pack4();
      uVar15 = (undefined2)((uint)*(undefined4 *)(extraout_A2_00 + 4) >> 0x10);
      uVar19 = (undefined2)*(undefined4 *)(extraout_A2_00 + 4);
      x_03.sgn_and_exp = uVar20;
      x_03.mantissa._0_4_ = uVar21;
      x_03.mantissa._4_2_ = uVar10;
      x_03.mantissa._6_2_ = uVar16;
      SqrtX(x_03,(extended80 *)CONCAT22(uVar11,uVar12));
      puVar18 = auStack_38 + -0x10;
      puVar14 = auStack_38 + -6;
      uVar20 = 6;
      _Pack4();
      x_15.sgn_and_exp = uVar20;
      x_15.mantissa._0_2_ = (short)((uint)puVar14 >> 0x10);
      x_15.mantissa._2_2_ = (short)puVar14;
      x_15.mantissa._4_2_ = (short)((uint)puVar18 >> 0x10);
      x_15.mantissa._6_2_ = (short)puVar18;
      AtanX(x_15,(extended80 *)CONCAT22(uVar15,uVar19));
    }
    else {
      cVar7 = '\0';
      cVar9 = '\0';
      _Pack4();
      if (cVar9 == cVar7) {
        x._0_4_ = in_stack_ffffff26;
        x.mantissa._2_2_ = in_stack_ffffff2a;
        x.mantissa._4_2_ = in_stack_ffffff2c;
        x.mantissa._6_2_ = in_stack_ffffff2e;
        XpwrI(x,2,(extended80 *)(auStack_38 + -0x46));
        peVar22 = (extended80 *)(auStack_38 + -0x3c);
        _L2X(1,peVar22);
        puVar18 = auStack_38 + -0x46;
        uVar20 = 2;
        _Pack4();
        x_06.sgn_and_exp = uVar20;
        x_06.mantissa._0_2_ = (short)((uint)peVar22 >> 0x10);
        x_06.mantissa._2_2_ = (short)peVar22;
        x_06.mantissa._4_2_ = (short)((uint)puVar18 >> 0x10);
        x_06.mantissa._6_2_ = (short)puVar18;
        SqrtX(x_06,(extended80 *)CONCAT22(in_stack_ffffff60,in_stack_ffffff62));
        puVar18 = auStack_38 + -0x10;
        puVar14 = auStack_38 + -6;
        uVar20 = 6;
        _Pack4();
        x_18.sgn_and_exp = uVar20;
        x_18.mantissa._0_2_ = (short)((uint)puVar14 >> 0x10);
        x_18.mantissa._2_2_ = (short)puVar14;
        x_18.mantissa._4_2_ = (short)((uint)puVar18 >> 0x10);
        x_18.mantissa._6_2_ = (short)puVar18;
        AtanX(x_18,(extended80 *)CONCAT22(in_stack_ffffff8c,in_stack_ffffff8e));
      }
      else {
        auStack_20._0_4_ = in_stack_0000000c;
        auStack_20._4_4_ = in_stack_00000010;
        uStack_18 = in_stack_00000014;
      }
    }
    *(undefined4 *)in_stack_00000004 = auStack_20._0_4_;
    *(undefined4 *)((int)&in_stack_00000004->mantissa + 2) = auStack_20._4_4_;
    *(undefined2 *)((int)&in_stack_00000004->mantissa + 6) = uStack_18;
    break;
  default:
    return errDomain;
  }
  return errNone;
}


