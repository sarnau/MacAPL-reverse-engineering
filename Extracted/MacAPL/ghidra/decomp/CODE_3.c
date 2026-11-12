// ==== DoUpdate @ 00030000  size 606  callers: DoOneEvent,DoUpdate

/* Update-event dispatch by window kind [high; A_core] */

void __consulair DoUpdate(void)

{
  APLValue *pAVar1;
  Size SVar2;
  byte bVar3;
  int iVar4;
  BitMap *src_bitmap;
  Handle ppcVar5;
  LONGINT a;
  Rect *pRVar6;
  StringHandle ppBVar7;
  BitMap *pictBits;
  Rect iconRect;
  int refCon_or_len;
  undefined *frameMarker;
  
  gEventWindow = (WindowPtr)gEvent.message;
  _SetPort((GrafPtr)gEvent.message);
  _BeginUpdate(gEventWindow);
  a = _GetWRefCon(gEventWindow);
  switch(gEventWindow->windowKind) {
  case kMacAPLSession:
    pRVar6 = &(gEventWindow->port).portRect;
    iVar4 = LMULS(a,0x19a);
    _TEUpdate(pRVar6,*(TEHandle *)(gTasks[0].wsName + iVar4 + -0x3a));
    _DrawGrowIcon(gEventWindow);
    _DrawControls(gEventWindow);
    break;
  case kMacAPLClipboard:
    UpdateClipboardWindow();
    _DrawGrowIcon(gEventWindow);
    _DrawControls(gEventWindow);
    break;
  case kMacAPLStateIndicator:
    _SetRect(&iconRect,2,4,0x22,0x24);
    pRVar6 = &iconRect;
    ppcVar5 = _GetIcon(0x83);
    _PlotIcon(pRVar6,ppcVar5);
    _OffsetRect(&iconRect,0x78,0);
    pRVar6 = &iconRect;
    ppcVar5 = _GetIcon(0x82);
    _PlotIcon(pRVar6,ppcVar5);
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
    ppBVar7 = _GetString(0x153);
    _DrawString(*ppBVar7);
    _TextFont(0xf2);
    if ((gRefFindStr != (Handle)0x0) && (SVar2 = _GetHandleSize(gRefFindStr), SVar2 != 0)) {
      _HLock(gRefFindStr);
      refCon_or_len._2_2_ = (INTEGER)SVar2;
      _DrawText(*gRefFindStr,0,refCon_or_len._2_2_);
      _HUnlock(gRefFindStr);
    }
    _DrawControls(gEventWindow);
    break;
  case kMacAPLFunctionEditor:
    iVar4 = LMULS(a,0xd2);
    DrawFnLineNumbers(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar4));
  case kMacAPLVariableEditor:
    pRVar6 = &(gEventWindow->port).portRect;
    iVar4 = LMULS(a,0xd2);
    _TEUpdate(pRVar6,*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar4));
    _DrawGrowIcon(gEventWindow);
    _DrawControls(gEventWindow);
    break;
  case kMacAPLPicture:
    _HLock((Handle)gPictBitmap);
    pAVar1 = *gPictBitmap;
    bVar3 = (*gPictBitmap)->rank << 2;
    src_bitmap = (BitMap *)((int)&pAVar1[1].size + (uint)bVar3);
    src_bitmap->baseAddr = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar3);
    _CopyBits(src_bitmap,&(gEventWindow->port).portBits,
              (Rect *)((int)&pAVar1[1].reserved + (uint)bVar3),&(gEventWindow->port).portRect,0,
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
  int iVar9;
  TEPtr pTVar10;
  undefined2 uVar11;
  LONGINT LVar12;
  short sVar13;
  short sVar14;
  INTEGER IVar15;
  undefined2 uVar16;
  ControlHandle hBar;
  ControlHandle vBar;
  int hDelta;
  int index_or_delta;
  Rect view;
  short caretV;
  short caretH;
  short nLines;
  short textLen;
  TEHandle teArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  pTVar10 = *tE0;
  textLen = pTVar10->teLength;
  if (20000 < textLen) {
    _TESetSelect(0,8000,tE0);
    textLen = textLen + -8000;
    _TEDelete(tE0);
    _TESetSelect(32000,32000,tE0);
    pTVar10 = *tE0;
  }
  sVar6 = pTVar10->nLines;
  sVar7 = pTVar10->lineHeight;
  sVar8 = pTVar10->lineStarts[(short)(sVar6 + -1)];
  sVar13 = pTVar10->inPort[1].device;
  if (sVar13 == 0x80) {
    LVar12 = _GetWRefCon((WindowPtr)pTVar10->inPort);
    iVar9 = LMULS(LVar12,0x19a);
    vBar = *(ControlHandle *)(gTasks[0].wsName + iVar9 + 0x5c);
    sVar13 = _GetControlValue(vBar);
    iVar9 = LMULS(LVar12,0x19a);
    hBar = *(ControlHandle *)(gTasks[0].wsName + iVar9 + 0x58);
    sVar14 = _GetControlValue(hBar);
  }
  else {
    if ((sVar13 != 0x84) && (sVar13 != 0x85)) {
      return;
    }
    LVar12 = _GetWRefCon((WindowPtr)pTVar10->inPort);
    iVar9 = LMULS(LVar12,0xd2);
    vBar = *(ControlHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar9 + 0x18);
    sVar13 = _GetControlValue(vBar);
    iVar9 = LMULS(LVar12,0xd2);
    hBar = *(ControlHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar9 + 0x14);
    sVar14 = _GetControlValue(hBar);
  }
  caretH = (textLen - sVar8) * 6 - sVar14;
  caretV = sVar6 * sVar7 - sVar13;
  pGVar3 = pTVar10->inPort;
  uVar1 = (pGVar3->portRect).top;
  uVar4 = (pGVar3->portRect).left;
  uVar2 = (pGVar3->portRect).bottom;
  uVar5 = (pGVar3->portRect).right;
  sVar6 = caretV - (uVar2 + -0x10);
  uVar16 = SUB42(vBar,0);
  uVar11 = (undefined2)((uint)vBar >> 0x10);
  if (sVar6 < 1) {
    if ((short)(caretV - uVar1) < 0) {
      sVar6 = (caretV - uVar1) - pTVar10->lineHeight;
      _TEScroll(0,-sVar6,tE0);
      IVar15 = _GetControlValue(vBar);
      _SetControlValue((ControlHandle)CONCAT22(uVar11,uVar16),sVar6 + IVar15);
    }
  }
  else {
    _TEScroll(0,-sVar6,tE0);
    IVar15 = _GetControlValue(vBar);
    iVar9 = (int)IVar15 + (int)sVar6;
    IVar15 = _GetControlMaximum(vBar);
    index_or_delta._2_2_ = (INTEGER)iVar9;
    if (IVar15 < iVar9) {
      _SetControlMaximum(vBar,index_or_delta._2_2_);
    }
    _SetControlValue(vBar,index_or_delta._2_2_);
  }
  iVar9 = (int)(short)(caretH - (uVar5 + -0x14));
  if (iVar9 < -3) {
    if ((short)(caretH - uVar4) < 0) {
      IVar15 = _GetControlValue(hBar);
      _TEScroll(IVar15,0,tE0);
      _SetControlValue(hBar,0);
    }
  }
  else {
    IVar15 = _GetControlValue(hBar);
    if (caretH < (short)(IVar15 + (pTVar10->destRect).right)) {
      iVar9 = iVar9 + 0x24;
      _TEScroll(-(short)iVar9,0,tE0);
      IVar15 = _GetControlValue(hBar);
      iVar9 = IVar15 + iVar9;
      IVar15 = _GetControlMaximum(hBar);
      if (iVar9 <= IVar15) {
        hDelta._2_2_ = (INTEGER)iVar9;
        _SetControlValue(hBar,hDelta._2_2_);
      }
    }
  }
  return;
}


