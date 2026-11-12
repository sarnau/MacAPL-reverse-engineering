// ==== TextListDef @ 00e0000c  size 134  callers: 

/* LDEF 0 entry (Pascal: lMessage, lSelect, lRect, lCell, lDataOffset, lDataLen, lHandle; pops 20
   bytes). Init: indent = (ascent, 4). Draw: MoveTo(topLeft + indent), PenNormal, lock the cells by
   the master pointer flags byte, EraseRect, DrawText the cell, InvertRect if selected, restore the
   flags. Hilite: InvertRect. Close: nothing. */

void TextListDef(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                int *param_5,short param_6,undefined2 param_7,undefined4 *param_8,undefined2 param_9
                ,short param_10)

{
  int iVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  undefined4 *puVar4;
  undefined4 **ppuVar6;
  undefined4 **ppuVar5;
  code *UNRECOVERED_JUMPTABLE;
  byte local_42 [4];
  short local_3e;
  undefined2 local_3c;
  undefined4 local_3a;
  undefined4 *local_36;
  byte local_32;
  undefined1 *local_30;
  undefined4 local_2c;
  undefined4 *local_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  uStack_1c = param_3;
  uStack_20 = param_2;
  ppuVar5 = (undefined4 **)&uStack_24;
  uStack_24 = param_1;
  iVar1 = *param_5;
  if (param_10 == 1) {
    local_28 = (undefined4 *)*param_8;
    local_2c = *(undefined4 *)(iVar1 + 0xc);
    local_30 = (undefined1 *)&local_28;
    __m68k_trap(0xa87e);
    __m68k_trap(0xa893);
    __m68k_trap(0xa89e);
    pbVar2 = *(byte **)(iVar1 + 0x50);
    local_32 = *pbVar2;
    *pbVar2 = *pbVar2 | 0x80;
    ppuVar6 = &local_36;
    local_36 = param_8;
    __m68k_trap(0xa8a3);
    if (0 < param_6) {
      local_3a = *(undefined4 *)pbVar2;
      local_3c = param_7;
      ppuVar6 = (undefined4 **)&local_3e;
      local_3e = param_6;
      __m68k_trap(0xa885);
    }
    if (param_9._0_1_ != '\0') {
      puVar4 = (undefined4 *)((int)ppuVar6 + -4);
      ppuVar6 = (undefined4 **)((int)ppuVar6 + -4);
      *puVar4 = param_8;
      __m68k_trap(0xa8a4);
    }
    ppuVar5 = (undefined4 **)((int)ppuVar6 + 2);
    *pbVar2 = *(byte *)ppuVar6;
    param_10 = 0;
  }
  else {
    param_10 = param_10 + -2;
    if (param_10 == 0) {
      ppuVar5 = &local_28;
      local_28 = param_8;
      __m68k_trap(0xa8a4);
    }
    else if (param_10 < 0) {
      local_30 = (undefined1 *)&local_2c;
      puVar3 = local_30;
      __m68k_trap(0xa88b);
      local_30._0_2_ = (undefined2)((uint)&local_2c >> 0x10);
      *(undefined2 *)(iVar1 + 0xc) = local_30._0_2_;
      *(undefined2 *)(iVar1 + 0xe) = 4;
      ppuVar5 = &local_28;
      local_30 = puVar3;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x00e00048. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(param_10,*ppuVar5,ppuVar5[1],ppuVar5[2],ppuVar5[3]);
  return;
}


