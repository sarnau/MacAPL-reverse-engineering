// ==== ReturnZeroPascalGlue @ 00020000  size 32  callers: 

/* Pascal-convention glue around ReturnZero (stack arg -> D0, word result). Unreferenced */

void __consulair ReturnZeroPascalGlue(void)

{
  undefined4 in_D3;
  undefined4 in_D4;
  undefined4 in_D5;
  undefined4 in_D6;
  code *UNRECOVERED_JUMPTABLE;
  int in_stack_00000004;
  short sStack00000008;
  
  sStack00000008 = ReturnZero(in_stack_00000004);
                    /* WARNING: Could not recover jumptable at 0x0002001e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(in_D3,in_D4,in_D5,in_D6);
  return;
}


// ==== ReturnZero @ 00020020  size 16  callers: ReturnZero,ReturnZeroPascalGlue

/* stub [medium; E_ui] */

short __consulair ReturnZero(int unused)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return 0;
}


// ==== ExportScrap @ 00020030  size 116  callers: DoOneEvent,ExportScrap

/* TEToScrap or PutScrap PICT [high; E_ui] */

void __consulair ExportScrap(void)

{
  Handle h;
  Size len;
  undefined *frameMarker;
  
  if (gClipboardState == csText) {
    _ZeroScrap();
    TEToScrapGlue();
    gClipboardState = csUnknown;
    h = TEScrpHandle;
    _SetHandleSize(h,0);
    TEScrpLength = 0;
  }
  else if (gClipboardState == csPicture) {
    _ZeroScrap();
    _HLock((Handle)gPrivScrap);
    len = _GetHandleSize((Handle)gPrivScrap);
    _PutScrap(len,0x50494354,(Ptr)*gPrivScrap);
    gClipboardState = csUnknown;
    _SetHandleSize((Handle)gPrivScrap,0);
  }
  return;
}


// ==== AdjustMenus @ 000200a4  size 680  callers: AdjustMenus,DoKeyDown,DoMouseDown

/* enable/disable items by front window [high; E_ui] */

void __consulair AdjustMenus(void)

{
  short *psVar1;
  short *psVar2;
  INTEGER aIStackY_13e [128];
  undefined2 uVar3;
  short asStack_34 [18];
  WindowPtr pWStack_10;
  undefined *frameMarker;
  
  frameMarker = (undefined *)(asStack_34 + 0x18);
  pWStack_10 = _FrontWindow();
  uVar3 = (undefined2)((uint)gMenus[1] >> 0x10);
  if (pWStack_10 == (WindowPtr)0x0) {
    _EnableItem((MenuHandle)CONCAT22(1,uVar3),(short)gMenus[1]);
    _EnableItem((MenuHandle)CONCAT22(2,(short)((uint)gMenus[1] >> 0x10)),(short)gMenus[1]);
    _DisableItem(gMenus[1],3);
    _DisableItem(gMenus[1],4);
    _DisableItem(gMenus[1],5);
    _DisableItem(gMenus[1],9);
    _DisableItem(gMenus[1],10);
    _DisableItem(gMenus[2],1);
    _DisableItem(gMenus[2],3);
    _DisableItem(gMenus[2],4);
    _DisableItem(gMenus[2],5);
    _DisableItem(gMenus[2],6);
    _DisableItem(gMenus[2],10);
    _DisableItem(gMenus[3],4);
    return;
  }
  _EnableItem((MenuHandle)CONCAT22(3,uVar3),(short)gMenus[1]);
  if (pWStack_10->nextWindow == (WindowRecord *)0x0) {
    _DisableItem(gMenus[2],10);
    psVar1 = asStack_34 + -1;
  }
  else {
    _EnableItem((MenuHandle)CONCAT22(10,(short)((uint)gMenus[2] >> 0x10)),(short)gMenus[2]);
    psVar1 = asStack_34;
  }
  if (gOpenWSCount < 4) {
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 1;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x1aa;
    _EnableItem(*(MenuHandle *)(psVar1 + -3),psVar1[-1]);
    *(MenuHandle *)(psVar1 + -1) = gMenus[1];
    psVar1[-2] = 2;
    psVar1[-0xffffffff00000004] = 2;
    psVar1[-0xffffffff00000003] = 0x1b4;
    _EnableItem(*(MenuHandle *)(psVar1 + -2),*psVar1);
    psVar1 = psVar1 + 2;
  }
  else {
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 1;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x192;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 2;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x19c;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
  }
  switch(pWStack_10->windowKind) {
  case kMacAPLSession:
    if (gNoKeyFile == 0) {
      *(MenuHandle *)(psVar1 + -2) = gMenus[1];
      psVar1[-3] = 4;
      psVar1[-0xffffffff00000005] = 2;
      psVar1[-0xffffffff00000004] = 0x1d2;
      _EnableItem(*(MenuHandle *)(psVar1 + -3),psVar1[-1]);
      *(MenuHandle *)(psVar1 + -1) = gMenus[1];
      psVar1[-2] = 5;
      psVar1[-0xffffffff00000004] = 2;
      psVar1[-0xffffffff00000003] = 0x1dc;
      _EnableItem(*(MenuHandle *)(psVar1 + -2),*psVar1);
      psVar1 = psVar1 + 2;
    }
    if (gTasks[gCurTask].editWindowIndex == -1) {
      *(MenuHandle *)((int)psVar1 + -4) = gMenus[3];
      *(undefined2 *)((int)psVar1 + -6) = 4;
      *(undefined4 *)((int)psVar1 + -10) = 0x20200;
      _EnableItem(*(MenuHandle *)((int)psVar1 + -6),*(short *)((int)psVar1 + -2));
      psVar1 = (short *)((int)psVar1 + 2);
    }
    else {
      *(MenuHandle *)((int)psVar1 + -4) = gMenus[3];
      *(undefined2 *)((int)psVar1 + -6) = 4;
      *(undefined4 *)((int)psVar1 + -10) = 0x2020e;
      _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
    }
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 9;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x218;
    _EnableItem(*(MenuHandle *)(psVar1 + -3),psVar1[-1]);
    *(MenuHandle *)(psVar1 + -1) = gMenus[1];
    psVar1[-2] = 10;
    psVar1[-0xffffffff00000004] = 2;
    psVar1[-0xffffffff00000003] = 0x222;
    _EnableItem(*(MenuHandle *)(psVar1 + -2),*psVar1);
    *(MenuHandle *)psVar1 = gMenus[2];
    psVar1[-1] = 1;
    psVar1[-0xffffffff00000003] = 2;
    psVar1[-0xffffffff00000002] = 0x22c;
    _DisableItem(*(MenuHandle *)psVar1,psVar1[-1]);
    psVar2 = psVar1 + 2;
    goto LAB_00020308;
  case kMacAPLClipboard:
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 9;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x266;
    _EnableItem(*(MenuHandle *)(psVar1 + -3),psVar1[-1]);
    psVar1 = psVar1 + 1;
    break;
  case kMacAPLStateIndicator:
  case kMacAPLPicture:
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 9;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x274;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
    break;
  case kMacAPLReference:
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 9;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x282;
    _EnableItem(*(MenuHandle *)(psVar1 + -3),psVar1[-1]);
    psVar1 = psVar1 + 1;
    break;
  case kMacAPLFunctionEditor:
  case kMacAPLVariableEditor:
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 4;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x23a;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 5;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x244;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 9;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x24e;
    _EnableItem(*(MenuHandle *)(psVar1 + -3),psVar1[-1]);
    *(MenuHandle *)(psVar1 + -1) = gMenus[1];
    psVar1[-2] = 10;
    psVar1[-0xffffffff00000004] = 2;
    psVar1[-0xffffffff00000003] = 600;
    _EnableItem(*(MenuHandle *)(psVar1 + -2),*psVar1);
    psVar1 = psVar1 + 2;
    goto LAB_000202fe;
  default:
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 4;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x2e0;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 5;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x2ea;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 9;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x2f4;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
    *(MenuHandle *)(psVar1 + -2) = gMenus[1];
    psVar1[-3] = 10;
    psVar1[-0xffffffff00000005] = 2;
    psVar1[-0xffffffff00000004] = 0x2fe;
    _DisableItem(*(MenuHandle *)(psVar1 + -2),psVar1[-3]);
LAB_000202fe:
    *(MenuHandle *)((int)psVar1 + -4) = gMenus[2];
    *(undefined2 *)((int)psVar1 + -6) = 1;
    *(undefined4 *)((int)psVar1 + -10) = 0x20308;
    _EnableItem(*(MenuHandle *)((int)psVar1 + -6),*(short *)((int)psVar1 + -2));
    psVar2 = (short *)((int)psVar1 + 2);
LAB_00020308:
    *(MenuHandle *)(psVar2 + -2) = gMenus[2];
    psVar2[-3] = 3;
    psVar2[-0xffffffff00000005] = 2;
    psVar2[-0xffffffff00000004] = 0x312;
    _EnableItem(*(MenuHandle *)(psVar2 + -3),psVar2[-1]);
    *(MenuHandle *)(psVar2 + -1) = gMenus[2];
    psVar2[-2] = 4;
    psVar2[-0xffffffff00000004] = 2;
    psVar2[-0xffffffff00000003] = 0x31c;
    _EnableItem(*(MenuHandle *)(psVar2 + -2),*psVar2);
    *(MenuHandle *)psVar2 = gMenus[2];
    psVar2[-1] = 5;
    psVar2[-0xffffffff00000003] = 2;
    psVar2[-0xffffffff00000002] = 0x326;
    _EnableItem(*(MenuHandle *)(psVar2 + -1),psVar2[1]);
    *(MenuHandle *)(psVar2 + 1) = gMenus[2];
    *psVar2 = 6;
    psVar2[-0xffffffff00000002] = 2;
    psVar2[-0xffffffff00000001] = 0x330;
    _EnableItem(*(MenuHandle *)psVar2,psVar2[2]);
    return;
  }
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[1];
  *(undefined2 *)((int)psVar1 + -6) = 4;
  *(undefined4 *)((int)psVar1 + -10) = 0x2028c;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[1];
  *(undefined2 *)((int)psVar1 + -6) = 5;
  *(undefined4 *)((int)psVar1 + -10) = 0x20296;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[1];
  *(undefined2 *)((int)psVar1 + -6) = 10;
  *(undefined4 *)((int)psVar1 + -10) = 0x202a0;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[2];
  *(undefined2 *)((int)psVar1 + -6) = 1;
  *(undefined4 *)((int)psVar1 + -10) = 0x202aa;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[2];
  *(undefined2 *)((int)psVar1 + -6) = 3;
  *(undefined4 *)((int)psVar1 + -10) = 0x202b4;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[2];
  *(undefined2 *)((int)psVar1 + -6) = 4;
  *(undefined4 *)((int)psVar1 + -10) = 0x202be;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[2];
  *(undefined2 *)((int)psVar1 + -6) = 5;
  *(undefined4 *)((int)psVar1 + -10) = 0x202c8;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  *(MenuHandle *)((int)psVar1 + -4) = gMenus[2];
  *(undefined2 *)((int)psVar1 + -6) = 6;
  *(undefined4 *)((int)psVar1 + -10) = 0x202d2;
  _DisableItem(*(MenuHandle *)((int)psVar1 + -4),*(INTEGER *)((int)psVar1 + -6));
  return;
}


