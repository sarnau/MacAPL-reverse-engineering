// ==== Pack0_Dispatch @ 00e1000c  size 32  callers: 

/* PACK 0 entry: RecoverHandle/HLock its own handle (old flags byte in D1), pop the selector, jump
   through the word table at $36 (index selector/2) with A1 = the exit stub at $2C, which puts the
   flags byte back. */

void Pack0_Dispatch(ushort param_1)

{
  __m68k_trap(0xa128);
  __m68k_trap(0xa029);
                    /* WARNING: Could not recover jumptable at 0x00e1002a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)Pack0_SelectorTable +
            (int)*(short *)((int)Pack0_SelectorTable + (int)(short)(param_1 >> 1))))(LAB_00e10000);
  return;
}


// ==== Pack0_RestoreState @ 00e1002c  size 10  callers: 

/* Exit stub: RecoverHandle of the package and write the saved flags byte (D1) back into its master
   pointer. */

void Pack0_RestoreState(undefined1 param_1)

{
  __m68k_trap(0xa128);
  LAB_00e10000 = param_1;
  return;
}


// ==== EnterListFromLNew @ 00e1006a  size 4  callers: Pack0_LNew

/* LNew's entry into the shared prologue: drops the return address and joins LockList */

void EnterListFromLNew(void)

{
  __m68k_trap(0xa029);
  __m68k_trap(0xa874);
  __m68k_trap(0xa873);
  return;
}


// ==== EnterList @ 00e1006e  size 20  callers: HiliteCell,Pack0_LActivate,Pack0_LAddColumn,Pack0_LAddRow,Pack0_LAddToCell,Pack0_LAutoScroll,Pack0_LCellSize,Pack0_LClick,Pack0_LDelColumn,Pack0_LDelRow,Pack0_LDispose,Pack0_LDoDraw,Pack0_LDraw,Pack0_LFind,Pack0_LGetCell,Pack0_LGetSelect,Pack0_LNextCell,Pack0_LRect,Pack0_LScroll,Pack0_LSearch,Pack0_LSetCell,Pack0_LSetSelect,Pack0_LSize,Pack0_LUpdate,SetScrollBarValues,UpdateScrollBars

/* The shared prologue . A3 is read before the HLock, which does not move it. */

undefined4 EnterList(undefined4 param_1)

{
  __m68k_trap(0xa029);
  __m68k_trap(0xa874);
  __m68k_trap(0xa873);
  return param_1;
}


// ==== LockList @ 00e10082  size 22  callers: 

/* The second half of the prologue : lock the list, save the port and set the list's port. */

void LockList(void)

{
  __m68k_trap(0xa029);
  __m68k_trap(0xa874);
  __m68k_trap(0xa873);
  return;
}


// ==== LeaveList @ 00e100a0  size 26  callers: 

/* The shared epilogue . `list` is what the epilogue finds in 8(A6) (LNew: A4). */

void LeaveList(short param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
              undefined4 param_5,code *UNRECOVERED_JUMPTABLE)

{
  undefined4 uVar1;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined4 in_stack_00000002;
  undefined1 local_4;
  undefined2 uStack_2;
  
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  local_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = local_4;
  *(undefined4 *)(param_1 + unaff_A6 + 4) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),in_stack_00000002,param_2,param_3,param_4,
             param_5);
  return;
}


// ==== GetScrollExtent @ 00e100ba  size 38  callers: AdjustScrollBars,ClampVisible,Pack0_LClick

/* The range the visible rectangle may cover, in cells . */

void GetScrollExtent(void)

{
  int in_A3;
  int unaff_A6;
  
  *(undefined4 *)(unaff_A6 + -0x24) = *(undefined4 *)(in_A3 + 0x48);
  *(undefined4 *)(unaff_A6 + -0x20) = *(undefined4 *)(in_A3 + 0x4c);
  if ((*(byte *)(in_A3 + 0x26) & 4) != 0) {
    *(short *)(unaff_A6 + -0x1e) = *(short *)(unaff_A6 + -0x1e) + 1;
  }
  if ((*(byte *)(in_A3 + 0x26) & 1) != 0) {
    *(short *)(unaff_A6 + -0x20) = *(short *)(unaff_A6 + -0x20) + 1;
  }
  return;
}


// ==== Pack0_LLastClick @ 00e100e0  size 16  callers: 

/* Not entered through the shared prologue: it copies lastClick into the result and returns with
   `rts` straight to the caller. */

Point __toolboxtrap Pack0_LLastClick(ListHandle lHandle)

{
  Point PVar1;
  
  PVar1.v = ((*lHandle)->lastClick).v;
  PVar1.h = ((*lHandle)->lastClick).h;
  return PVar1;
}


// ==== UpdateScrollBars @ 00e100f0  size 18  callers: Pack0_LCellSize,Pack0_LDoDraw,Pack0_LNew,Pack0_LUpdate,RedrawFrom

/* An internal Pascal routine (own frame, exits through $98). */

void UpdateScrollBars(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                     code *UNRECOVERED_JUMPTABLE)

{
  undefined4 uVar1;
  undefined2 extraout_D4u;
  ushort extraout_D4u_00;
  int extraout_A3;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined4 in_stack_00000002;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  if ((*(byte *)(extraout_A3 + 0x26) & 8) == 0) {
    GetScrollExtent();
    AdjustOneBar(CONCAT22(extraout_D4u,2));
    AdjustOneBar((uint)extraout_D4u_00 << 0x10);
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 8) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),in_stack_00000002,param_1,param_2,param_3,
             param_4);
  return;
}


// ==== SetScrollBarValues @ 00e100fa  size 8  callers: Pack0_LScroll

/* The same without ShowControl/HiliteControl; used by LScroll. */

void SetScrollBarValues(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       code *UNRECOVERED_JUMPTABLE)

{
  undefined4 uVar1;
  undefined2 extraout_D4u;
  ushort extraout_D4u_00;
  int extraout_A3;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined4 in_stack_00000002;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  if ((*(byte *)(extraout_A3 + 0x26) & 8) == 0) {
    GetScrollExtent();
    AdjustOneBar(CONCAT22(extraout_D4u,2));
    AdjustOneBar((uint)extraout_D4u_00 << 0x10);
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 8) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),in_stack_00000002,param_1,param_2,param_3,
             param_4);
  return;
}


// ==== AdjustScrollBars @ 00e10102  size 34  callers: 

/* The common body of the two scroll-bar routines ; hScroll first. */

void AdjustScrollBars(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                     code *UNRECOVERED_JUMPTABLE)

{
  undefined4 uVar1;
  undefined2 extraout_D4u;
  ushort extraout_D4u_00;
  int in_A3;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined4 in_stack_00000002;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  if ((*(byte *)(in_A3 + 0x26) & 8) == 0) {
    GetScrollExtent();
    AdjustOneBar(CONCAT22(extraout_D4u,2));
    AdjustOneBar((uint)extraout_D4u_00 << 0x10);
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 8) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),in_stack_00000002,param_1,param_2,param_3,
             param_4);
  return;
}


// ==== AdjustOneBar @ 00e10124  size 44  callers: AdjustScrollBars

/* Set one scroll bar's range and value . `horiz` is D4 = 2, the hScroll half. With showAndHilite
   (the routine at $150, passed in A2) it is also shown and hilited first; the other caller passes
   the `rts` at $14E. */

void AdjustOneBar(short param_1)

{
  int in_A0;
  code *in_A2;
  int in_A3;
  int unaff_A6;
  
  if (in_A0 != 0) {
    (*in_A2)(*(short *)(in_A3 + 0x14 + (int)param_1) +
             (*(short *)(unaff_A6 + -0x20 + (int)param_1) - *(short *)(in_A3 + 0x18 + (int)param_1))
             ,*(undefined2 *)(unaff_A6 + -0x24 + (int)param_1));
    __m68k_trap(0xa964);
    __m68k_trap(0xa965);
    __m68k_trap(0xa963);
  }
  return;
}


// ==== Pack0_LActivate @ 00e10166  size 54  callers: 

/*  */

void __toolboxtrap Pack0_LActivate(Boolean act,ListHandle lHandle)

{
  undefined4 uVar1;
  int extraout_A3;
  int extraout_A3_00;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined1 in_stack_00000009;
  undefined4 in_stack_0000000a;
  undefined4 in_stack_0000000e;
  undefined4 in_stack_00000012;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  if ((*(byte *)(extraout_A3 + 0x26) & 8) == 0) {
    *(undefined1 *)(extraout_A3 + 0x25) = *(undefined1 *)(unaff_A6 + 0xc);
    ForEachSelected();
    if (*(char *)(extraout_A3_00 + 0x25) == '\0') {
      HideScrollBars();
    }
    else {
      RedrawBar();
      RedrawBar();
    }
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 10) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT31(CONCAT21(lHandle._2_2_,act),in_stack_00000009),in_stack_0000000a,
             in_stack_0000000e,in_stack_00000012);
  return;
}


// ==== HideScrollBars @ 00e1019c  size 10  callers: Pack0_LActivate,Pack0_LUpdate

/* Hide both scroll bars ; hScroll first. */

void HideScrollBars(void)

{
  int in_A3;
  int extraout_A3;
  
  DisposeBarIfAny(*(undefined4 *)(in_A3 + 0x20));
  if (*(int *)(extraout_A3 + 0x1c) != 0) {
    __m68k_trap(0xa958);
  }
  return;
}


// ==== DisposeBarIfAny @ 00e101a6  size 10  callers: HideScrollBars

/* DisposeControl(D0) when D0 is not NIL (tail of HideScrollBars) */

void DisposeBarIfAny(void)

{
  bool in_ZF;
  
  if (!in_ZF) {
    __m68k_trap(0xa958);
  }
  return;
}


// ==== RedrawBar @ 00e101b0  size 22  callers: Pack0_LActivate

/* Force a scroll bar to be drawn : clear contrlVis so ShowControl draws it. */

void RedrawBar(void)

{
  int *in_A2;
  
  if (in_A2 != (int *)0x0) {
    *(undefined1 *)(*in_A2 + 0x10) = 0;
    __m68k_trap(0xa957);
    __m68k_trap(0xa92a);
  }
  return;
}


// ==== Pack0_LAutoScroll @ 00e101c6  size 68  callers: 

/* WARNING: Removing unreachable block (ram,0x00e101e6) */
/* WARNING: Removing unreachable block (ram,0x00e101ee) */
/* WARNING: Heritage AFTER dead removal. Example location: s0x00000002 : 0x00e100ac */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/*  */

void __toolboxtrap Pack0_LAutoScroll(ListHandle lHandle)

{
  int extraout_A3;
  undefined4 extraout_A4;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 in_stack_00000008;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 local_10;
  undefined2 uStack_e;
  undefined2 local_c;
  undefined2 uStack_a;
  undefined2 uStack_8;
  undefined2 uStack_6;
  
  EnterList();
  uStack_8 = (undefined2)((uint)(unaff_A6 + -0x1c) >> 0x10);
  uStack_6 = (undefined2)(unaff_A6 + -0x1c);
  *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(extraout_A3 + 0x48);
  local_c = (undefined2)((uint)extraout_A4 >> 0x10);
  uStack_a = (undefined2)extraout_A4;
  __m68k_trap(0xa9e7);
  local_10 = (undefined1)((uint)*(undefined4 *)(unaff_A6 + -4) >> 0x18);
  uStack_e = (undefined2)*(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  **(undefined1 **)(unaff_A6 + 8) = local_10;
  *(undefined4 *)(unaff_A6 + 8) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22(uStack_e,local_c),CONCAT22(uStack_a,uStack_8),
             CONCAT31(CONCAT21(uStack_6,1),0xe1),CONCAT22(0x1ca,in_stack_00000000),
             CONCAT22(in_stack_00000002,lHandle._0_2_),CONCAT22(lHandle._2_2_,in_stack_00000008));
  return;
}


// ==== PtInVisible @ 00e1020a  size 14  callers: Pack0_LAutoScroll

/* PtInRect(D7, &list->visible): is the cell D7 inside the visible cell range */

void PtInVisible(void)

{
  __m68k_trap(0xa8ad);
  return;
}


// ==== Pack0_LClick @ 00e10218  size 638  callers: 

/*  */

Boolean __toolboxtrap Pack0_LClick(Point pt,short modifiers,ListHandle lHandle)

{
  code *pcVar1;
  char cVar2;
  int iVar3;
  undefined1 uVar4;
  int iVar5;
  short sVar6;
  short sVar8;
  uint uVar7;
  short sVar9;
  undefined4 uVar10;
  short sVar11;
  undefined4 uVar12;
  short extraout_D3w;
  undefined4 uVar13;
  undefined4 uVar14;
  byte bVar15;
  undefined4 uVar16;
  undefined4 extraout_D5;
  uint uVar17;
  undefined4 extraout_D5_00;
  undefined4 uVar18;
  int iVar19;
  int extraout_D7;
  int extraout_D7_00;
  code *UNRECOVERED_JUMPTABLE;
  code *extraout_A2;
  code *extraout_A2_00;
  code *extraout_A2_01;
  short *extraout_A3;
  short *extraout_A3_00;
  int extraout_A3_01;
  short *extraout_A3_02;
  short *psVar20;
  undefined4 extraout_A4;
  undefined4 extraout_A4_00;
  undefined4 extraout_A4_01;
  int unaff_A6;
  undefined1 *puVar21;
  undefined1 *puVar22;
  undefined2 *puVar24;
  undefined1 *puVar23;
  undefined2 *puVar25;
  bool bVar26;
  undefined8 uVar27;
  Boolean in_stack_0000000e;
  undefined2 local_32;
  undefined4 uStack_30;
  short local_2c;
  short sStack_2a;
  undefined2 local_28;
  short sStack_26;
  short sStack_24;
  short sStack_22;
  short sStack_20;
  char cStack_1e;
  undefined1 uStack_1d;
  undefined2 uStack_1c;
  short local_1a;
  short sStack_18;
  undefined4 uStack_16;
  undefined4 local_12;
  undefined4 local_e;
  undefined4 uStack_4;
  
  uStack_4 = 0xe1021c;
  EnterList();
  uStack_4 = 0xe10220;
  GetScrollExtent();
  sVar11 = sStack_18;
  sVar8 = local_1a;
  *(undefined1 *)(unaff_A6 + 0x12) = 0;
  *(byte *)(unaff_A6 + 0xc) = *(byte *)(unaff_A6 + 0xc) | 0x80;
  iVar19 = -0x7fff8000;
  uVar13 = *(undefined4 *)(unaff_A6 + 0xe);
  *(undefined1 *)(unaff_A6 + 0xe) = *(undefined1 *)(extraout_A3 + 0x12);
  local_e = uVar13;
  local_12 = *(undefined4 *)(extraout_A3 + 4);
  iVar3 = unaff_A6 + -0x1c;
  uStack_16._0_2_ = (short)((uint)iVar3 >> 0x10);
  uStack_16._2_2_ = (undefined2)iVar3;
  __m68k_trap(0xa96c);
  puVar25 = (undefined2 *)((int)&uStack_16 + 2);
  sStack_18 = (short)uVar13;
  sVar6 = sStack_18;
  local_1a = (short)((uint)uVar13 >> 0x10);
  sVar9 = local_1a;
  if (uStack_16._0_2_ == 0) {
    uStack_1d = (undefined1)((uint)extraout_A3 >> 0x10);
    uStack_1c = SUB42(extraout_A3,0);
    cStack_1e = __m68k_trap(0xa8ad);
    puVar24 = &uStack_1c;
    puVar25 = &uStack_1c;
    uStack_16 = iVar3;
    UNRECOVERED_JUMPTABLE = extraout_A2;
    psVar20 = extraout_A3;
    uVar10 = extraout_A4;
    cVar2 = cStack_1e;
    while (iVar3 = uStack_16, cVar2 != '\0') {
      pcVar1 = *(code **)(psVar20 + 0x1a);
      bVar26 = pcVar1 == (code *)0x0;
      if (!bVar26) {
        *(undefined4 *)((int)puVar24 + -4) = 0xe10268;
        (*pcVar1)();
        uVar13 = extraout_D5;
        iVar19 = extraout_D7;
        UNRECOVERED_JUMPTABLE = extraout_A2_00;
        psVar20 = extraout_A3_00;
        uVar10 = extraout_A4_00;
        puVar25 = puVar24;
        iVar3 = uStack_16;
        if (bVar26) break;
      }
      puVar21 = (undefined1 *)((int)puVar24 + -8);
      *(short **)((int)puVar24 + -8) = psVar20;
      *(undefined4 *)((int)puVar24 + -0xc) = uVar13;
      __m68k_trap(0xa94e);
      uVar7 = *(uint *)((int)puVar24 + -0xc);
      if ((short)uVar7 == psVar20[3]) {
        uVar7 = CONCAT22((short)(uVar7 >> 0x10),(short)uVar7 + -1);
      }
      uVar17 = uVar7 << 0x10 | uVar7 >> 0x10;
      sVar8 = (short)(uVar7 >> 0x10);
      if (sVar8 == psVar20[2]) {
        uVar17 = CONCAT22((short)uVar7,sVar8 + -1);
      }
      sVar9 = 0;
      sVar11 = 0;
      sVar8 = (short)(uVar17 >> 0x10);
      if (((sVar8 <= psVar20[1]) && (*(short *)(unaff_A6 + -0x22) < psVar20[0xb])) &&
         ((*(byte *)((int)psVar20 + 0x27) & 1) != 0)) {
        sVar11 = -1;
      }
      if (((psVar20[3] <= (short)(sVar8 + 1)) && (psVar20[0xd] < *(short *)(unaff_A6 + -0x1e))) &&
         ((*(byte *)((int)psVar20 + 0x27) & 1) != 0)) {
        sVar11 = 1;
      }
      if ((((short)uVar17 <= *psVar20) && (*(short *)(unaff_A6 + -0x24) < psVar20[10])) &&
         ((*(byte *)((int)psVar20 + 0x27) & 2) != 0)) {
        sVar9 = -1;
      }
      if (((psVar20[2] <= (short)((short)uVar17 + 1)) &&
          (psVar20[0xc] < *(short *)(unaff_A6 + -0x20))) &&
         ((*(byte *)((int)psVar20 + 0x27) & 2) != 0)) {
        sVar9 = 1;
      }
      if (sVar11 != 0 || sVar9 != 0) {
        *(short *)((int)puVar24 + -10) = sVar11;
        *(short *)((int)puVar24 + -0xc) = sVar9;
        *(undefined4 *)((int)puVar24 + -0x10) = uVar10;
        puVar21 = (undefined1 *)((int)puVar24 + -0x12);
        *(undefined2 *)((int)puVar24 + -0x12) = 0x50;
        __m68k_trap(0xa9e7);
      }
      *(uint *)(puVar21 + -4) = uVar17 << 0x10 | uVar17 >> 0x10;
      puVar22 = puVar21 + -8;
      *(undefined4 *)(puVar21 + -8) = *(undefined4 *)psVar20;
      *(undefined1 **)(puVar21 + -0xc) = puVar21 + -4;
      __m68k_trap(0xa87f);
      iVar3 = CONCAT22(psVar20[10] + *(ushort *)(puVar21 + -0xc) / (ushort)psVar20[8],
                       psVar20[0xb] + *(ushort *)(puVar21 + -10) / (ushort)psVar20[9]);
      puVar23 = puVar21 + -8;
      if (iVar19 != iVar3) {
        bVar15 = *(byte *)(unaff_A6 + 0xc);
        *(byte *)(unaff_A6 + 0xc) = bVar15 & 0x7f;
        if ((bVar15 & 0x80) != 0) {
          *(char *)(unaff_A6 + 0x12) = -(iVar3 == *(int *)(psVar20 + 0x1c));
          *(int *)(psVar20 + 0x1c) = iVar3;
          *(int *)(puVar21 + -0xc) = iVar19;
          *(int *)(puVar21 + -0x10) = iVar3;
          *(undefined4 *)(puVar21 + -0x14) = 0xe10360;
          CellIndex();
          bVar15 = -(-1 < *(char *)(extraout_A3_01 + 0x56 + (int)extraout_D3w));
          *(byte *)(unaff_A6 + 0xd) = bVar15;
          uVar13 = *(undefined4 *)(puVar21 + -0x10);
          __m68k_trap(0xa975);
          iVar3 = *(int *)(puVar21 + -0xc);
          iVar19 = *(int *)(extraout_A3_01 + 0x28);
          *(undefined4 *)(extraout_A3_01 + 0x28) = *(undefined4 *)(puVar21 + -0xc);
          iVar5 = DoubleTime;
          *(byte *)(unaff_A6 + 0x12) =
               ~bVar15 & -(iVar3 - iVar19 <= iVar5) & *(byte *)(unaff_A6 + 0x12);
          *(undefined4 *)(puVar21 + -0xc) = *(undefined4 *)(extraout_A3_01 + 0x2c);
          *(undefined4 *)(puVar21 + -0x10) = *(undefined4 *)(puVar21 + -0xc);
          *(undefined1 **)(puVar21 + -0x14) = puVar21 + -0x10;
          *(undefined4 *)(puVar21 + -0x18) = 0xfffdfffd;
          __m68k_trap(0xa8a9);
          *(undefined4 *)(puVar21 + -0x1e) = extraout_D5_00;
          *(undefined1 **)(puVar21 + -0x22) = puVar21 + -0x18;
          uVar4 = __m68k_trap(0xa8ad);
          puVar21[-0x22] = uVar4;
          *(byte *)(unaff_A6 + 0x12) = puVar21[-0x22] & *(byte *)(unaff_A6 + 0x12);
          puVar22 = puVar21 + -0x18;
          *(undefined4 *)(extraout_A3_01 + 0x2c) = extraout_D5_00;
          if ((*(byte *)(unaff_A6 + 0xe) & 0x80) == 0) {
            if ((*(byte *)(unaff_A6 + 0xc) & 1) == 0) {
              if ((*(byte *)(unaff_A6 + 0xc) & 2) == 0) {
                if ((*(byte *)(unaff_A6 + 0xe) & 0x40) == 0) goto LAB_00e10436;
                *(byte *)(unaff_A6 + 0xe) = *(byte *)(unaff_A6 + 0xe) | 0x10;
                if ((*(byte *)(unaff_A6 + 0xe) & 8) != 0) {
                  *(byte *)(unaff_A6 + 0xe) = *(byte *)(unaff_A6 + 0xe) & 0xfb;
                  *(byte *)(unaff_A6 + 0xe) = *(byte *)(unaff_A6 + 0xe) | 0x20;
                  goto LAB_00e103c8;
                }
              }
              *(undefined4 *)(puVar21 + -0x1c) = uVar13;
              *(undefined4 *)(puVar21 + -0x20) = 0xe103f6;
              uVar27 = ForEachSelected(0x80008000);
              uVar13 = *(undefined4 *)(puVar21 + -0x1c);
              if (((int)uVar27 == -0x7fff8000) || ((*(byte *)(unaff_A6 + 0xe) & 0x10) != 0)) {
                uVar27 = CONCAT44(uVar13,uVar13);
              }
              *(undefined8 *)(puVar21 + -0x18) = uVar27;
            }
            else {
              *(byte *)(unaff_A6 + 0xe) = *(byte *)(unaff_A6 + 0xe) | 4;
LAB_00e103c8:
              *(byte *)(unaff_A6 + 0xe) = *(byte *)(unaff_A6 + 0xe) | 0x10;
              *(byte *)(unaff_A6 + 0xe) = *(byte *)(unaff_A6 + 0xe) | 8;
            }
            *(code **)(puVar21 + -0x1c) = SelectRange;
            if ((*(byte *)(unaff_A6 + 0xe) & 0x20) != 0) {
LAB_00e10470:
              *(undefined4 *)(puVar21 + -0x20) = 0xe10478;
              ForEachSelected(uVar13);
            }
            puVar22 = puVar21 + -0x18;
            UNRECOVERED_JUMPTABLE = *(code **)(puVar21 + -0x1c);
          }
          else {
LAB_00e10436:
            UNRECOVERED_JUMPTABLE = SelectOnly;
            if (*(char *)(unaff_A6 + 0xd) != '\0') {
              *(code **)(puVar21 + -0x1c) = SelectOnly;
              goto LAB_00e10470;
            }
          }
        }
        *(undefined4 *)(puVar22 + -4) = 0xe1047c;
        (*UNRECOVERED_JUMPTABLE)();
        iVar19 = extraout_D7_00;
        UNRECOVERED_JUMPTABLE = extraout_A2_01;
        psVar20 = extraout_A3_02;
        uVar10 = extraout_A4_01;
        puVar23 = puVar22;
      }
      puVar25 = (undefined2 *)(puVar23 + -4);
      puVar24 = (undefined2 *)(puVar23 + -4);
      *(undefined1 **)(puVar23 + -8) = puVar23 + -4;
      __m68k_trap(0xa972);
      uVar13 = *(undefined4 *)(puVar23 + -8);
      *(undefined4 *)(psVar20 + 0x18) = uVar13;
      __m68k_trap(0xa973);
      cVar2 = puVar23[-6];
    }
  }
  else {
    iVar19 = *(int *)(unaff_A6 + -0x1c);
    if ((iVar19 == *(int *)(extraout_A3 + 0x10)) ||
       (local_1a = sVar8, sStack_18 = sVar11, iVar19 == *(int *)(extraout_A3 + 0xe))) {
      sStack_18 = (short)iVar19;
      local_1a = (short)((uint)iVar19 >> 0x10);
      sStack_22 = local_1a;
      if ((iVar3 < 0x810000) || (0xfdffff < iVar3)) {
        iVar3 = CONCAT22(sStack_18,uStack_16._2_2_);
        uStack_1c = (undefined2)((uint)extraout_A4 >> 0x10);
        local_1a = (short)extraout_A4;
        __m68k_trap(0xa95b);
        sStack_2a = 0xe1;
        local_28 = 0x5c8;
        __m68k_trap(0xa968);
        puVar25 = &local_28;
        sStack_26 = sVar9;
        sStack_24 = sVar6;
        sStack_20 = sStack_18;
        sStack_18 = sStack_22;
      }
      else {
        __m68k_trap(0xa960);
        cStack_1e = (char)((uint)iVar19 >> 8);
        uStack_1d = (undefined1)iVar19;
        uVar13 = DAT_00000a06;
        puVar25 = &local_28;
        local_28 = (undefined2)((uint)uVar13 >> 0x10);
        sStack_26 = (short)uVar13;
        __m68k_trap(0xa968);
        __m68k_trap(0xa960);
        uVar7 = (uint)(ushort)(local_1a - sStack_18);
        local_2c = local_1a;
        sStack_2a = sStack_18;
        sStack_24 = sVar9;
        sStack_22 = sVar6;
        sStack_20 = local_1a;
        if ((ushort)(local_1a - sStack_18) != 0) {
          if (iVar19 != *(int *)(extraout_A3 + 0x10)) {
            uVar7 = uVar7 << 0x10;
          }
          local_2c = (short)(uVar7 >> 0x10);
          sStack_2a = (short)uVar7;
          uStack_30 = extraout_A4;
          puVar25 = &local_32;
          local_32 = 0x50;
          __m68k_trap(0xa9e7);
        }
      }
    }
  }
  puVar23 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)puVar25 + 4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar23 = *(undefined1 *)((int)puVar25 + 4);
  uVar13 = *(undefined4 *)((int)puVar25 + 6);
  uVar10 = *(undefined4 *)((int)puVar25 + 10);
  uVar12 = *(undefined4 *)((int)puVar25 + 0xe);
  uVar14 = *(undefined4 *)((int)puVar25 + 0x12);
  uVar16 = *(undefined4 *)((int)puVar25 + 0x16);
  uVar18 = *(undefined4 *)((int)puVar25 + 0x1a);
  UNRECOVERED_JUMPTABLE = *(code **)((int)puVar25 + 0x22);
  *(undefined4 *)(unaff_A6 + 0xe) = *(undefined4 *)(unaff_A6 + 4);
  uStack_16 = iVar3;
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar13,uVar10,uVar12,uVar14,uVar16,uVar18);
  return in_stack_0000000e;
}


// ==== ClickScrollBar @ 00e10496  size 106  callers: 

/* LClick in one of the list's scroll bars  */

void ClickScrollBar(undefined4 param_1,short param_2)

{
  undefined1 *puVar1;
  int iVar2;
  short sVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  code *UNRECOVERED_JUMPTABLE;
  int in_A3;
  undefined4 in_A4;
  int unaff_A6;
  undefined2 *puVar11;
  undefined2 local_1e [3];
  short local_18;
  short sStack_16;
  undefined2 local_14;
  short sStack_12;
  short local_10;
  short sStack_e;
  short local_c;
  short sStack_a;
  undefined2 uStack_8;
  short local_6;
  short sStack_4;
  short sStack_2;
  
  iVar2 = *(int *)(unaff_A6 + -0x1c);
  if ((iVar2 == *(int *)(in_A3 + 0x20)) ||
     (puVar11 = (undefined2 *)register_SP, sVar3 = sStack_4, iVar2 == *(int *)(in_A3 + 0x1c))) {
    sStack_4 = (short)iVar2;
    local_6 = (short)((uint)iVar2 >> 0x10);
    sVar3 = local_6;
    sStack_e = (short)param_1;
    local_10 = (short)((uint)param_1 >> 0x10);
    if ((param_2 < 0x81) || (0xfd < param_2)) {
      uStack_8 = (undefined2)((uint)in_A4 >> 0x10);
      local_6 = (short)in_A4;
      __m68k_trap(0xa95b);
      sStack_16 = 0xe1;
      local_14 = 0x5c8;
      __m68k_trap(0xa968);
      puVar11 = &local_14;
      sStack_12 = local_10;
      local_10 = sStack_e;
      sStack_e = sVar3;
      local_c = sStack_4;
      sStack_2 = sStack_4;
    }
    else {
      __m68k_trap(0xa960);
      uVar5 = DAT_00000a06;
      puVar11 = &local_14;
      local_14 = (undefined2)((uint)uVar5 >> 0x10);
      sStack_12 = (short)uVar5;
      __m68k_trap(0xa968);
      __m68k_trap(0xa960);
      uVar4 = (uint)(ushort)(local_6 - sStack_4);
      local_18 = local_6;
      sStack_16 = sStack_4;
      local_c = local_6;
      sStack_a = sStack_4;
      sVar3 = sStack_4;
      if ((ushort)(local_6 - sStack_4) != 0) {
        if (iVar2 != *(int *)(in_A3 + 0x20)) {
          uVar4 = uVar4 << 0x10;
        }
        local_18 = (short)(uVar4 >> 0x10);
        sStack_16 = (short)uVar4;
        puVar11 = local_1e;
        local_1e[0] = 0x50;
        __m68k_trap(0xa9e7);
      }
    }
  }
  sStack_4 = sVar3;
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)puVar11 + 4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)puVar11 + 4);
  uVar5 = *(undefined4 *)((int)puVar11 + 6);
  uVar6 = *(undefined4 *)((int)puVar11 + 10);
  uVar7 = *(undefined4 *)((int)puVar11 + 0xe);
  uVar8 = *(undefined4 *)((int)puVar11 + 0x12);
  uVar9 = *(undefined4 *)((int)puVar11 + 0x16);
  uVar10 = *(undefined4 *)((int)puVar11 + 0x1a);
  UNRECOVERED_JUMPTABLE = *(code **)((int)puVar11 + 0x22);
  *(undefined4 *)(unaff_A6 + 0xe) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar5,uVar6,uVar7,uVar8,uVar9,uVar10);
  return;
}


// ==== SelectOnly @ 00e10500  size 8  callers: Pack0_LClick

/* Plain clicks and lOnlyOne : deselect the previous cell, select the new one. On the first pass
   prev is , outside any list. */

void SelectOnly(void)

{
  CallLSetSelect(0);
  __m68k_trap(0xa9e7);
  return;
}


// ==== CallLSetSelect @ 00e10508  size 14  callers: SelectOnly

/* LSetSelect(D6, D7, A4) through _Pack0 (selector $5C) */

void CallLSetSelect(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== GrowSelBounds @ 00e10516  size 30  callers: 

/*  */

void GrowSelBounds(void)

{
  uint uVar1;
  uint uVar2;
  short sVar3;
  uint extraout_D7;
  short sVar5;
  uint uVar4;
  undefined8 uVar6;
  
  uVar6 = IndexToCell();
  sVar3 = 1;
  uVar4 = extraout_D7;
  do {
    uVar1 = (uint)((ulonglong)uVar6 >> 0x20);
    uVar2 = (uint)uVar6;
    sVar5 = (short)uVar4;
    if (sVar5 < (short)((ulonglong)uVar6 >> 0x20)) {
      uVar1 = CONCAT22((short)((ulonglong)uVar6 >> 0x30),sVar5);
    }
    if ((short)uVar6 < sVar5) {
      uVar2 = CONCAT22((short)((ulonglong)uVar6 >> 0x10),sVar5);
    }
    uVar4 = uVar4 << 0x10 | uVar4 >> 0x10;
    uVar6 = CONCAT44(uVar1 << 0x10 | uVar1 >> 0x10,uVar2 << 0x10 | uVar2 >> 0x10);
    sVar3 = sVar3 + -1;
  } while (sVar3 != -1);
  return;
}


// ==== SelectRange @ 00e10534  size 148  callers: Pack0_LClick

/* Shift, command and extendDrag clicks : set every cell of the rectangle from the anchor to the
   current cell, and clear the ones of the previous range that are no longer in it. */

void SelectRange(undefined2 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  short sVar2;
  undefined1 uVar3;
  byte bVar4;
  short sVar5;
  short sVar6;
  short *psVar7;
  undefined4 in_A4;
  int unaff_A6;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 local_20 [24];
  undefined4 auStack_8 [2];
  
  auStack_8[0] = param_2;
  __m68k_trap(0xa8ac);
  *(short *)(unaff_A6 + -0x18) = *(short *)(unaff_A6 + -0x18) + 1;
  *(short *)(unaff_A6 + -0x16) = *(short *)(unaff_A6 + -0x16) + 1;
  psVar7 = (short *)auStack_8;
  if ((*(byte *)(unaff_A6 + 0xe) & 8) != 0) {
    psVar7 = (short *)(unaff_A6 + -0x1c);
  }
  puVar9 = local_20;
  __m68k_trap(0xa8ab);
  sVar6 = *psVar7;
  uVar1 = *(undefined4 *)(psVar7 + 1);
  sVar2 = psVar7[3];
  do {
    sVar5 = psVar7[1];
    puVar8 = puVar9;
    do {
      *(short *)(puVar8 + -4) = sVar5;
      *(short *)(puVar8 + -6) = sVar6;
      *(int *)(puVar8 + -10) = unaff_A6 + -0x1c;
      uVar3 = __m68k_trap(0xa8ad);
      puVar8[-10] = uVar3;
      bVar4 = puVar8[-10];
      if ((bVar4 != 0) ||
         ((puVar9 = puVar8 + -8, (*(byte *)(unaff_A6 + 0xe) & 8) == 0 &&
          (puVar9 = puVar8 + -8, (*(byte *)(unaff_A6 + 0xe) & 0x10) == 0)))) {
        if ((*(byte *)(unaff_A6 + 0xe) & 4) != 0) {
          bVar4 = *(byte *)(unaff_A6 + 0xd) & bVar4;
        }
        puVar8[-10] = bVar4;
        *(short *)(puVar8 + -0xc) = sVar5;
        *(undefined2 *)(puVar8 + -0xe) = param_1;
        *(undefined4 *)(puVar8 + -0x12) = in_A4;
        puVar9 = puVar8 + -0x14;
        *(undefined2 *)(puVar8 + -0x14) = 0x5c;
        __m68k_trap(0xa9e7);
      }
      sVar5 = sVar5 + 1;
      puVar8 = puVar9;
    } while (sVar5 <= sVar2);
    sVar6 = sVar6 + 1;
  } while (sVar6 <= (short)uVar1);
  *(undefined4 *)(puVar9 + 0xc) = *(undefined4 *)(unaff_A6 + -0x1c);
  *(undefined4 *)(puVar9 + 0x10) = *(undefined4 *)(unaff_A6 + -0x18);
  return;
}


// ==== ScrollAction @ 00e105c8  size 108  callers: 

/* The scroll bar action procedure for the arrows and the gray area . It runs inside TrackControl;
   LClick has put the list handle into the control's refCon. */

void ScrollAction(undefined4 param_1,short param_2,int *param_3)

{
  int iVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  code *UNRECOVERED_JUMPTABLE;
  undefined2 local_12;
  int *local_10;
  uint local_c;
  undefined4 local_8;
  
  local_8 = param_1;
  iVar1 = **(int **)(*param_3 + 0x24);
  puVar6 = (undefined4 *)(iVar1 + 0x14);
  if (param_3 != *(int **)(iVar1 + 0x20)) {
    puVar6 = (undefined4 *)(iVar1 + 0x12);
  }
  uVar4 = 1;
  puVar7 = &local_8;
  if (-1 < (short)(param_2 + -0x14)) {
    uVar2 = param_2 - 0x16;
    if (-1 < (int)((uint)uVar2 << 0x10)) {
      puVar7 = &local_8;
      if (1 < (short)uVar2) goto LAB_00e10626;
      uVar3 = ~((short)*puVar6 - (short)puVar6[1]);
      uVar4 = (uint)uVar3;
      if (uVar3 == 0) {
        uVar4 = 1;
      }
    }
    uVar5 = uVar4;
    if ((uVar2 & 1) == 0) {
      uVar5 = (uint)(ushort)-(short)uVar4;
    }
    uVar4 = uVar5 << 0x10;
    if (param_3 == *(int **)(iVar1 + 0x20)) {
      uVar4 = uVar5;
    }
    local_c = uVar4;
    local_10 = *(int **)(*param_3 + 0x24);
    puVar7 = (undefined4 *)&local_12;
    local_12 = 0x50;
    __m68k_trap(0xa9e7);
  }
LAB_00e10626:
                    /* WARNING: Could not recover jumptable at 0x00e10632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar4,*puVar7);
  return;
}


// ==== HiliteCell @ 00e10634  size 18  callers: HiliteCellAt

/* An internal Pascal routine: lHiliteMsg for a cell whose selection changed, only when the list is
   active. */

void HiliteCell(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               code *UNRECOVERED_JUMPTABLE)

{
  undefined4 uVar1;
  int extraout_A3;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined4 in_stack_00000002;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  if (*(char *)(extraout_A3 + 0x25) != '\0') {
    SendHiliteMsg();
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),in_stack_00000002,param_1,param_2,param_3,
             param_4);
  return;
}


// ==== SendHiliteMsg @ 00e10646  size 8  callers: HiliteCell

/* Call the LDEF with lHiliteMsg (2) for cell D6; joins DrawCellMsg */

void SendHiliteMsg(undefined4 param_1)

{
  undefined2 extraout_D6w;
  code *pcVar1;
  int in_A3;
  int extraout_A3;
  int extraout_A3_00;
  int unaff_A6;
  int *piVar2;
  bool bVar3;
  undefined1 auStack_4a [4];
  undefined2 uStack_46;
  undefined2 uStack_44;
  int iStack_3e;
  undefined4 uStack_3a;
  int iStack_36;
  int iStack_32;
  int iStack_2e;
  undefined2 uStack_2a;
  char cStack_28;
  undefined1 uStack_27;
  undefined2 uStack_26;
  int iStack_24;
  undefined2 uStack_1a;
  int iStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 local_4;
  
  bVar3 = (*(byte *)(in_A3 + 0x26) & 8) == 0;
  if (bVar3) {
    uStack_8 = 0xe1066c;
    local_4 = param_1;
    GetCellInfo(2);
    if (!bVar3) {
      __m68k_trap(0xa8d8);
      uStack_c = uStack_8;
      __m68k_trap(0xa87a);
      iStack_10 = unaff_A6 + -0x1c;
      uStack_1a = 0x4c;
      __m68k_trap(0xa9e7);
      iStack_24 = unaff_A6 + -0x1c;
      cStack_28 = (char)((uint)iStack_24 >> 0x18);
      uStack_27 = (undefined1)((uint)iStack_24 >> 0x10);
      uStack_26 = (undefined2)iStack_24;
      __m68k_trap(0xa8aa);
      piVar2 = (int *)&uStack_26;
      if (cStack_28 != '\0') {
        iStack_2e = unaff_A6 + -0x1c;
        uStack_2a = (undefined2)((uint)iStack_2e >> 0x10);
        cStack_28 = (char)((uint)iStack_2e >> 8);
        uStack_27 = (undefined1)iStack_2e;
        __m68k_trap(0xa87b);
        iStack_36 = *(int *)(*(int *)(extraout_A3 + 8) + 0x1c);
        bVar3 = iStack_36 == 0;
        __m68k_trap(0xa8e4);
        uStack_3a = 0xe106aa;
        iStack_32 = iStack_36;
        pcVar1 = (code *)LockDefProc();
        piVar2 = &iStack_36;
        if (!bVar3) {
          uStack_3a = CONCAT22(uStack_3a._0_2_,extraout_D6w);
          uStack_3a = CONCAT13(*(byte *)(extraout_A3_00 + 0x25) &
                               -(*(char *)(extraout_A3_00 + 0x56 + (int)*(short *)(unaff_A6 + -0x14)
                                          ) < '\0'),uStack_3a._1_3_);
          iStack_3e = unaff_A6 + -0x1c;
          uStack_44 = *(undefined2 *)(unaff_A6 + -0xc);
          uStack_46 = *(undefined2 *)(unaff_A6 + -0x10);
          (*pcVar1)();
          UnlockDefProc();
          piVar2 = (int *)auStack_4a;
        }
      }
      piVar2[-1] = *piVar2;
      __m68k_trap(0xa879);
      __m68k_trap(0xa8d9);
    }
  }
  return;
}


// ==== Pack0_LDraw @ 00e1064e  size 12  callers: 

/*  */

void __toolboxtrap Pack0_LDraw(Point theCell,ListHandle lHandle)

{
  undefined4 uVar1;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 in_stack_0000000c;
  undefined4 in_stack_0000000e;
  undefined4 in_stack_00000012;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  SendDrawMsg();
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,theCell.v),CONCAT22(theCell.h,in_stack_0000000c),
             in_stack_0000000e,in_stack_00000012);
  return;
}


// ==== SendDrawMsg @ 00e1065a  size 6  callers: Pack0_LAddToCell,Pack0_LDraw,Pack0_LUpdate

/* Call the LDEF with lDrawMsg (1); joins DrawCellMsg */

void SendDrawMsg(undefined4 param_1)

{
  undefined2 extraout_D6w;
  code *pcVar1;
  int in_A3;
  int extraout_A3;
  int extraout_A3_00;
  int unaff_A6;
  int *piVar2;
  bool bVar3;
  undefined1 auStack_4a [4];
  undefined2 uStack_46;
  undefined2 uStack_44;
  int iStack_3e;
  undefined4 uStack_3a;
  int iStack_36;
  int iStack_32;
  int iStack_2e;
  undefined2 uStack_2a;
  char cStack_28;
  undefined1 uStack_27;
  undefined2 uStack_26;
  int iStack_24;
  undefined2 uStack_1a;
  int iStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 local_4;
  
  bVar3 = (*(byte *)(in_A3 + 0x26) & 8) == 0;
  if (bVar3) {
    uStack_8 = 0xe1066c;
    local_4 = param_1;
    GetCellInfo(1);
    if (!bVar3) {
      __m68k_trap(0xa8d8);
      uStack_c = uStack_8;
      __m68k_trap(0xa87a);
      iStack_10 = unaff_A6 + -0x1c;
      uStack_1a = 0x4c;
      __m68k_trap(0xa9e7);
      iStack_24 = unaff_A6 + -0x1c;
      cStack_28 = (char)((uint)iStack_24 >> 0x18);
      uStack_27 = (undefined1)((uint)iStack_24 >> 0x10);
      uStack_26 = (undefined2)iStack_24;
      __m68k_trap(0xa8aa);
      piVar2 = (int *)&uStack_26;
      if (cStack_28 != '\0') {
        iStack_2e = unaff_A6 + -0x1c;
        uStack_2a = (undefined2)((uint)iStack_2e >> 0x10);
        cStack_28 = (char)((uint)iStack_2e >> 8);
        uStack_27 = (undefined1)iStack_2e;
        __m68k_trap(0xa87b);
        iStack_36 = *(int *)(*(int *)(extraout_A3 + 8) + 0x1c);
        bVar3 = iStack_36 == 0;
        __m68k_trap(0xa8e4);
        uStack_3a = 0xe106aa;
        iStack_32 = iStack_36;
        pcVar1 = (code *)LockDefProc();
        piVar2 = &iStack_36;
        if (!bVar3) {
          uStack_3a = CONCAT22(uStack_3a._0_2_,extraout_D6w);
          uStack_3a = CONCAT13(*(byte *)(extraout_A3_00 + 0x25) &
                               -(*(char *)(extraout_A3_00 + 0x56 + (int)*(short *)(unaff_A6 + -0x14)
                                          ) < '\0'),uStack_3a._1_3_);
          iStack_3e = unaff_A6 + -0x1c;
          uStack_44 = *(undefined2 *)(unaff_A6 + -0xc);
          uStack_46 = *(undefined2 *)(unaff_A6 + -0x10);
          (*pcVar1)();
          UnlockDefProc();
          piVar2 = (int *)auStack_4a;
        }
      }
      piVar2[-1] = *piVar2;
      __m68k_trap(0xa879);
      __m68k_trap(0xa8d9);
    }
  }
  return;
}


// ==== DrawCellMsg @ 00e10660  size 124  callers: 

/* Send a drawing message for one cell . Uses the caller's frame: the cell rectangle goes into
   f->work. */

void DrawCellMsg(void)

{
  undefined2 extraout_D6w;
  code *pcVar1;
  int in_A3;
  int extraout_A3;
  int extraout_A3_00;
  int unaff_A6;
  int *piVar2;
  bool bVar3;
  undefined1 local_46 [4];
  undefined2 local_42;
  undefined2 local_40;
  int iStack_3a;
  undefined4 local_36;
  int iStack_32;
  int local_2e;
  int iStack_2a;
  undefined2 local_26;
  char cStack_24;
  undefined1 uStack_23;
  undefined2 uStack_22;
  int local_20;
  undefined2 local_16;
  int iStack_c;
  undefined4 uStack_8;
  undefined4 local_4;
  
  bVar3 = (*(byte *)(in_A3 + 0x26) & 8) == 0;
  if (bVar3) {
    local_4 = 0xe1066c;
    GetCellInfo();
    if (!bVar3) {
      __m68k_trap(0xa8d8);
      uStack_8 = local_4;
      __m68k_trap(0xa87a);
      iStack_c = unaff_A6 + -0x1c;
      local_16 = 0x4c;
      __m68k_trap(0xa9e7);
      local_20 = unaff_A6 + -0x1c;
      cStack_24 = (char)((uint)local_20 >> 0x18);
      uStack_23 = (undefined1)((uint)local_20 >> 0x10);
      uStack_22 = (undefined2)local_20;
      __m68k_trap(0xa8aa);
      piVar2 = (int *)&uStack_22;
      if (cStack_24 != '\0') {
        iStack_2a = unaff_A6 + -0x1c;
        local_26 = (undefined2)((uint)iStack_2a >> 0x10);
        cStack_24 = (char)((uint)iStack_2a >> 8);
        uStack_23 = (undefined1)iStack_2a;
        __m68k_trap(0xa87b);
        iStack_32 = *(int *)(*(int *)(extraout_A3 + 8) + 0x1c);
        bVar3 = iStack_32 == 0;
        __m68k_trap(0xa8e4);
        local_36 = 0xe106aa;
        local_2e = iStack_32;
        pcVar1 = (code *)LockDefProc();
        piVar2 = &iStack_32;
        if (!bVar3) {
          local_36 = CONCAT22(local_36._0_2_,extraout_D6w);
          local_36 = CONCAT13(*(byte *)(extraout_A3_00 + 0x25) &
                              -(*(char *)(extraout_A3_00 + 0x56 + (int)*(short *)(unaff_A6 + -0x14))
                               < '\0'),local_36._1_3_);
          iStack_3a = unaff_A6 + -0x1c;
          local_40 = *(undefined2 *)(unaff_A6 + -0xc);
          local_42 = *(undefined2 *)(unaff_A6 + -0x10);
          (*pcVar1)();
          UnlockDefProc();
          piVar2 = (int *)local_46;
        }
      }
      piVar2[-1] = *piVar2;
      __m68k_trap(0xa879);
      __m68k_trap(0xa8d9);
    }
  }
  return;
}


// ==== LockDefProc @ 00e106dc  size 22  callers: DisposeList,DrawCellMsg,Pack0_LNew

/* Lock the definition procedure . The asm passes the handle to HLock in A0, relying on LoadResource
   to leave A0 alone. */

undefined4 LockDefProc(void)

{
  undefined4 uVar1;
  int in_A3;
  
  uVar1 = 0;
  if (*(int *)(in_A3 + 0x40) != 0) {
    __m68k_trap(0xa9a2);
    __m68k_trap(0xa029);
    uVar1 = 0xffffffff;
  }
  return uVar1;
}


// ==== UnlockDefProc @ 00e106f2  size 10  callers: DisposeList,DrawCellMsg,Pack0_LNew

/*  */

undefined4 UnlockDefProc(void)

{
  int in_A3;
  bool in_ZF;
  
  if (!in_ZF) {
    __m68k_trap(0xa02a);
  }
  return *(undefined4 *)(in_A3 + 0x40);
}


// ==== Pack0_LCellSize @ 00e106fc  size 20  callers: 

/*  */

void __toolboxtrap Pack0_LCellSize(Point cSize,ListHandle lHandle)

{
  undefined4 extraout_D7;
  int extraout_A3;
  undefined4 extraout_A4;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 in_stack_0000000c;
  undefined4 in_stack_0000000e;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_8;
  undefined2 uStack_6;
  undefined2 local_4;
  undefined2 uStack_2;
  
  EnterList();
  *(undefined4 *)(extraout_A3 + 0x10) = extraout_D7;
  ComputeVisibleEnd();
  local_4 = (undefined2)((uint)extraout_A4 >> 0x10);
  UpdateScrollBars();
  uStack_8 = (undefined1)((uint)*(undefined4 *)(unaff_A6 + -4) >> 0x18);
  uStack_6 = (undefined2)*(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  **(undefined1 **)(unaff_A6 + 8) = uStack_8;
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22(uStack_6,local_4),CONCAT22((short)extraout_A4,in_stack_00000000),
             CONCAT22(in_stack_00000002,lHandle._0_2_),CONCAT22(lHandle._2_2_,cSize.v),
             CONCAT22(cSize.h,in_stack_0000000c),in_stack_0000000e);
  return;
}


// ==== ComputeVisibleEnd @ 00e10710  size 6  callers: Pack0_LCellSize,Pack0_LSize

/*  */

void ComputeVisibleEnd(void)

{
  ushort uVar1;
  int extraout_A3;
  
  VisibleEnd(0);
  uVar1 = (*(short *)(extraout_A3 + 0x12) +
          (*(short *)(extraout_A3 + 6) - *(short *)(extraout_A3 + 2))) - 1;
  *(ushort *)(extraout_A3 + 0x1a) =
       *(short *)(extraout_A3 + 0x16) + uVar1 / *(ushort *)(extraout_A3 + 0x12);
  *(byte *)(extraout_A3 + 0x26) = *(byte *)(extraout_A3 + 0x26) & 0xfb;
  if ((ushort)(uVar1 % *(ushort *)(extraout_A3 + 0x12) + 1) != *(short *)(extraout_A3 + 0x12)) {
    *(byte *)(extraout_A3 + 0x26) = *(byte *)(extraout_A3 + 0x26) | 4;
  }
  return;
}


// ==== VisibleEnd @ 00e10716  size 48  callers: ComputeVisibleEnd

/* visible.bottom (or .right) from rView and cellSize, and the partial-row (column) flag  */

void VisibleEnd(uint param_1)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  int in_A3;
  
  sVar3 = (short)param_1;
  uVar2 = (*(short *)(in_A3 + 0x10 + (int)sVar3) +
          (*(short *)(in_A3 + 4 + (int)sVar3) - *(short *)(in_A3 + sVar3))) - 1;
  uVar1 = *(ushort *)(in_A3 + 0x10 + (int)sVar3);
  *(ushort *)(in_A3 + 0x18 + (int)sVar3) = *(short *)(in_A3 + 0x14 + (int)sVar3) + uVar2 / uVar1;
  *(byte *)(in_A3 + 0x26) = *(byte *)(in_A3 + 0x26) & ~('\x01' << (param_1 & 7));
  if ((ushort)(uVar2 % uVar1 + 1) != *(short *)(in_A3 + 0x10 + (int)sVar3)) {
    *(byte *)(in_A3 + 0x26) = *(byte *)(in_A3 + 0x26) | '\x01' << (param_1 & 7);
  }
  return;
}


// ==== Pack0_LSize @ 00e10746  size 110  callers: 

/*  */

void __toolboxtrap Pack0_LSize(short listWidth,short listHeight,ListHandle lHandle)

{
  undefined1 *puVar1;
  int iVar2;
  ushort uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 extraout_D7;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int extraout_A3_02;
  undefined4 extraout_A3_03;
  undefined4 extraout_A4;
  undefined4 extraout_A4_00;
  int unaff_A6;
  undefined4 *puVar10;
  bool bVar11;
  undefined4 local_24;
  undefined2 uStack_20;
  uint *local_1e;
  uint local_14;
  undefined1 *local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_4 = 0xe1074a;
  EnterList();
  local_4 = 0xe1074c;
  EraseGrowAreas();
  local_4 = extraout_A3[1];
  local_8 = *extraout_A3;
  uVar3 = (short)extraout_D7 + (short)*extraout_A3;
  extraout_A3[1] =
       CONCAT22(uVar3,(short)((uint)extraout_D7 >> 0x10) + (short)((uint)*extraout_A3 >> 0x10)) <<
       0x10 | (uint)uVar3;
  uStack_c = 0xe10764;
  ComputeVisibleEnd();
  uStack_c = 0xe1076e;
  PlaceScrollBar(0,*(undefined4 *)(extraout_A3_00 + 0x20));
  uStack_c = 0xe10776;
  PlaceScrollBar(2,*(undefined4 *)(extraout_A3_01 + 0x1c));
  *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(extraout_A3_02 + 0x14);
  iVar2 = *(int *)(extraout_A3_02 + 0x18);
  *(int *)(unaff_A6 + -0x18) = iVar2;
  bVar11 = iVar2 == 0;
  uStack_c = 0xe10786;
  ClampVisible();
  puVar10 = &local_8;
  uVar4 = extraout_A4;
  if (bVar11) {
    __m68k_trap(0xa928);
    local_10 = (undefined1 *)0xe10790;
    uStack_c = extraout_A3_03;
    local_14 = ScrollDelta();
    local_10 = (undefined1 *)&uStack_c;
    __m68k_trap(0xa8a8);
    local_1e = &local_14;
    uStack_20 = SUB42(local_1e,0);
    __m68k_trap(0xa8aa);
    local_24 = &uStack_20;
    __m68k_trap(0xa92a);
    ScrollVisible(local_14 & 0xffff0000);
    puVar10 = &local_24;
    uVar4 = extraout_A4_00;
  }
  puVar10[1] = uVar4;
  *puVar10 = 0xe1070c;
  UpdateScrollBars();
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *puVar10 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)puVar10;
  uVar4 = *(undefined4 *)((int)puVar10 + 2);
  uVar5 = *(undefined4 *)((int)puVar10 + 6);
  uVar6 = *(undefined4 *)((int)puVar10 + 10);
  uVar7 = *(undefined4 *)((int)puVar10 + 0xe);
  uVar8 = *(undefined4 *)((int)puVar10 + 0x12);
  uVar9 = *(undefined4 *)((int)puVar10 + 0x16);
  UNRECOVERED_JUMPTABLE = *(code **)((int)puVar10 + 0x1e);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar4,uVar5,uVar6,uVar7,uVar8,uVar9);
  return;
}


// ==== EraseGrowAreas @ 00e107b4  size 16  callers: Pack0_LSize

/* Before LSize: erase and invalidate the scroll bar strips of the old rView, each with the grow box
   corner, but only for a list with a grow box. */

void EraseGrowAreas(void)

{
  short *psVar1;
  short extraout_D4w;
  int extraout_A2;
  int in_A3;
  undefined4 *extraout_A3;
  
  if ((*(byte *)(in_A3 + 0x26) & 2) != 0) {
    EraseBarArea(0);
    ScrollBarRect(2,*extraout_A3,extraout_A3[1]);
    psVar1 = (short *)(extraout_A2 + 6 + (int)-extraout_D4w);
    *psVar1 = *psVar1 + 0x10;
    __m68k_trap(0xa8a3);
    __m68k_trap(0xa928);
  }
  return;
}


// ==== EraseBarArea @ 00e107c4  size 34  callers: EraseGrowAreas

/* Erase and invalidate the scroll-bar area beside the list (from EraseGrowAreas) */

void EraseBarArea(undefined4 param_1)

{
  short *psVar1;
  short extraout_D4w;
  int extraout_A2;
  undefined4 *in_A3;
  
  ScrollBarRect(param_1,*in_A3,in_A3[1]);
  psVar1 = (short *)(extraout_A2 + 6 + (int)-extraout_D4w);
  *psVar1 = *psVar1 + 0x10;
  __m68k_trap(0xa8a3);
  __m68k_trap(0xa928);
  return;
}


// ==== PlaceScrollBar @ 00e107e6  size 72  callers: Pack0_LSize

/* After LSize: move and size a scroll bar to the new rView. Without the bar, its strip is erased if
   the list has a grow box. Either way the strip is validated. */

void PlaceScrollBar(void)

{
  int extraout_D4;
  undefined4 extraout_A2;
  undefined4 *in_A3;
  int extraout_A3;
  undefined4 *puVar1;
  undefined1 local_20 [20];
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_4 = in_A3[1];
  local_8 = *in_A3;
  local_c = 0xe107f2;
  ScrollBarRect();
  puVar1 = &local_8;
  if (extraout_D4 == 0) {
    if ((*(byte *)(extraout_A3 + 0x26) & 2) != 0) {
      puVar1 = &local_c;
      __m68k_trap(0xa8a3);
    }
  }
  else {
    __m68k_trap(0xa958);
    __m68k_trap(0xa959);
    __m68k_trap(0xa95c);
    puVar1 = (undefined4 *)local_20;
    __m68k_trap(0xa957);
  }
  *(undefined4 *)((int)puVar1 + -4) = extraout_A2;
  __m68k_trap(0xa92a);
  return;
}


// ==== Pack0_LDoDraw @ 00e1082e  size 32  callers: 

/*  */

void __toolboxtrap Pack0_LDoDraw(Boolean drawIt,ListHandle lHandle)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  code *UNRECOVERED_JUMPTABLE;
  int extraout_A3;
  undefined4 extraout_A4;
  int unaff_A6;
  undefined1 auStack_8 [4];
  undefined4 local_4;
  
  local_4 = 0xe10832;
  EnterList();
  *(byte *)(extraout_A3 + 0x26) = *(byte *)(extraout_A3 + 0x26) | 8;
  if (*(char *)(unaff_A6 + 0xc) != '\0') {
    *(byte *)(extraout_A3 + 0x26) = *(byte *)(extraout_A3 + 0x26) & 0xf7;
    local_4 = extraout_A4;
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)&local_4;
  }
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)register_SP + -4);
  uVar2 = *(undefined4 *)((int)register_SP + -2);
  uVar3 = *(undefined4 *)((int)register_SP + 2);
  uVar4 = *(undefined4 *)((int)register_SP + 6);
  uVar5 = *(undefined4 *)((int)register_SP + 10);
  uVar6 = *(undefined4 *)((int)register_SP + 0xe);
  uVar7 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 10) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,uVar3,uVar4,uVar5,uVar6,uVar7);
  return;
}


// ==== Pack0_LNew @ 00e1084e  size 324  callers: 

/* Builds its own frame and locks the new list through $6A. */

ListHandle __toolboxtrap
Pack0_LNew(Rect *rView,Rect *dataBounds,Point cSize,short theProc,WindowPtr theWindow,Boolean drawIt
          ,Boolean hasGrow,Boolean scrollHoriz,Boolean scrollVert)

{
  ushort uVar1;
  int iVar2;
  undefined2 extraout_D7w;
  int *in_A0;
  code *pcVar3;
  undefined4 *extraout_A2;
  undefined4 *extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int extraout_A3_02;
  ListHandle extraout_A4;
  ListHandle extraout_A4_00;
  ListHandle extraout_A4_01;
  ListHandle ppLVar4;
  undefined4 *puVar5;
  bool bVar6;
  ListHandle ppLVar7;
  undefined1 auStack_8c [20];
  undefined2 local_78;
  undefined2 local_76;
  undefined2 uStack_74;
  undefined4 uStack_72;
  undefined4 local_6e;
  undefined2 local_6a;
  Boolean local_64;
  undefined2 local_62;
  short local_60;
  short sStack_5e;
  short local_5c;
  ushort local_5a;
  undefined4 uStack_58;
  undefined4 uStack_8;
  
  iVar2 = (uint)(ushort)(dataBounds->right - dataBounds->left) *
          (uint)(ushort)(dataBounds->bottom - dataBounds->top);
  __m68k_trap(0xa322);
  *(WindowPtr *)(*in_A0 + 8) = theWindow;
  uStack_58 = 0xe1088c;
  EnterListFromLNew(CONCAT22((short)((uint)iVar2 >> 0x10),(short)iVar2 << 1) + 0x58);
  extraout_A3[0x12] = *extraout_A2;
  extraout_A3[0x13] = extraout_A2[1];
  *(undefined2 *)(extraout_A3 + 0x15) = extraout_D7w;
  *extraout_A3 = *(undefined4 *)rView;
  extraout_A3[1] = *(undefined4 *)&rView->bottom;
  extraout_A3[3] = 0;
  __m68k_trap(0xa88b);
  if (cSize.v == 0) {
    local_60 = (short)((uint)&local_5c >> 0x10);
    sStack_5e = (short)&local_5c;
    cSize.v = local_5a + sStack_5e + local_60;
  }
  local_5a = cSize.h;
  if (cSize.h == 0) {
    local_5a = rView->right - rView->left;
    uVar1 = dataBounds->right - dataBounds->left;
    if (uVar1 != 0) {
      local_5a = local_5a / uVar1;
    }
  }
  extraout_A3[5] = *(undefined4 *)dataBounds;
  local_62 = 0x14;
  __m68k_trap(0xa9e7);
  *(undefined1 *)((int)extraout_A3 + 0x25) = 1;
  local_64 = drawIt;
  local_6a = 0x2c;
  __m68k_trap(0xa9e7);
  if (hasGrow != 0) {
    *(byte *)((int)extraout_A3 + 0x26) = *(byte *)((int)extraout_A3 + 0x26) | 2;
  }
  local_5c = cSize.v;
  if (scrollHoriz != 0) {
    uStack_72 = 0xe10924;
    NewScrollBar(0);
    *(undefined4 *)(extraout_A3_00 + 0x20) = local_6e;
    *(byte *)(extraout_A3_00 + 0x27) = *(byte *)(extraout_A3_00 + 0x27) | 1;
  }
  if (scrollVert != 0) {
    uStack_72 = 0xe1093c;
    NewScrollBar(2);
    *(undefined4 *)(extraout_A3_01 + 0x1c) = local_6e;
    *(byte *)(extraout_A3_01 + 0x27) = *(byte *)(extraout_A3_01 + 0x27) | 2;
  }
  uStack_72 = 0xe1094c;
  iVar2 = UpdateScrollBars();
  puVar5 = &local_6e;
  *(uint *)(extraout_A3_02 + 0x38) = ~*(uint *)(extraout_A3_02 + 0x38);
  __m68k_trap(0xa322);
  ppLVar4 = extraout_A4;
  ppLVar7 = (ListHandle)0x0;
  if (iVar2 != 0) {
    *(int *)(extraout_A3_02 + 0x50) = iVar2;
    uStack_74 = 0x4546;
    __m68k_trap(0xa9a0);
    *(int *)(extraout_A3_02 + 0x40) = CONCAT22(theProc,0x4c44);
    bVar6 = CONCAT22(theProc,0x4c44) == 0;
    local_78 = 0xe1;
    local_76 = 0x974;
    pcVar3 = (code *)LockDefProc(iVar2);
    puVar5 = (undefined4 *)&uStack_74;
    ppLVar4 = extraout_A4_00;
    if (!bVar6) {
      local_76 = 0;
      (*pcVar3)();
      UnlockDefProc();
      puVar5 = (undefined4 *)(auStack_8c + 4);
      ppLVar4 = extraout_A4_01;
    }
    ppLVar7 = ppLVar4;
  }
  *(undefined4 *)((int)puVar5 + -4) = uStack_8;
  __m68k_trap(0xa873);
  *(undefined1 *)ppLVar4 = *(undefined1 *)((int)puVar5 + -4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)((int)puVar5 + 0x1a))
            (*(undefined4 *)((int)puVar5 + -2),*(undefined4 *)((int)puVar5 + 2),
             *(undefined4 *)((int)puVar5 + 6),*(undefined4 *)((int)puVar5 + 10),
             *(undefined4 *)((int)puVar5 + 0xe),*(undefined4 *)((int)puVar5 + 0x12));
  return ppLVar7;
}


// ==== NewScrollBar @ 00e10992  size 54  callers: Pack0_LNew

/* A new scroll bar for LNew : procID scrollBarProc, value, min and max 0, refCon 0, visible if
   drawIt. The empty title is the word at -$10(A6), cleared. */

void NewScrollBar(void)

{
  int unaff_A6;
  
  ScrollBarRect(**(undefined4 **)(unaff_A6 + 0x1e),(*(undefined4 **)(unaff_A6 + 0x1e))[1]);
  *(undefined2 *)(unaff_A6 + -0x10) = 0;
  __m68k_trap(0xa954);
  return;
}


// ==== ScrollBarRect @ 00e109c8  size 30  callers: EraseBarArea,NewScrollBar,PlaceScrollBar

/* The scroll bar rectangle below (horiz) or to the right of rView : 16 pixels deep, overlapping the
   list's frame by one pixel. */

void ScrollBarRect(short param_1)

{
  short sVar1;
  int in_A2;
  
  sVar1 = *(short *)(in_A2 + 4 + (int)param_1);
  *(short *)(in_A2 + param_1) = sVar1 + 1;
  *(short *)(in_A2 + 4 + (int)param_1) = sVar1 + 0xf;
  __m68k_trap(0xa8a9);
  return;
}


// ==== Pack0_LDispose @ 00e109e6  size 14  callers: 

/*  */

void __toolboxtrap Pack0_LDispose(ListHandle lHandle)

{
  undefined4 uVar1;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 in_stack_00000008;
  undefined4 in_stack_0000000a;
  undefined4 in_stack_0000000e;
  undefined4 in_stack_00000012;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  DisposeList();
  *(undefined4 *)(unaff_A6 + 8) = 0;
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 8) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,in_stack_00000008),in_stack_0000000a,in_stack_0000000e,
             in_stack_00000012);
  return;
}


// ==== DisposeList @ 00e109f4  size 58  callers: Pack0_LDispose

/*  */

undefined4 DisposeList(void)

{
  code *pcVar1;
  int extraout_A3;
  int extraout_A3_00;
  int iVar2;
  undefined4 extraout_A4;
  undefined4 extraout_A4_00;
  undefined4 uVar3;
  int *piVar4;
  undefined1 in_ZF;
  undefined1 local_14 [4];
  undefined2 local_10;
  undefined4 local_e;
  undefined4 local_a;
  undefined2 local_6;
  undefined2 uStack_4;
  undefined2 local_2;
  
  uStack_4 = 0xe1;
  local_2 = 0x9f8;
  pcVar1 = (code *)LockDefProc();
  iVar2 = extraout_A3;
  uVar3 = extraout_A4;
  if (!(bool)in_ZF) {
    local_2 = 3;
    local_6 = 0;
    uStack_4 = 0;
    local_a = 0;
    local_e = 0;
    local_10 = 0;
    (*pcVar1)();
    UnlockDefProc();
    register_SP = (BADSPACEBASE *)local_14;
    iVar2 = extraout_A3_00;
    uVar3 = extraout_A4_00;
  }
  __m68k_trap(0xa023);
  if (*(int *)(iVar2 + 0x20) != 0) {
    piVar4 = (int *)((int)register_SP + -4);
    register_SP = (BADSPACEBASE *)((int)register_SP + -4);
    *piVar4 = *(int *)(iVar2 + 0x20);
    __m68k_trap(0xa955);
  }
  if (*(int *)(iVar2 + 0x1c) != 0) {
    *(int *)((int)register_SP + -4) = *(int *)(iVar2 + 0x1c);
    __m68k_trap(0xa955);
  }
  __m68k_trap(0xa023);
  return uVar3;
}


// ==== Pack0_LAddRow @ 00e10a2e  size 8  callers: 

/*  */

short __toolboxtrap Pack0_LAddRow(short count,short rowNum,ListHandle lHandle)

{
  short *psVar1;
  undefined1 *puVar2;
  ushort uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  short extraout_D3w;
  undefined4 uVar7;
  undefined4 extraout_D4;
  undefined4 extraout_D4_00;
  undefined4 uVar8;
  short extraout_D5w;
  short extraout_D5w_00;
  short extraout_D5w_01;
  undefined4 uVar9;
  short extraout_D6w;
  short extraout_D7u;
  short extraout_D7u_00;
  short extraout_D7u_01;
  short sVar10;
  short sVar12;
  uint extraout_D7;
  uint extraout_D7_00;
  uint uVar11;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int extraout_A3_02;
  int extraout_A3_03;
  int iVar13;
  int unaff_A6;
  bool bVar14;
  short in_stack_0000000c;
  undefined1 auStack_30 [8];
  undefined2 uStack_28;
  undefined4 uStack_1a;
  undefined4 uStack_16;
  undefined4 uStack_12;
  undefined2 uStack_e;
  undefined4 uStack_8;
  undefined4 *puStack_4;
  
  puStack_4 = (undefined4 *)0xe10a32;
  EnterList();
  if ((extraout_D7u < *(short *)(extraout_A3 + 0x48)) ||
     (sVar12 = extraout_D7u, *(short *)(extraout_A3 + 0x4c) < extraout_D7u)) {
    sVar12 = *(short *)(extraout_A3 + 0x4c);
  }
  *(short *)(unaff_A6 + 0x10) = sVar12;
  puStack_4 = (undefined4 *)0xe10a6c;
  ResizeList((uint)(ushort)(*(short *)(extraout_A3 + 0x4e) - *(short *)(extraout_A3 + 0x4a)) *
             (uint)*(ushort *)(unaff_A6 + 0xe));
  psVar1 = (short *)(extraout_A3_00 + 0x4e + (int)extraout_D5w);
  *psVar1 = *(short *)(unaff_A6 + 0xe) + *psVar1;
  uVar4 = extraout_D4;
  iVar13 = extraout_A3_00;
  for (uVar11 = extraout_D7; (short)uVar11 < (short)uVar4;
      uVar11 = (uint)(ushort)((short)uVar11 + 1)) {
    puStack_4 = (undefined4 *)0xe10a80;
    CellIndex();
    *(short *)(extraout_A3_01 + 0x54) =
         *(short *)(unaff_A6 + 0xe) * 2 + *(short *)(extraout_A3_01 + 0x54);
    __m68k_trap(0xa02e);
    sVar12 = *(short *)(unaff_A6 + 0xe) << 1;
    uVar3 = *(ushort *)(extraout_D3w + extraout_A3_01 + 0x56 + (int)sVar12);
    while (sVar12 = sVar12 + -2, -1 < sVar12) {
      *(ushort *)(extraout_D3w + extraout_A3_01 + 0x56 + (int)sVar12) = uVar3 & 0x7fff;
    }
    uVar11 = extraout_D7_00;
    if (extraout_D6w == 0) {
      uVar11 = extraout_D7_00 >> 0x10;
    }
    uVar4 = extraout_D4_00;
    iVar13 = extraout_A3_01;
  }
  if ((*(byte *)(iVar13 + 0x26) & 8) == 0) {
    *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(iVar13 + 0x14);
    iVar13 = *(int *)(iVar13 + 0x18);
    *(int *)(unaff_A6 + -0x18) = iVar13;
    bVar14 = iVar13 == 0;
    puStack_4 = (undefined4 *)0xe10be2;
    ClampVisible();
    puStack_4 = extraout_A2;
    iVar13 = extraout_A3_02;
    sVar12 = extraout_D5w_00;
    sVar10 = extraout_D7u_00;
    if (bVar14) {
      puStack_4 = (undefined4 *)0xe10bea;
      ScrollVisible(0xff);
      puStack_4 = extraout_A2_00;
      iVar13 = extraout_A3_03;
      sVar12 = extraout_D5w_01;
      sVar10 = extraout_D7u_01;
    }
    *puStack_4 = *(undefined4 *)(iVar13 + 0x14);
    if (*(short *)((int)puStack_4 + sVar12 + 2) < sVar10) {
      *(short *)((int)puStack_4 + sVar12 + 2) = sVar10;
    }
    uStack_8 = *puStack_4;
    uStack_e = 0x4c;
    __m68k_trap(0xa9e7);
    puStack_4[1] = *(undefined4 *)(iVar13 + 4);
    __m68k_trap(0xa8d8);
    uStack_16 = uStack_12;
    uStack_1a = uStack_12;
    __m68k_trap(0xa8df);
    __m68k_trap(0xa8d4);
    uStack_28 = 100;
    __m68k_trap(0xa9e7);
    __m68k_trap(0xa8d9);
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)(auStack_30 + 4);
  }
  puVar2 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar2 = *(undefined1 *)((int)register_SP + -4);
  uVar4 = *(undefined4 *)((int)register_SP + -2);
  uVar5 = *(undefined4 *)((int)register_SP + 2);
  uVar6 = *(undefined4 *)((int)register_SP + 6);
  uVar7 = *(undefined4 *)((int)register_SP + 10);
  uVar8 = *(undefined4 *)((int)register_SP + 0xe);
  uVar9 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar4,uVar5,uVar6,uVar7,uVar8,uVar9);
  return in_stack_0000000c;
}


// ==== Pack0_LAddColumn @ 00e10a36  size 6  callers: 

/*  */

short __toolboxtrap Pack0_LAddColumn(short count,short colNum,ListHandle lHandle)

{
  short *psVar1;
  undefined1 *puVar2;
  ushort uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  short extraout_D3w;
  undefined4 uVar7;
  undefined4 extraout_D4;
  undefined4 extraout_D4_00;
  undefined4 uVar8;
  short extraout_D5w;
  short extraout_D5w_00;
  short extraout_D5w_01;
  undefined4 uVar9;
  short extraout_D6w;
  short extraout_D7u;
  short extraout_D7u_00;
  short extraout_D7u_01;
  short sVar10;
  short sVar12;
  uint extraout_D7;
  uint extraout_D7_00;
  uint uVar11;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int extraout_A3_02;
  int extraout_A3_03;
  int iVar13;
  int unaff_A6;
  bool bVar14;
  short in_stack_0000000c;
  undefined1 auStack_30 [8];
  undefined2 uStack_28;
  undefined4 uStack_1a;
  undefined4 uStack_16;
  undefined4 uStack_12;
  undefined2 uStack_e;
  undefined4 uStack_8;
  undefined4 *puStack_4;
  
  puStack_4 = (undefined4 *)0xe10a3a;
  EnterList();
  if ((extraout_D7u < *(short *)(extraout_A3 + 0x4a)) ||
     (sVar12 = extraout_D7u, *(short *)(extraout_A3 + 0x4e) < extraout_D7u)) {
    sVar12 = *(short *)(extraout_A3 + 0x4e);
  }
  *(short *)(unaff_A6 + 0x10) = sVar12;
  puStack_4 = (undefined4 *)0xe10a6c;
  ResizeList((uint)(ushort)(*(short *)(extraout_A3 + 0x4c) - *(short *)(extraout_A3 + 0x48)) *
             (uint)*(ushort *)(unaff_A6 + 0xe));
  psVar1 = (short *)(extraout_A3_00 + 0x4e + (int)extraout_D5w);
  *psVar1 = *(short *)(unaff_A6 + 0xe) + *psVar1;
  uVar4 = extraout_D4;
  iVar13 = extraout_A3_00;
  for (uVar11 = extraout_D7; (short)uVar11 < (short)uVar4;
      uVar11 = (uint)(ushort)((short)uVar11 + 1)) {
    puStack_4 = (undefined4 *)0xe10a80;
    CellIndex();
    *(short *)(extraout_A3_01 + 0x54) =
         *(short *)(unaff_A6 + 0xe) * 2 + *(short *)(extraout_A3_01 + 0x54);
    __m68k_trap(0xa02e);
    sVar12 = *(short *)(unaff_A6 + 0xe) << 1;
    uVar3 = *(ushort *)(extraout_D3w + extraout_A3_01 + 0x56 + (int)sVar12);
    while (sVar12 = sVar12 + -2, -1 < sVar12) {
      *(ushort *)(extraout_D3w + extraout_A3_01 + 0x56 + (int)sVar12) = uVar3 & 0x7fff;
    }
    uVar11 = extraout_D7_00;
    if (extraout_D6w == 0) {
      uVar11 = extraout_D7_00 >> 0x10;
    }
    uVar4 = extraout_D4_00;
    iVar13 = extraout_A3_01;
  }
  if ((*(byte *)(iVar13 + 0x26) & 8) == 0) {
    *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(iVar13 + 0x14);
    iVar13 = *(int *)(iVar13 + 0x18);
    *(int *)(unaff_A6 + -0x18) = iVar13;
    bVar14 = iVar13 == 0;
    puStack_4 = (undefined4 *)0xe10be2;
    ClampVisible();
    puStack_4 = extraout_A2;
    iVar13 = extraout_A3_02;
    sVar12 = extraout_D5w_00;
    sVar10 = extraout_D7u_00;
    if (bVar14) {
      puStack_4 = (undefined4 *)0xe10bea;
      ScrollVisible(0xff);
      puStack_4 = extraout_A2_00;
      iVar13 = extraout_A3_03;
      sVar12 = extraout_D5w_01;
      sVar10 = extraout_D7u_01;
    }
    *puStack_4 = *(undefined4 *)(iVar13 + 0x14);
    if (*(short *)((int)puStack_4 + sVar12 + 2) < sVar10) {
      *(short *)((int)puStack_4 + sVar12 + 2) = sVar10;
    }
    uStack_8 = *puStack_4;
    uStack_e = 0x4c;
    __m68k_trap(0xa9e7);
    puStack_4[1] = *(undefined4 *)(iVar13 + 4);
    __m68k_trap(0xa8d8);
    uStack_16 = uStack_12;
    uStack_1a = uStack_12;
    __m68k_trap(0xa8df);
    __m68k_trap(0xa8d4);
    uStack_28 = 100;
    __m68k_trap(0xa9e7);
    __m68k_trap(0xa8d9);
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)(auStack_30 + 4);
  }
  puVar2 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar2 = *(undefined1 *)((int)register_SP + -4);
  uVar4 = *(undefined4 *)((int)register_SP + -2);
  uVar5 = *(undefined4 *)((int)register_SP + 2);
  uVar6 = *(undefined4 *)((int)register_SP + 6);
  uVar7 = *(undefined4 *)((int)register_SP + 10);
  uVar8 = *(undefined4 *)((int)register_SP + 0xe);
  uVar9 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar4,uVar5,uVar6,uVar7,uVar8,uVar9);
  return in_stack_0000000c;
}


// ==== AddCells @ 00e10a3c  size 146  callers: 

/* LAddRow and LAddColumn  */

void AddCells(short param_1)

{
  short *psVar1;
  undefined1 *puVar2;
  ushort uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  short extraout_D3w;
  undefined4 uVar7;
  undefined4 extraout_D4;
  undefined4 extraout_D4_00;
  undefined4 uVar8;
  short extraout_D5w;
  short extraout_D5w_00;
  short extraout_D5w_01;
  short sVar9;
  undefined4 uVar10;
  short extraout_D6w;
  short extraout_D7u;
  short extraout_D7u_00;
  undefined4 in_D7;
  short sVar12;
  uint extraout_D7;
  uint extraout_D7_00;
  uint uVar11;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  int in_A3;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int extraout_A3_02;
  int iVar13;
  int unaff_A6;
  bool bVar14;
  undefined1 auStack_30 [8];
  undefined2 uStack_28;
  undefined4 uStack_1a;
  undefined4 uStack_16;
  undefined4 uStack_12;
  undefined2 uStack_e;
  undefined4 uStack_8;
  undefined4 *puStack_4;
  
  sVar12 = (short)((uint)in_D7 >> 0x10);
  sVar9 = *(short *)(in_A3 + 0x4e + (int)-param_1);
  if ((sVar12 < *(short *)(in_A3 + 0x4a + (int)-param_1)) || (sVar9 < sVar12)) {
    sVar12 = sVar9;
  }
  *(short *)(unaff_A6 + 0x10) = sVar12;
  puStack_4 = (undefined4 *)0xe10a6c;
  ResizeList((uint)(ushort)(*(short *)(in_A3 + 0x4c + (int)param_1) -
                           *(short *)(in_A3 + 0x48 + (int)param_1)) *
             (uint)*(ushort *)(unaff_A6 + 0xe));
  psVar1 = (short *)(extraout_A3 + 0x4e + (int)extraout_D5w);
  *psVar1 = *(short *)(unaff_A6 + 0xe) + *psVar1;
  uVar4 = extraout_D4;
  iVar13 = extraout_A3;
  for (uVar11 = extraout_D7; (short)uVar11 < (short)uVar4;
      uVar11 = (uint)(ushort)((short)uVar11 + 1)) {
    puStack_4 = (undefined4 *)0xe10a80;
    CellIndex();
    *(short *)(extraout_A3_00 + 0x54) =
         *(short *)(unaff_A6 + 0xe) * 2 + *(short *)(extraout_A3_00 + 0x54);
    __m68k_trap(0xa02e);
    sVar9 = *(short *)(unaff_A6 + 0xe) << 1;
    uVar3 = *(ushort *)(extraout_D3w + extraout_A3_00 + 0x56 + (int)sVar9);
    while (sVar9 = sVar9 + -2, -1 < sVar9) {
      *(ushort *)(extraout_D3w + extraout_A3_00 + 0x56 + (int)sVar9) = uVar3 & 0x7fff;
    }
    uVar11 = extraout_D7_00;
    if (extraout_D6w == 0) {
      uVar11 = extraout_D7_00 >> 0x10;
    }
    uVar4 = extraout_D4_00;
    iVar13 = extraout_A3_00;
  }
  if ((*(byte *)(iVar13 + 0x26) & 8) == 0) {
    *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(iVar13 + 0x14);
    iVar13 = *(int *)(iVar13 + 0x18);
    *(int *)(unaff_A6 + -0x18) = iVar13;
    bVar14 = iVar13 == 0;
    puStack_4 = (undefined4 *)0xe10be2;
    ClampVisible();
    puStack_4 = extraout_A2;
    iVar13 = extraout_A3_01;
    sVar9 = extraout_D5w_00;
    sVar12 = extraout_D7u;
    if (bVar14) {
      puStack_4 = (undefined4 *)0xe10bea;
      ScrollVisible(0xff);
      puStack_4 = extraout_A2_00;
      iVar13 = extraout_A3_02;
      sVar9 = extraout_D5w_01;
      sVar12 = extraout_D7u_00;
    }
    *puStack_4 = *(undefined4 *)(iVar13 + 0x14);
    if (*(short *)((int)puStack_4 + sVar9 + 2) < sVar12) {
      *(short *)((int)puStack_4 + sVar9 + 2) = sVar12;
    }
    uStack_8 = *puStack_4;
    uStack_e = 0x4c;
    __m68k_trap(0xa9e7);
    puStack_4[1] = *(undefined4 *)(iVar13 + 4);
    __m68k_trap(0xa8d8);
    uStack_16 = uStack_12;
    uStack_1a = uStack_12;
    __m68k_trap(0xa8df);
    __m68k_trap(0xa8d4);
    uStack_28 = 100;
    __m68k_trap(0xa9e7);
    __m68k_trap(0xa8d9);
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)(auStack_30 + 4);
  }
  puVar2 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar2 = *(undefined1 *)((int)register_SP + -4);
  uVar4 = *(undefined4 *)((int)register_SP + -2);
  uVar5 = *(undefined4 *)((int)register_SP + 2);
  uVar6 = *(undefined4 *)((int)register_SP + 6);
  uVar7 = *(undefined4 *)((int)register_SP + 10);
  uVar8 = *(undefined4 *)((int)register_SP + 0xe);
  uVar10 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar4,uVar5,uVar6,uVar7,uVar8,uVar10);
  return;
}


// ==== ResizeList @ 00e10ace  size 20  callers: AddCells,DeleteCells

/* Grow or shrink the list record by `cells` cellArray entries . Unlocked for SetHandleSize, locked
   again; A3 is reloaded. */

int ResizeList(short param_1,short param_2)

{
  __m68k_trap(0xa02a);
  __m68k_trap(0xa025);
  __m68k_trap(0xa024);
  __m68k_trap(0xa029);
  return (int)(short)(param_2 * 2 + param_1);
}


// ==== HomeVisible @ 00e10ae2  size 26  callers: DeleteCells

/* Move visible back to dataBounds' top-left  */

void HomeVisible(void)

{
  __m68k_trap(0xa8a8);
  return;
}


// ==== Pack0_LDelRow @ 00e10afc  size 8  callers: 

/*  */

void __toolboxtrap Pack0_LDelRow(short count,short rowNum,ListHandle lHandle)

{
  short *psVar1;
  short sVar2;
  undefined2 extraout_D0u;
  undefined4 uVar3;
  undefined4 uVar4;
  short extraout_D3w;
  undefined4 uVar5;
  uint uVar6;
  uint extraout_D4;
  undefined4 uVar7;
  undefined4 extraout_D5;
  short extraout_D5w;
  short extraout_D5w_00;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 extraout_D6;
  ushort uVar10;
  short extraout_D7u;
  short extraout_D7u_00;
  short sVar11;
  undefined4 extraout_D7;
  short sVar13;
  short sVar14;
  uint uVar12;
  uint extraout_D7_00;
  code *UNRECOVERED_JUMPTABLE;
  short extraout_A2w;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  undefined4 *puVar15;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int iVar16;
  int extraout_A3_02;
  int extraout_A3_03;
  int extraout_A3_04;
  undefined4 extraout_A4;
  undefined4 extraout_A4_00;
  undefined4 extraout_A4_01;
  undefined4 extraout_A4_02;
  int unaff_A6;
  undefined1 *puVar17;
  undefined1 *puVar19;
  undefined1 *puVar18;
  bool bVar20;
  undefined4 uStack_4;
  
  uStack_4 = 0xe10b00;
  EnterList();
  uVar9 = 2;
  uVar3 = 0xfffe;
  sVar13 = (short)extraout_D7;
  uVar4 = CONCAT22(extraout_D0u,sVar13);
  if (sVar13 < 0) goto LeaveList;
  if (sVar13 == 0) {
LAB_00e10b30:
    uStack_4 = 0xe10b34;
    DeleteAllCells();
    uStack_4 = 0xe10b36;
    HomeVisible();
    iVar16 = extraout_A3_00;
  }
  else {
    sVar11 = *(short *)(extraout_A3 + 0x4c);
    sVar2 = *(short *)(extraout_A3 + 0x48);
    sVar14 = (short)((uint)extraout_D7 >> 0x10);
    if ((sVar2 == sVar14) && ((short)(sVar11 - sVar2) <= sVar13)) goto LAB_00e10b30;
    if ((sVar14 < sVar2) || (sVar11 <= sVar14)) goto LeaveList;
    if (sVar11 < (short)(sVar13 + sVar14)) {
      *(short *)(unaff_A6 + 0xe) = sVar11 - sVar14;
    }
    uStack_4._2_2_ = CONCAT11(*(undefined1 *)(extraout_A3 + 0x26),(undefined1)uStack_4);
    *(byte *)(extraout_A3 + 0x26) = *(byte *)(extraout_A3 + 0x26) | 8;
    uVar12 = CONCAT22(sVar14,*(undefined2 *)(extraout_A3 + 0x4e));
    uVar6 = (uint)*(ushort *)(extraout_A3 + 0x4a);
    iVar16 = extraout_A3;
    uVar5 = extraout_A4;
    puVar17 = (undefined1 *)((int)&uStack_4 + 2);
    while( true ) {
      sVar13 = (short)uVar12 + -1;
      uVar10 = (ushort)(uVar12 >> 0x10);
      uVar12 = CONCAT22(uVar10,sVar13);
      if (sVar13 < (short)uVar6) break;
      if ((short)uVar9 == 0) {
        uVar12 = uVar12 << 0x10 | (uint)uVar10;
      }
      do {
        *(uint *)(puVar17 + -4) = uVar12;
        *(undefined4 *)(puVar17 + -8) = uVar5;
        *(undefined2 *)(puVar17 + -10) = 0x1c;
        __m68k_trap(0xa9e7);
        *(undefined4 *)(puVar17 + -0xe) = 0xe10b84;
        CellIndex(uVar4);
        puVar18 = puVar17 + -10;
        puVar19 = puVar17 + -10;
        sVar13 = *(short *)(extraout_A3_01 + 0x54);
        *(short *)(extraout_A3_01 + 0x54) = *(short *)(extraout_A3_01 + 0x54) + -2;
        __m68k_trap(0xa02e);
        uVar4 = CONCAT22((short)(sVar13 - extraout_D3w) >> 0xf,extraout_A2w + -1);
        uVar12 = extraout_D7_00;
        uVar5 = extraout_A4_00;
        puVar17 = puVar17 + -10;
      } while ((short)(extraout_A2w + -1) != 0);
      uVar6 = extraout_D4;
      uVar3 = extraout_D5;
      uVar9 = extraout_D6;
      iVar16 = extraout_A3_01;
      puVar17 = puVar18;
      if ((short)extraout_D6 == 0) {
        uVar12 = extraout_D7_00 << 0x10 | extraout_D7_00 >> 0x10;
        puVar17 = puVar19;
      }
    }
    *(undefined1 *)(iVar16 + 0x26) = *puVar17;
    sVar13 = *(short *)(unaff_A6 + 0xe);
    psVar1 = (short *)(iVar16 + 0x4e + (int)(short)uVar3);
    *psVar1 = *psVar1 - sVar13;
    sVar11 = *(short *)(iVar16 + 0x4c + (int)(short)uVar9);
    *(code **)(puVar17 + -2) = RedrawFrom;
    ResizeList((int)(short)((short)uVar6 - sVar11) * (int)sVar13);
    register_SP = (BADSPACEBASE *)(puVar17 + 2);
    iVar16 = extraout_A3_02;
  }
  if ((*(byte *)(iVar16 + 0x26) & 8) == 0) {
    *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(iVar16 + 0x14);
    iVar16 = *(int *)(iVar16 + 0x18);
    *(int *)(unaff_A6 + -0x18) = iVar16;
    bVar20 = iVar16 == 0;
    *(undefined4 *)((int)register_SP + -4) = 0xe10be2;
    ClampVisible();
    puVar15 = extraout_A2;
    iVar16 = extraout_A3_03;
    uVar3 = extraout_A4_01;
    sVar13 = extraout_D5w;
    sVar11 = extraout_D7u;
    if (bVar20) {
      *(undefined4 *)((int)register_SP + -4) = 0xe10bea;
      ScrollVisible(0xff);
      puVar15 = extraout_A2_00;
      iVar16 = extraout_A3_04;
      uVar3 = extraout_A4_02;
      sVar13 = extraout_D5w_00;
      sVar11 = extraout_D7u_00;
    }
    *puVar15 = *(undefined4 *)(iVar16 + 0x14);
    if (*(short *)((int)puVar15 + sVar13 + 2) < sVar11) {
      *(short *)((int)puVar15 + sVar13 + 2) = sVar11;
    }
    *(undefined4 **)((int)register_SP + -4) = puVar15;
    *(undefined4 *)((int)register_SP + -8) = *puVar15;
    *(undefined4 *)((int)register_SP + -0xc) = uVar3;
    *(undefined2 *)((int)register_SP + -0xe) = 0x4c;
    __m68k_trap(0xa9e7);
    puVar15[1] = *(undefined4 *)(iVar16 + 4);
    __m68k_trap(0xa8d8);
    *(undefined4 *)((int)register_SP + -0x16) = *(undefined4 *)((int)register_SP + -0x12);
    *(undefined4 *)((int)register_SP + -0x1a) = *(undefined4 *)((int)register_SP + -0x16);
    *(undefined4 **)((int)register_SP + -0x1e) = puVar15;
    __m68k_trap(0xa8df);
    *(undefined4 *)((int)register_SP + -0x22) = *(undefined4 *)((int)register_SP + -0x1e);
    __m68k_trap(0xa8d4);
    *(undefined4 *)((int)register_SP + -0x26) = uVar3;
    *(undefined2 *)((int)register_SP + -0x28) = 100;
    __m68k_trap(0xa9e7);
    __m68k_trap(0xa8d9);
    *(undefined4 *)((int)register_SP + -0x2c) = uVar3;
    *(undefined4 *)((int)register_SP + -0x30) = 0xe10c2c;
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)((int)register_SP + -0x2c);
  }
LeaveList:
  puVar17 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar17 = *(undefined1 *)((int)register_SP + -4);
  uVar3 = *(undefined4 *)((int)register_SP + -2);
  uVar9 = *(undefined4 *)((int)register_SP + 2);
  uVar4 = *(undefined4 *)((int)register_SP + 6);
  uVar5 = *(undefined4 *)((int)register_SP + 10);
  uVar7 = *(undefined4 *)((int)register_SP + 0xe);
  uVar8 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar3,uVar9,uVar4,uVar5,uVar7,uVar8);
  return;
}


// ==== Pack0_LDelColumn @ 00e10b04  size 6  callers: 

/*  */

void __toolboxtrap Pack0_LDelColumn(short count,short colNum,ListHandle lHandle)

{
  short *psVar1;
  short sVar2;
  undefined2 extraout_D0u;
  undefined4 uVar3;
  undefined4 uVar4;
  short extraout_D3w;
  undefined4 uVar5;
  uint uVar6;
  uint extraout_D4;
  undefined4 uVar7;
  undefined4 extraout_D5;
  short extraout_D5w;
  short extraout_D5w_00;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 extraout_D6;
  ushort uVar10;
  short extraout_D7u;
  short extraout_D7u_00;
  short sVar11;
  undefined4 extraout_D7;
  short sVar13;
  short sVar14;
  uint uVar12;
  uint extraout_D7_00;
  code *UNRECOVERED_JUMPTABLE;
  short extraout_A2w;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  undefined4 *puVar15;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int iVar16;
  int extraout_A3_02;
  int extraout_A3_03;
  int extraout_A3_04;
  undefined4 extraout_A4;
  undefined4 extraout_A4_00;
  undefined4 extraout_A4_01;
  undefined4 extraout_A4_02;
  int unaff_A6;
  undefined1 *puVar17;
  undefined1 *puVar19;
  undefined1 *puVar18;
  bool bVar20;
  undefined4 uStack_4;
  
  uStack_4 = 0xe10b08;
  EnterList();
  uVar9 = 0;
  uVar3 = 0;
  sVar13 = (short)extraout_D7;
  uVar4 = CONCAT22(extraout_D0u,sVar13);
  if (sVar13 < 0) goto LeaveList;
  if (sVar13 == 0) {
LAB_00e10b30:
    uStack_4 = 0xe10b34;
    DeleteAllCells();
    uStack_4 = 0xe10b36;
    HomeVisible();
    iVar16 = extraout_A3_00;
  }
  else {
    sVar11 = *(short *)(extraout_A3 + 0x4e);
    sVar2 = *(short *)(extraout_A3 + 0x4a);
    sVar14 = (short)((uint)extraout_D7 >> 0x10);
    if ((sVar2 == sVar14) && ((short)(sVar11 - sVar2) <= sVar13)) goto LAB_00e10b30;
    if ((sVar14 < sVar2) || (sVar11 <= sVar14)) goto LeaveList;
    if (sVar11 < (short)(sVar13 + sVar14)) {
      *(short *)(unaff_A6 + 0xe) = sVar11 - sVar14;
    }
    uStack_4._2_2_ = CONCAT11(*(undefined1 *)(extraout_A3 + 0x26),(undefined1)uStack_4);
    *(byte *)(extraout_A3 + 0x26) = *(byte *)(extraout_A3 + 0x26) | 8;
    uVar12 = CONCAT22(sVar14,*(undefined2 *)(extraout_A3 + 0x4c));
    uVar6 = (uint)*(ushort *)(extraout_A3 + 0x48);
    iVar16 = extraout_A3;
    uVar5 = extraout_A4;
    puVar17 = (undefined1 *)((int)&uStack_4 + 2);
    while( true ) {
      sVar13 = (short)uVar12 + -1;
      uVar10 = (ushort)(uVar12 >> 0x10);
      uVar12 = CONCAT22(uVar10,sVar13);
      if (sVar13 < (short)uVar6) break;
      if ((short)uVar9 == 0) {
        uVar12 = uVar12 << 0x10 | (uint)uVar10;
      }
      do {
        *(uint *)(puVar17 + -4) = uVar12;
        *(undefined4 *)(puVar17 + -8) = uVar5;
        *(undefined2 *)(puVar17 + -10) = 0x1c;
        __m68k_trap(0xa9e7);
        *(undefined4 *)(puVar17 + -0xe) = 0xe10b84;
        CellIndex(uVar4);
        puVar18 = puVar17 + -10;
        puVar19 = puVar17 + -10;
        sVar13 = *(short *)(extraout_A3_01 + 0x54);
        *(short *)(extraout_A3_01 + 0x54) = *(short *)(extraout_A3_01 + 0x54) + -2;
        __m68k_trap(0xa02e);
        uVar4 = CONCAT22((short)(sVar13 - extraout_D3w) >> 0xf,extraout_A2w + -1);
        uVar12 = extraout_D7_00;
        uVar5 = extraout_A4_00;
        puVar17 = puVar17 + -10;
      } while ((short)(extraout_A2w + -1) != 0);
      uVar6 = extraout_D4;
      uVar3 = extraout_D5;
      uVar9 = extraout_D6;
      iVar16 = extraout_A3_01;
      puVar17 = puVar18;
      if ((short)extraout_D6 == 0) {
        uVar12 = extraout_D7_00 << 0x10 | extraout_D7_00 >> 0x10;
        puVar17 = puVar19;
      }
    }
    *(undefined1 *)(iVar16 + 0x26) = *puVar17;
    sVar13 = *(short *)(unaff_A6 + 0xe);
    psVar1 = (short *)(iVar16 + 0x4e + (int)(short)uVar3);
    *psVar1 = *psVar1 - sVar13;
    sVar11 = *(short *)(iVar16 + 0x4c + (int)(short)uVar9);
    *(code **)(puVar17 + -2) = RedrawFrom;
    ResizeList((int)(short)((short)uVar6 - sVar11) * (int)sVar13);
    register_SP = (BADSPACEBASE *)(puVar17 + 2);
    iVar16 = extraout_A3_02;
  }
  if ((*(byte *)(iVar16 + 0x26) & 8) == 0) {
    *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(iVar16 + 0x14);
    iVar16 = *(int *)(iVar16 + 0x18);
    *(int *)(unaff_A6 + -0x18) = iVar16;
    bVar20 = iVar16 == 0;
    *(undefined4 *)((int)register_SP + -4) = 0xe10be2;
    ClampVisible();
    puVar15 = extraout_A2;
    iVar16 = extraout_A3_03;
    uVar3 = extraout_A4_01;
    sVar13 = extraout_D5w;
    sVar11 = extraout_D7u;
    if (bVar20) {
      *(undefined4 *)((int)register_SP + -4) = 0xe10bea;
      ScrollVisible(0xff);
      puVar15 = extraout_A2_00;
      iVar16 = extraout_A3_04;
      uVar3 = extraout_A4_02;
      sVar13 = extraout_D5w_00;
      sVar11 = extraout_D7u_00;
    }
    *puVar15 = *(undefined4 *)(iVar16 + 0x14);
    if (*(short *)((int)puVar15 + sVar13 + 2) < sVar11) {
      *(short *)((int)puVar15 + sVar13 + 2) = sVar11;
    }
    *(undefined4 **)((int)register_SP + -4) = puVar15;
    *(undefined4 *)((int)register_SP + -8) = *puVar15;
    *(undefined4 *)((int)register_SP + -0xc) = uVar3;
    *(undefined2 *)((int)register_SP + -0xe) = 0x4c;
    __m68k_trap(0xa9e7);
    puVar15[1] = *(undefined4 *)(iVar16 + 4);
    __m68k_trap(0xa8d8);
    *(undefined4 *)((int)register_SP + -0x16) = *(undefined4 *)((int)register_SP + -0x12);
    *(undefined4 *)((int)register_SP + -0x1a) = *(undefined4 *)((int)register_SP + -0x16);
    *(undefined4 **)((int)register_SP + -0x1e) = puVar15;
    __m68k_trap(0xa8df);
    *(undefined4 *)((int)register_SP + -0x22) = *(undefined4 *)((int)register_SP + -0x1e);
    __m68k_trap(0xa8d4);
    *(undefined4 *)((int)register_SP + -0x26) = uVar3;
    *(undefined2 *)((int)register_SP + -0x28) = 100;
    __m68k_trap(0xa9e7);
    __m68k_trap(0xa8d9);
    *(undefined4 *)((int)register_SP + -0x2c) = uVar3;
    *(undefined4 *)((int)register_SP + -0x30) = 0xe10c2c;
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)((int)register_SP + -0x2c);
  }
LeaveList:
  puVar17 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar17 = *(undefined1 *)((int)register_SP + -4);
  uVar3 = *(undefined4 *)((int)register_SP + -2);
  uVar9 = *(undefined4 *)((int)register_SP + 2);
  uVar4 = *(undefined4 *)((int)register_SP + 6);
  uVar5 = *(undefined4 *)((int)register_SP + 10);
  uVar7 = *(undefined4 *)((int)register_SP + 0xe);
  uVar8 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar3,uVar9,uVar4,uVar5,uVar7,uVar8);
  return;
}


// ==== DeleteCells @ 00e10b0a  size 190  callers: 

/* LDelRow and LDelColumn  */

void DeleteCells(undefined4 param_1)

{
  short *psVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  uint extraout_D4;
  undefined4 uVar10;
  short sVar12;
  uint uVar11;
  uint extraout_D5;
  short extraout_D5w;
  short extraout_D5w_00;
  undefined4 uVar13;
  undefined4 extraout_D6;
  ushort uVar14;
  short extraout_D7u;
  short extraout_D7u_00;
  uint in_D7;
  short sVar16;
  short sVar17;
  uint uVar15;
  uint extraout_D7;
  code *UNRECOVERED_JUMPTABLE;
  short extraout_A2w;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  undefined4 *puVar18;
  int in_A3;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int iVar19;
  int extraout_A3_02;
  int extraout_A3_03;
  undefined4 in_A4;
  undefined4 extraout_A4;
  undefined4 extraout_A4_00;
  undefined4 extraout_A4_01;
  int unaff_A6;
  undefined1 *puVar20;
  undefined1 *puVar22;
  undefined1 *puVar21;
  bool bVar23;
  undefined4 uStack_4;
  
  sVar12 = (short)param_1;
  uVar14 = -sVar12;
  uVar11 = (uint)uVar14;
  sVar16 = (short)in_D7;
  uVar4 = in_D7 & 0xffff;
  if (sVar16 < 0) goto LeaveList;
  if (sVar16 == 0) {
LAB_00e10b30:
    uStack_4 = 0xe10b34;
    DeleteAllCells();
    uStack_4 = 0xe10b36;
    HomeVisible();
    iVar19 = extraout_A3;
  }
  else {
    sVar2 = *(short *)(in_A3 + 0x4e + (int)(short)uVar14);
    sVar3 = *(short *)(in_A3 + 0x4a + (int)(short)uVar14);
    sVar17 = (short)(in_D7 >> 0x10);
    if ((sVar3 == sVar17) && ((short)(sVar2 - sVar3) <= sVar16)) goto LAB_00e10b30;
    if ((sVar17 < sVar3) || (sVar2 <= sVar17)) goto LeaveList;
    if (sVar2 < (short)(sVar16 + sVar17)) {
      *(short *)(unaff_A6 + 0xe) = sVar2 - sVar17;
    }
    uStack_4._2_2_ = CONCAT11(*(undefined1 *)(in_A3 + 0x26),(undefined1)uStack_4);
    *(byte *)(in_A3 + 0x26) = *(byte *)(in_A3 + 0x26) | 8;
    uVar15 = CONCAT22(sVar17,*(undefined2 *)(in_A3 + 0x4c + (int)sVar12));
    uVar9 = (uint)*(ushort *)(in_A3 + 0x48 + (int)sVar12);
    puVar20 = (undefined1 *)((int)&uStack_4 + 2);
    while( true ) {
      sVar12 = (short)uVar15 + -1;
      uVar14 = (ushort)(uVar15 >> 0x10);
      uVar15 = CONCAT22(uVar14,sVar12);
      if (sVar12 < (short)uVar9) break;
      if ((short)param_1 == 0) {
        uVar15 = uVar15 << 0x10 | (uint)uVar14;
      }
      do {
        *(uint *)(puVar20 + -4) = uVar15;
        *(undefined4 *)(puVar20 + -8) = in_A4;
        *(undefined2 *)(puVar20 + -10) = 0x1c;
        __m68k_trap(0xa9e7);
        *(undefined4 *)(puVar20 + -0xe) = 0xe10b84;
        CellIndex(uVar4);
        puVar21 = puVar20 + -10;
        puVar22 = puVar20 + -10;
        *(short *)(extraout_A3_00 + 0x54) = *(short *)(extraout_A3_00 + 0x54) + -2;
        __m68k_trap(0xa02e);
        uVar4 = (uint)(ushort)(extraout_A2w - 1U);
        uVar15 = extraout_D7;
        in_A4 = extraout_A4;
        puVar20 = puVar20 + -10;
      } while ((ushort)(extraout_A2w - 1U) != 0);
      uVar9 = extraout_D4;
      uVar11 = extraout_D5;
      param_1 = extraout_D6;
      in_A3 = extraout_A3_00;
      puVar20 = puVar21;
      if ((short)extraout_D6 == 0) {
        uVar15 = extraout_D7 << 0x10 | extraout_D7 >> 0x10;
        puVar20 = puVar22;
      }
    }
    *(undefined1 *)(in_A3 + 0x26) = *puVar20;
    sVar12 = *(short *)(unaff_A6 + 0xe);
    psVar1 = (short *)(in_A3 + 0x4e + (int)(short)uVar11);
    *psVar1 = *psVar1 - sVar12;
    sVar16 = *(short *)(in_A3 + 0x4c + (int)(short)param_1);
    *(code **)(puVar20 + -2) = RedrawFrom;
    ResizeList((int)(short)((short)uVar9 - sVar16) * (int)sVar12);
    register_SP = (BADSPACEBASE *)(puVar20 + 2);
    iVar19 = extraout_A3_01;
  }
  if ((*(byte *)(iVar19 + 0x26) & 8) == 0) {
    *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(iVar19 + 0x14);
    iVar19 = *(int *)(iVar19 + 0x18);
    *(int *)(unaff_A6 + -0x18) = iVar19;
    bVar23 = iVar19 == 0;
    *(undefined4 *)((int)register_SP + -4) = 0xe10be2;
    ClampVisible();
    puVar18 = extraout_A2;
    iVar19 = extraout_A3_02;
    uVar5 = extraout_A4_00;
    sVar12 = extraout_D5w;
    sVar16 = extraout_D7u;
    if (bVar23) {
      *(undefined4 *)((int)register_SP + -4) = 0xe10bea;
      ScrollVisible(0xff);
      puVar18 = extraout_A2_00;
      iVar19 = extraout_A3_03;
      uVar5 = extraout_A4_01;
      sVar12 = extraout_D5w_00;
      sVar16 = extraout_D7u_00;
    }
    *puVar18 = *(undefined4 *)(iVar19 + 0x14);
    if (*(short *)((int)puVar18 + sVar12 + 2) < sVar16) {
      *(short *)((int)puVar18 + sVar12 + 2) = sVar16;
    }
    *(undefined4 **)((int)register_SP + -4) = puVar18;
    *(undefined4 *)((int)register_SP + -8) = *puVar18;
    *(undefined4 *)((int)register_SP + -0xc) = uVar5;
    *(undefined2 *)((int)register_SP + -0xe) = 0x4c;
    __m68k_trap(0xa9e7);
    puVar18[1] = *(undefined4 *)(iVar19 + 4);
    __m68k_trap(0xa8d8);
    *(undefined4 *)((int)register_SP + -0x16) = *(undefined4 *)((int)register_SP + -0x12);
    *(undefined4 *)((int)register_SP + -0x1a) = *(undefined4 *)((int)register_SP + -0x16);
    *(undefined4 **)((int)register_SP + -0x1e) = puVar18;
    __m68k_trap(0xa8df);
    *(undefined4 *)((int)register_SP + -0x22) = *(undefined4 *)((int)register_SP + -0x1e);
    __m68k_trap(0xa8d4);
    *(undefined4 *)((int)register_SP + -0x26) = uVar5;
    *(undefined2 *)((int)register_SP + -0x28) = 100;
    __m68k_trap(0xa9e7);
    __m68k_trap(0xa8d9);
    *(undefined4 *)((int)register_SP + -0x2c) = uVar5;
    *(undefined4 *)((int)register_SP + -0x30) = 0xe10c2c;
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)((int)register_SP + -0x2c);
  }
LeaveList:
  puVar20 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar20 = *(undefined1 *)((int)register_SP + -4);
  uVar5 = *(undefined4 *)((int)register_SP + -2);
  uVar6 = *(undefined4 *)((int)register_SP + 2);
  uVar7 = *(undefined4 *)((int)register_SP + 6);
  uVar8 = *(undefined4 *)((int)register_SP + 10);
  uVar10 = *(undefined4 *)((int)register_SP + 0xe);
  uVar13 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar5,uVar6,uVar7,uVar8,uVar10,uVar13);
  return;
}


// ==== RedrawFrom @ 00e10bc8  size 104  callers: 

/* The common tail of LAddRow/LAddColumn and LDelRow/LDelColumn : clamp and scroll the visible
   rectangle, then erase and redraw everything from the first changed row (column) to the bottom
   right of rView. */

void RedrawFrom(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  short extraout_D5w;
  short extraout_D5w_00;
  short sVar7;
  undefined4 uVar8;
  short extraout_D7u;
  short extraout_D7u_00;
  short sVar9;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  undefined4 *puVar10;
  int in_A3;
  int extraout_A3;
  int extraout_A3_00;
  int iVar11;
  int unaff_A6;
  bool bVar12;
  undefined1 auStack_30 [8];
  undefined2 local_28;
  undefined4 uStack_1a;
  undefined4 local_16;
  undefined4 local_12;
  undefined2 local_e;
  undefined4 local_8;
  undefined4 local_4;
  
  if ((*(byte *)(in_A3 + 0x26) & 8) == 0) {
    *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(in_A3 + 0x14);
    iVar11 = *(int *)(in_A3 + 0x18);
    *(int *)(unaff_A6 + -0x18) = iVar11;
    bVar12 = iVar11 == 0;
    local_4 = 0xe10be2;
    ClampVisible();
    puVar10 = extraout_A2;
    iVar11 = extraout_A3;
    sVar7 = extraout_D5w;
    sVar9 = extraout_D7u;
    if (bVar12) {
      local_4 = 0xe10bea;
      ScrollVisible(0xff);
      puVar10 = extraout_A2_00;
      iVar11 = extraout_A3_00;
      sVar7 = extraout_D5w_00;
      sVar9 = extraout_D7u_00;
    }
    *puVar10 = *(undefined4 *)(iVar11 + 0x14);
    if (*(short *)((int)puVar10 + sVar7 + 2) < sVar9) {
      *(short *)((int)puVar10 + sVar7 + 2) = sVar9;
    }
    local_8 = *puVar10;
    local_e = 0x4c;
    __m68k_trap(0xa9e7);
    puVar10[1] = *(undefined4 *)(iVar11 + 4);
    __m68k_trap(0xa8d8);
    local_16 = local_12;
    uStack_1a = local_12;
    __m68k_trap(0xa8df);
    __m68k_trap(0xa8d4);
    local_28 = 100;
    __m68k_trap(0xa9e7);
    __m68k_trap(0xa8d9);
    UpdateScrollBars();
    register_SP = (BADSPACEBASE *)(auStack_30 + 4);
  }
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)register_SP + -4);
  uVar2 = *(undefined4 *)((int)register_SP + -2);
  uVar3 = *(undefined4 *)((int)register_SP + 2);
  uVar4 = *(undefined4 *)((int)register_SP + 6);
  uVar5 = *(undefined4 *)((int)register_SP + 10);
  uVar6 = *(undefined4 *)((int)register_SP + 0xe);
  uVar8 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,uVar3,uVar4,uVar5,uVar6,uVar8);
  return;
}


// ==== DeleteAllCells @ 00e10c30  size 28  callers: DeleteCells

/* Delete every cell : the record shrinks to the header and the final entry, the cells handle to
   nothing. The list stays locked, so A3 is kept. */

undefined4 DeleteAllCells(short param_1)

{
  int in_A3;
  
  __m68k_trap(0xa024);
  *(undefined2 *)(in_A3 + 0x4e + (int)param_1) = *(undefined2 *)(in_A3 + 0x4a + (int)param_1);
  __m68k_trap(0xa024);
  *(undefined4 *)(in_A3 + 0x54) = 0;
  return 0;
}


// ==== Pack0_LRect @ 00e10c4c  size 70  callers: 

/* Row and column relative to visible, word arithmetic. */

void __toolboxtrap Pack0_LRect(Rect *cellRect,Point theCell,ListHandle lHandle)

{
  undefined4 uVar1;
  short *psVar2;
  undefined4 extraout_D7;
  undefined4 *extraout_A3;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 in_stack_00000010;
  undefined4 in_stack_00000012;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  psVar2 = *(short **)(unaff_A6 + 0x10);
  *(undefined4 *)psVar2 = *extraout_A3;
  *psVar2 = ((short)((uint)extraout_D7 >> 0x10) - *(short *)(extraout_A3 + 5)) *
            *(short *)(extraout_A3 + 4) + *psVar2;
  psVar2[2] = *(short *)(extraout_A3 + 4) + *psVar2;
  if (-1 < (short)extraout_D7) {
    psVar2[1] = ((short)extraout_D7 - *(short *)((int)extraout_A3 + 0x16)) *
                *(short *)((int)extraout_A3 + 0x12) + psVar2[1];
    psVar2[3] = *(short *)((int)extraout_A3 + 0x12) + psVar2[1];
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0x10) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,theCell.v),CONCAT22(theCell.h,cellRect._0_2_),
             CONCAT22(cellRect._2_2_,in_stack_00000010),in_stack_00000012);
  return;
}


// ==== PinPoint @ 00e10c92  size 52  callers: ClampCorner

/* Pin a point into a rectangle, both edges inclusive . An internal Pascal function without a frame.
    */

void PinPoint(undefined4 param_1,short *param_2)

{
  short sVar1;
  code *UNRECOVERED_JUMPTABLE;
  undefined2 uStack0000000c;
  undefined2 uStack0000000e;
  
  _uStack0000000c = param_1;
  sVar1 = (short)((uint)param_1 >> 0x10);
  if ((short)param_1 < param_2[1]) {
    _uStack0000000c = CONCAT22(sVar1,param_2[1]);
  }
  if (param_2[3] < (short)param_1) {
    _uStack0000000c = CONCAT22(uStack0000000c,param_2[3]);
  }
  if (sVar1 < *param_2) {
    _uStack0000000c = CONCAT22(*param_2,uStack0000000e);
  }
  if (param_2[2] < sVar1) {
    _uStack0000000c = CONCAT22(param_2[2],uStack0000000e);
  }
                    /* WARNING: Could not recover jumptable at 0x00e10cc4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


// ==== Pack0_LScroll @ 00e10cc6  size 42  callers: 

/*  */

void __toolboxtrap Pack0_LScroll(short dCols,short dRows,ListHandle lHandle)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int extraout_D7;
  code *UNRECOVERED_JUMPTABLE;
  int extraout_A3;
  undefined4 extraout_A4;
  int unaff_A6;
  undefined4 *puVar8;
  bool bVar9;
  undefined4 local_c;
  undefined1 local_8 [4];
  int iStack_4;
  
  iStack_4 = 0xe10cca;
  EnterList();
  *(undefined4 *)(unaff_A6 + -0x1c) = *(undefined4 *)(extraout_A3 + 0x14);
  *(undefined4 *)(unaff_A6 + -0x18) = *(undefined4 *)(extraout_A3 + 0x18);
  iStack_4 = unaff_A6 + -0x1c;
  bVar9 = extraout_D7 == 0;
  __m68k_trap(0xa8a8);
  local_c = 0xe10ce0;
  ClampVisible();
  puVar8 = (undefined4 *)local_8;
  if (bVar9) {
    local_c = 0xe10ce6;
    ScrollVisible(0xff);
    local_c = extraout_A4;
    SetScrollBarValues();
    puVar8 = &local_c;
  }
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)puVar8 + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)puVar8 + -4);
  uVar2 = *(undefined4 *)((int)puVar8 + -2);
  uVar3 = *(undefined4 *)((int)puVar8 + 2);
  uVar4 = *(undefined4 *)((int)puVar8 + 6);
  uVar5 = *(undefined4 *)((int)puVar8 + 10);
  uVar6 = *(undefined4 *)((int)puVar8 + 0xe);
  uVar7 = *(undefined4 *)((int)puVar8 + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)puVar8 + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,uVar3,uVar4,uVar5,uVar6,uVar7);
  return;
}


// ==== ClampVisible @ 00e10cf0  size 36  callers: Pack0_LScroll,Pack0_LSize,RedrawFrom

/* Clamp the proposed visible rectangle f->work into the scroll extent, bottom-right corner first so
   that top-left wins . Returns true when it equals visible, i.e. nothing has to scroll: the callers
   branch on the Z flag of the final `tst.b`. */

void ClampVisible(void)

{
  undefined4 extraout_D6;
  undefined4 extraout_D7;
  undefined4 extraout_A2;
  
  GetScrollExtent();
  ClampCorner(4,extraout_D6,extraout_D7,extraout_A2);
  ClampCorner(0);
  __m68k_trap(0xa8a6);
  return;
}


// ==== ClampCorner @ 00e10d14  size 44  callers: ClampVisible

/* Move f->work so that `corner` (one of its corners) lies in the extent  */

void ClampCorner(short param_1)

{
  int iVar1;
  short extraout_D6w;
  int unaff_A6;
  
  iVar1 = *(int *)(unaff_A6 + -0x1c + (int)param_1);
  PinPoint(unaff_A6 + -0x24);
  if (iVar1 != *(int *)(unaff_A6 + -0x1c + (int)extraout_D6w)) {
    __m68k_trap(0xa8a8);
  }
  return;
}


// ==== ScrollVisible @ 00e10d40  size 66  callers: Pack0_LScroll,Pack0_LSize,RedrawFrom

/* Make f->work the visible rectangle, scrolling the bits . The asm starts with a `bne` that returns
   at once; both callers reach it with Z set (from ClampVisible's "changed" result or a `clr.w`), so
   it never fires. */

void ScrollVisible(undefined1 param_1,undefined4 param_2)

{
  undefined4 extraout_A2;
  int in_A3;
  int extraout_A3;
  undefined4 in_A4;
  undefined4 extraout_A4;
  int unaff_A6;
  char *pcVar1;
  char *pcVar2;
  bool in_ZF;
  undefined4 local_1a;
  undefined4 local_16;
  undefined4 uStack_12;
  undefined1 local_e [2];
  undefined4 uStack_c;
  
  if (in_ZF) {
    pcVar1 = local_e;
    local_e[0] = param_1;
    __m68k_trap(0xa8d8);
    if ((*(byte *)(in_A3 + 0x26) & 8) == 0) {
      local_16 = 0xe10d5a;
      uStack_c = param_2;
      local_16 = ScrollDelta();
      pcVar1 = (char *)&local_1a;
      local_1a = extraout_A2;
      __m68k_trap(0xa8ef);
      uStack_12 = extraout_A2;
      in_A3 = extraout_A3;
      in_A4 = extraout_A4;
    }
    *(undefined4 *)(in_A3 + 0x14) = *(undefined4 *)(unaff_A6 + -0x1c);
    *(undefined4 *)(in_A3 + 0x18) = *(undefined4 *)(unaff_A6 + -0x18);
    pcVar2 = pcVar1 + 2;
    if (*pcVar1 != '\0') {
      *(undefined4 *)(pcVar1 + -2) = uStack_12;
      *(undefined4 *)(pcVar1 + -6) = in_A4;
      pcVar2 = pcVar1 + -8;
      pcVar1[-0xffffffff00000008] = '\0';
      pcVar1[-0xffffffff00000007] = 'd';
      __m68k_trap(0xa9e7);
    }
    *(undefined4 *)(pcVar2 + -4) = uStack_12;
    __m68k_trap(0xa8d9);
  }
  return;
}


// ==== ScrollDelta @ 00e10d82  size 36  callers: Pack0_LSize,ScrollVisible

/* The pixel distance from f->work to visible ; mulu, word results. */

undefined4 ScrollDelta(void)

{
  int in_A3;
  int unaff_A6;
  undefined4 local_4;
  
  local_4 = CONCAT22((*(short *)(in_A3 + 0x14) - *(short *)(unaff_A6 + -0x1c)) *
                     *(short *)(in_A3 + 0x10),
                     (*(short *)(in_A3 + 0x16) - *(short *)(unaff_A6 + -0x1a)) *
                     *(short *)(in_A3 + 0x12));
  return local_4;
}


// ==== Pack0_LUpdate @ 00e10da6  size 110  callers: 

/* Only cells in dataBounds are drawn; the rest of rView is not erased. */

void __toolboxtrap Pack0_LUpdate(RgnHandle theRgn,ListHandle lHandle)

{
  undefined1 *puVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  short extraout_D3w;
  short extraout_D3w_00;
  short sVar6;
  undefined4 uVar7;
  uint uVar8;
  uint extraout_D4;
  uint extraout_D4_00;
  undefined4 uVar9;
  uint uVar10;
  uint extraout_D5;
  uint extraout_D5_00;
  undefined4 uVar11;
  uint uVar12;
  uint extraout_D6;
  uint extraout_D6_00;
  code *UNRECOVERED_JUMPTABLE;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int iVar13;
  undefined4 extraout_A4;
  undefined4 extraout_A4_00;
  undefined4 extraout_A4_01;
  int unaff_A6;
  
  EnterList();
  uVar8 = (uint)*(ushort *)(extraout_A3 + 0x18);
  uVar10 = (uint)*(ushort *)(extraout_A3 + 0x1a);
  uVar2 = *(ushort *)(extraout_A3 + 0x14);
  iVar13 = extraout_A3;
  uVar3 = extraout_A4;
  while (uVar12 = (uint)uVar2, (short)uVar2 < (short)uVar8) {
    sVar6 = *(short *)(iVar13 + 0x16);
    while( true ) {
      if ((short)uVar10 <= sVar6) break;
      *(int *)((int)register_SP + -4) = unaff_A6 + -0x1c;
      *(uint *)((int)register_SP + -8) = CONCAT22((short)uVar12,sVar6);
      *(undefined4 *)((int)register_SP + -0xc) = uVar3;
      *(undefined2 *)((int)register_SP + -0xe) = 0x4c;
      __m68k_trap(0xa9e7);
      *(int *)((int)register_SP + -0x14) = unaff_A6 + -0x1c;
      *(undefined4 *)((int)register_SP + -0x18) = *(undefined4 *)(unaff_A6 + 0xc);
      *(undefined4 *)((int)register_SP + -0x1c) = 0xe10dde;
      RectMeetsRgn();
      uVar8 = extraout_D4;
      uVar10 = extraout_D5;
      uVar12 = extraout_D6;
      iVar13 = extraout_A3_00;
      uVar3 = extraout_A4_00;
      sVar6 = extraout_D3w;
      if (*(char *)((int)register_SP + -0x18) != '\0') {
        *(undefined4 *)((int)register_SP + -0x1a) = 0xe10de6;
        SendDrawMsg();
        uVar8 = extraout_D4_00;
        uVar10 = extraout_D5_00;
        uVar12 = extraout_D6_00;
        iVar13 = extraout_A3_01;
        uVar3 = extraout_A4_01;
        sVar6 = extraout_D3w_00;
      }
      register_SP = (BADSPACEBASE *)((int)register_SP + -0x16);
      sVar6 = sVar6 + 1;
    }
    uVar2 = (short)uVar12 + 1;
  }
  if (*(char *)(iVar13 + 0x25) == '\0') {
    *(undefined4 *)((int)register_SP + -4) = 0xe10dfc;
    HideScrollBars();
  }
  else {
    *(undefined4 *)((int)register_SP + -4) = uVar3;
    *(undefined4 *)((int)register_SP + -8) = 0xe10e04;
    UpdateScrollBars();
    *(undefined4 *)((int)register_SP + -8) = 0xe10e0a;
    RedrawBarInRgn();
    *(undefined4 *)((int)register_SP + -8) = 0xe10e10;
    RedrawBarInRgn();
    register_SP = (BADSPACEBASE *)((int)register_SP + -4);
  }
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)register_SP + -4);
  uVar3 = *(undefined4 *)((int)register_SP + -2);
  uVar4 = *(undefined4 *)((int)register_SP + 2);
  uVar5 = *(undefined4 *)((int)register_SP + 6);
  uVar7 = *(undefined4 *)((int)register_SP + 10);
  uVar9 = *(undefined4 *)((int)register_SP + 0xe);
  uVar11 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0xc) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar3,uVar4,uVar5,uVar7,uVar9,uVar11);
  return;
}


// ==== RectMeetsRgn @ 00e10e14  size 58  callers: Pack0_LUpdate,RedrawBarInRgn

/* Does the rectangle meet the region? An internal Pascal function with its own link. TRUE is
   returned as the byte $10 (`move.w #$1000`), not 1. */

void RectMeetsRgn(undefined4 param_1)

{
  code *UNRECOVERED_JUMPTABLE;
  undefined2 uStack0000000c;
  char local_22;
  
  uStack0000000c = 0;
  __m68k_trap(0xa8d8);
  __m68k_trap(0xa8df);
  __m68k_trap(0xa8e4);
  __m68k_trap(0xa8e2);
  local_22 = (char)((uint)param_1 >> 0x18);
  if (local_22 == '\0') {
    uStack0000000c = 0x1000;
  }
  __m68k_trap(0xa8d9);
                    /* WARNING: Could not recover jumptable at 0x00e10632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


// ==== RedrawBarInRgn @ 00e10e4e  size 50  callers: Pack0_LUpdate

/* Redraw a scroll bar that meets the update region  */

void RedrawBarInRgn(void)

{
  undefined4 uVar1;
  int *in_A2;
  int *extraout_A2;
  int in_A3;
  int unaff_A6;
  char local_a;
  
  if ((in_A2 != (int *)0x0) && ((*(byte *)(in_A3 + 0x26) & 8) == 0)) {
    uVar1 = *(undefined4 *)(unaff_A6 + 0xc);
    local_a = (char)((uint)uVar1 >> 0x18);
    RectMeetsRgn((char)((uint)uVar1 >> 0x10),(short)uVar1,*in_A2 + 8);
    if (local_a != '\0') {
      *(undefined1 *)(*extraout_A2 + 0x10) = 0;
      __m68k_trap(0xa957);
      __m68k_trap(0xa92a);
    }
  }
  return;
}


// ==== ForEachSelected @ 00e10e80  size 32  callers: Pack0_LActivate,Pack0_LClick

/* Call `action` for every selected entry . The routine is passed in A2 and the byte offset in D3;
   maxIndex is read once and the final entry is included. */

void ForEachSelected(undefined4 param_1,undefined4 param_2)

{
  short extraout_D3w;
  short sVar1;
  uint uVar2;
  uint extraout_D4;
  code *in_A2;
  code *extraout_A2;
  int in_A3;
  int extraout_A3;
  
  uVar2 = (uint)*(ushort *)(in_A3 + 0x54);
  for (sVar1 = 0; sVar1 <= (short)uVar2; sVar1 = sVar1 + 2) {
    if (*(char *)(in_A3 + 0x56 + (int)sVar1) < '\0') {
      (*in_A2)(param_1,param_2);
      uVar2 = extraout_D4;
      in_A2 = extraout_A2;
      in_A3 = extraout_A3;
      sVar1 = extraout_D3w;
    }
  }
  return;
}


// ==== RedrawSelected @ 00e10ea0  size 48  callers: 

/* LActivate's action : redraw a selected cell and validate it. */

void RedrawSelected(void)

{
  int in_A3;
  int unaff_A6;
  char cStack_1c;
  
  if ((*(byte *)(in_A3 + 0x26) & 8) == 0) {
    CallLDraw();
    __m68k_trap(0xa9e7);
    cStack_1c = (char)((uint)(unaff_A6 + -0x1c) >> 0x18);
    __m68k_trap(0xa8aa);
    if (cStack_1c != '\0') {
      __m68k_trap(0xa92a);
    }
  }
  return;
}


// ==== CallLDraw @ 00e10ed0  size 16  callers: RedrawSelected

/* LocateCell, then LDraw(D7, A4) through _Pack0 (selector $30) */

void CallLDraw(void)

{
  IndexToCell();
  __m68k_trap(0xa9e7);
  return;
}


// ==== DeselectCell @ 00e10ee0  size 10  callers: 

/* LClick's action : deselect a cell and unhilite it. */

void DeselectCell(short param_1)

{
  byte *pbVar1;
  undefined4 extraout_D7;
  int in_A3;
  undefined4 extraout_A4;
  
  pbVar1 = (byte *)(in_A3 + 0x56 + (int)param_1);
  *pbVar1 = *pbVar1 & 0x7f;
  IndexToCell();
  HiliteCell(extraout_A4,extraout_D7);
  return;
}


// ==== HiliteCellAt @ 00e10eea  size 10  callers: Pack0_LSetSelect

/* HiliteCell for cell D7 of list A4 (from LSetSelect) */

void HiliteCellAt(void)

{
  HiliteCell();
  return;
}


// ==== Pack0_LSetSelect @ 00e10ef4  size 66  callers: 

/*  */

void __toolboxtrap Pack0_LSetSelect(Boolean setIt,Point theCell,ListHandle lHandle)

{
  byte *pbVar1;
  undefined4 uVar2;
  byte bVar3;
  short extraout_D3w;
  int extraout_A3;
  int extraout_A3_00;
  int unaff_A6;
  undefined1 in_ZF;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined1 in_stack_0000000d;
  undefined4 in_stack_0000000e;
  undefined4 in_stack_00000012;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  GetCellInfo();
  if ((!(bool)in_ZF) &&
     (((*(byte *)(extraout_A3 + 0x24) & 2) == 0 || (*(short *)(unaff_A6 + -0x10) != 0)))) {
    CellIndex();
    if (*(char *)(unaff_A6 + 0x10) == '\0') {
      pbVar1 = (byte *)(extraout_A3_00 + 0x56 + (int)extraout_D3w);
      bVar3 = *pbVar1;
      *pbVar1 = bVar3 & 0x7f;
      if ((bVar3 & 0x80) == 0) goto LeaveList;
    }
    else {
      pbVar1 = (byte *)(extraout_A3_00 + 0x56 + (int)extraout_D3w);
      bVar3 = *pbVar1;
      *pbVar1 = bVar3 | 0x80;
      if ((bVar3 & 0x80) != 0) goto LeaveList;
    }
    if ((*(byte *)(extraout_A3_00 + 0x26) & 8) == 0) {
      HiliteCellAt();
    }
  }
LeaveList:
  uVar2 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar2 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0xe) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar2,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,theCell.v),CONCAT31(CONCAT21(theCell.h,setIt),in_stack_0000000d)
             ,in_stack_0000000e,in_stack_00000012);
  return;
}


// ==== Pack0_LGetSelect @ 00e10f36  size 70  callers: 

/*  */

Boolean __toolboxtrap Pack0_LGetSelect(Boolean next,Point *theCell,ListHandle lHandle)

{
  undefined4 uVar1;
  short sVar2;
  int *extraout_D7;
  undefined4 extraout_D7_00;
  undefined4 *extraout_A2;
  int extraout_A3;
  int unaff_A6;
  bool bVar3;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined1 in_stack_0000000d;
  Boolean BStack0000000e;
  undefined4 in_stack_00000012;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  *(undefined2 *)(unaff_A6 + 0x12) = 0;
  bVar3 = *extraout_D7 == 0;
  GetCellInfo();
  if (!bVar3) {
    sVar2 = *(short *)(unaff_A6 + -0x14);
    if (*(char *)(unaff_A6 + 0x10) == '\0') {
      if (*(char *)(extraout_A3 + 0x56 + (int)sVar2) < '\0') {
LAB_00e10f58:
        *(undefined2 *)(unaff_A6 + 0x12) = 0x100;
      }
    }
    else {
      do {
        if (*(char *)(extraout_A3 + 0x56 + (int)sVar2) < '\0') {
          IndexToCell();
          *extraout_A2 = extraout_D7_00;
          goto LAB_00e10f58;
        }
        sVar2 = sVar2 + 2;
      } while (*(short *)(extraout_A3 + 0x54) != sVar2);
    }
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0xe) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,theCell._0_2_),
             CONCAT31(CONCAT21(theCell._2_2_,next),in_stack_0000000d),_BStack0000000e,
             in_stack_00000012);
  return BStack0000000e;
}


// ==== Pack0_LNextCell @ 00e10f7c  size 72  callers: 

/*  */

Boolean __toolboxtrap Pack0_LNextCell(Boolean hNext,Boolean vNext,Point *theCell,ListHandle lHandle)

{
  undefined4 uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  int *extraout_D7;
  uint extraout_D7_00;
  uint uVar5;
  uint *extraout_A2;
  int extraout_A3;
  int unaff_A6;
  bool bVar6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined1 in_stack_0000000d;
  undefined3 in_stack_0000000f;
  undefined4 in_stack_00000012;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  bVar6 = *extraout_D7 == 0;
  GetCellInfo();
  uVar5 = extraout_D7_00;
  if (!bVar6) {
    if (*(char *)(unaff_A6 + 0x12) != '\0') {
      sVar2 = (short)extraout_D7_00 + 1;
      uVar4 = (undefined2)(extraout_D7_00 >> 0x10);
      uVar5 = CONCAT22(uVar4,sVar2);
      if (*(short *)(extraout_A3 + 0x4e) <= sVar2) {
        uVar5 = CONCAT22(uVar4,*(undefined2 *)(extraout_A3 + 0x4a));
        goto LAB_00e10f9c;
      }
LAB_00e10fb8:
      *(undefined2 *)(unaff_A6 + 0x14) = 0x100;
      goto LAB_00e10fbe;
    }
LAB_00e10f9c:
    if (*(char *)(unaff_A6 + 0x10) != '\0') {
      uVar3 = (short)(uVar5 >> 0x10) + 1;
      if ((short)uVar3 < *(short *)(extraout_A3 + 0x4c)) {
        uVar5 = (uint)uVar3 << 0x10 | uVar5 & 0xffff;
        goto LAB_00e10fb8;
      }
      uVar5 = (uint)uVar3 << 0x10 | uVar5 & 0xffff;
    }
  }
  *(undefined2 *)(unaff_A6 + 0x14) = 0;
LAB_00e10fbe:
  *extraout_A2 = uVar5;
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0x10) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,theCell._0_2_),
             CONCAT31(CONCAT21(theCell._2_2_,vNext),in_stack_0000000d),_hNext,in_stack_00000012);
  return in_stack_0000000f._1_1_;
}


// ==== Pack0_LFind @ 00e10fc4  size 32  callers: 

/* Retro68: LGetCellDataLocation. -1/-1 for a cell outside dataBounds. */

void __toolboxtrap Pack0_LFind(short *offset,short *len,Point theCell,ListHandle lHandle)

{
  undefined4 uVar1;
  char extraout_D4b;
  undefined2 extraout_D5w;
  undefined2 uVar2;
  undefined2 extraout_D6w;
  undefined2 uVar3;
  int unaff_A6;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 in_stack_00000014;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  LocateCell();
  uVar3 = extraout_D6w;
  uVar2 = extraout_D5w;
  if (extraout_D4b == '\0') {
    uVar3 = 0xffff;
    uVar2 = 0xffff;
  }
  **(undefined2 **)(unaff_A6 + 0x10) = uVar3;
  **(undefined2 **)(unaff_A6 + 0x14) = uVar2;
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0x14) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,theCell.v),CONCAT22(theCell.h,len._0_2_),
             CONCAT22(len._2_2_,offset._0_2_),CONCAT22(offset._2_2_,in_stack_00000014));
  return;
}


// ==== GetCellInfo @ 00e10fe4  size 30  callers: DrawCellMsg,Pack0_LAddToCell,Pack0_LGetCell,Pack0_LGetSelect,Pack0_LNextCell,Pack0_LSearch,Pack0_LSetCell,Pack0_LSetSelect

/* LocateCell into the frame. Saves all registers; its callers test the flags left by the final
   `move.b d4,-8(a6)`. For a cell outside dataBounds the index slot gets the caller's stale D3; here
   it is left as it was. */

void GetCellInfo(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6)

{
  undefined2 extraout_D3w;
  undefined1 extraout_D4b;
  undefined2 extraout_D5w;
  undefined2 extraout_D6w;
  int unaff_A6;
  
  LocateCell(param_1,param_2,param_3,param_4,param_5,param_6);
  *(undefined2 *)(unaff_A6 + -0x10) = extraout_D6w;
  *(undefined2 *)(unaff_A6 + -0xc) = extraout_D5w;
  *(undefined2 *)(unaff_A6 + -0x14) = extraout_D3w;
  *(undefined1 *)(unaff_A6 + -8) = extraout_D4b;
  return;
}


// ==== LocateCell @ 00e11002  size 20  callers: GetCellInfo,Pack0_LFind

/* Offset and length are 0 for a cell outside dataBounds, and the index is not computed. */

void LocateCell(void)

{
  char cVar1;
  short in_A3w;
  
  cVar1 = __m68k_trap(0xa8ad);
  if (cVar1 != '\0') {
    CellIndex(cVar1,0,0,in_A3w + 0x48);
  }
  return;
}


// ==== EntryRange @ 00e11016  size 20  callers: Pack0_LSearch

/* Offset and length of the cell at a byte offset  */

void EntryRange(void)

{
  return;
}


// ==== CellIndex @ 00e1102a  size 20  callers: AddCells,DeleteCells,LocateCell,Pack0_LClick,Pack0_LSearch,Pack0_LSetSelect

/* Byte offset of a cell's cellArray entry : ((right-left)*v + h)*2, mulu and word arithmetic. */

void CellIndex(void)

{
  return;
}


// ==== IndexToCell @ 00e1103e  size 26  callers: CallLDraw,DeselectCell,GrowSelBounds,Pack0_LGetSelect,Pack0_LSearch

/* The cell of a cellArray byte offset : divu of offset/2 by the column count. */

void IndexToCell(void)

{
  return;
}


// ==== Pack0_LClrCell @ 00e11058  size 12  callers: 

/* Not a call: it pops its return address, list and cell, pushes a NIL pointer and a 0 length under
   them and falls into LSetCell, which then pops 14 bytes. */

void __toolboxtrap Pack0_LClrCell(Point theCell,ListHandle lHandle)

{
  undefined1 *puVar1;
  undefined2 extraout_D0u;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  code *UNRECOVERED_JUMPTABLE;
  int extraout_A3;
  int unaff_A6;
  undefined4 *puVar8;
  undefined1 uVar9;
  undefined1 auStack_22 [4];
  undefined4 uStack_1e;
  undefined2 uStack_1a;
  short sStack_18;
  undefined4 uStack_16;
  undefined2 uStack_12;
  undefined2 uStack_10;
  undefined4 uStack_e;
  undefined4 uStack_a;
  undefined1 auStack_6 [4];
  undefined2 uStack_2;
  
  uVar9 = 1;
  uStack_2 = (undefined2)((uint)lHandle >> 0x10);
  uStack_a = 0xe11068;
  EnterList();
  uStack_a = 0xe1106c;
  GetCellInfo();
  puVar8 = (undefined4 *)auStack_6;
  if (!(bool)uVar9) {
    sStack_18 = *(short *)(unaff_A6 + -0x10);
    uStack_e = *(undefined4 *)(extraout_A3 + 0x50);
    uStack_10 = *(undefined2 *)(unaff_A6 + -0xc);
    uStack_12 = 0;
    uStack_16 = 0;
    uStack_1a = 0;
    uStack_1e = *(undefined4 *)(unaff_A6 + 0x12);
    __m68k_trap(0xa9e0);
    ShiftOffsets(CONCAT22(extraout_D0u,*(short *)(unaff_A6 + 0x10) - sStack_18));
    SendDrawMsg();
    puVar8 = &uStack_1e;
  }
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)puVar8 + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)puVar8 + -4);
  uVar2 = *(undefined4 *)((int)puVar8 + -2);
  uVar3 = *(undefined4 *)((int)puVar8 + 2);
  uVar4 = *(undefined4 *)((int)puVar8 + 6);
  uVar5 = *(undefined4 *)((int)puVar8 + 10);
  uVar6 = *(undefined4 *)((int)puVar8 + 0xe);
  uVar7 = *(undefined4 *)((int)puVar8 + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)puVar8 + 0x1a);
  *(undefined4 *)(unaff_A6 + 0x12) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,uVar3,uVar4,uVar5,uVar6,uVar7);
  return;
}


// ==== Pack0_LSetCell @ 00e11064  size 54  callers: 

/* The Munger and offset shift are not checked for failure. */

void __toolboxtrap Pack0_LSetCell(Ptr dataPtr,short dataLen,Point theCell,ListHandle lHandle)

{
  undefined1 *puVar1;
  undefined2 extraout_D0u;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  code *UNRECOVERED_JUMPTABLE;
  int extraout_A3;
  int unaff_A6;
  undefined1 in_ZF;
  undefined1 local_1c [4];
  undefined4 local_18;
  undefined2 local_14;
  short local_12;
  undefined4 local_10;
  undefined2 local_c;
  undefined2 local_a;
  undefined4 local_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xe11068;
  EnterList();
  uStack_4 = 0xe1106c;
  GetCellInfo();
  if (!(bool)in_ZF) {
    local_12 = *(short *)(unaff_A6 + -0x10);
    local_8 = *(undefined4 *)(extraout_A3 + 0x50);
    local_a = *(undefined2 *)(unaff_A6 + -0xc);
    local_c = 0;
    local_10 = 0;
    local_14 = 0;
    local_18 = *(undefined4 *)(unaff_A6 + 0x12);
    __m68k_trap(0xa9e0);
    ShiftOffsets(CONCAT22(extraout_D0u,*(short *)(unaff_A6 + 0x10) - local_12));
    SendDrawMsg();
    register_SP = (BADSPACEBASE *)&local_18;
  }
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)register_SP + -4);
  uVar2 = *(undefined4 *)((int)register_SP + -2);
  uVar3 = *(undefined4 *)((int)register_SP + 2);
  uVar4 = *(undefined4 *)((int)register_SP + 6);
  uVar5 = *(undefined4 *)((int)register_SP + 10);
  uVar6 = *(undefined4 *)((int)register_SP + 0xe);
  uVar7 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0x12) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,uVar3,uVar4,uVar5,uVar6,uVar7);
  return;
}


// ==== Pack0_LAddToCell @ 00e1109a  size 64  callers: 

/*  */

void __toolboxtrap Pack0_LAddToCell(Ptr dataPtr,short dataLen,Point theCell,ListHandle lHandle)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  code *UNRECOVERED_JUMPTABLE;
  int extraout_A3;
  int unaff_A6;
  undefined1 in_ZF;
  undefined1 local_1c [4];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  uint local_c;
  undefined4 local_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xe1109e;
  EnterList();
  uStack_4 = 0xe110a2;
  GetCellInfo();
  if (!(bool)in_ZF) {
    if (*(short *)(unaff_A6 + 0x10) != 0) {
      local_8 = *(undefined4 *)(extraout_A3 + 0x50);
      local_c = (uint)(ushort)(*(short *)(unaff_A6 + -0x10) + *(short *)(unaff_A6 + -0xc));
      local_10 = 0;
      local_14 = 0;
      local_18 = *(undefined4 *)(unaff_A6 + 0x12);
      __m68k_trap(0xa9e0);
      ShiftOffsets(*(short *)(unaff_A6 + 0x10));
      SendDrawMsg();
      register_SP = (BADSPACEBASE *)&local_18;
    }
  }
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)register_SP + -4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)register_SP + -4);
  uVar2 = *(undefined4 *)((int)register_SP + -2);
  uVar3 = *(undefined4 *)((int)register_SP + 2);
  uVar4 = *(undefined4 *)((int)register_SP + 6);
  uVar5 = *(undefined4 *)((int)register_SP + 10);
  uVar6 = *(undefined4 *)((int)register_SP + 0xe);
  uVar7 = *(undefined4 *)((int)register_SP + 0x12);
  UNRECOVERED_JUMPTABLE = *(code **)((int)register_SP + 0x1a);
  *(undefined4 *)(unaff_A6 + 0x12) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,uVar3,uVar4,uVar5,uVar6,uVar7);
  return;
}


// ==== ShiftOffsets @ 00e110dc  size 28  callers: Pack0_LAddToCell

/* Add delta to the offsets of all entries after the cell's, the final one included . The add is to
   the whole word, selection bit and all. */

void ShiftOffsets(short param_1)

{
  short sVar1;
  short *psVar3;
  short *psVar2;
  int in_A3;
  int unaff_A6;
  
  if (param_1 != 0) {
    sVar1 = *(short *)(in_A3 + 0x54);
    psVar2 = (short *)(in_A3 + 0x58 + (int)*(short *)(unaff_A6 + -0x14));
    do {
      psVar3 = psVar2 + 1;
      *psVar2 = param_1 + *psVar2;
      psVar2 = psVar3;
    } while ((int)psVar3 <= in_A3 + 0x56 + (int)sVar1);
  }
  return;
}


// ==== Pack0_LGetCell @ 00e110f8  size 54  callers: 

/* dataLen is not touched for a cell outside dataBounds. A negative *dataLen reaches BlockMove as a
   negative count.  */

void __toolboxtrap Pack0_LGetCell(Ptr dataPtr,short *dataLen,Point theCell,ListHandle lHandle)

{
  undefined4 uVar1;
  short *psVar2;
  int unaff_A6;
  undefined1 in_ZF;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 in_stack_00000014;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack_4;
  undefined2 uStack_2;
  
  EnterList();
  GetCellInfo();
  if (!(bool)in_ZF) {
    psVar2 = *(short **)(unaff_A6 + 0x10);
    if (*(short *)(unaff_A6 + -0x10) < *psVar2) {
      *psVar2 = *(short *)(unaff_A6 + -0x10);
    }
    if (*psVar2 != 0) {
      __m68k_trap(0xa02e);
    }
  }
  uVar1 = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  uStack_4 = (undefined1)((uint)uVar1 >> 0x18);
  **(undefined1 **)(unaff_A6 + 8) = uStack_4;
  *(undefined4 *)(unaff_A6 + 0x14) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (CONCAT22((short)uVar1,in_stack_00000000),CONCAT22(in_stack_00000002,lHandle._0_2_),
             CONCAT22(lHandle._2_2_,theCell.v),CONCAT22(theCell.h,dataLen._0_2_),
             CONCAT22(dataLen._2_2_,dataPtr._0_2_),CONCAT22(dataPtr._2_2_,in_stack_00000014));
  return;
}


// ==== Pack0_LSearch @ 00e1112e  size 144  callers: 

/* searchProc NIL means IUMagIDString; 0 from the comparison is a match. PACK 6 (the International
   Utilities, for IUMagIDString) and the cells are locked for the search and their flags bytes put
   back afterwards. */

Boolean __toolboxtrap
Pack0_LSearch(Ptr dataPtr,short dataLen,ProcPtr searchProc,Point *theCell,ListHandle lHandle)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 extraout_D3;
  undefined2 extraout_D4u;
  undefined4 uVar5;
  short extraout_D4w;
  short extraout_D4w_00;
  short sVar6;
  undefined4 uVar7;
  short extraout_D5w;
  undefined4 uVar8;
  undefined2 extraout_D6w;
  undefined4 extraout_D7;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *extraout_A2;
  int extraout_A3;
  int extraout_A3_00;
  int extraout_A3_01;
  int unaff_A6;
  short *psVar9;
  short *psVar10;
  short *psVar11;
  undefined1 uVar12;
  Boolean in_stack_00000016;
  undefined1 local_e [2];
  undefined2 local_c;
  undefined2 uStack_a;
  undefined1 local_8;
  undefined1 uStack_7;
  undefined2 uStack_6;
  undefined4 uStack_4;
  
  uStack_4 = 0xe11132;
  EnterList();
  *(undefined2 *)(unaff_A6 + 0x1a) = 0x100;
  uStack_7 = 0x41;
  uStack_6 = 0x434b;
  __m68k_trap(0xa9a0);
  local_8 = DAT_00065041;
  __m68k_trap(0xa029);
  local_c = 6;
  uStack_a = 0x5041;
  local_e[0] = **(undefined1 **)(extraout_A3 + 0x50);
  __m68k_trap(0xa029);
  uVar12 = *(short *)(extraout_A3 + 0x54) == 0;
  CellIndex(CONCAT22(extraout_D4u,*(short *)(extraout_A3 + 0x54)));
  GetCellInfo();
  psVar9 = (short *)local_e;
  psVar11 = (short *)local_e;
  if (!(bool)uVar12) {
    do {
      *(undefined4 *)((int)psVar9 + -4) = 0xe1116c;
      EntryRange();
      *(undefined4 *)((int)psVar9 + -4) = extraout_D3;
      *(int *)((int)psVar9 + -10) = (int)extraout_D5w + **(int **)(extraout_A3_00 + 0x50);
      *(undefined4 *)((int)psVar9 + -0xe) = *(undefined4 *)(unaff_A6 + 0x16);
      *(undefined2 *)((int)psVar9 + -0x10) = extraout_D6w;
      *(undefined2 *)((int)psVar9 + -0x12) = *(undefined2 *)(unaff_A6 + 0x14);
      UNRECOVERED_JUMPTABLE = *(code **)(unaff_A6 + 0x10);
      if (UNRECOVERED_JUMPTABLE == (code *)0x0) {
        psVar10 = (short *)((int)psVar9 + -0x14);
        *(undefined2 *)((int)psVar9 + -0x14) = 0xc;
        __m68k_trap(0xa9ed);
        sVar6 = extraout_D4w;
      }
      else {
        *(undefined4 *)((int)psVar9 + -0x16) = 0xe1118e;
        (*UNRECOVERED_JUMPTABLE)();
        psVar10 = (short *)((int)psVar9 + -0x12);
        sVar6 = extraout_D4w_00;
      }
      psVar11 = psVar10 + 3;
      psVar9 = psVar10 + 3;
      if (*psVar10 == 0) goto LeaveList;
      psVar11 = psVar10 + 3;
    } while ((short)((short)*(undefined4 *)(psVar10 + 1) + 2) < sVar6);
  }
  *(undefined2 *)(unaff_A6 + 0x1a) = 0;
LeaveList:
  *(undefined4 *)((int)psVar11 + -4) = 0xe111ac;
  IndexToCell();
  *extraout_A2 = extraout_D7;
  **(undefined1 **)(extraout_A3_01 + 0x50) = *(undefined1 *)psVar11;
  **(undefined1 **)((int)psVar11 + 2) = *(undefined1 *)((int)psVar11 + 6);
  puVar1 = *(undefined1 **)(unaff_A6 + 8);
  *(undefined4 *)((int)psVar11 + 4) = *(undefined4 *)(unaff_A6 + -4);
  __m68k_trap(0xa873);
  *puVar1 = *(undefined1 *)((int)psVar11 + 4);
  uVar2 = *(undefined4 *)((int)psVar11 + 6);
  uVar3 = *(undefined4 *)((int)psVar11 + 10);
  uVar4 = *(undefined4 *)((int)psVar11 + 0xe);
  uVar5 = *(undefined4 *)((int)psVar11 + 0x12);
  uVar7 = *(undefined4 *)((int)psVar11 + 0x16);
  uVar8 = *(undefined4 *)((int)psVar11 + 0x1a);
  UNRECOVERED_JUMPTABLE = *(code **)((int)psVar11 + 0x22);
  *(undefined4 *)(unaff_A6 + 0x16) = *(undefined4 *)(unaff_A6 + 4);
                    /* WARNING: Could not recover jumptable at 0x00e100b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,uVar3,uVar4,uVar5,uVar7,uVar8);
  return in_stack_00000016;
}


