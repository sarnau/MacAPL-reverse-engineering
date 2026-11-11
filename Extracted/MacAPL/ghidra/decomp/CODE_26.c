// ==== OpInnerProduct @ 001a0000  size 1508  callers: CallProduct,OpInnerProduct

/* f.g [high; C2_prims] */

APLError __consulair OpInnerProduct(void)

{
  uint uVar1;
  int iVar2;
  code *pcStack_e8;
  code *pcStack_e4;
  uint local_e0;
  int iStack_dc;
  uint local_d8;
  int local_d4;
  int iStack_d0;
  int local_cc;
  int local_c8;
  uint local_c4;
  uint local_c0;
  APLError local_bc;
  ScalarKernelArgs SStack_b8;
  ScalarKernelArgs local_84;
  ScalarKernelArgs local_50;
  APLValueHandle local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_bc = PeekValue(local_10,0);
  if ((local_bc == errNone) && (local_bc = PeekValue(&local_14,1), local_bc == errNone)) {
    local_c0 = (uint)(*local_10[0])->rank;
    local_c4 = (uint)(*local_14)->rank;
    uVar1 = local_c0;
    if (local_c0 < 2) {
      uVar1 = local_c4;
    }
    if (uVar1 < 2) {
      local_bc = ScalarDyadic(gCurItem.pos.op.right);
      if (local_bc == errNone) {
        gCurItem.pos.n = gCurItem.pos.n & 0xff;
        local_bc = OpReduce();
      }
    }
    else if (local_c0 == 0 || local_c4 == 0) {
      local_bc = errNotInThisVersion;
    }
    else {
      uVar1 = local_c0;
      if (local_c0 < 3) {
        uVar1 = local_c4;
      }
      if (uVar1 < 3) {
        if (*(int *)(&(*local_10[0])->type + local_c0 * 4) == (*local_14)[1].size) {
          local_84.leftType = (int)(*local_10[0])->type;
          local_84.rightType = (int)(*local_14)->type;
          local_bc = SelectScalarKernel(&local_84,&pcStack_e8,&local_c8,gCurItem.pos.op.right);
          if (local_bc == errNone) {
            local_50.rightType = local_84.resultType;
            local_50.leftType = local_84.resultType;
            local_bc = SelectScalarKernel(&local_50,&pcStack_e4,&local_c8,gCurItem.pos.op.left);
            if (local_bc == errNone) {
              local_50.leftType = local_50.resultType;
              local_bc = SelectScalarKernel(&local_50,&pcStack_e4,&local_c8,gCurItem.pos.op.left);
              if (local_bc == errNone) {
                local_d4 = local_c4 + (local_c0 - 2);
                local_d8 = 1;
                local_bc = 0;
                for (local_c8 = 0; local_c8 < (int)(local_c0 - 1); local_c8 = local_c8 + 1) {
                  gScalarExtent = (&(*local_10[0])[1].size)[local_c8];
                  local_d8 = LMULS((&(*local_10[0])[1].size)[local_c8],local_d8);
                }
                if (local_c0 == 1) {
                  local_e0 = 1;
                }
                else {
                  local_e0 = local_d8;
                }
                for (local_c8 = 1; local_c8 < (int)local_c4; local_c8 = local_c8 + 1) {
                  gScalarExtent = (&(*local_14)[1].size)[local_c8];
                  local_d8 = LMULS((&(*local_14)[1].size)[local_c8],local_d8);
                }
                if (local_c4 == 1) {
                  gScalarExtent = 1;
                }
                local_bc = NewValue(&local_18,(char *)0x0,(APLType)local_50.resultType,
                                    (byte)local_d4,local_d8);
                if (local_bc == errNone) {
                  local_cc = 0;
                  for (local_c8 = 0; local_c8 < (int)(local_c0 - 1); local_c8 = local_c8 + 1) {
                    (&(*local_18)[1].size)[local_cc] = (&(*local_10[0])[1].size)[local_c8];
                    local_cc = local_cc + 1;
                  }
                  for (local_c8 = 1; local_c8 < (int)local_c4; local_c8 = local_c8 + 1) {
                    (&(*local_18)[1].size)[local_cc] = (&(*local_14)[1].size)[local_c8];
                    local_cc = local_cc + 1;
                  }
                  local_1c = (APLValueHandle)0x0;
                  local_c8 = gScalarExtent;
                  gScalarExtent = 1;
                  local_bc = NewValue(&local_1c,(char *)0x0,(APLType)local_84.resultType,0,1);
                  if (local_bc == errNone) {
                    gScalarExtent = local_c8;
                    _HLock((Handle)local_10[0]);
                    _HLock((Handle)local_14);
                    _HLock((Handle)local_18);
                    _HLock((Handle)local_1c);
                    local_84.leftData =
                         (void *)((int)&(*local_10[0])[1].size +
                                 (uint)(byte)((*local_10[0])->rank << 2));
                    local_84.rightData =
                         (void *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
                    SStack_b8.leftData =
                         (void *)((int)&(*local_1c)[1].size + (uint)(byte)((*local_1c)->rank << 2));
                    local_84.count = 1;
                    local_84.dstIndex = 0;
                    local_84.rightIndex = 0;
                    local_84.leftIndex = 0;
                    SStack_b8.dst =
                         (void *)((int)&(*local_18)[1].size + (uint)(byte)((*local_18)->rank << 2));
                    local_50.count = 1;
                    local_50.dstIndex = 0;
                    local_50.rightIndex = 0;
                    local_50.leftIndex = 0;
                    SStack_b8.count = 1;
                    SStack_b8.dstIndex = 0;
                    SStack_b8.leftIndex = 0;
                    SStack_b8.leftType = local_84.resultType;
                    SStack_b8.resultType = local_50.leftType;
                    iStack_dc = *(int *)(&(*local_10[0])->type + local_c0 * 4);
                    local_84.dst = SStack_b8.leftData;
                    local_50.dst = SStack_b8.dst;
                    local_50.leftData = SStack_b8.dst;
                    local_50.rightData = SStack_b8.leftData;
                    for (iStack_d0 = 0; iStack_d0 < (int)local_e0; iStack_d0 = iStack_d0 + 1) {
                      for (local_cc = 0; local_cc < gScalarExtent; local_cc = local_cc + 1) {
                        for (local_c8 = 0; local_c8 < iStack_dc; local_c8 = local_c8 + 1) {
                          local_bc = (*pcStack_e8)(&local_84);
                          if (local_bc != errNone) goto LAB_001a05b0;
                          if (local_c8 == 0) {
                            local_bc = CopyScalarConvert(&SStack_b8);
                          }
                          else {
                            local_bc = (*pcStack_e4)(&local_50);
                          }
                          if (local_bc != errNone) goto LAB_001a05b0;
                          local_84.leftIndex = local_84.leftIndex + 1;
                          local_84.rightIndex = gScalarExtent + local_84.rightIndex;
                        }
                        local_84.leftIndex = local_84.leftIndex - iStack_dc;
                        iVar2 = LMULS(iStack_dc,gScalarExtent);
                        local_84.rightIndex = local_84.rightIndex - (iVar2 + -1);
                        SStack_b8.dstIndex = SStack_b8.dstIndex + 1;
                        local_50.leftIndex = local_50.leftIndex + 1;
                        local_50.dstIndex = local_50.dstIndex + 1;
                      }
                      local_84.leftIndex = iStack_dc + local_84.leftIndex;
                      local_84.rightIndex = local_84.rightIndex - gScalarExtent;
                    }
                    PopAndDispose();
                    PopAndDispose();
                    local_bc = PushValue(local_18);
                    _HUnlock((Handle)local_18);
                  }
LAB_001a05b0:
                  _HUnlock((Handle)local_10[0]);
                  _HUnlock((Handle)local_14);
                  if (local_1c != (APLValueHandle)0x0) {
                    DisposeValue(local_1c);
                  }
                  if (local_bc != errNone) {
                    DisposeValue(local_18);
                  }
                }
              }
            }
          }
        }
        else {
          local_bc = errLength;
        }
      }
      else {
        local_bc = errNotInThisVersion;
      }
    }
  }
  return local_bc;
}


// ==== OpOuterProduct @ 001a05e4  size 768  callers: CallProduct,OpOuterProduct

/* ∘.g [high; C2_prims] */

APLError __consulair OpOuterProduct(void)

{
  uint count;
  code *pcStack_68;
  int local_64;
  uint local_60;
  uint local_5c;
  int local_58;
  int local_54;
  APLError local_50;
  ScalarKernelArgs local_4c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_10 + 3);
  local_50 = PeekValue(local_10,0);
  if ((local_50 == errNone) && (local_50 = PeekValue(&local_14,1), local_50 == errNone)) {
    local_4c.leftType = (int)(*local_10[0])->type;
    local_4c.rightType = (int)(*local_14)->type;
    local_50 = SelectScalarKernel(&local_4c,&pcStack_68,&local_64,gCurItem.pos.op.right);
    if (local_50 == errNone) {
      local_54 = ValueCount(local_10[0]);
      local_58 = ValueCount(local_14);
      local_5c = (uint)(*local_10[0])->rank;
      local_60 = (uint)(*local_14)->rank;
      if (local_60 == 0) {
        if (local_5c == 0) {
          gScalarExtent = 1;
        }
        else {
          gScalarExtent = *(int *)(&(*local_10[0])->type + local_5c * 4);
        }
      }
      else {
        gScalarExtent = *(int *)(&(*local_14)->type + local_60 * 4);
      }
      count = LMULS(local_54,local_58);
      local_50 = NewValue(&local_18,(char *)0x0,(APLType)local_4c.resultType,
                          (char)local_60 + (char)local_5c,count);
      if (local_50 == errNone) {
        for (local_64 = 0; local_64 < (int)local_5c; local_64 = local_64 + 1) {
          (&(*local_18)[1].size)[local_64] = (&(*local_10[0])[1].size)[local_64];
        }
        for (local_64 = 0; local_64 < (int)local_60; local_64 = local_64 + 1) {
          (&(*local_18)[1].size)[local_5c + local_64] = (&(*local_14)[1].size)[local_64];
        }
        _HLock((Handle)local_10[0]);
        _HLock((Handle)local_14);
        _HLock((Handle)local_18);
        local_4c.leftData =
             (void *)((int)&(*local_10[0])[1].size + (uint)(byte)((*local_10[0])->rank << 2));
        local_4c.rightData =
             (void *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
        local_4c.dst = (void *)((int)&(*local_18)[1].size + (uint)(byte)((*local_18)->rank << 2));
        local_4c.dstIndex = 0;
        local_4c.rightIndex = 0;
        local_4c.leftIndex = 0;
        local_4c.leftStep = 0;
        local_4c.unknown0C = 1;
        local_4c.rightStep = 1;
        local_4c.count = local_58;
        while (local_54 = local_54 + -1, local_54 != -1) {
          local_50 = (*pcStack_68)(&local_4c);
          if (local_50 != errNone) {
            DisposeValue(local_18);
            goto LAB_001a08d0;
          }
          local_4c.leftIndex = local_4c.leftIndex + 1;
          local_4c.dstIndex = local_58 + local_4c.dstIndex;
          local_50 = errNone;
        }
        PopAndDispose();
        PopAndDispose();
        local_50 = PushValue(local_18);
        _HUnlock((Handle)local_18);
LAB_001a08d0:
        _HUnlock((Handle)local_10[0]);
        _HUnlock((Handle)local_14);
      }
    }
  }
  return local_50;
}


