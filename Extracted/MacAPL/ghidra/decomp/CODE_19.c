// ==== MonMagnitude @ 00130000  size 588  callers: MonMagnitude

/* \ [high; C1_math] */

APLError __consulair MonMagnitude(void)

{
  byte rank;
  APLType AVar1;
  APLError AVar2;
  int iVar3;
  extended80 *local_2c;
  extended80 *local_28;
  uint local_1c;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar2 = PeekValue(local_10,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  _HLock((Handle)local_10[0]);
  local_1c = ValueCount(local_10[0]);
  local_28 = (extended80 *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  rank = (*local_10[0])->rank;
  AVar1 = (*local_10[0])->type;
  if (AVar1 == tInt) {
    AVar2 = NewValue(&local_14,(char *)0x0,tInt,rank,local_1c);
    if (AVar2 != errNone) {
      return AVar2;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      iVar3 = *(int *)local_28;
      if (iVar3 < 0) {
        iVar3 = -iVar3;
      }
      *(int *)local_2c = iVar3;
      local_2c = (extended80 *)((int)local_2c + 4);
      local_28 = (extended80 *)((int)&local_28->mantissa + 2);
    }
  }
  else {
    if (AVar1 != tFloat) {
      if ((((AVar1 == tByteBool) || (AVar1 == tPict)) || (AVar1 == tBits)) ||
         (AVar1 == tPictureBits)) {
        _HUnlock((Handle)local_10[0]);
        return errNone;
      }
      _HUnlock((Handle)local_10[0]);
      return errDomain;
    }
    AVar2 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    if (AVar2 != errNone) {
      return AVar2;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      AbsX(*local_28,local_2c);
      local_2c = local_2c + 1;
      local_28 = local_28 + 1;
    }
  }
  for (local_1c = 0; (int)local_1c < (int)(uint)rank; local_1c = local_1c + 1) {
    (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
  }
  _HUnlock((Handle)local_10[0]);
  PopAndDispose();
  AVar2 = PushValue(local_14);
  return AVar2;
}


// ==== MonCeiling @ 00130250  size 688  callers: MonCeiling

/* ceiling B, result int of B's shape. ct = quad-CT. Ints copied; floats: x >= 0 -> TruncX(x + (1 -
   ct)) (right);
    BUG x < 0 -> TruncX(x + ct) ($1303AA-$1303FE): FOTTI truncates toward zero, so a negative
   whole-number float comes
    out one too high (ceiling -2.0 = -1, ceiling -1.0 = 0). Booleans, pictures and bitmaps are
   returned unchanged (identity). */

APLError __consulair MonCeiling(void)

{
  byte rank_00;
  APLType AVar1;
  APLError AVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined2 *puVar5;
  bool bVar6;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined2 uStack_88;
  undefined4 uStack_76;
  undefined2 local_72;
  extended80 *local_70;
  extended80 *peStack_6c;
  extended80 tmpX;
  extended80 oneMinusCT;
  extended80 ct;
  int *dst;
  extended80 *src;
  uint rank;
  uint count_or_i;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  peStack_6c = (extended80 *)0x130264;
  AVar2 = PeekValue(&value,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  peStack_6c = (extended80 *)0x13027e;
  _HLock((Handle)value);
  peStack_6c = (extended80 *)0x130286;
  count_or_i = ValueCount(value);
  src = (extended80 *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  rank_00 = (*value)->rank;
  AVar1 = (*value)->type;
  if (AVar1 != tInt) {
    if (AVar1 == tFloat) {
      peStack_6c = (extended80 *)0x1302f4;
      AVar2 = NewValue(&result,(char *)0x0,tInt,rank_00,count_or_i);
      if (AVar2 != errNone) {
        peStack_6c = (extended80 *)0x130306;
        _HUnlock((Handle)value);
        return AVar2;
      }
      dst = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
      iVar3 = (int)gCurTask;
      ct._0_4_ = *(undefined4 *)&gTasks[iVar3].quadCT;
      ct.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
      ct.mantissa._6_2_ = (undefined2)gTasks[iVar3].quadCT.mantissa;
      peStack_6c = (extended80 *)0x130360;
      _L2X(1,&tmpX);
      peStack_6c = &ct;
      local_72 = 2;
      uStack_76 = 0x13036c;
      local_70 = &tmpX;
      puVar4 = (undefined4 *)_Pack4();
      puVar5 = &local_72;
      oneMinusCT._0_4_ = *puVar4;
      oneMinusCT.mantissa._2_4_ = puVar4[1];
      oneMinusCT.mantissa._6_2_ = *(undefined2 *)(puVar4 + 2);
      while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
        *(undefined4 *)((int)puVar5 + -4) = 0x13039c;
        _L2X(0,&tmpX);
        *(extended80 **)((int)puVar5 + -4) = &tmpX;
        *(extended80 **)((int)puVar5 + -8) = src;
        *(undefined2 *)((int)puVar5 + -10) = 10;
        bVar6 = false;
        *(undefined4 *)((int)puVar5 + -0xe) = 0x1303a6;
        _Pack4();
        if (bVar6) {
          *(extended80 **)((int)puVar5 + -0x36) = &tmpX;
          uStack_90 = *(undefined4 *)src;
          uStack_8c = *(undefined4 *)((int)&src->mantissa + 2);
          uStack_88 = (undefined2)src->mantissa;
          *(extended80 **)((int)puVar5 + -0x44) = &ct;
          *(undefined4 **)((int)puVar5 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar5 + -0x4a) = 0;
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x1303d6;
          _Pack4();
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x1303ec;
          TruncX(*(extended80 *)((int)puVar5 + -0x4a),*(extended80 **)((int)puVar5 + -0x40));
          *(undefined4 *)((int)puVar5 + -0x18) = 0x1303fe;
          iVar3 = _X2L(&tmpX);
          *dst = iVar3;
        }
        else {
          *(extended80 **)((int)puVar5 + -0x36) = &tmpX;
          uStack_90 = *(undefined4 *)src;
          uStack_8c = *(undefined4 *)((int)&src->mantissa + 2);
          uStack_88 = (undefined2)src->mantissa;
          *(extended80 **)((int)puVar5 + -0x44) = &oneMinusCT;
          *(undefined4 **)((int)puVar5 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar5 + -0x4a) = 0;
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x130430;
          _Pack4();
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x130446;
          TruncX(*(extended80 *)((int)puVar5 + -0x4a),*(extended80 **)((int)puVar5 + -0x40));
          *(undefined4 *)((int)puVar5 + -0x18) = 0x130458;
          iVar3 = _X2L(&tmpX);
          *dst = iVar3;
        }
        puVar5 = (undefined2 *)((int)puVar5 + -0x14);
        dst = dst + 1;
        src = src + 1;
      }
      for (count_or_i = 0; (int)count_or_i < (int)(uint)rank_00; count_or_i = count_or_i + 1) {
        (&(*result)[1].size)[count_or_i] = (&(*value)[1].size)[count_or_i];
      }
      *(undefined4 *)((int)puVar5 + -4) = 0x1304e8;
      _HUnlock((Handle)value);
      *(undefined4 *)((int)puVar5 + -4) = 0x1304ec;
      PopAndDispose();
      *(undefined4 *)((int)puVar5 + -4) = 0x1304f8;
      AVar2 = PushValue(result);
      return AVar2;
    }
    if ((((AVar1 != tByteBool) && (AVar1 != tPict)) && (AVar1 != tBits)) && (AVar1 != tPictureBits))
    {
      peStack_6c = (extended80 *)0x130474;
      _HUnlock((Handle)value);
      return errDomain;
    }
  }
  peStack_6c = (extended80 *)0x1302da;
  _HUnlock((Handle)value);
  return errNone;
}


// ==== MonNaturalLog @ 00130504  size 780  callers: MonNaturalLog

/* natural log B, result float: LnX on every element (int via L2X, float, byte boolean) with no
   domain check, so
    log 0 gives -INF and log -1 gives NaN instead of DOMAIN ERROR ($13061C, $1306C0). */

APLError __consulair MonNaturalLog(void)

{
  byte rank_00;
  APLType AVar1;
  extended80 x;
  extended80 x_00;
  APLError AVar2;
  extended80 srcX;
  extended80 *dst;
  void *src;
  uint rank;
  uint count_or_i;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&value,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  _HLock((Handle)value);
  count_or_i = ValueCount(value);
  src = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  rank_00 = (*value)->rank;
  AVar1 = (*value)->type;
  if (AVar1 == tInt) {
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      _L2X(*(int *)src,&srcX);
      x._0_4_ = srcX._0_4_;
      x.mantissa._2_4_ = srcX.mantissa._2_4_;
      x.mantissa._6_2_ = srcX.mantissa._6_2_;
      LnX(x,dst);
      dst = dst + 1;
      src = (void *)((int)src + 4);
    }
  }
  else if (AVar1 == tFloat) {
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      LnX(*(extended80 *)src,dst);
      dst = dst + 1;
      src = (void *)((int)src + 10);
    }
  }
  else {
    if (AVar1 != tByteBool) {
      _HUnlock((Handle)value);
      return errDomain;
    }
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      _C2X(*(char *)src,&srcX);
      x_00._0_4_ = srcX._0_4_;
      x_00.mantissa._2_4_ = srcX.mantissa._2_4_;
      x_00.mantissa._6_2_ = srcX.mantissa._6_2_;
      LnX(x_00,dst);
      dst = dst + 1;
      src = (void *)((int)src + 1);
    }
  }
  for (count_or_i = 0; (int)count_or_i < (int)(uint)rank_00; count_or_i = count_or_i + 1) {
    (&(*result)[1].size)[count_or_i] = (&(*value)[1].size)[count_or_i];
  }
  _HUnlock((Handle)value);
  PopAndDispose();
  AVar2 = PushValue(result);
  return AVar2;
}


// ==== MonExponential @ 00130814  size 780  callers: MonExponential

/* *B [high; C1_math] */

APLError __consulair MonExponential(void)

{
  byte rank_00;
  APLType AVar1;
  extended80 x;
  extended80 x_00;
  APLError AVar2;
  extended80 srcX;
  extended80 *dst;
  void *src;
  uint rank;
  uint count_or_i;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&value,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  _HLock((Handle)value);
  count_or_i = ValueCount(value);
  src = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  rank_00 = (*value)->rank;
  AVar1 = (*value)->type;
  if (AVar1 == tInt) {
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      _L2X(*(int *)src,&srcX);
      x._0_4_ = srcX._0_4_;
      x.mantissa._2_4_ = srcX.mantissa._2_4_;
      x.mantissa._6_2_ = srcX.mantissa._6_2_;
      ExpX(x,dst);
      dst = dst + 1;
      src = (void *)((int)src + 4);
    }
  }
  else if (AVar1 == tFloat) {
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      ExpX(*(extended80 *)src,dst);
      dst = dst + 1;
      src = (void *)((int)src + 10);
    }
  }
  else {
    if (AVar1 != tByteBool) {
      _HUnlock((Handle)value);
      return errDomain;
    }
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      _C2X(*(char *)src,&srcX);
      x_00._0_4_ = srcX._0_4_;
      x_00.mantissa._2_4_ = srcX.mantissa._2_4_;
      x_00.mantissa._6_2_ = srcX.mantissa._6_2_;
      ExpX(x_00,dst);
      dst = dst + 1;
      src = (void *)((int)src + 1);
    }
  }
  for (count_or_i = 0; (int)count_or_i < (int)(uint)rank_00; count_or_i = count_or_i + 1) {
    (&(*result)[1].size)[count_or_i] = (&(*value)[1].size)[count_or_i];
  }
  _HUnlock((Handle)value);
  PopAndDispose();
  AVar2 = PushValue(result);
  return AVar2;
}


// ==== MonFactorial @ 00130b24  size 630  callers: MonFactorial

/* !B, result float of B's shape. B goes through ObjToInteger (its loose float test rounds 2.7 to 3,
   so !2.7
    gives 6; other non-integers and every negative float -> errNotInThisVersion: no gamma function).
   Per element n: n < 1 ->
    errDomain (so !0 fails, APL gives 1), the result is disposed but B and the result stay locked
   (the HUnlocks are skipped);
    n <= 12: exact 32-bit product, L2X; n > 12: kFactorialLimitX (12!) times n, n-1, ..., 13 with
   FOMUL. Stored at $130D48. */

APLError __consulair MonFactorial(void)

{
  APLValueHandle ppAVar1;
  APLValueHandle ppAVar2;
  extended80 *peVar3;
  extended80 tmpX;
  extended80 nX;
  int *src;
  extended80 *dst;
  extended80 fact;
  int i_or_product;
  int n;
  uint count;
  APLError err;
  APLValueHandle original;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&value,0);
  ppAVar2 = value;
  if (err == errNone) {
    err = ObjToInteger(&value);
    if (err == errDomain) {
      err = errNotInThisVersion;
    }
    else if (err == errNone) {
      count = ValueCount(value);
      err = NewValue(&result,(char *)0x0,tFloat,(*value)->rank,count);
      peVar3 = &tmpX;
      if (err == errNone) {
        for (i_or_product = 0; (uint)i_or_product < (uint)(*value)->rank;
            i_or_product = i_or_product + 1) {
          (&(*result)[1].size)[i_or_product] = (&(*value)[1].size)[i_or_product];
        }
        _HLock((Handle)value);
        _HLock((Handle)result);
        peVar3 = &tmpX;
        src = (int *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
        dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        while( true ) {
          ppAVar1 = value;
          count = count - 1;
          if (count == 0xffffffff) break;
          n = *src;
          if (n < 1) {
            err = errDomain;
            *(undefined4 *)((int)peVar3 + -4) = 0x130c96;
            DisposeValue(result);
            goto LAB_00130d7e;
          }
          if (n < 0xd) {
            i_or_product = 1;
            for (; n != 0; n = n + -1) {
              *(undefined4 *)((int)peVar3 + -4) = 0x130cc8;
              i_or_product = LMULS(n,i_or_product);
            }
            *(undefined4 *)((int)peVar3 + -4) = 0x130cda;
            _L2X(i_or_product,&fact);
          }
          else {
            fact._0_4_ = kFactorialLimitX._0_4_;
            fact.mantissa._2_4_ = kFactorialLimitX.mantissa._2_4_;
            fact.mantissa._6_2_ = kFactorialLimitX.mantissa._6_2_;
            for (; 0xc < n; n = n + -1) {
              tmpX._0_4_ = fact._0_4_;
              tmpX.mantissa._2_4_ = fact.mantissa._2_4_;
              tmpX.mantissa._6_2_ = fact.mantissa._6_2_;
              *(undefined4 *)((int)peVar3 + -4) = 0x130d20;
              _L2X(n,&nX);
              *(extended80 **)((int)peVar3 + -4) = &nX;
              *(extended80 **)((int)peVar3 + -8) = &tmpX;
              *(undefined2 *)((int)peVar3 + -10) = 4;
              *(undefined4 *)((int)peVar3 + -0xe) = 0x130d2c;
              _Pack4();
              peVar3 = (extended80 *)((int)peVar3 + -10);
              fact._0_4_ = tmpX._0_4_;
              fact.mantissa._2_4_ = tmpX.mantissa._2_4_;
              fact.mantissa._6_2_ = tmpX.mantissa._6_2_;
            }
          }
          *(undefined4 *)dst = fact._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = fact.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = fact.mantissa._6_2_;
          src = src + 1;
          dst = dst + 1;
        }
        *(undefined4 *)((int)peVar3 + -4) = 0x130d68;
        _HUnlock((Handle)ppAVar1);
        ppAVar1 = result;
        *(undefined4 *)((int)peVar3 + -4) = 0x130d6e;
        _HUnlock((Handle)ppAVar1);
        *(undefined4 *)((int)peVar3 + -4) = 0x130d72;
        PopAndDispose();
        *(undefined4 *)((int)peVar3 + -4) = 0x130d7a;
        err = PushValue(result);
      }
LAB_00130d7e:
      if (value != ppAVar2) {
        *(undefined4 *)((int)peVar3 + -4) = 0x130d92;
        DisposeValue(value);
      }
    }
  }
  return err;
}


// ==== MonFloor @ 00130d9a  size 690  callers: MonFloor

/* floor B, result int of B's shape. ct = quad-CT. Floats: x >= 0 -> TruncX(x + ct); x < 0 ->
   TruncX(x - (1 - ct))
    (both right, with tolerance). Booleans, pictures and bitmaps are returned unchanged (identity).
    */

APLError __consulair MonFloor(void)

{
  byte rank_00;
  APLType AVar1;
  APLError AVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined2 *puVar5;
  bool bVar6;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined2 uStack_88;
  undefined4 uStack_76;
  undefined2 uStack_72;
  extended80 *peStack_70;
  extended80 *peStack_6c;
  extended80 tmpX;
  extended80 oneMinusCT;
  extended80 ct;
  int *dst;
  extended80 *src;
  uint rank;
  uint count_or_i;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  peStack_6c = (extended80 *)0x130dae;
  AVar2 = PeekValue(&value,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  peStack_6c = (extended80 *)0x130dc8;
  _HLock((Handle)value);
  peStack_6c = (extended80 *)0x130dd0;
  count_or_i = ValueCount(value);
  src = (extended80 *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  rank_00 = (*value)->rank;
  AVar1 = (*value)->type;
  if (AVar1 != tInt) {
    if (AVar1 == tFloat) {
      peStack_6c = (extended80 *)0x130e3e;
      AVar2 = NewValue(&result,(char *)0x0,tInt,rank_00,count_or_i);
      if (AVar2 != errNone) {
        peStack_6c = (extended80 *)0x130e50;
        _HUnlock((Handle)value);
        return AVar2;
      }
      dst = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
      iVar3 = (int)gCurTask;
      ct._0_4_ = *(undefined4 *)&gTasks[iVar3].quadCT;
      ct.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
      ct.mantissa._6_2_ = (undefined2)gTasks[iVar3].quadCT.mantissa;
      peStack_6c = (extended80 *)0x130eaa;
      _L2X(1,&tmpX);
      peStack_6c = &ct;
      uStack_72 = 2;
      uStack_76 = 0x130eb6;
      peStack_70 = &tmpX;
      puVar4 = (undefined4 *)_Pack4();
      puVar5 = &uStack_72;
      oneMinusCT._0_4_ = *puVar4;
      oneMinusCT.mantissa._2_4_ = puVar4[1];
      oneMinusCT.mantissa._6_2_ = *(undefined2 *)(puVar4 + 2);
      while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
        *(undefined4 *)((int)puVar5 + -4) = 0x130ee6;
        _L2X(0,&tmpX);
        *(extended80 **)((int)puVar5 + -4) = &tmpX;
        *(extended80 **)((int)puVar5 + -8) = src;
        *(undefined2 *)((int)puVar5 + -10) = 10;
        bVar6 = false;
        *(undefined4 *)((int)puVar5 + -0xe) = 0x130ef0;
        _Pack4();
        if (bVar6) {
          *(extended80 **)((int)puVar5 + -0x36) = &tmpX;
          uStack_90 = *(undefined4 *)src;
          uStack_8c = *(undefined4 *)((int)&src->mantissa + 2);
          uStack_88 = (undefined2)src->mantissa;
          *(extended80 **)((int)puVar5 + -0x44) = &oneMinusCT;
          *(undefined4 **)((int)puVar5 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar5 + -0x4a) = 2;
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x130f22;
          _Pack4();
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x130f38;
          TruncX(*(extended80 *)((int)puVar5 + -0x4a),*(extended80 **)((int)puVar5 + -0x40));
          *(undefined4 *)((int)puVar5 + -0x18) = 0x130f4a;
          iVar3 = _X2L(&tmpX);
          *dst = iVar3;
        }
        else {
          *(extended80 **)((int)puVar5 + -0x36) = &tmpX;
          uStack_90 = *(undefined4 *)src;
          uStack_8c = *(undefined4 *)((int)&src->mantissa + 2);
          uStack_88 = (undefined2)src->mantissa;
          *(extended80 **)((int)puVar5 + -0x44) = &ct;
          *(undefined4 **)((int)puVar5 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar5 + -0x4a) = 0;
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x130f7c;
          _Pack4();
          *(undefined4 *)((int)puVar5 + -0x4e) = 0x130f92;
          TruncX(*(extended80 *)((int)puVar5 + -0x4a),*(extended80 **)((int)puVar5 + -0x40));
          *(undefined4 *)((int)puVar5 + -0x18) = 0x130fa4;
          iVar3 = _X2L(&tmpX);
          *dst = iVar3;
        }
        puVar5 = (undefined2 *)((int)puVar5 + -0x14);
        dst = dst + 1;
        src = src + 1;
      }
      for (count_or_i = 0; (int)count_or_i < (int)(uint)rank_00; count_or_i = count_or_i + 1) {
        (&(*result)[1].size)[count_or_i] = (&(*value)[1].size)[count_or_i];
      }
      *(undefined4 *)((int)puVar5 + -4) = 0x131034;
      _HUnlock((Handle)value);
      *(undefined4 *)((int)puVar5 + -4) = 0x131038;
      PopAndDispose();
      *(undefined4 *)((int)puVar5 + -4) = 0x131044;
      AVar2 = PushValue(result);
      return AVar2;
    }
    if ((((AVar1 != tByteBool) && (AVar1 != tPict)) && (AVar1 != tBits)) && (AVar1 != tPictureBits))
    {
      peStack_6c = (extended80 *)0x130fc0;
      _HUnlock((Handle)value);
      return errDomain;
    }
  }
  peStack_6c = (extended80 *)0x130e24;
  _HUnlock((Handle)value);
  return errNone;
}


// ==== MonConjugateIdentity @ 00131050  size 144  callers: MonConjugateIdentity

/* +B (picture → boolean) [high; C1_math] */

APLError __consulair MonConjugateIdentity(void)

{
  APLType AVar1;
  APLValueHandle ppAVar2;
  APLError AVar3;
  APLError AVar4;
  APLError local_18;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  AVar3 = PeekValue(local_10,0);
  ppAVar2 = local_10[0];
  if ((AVar3 == errNone) &&
     (((AVar1 = (*local_10[0])->type, AVar1 == tByteBool || (AVar1 == tPict)) ||
      (AVar1 == tPictureBits)))) {
    AVar4 = ObjToPackedBool(local_10);
    if (AVar4 != errNone) {
      return AVar4;
    }
    AVar3 = errNone;
    if (ppAVar2 != local_10[0]) {
      PopAndDispose();
      AVar3 = PushValue(local_10[0]);
    }
  }
  return AVar3;
}


// ==== MonNegate @ 001310e0  size 876  callers: MonNegate

/* −B [high; C1_math] */

APLError __consulair MonNegate(void)

{
  byte rank_00;
  APLType AVar1;
  APLError AVar2;
  int iVar3;
  undefined4 uVar4;
  extended80 *peVar5;
  extended80 negX;
  void *dst;
  void *src;
  uint rank;
  uint bitIndex;
  uint count_or_i;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&value,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  _HLock((Handle)value);
  count_or_i = ValueCount(value);
  src = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  rank_00 = (*value)->rank;
  AVar1 = (*value)->type;
  if (AVar1 == tInt) {
    AVar2 = NewValue(&result,(char *)0x0,tInt,rank_00,count_or_i);
    peVar5 = &negX;
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      *(int *)dst = -*(int *)src;
      dst = (void *)((int)dst + 4);
      src = (void *)((int)src + 4);
    }
  }
  else if (AVar1 == tFloat) {
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    peVar5 = &negX;
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i != 0) {
      negX._0_4_ = kZeroX_131D9A._0_4_;
      negX.mantissa._2_4_ = kZeroX_131D9A.mantissa._2_4_;
      negX.mantissa._6_2_ = kZeroX_131D9A.mantissa._6_2_;
      *(void **)((int)peVar5 + -4) = src;
      *(extended80 **)((int)peVar5 + -8) = &negX;
      *(undefined2 *)((int)peVar5 + -10) = 2;
      *(undefined4 *)((int)peVar5 + -0xe) = 0x131272;
      _Pack4();
      peVar5 = (extended80 *)((int)peVar5 + -10);
      *(undefined4 *)dst = negX._0_4_;
      *(undefined4 *)((int)dst + 4) = negX.mantissa._2_4_;
      *(undefined2 *)((int)dst + 8) = negX.mantissa._6_2_;
      dst = (void *)((int)dst + 10);
      src = (void *)((int)src + 10);
      count_or_i = count_or_i - 1;
    }
  }
  else if (AVar1 == tByteBool) {
    AVar2 = NewValue(&result,(char *)0x0,tInt,rank_00,count_or_i);
    peVar5 = &negX;
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      *(int *)dst = (int)(short)-*(char *)src;
      dst = (void *)((int)dst + 4);
      src = (void *)((int)src + 1);
    }
  }
  else {
    if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
      _HUnlock((Handle)value);
      return errDomain;
    }
    AVar2 = NewValue(&result,(char *)0x0,tInt,rank_00,count_or_i);
    peVar5 = &negX;
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    bitIndex = 0;
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      iVar3 = GetBit(src,bitIndex);
      if (iVar3 == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = 0xffffffff;
      }
      *(undefined4 *)dst = uVar4;
      dst = (void *)((int)dst + 4);
      bitIndex = bitIndex + 1;
    }
  }
  for (count_or_i = 0; (int)count_or_i < (int)(uint)rank_00; count_or_i = count_or_i + 1) {
    (&(*result)[1].size)[count_or_i] = (&(*value)[1].size)[count_or_i];
  }
  *(undefined4 *)((int)peVar5 + -4) = 0x131434;
  _HUnlock((Handle)value);
  *(undefined4 *)((int)peVar5 + -4) = 0x131438;
  PopAndDispose();
  *(undefined4 *)((int)peVar5 + -4) = 0x131444;
  AVar2 = PushValue(result);
  return AVar2;
}


// ==== MonPiTimes @ 00131450  size 728  callers: MonPiTimes

/* ○B [high; C1_math] */

APLError __consulair MonPiTimes(void)

{
  char value_00;
  byte rank_00;
  APLType AVar1;
  APLError AVar2;
  int iVar3;
  extended80 *peVar4;
  extended80 *peVar5;
  extended80 product;
  extended80 srcX;
  extended80 *dst;
  void *src;
  uint rank;
  uint bitIndex;
  uint count_or_i;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&value,0);
  if (AVar2 == errNone) {
    _HLock((Handle)value);
    count_or_i = ValueCount(value);
    rank_00 = (*value)->rank;
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_i);
    peVar5 = &product;
    if (AVar2 == errNone) {
      dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
      src = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
      AVar1 = (*value)->type;
      peVar4 = &product;
      if (AVar1 == tInt) {
        while( true ) {
          peVar5 = peVar4;
          count_or_i = count_or_i - 1;
          if (count_or_i == 0xffffffff) break;
          *(extended80 **)((int)peVar5 + -4) = &product;
          *(undefined4 *)((int)peVar5 + -8) = 0x131542;
          PiX(*(extended80 **)((int)peVar5 + -4));
          iVar3 = *(int *)src;
          *(undefined4 *)((int)peVar5 + -4) = 0x131552;
          _L2X(iVar3,&srcX);
          *(extended80 **)((int)peVar5 + -4) = &srcX;
          *(extended80 **)((int)peVar5 + -8) = &product;
          *(undefined2 *)((int)peVar5 + -10) = 4;
          *(undefined4 *)((int)peVar5 + -0xe) = 0x13155e;
          _Pack4();
          *(undefined4 *)dst = product._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = product.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = product.mantissa._6_2_;
          dst = dst + 1;
          src = (void *)((int)src + 4);
          peVar4 = (extended80 *)((int)peVar5 + -10);
        }
      }
      else {
        peVar4 = &product;
        if (AVar1 == tFloat) {
          while( true ) {
            peVar5 = peVar4;
            count_or_i = count_or_i - 1;
            if (count_or_i == 0xffffffff) break;
            *(extended80 **)((int)peVar5 + -4) = &product;
            *(undefined4 *)((int)peVar5 + -8) = 0x13159c;
            PiX(*(extended80 **)((int)peVar5 + -4));
            *(void **)((int)peVar5 + -4) = src;
            *(extended80 **)((int)peVar5 + -8) = &product;
            *(undefined2 *)((int)peVar5 + -10) = 4;
            *(undefined4 *)((int)peVar5 + -0xe) = 0x1315ae;
            _Pack4();
            *(undefined4 *)dst = product._0_4_;
            *(undefined4 *)((int)&dst->mantissa + 2) = product.mantissa._2_4_;
            *(undefined2 *)((int)&dst->mantissa + 6) = product.mantissa._6_2_;
            dst = dst + 1;
            src = (void *)((int)src + 10);
            peVar4 = (extended80 *)((int)peVar5 + -10);
          }
        }
        else {
          peVar4 = &product;
          if (AVar1 == tByteBool) {
            while( true ) {
              peVar5 = peVar4;
              count_or_i = count_or_i - 1;
              if (count_or_i == 0xffffffff) break;
              *(extended80 **)((int)peVar5 + -4) = &product;
              *(undefined4 *)((int)peVar5 + -8) = 0x1315f0;
              PiX(*(extended80 **)((int)peVar5 + -4));
              value_00 = *(char *)src;
              *(undefined4 *)((int)peVar5 + -4) = 0x131600;
              _C2X(value_00,&srcX);
              *(extended80 **)((int)peVar5 + -4) = &srcX;
              *(extended80 **)((int)peVar5 + -8) = &product;
              *(undefined2 *)((int)peVar5 + -10) = 4;
              *(undefined4 *)((int)peVar5 + -0xe) = 0x13160c;
              _Pack4();
              *(undefined4 *)dst = product._0_4_;
              *(undefined4 *)((int)&dst->mantissa + 2) = product.mantissa._2_4_;
              *(undefined2 *)((int)&dst->mantissa + 6) = product.mantissa._6_2_;
              dst = dst + 1;
              src = (void *)((int)src + 1);
              peVar4 = (extended80 *)((int)peVar5 + -10);
            }
          }
          else {
            if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
              DisposeValue(result);
              _HUnlock((Handle)value);
              return errDomain;
            }
            bitIndex = 0;
            while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
              iVar3 = GetBit(src,bitIndex);
              if (iVar3 == 0) {
                peVar4 = &kZeroX_131D9A;
              }
              else {
                PiX(&product);
                peVar4 = &product;
              }
              *(undefined4 *)dst = *(undefined4 *)peVar4;
              *(undefined4 *)((int)&dst->mantissa + 2) = *(undefined4 *)((int)&peVar4->mantissa + 2)
              ;
              *(short *)((int)&dst->mantissa + 6) = (short)peVar4->mantissa;
              dst = dst + 1;
              bitIndex = bitIndex + 1;
            }
          }
        }
      }
      for (count_or_i = 0; (int)count_or_i < (int)(uint)rank_00; count_or_i = count_or_i + 1) {
        (&(*result)[1].size)[count_or_i] = (&(*value)[1].size)[count_or_i];
      }
      *(undefined4 *)((int)peVar5 + -4) = 0x131710;
      _HUnlock((Handle)value);
      *(undefined4 *)((int)peVar5 + -4) = 0x131714;
      PopAndDispose();
      *(undefined4 *)((int)peVar5 + -4) = 0x131720;
      AVar2 = PushValue(result);
    }
    else {
      _HUnlock((Handle)value);
    }
  }
  return AVar2;
}


// ==== MonReciprocal @ 0013172c  size 604  callers: MonReciprocal

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* divide B: float result of B's shape (NewValue tFloat, shape copied after the loop). tInt: _L2X,
   then FODIV of a
    copy of 1.0 ($131DA4) by it; tFloat: FODIV of 1.0 by each element. No zero check: 1/0 gives +INF
   (SANE, no halt).
    BUG: tByteBool, tPict, tBits, tPictureBits store the constant 1.0 in every element without
   reading B (so divide 0 1 0
    gives 1 1 1). Other types: result disposed, B unlocked, errDomain. Then HUnlock, PopAndDispose,
   PushValue(result). */

APLError __consulair MonReciprocal(void)

{
  int value_00;
  byte rank_00;
  APLType AVar1;
  APLError AVar2;
  extended80 *peVar3;
  extended80 *peVar4;
  extended80 *peVar5;
  extended80 quotient;
  extended80 srcX;
  extended80 *dst;
  void *src;
  uint rank;
  int count_or_axis;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register_SP + -4);
  AVar2 = PeekValue(&value,0);
  if (AVar2 == errNone) {
    _HLock((Handle)value);
    count_or_axis = ValueCount(value);
    rank_00 = (*value)->rank;
    AVar2 = NewValue(&result,(char *)0x0,tFloat,rank_00,count_or_axis);
    peVar3 = &quotient;
    peVar4 = &quotient;
    peVar5 = &quotient;
    if (AVar2 == errNone) {
      dst = (extended80 *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
      src = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
      AVar1 = (*value)->type;
      if (AVar1 == tInt) {
        while( true ) {
          count_or_axis = count_or_axis + -1;
          peVar5 = peVar3;
          if (count_or_axis == -1) break;
          quotient._0_4_ = _UNK_00131da4;
          quotient.mantissa._2_4_ = _UNK_00131da8;
          quotient.mantissa._6_2_ = _UNK_00131dac;
          value_00 = *(int *)src;
          *(undefined4 *)((int)peVar3 + -4) = 0x131836;
          _L2X(value_00,&srcX);
          *(extended80 **)((int)peVar3 + -4) = &srcX;
          *(extended80 **)((int)peVar3 + -8) = &quotient;
          *(undefined2 *)((int)peVar3 + -10) = 6;
          *(undefined4 *)((int)peVar3 + -0xe) = 0x131842;
          _Pack4();
          peVar3 = (extended80 *)((int)peVar3 + -10);
          *(undefined4 *)dst = quotient._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = quotient.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = quotient.mantissa._6_2_;
          dst = dst + 1;
          src = (void *)((int)src + 4);
        }
      }
      else if (AVar1 == tFloat) {
        while( true ) {
          peVar5 = peVar4;
          if (count_or_axis == 0) break;
          quotient._0_4_ = _UNK_00131da4;
          quotient.mantissa._2_4_ = _UNK_00131da8;
          quotient.mantissa._6_2_ = _UNK_00131dac;
          *(void **)((int)peVar4 + -4) = src;
          *(extended80 **)((int)peVar4 + -8) = &quotient;
          *(undefined2 *)((int)peVar4 + -10) = 6;
          *(undefined4 *)((int)peVar4 + -0xe) = 0x13189a;
          _Pack4();
          peVar4 = (extended80 *)((int)peVar4 + -10);
          *(undefined4 *)dst = quotient._0_4_;
          *(undefined4 *)((int)&dst->mantissa + 2) = quotient.mantissa._2_4_;
          *(undefined2 *)((int)&dst->mantissa + 6) = quotient.mantissa._6_2_;
          dst = dst + 1;
          src = (void *)((int)src + 10);
          count_or_axis = count_or_axis + -1;
        }
      }
      else {
        if ((((AVar1 != tByteBool) && (AVar1 != tPict)) && (AVar1 != tBits)) &&
           (AVar1 != tPictureBits)) {
          DisposeValue(result);
          _HUnlock((Handle)value);
          return errDomain;
        }
        while (count_or_axis = count_or_axis + -1, count_or_axis != -1) {
          *(undefined4 *)dst = _UNK_00131da4;
          *(undefined4 *)((int)&dst->mantissa + 2) = _UNK_00131da8;
          *(undefined2 *)((int)&dst->mantissa + 6) = _UNK_00131dac;
          dst = dst + 1;
        }
      }
      for (count_or_axis = 0; count_or_axis < (int)(uint)rank_00; count_or_axis = count_or_axis + 1)
      {
        (&(*result)[1].size)[count_or_axis] = (&(*value)[1].size)[count_or_axis];
      }
      *(undefined4 *)((int)peVar5 + -4) = 0x131970;
      _HUnlock((Handle)value);
      *(undefined4 *)((int)peVar5 + -4) = 0x131974;
      PopAndDispose();
      *(undefined4 *)((int)peVar5 + -4) = 0x131980;
      AVar2 = PushValue(result);
    }
    else {
      _HUnlock((Handle)value);
    }
  }
  return AVar2;
}


// ==== MonRoll @ 0013198c  size 352  callers: MonRoll

/* roll B: work <- B, ObjToInteger(&work), ObjDeepCopy(&work) (temporaries are not copied); each
   element n > 0
    becomes quad-IO + (RandomX(quad-RL) mod n), 0 stays 0, negative -> errDomain.
    BUGS: on a negative element DisposeValue(work) ($131A60) frees it while locked and, for a
   temporary B, while it
    is still on the value stack (disposed again later). The exit PopValue(&value)/PushValue(work)
   ($131AD0) never
    frees the original when ObjToInteger made a copy. */

APLError __consulair MonRoll(void)

{
  int divisor;
  int iVar1;
  APLError AVar2;
  int iVar3;
  DivResult DVar4;
  extended80 randX;
  int n;
  int origin;
  int rnd;
  int *p;
  uint count;
  APLError err;
  APLValueHandle work;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&value,0);
  if (AVar2 == errNone) {
    work = value;
    AVar2 = ObjToInteger(&work);
    if ((AVar2 == errNone) && (AVar2 = ObjDeepCopy(&work), AVar2 == errNone)) {
      count = ValueCount(work);
      _HLock((Handle)work);
      p = (int *)((int)&(*work)[1].size + (uint)(byte)((*work)->rank << 2));
      iVar1 = gTasks[gCurTask].quadIO;
      while (count = count - 1, count != 0xffffffff) {
        divisor = *p;
        if (divisor < 0) {
          DisposeValue(work);
          return errDomain;
        }
        if (divisor != 0) {
          RandomX(&gTasks[gCurTask].quadRL,&randX);
          iVar3 = _X2L(&randX);
          DVar4 = LDIVS(divisor,iVar3 + -1);
          *p = iVar1 + DVar4.rem;
        }
        p = p + 1;
      }
      _HUnlock((Handle)work);
      PopValue(&value);
      AVar2 = PushValue(work);
    }
  }
  return AVar2;
}


// ==== MonSignum @ 00131aec  size 672  callers: MonSignum

/* ×B [high; C1_math] */

APLError __consulair MonSignum(void)

{
  byte rank_00;
  APLType AVar1;
  APLError AVar2;
  undefined1 *puVar3;
  extended80 *peVar4;
  bool bVar5;
  extended80 zeroX;
  extended80 x;
  int *dst;
  void *src;
  uint rank;
  int n;
  uint count_or_i;
  APLError err;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  AVar2 = PeekValue(&value,0);
  if (AVar2 != errNone) {
    return AVar2;
  }
  _HLock((Handle)value);
  count_or_i = ValueCount(value);
  src = (void *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
  rank_00 = (*value)->rank;
  AVar1 = (*value)->type;
  if (AVar1 == tInt) {
    AVar2 = NewValue(&result,(char *)0x0,tInt,rank_00,count_or_i);
    peVar4 = &zeroX;
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      if (*(int *)src < 1) {
        if (*(int *)src == 0) {
          *dst = 0;
        }
        else {
          *dst = -1;
        }
      }
      else {
        *dst = 1;
      }
      dst = dst + 1;
      src = (void *)((int)src + 4);
    }
  }
  else {
    if (AVar1 != tFloat) {
      if ((((AVar1 == tByteBool) || (AVar1 == tPict)) || (AVar1 == tBits)) ||
         (AVar1 == tPictureBits)) {
        _HUnlock((Handle)value);
        return errNone;
      }
      _HUnlock((Handle)value);
      return errDomain;
    }
    AVar2 = NewValue(&result,(char *)0x0,tInt,rank_00,count_or_i);
    peVar4 = &zeroX;
    if (AVar2 != errNone) {
      _HUnlock((Handle)value);
      return AVar2;
    }
    dst = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
    while (count_or_i = count_or_i - 1, count_or_i != 0xffffffff) {
      x._0_4_ = *(undefined4 *)src;
      x.mantissa._2_4_ = *(undefined4 *)((int)src + 4);
      x.mantissa._6_2_ = *(short *)((int)src + 8);
      bVar5 = x.mantissa._6_2_ == 0;
      *(undefined4 *)((int)peVar4 + -4) = 0x131ca4;
      _X2B();
      if (bVar5) {
        *dst = 0;
      }
      else {
        *(undefined4 *)((int)peVar4 + -4) = 0x131cbc;
        _L2X(0,&zeroX);
        *(extended80 **)((int)peVar4 + -4) = &zeroX;
        *(extended80 **)((int)peVar4 + -8) = &x;
        *(undefined2 *)((int)peVar4 + -10) = 10;
        bVar5 = false;
        *(undefined4 *)((int)peVar4 + -0xe) = 0x131cc8;
        _Pack4();
        puVar3 = (undefined1 *)((int)peVar4 + -10);
        peVar4 = (extended80 *)((int)peVar4 + -10);
        if (bVar5) {
          *dst = -1;
          peVar4 = (extended80 *)puVar3;
        }
        else {
          *dst = 1;
        }
      }
      dst = dst + 1;
      src = (void *)((int)src + 10);
    }
  }
  for (count_or_i = 0; (int)count_or_i < (int)(uint)rank_00; count_or_i = count_or_i + 1) {
    (&(*result)[1].size)[count_or_i] = (&(*value)[1].size)[count_or_i];
  }
  *(undefined4 *)((int)peVar4 + -4) = 0x131d74;
  _HUnlock((Handle)value);
  *(undefined4 *)((int)peVar4 + -4) = 0x131d78;
  PopAndDispose();
  *(undefined4 *)((int)peVar4 + -4) = 0x131d84;
  AVar2 = PushValue(result);
  return AVar2;
}


