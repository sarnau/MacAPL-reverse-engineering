// ==== DoMenuCommand @ 00040000  size 1110  callers: DoKeyDown,DoMenuCommand,DoMouseDown

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* MENU 317–320 dispatch [high; E_ui] */

APLError __consulair DoMenuCommand(LONGINT lONGINT0)

{
  Size len;
  Byte aBStack_142 [128];
  undefined4 uStack_c2;
  Handle h;
  uint8_t auStack_a2 [32];
  uint8_t auStack_82 [32];
  uint8_t auStack_62 [12];
  undefined4 uStack_56;
  short item;
  Boolean BVar2;
  INTEGER IVar3;
  WindowPtr pWVar1;
  APLError err;
  short menuItem;
  short menuId;
  int menuChoiceArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  err = errNone;
  item = (short)lONGINT0;
  IVar3 = _HiWord(lONGINT0);
  if (lONGINT0 == 0) {
    return errNone;
  }
  _InitCursor();
  if (IVar3 == 0x13d) {
    if (item == 1) {
      h = _GetResource(0x41504c69,0);
      if (h == (Handle)0x0) {
        _SysBeep(1);
      }
      else {
        _HLock(h);
        NumToString();
        NumToString();
        NumToString();
        _HUnlock(h);
        _ReleaseResource(h);
        uStack_c2 = 0x400ee;
        _ParamText(auStack_62,auStack_82,auStack_a2,strEmptyP);
        _Alert(0x13a,(ModalFilterUPP)0x0);
      }
    }
    else if (item == 2) {
      OpenReferenceWindow();
      _UnloadSeg(OpenReferenceWindow);
    }
    else {
      _GetMenuItemText(gMenus[0],item,aBStack_142);
      _OpenDeskAcc(aBStack_142);
    }
  }
  else if (IVar3 == 0x13e) {
    switch(item) {
    case 1:
      err = NewWorkspace();
      _ShowWindow(gTasks[gCurTask].window);
      _UnloadSeg(NewWorkspace);
      break;
    case 2:
      err = MenuOpenWorkspace();
      _UnloadSeg(MenuOpenWorkspace);
      break;
    case 3:
      err = CloseFrontWindow();
      _UnloadSeg(CloseFrontWindow);
      break;
    case 4:
      if (gNoKeyFile == 0) {
        err = (*_jt_JT334)();
        _UnloadSeg(&jt_JT334);
      }
      else {
        err = errNotInRuntime;
      }
      break;
    case 5:
      if (gNoKeyFile == 0) {
        err = (*_jt_JT333)();
        _UnloadSeg(&jt_JT333);
      }
      else {
        err = errNotInRuntime;
      }
      break;
    case 7:
      err = CmdPageSetup();
      _UnloadSeg(CmdPageSetup);
      break;
    case 8:
      err = CmdPageFormat();
      _UnloadSeg(CmdPageFormat);
      break;
    case 9:
      err = CmdPrintText();
      _UnloadSeg(CmdPrintText);
      break;
    case 10:
      err = CmdPrintObjects();
      _UnloadSeg(CmdPrintObjects);
      break;
    case 0xc:
      err = CmdQuit();
      _UnloadSeg(CmdQuit);
    }
  }
  else if (IVar3 == 0x13f) {
    if (item == 8) {
      if (gClipWindow == (WindowPtr)0x0) {
        ShowClipboard();
        _UnloadSeg(ShowClipboard);
      }
      else {
        HideClipboard();
        _UnloadSeg(HideClipboard);
      }
    }
    else if (item == 10) {
      gEventWindow = _FrontWindow();
      if (gEventWindow != (WindowPtr)0x0) {
        _SendBehind(gEventWindow,(WindowPtr)0x0);
      }
    }
    else {
      pWVar1 = _FrontWindow();
      if ((short)pWVar1->windowKind < 0) {
        if (gClipboardState == csText) {
          _ZeroScrap();
          TEToScrapGlue();
          gClipboardState = csUnknown;
        }
        else if (gClipboardState == csPicture) {
          _HLock((Handle)gPrivScrap);
          _ZeroScrap();
          len = _GetHandleSize((Handle)gPrivScrap);
          uStack_56 = 0x4030c;
          _PutScrap(len,0x50494354,(Ptr)*gPrivScrap);
          gClipboardState = csUnknown;
        }
        BVar2 = _SystemEdit(item + -1);
        if (BVar2 != 0) {
          UpdateClipboardWindow();
          goto LAB_0004048e;
        }
      }
      switch(item) {
      case 1:
        EditUndo();
        _UnloadSeg(EditUndo);
        break;
      case 3:
        EditCut();
        _UnloadSeg(EditCut);
        break;
      case 4:
        EditCopy();
        _UnloadSeg(EditCopy);
        break;
      case 5:
        EditPaste();
        _UnloadSeg(EditPaste);
        break;
      case 6:
        EditClear();
        _UnloadSeg(EditClear);
      }
    }
  }
  else if (IVar3 == 0x140) {
    switch(item) {
    case 1:
      if (gTasks[gCurTask].siWindow == (WindowPtr)0x0) {
        ShowSIWindow();
        _UnloadSeg(ShowSIWindow);
      }
      else {
        HideSIWindow();
        _UnloadSeg(HideSIWindow);
      }
      break;
    case 2:
      err = errAttention;
      break;
    case 4:
      CmdEditObject();
      _UnloadSeg(CmdEditObject);
      break;
    case 5:
      CmdCopyObjects();
      _UnloadSeg(CmdCopyObjects);
      break;
    case 6:
      CmdLockObjects();
      _UnloadSeg(CmdLockObjects);
      break;
    case 7:
      CmdHideObjects();
      _UnloadSeg(CmdHideObjects);
      break;
    case 8:
      CmdExpungeObjects();
      _UnloadSeg(CmdExpungeObjects);
    }
  }
LAB_0004048e:
  _HiliteMenu(0);
  return err;
}


// ==== RelayoutWindow @ 0004049a  size 764  callers: DoMouseDown,RelayoutWindow

/* after grow/zoom: controls+TE [high; E_ui] */

void __consulair RelayoutWindow(WindowPtr windowPtr0,int n1)

{
  short sVar1;
  INTEGER IVar2;
  INTEGER IVar3;
  WindowPtr w;
  LONGINT LVar4;
  int dv;
  int dh;
  Rect portRect;
  short editIndex;
  short taskIndex;
  WindowPtr windowArg;
  int sizeArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  _SetPort(&windowPtr0->port);
  portRect.top = (windowPtr0->port).portRect.top;
  portRect.left = (windowPtr0->port).portRect.left;
  portRect.bottom = (windowPtr0->port).portRect.bottom;
  portRect.right = (windowPtr0->port).portRect.right;
  _EraseRect(&portRect);
  _InvalRect(&portRect);
  if (n1 != 0) {
    w = windowPtr0;
    IVar3 = _LoWord(n1);
    IVar2 = _HiWord(n1);
    _SizeWindow(w,IVar3,IVar2,-1);
  }
  portRect.top = (windowPtr0->port).portRect.top;
  portRect.left = (windowPtr0->port).portRect.left;
  portRect.bottom = (windowPtr0->port).portRect.bottom;
  portRect.right = (windowPtr0->port).portRect.right;
  switch(windowPtr0->windowKind) {
  case kMacAPLSession:
    LVar4 = _GetWRefCon(windowPtr0);
    sVar1 = (short)LVar4;
    gTasks[sVar1].flags = gTasks[sVar1].flags & ~TF_ZOOMED;
    PlaceVScrollBar((int)windowPtr0,gTasks[sVar1].vScroll);
    PlaceHScrollBar((int)windowPtr0,gTasks[sVar1].hScroll);
    ResizeTE((int)windowPtr0,gTasks[sVar1].te);
    IVar2 = _GetControlValue(gTasks[sVar1].hScroll);
    IVar3 = _GetControlValue(gTasks[sVar1].vScroll);
    if (-IVar2 != 0 || -IVar3 != 0) {
      _TEScroll(-IVar2,-IVar3,gTasks[sVar1].te);
    }
    break;
  case kMacAPLClipboard:
    gClipFlag = 0;
    PlaceVScrollBar((int)windowPtr0,gClipVScroll);
    PlaceHScrollBar((int)windowPtr0,gClipHScroll);
    ResizeTE((int)windowPtr0,gClipTE);
    IVar2 = _GetControlValue(gClipHScroll);
    IVar3 = _GetControlValue(gClipVScroll);
    if (-IVar2 != 0 || -IVar3 != 0) {
      _TEScroll(-IVar2,-IVar3,gClipTE);
    }
    break;
  case kMacAPLReference:
    PlaceVScrollBar((int)windowPtr0,gRefScroll);
    ResizeTE((int)windowPtr0,gRefTE);
    IVar2 = _GetControlValue(gRefScroll);
    if (-IVar2 != 0) {
      _TEScroll(0,-IVar2,gRefTE);
    }
    break;
  case kMacAPLFunctionEditor:
  case kMacAPLVariableEditor:
    LVar4 = _GetWRefCon(windowPtr0);
    sVar1 = (short)LVar4;
    gEdits[sVar1].flags = gEdits[sVar1].flags & 0xbf;
    PlaceVScrollBar((int)windowPtr0,gEdits[sVar1].vScroll);
    PlaceHScrollBar((int)windowPtr0,gEdits[sVar1].hScroll);
    ResizeTE((int)windowPtr0,gEdits[sVar1].te);
    IVar2 = _GetControlValue(gEdits[sVar1].hScroll);
    IVar3 = _GetControlValue(gEdits[sVar1].vScroll);
    if (-IVar2 != 0 || -IVar3 != 0) {
      _TEScroll(-IVar2,-IVar3,gEdits[sVar1].te);
    }
  }
  _DrawGrowIcon(windowPtr0);
  return;
}


// ==== PlaceVScrollBar @ 000407a2  size 90  callers: RelayoutWindow,ToggleZoom

/*  [high; E_ui] */

void __consulair PlaceVScrollBar(int n0,ControlHandle control1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  Rect portRect;
  WindowPtr windowArg;
  ControlHandle controlArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  uVar1 = *(undefined4 *)(n0 + 0x10);
  uVar2 = *(undefined4 *)(n0 + 0x14);
  _HideControl(control1);
  portRect.right = (INTEGER)uVar2;
  portRect.top = (INTEGER)((uint)uVar1 >> 0x10);
  _MoveControl(control1,portRect.right + -0xf,portRect.top + -1);
  portRect.bottom = (INTEGER)((uint)uVar2 >> 0x10);
  _SizeControl(control1,0x10,(portRect.bottom - portRect.top) + -0xd);
  _ShowControl(control1);
  return;
}


// ==== PlaceHScrollBar @ 000407fc  size 92  callers: RelayoutWindow,ToggleZoom

/*  [high; E_ui] */

void __consulair PlaceHScrollBar(int n0,ControlHandle control1)

{
  Rect portRect;
  WindowPtr windowArg;
  ControlHandle controlArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  _BlockMove((void *)(n0 + 0x10),&portRect,8);
  _HideControl(control1);
  _MoveControl(control1,portRect.left + -1,portRect.bottom + -0xf);
  _SizeControl(control1,(portRect.right - portRect.left) + -0xd,0x10);
  _ShowControl(control1);
  return;
}


// ==== ToggleZoom @ 00040858  size 1340  callers: DoMouseDown,ToggleZoom

/* manual zoom with saved rect [high; E_ui] */

int __consulair ToggleZoom(void)

{
  short sVar1;
  short sVar2;
  INTEGER IVar3;
  INTEGER IVar4;
  Rect portRect;
  int height_or_dv;
  int width_or_dh;
  short editIndex;
  short taskIndex;
  undefined *frameMarker;
  
  _SetPort(&gEventWindow->port);
  taskIndex = 0;
  while( true ) {
    if (3 < taskIndex) {
      editIndex = 0;
      while( true ) {
        if (3 < editIndex) {
          return 0;
        }
        if ((gEdits[editIndex].value != (Handle)0x0) && (gEdits[editIndex].window == gEventWindow))
        break;
        editIndex = editIndex + 1;
      }
      _ShowHide(gEventWindow,0);
      if ((gEdits[editIndex].flags & 0x40) == 0) {
        gEdits[editIndex].zoomLeft = (gEventWindow->port).portRect.left;
        gEdits[editIndex].zoomTop = (gEventWindow->port).portRect.top;
        _LocalToGlobal((Point *)&gEdits[editIndex].zoomTop);
        gEdits[editIndex].zoomHeight =
             (int)(short)((gEventWindow->port).portRect.right - (gEventWindow->port).portRect.left);
        gEdits[editIndex].zoomWidth =
             (int)(short)((gEventWindow->port).portRect.bottom - (gEventWindow->port).portRect.top);
        sVar1 = gZoomRect.right - gZoomRect.left;
        sVar2 = gZoomRect.bottom - gZoomRect.top;
        _MoveWindow(gEventWindow,gZoomRect.left,gZoomRect.top,0);
        _SizeWindow(gEventWindow,sVar1,sVar2,-1);
        gEdits[editIndex].flags = gEdits[editIndex].flags | 0x40;
      }
      else {
        _MoveWindow(gEventWindow,gEdits[editIndex].zoomLeft,gEdits[editIndex].zoomTop,0);
        _SizeWindow(gEventWindow,(INTEGER)gEdits[editIndex].zoomHeight,
                    (INTEGER)gEdits[editIndex].zoomWidth,-1);
        gEdits[editIndex].flags = gEdits[editIndex].flags & 0xbf;
      }
      PlaceHScrollBar((int)gEventWindow,gEdits[editIndex].hScroll);
      PlaceVScrollBar((int)gEventWindow,gEdits[editIndex].vScroll);
      ResizeTE((int)gEventWindow,gEdits[editIndex].te);
      IVar3 = _GetControlValue(gEdits[editIndex].hScroll);
      IVar4 = _GetControlValue(gEdits[editIndex].vScroll);
      if (-IVar3 != 0 || -IVar4 != 0) {
        _TEScroll(-IVar3,-IVar4,gEdits[editIndex].te);
      }
      _ShowHide(gEventWindow,-1);
      return -1;
    }
    if ((gTasks[taskIndex].wsRoot != (WorkspaceHandle)0x0) &&
       (gTasks[taskIndex].window == gEventWindow)) break;
    taskIndex = taskIndex + 1;
  }
  _ShowHide(gEventWindow,0);
  if ((gTasks[taskIndex].flags & TF_ZOOMED) == 0) {
    gTasks[taskIndex].zoomLeft = (gEventWindow->port).portRect.left;
    gTasks[taskIndex].zoomTop = (gEventWindow->port).portRect.top;
    _LocalToGlobal((Point *)&gTasks[taskIndex].zoomTop);
    gTasks[taskIndex].zoomHeight =
         (int)(short)((gEventWindow->port).portRect.right - (gEventWindow->port).portRect.left);
    gTasks[taskIndex].zoomWidth =
         (int)(short)((gEventWindow->port).portRect.bottom - (gEventWindow->port).portRect.top);
    sVar1 = gZoomRect.right - gZoomRect.left;
    sVar2 = gZoomRect.bottom - gZoomRect.top;
    _MoveWindow(gEventWindow,gZoomRect.left,gZoomRect.top,0);
    _SizeWindow(gEventWindow,sVar1,sVar2,-1);
    gTasks[taskIndex].flags = gTasks[taskIndex].flags | TF_ZOOMED;
  }
  else {
    _MoveWindow(gEventWindow,gTasks[taskIndex].zoomLeft,gTasks[taskIndex].zoomTop,0);
    _SizeWindow(gEventWindow,(INTEGER)gTasks[taskIndex].zoomHeight,
                (INTEGER)gTasks[taskIndex].zoomWidth,-1);
    gTasks[taskIndex].flags = gTasks[taskIndex].flags & ~TF_ZOOMED;
  }
  PlaceHScrollBar((int)gEventWindow,gTasks[taskIndex].hScroll);
  PlaceVScrollBar((int)gEventWindow,gTasks[taskIndex].vScroll);
  ResizeTE((int)gEventWindow,gTasks[taskIndex].te);
  IVar3 = _GetControlValue(gTasks[taskIndex].hScroll);
  IVar4 = _GetControlValue(gTasks[taskIndex].vScroll);
  if (-IVar3 != 0 || -IVar4 != 0) {
    _TEScroll(-IVar3,-IVar4,gTasks[taskIndex].te);
  }
  _ShowHide(gEventWindow,-1);
  return -1;
}


// ==== DrawFnLineNumbers @ 00040d94  size 280  callers: DoKeyDown,DoMouseDown,DoUpdate,DrawFnLineNumbers,EditClear,EditCut,EditPaste,VScrollAction

/* ∇ and [n] gutter [high; E_ui] */

void __consulair DrawFnLineNumbers(int *p0)

{
  undefined4 *puVar1;
  short sVar2;
  TEPtr tp;
  Rect box;
  byte numStr [8];
  short y;
  short x;
  short nLines;
  int lineHeight;
  int lineNo;
  TEHandle teArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  box._0_4_ = *(undefined4 *)(*(int *)(*p0 + 0x52) + 0x10);
  box.bottom = (INTEGER)((uint)*(undefined4 *)(*(int *)(*p0 + 0x52) + 0x14) >> 0x10);
  box.bottom = box.bottom + -0xf;
  box.right = box.left + 0x20;
  _EraseRect(&box);
  _ValidRect(&box);
  puVar1 = (undefined4 *)*p0;
  box._0_4_ = *puVar1;
  box._4_4_ = puVar1[1];
  nLines = *(short *)((int)puVar1 + 0x5e);
  if (*(char *)((int)(short)(*(short *)(puVar1 + 0xf) + -1) + **(int **)((int)puVar1 + 0x3e)) ==
      '\r') {
    nLines = nLines + 1;
  }
  sVar2 = *(short *)(puVar1 + 6);
  lineNo = 0;
  y = box.top + -2;
  while( true ) {
    y = sVar2 + y;
    _MoveTo(4,y);
    if (nLines <= lineNo) break;
    if (lineNo == 0) {
      _Move(0x10,0);
      _DrawChar(0xa9);
    }
    else {
      _DrawChar(0x5b);
      NumToString();
      _DrawString(numStr);
      _DrawChar(0x5d);
    }
    lineNo = lineNo + 1;
  }
  _Move(0x10,0);
  _DrawChar(0xa9);
  return;
}


// ==== RectMinusScrollBars @ 00040eac  size 48  callers: NewWindowTE

/* Meant to set *r to w's portRect minus the scroll bars; instead it stores &w->portRect into r's
   own slot and subtracts 15 from that rect's bottom/right, so it shrinks the window's portRect and
   never writes *r (latent: only the unreferenced NewWindowTE calls it) */

void __consulair RectMinusScrollBars(WindowPtr w,Rect *r)

{
  INTEGER *pIVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  pIVar1 = &(w->port).portRect.right;
  *pIVar1 = *pIVar1 + -0xf;
  pIVar1 = &(w->port).portRect.bottom;
  *pIVar1 = *pIVar1 + -0xf;
  return;
}


// ==== NewWindowTE @ 00040edc  size 60  callers: 

/* TENew with view/dest = the window minus scroll bars, dest.left + 4. Unreferenced */

void __consulair NewWindowTE(WindowPtr n0)

{
  Rect viewRect;
  Rect destRect;
  WindowPtr windowArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  RectMinusScrollBars(n0,&viewRect);
  RectMinusScrollBars(n0,&destRect);
  destRect.left = destRect.left + 4;
  _TENew(&destRect,&viewRect);
  return;
}


// ==== ResizeTE @ 00040f18  size 118  callers: RelayoutWindow,ToggleZoom

/*  [high; E_ui] */

void __consulair ResizeTE(int n0,TEHandle tE1)

{
  TEPtr pTVar1;
  INTEGER *pIVar2;
  Rect rect;
  WindowPtr windowArg;
  TEHandle teArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  rect._0_4_ = *(undefined4 *)(n0 + 0x10);
  rect.right = (INTEGER)*(undefined4 *)(n0 + 0x14);
  rect.bottom = (INTEGER)((uint)*(undefined4 *)(n0 + 0x14) >> 0x10);
  pTVar1 = *tE1;
  (pTVar1->viewRect).top = rect.top;
  (pTVar1->viewRect).left = rect.left;
  (pTVar1->viewRect).bottom = rect.bottom + -0xf;
  (pTVar1->viewRect).right = rect.right + -0xf;
  if (*(short *)(n0 + 0x6c) == 0x84) {
    pIVar2 = &((*tE1)->viewRect).left;
    *pIVar2 = *pIVar2 + 0x20;
    rect.left = rect.left + 0x20;
  }
  pTVar1 = *tE1;
  (pTVar1->destRect).top = rect.top;
  (pTVar1->destRect).left = rect.left + 4;
  (pTVar1->destRect).bottom = rect.bottom + -0xf;
  (pTVar1->destRect).right = rect.right + -0xf;
  _TECalText(tE1);
  return;
}


// ==== ReportAPLError @ 00040f8e  size 1734  callers: CmdEditObject,InterpStep,ReportAPLError

/* Report err (InterpStep: gLastError + gErrFrame handle/pos; CmdEditObject: err, 0, 0).
    line and pos are overwritten before use: the line is found again on the exec stack.
    1. Dispose the value stack; quad-EN := err; quad-DM emptied and made the capture target
   (outputMode 6).
    2. Walk the exec stack: pop items below ecImmediate; remember an immediate line; stop at
   quad-input (no line shown).
       At a function line: a locked function is popped (err becomes errDomain unless it is a system
   function) and the
       walk goes on in its caller; otherwise the frame is suspended (pos = -1) and, if the item
   under it is ecCallPending,
       the function's name is used and values above the call's saved depth are disposed. Exec stack
   empty: values cleared.
    3. Message STR# 339[err] (1..36, else 1). Workspace task: message + CR (not for errStopPoint),
   then
       'NAME[n] ' for a function line, else 6 blanks, the line via PrintFunctionLine, CR, and the
   caret under
       column pos when it is 0..99. Other tasks: ShowErrorAlert(message).
    4. quad-DM length = captured bytes - 1 (drops the final CR); output restored.
    5. errAttention: quad-ALX if non-empty, else quad-ELX; other errors: quad-ELX. If set and it
   tokenizes, it is
       pushed as an ecLatent item (also saved in latentItem, TF_LINE_PENDING); else quad-DM is
   displayed.
    gErrorJustReported := $FF. */

void __consulair ReportAPLError(APLError err,APLValueHandle line,int pos)

{
  bool bVar1;
  APLValueHandle ppAVar2;
  APLError AVar3;
  int iVar4;
  Size SVar5;
  APLValueHandle latentExpr;
  APLValueHandle quadVar;
  Handle savedCapture;
  Handle fnName;
  int savedOutputMode;
  int lineNo_or_indent;
  APLError status;
  Str255 lineText;
  APLError errCode;
  APLValueHandle shownLine;
  int caretPos;
  undefined *savedA5;
  undefined *frameMarker;
  
  _HiliteMenu(0);
  _InitCursor();
  do {
    AVar3 = PopAndDispose();
  } while (AVar3 == errNone);
  status = LookupName((HandleVectorHandle)0x0,(char *)strQuadEN,3,&quadVar,(SymbolTableHandle *)0x0,
                      (int *)0x0);
  if (status == errNone) {
    (*quadVar)[1].size = err;
  }
  status = LookupName((HandleVectorHandle)0x0,(char *)strQuadDM,3,&quadVar,(SymbolTableHandle *)0x0,
                      (int *)0x0);
  _SetHandleSize((Handle)quadVar,0x14);
  (*quadVar)->size = 0x14;
  (*quadVar)[1].size = 0;
  savedOutputMode = gTasks[gCurTask].outputMode;
  savedCapture = gTasks[gCurTask].captureHandle;
  gTasks[gCurTask].outputMode = 6;
  gTasks[gCurTask].captureHandle = (Handle)quadVar;
  errCode = err;
LAB_00041066:
  while( true ) {
    fnName = (Handle)0x0;
    caretPos = 0;
    shownLine = (APLValueHandle)0x0;
    lineNo_or_indent = -1;
    while( true ) {
      status = PeekExec(&gCurItem,0);
      ppAVar2 = gCurItem.handle;
      if (status != errNone) goto LAB_00041092;
      if (gCurItem.code == ecImmediate) {
        lineNo_or_indent = -1;
        shownLine = gCurItem.handle;
        caretPos = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo);
      }
      if (gCurItem.code == ecQuadInput) {
        lineNo_or_indent = -1;
        shownLine = (APLValueHandle)0x0;
        caretPos = 0;
        goto LAB_000411f8;
      }
      if (ecImmediate < gCurItem.code) break;
      status = PopExec(&gCurItem);
    }
    if (shownLine != (APLValueHandle)0x0) break;
    caretPos = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo);
    shownLine = gCurItem.handle;
    if (((*gCurItem.handle)->flags & vfLocked) == vfNone) {
      lineNo_or_indent = (int)gCurItem.code;
      break;
    }
    PopExec(&gCurItem);
    if ((*ppAVar2)->sysId == sidNone) {
      errCode = errDomain;
    }
  }
  gCurItem.pos.w.hi = -1;
  gCurItem.pos.w.lo = -1;
  status = PokeExec(&gCurItem,0);
  if ((status != errNone) || (status = PeekExec(&gCurItem,1), status != errNone)) goto LAB_000411f8;
  if (gCurItem.code != ecCallPending) {
    status = PopExec(&gCurItem);
    goto LAB_00041066;
  }
  fnName = (*gCurItem.handle)->name;
  do {
    if (gTasks[gCurTask].valueDepth <= (short)(char)gCurItem.a) break;
    status = PopAndDispose();
  } while (status == errNone);
LAB_000411f8:
  if (((int)errCode < 1) || (0x24 < (int)errCode)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    errCode = errUnexpected;
  }
  GetIndString();
  PtoCStr(lineText);
  if (((*gTasks[gCurTask].wsRoot)->hdr).type == tWorkspace) {
    if (errCode != errStopPoint) {
      iVar4 = CStrLen((char *)lineText);
      PutChars(lineText,iVar4);
      PutChar(tokCR);
    }
    if (lineNo_or_indent < 1) {
      lineText[0] = 0;
    }
    else {
      _HLock(fnName);
      SVar5 = _GetHandleSize(fnName);
      PutChars((TokenByte *)*fnName,SVar5);
      _HUnlock(fnName);
      PutChars(strErrLBracket,2);
      NumToString();
      PutChars(lineText + 1,(int)(short)(char)lineText[0]);
      PutChars(strErrRBracket,2);
      SVar5 = _GetHandleSize(fnName);
      lineText[0] = (char)SVar5 + '\x04' + lineText[0];
    }
    if (shownLine != (APLValueHandle)0x0 && errCode != errStopPoint) {
      if (lineText[0] == 0) {
        PutChars(strSixBlanks,6);
      }
      _HLock((Handle)shownLine);
      iVar4 = ValueCount(shownLine);
      caretPos = PrintFunctionLine((TokenByte *)
                                   ((int)&(*shownLine)[1].size +
                                   (uint)(byte)((*shownLine)->rank << 2)),iVar4,caretPos);
      _HUnlock((Handle)shownLine);
      PutChar(tokCR);
      if ((caretPos < 0) || (99 < caretPos)) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        lineNo_or_indent = (int)(short)(char)lineText[0];
        if (lineNo_or_indent == 0) {
          PutChars(strSixBlanks,6);
        }
        else {
          while (lineNo_or_indent = lineNo_or_indent + -1, lineNo_or_indent != -1) {
            PutChar(tokSpace);
          }
          lineNo_or_indent = -1;
        }
        while (caretPos = caretPos + -1, caretPos != -1) {
          PutChar(tokSpace);
        }
        PutChars(strCaretCR,2);
      }
    }
    gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
  }
  else {
    ShowErrorAlert((char *)lineText);
  }
  SVar5 = _GetHandleSize((Handle)quadVar);
  (*quadVar)->size = SVar5 + -1;
  SVar5 = _GetHandleSize((Handle)quadVar);
  (*quadVar)[1].size = SVar5 + -0x15;
  gTasks[gCurTask].outputMode = savedOutputMode;
  gTasks[gCurTask].captureHandle = savedCapture;
  if (errCode == errAttention) {
    status = LookupName((HandleVectorHandle)0x0,(char *)strQuadALX,4,&latentExpr,
                        (SymbolTableHandle *)0x0,(int *)0x0);
    if ((status == errNone) && (iVar4 = ValueCount(latentExpr), iVar4 == 0)) {
      status = LookupName((HandleVectorHandle)0x0,(char *)strQuadELX,4,&latentExpr,
                          (SymbolTableHandle *)0x0,(int *)0x0);
    }
  }
  else {
    status = LookupName((HandleVectorHandle)0x0,(char *)strQuadELX,4,&latentExpr,
                        (SymbolTableHandle *)0x0,(int *)0x0);
  }
  if ((status == errNone) && (iVar4 = ValueCount(latentExpr), iVar4 != 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    FlushSessionOutput();
    iVar4 = TECurrentColumn(gTasks[gCurTask].te);
    if (iVar4 != 0) {
      PutChar(tokCR);
    }
    PushValue(quadVar);
    DisplayValueLine();
    PopValue(&quadVar);
  }
  else {
    status = TokenizeLine(&latentExpr);
    if (status == errNone) {
      gCurItem.code = ecLatent;
      gCurItem.handle = latentExpr;
      (*latentExpr)->flags =
           (*latentExpr)->flags &
           (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
      _HLock((Handle)latentExpr);
      gCurItem.pos.w.hi = (short)((uint)(*latentExpr)[1].size >> 0x10);
      gCurItem.pos.w.lo = (short)(*latentExpr)[1].size;
      gTasks[gCurTask].lineCur =
           (byte *)((int)&(*latentExpr)[1].size + (uint)(byte)((*latentExpr)->rank << 2));
      gTasks[gCurTask].lineEnd =
           gTasks[gCurTask].lineCur + CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
      gCurItem.a = 0;
      PushExec(&gCurItem);
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
      iVar4 = (int)gCurTask;
      gTasks[iVar4].latentItem.handle = gCurItem.handle;
      *(uint *)&gTasks[iVar4].latentItem.code = CONCAT22(gCurItem.code,gCurItem.pos.w.hi);
      *(uint *)&gTasks[iVar4].latentItem.pos.w.lo =
           CONCAT31(CONCAT21(gCurItem.pos.w.lo,gCurItem.a),gCurItem.b);
      gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_LINE_PENDING;
    }
    else {
      PushValue(quadVar);
      DisplayValueLine();
      PopValue(&quadVar);
    }
  }
  gErrorJustReported = 0xff;
  return;
LAB_00041092:
  do {
    AVar3 = PopAndDispose();
  } while (AVar3 == errNone);
  gTasks[gCurTask].valueDepth = 0;
  goto LAB_000411f8;
}


// ==== ShowErrorAlert @ 00041654  size 88  callers: ReportAPLError

/* ALRT 337 with ^0 = the C string message (converted to Pascal; length sign-extended for BlockMove)
    */

void __consulair ShowErrorAlert(char *message)

{
  int iVar1;
  GrafPtr savedPort;
  Str255 msgP;
  char *messageArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  _GetPort(&savedPort);
  _InitCursor();
  iVar1 = CStrLen(message);
  msgP[0] = (Byte)iVar1;
  _BlockMove(message,msgP + 1,(int)(short)(char)msgP[0]);
  _ParamText(msgP,strEmptyP,strEmptyP,strEmptyP);
  _Alert(0x151,(ModalFilterUPP)0x0);
  _SetPort(savedPort);
  return;
}


// ==== ClearKey1TransFlag @ 000416ac  size 22  callers: ActivateWindow,ClearKey1TransFlag,DoOneEvent,InitApplication

/* byte (Key1Trans)+2 := 0; called at start-up and by DoOneEvent on every event (see
   SetKey1TransFlag) */

void __consulair ClearKey1TransFlag(void)

{
  byte *pbVar1;
  undefined *frameMarker;
  
  pbVar1 = Key1Trans;
  pbVar1[2] = 0;
  return;
}


// ==== ActivateWindow @ 000416c2  size 570  callers: ActivateWindow,DoOneEvent

/*  [high; E_ui] */

void __consulair ActivateWindow(void)

{
  WindowKind WVar1;
  LONGINT LVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 auStack_44 [2];
  undefined1 auStack_42 [36];
  StringHandle itemStr;
  short strId;
  ControlHandle vScroll;
  ControlHandle hScroll;
  TEHandle te;
  undefined *frameMarker;
  
  frameMarker = auStack_42 + 0x3e;
  gEventWindow = (WindowPtr)gEvent.message;
  _SetPort((GrafPtr)gEvent.message);
  ClearKey1TransFlag();
  puVar4 = auStack_44 + -2;
  vScroll = (ControlHandle)0x0;
  hScroll = (ControlHandle)0x0;
  te = (TEHandle)0x0;
  WVar1 = gEventWindow->windowKind;
  if (WVar1 != dialogKind) {
    if (WVar1 == kMacAPLSession) {
      LVar2 = _GetWRefCon(gEventWindow);
      gCurTask = (short)LVar2;
      hScroll = gTasks[gCurTask].hScroll;
      vScroll = gTasks[gCurTask].vScroll;
      te = gTasks[gCurTask].te;
      _EnableItem((MenuHandle)((uint)gMenus[3] >> 0x10),(short)gMenus[3]);
      if (gTasks[gCurTask].siWindow == (WindowPtr)0x0) {
        strId = 0x148;
      }
      else {
        strId = 0x149;
      }
      itemStr = _GetString(strId);
      _HLock((Handle)itemStr);
      _SetMenuItemText(gMenus[3],1,*itemStr);
      _HUnlock((Handle)itemStr);
      _ReleaseResource((Handle)itemStr);
      _DrawMenuBar();
      _DrawGrowIcon(gEventWindow);
      puVar4 = auStack_44;
    }
    else if (WVar1 == kMacAPLClipboard) {
      hScroll = gClipHScroll;
      vScroll = gClipVScroll;
      _DisableItem(gMenus[3],0);
      _DrawMenuBar();
      _DrawGrowIcon(gEventWindow);
      puVar4 = auStack_44 + -2;
    }
    else if (WVar1 == kMacAPLStateIndicator) {
      LVar2 = _GetWRefCon(gEventWindow);
      iVar3 = LMULS(LVar2,0x19a);
      hScroll = *(ControlHandle *)(gTasks[0].wsName + iVar3 + 0x54);
      _EnableItem((MenuHandle)((uint)gMenus[3] >> 0x10),(short)gMenus[3]);
      itemStr = _GetString(0x149);
      _HLock((Handle)itemStr);
      _SetMenuItemText(gMenus[3],1,*itemStr);
      _HUnlock((Handle)itemStr);
      _ReleaseResource((Handle)itemStr);
      _DrawMenuBar();
      puVar4 = auStack_44;
    }
    else if (WVar1 == kMacAPLReference) {
      vScroll = gRefScroll;
      _DisableItem(gMenus[3],0);
      _DrawMenuBar();
      _DrawGrowIcon(gEventWindow);
      puVar4 = auStack_44 + -2;
    }
    else if ((WVar1 == kMacAPLFunctionEditor) || (WVar1 == kMacAPLVariableEditor)) {
      hScroll = gEdits[gCurEdit].hScroll;
      vScroll = gEdits[gCurEdit].vScroll;
      te = gEdits[gCurEdit].te;
      _DisableItem(gMenus[3],0);
      _DrawMenuBar();
      _DrawGrowIcon(gEventWindow);
      puVar4 = auStack_44 + -2;
    }
    else {
      _DisableItem(gMenus[3],0);
      _DrawMenuBar();
      puVar4 = auStack_44 + -2;
    }
  }
  if (te != (TEHandle)0x0) {
    *(TEHandle *)(puVar4 + -4) = te;
    *(undefined4 *)(puVar4 + -8) = 0x418dc;
    _TEActivate(*(TEHandle *)(puVar4 + -4));
  }
  if (vScroll != (ControlHandle)0x0) {
    *(ControlHandle *)(puVar4 + -4) = vScroll;
    *(undefined2 *)(puVar4 + -6) = 0;
    *(undefined4 *)(puVar4 + -10) = 0x418ec;
    _HiliteControl(*(ControlHandle *)(puVar4 + -4),*(INTEGER *)(puVar4 + -6));
  }
  if (hScroll != (ControlHandle)0x0) {
    *(ControlHandle *)(puVar4 + -4) = hScroll;
    *(undefined2 *)(puVar4 + -6) = 0;
    *(undefined4 *)(puVar4 + -10) = 0x418fc;
    _HiliteControl(*(ControlHandle *)(puVar4 + -4),*(INTEGER *)(puVar4 + -6));
  }
  return;
}


// ==== DeactivateWindow @ 00041900  size 422  callers: DeactivateWindow,DoOneEvent

/*  [high; E_ui] */

void __consulair DeactivateWindow(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  WindowKind WVar4;
  int iVar5;
  LONGINT LVar6;
  Rect RStack_20;
  ControlHandle ppCStack_18;
  ControlHandle ppCStack_14;
  TEHandle ppTStack_10;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  gEventWindow = (WindowPtr)gEvent.message;
  _SetPort((GrafPtr)gEvent.message);
  ppCStack_18 = (ControlHandle)0x0;
  ppCStack_14 = (ControlHandle)0x0;
  ppTStack_10 = (TEHandle)0x0;
  WVar4 = gEventWindow->windowKind;
  if (WVar4 != dialogKind) {
    if (WVar4 == kMacAPLSession) {
      LVar6 = _GetWRefCon(gEventWindow);
      gCurTask = (short)LVar6;
      ppCStack_14 = gTasks[gCurTask].hScroll;
      ppCStack_18 = gTasks[gCurTask].vScroll;
      ppTStack_10 = gTasks[gCurTask].te;
      _DrawGrowIcon(gEventWindow);
    }
    else if (WVar4 == kMacAPLClipboard) {
      ppCStack_14 = gClipHScroll;
      ppCStack_18 = gClipVScroll;
      _DrawGrowIcon(gEventWindow);
    }
    else if (WVar4 == kMacAPLStateIndicator) {
      LVar6 = _GetWRefCon(gEventWindow);
      iVar5 = LMULS(LVar6,0x19a);
      ppCStack_14 = *(ControlHandle *)(gTasks[0].wsName + iVar5 + 0x54);
    }
    else if (WVar4 == kMacAPLReference) {
      ppCStack_18 = gRefScroll;
      _DrawGrowIcon(gEventWindow);
      uVar2 = (gEventWindow->port).portRect.left;
      uVar1 = (gEventWindow->port).portRect.bottom;
      uVar3 = (gEventWindow->port).portRect.right;
      RStack_20.top = uVar1 + -0x10;
      RStack_20.left = uVar2;
      RStack_20.bottom = uVar1;
      RStack_20.right = uVar3 + -0x10;
      _EraseRect(&RStack_20);
      _ValidRect(&RStack_20);
    }
    else if ((WVar4 == kMacAPLFunctionEditor) || (WVar4 == kMacAPLVariableEditor)) {
      ppCStack_14 = gEdits[gCurEdit].hScroll;
      ppCStack_18 = gEdits[gCurEdit].vScroll;
      ppTStack_10 = gEdits[gCurEdit].te;
      _DrawGrowIcon(gEventWindow);
    }
  }
  if (ppTStack_10 != (TEHandle)0x0) {
    _TEDeactivate(ppTStack_10);
  }
  if (ppCStack_18 != (ControlHandle)0x0) {
    _HiliteControl(ppCStack_18,0xff);
  }
  if (ppCStack_14 != (ControlHandle)0x0) {
    _HiliteControl(ppCStack_14,0xff);
  }
  return;
}


// ==== CStrLen @ 00041aaa  size 44  callers: CStrLen,DisplayValue,NewValue,ReportAPLError,ShowErrorAlert

/*  [high; E_ui] */

int __consulair CStrLen(char *str0)

{
  int len;
  char *cursor;
  undefined *savedA5;
  undefined *frameMarker;
  
  len = 0;
  cursor = str0;
  while (*cursor != '\0') {
    len = len + 1;
    cursor = cursor + 1;
  }
  return len;
}


// ==== ToUpperASCII @ 00041ad6  size 54  callers: SymTabSearch,ToUpperASCII

/*  [high; E_ui] */

char __consulair ToUpperASCII(char c0)

{
  bool bVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((c0 < 'a') || ('z' < c0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    c0 = c0 + -0x20;
  }
  return c0;
}


