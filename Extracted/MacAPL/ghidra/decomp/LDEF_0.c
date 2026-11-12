// ==== TextListDef @ 00e0000c  size 134  callers: 

/* LDEF 0 entry (Pascal: lMessage, lSelect, lRect, lCell, lDataOffset, lDataLen, lHandle; pops 20
   bytes). Init: indent = (ascent, 4). Draw: MoveTo(topLeft + indent), PenNormal, lock the cells by
   the master pointer flags byte, EraseRect, DrawText the cell, InvertRect if selected, restore the
   flags. Hilite: InvertRect. Close: nothing. */

void __toolboxtrap
TextListDef(short lMessage,Boolean lSelect,Rect *lRect,Point lCell,short lDataOffset,short lDataLen,
           ListHandle lHandle)

{
  ListPtr pLVar1;
  DataHandle ppaBVar2;
  undefined1 *puVar3;
  short sVar4;
  undefined4 *puVar5;
  Rect **ppRVar7;
  byte *pbVar6;
  code *UNRECOVERED_JUMPTABLE;
  byte local_42 [4];
  short local_3e;
  short local_3c;
  DataPtr local_3a;
  Rect *local_36;
  byte local_32;
  undefined1 *local_30;
  Point local_2c;
  undefined4 local_28;
  
  pbVar6 = local_42 + 0x1e;
  pLVar1 = *lHandle;
  if (lMessage == 1) {
    local_28 = *(Rect **)lRect;
    local_2c = pLVar1->indent;
    local_30 = (undefined1 *)&local_28;
    __m68k_trap(0xa87e);
    __m68k_trap(0xa893);
    __m68k_trap(0xa89e);
    ppaBVar2 = pLVar1->cells;
    local_32 = *(byte *)ppaBVar2;
    *(byte *)ppaBVar2 = *(byte *)ppaBVar2 | 0x80;
    ppRVar7 = &local_36;
    local_36 = lRect;
    __m68k_trap(0xa8a3);
    if (0 < lDataLen) {
      local_3a = *ppaBVar2;
      local_3c = lDataOffset;
      ppRVar7 = (Rect **)&local_3e;
      local_3e = lDataLen;
      __m68k_trap(0xa885);
    }
    if (lSelect != 0) {
      puVar5 = (undefined4 *)((int)ppRVar7 + -4);
      ppRVar7 = (Rect **)((int)ppRVar7 + -4);
      *puVar5 = lRect;
      __m68k_trap(0xa8a4);
    }
    pbVar6 = (byte *)((int)ppRVar7 + 2);
    *(byte *)ppaBVar2 = *(byte *)ppRVar7;
    sVar4 = 0;
  }
  else {
    sVar4 = lMessage + -2;
    if (sVar4 == 0) {
      pbVar6 = (byte *)&local_28;
      local_28 = lRect;
      __m68k_trap(0xa8a4);
    }
    else if (sVar4 < 0) {
      local_30 = (undefined1 *)&local_2c;
      puVar3 = local_30;
      __m68k_trap(0xa88b);
      local_30._0_2_ = (INTEGER)((uint)&local_2c >> 0x10);
      (pLVar1->indent).v = local_30._0_2_;
      (pLVar1->indent).h = 4;
      pbVar6 = (byte *)&local_28;
      local_30 = puVar3;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x00e00048. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (sVar4,*(undefined4 *)pbVar6,*(undefined4 *)(pbVar6 + 4),*(undefined4 *)(pbVar6 + 8),
             *(undefined4 *)(pbVar6 + 0xc));
  return;
}


