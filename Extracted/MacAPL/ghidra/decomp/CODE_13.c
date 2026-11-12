// ==== EditUndo @ 000d0000  size 254  callers: DoMenuCommand,EditUndo

/*  [high; E_ui] */

APLError __consulair EditUndo(void)

{
  undefined2 extraout_D0u;
  WindowPtr pWVar1;
  INTEGER IVar3;
  LONGINT LVar2;
  undefined *frameMarker;
  
  pWVar1 = _FrontWindow();
  if ((pWVar1->windowKind == kMacAPLFunctionEditor) || (pWVar1->windowKind == kMacAPLVariableEditor)
     ) {
    _InitCursor();
    IVar3 = _CautionAlert(0x148,(ModalFilterUPP)0x0);
    if (IVar3 == 1) {
      return CONCAT22(extraout_D0u,IVar3);
    }
    PeekExec(&gCurItem,0);
    if (gCurItem.code != ecWaitFnEditor && gCurItem.code != ecWaitVarEditor) {
      return errInternalStack;
    }
    pWVar1 = _FrontWindow();
    LVar2 = _GetWRefCon(pWVar1);
    gCurEdit = (short)LVar2;
    PopExec(&gCurItem);
    _CloseWindow(gEdits[gCurEdit].window);
    _HUnlock((Handle)gEdits[gCurEdit].te);
    _TEDispose(gEdits[gCurEdit].te);
    gEdits[gCurEdit].value = (Handle)0x0;
    gTasks[gCurTask].editWindowIndex = -1;
  }
  else {
    _SysBeep(1);
  }
  return errNone;
}


// ==== EditCut @ 000d00fe  size 266  callers: DoMenuCommand,EditCut

/*  [high; E_ui] */

APLError __consulair EditCut(void)

{
  WindowKind WVar1;
  byte *pbVar2;
  int iVar3;
  LONGINT a;
  undefined *frameMarker;
  
  gEventWindow = _FrontWindow();
  a = _GetWRefCon(gEventWindow);
  WVar1 = gEventWindow->windowKind;
  if (WVar1 == kMacAPLSession) {
    iVar3 = LMULS(a,0x19a);
    _TECut(*(TEHandle *)(gTasks[0].wsName + iVar3 + -0x3a));
  }
  else if (WVar1 == kMacAPLFunctionEditor) {
    iVar3 = LMULS(a,0xd2);
    _TECut(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
    iVar3 = LMULS(a,0xd2);
    DrawFnLineNumbers(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
    iVar3 = LMULS(a,0xd2);
    pbVar2 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar3 + 0x1c);
    *pbVar2 = *pbVar2 | 0x80;
  }
  else {
    if (WVar1 != kMacAPLVariableEditor) {
      return errNotInThisVersion;
    }
    iVar3 = LMULS(a,0xd2);
    _TECut(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
    iVar3 = LMULS(a,0xd2);
    pbVar2 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar3 + 0x1c);
    *pbVar2 = *pbVar2 | 0x80;
  }
  gClipboardState = csText;
  _SetHandleSize((Handle)gPrivScrap,0);
  _UnloadScrap();
  UpdateClipboardWindow();
  return errNone;
}


// ==== EditCopy @ 000d020c  size 152  callers: DoMenuCommand,EditCopy

/*  [high; E_ui] */

void __consulair EditCopy(void)

{
  WindowKind WVar1;
  int iVar2;
  LONGINT a;
  undefined *frameMarker;
  
  gEventWindow = _FrontWindow();
  a = _GetWRefCon(gEventWindow);
  WVar1 = gEventWindow->windowKind;
  if (WVar1 == kMacAPLSession) {
    iVar2 = LMULS(a,0x19a);
    _TECopy(*(TEHandle *)(gTasks[0].wsName + iVar2 + -0x3a));
  }
  else {
    if ((WVar1 != kMacAPLFunctionEditor) && (WVar1 != kMacAPLVariableEditor)) {
                    /* WARNING: Subroutine does not return */
      Signal(0x11);
    }
    iVar2 = LMULS(a,0xd2);
    _TECopy(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar2));
  }
  gClipboardState = csText;
  _SetHandleSize((Handle)gPrivScrap,0);
  _UnloadScrap();
  UpdateClipboardWindow();
  return;
}


// ==== EditPaste @ 000d02a8  size 398  callers: DoMenuCommand,EditPaste

/*  [high; E_ui] */

APLError __consulair EditPaste(void)

{
  Handle ppcVar1;
  WindowKind WVar2;
  byte *pbVar3;
  APLError AVar4;
  APLError extraout_D0;
  APLError extraout_D0_00;
  APLError extraout_D0_01;
  APLError extraout_D0_02;
  APLError extraout_D0_03;
  int iVar5;
  WindowPtr w;
  LONGINT a;
  char *src;
  Handle charQueue;
  short remaining;
  int refCon;
  WindowPtr front;
  undefined *frameMarker;
  
  if (gClipboardState == csUnknown) {
    TEFromScrapGlue();
    _UnloadScrap();
    gClipboardState = csText;
  }
  else if (gClipboardState == csPicture) {
    return errNotInThisVersion;
  }
  w = _FrontWindow();
  a = _GetWRefCon(w);
  WVar2 = w->windowKind;
  if (WVar2 == kMacAPLSession) {
    iVar5 = LMULS(a,0x19a);
    if (*(int *)(gTasks[0].wsName + iVar5 + -0x36) == 1) {
      remaining = TEScrpLength;
      ppcVar1 = TEScrpHandle;
      _HLock(ppcVar1);
      ppcVar1 = TEScrpHandle;
      src = *ppcVar1;
      iVar5 = LMULS(a,0x19a);
      ppcVar1 = *(Handle *)(gTasks[0].wsName + iVar5 + -0x2e);
      while (remaining = remaining + -1, remaining != -1) {
        CharQueueAppend(ppcVar1,*src);
        src = src + 1;
      }
      ppcVar1 = TEScrpHandle;
      _HUnlock(ppcVar1);
      AVar4 = extraout_D0_00;
    }
    else {
      _SysBeep(1);
      AVar4 = extraout_D0;
    }
  }
  else if (WVar2 == kMacAPLFunctionEditor) {
    iVar5 = LMULS(a,0xd2);
    _TEPaste(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar5));
    iVar5 = LMULS(a,0xd2);
    DrawFnLineNumbers(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar5));
    iVar5 = LMULS(a,0xd2);
    pbVar3 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar5 + 0x1c);
    *pbVar3 = *pbVar3 | 0x80;
    AVar4 = extraout_D0_01;
  }
  else if (WVar2 == kMacAPLVariableEditor) {
    iVar5 = LMULS(a,0xd2);
    _TEPaste(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar5));
    iVar5 = LMULS(a,0xd2);
    pbVar3 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar5 + 0x1c);
    *pbVar3 = *pbVar3 | 0x80;
    AVar4 = extraout_D0_02;
  }
  else {
    _SysBeep(1);
    AVar4 = extraout_D0_03;
  }
  return AVar4;
}


// ==== EditClear @ 000d043a  size 214  callers: DoMenuCommand,EditClear

/*  [high; E_ui] */

void __consulair EditClear(void)

{
  byte *pbVar1;
  int iVar2;
  WindowPtr w;
  LONGINT a;
  undefined *frameMarker;
  
  w = _FrontWindow();
  a = _GetWRefCon(w);
  if (w->windowKind == kMacAPLFunctionEditor) {
    iVar2 = LMULS(a,0xd2);
    _TEDelete(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar2));
    iVar2 = LMULS(a,0xd2);
    DrawFnLineNumbers(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar2));
    iVar2 = LMULS(a,0xd2);
    pbVar1 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar2 + 0x1c);
    *pbVar1 = *pbVar1 | 0x80;
  }
  else if (w->windowKind == kMacAPLVariableEditor) {
    iVar2 = LMULS(a,0xd2);
    _TEDelete(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar2));
    iVar2 = LMULS(a,0xd2);
    pbVar1 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar2 + 0x1c);
    *pbVar1 = *pbVar1 | 0x80;
  }
  else {
    _SysBeep(1);
  }
  return;
}


// ==== ShowClipboard @ 000d0510  size 358  callers: DoMenuCommand,ShowClipboard

/*  [high; E_ui] */

void __consulair ShowClipboard(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  Rect RStack_20;
  Rect RStack_18;
  StringHandle ppBStack_10;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  if (gClipWindow == (WindowPtr)0x0) {
    ppBStack_10 = _GetString(0x142);
    _HLock((Handle)ppBStack_10);
    _SetMenuItemText(gMenus[2],8,*ppBStack_10);
    _HUnlock((Handle)ppBStack_10);
    _ReleaseResource((Handle)ppBStack_10);
    gClipWindow = _GetNewWindow(0x145,(void *)0x0,(WindowPtr)0xffffffff);
    gClipWindow->windowKind = kMacAPLClipboard;
    _SetPort(&gClipWindow->port);
    _TextFont(0xf2);
    uVar1 = (gClipWindow->port).portRect.top;
    uVar2 = (gClipWindow->port).portRect.bottom;
    uVar5 = (gClipWindow->port).portRect.right;
    RStack_18.bottom = uVar2 + -0xe;
    RStack_18.right = uVar5 + 1;
    RStack_18.top = uVar1 + -1;
    RStack_18.left = uVar5 + -0xf;
    gClipVScroll = _NewControl(gClipWindow,&RStack_18,&strEmptyP_D07D6,-1,0,0,0x318,0x10,0);
    uVar6 = (gClipWindow->port).portRect.left;
    uVar3 = (gClipWindow->port).portRect.bottom;
    uVar7 = (gClipWindow->port).portRect.right;
    RStack_18.top = uVar3 + -0xf;
    RStack_18.left = uVar6 + -1;
    RStack_18.bottom = uVar3 + 1;
    RStack_18.right = uVar7 + -0xe;
    gClipHScroll = _NewControl(gClipWindow,&RStack_18,&strEmptyP_D07D6,-1,0,0,0x3f0,0x10,0);
    RStack_18.top = (gClipWindow->port).portRect.top;
    RStack_18.left = (gClipWindow->port).portRect.left;
    uVar4 = (gClipWindow->port).portRect.bottom;
    uVar8 = (gClipWindow->port).portRect.right;
    RStack_18.bottom = uVar4 + -0x10;
    RStack_18.right = uVar8 + -0x10;
    RStack_20.bottom = uVar4 + -0x10;
    RStack_20.right = uVar8 + -0x10;
    RStack_20.top = RStack_18.top;
    RStack_20.left = RStack_18.left + 4;
    gClipTE = _TENew(&RStack_20,&RStack_18);
    (*gClipTE)->crOnly = -1;
    UpdateClipboardWindow();
  }
  return;
}


// ==== HideClipboard @ 000d0676  size 88  callers: CloseFrontWindow,DoMenuCommand,HideClipboard

/*  [high; E_ui] */

void __consulair HideClipboard(void)

{
  StringHandle h;
  undefined *frameMarker;
  
  h = _GetString(0x141);
  _HLock((Handle)h);
  _SetMenuItemText(gMenus[2],8,*h);
  _HUnlock((Handle)h);
  _ReleaseResource((Handle)h);
  _DisposeControl(gClipHScroll);
  _DisposeControl(gClipVScroll);
  _TEDispose(gClipTE);
  _DisposeWindow(gClipWindow);
  gClipWindow = (WindowPtr)0x0;
  return;
}


// ==== UpdateClipboardWindow @ 000d06ce  size 260  callers: DoMenuCommand,DoMouseDown,DoOneEvent,DoUpdate,EditCopy,EditCut,HScrollAction,QuadCLIPBOARD_Set,ShowClipboard,UpdateClipboardWindow,VScrollAction

/*  [high; E_ui] */

void __consulair UpdateClipboardWindow(void)

{
  PicPtr pPVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  Handle ppcVar4;
  INTEGER IVar5;
  short sVar6;
  LONGINT LVar7;
  Rect *r;
  LONGINT LStack_18;
  Rect RStack_14;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  if (gClipWindow == (WindowPtr)0x0) {
    return;
  }
  _SetPort(&gClipWindow->port);
  RStack_14.top = (gClipWindow->port).portRect.top;
  RStack_14.left = (gClipWindow->port).portRect.left;
  uVar2 = (gClipWindow->port).portRect.bottom;
  uVar3 = (gClipWindow->port).portRect.right;
  RStack_14.bottom = uVar2 + -0x10;
  RStack_14.right = uVar3 + -0x10;
  _EraseRect(&RStack_14);
  if (gClipboardState == csUnknown) {
    LVar7 = _GetScrap((Handle)gPrivScrap,0x50494354,&LStack_18);
    if (-1 < LVar7) {
      _UnloadScrap();
      gClipboardState = csPicture;
      goto LAB_000d074c;
    }
    TEFromScrapGlue();
    _UnloadScrap();
    gClipboardState = csText;
  }
  else if (gClipboardState == csPicture) {
LAB_000d074c:
    pPVar1 = *gPrivScrap;
    RStack_14.top = (pPVar1->picFrame).top;
    RStack_14.left = (pPVar1->picFrame).left;
    RStack_14.bottom = (pPVar1->picFrame).bottom;
    RStack_14.right = (pPVar1->picFrame).right;
    r = &RStack_14;
    IVar5 = _GetControlValue(gClipHScroll);
    sVar6 = -IVar5;
    IVar5 = _GetControlValue(gClipVScroll);
    _OffsetRect(r,sVar6,-IVar5);
    _DrawPicture(gPrivScrap,&RStack_14);
    _DrawControls(gClipWindow);
    return;
  }
  ppcVar4 = TEScrpHandle;
  _HLock(ppcVar4);
  ppcVar4 = TEScrpHandle;
  sVar6 = TEScrpLength;
  _TESetText(*ppcVar4,(int)sVar6,gClipTE);
  ppcVar4 = TEScrpHandle;
  _HUnlock(ppcVar4);
  _TECalText(gClipTE);
  _TEUpdate(&RStack_14,gClipTE);
  return;
}


