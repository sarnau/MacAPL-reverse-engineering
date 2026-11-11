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

/* ⌈B with ⎕CT [high; C1_math] */

APLError __consulair MonCeiling(void)

{
  APLType AVar1;
  int *piVar2;
  int iVar3;
  APLError AVar4;
  undefined4 *puVar5;
  undefined2 *puVar6;
  bool bVar7;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined2 uStack_88;
  undefined4 uStack_76;
  undefined2 local_72;
  extended80 *local_70;
  undefined4 *puStack_6c;
  extended80 aeStack_68 [4];
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined2 uStack_38;
  undefined4 local_36;
  undefined4 local_32;
  undefined2 local_2e;
  int *local_2c;
  undefined4 *local_28;
  uint local_24;
  uint local_1c;
  APLError local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  puStack_6c = (undefined4 *)0x130264;
  local_18 = PeekValue(local_10,0);
  if (local_18 != errNone) {
    return local_18;
  }
  puStack_6c = (undefined4 *)0x13027e;
  _HLock((Handle)local_10[0]);
  puStack_6c = (undefined4 *)0x130286;
  local_1c = ValueCount(local_10[0]);
  local_28 = (undefined4 *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  local_24 = (uint)(*local_10[0])->rank;
  AVar1 = (*local_10[0])->type;
  if (AVar1 != tInt) {
    if (AVar1 == tFloat) {
      puStack_6c = (undefined4 *)0x1302f4;
      local_18 = NewValue(&local_14,(char *)0x0,tInt,(*local_10[0])->rank,local_1c);
      if (local_18 != errNone) {
        puStack_6c = (undefined4 *)0x130306;
        _HUnlock((Handle)local_10[0]);
        return local_18;
      }
      local_2c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
      iVar3 = (int)gCurTask;
      local_36 = *(undefined4 *)&gTasks[iVar3].quadCT;
      local_32 = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
      local_2e = (undefined2)gTasks[iVar3].quadCT.mantissa;
      puStack_6c = (undefined4 *)0x130360;
      _L2X(1,aeStack_68);
      puStack_6c = &local_36;
      local_72 = 2;
      uStack_76 = 0x13036c;
      local_70 = aeStack_68;
      puVar5 = (undefined4 *)_Pack4();
      puVar6 = &local_72;
      uStack_40 = *puVar5;
      uStack_3c = puVar5[1];
      uStack_38 = *(undefined2 *)(puVar5 + 2);
      while (puVar5 = local_28, local_1c = local_1c - 1, local_1c != 0xffffffff) {
        *(undefined4 *)((int)puVar6 + -4) = 0x13039c;
        _L2X(0,aeStack_68);
        *(extended80 **)((int)puVar6 + -4) = aeStack_68;
        *(undefined4 **)((int)puVar6 + -8) = puVar5;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar7 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x1303a6;
        _Pack4();
        if (bVar7) {
          *(extended80 **)((int)puVar6 + -0x36) = aeStack_68;
          uStack_90 = *local_28;
          uStack_8c = local_28[1];
          uStack_88 = *(undefined2 *)(local_28 + 2);
          *(undefined4 **)((int)puVar6 + -0x44) = &local_36;
          *(undefined4 **)((int)puVar6 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar6 + -0x4a) = 0;
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x1303d6;
          _Pack4();
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x1303ec;
          TruncX(*(extended80 *)((int)puVar6 + -0x4a),*(extended80 **)((int)puVar6 + -0x40));
          piVar2 = local_2c;
          *(undefined4 *)((int)puVar6 + -0x18) = 0x1303fe;
          iVar3 = _X2L(aeStack_68);
          *piVar2 = iVar3;
        }
        else {
          *(extended80 **)((int)puVar6 + -0x36) = aeStack_68;
          uStack_90 = *local_28;
          uStack_8c = local_28[1];
          uStack_88 = *(undefined2 *)(local_28 + 2);
          *(undefined4 **)((int)puVar6 + -0x44) = &uStack_40;
          *(undefined4 **)((int)puVar6 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar6 + -0x4a) = 0;
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x130430;
          _Pack4();
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x130446;
          TruncX(*(extended80 *)((int)puVar6 + -0x4a),*(extended80 **)((int)puVar6 + -0x40));
          piVar2 = local_2c;
          *(undefined4 *)((int)puVar6 + -0x18) = 0x130458;
          iVar3 = _X2L(aeStack_68);
          *piVar2 = iVar3;
        }
        puVar6 = (undefined2 *)((int)puVar6 + -0x14);
        local_2c = local_2c + 1;
        local_28 = (undefined4 *)((int)local_28 + 10);
      }
      for (local_1c = 0; (int)local_1c < (int)local_24; local_1c = local_1c + 1) {
        (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
      }
      *(undefined4 *)((int)puVar6 + -4) = 0x1304e8;
      _HUnlock((Handle)local_10[0]);
      *(undefined4 *)((int)puVar6 + -4) = 0x1304ec;
      local_18 = PopAndDispose();
      *(undefined4 *)((int)puVar6 + -4) = 0x1304f8;
      AVar4 = PushValue(local_14);
      return AVar4;
    }
    if ((((AVar1 != tByteBool) && (AVar1 != tPict)) && (AVar1 != tBits)) && (AVar1 != tPictureBits))
    {
      puStack_6c = (undefined4 *)0x130474;
      _HUnlock((Handle)local_10[0]);
      return errDomain;
    }
  }
  puStack_6c = (undefined4 *)0x1302da;
  _HUnlock((Handle)local_10[0]);
  return errNone;
}


// ==== MonNaturalLog @ 00130504  size 780  callers: MonNaturalLog

/* ⍟B [high; C1_math] */

APLError __consulair MonNaturalLog(void)

{
  byte rank;
  APLType AVar1;
  extended80 x;
  extended80 x_00;
  APLError AVar2;
  extended80 local_36;
  extended80 *local_2c;
  extended80 *local_28;
  uint local_24;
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
  local_28 = (extended80 *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  rank = (*local_10[0])->rank;
  local_24 = (uint)rank;
  AVar1 = (*local_10[0])->type;
  if (AVar1 == tInt) {
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      _L2X(*(int *)local_28,&local_36);
      x._0_4_ = local_36._0_4_;
      x.mantissa._2_4_ = local_36.mantissa._2_4_;
      x.mantissa._6_2_ = local_36.mantissa._6_2_;
      LnX(x,local_2c);
      local_2c = local_2c + 1;
      local_28 = (extended80 *)((int)&local_28->mantissa + 2);
    }
  }
  else if (AVar1 == tFloat) {
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      LnX(*local_28,local_2c);
      local_2c = local_2c + 1;
      local_28 = local_28 + 1;
    }
  }
  else {
    if (AVar1 != tByteBool) {
      _HUnlock((Handle)local_10[0]);
      return errDomain;
    }
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      _C2X(*(char *)&local_28->sgn_and_exp,&local_36);
      x_00._0_4_ = local_36._0_4_;
      x_00.mantissa._2_4_ = local_36.mantissa._2_4_;
      x_00.mantissa._6_2_ = local_36.mantissa._6_2_;
      LnX(x_00,local_2c);
      local_2c = local_2c + 1;
      local_28 = (extended80 *)((int)&local_28->sgn_and_exp + 1);
    }
  }
  for (local_1c = 0; (int)local_1c < (int)local_24; local_1c = local_1c + 1) {
    (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
  }
  _HUnlock((Handle)local_10[0]);
  local_18 = PopAndDispose();
  AVar2 = PushValue(local_14);
  return AVar2;
}


// ==== MonExponential @ 00130814  size 780  callers: MonExponential

/* *B [high; C1_math] */

APLError __consulair MonExponential(void)

{
  byte rank;
  APLType AVar1;
  extended80 x;
  extended80 x_00;
  APLError AVar2;
  extended80 local_36;
  extended80 *local_2c;
  extended80 *local_28;
  uint local_24;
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
  local_28 = (extended80 *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  rank = (*local_10[0])->rank;
  local_24 = (uint)rank;
  AVar1 = (*local_10[0])->type;
  if (AVar1 == tInt) {
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      _L2X(*(int *)local_28,&local_36);
      x._0_4_ = local_36._0_4_;
      x.mantissa._2_4_ = local_36.mantissa._2_4_;
      x.mantissa._6_2_ = local_36.mantissa._6_2_;
      ExpX(x,local_2c);
      local_2c = local_2c + 1;
      local_28 = (extended80 *)((int)&local_28->mantissa + 2);
    }
  }
  else if (AVar1 == tFloat) {
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      ExpX(*local_28,local_2c);
      local_2c = local_2c + 1;
      local_28 = local_28 + 1;
    }
  }
  else {
    if (AVar1 != tByteBool) {
      _HUnlock((Handle)local_10[0]);
      return errDomain;
    }
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (extended80 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      _C2X(*(char *)&local_28->sgn_and_exp,&local_36);
      x_00._0_4_ = local_36._0_4_;
      x_00.mantissa._2_4_ = local_36.mantissa._2_4_;
      x_00.mantissa._6_2_ = local_36.mantissa._6_2_;
      ExpX(x_00,local_2c);
      local_2c = local_2c + 1;
      local_28 = (extended80 *)((int)&local_28->sgn_and_exp + 1);
    }
  }
  for (local_1c = 0; (int)local_1c < (int)local_24; local_1c = local_1c + 1) {
    (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
  }
  _HUnlock((Handle)local_10[0]);
  local_18 = PopAndDispose();
  AVar2 = PushValue(local_14);
  return AVar2;
}


// ==== MonFactorial @ 00130b24  size 630  callers: MonFactorial

/* !B (integer only; code 17 for non-integers) [high; C1_math] */

APLError __consulair MonFactorial(void)

{
  int *piVar1;
  uint value;
  int iVar2;
  APLValueHandle ppAVar3;
  extended80 *peVar4;
  extended80 eStack_62;
  extended80 aeStack_58 [3];
  int *piStack_3a;
  Ptr pcStack_36;
  extended80 eStack_32;
  uint local_28;
  int iStack_24;
  uint local_20;
  APLError local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_1c = PeekValue(local_10,0);
  if (local_1c == errNone) {
    local_18 = local_10[0];
    local_1c = ObjToInteger(local_10);
    if (local_1c == errDomain) {
      local_1c = errNotInThisVersion;
    }
    else if (local_1c == errNone) {
      local_20 = ValueCount(local_10[0]);
      local_1c = NewValue(&local_14,(char *)0x0,tFloat,(*local_10[0])->rank,local_20);
      peVar4 = &eStack_62;
      if (local_1c == errNone) {
        for (local_28 = 0; local_28 < (*local_10[0])->rank; local_28 = local_28 + 1) {
          (&(*local_14)[1].size)[local_28] = (&(*local_10[0])[1].size)[local_28];
        }
        _HLock((Handle)local_10[0]);
        _HLock((Handle)local_14);
        peVar4 = &eStack_62;
        piStack_3a = (int *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2))
        ;
        pcStack_36 = (Ptr)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        while( true ) {
          ppAVar3 = local_10[0];
          local_20 = local_20 - 1;
          if (local_20 == 0xffffffff) break;
          piVar1 = piStack_3a + 1;
          iStack_24 = *piStack_3a;
          piStack_3a = piVar1;
          if (iStack_24 < 1) {
            local_1c = errDomain;
            *(undefined4 *)((int)peVar4 + -4) = 0x130c96;
            DisposeValue(local_14);
            goto LAB_00130d7e;
          }
          if (iStack_24 < 0xd) {
            local_28 = 1;
            while( true ) {
              iVar2 = iStack_24;
              value = local_28;
              if (iStack_24 == 0) break;
              iStack_24 = iStack_24 + -1;
              *(undefined4 *)((int)peVar4 + -4) = 0x130cc8;
              local_28 = LMULS(iVar2,value);
            }
            *(undefined4 *)((int)peVar4 + -4) = 0x130cda;
            _L2X(value,&eStack_32);
          }
          else {
            eStack_32._0_4_ = kFactorialLimitX._0_4_;
            eStack_32.mantissa._2_4_ = kFactorialLimitX.mantissa._2_4_;
            eStack_32.mantissa._6_2_ = kFactorialLimitX.mantissa._6_2_;
            while (iVar2 = iStack_24, 0xc < iStack_24) {
              iStack_24 = iStack_24 + -1;
              eStack_62._0_4_ = eStack_32._0_4_;
              eStack_62.mantissa._2_4_ = eStack_32.mantissa._2_4_;
              eStack_62.mantissa._6_2_ = eStack_32.mantissa._6_2_;
              *(undefined4 *)((int)peVar4 + -4) = 0x130d20;
              _L2X(iVar2,aeStack_58);
              *(extended80 **)((int)peVar4 + -4) = aeStack_58;
              *(extended80 **)((int)peVar4 + -8) = &eStack_62;
              *(undefined2 *)((int)peVar4 + -10) = 4;
              *(undefined4 *)((int)peVar4 + -0xe) = 0x130d2c;
              _Pack4();
              peVar4 = (extended80 *)((int)peVar4 + -10);
              eStack_32._0_4_ = eStack_62._0_4_;
              eStack_32.mantissa._2_4_ = eStack_62.mantissa._2_4_;
              eStack_32.mantissa._6_2_ = eStack_62.mantissa._6_2_;
            }
          }
          *(undefined4 *)pcStack_36 = eStack_32._0_4_;
          *(undefined4 *)(pcStack_36 + 4) = eStack_32.mantissa._2_4_;
          *(undefined2 *)(pcStack_36 + 8) = eStack_32.mantissa._6_2_;
          pcStack_36 = pcStack_36 + 10;
        }
        *(undefined4 *)((int)peVar4 + -4) = 0x130d68;
        _HUnlock((Handle)ppAVar3);
        ppAVar3 = local_14;
        *(undefined4 *)((int)peVar4 + -4) = 0x130d6e;
        _HUnlock((Handle)ppAVar3);
        *(undefined4 *)((int)peVar4 + -4) = 0x130d72;
        PopAndDispose();
        *(undefined4 *)((int)peVar4 + -4) = 0x130d7a;
        local_1c = PushValue(local_14);
      }
LAB_00130d7e:
      if (local_10[0] != local_18) {
        *(undefined4 *)((int)peVar4 + -4) = 0x130d92;
        DisposeValue(local_10[0]);
      }
    }
  }
  return local_1c;
}


// ==== MonFloor @ 00130d9a  size 690  callers: MonFloor

/* ⌊B with ⎕CT [high; C1_math] */

APLError __consulair MonFloor(void)

{
  APLType AVar1;
  int *piVar2;
  int iVar3;
  APLError AVar4;
  undefined4 *puVar5;
  undefined2 *puVar6;
  bool bVar7;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined2 uStack_88;
  undefined4 uStack_76;
  undefined2 uStack_72;
  extended80 *peStack_70;
  undefined4 *puStack_6c;
  extended80 aeStack_68 [4];
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined2 uStack_38;
  undefined4 uStack_36;
  undefined4 uStack_32;
  undefined2 uStack_2e;
  int *piStack_2c;
  undefined4 *puStack_28;
  uint uStack_24;
  uint uStack_1c;
  APLError local_18;
  APLValueHandle ppAStack_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  puStack_6c = (undefined4 *)0x130dae;
  local_18 = PeekValue(local_10,0);
  if (local_18 != errNone) {
    return local_18;
  }
  puStack_6c = (undefined4 *)0x130dc8;
  _HLock((Handle)local_10[0]);
  puStack_6c = (undefined4 *)0x130dd0;
  uStack_1c = ValueCount(local_10[0]);
  puStack_28 = (undefined4 *)
               ((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  uStack_24 = (uint)(*local_10[0])->rank;
  AVar1 = (*local_10[0])->type;
  if (AVar1 != tInt) {
    if (AVar1 == tFloat) {
      puStack_6c = (undefined4 *)0x130e3e;
      local_18 = NewValue(&ppAStack_14,(char *)0x0,tInt,(*local_10[0])->rank,uStack_1c);
      if (local_18 != errNone) {
        puStack_6c = (undefined4 *)0x130e50;
        _HUnlock((Handle)local_10[0]);
        return local_18;
      }
      piStack_2c = (int *)((int)&(*ppAStack_14)[1].size + (uint)(byte)((*ppAStack_14)->rank << 2));
      iVar3 = (int)gCurTask;
      uStack_36 = *(undefined4 *)&gTasks[iVar3].quadCT;
      uStack_32 = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
      uStack_2e = (undefined2)gTasks[iVar3].quadCT.mantissa;
      puStack_6c = (undefined4 *)0x130eaa;
      _L2X(1,aeStack_68);
      puStack_6c = &uStack_36;
      uStack_72 = 2;
      uStack_76 = 0x130eb6;
      peStack_70 = aeStack_68;
      puVar5 = (undefined4 *)_Pack4();
      puVar6 = &uStack_72;
      uStack_40 = *puVar5;
      uStack_3c = puVar5[1];
      uStack_38 = *(undefined2 *)(puVar5 + 2);
      while (puVar5 = puStack_28, uStack_1c = uStack_1c - 1, uStack_1c != 0xffffffff) {
        *(undefined4 *)((int)puVar6 + -4) = 0x130ee6;
        _L2X(0,aeStack_68);
        *(extended80 **)((int)puVar6 + -4) = aeStack_68;
        *(undefined4 **)((int)puVar6 + -8) = puVar5;
        *(undefined2 *)((int)puVar6 + -10) = 10;
        bVar7 = false;
        *(undefined4 *)((int)puVar6 + -0xe) = 0x130ef0;
        _Pack4();
        if (bVar7) {
          *(extended80 **)((int)puVar6 + -0x36) = aeStack_68;
          uStack_90 = *puStack_28;
          uStack_8c = puStack_28[1];
          uStack_88 = *(undefined2 *)(puStack_28 + 2);
          *(undefined4 **)((int)puVar6 + -0x44) = &uStack_40;
          *(undefined4 **)((int)puVar6 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar6 + -0x4a) = 2;
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x130f22;
          _Pack4();
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x130f38;
          TruncX(*(extended80 *)((int)puVar6 + -0x4a),*(extended80 **)((int)puVar6 + -0x40));
          piVar2 = piStack_2c;
          *(undefined4 *)((int)puVar6 + -0x18) = 0x130f4a;
          iVar3 = _X2L(aeStack_68);
          *piVar2 = iVar3;
        }
        else {
          *(extended80 **)((int)puVar6 + -0x36) = aeStack_68;
          uStack_90 = *puStack_28;
          uStack_8c = puStack_28[1];
          uStack_88 = *(undefined2 *)(puStack_28 + 2);
          *(undefined4 **)((int)puVar6 + -0x44) = &uStack_36;
          *(undefined4 **)((int)puVar6 + -0x48) = &uStack_90;
          *(undefined2 *)((int)puVar6 + -0x4a) = 0;
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x130f7c;
          _Pack4();
          *(undefined4 *)((int)puVar6 + -0x4e) = 0x130f92;
          TruncX(*(extended80 *)((int)puVar6 + -0x4a),*(extended80 **)((int)puVar6 + -0x40));
          piVar2 = piStack_2c;
          *(undefined4 *)((int)puVar6 + -0x18) = 0x130fa4;
          iVar3 = _X2L(aeStack_68);
          *piVar2 = iVar3;
        }
        puVar6 = (undefined2 *)((int)puVar6 + -0x14);
        piStack_2c = piStack_2c + 1;
        puStack_28 = (undefined4 *)((int)puStack_28 + 10);
      }
      for (uStack_1c = 0; (int)uStack_1c < (int)uStack_24; uStack_1c = uStack_1c + 1) {
        (&(*ppAStack_14)[1].size)[uStack_1c] = (&(*local_10[0])[1].size)[uStack_1c];
      }
      *(undefined4 *)((int)puVar6 + -4) = 0x131034;
      _HUnlock((Handle)local_10[0]);
      *(undefined4 *)((int)puVar6 + -4) = 0x131038;
      local_18 = PopAndDispose();
      *(undefined4 *)((int)puVar6 + -4) = 0x131044;
      AVar4 = PushValue(ppAStack_14);
      return AVar4;
    }
    if ((((AVar1 != tByteBool) && (AVar1 != tPict)) && (AVar1 != tBits)) && (AVar1 != tPictureBits))
    {
      puStack_6c = (undefined4 *)0x130fc0;
      _HUnlock((Handle)local_10[0]);
      return errDomain;
    }
  }
  puStack_6c = (undefined4 *)0x130e24;
  _HUnlock((Handle)local_10[0]);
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
  byte rank;
  APLType AVar1;
  uint index;
  int iVar2;
  APLError AVar3;
  int *piVar4;
  int local_54;
  int local_50;
  undefined2 local_4c;
  int *local_2c;
  BitMap *local_28;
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
  local_28 = (BitMap *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  rank = (*local_10[0])->rank;
  local_24 = (uint)rank;
  AVar1 = (*local_10[0])->type;
  if (AVar1 == tInt) {
    local_18 = NewValue(&local_14,(char *)0x0,tInt,rank,local_1c);
    piVar4 = &local_54;
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      *local_2c = -(int)local_28->baseAddr;
      local_2c = local_2c + 1;
      local_28 = (BitMap *)&local_28->rowBytes;
    }
    local_18 = 0;
  }
  else if (AVar1 == tFloat) {
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,rank,local_1c);
    piVar4 = &local_54;
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c != 0) {
      local_54 = kZeroX_131D9A._0_4_;
      local_50 = kZeroX_131D9A.mantissa._2_4_;
      local_4c = kZeroX_131D9A.mantissa._6_2_;
      *(BitMap **)((int)piVar4 + -4) = local_28;
      *(int **)((int)piVar4 + -8) = &local_54;
      *(undefined2 *)((int)piVar4 + -10) = 2;
      *(undefined4 *)((int)piVar4 + -0xe) = 0x131272;
      local_1c = local_1c - 1;
      _Pack4();
      piVar4 = (int *)((int)piVar4 + -10);
      *local_2c = local_54;
      local_2c[1] = local_50;
      *(undefined2 *)(local_2c + 2) = local_4c;
      local_2c = (int *)((int)local_2c + 10);
      local_28 = (BitMap *)&(local_28->bounds).bottom;
    }
  }
  else if (AVar1 == tByteBool) {
    local_18 = NewValue(&local_14,(char *)0x0,tInt,rank,local_1c);
    piVar4 = &local_54;
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      *local_2c = (int)(short)-*(char *)&local_28->baseAddr;
      local_2c = local_2c + 1;
      local_28 = (BitMap *)((int)&local_28->baseAddr + 1);
    }
    local_18 = 0;
  }
  else {
    if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
      _HUnlock((Handle)local_10[0]);
      return errDomain;
    }
    local_18 = NewValue(&local_14,(char *)0x0,tInt,rank,local_1c);
    piVar4 = &local_54;
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_20 = 0;
    local_18 = 0;
    while (index = local_20, local_1c = local_1c - 1, local_1c != 0xffffffff) {
      local_20 = local_20 + 1;
      iVar2 = GetBit(local_28,index);
      if (iVar2 == 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = -1;
      }
      *local_2c = iVar2;
      local_2c = local_2c + 1;
    }
  }
  for (local_1c = 0; (int)local_1c < (int)local_24; local_1c = local_1c + 1) {
    (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
  }
  *(undefined4 *)((int)piVar4 + -4) = 0x131434;
  _HUnlock((Handle)local_10[0]);
  *(undefined4 *)((int)piVar4 + -4) = 0x131438;
  local_18 = PopAndDispose();
  *(undefined4 *)((int)piVar4 + -4) = 0x131444;
  AVar3 = PushValue(local_14);
  return AVar3;
}


// ==== MonPiTimes @ 00131450  size 728  callers: MonPiTimes

/* ○B [high; C1_math] */

APLError __consulair MonPiTimes(void)

{
  Ptr value;
  char value_00;
  APLType AVar1;
  uint index;
  int iVar2;
  extended80 *peVar3;
  extended80 *peVar4;
  extended80 eStack_54;
  extended80 aeStack_4a [3];
  undefined4 *local_2c;
  BitMap *local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  APLError local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_18 = PeekValue(local_10,0);
  if (local_18 == errNone) {
    _HLock((Handle)local_10[0]);
    local_1c = ValueCount(local_10[0]);
    local_24 = (uint)(*local_10[0])->rank;
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,(*local_10[0])->rank,local_1c);
    peVar4 = &eStack_54;
    if (local_18 == errNone) {
      local_2c = (undefined4 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
      local_28 = (BitMap *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
      AVar1 = (*local_10[0])->type;
      peVar3 = &eStack_54;
      if (AVar1 == tInt) {
        while( true ) {
          peVar4 = peVar3;
          local_1c = local_1c - 1;
          if (local_1c == 0xffffffff) break;
          *(extended80 **)((int)peVar4 + -4) = &eStack_54;
          *(undefined4 *)((int)peVar4 + -8) = 0x131542;
          PiX(*(extended80 **)((int)peVar4 + -4));
          value = local_28->baseAddr;
          *(undefined4 *)((int)peVar4 + -4) = 0x131552;
          _L2X((int)value,aeStack_4a);
          *(extended80 **)((int)peVar4 + -4) = aeStack_4a;
          *(extended80 **)((int)peVar4 + -8) = &eStack_54;
          *(undefined2 *)((int)peVar4 + -10) = 4;
          *(undefined4 *)((int)peVar4 + -0xe) = 0x13155e;
          _Pack4();
          *local_2c = eStack_54._0_4_;
          local_2c[1] = eStack_54.mantissa._2_4_;
          *(undefined2 *)(local_2c + 2) = eStack_54.mantissa._6_2_;
          local_2c = (undefined4 *)((int)local_2c + 10);
          local_28 = (BitMap *)&local_28->rowBytes;
          peVar3 = (extended80 *)((int)peVar4 + -10);
        }
      }
      else {
        peVar3 = &eStack_54;
        if (AVar1 == tFloat) {
          while( true ) {
            peVar4 = peVar3;
            local_1c = local_1c - 1;
            if (local_1c == 0xffffffff) break;
            *(extended80 **)((int)peVar4 + -4) = &eStack_54;
            *(undefined4 *)((int)peVar4 + -8) = 0x13159c;
            PiX(*(extended80 **)((int)peVar4 + -4));
            *(BitMap **)((int)peVar4 + -4) = local_28;
            *(extended80 **)((int)peVar4 + -8) = &eStack_54;
            *(undefined2 *)((int)peVar4 + -10) = 4;
            *(undefined4 *)((int)peVar4 + -0xe) = 0x1315ae;
            _Pack4();
            *local_2c = eStack_54._0_4_;
            local_2c[1] = eStack_54.mantissa._2_4_;
            *(undefined2 *)(local_2c + 2) = eStack_54.mantissa._6_2_;
            local_2c = (undefined4 *)((int)local_2c + 10);
            local_28 = (BitMap *)&(local_28->bounds).bottom;
            peVar3 = (extended80 *)((int)peVar4 + -10);
          }
        }
        else {
          peVar3 = &eStack_54;
          if (AVar1 == tByteBool) {
            while( true ) {
              peVar4 = peVar3;
              local_1c = local_1c - 1;
              if (local_1c == 0xffffffff) break;
              *(extended80 **)((int)peVar4 + -4) = &eStack_54;
              *(undefined4 *)((int)peVar4 + -8) = 0x1315f0;
              PiX(*(extended80 **)((int)peVar4 + -4));
              value_00 = *(char *)&local_28->baseAddr;
              *(undefined4 *)((int)peVar4 + -4) = 0x131600;
              _C2X(value_00,aeStack_4a);
              *(extended80 **)((int)peVar4 + -4) = aeStack_4a;
              *(extended80 **)((int)peVar4 + -8) = &eStack_54;
              *(undefined2 *)((int)peVar4 + -10) = 4;
              *(undefined4 *)((int)peVar4 + -0xe) = 0x13160c;
              _Pack4();
              *local_2c = eStack_54._0_4_;
              local_2c[1] = eStack_54.mantissa._2_4_;
              *(undefined2 *)(local_2c + 2) = eStack_54.mantissa._6_2_;
              local_2c = (undefined4 *)((int)local_2c + 10);
              local_28 = (BitMap *)((int)&local_28->baseAddr + 1);
              peVar3 = (extended80 *)((int)peVar4 + -10);
            }
          }
          else {
            if ((AVar1 != tBits) && (AVar1 != tPictureBits)) {
              DisposeValue(local_14);
              _HUnlock((Handle)local_10[0]);
              return errDomain;
            }
            local_20 = 0;
            while( true ) {
              index = local_20;
              local_1c = local_1c - 1;
              if (local_1c == 0xffffffff) break;
              local_20 = local_20 + 1;
              iVar2 = GetBit(local_28,index);
              if (iVar2 == 0) {
                peVar3 = &kZeroX_131D9A;
              }
              else {
                PiX(&eStack_54);
                peVar3 = &eStack_54;
              }
              *local_2c = *(undefined4 *)peVar3;
              local_2c[1] = *(undefined4 *)((int)&peVar3->mantissa + 2);
              *(short *)(local_2c + 2) = (short)peVar3->mantissa;
              local_2c = (undefined4 *)((int)local_2c + 10);
            }
          }
        }
      }
      for (local_1c = 0; (int)local_1c < (int)local_24; local_1c = local_1c + 1) {
        (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
      }
      *(undefined4 *)((int)peVar4 + -4) = 0x131710;
      _HUnlock((Handle)local_10[0]);
      *(undefined4 *)((int)peVar4 + -4) = 0x131714;
      local_18 = PopAndDispose();
      *(undefined4 *)((int)peVar4 + -4) = 0x131720;
      local_18 = PushValue(local_14);
    }
    else {
      _HUnlock((Handle)local_10[0]);
    }
  }
  return local_18;
}


// ==== MonReciprocal @ 0013172c  size 604  callers: MonReciprocal

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ÷B [high; C1_math] */

APLError __consulair MonReciprocal(void)

{
  int value;
  APLType AVar1;
  APLError AVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined2 uStack_4c;
  extended80 aeStack_4a [3];
  undefined4 *local_2c;
  int *local_28;
  uint local_24;
  uint local_1c;
  APLError local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_18 = PeekValue(local_10,0);
  if (local_18 == errNone) {
    _HLock((Handle)local_10[0]);
    local_1c = ValueCount(local_10[0]);
    local_24 = (uint)(*local_10[0])->rank;
    local_18 = NewValue(&local_14,(char *)0x0,tFloat,(*local_10[0])->rank,local_1c);
    puVar3 = &uStack_54;
    puVar4 = &uStack_54;
    puVar5 = &uStack_54;
    if (local_18 == errNone) {
      local_2c = (undefined4 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
      local_28 = (int *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
      AVar1 = (*local_10[0])->type;
      AVar2 = 0;
      if (AVar1 == tInt) {
        while( true ) {
          local_18 = AVar2;
          local_1c = local_1c - 1;
          puVar5 = puVar3;
          if (local_1c == 0xffffffff) break;
          uStack_54 = _UNK_00131da4;
          uStack_50 = _UNK_00131da8;
          uStack_4c = _UNK_00131dac;
          value = *local_28;
          *(undefined4 *)((int)puVar3 + -4) = 0x131836;
          _L2X(value,aeStack_4a);
          *(extended80 **)((int)puVar3 + -4) = aeStack_4a;
          *(undefined4 **)((int)puVar3 + -8) = &uStack_54;
          *(undefined2 *)((int)puVar3 + -10) = 6;
          *(undefined4 *)((int)puVar3 + -0xe) = 0x131842;
          _Pack4();
          puVar3 = (undefined4 *)((int)puVar3 + -10);
          *local_2c = uStack_54;
          local_2c[1] = uStack_50;
          *(undefined2 *)(local_2c + 2) = uStack_4c;
          local_2c = (undefined4 *)((int)local_2c + 10);
          local_28 = local_28 + 1;
          AVar2 = local_18;
        }
      }
      else if (AVar1 == tFloat) {
        while( true ) {
          local_18 = AVar2;
          puVar5 = puVar4;
          if (local_1c == 0) break;
          uStack_54 = _UNK_00131da4;
          uStack_50 = _UNK_00131da8;
          uStack_4c = _UNK_00131dac;
          *(int **)((int)puVar4 + -4) = local_28;
          *(undefined4 **)((int)puVar4 + -8) = &uStack_54;
          *(undefined2 *)((int)puVar4 + -10) = 6;
          *(undefined4 *)((int)puVar4 + -0xe) = 0x13189a;
          local_1c = local_1c - 1;
          _Pack4();
          puVar4 = (undefined4 *)((int)puVar4 + -10);
          *local_2c = uStack_54;
          local_2c[1] = uStack_50;
          *(undefined2 *)(local_2c + 2) = uStack_4c;
          local_2c = (undefined4 *)((int)local_2c + 10);
          local_28 = (int *)((int)local_28 + 10);
          AVar2 = local_18;
        }
      }
      else {
        if ((((AVar1 != tByteBool) && (AVar1 != tPict)) && (AVar1 != tBits)) &&
           (AVar1 != tPictureBits)) {
          DisposeValue(local_14);
          _HUnlock((Handle)local_10[0]);
          return errDomain;
        }
        while( true ) {
          local_1c = local_1c - 1;
          local_18 = AVar2;
          if (local_1c == 0xffffffff) break;
          *local_2c = _UNK_00131da4;
          local_2c[1] = _UNK_00131da8;
          *(undefined2 *)(local_2c + 2) = _UNK_00131dac;
          local_2c = (undefined4 *)((int)local_2c + 10);
        }
      }
      for (local_1c = 0; (int)local_1c < (int)local_24; local_1c = local_1c + 1) {
        (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
      }
      *(undefined4 *)((int)puVar5 + -4) = 0x131970;
      _HUnlock((Handle)local_10[0]);
      *(undefined4 *)((int)puVar5 + -4) = 0x131974;
      local_18 = PopAndDispose();
      *(undefined4 *)((int)puVar5 + -4) = 0x131980;
      local_18 = PushValue(local_14);
    }
    else {
      _HUnlock((Handle)local_10[0]);
    }
  }
  return local_18;
}


// ==== MonRoll @ 0013198c  size 352  callers: MonRoll

/* ?B with SANE RandomX [high; C1_math] */

APLError __consulair MonRoll(void)

{
  DivResult DVar1;
  extended80 eStack_3e;
  int local_34;
  int local_30;
  int local_2c;
  int *local_28;
  int local_1c;
  APLError local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_18 = PeekValue(local_10,0);
  if (local_18 == errNone) {
    local_14 = local_10[0];
    local_18 = ObjToInteger(&local_14);
    if (local_18 == errNone) {
      local_18 = ObjDeepCopy(&local_14);
      if (local_18 == errNone) {
        local_1c = ValueCount(local_14);
        _HLock((Handle)local_14);
        local_28 = (int *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        local_30 = gTasks[gCurTask].quadIO;
        while (local_1c = local_1c + -1, local_1c != -1) {
          local_34 = *local_28;
          if (local_34 < 0) {
            DisposeValue(local_14);
            return errDomain;
          }
          if (local_34 != 0) {
            RandomX(&gTasks[gCurTask].quadRL,&eStack_3e);
            local_2c = _X2L(&eStack_3e);
            DVar1 = LDIVS(local_34,local_2c + -1);
            *local_28 = local_30 + DVar1.rem;
          }
          local_28 = local_28 + 1;
        }
        _HUnlock((Handle)local_14);
        local_18 = PopValue(local_10);
        local_18 = PushValue(local_14);
      }
    }
  }
  return local_18;
}


// ==== MonSignum @ 00131aec  size 672  callers: MonSignum

/* ×B [high; C1_math] */

APLError __consulair MonSignum(void)

{
  byte rank;
  APLType AVar1;
  APLError AVar2;
  undefined1 *puVar3;
  extended80 *peVar4;
  bool bVar5;
  extended80 aeStack_5e [4];
  int local_36;
  int local_32;
  short local_2e;
  undefined4 *local_2c;
  int *local_28;
  uint local_24;
  int local_20;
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
  local_28 = (int *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
  rank = (*local_10[0])->rank;
  local_24 = (uint)rank;
  AVar1 = (*local_10[0])->type;
  if (AVar1 == tInt) {
    local_18 = NewValue(&local_14,(char *)0x0,tInt,rank,local_1c);
    peVar4 = aeStack_5e;
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (undefined4 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      local_20 = *local_28;
      if (local_20 < 1) {
        if (local_20 == 0) {
          *local_2c = 0;
        }
        else {
          *local_2c = 0xffffffff;
        }
      }
      else {
        *local_2c = 1;
      }
      local_2c = local_2c + 1;
      local_28 = local_28 + 1;
    }
    local_18 = 0;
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
    local_18 = NewValue(&local_14,(char *)0x0,tInt,rank,local_1c);
    peVar4 = aeStack_5e;
    if (local_18 != errNone) {
      _HUnlock((Handle)local_10[0]);
      return local_18;
    }
    local_2c = (undefined4 *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    local_18 = 0;
    while (local_1c = local_1c - 1, local_1c != 0xffffffff) {
      local_36 = *local_28;
      local_32 = local_28[1];
      local_2e = *(short *)(local_28 + 2);
      bVar5 = local_2e == 0;
      *(undefined4 *)((int)peVar4 + -4) = 0x131ca4;
      _X2B();
      if (bVar5) {
        *local_2c = 0;
      }
      else {
        *(undefined4 *)((int)peVar4 + -4) = 0x131cbc;
        _L2X(0,aeStack_5e);
        *(extended80 **)((int)peVar4 + -4) = aeStack_5e;
        *(int **)((int)peVar4 + -8) = &local_36;
        *(undefined2 *)((int)peVar4 + -10) = 10;
        bVar5 = false;
        *(undefined4 *)((int)peVar4 + -0xe) = 0x131cc8;
        _Pack4();
        puVar3 = (undefined1 *)((int)peVar4 + -10);
        peVar4 = (extended80 *)((int)peVar4 + -10);
        if (bVar5) {
          *local_2c = 0xffffffff;
          peVar4 = (extended80 *)puVar3;
        }
        else {
          *local_2c = 1;
        }
      }
      local_2c = local_2c + 1;
      local_28 = (int *)((int)local_28 + 10);
    }
  }
  for (local_1c = 0; (int)local_1c < (int)local_24; local_1c = local_1c + 1) {
    (&(*local_14)[1].size)[local_1c] = (&(*local_10[0])[1].size)[local_1c];
  }
  *(undefined4 *)((int)peVar4 + -4) = 0x131d74;
  _HUnlock((Handle)local_10[0]);
  *(undefined4 *)((int)peVar4 + -4) = 0x131d78;
  local_18 = PopAndDispose();
  *(undefined4 *)((int)peVar4 + -4) = 0x131d84;
  AVar2 = PushValue(local_14);
  return AVar2;
}


