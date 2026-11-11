// ==== DoUpdate @ 00030000  size 606  callers: DoOneEvent,DoUpdate

/* Update-event dispatch by window kind [high; A_core] */

void __consulair DoUpdate(void)

{
  APLValue *pAVar1;
  byte bVar2;
  int iVar3;
  BitMap *src_bitmap;
  Handle ppcVar4;
  Rect *pRVar5;
  StringHandle ppBVar6;
  Rect RStack_18;
  undefined4 uStack_10;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  gEventWindow = (WindowPtr)gEvent.message;
  _SetPort((GrafPtr)gEvent.message);
  _BeginUpdate(gEventWindow);
  uStack_10 = _GetWRefCon(gEventWindow);
  switch(gEventWindow->windowKind) {
  case kMacAPLSession:
    pRVar5 = &(gEventWindow->port).portRect;
    iVar3 = LMULS(uStack_10,0x19a);
    _TEUpdate(pRVar5,*(TEHandle *)(gTasks[0].wsName + iVar3 + -0x3a));
    _DrawGrowIcon(gEventWindow);
    _DrawControls(gEventWindow);
    break;
  case kMacAPLClipboard:
    UpdateClipboardWindow();
    _DrawGrowIcon(gEventWindow);
    _DrawControls(gEventWindow);
    break;
  case kMacAPLStateIndicator:
    _SetRect(&RStack_18,2,4,0x22,0x24);
    pRVar5 = &RStack_18;
    ppcVar4 = _GetIcon(0x83);
    _PlotIcon(pRVar5,ppcVar4);
    _OffsetRect(&RStack_18,0x78,0);
    pRVar5 = &RStack_18;
    ppcVar4 = _GetIcon(0x82);
    _PlotIcon(pRVar5,ppcVar4);
    _MoveTo(0,0xe);
    _Line(600,0);
    UpdateSIWindow(gEventWindow);
    _UnloadSeg(UpdateSIWindow);
    _DrawControls(gEventWindow);
    break;
  case kMacAPLReference:
    _EraseRect(&(gEventWindow->port).portRect);
    _TEUpdate(&(gEventWindow->port).portRect,gRefTE);
    _DrawGrowIcon(gEventWindow);
    _MoveTo(4,(gEventWindow->port).portRect.bottom + -3);
    _TextFont(0);
    ppBVar6 = _GetString(0x153);
    _DrawString(*ppBVar6);
    _TextFont(0xf2);
    if ((gRefFindStr != (Handle)0x0) && (uStack_10 = _GetHandleSize(gRefFindStr), uStack_10 != 0)) {
      _HLock(gRefFindStr);
      _DrawText(*gRefFindStr,0,uStack_10._2_2_);
      _HUnlock(gRefFindStr);
    }
    _DrawControls(gEventWindow);
    break;
  case kMacAPLFunctionEditor:
    iVar3 = LMULS(uStack_10,0xd2);
    DrawFnLineNumbers(*(int **)((int)(&gEdits[0].windowRecord + 1) + iVar3));
  case kMacAPLVariableEditor:
    pRVar5 = &(gEventWindow->port).portRect;
    iVar3 = LMULS(uStack_10,0xd2);
    _TEUpdate(pRVar5,*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
    _DrawGrowIcon(gEventWindow);
    _DrawControls(gEventWindow);
    break;
  case kMacAPLPicture:
    _HLock((Handle)gPictBitmap);
    pAVar1 = *gPictBitmap;
    bVar2 = (*gPictBitmap)->rank << 2;
    src_bitmap = (BitMap *)((int)&pAVar1[1].size + (uint)bVar2);
    src_bitmap->baseAddr = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar2);
    _CopyBits(src_bitmap,&(gEventWindow->port).portBits,
              (Rect *)((int)&pAVar1[1].reserved + (uint)bVar2),&(gEventWindow->port).portRect,0,
              (RgnHandle)0x0);
    _HUnlock((Handle)gPictBitmap);
  }
  _DrawControls(gEventWindow);
  _EndUpdate(gEventWindow);
  return;
}


// ==== DoDiskEvent @ 00030270  size 2  callers: DoDiskEvent,DoOneEvent

/* diskEvt handler (DoOneEvent): empty - no DIBadMount for unreadable disks */

void __consulair DoDiskEvent(void)

{
  return;
}


// ==== DoDriverEvent @ 00030272  size 2  callers: DoDriverEvent,DoOneEvent

/* driverEvt handler (DoOneEvent): empty */

void __consulair DoDriverEvent(void)

{
  return;
}


// ==== TEShowCaret @ 00030274  size 848  callers: FlushSessionOutput,TEShowCaret

/* Trim log above 20000 chars, scroll to caret, update bars [high; A_core] */

void __consulair TEShowCaret(TEHandle tE0)

{
  undefined2 uVar1;
  undefined2 uVar2;
  GrafPtr pGVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  int iVar10;
  TEPtr pTVar11;
  undefined2 uVar12;
  LONGINT LVar13;
  INTEGER IVar14;
  undefined2 uVar15;
  ControlHandle ppCStack_32;
  ControlHandle ppCStack_2e;
  INTEGER IStack_28;
  INTEGER IStack_24;
  short sStack_22;
  short sStack_20;
  short sStack_1e;
  short sStack_1c;
  short local_1a;
  short local_18;
  short local_12;
  undefined *savedA5;
  undefined *frameMarker;
  
  pTVar11 = *tE0;
  local_12 = pTVar11->teLength;
  if (20000 < local_12) {
    _TESetSelect(0,8000,tE0);
    local_12 = local_12 + -8000;
    _TEDelete(tE0);
    _TESetSelect(32000,32000,tE0);
    pTVar11 = *tE0;
  }
  sVar6 = pTVar11->nLines;
  sVar7 = pTVar11->lineHeight;
  sVar8 = pTVar11->lineStarts[(short)(sVar6 + -1)];
  sVar9 = pTVar11->inPort[1].device;
  if (sVar9 == 0x80) {
    LVar13 = _GetWRefCon((WindowPtr)pTVar11->inPort);
    iVar10 = LMULS(LVar13,0x19a);
    ppCStack_2e = *(ControlHandle *)(gTasks[0].wsName + iVar10 + 0x5c);
    local_1a = _GetControlValue(ppCStack_2e);
    iVar10 = LMULS(LVar13,0x19a);
    ppCStack_32 = *(ControlHandle *)(gTasks[0].wsName + iVar10 + 0x58);
    local_18 = _GetControlValue(ppCStack_32);
  }
  else {
    if ((sVar9 != 0x84) && (sVar9 != 0x85)) {
      return;
    }
    LVar13 = _GetWRefCon((WindowPtr)pTVar11->inPort);
    iVar10 = LMULS(LVar13,0xd2);
    ppCStack_2e = *(ControlHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar10 + 0x18);
    local_1a = _GetControlValue(ppCStack_2e);
    iVar10 = LMULS(LVar13,0xd2);
    ppCStack_32 = *(ControlHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar10 + 0x14);
    local_18 = _GetControlValue(ppCStack_32);
  }
  local_18 = (local_12 - sVar8) * 6 - local_18;
  local_1a = sVar6 * sVar7 - local_1a;
  pGVar3 = pTVar11->inPort;
  uVar1 = (pGVar3->portRect).top;
  uVar4 = (pGVar3->portRect).left;
  uVar2 = (pGVar3->portRect).bottom;
  uVar5 = (pGVar3->portRect).right;
  sVar6 = local_1a - (uVar2 + -0x10);
  uVar15 = SUB42(ppCStack_2e,0);
  uVar12 = (undefined2)((uint)ppCStack_2e >> 0x10);
  if (sVar6 < 1) {
    if ((short)(local_1a - uVar1) < 0) {
      sVar6 = (local_1a - uVar1) - pTVar11->lineHeight;
      _TEScroll(0,-sVar6,tE0);
      IVar14 = _GetControlValue(ppCStack_2e);
      _SetControlValue((ControlHandle)CONCAT22(uVar12,uVar15),sVar6 + IVar14);
    }
  }
  else {
    _TEScroll(0,-sVar6,tE0);
    IVar14 = _GetControlValue(ppCStack_2e);
    iVar10 = (int)IVar14 + (int)sVar6;
    IVar14 = _GetControlMaximum(ppCStack_2e);
    IStack_24 = (INTEGER)iVar10;
    if (IVar14 < iVar10) {
      _SetControlMaximum(ppCStack_2e,IStack_24);
    }
    _SetControlValue(ppCStack_2e,IStack_24);
  }
  iVar10 = (int)(short)(local_18 - (uVar5 + -0x14));
  if (iVar10 < -3) {
    if ((short)(local_18 - uVar4) < 0) {
      IVar14 = _GetControlValue(ppCStack_32);
      _TEScroll(IVar14,0,tE0);
      _SetControlValue(ppCStack_32,0);
    }
  }
  else {
    IVar14 = _GetControlValue(ppCStack_32);
    if (local_18 < (short)(IVar14 + (pTVar11->destRect).right)) {
      iVar10 = iVar10 + 0x24;
      _TEScroll(-(short)iVar10,0,tE0);
      IVar14 = _GetControlValue(ppCStack_32);
      iVar10 = IVar14 + iVar10;
      IVar14 = _GetControlMaximum(ppCStack_32);
      if (iVar10 <= IVar14) {
        IStack_28 = (INTEGER)iVar10;
        _SetControlValue(ppCStack_32,IStack_28);
      }
    }
  }
  return;
}


