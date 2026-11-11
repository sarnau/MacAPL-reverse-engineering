// ==== FontLineHeight @ 00070000  size 30  callers: PrintEndPage,PrintPicture,PrintStartPage

/*  [high; E_ui] */

short __consulair FontLineHeight(void)

{
  FontInfo local_14;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  _GetFontInfo(&local_14);
  return local_14.leading + local_14.descent + local_14.ascent;
}


// ==== FontCharWidth @ 0007001e  size 22  callers: PrintEndPage,PrintStartPage

/*  [high; E_ui] */

short __consulair FontCharWidth(void)

{
  FontInfo FStack_14;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  _GetFontInfo(&FStack_14);
  return FStack_14.widMax;
}


// ==== PrinterToPoints @ 00070034  size 32  callers: 

/* x * 72 / 120 (120-dpi units to points). Unreferenced */

int __consulair PrinterToPoints(short w0)

{
  DivResult DVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  DVar1 = LDIVS(0x78,w0 * 0x48);
  return DVar1.quot;
}


// ==== PrintBegin @ 00070054  size 276  callers: CmdPrintObjects,CmdPrintText

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

int __consulair PrintBegin(void)

{
  OSErr OVar1;
  int iVar2;
  GrafPtr p;
  undefined *frameMarker;
  
  gPrintPortOrVRFlag = (GrafPtr)0x0;
  PrOpen();
  OVar1 = PrintErr;
  if (OVar1 == noErr) {
    iVar2 = PrJobDialogGlue();
    if (iVar2 == 0) {
      PrClose();
      iVar2 = 1;
    }
    else {
      OVar1 = PrintErr;
      if (OVar1 == noErr) {
        PrOpenDocGlue();
        OVar1 = PrintErr;
        if (OVar1 == noErr) {
          gPrintPortOrVRFlag = p;
          _SetPort(p);
          _TextFont(0xf2);
          _TextSize(0xc);
          gPrintTime = Time;
          gPrintColumn = 0;
          gPrintLine = 0;
          gPageNo = 0;
          PrintStartPage();
          OVar1 = PrintErr;
          if (OVar1 == noErr) {
            gPrintProgressDlg = _GetNewDialog(0x154,(void *)0x0,(WindowPtr)0xffffffff);
            _DrawDialog(gPrintProgressDlg);
            iVar2 = 0;
          }
          else {
            OVar1 = PrintErr;
            iVar2 = (int)OVar1;
          }
        }
        else {
          OVar1 = PrintErr;
          PrCloseDocGlue();
          PrClose();
          _Alert(0x15c,(ModalFilterUPP)0x0);
          gPrintPortOrVRFlag = (GrafPtr)0x0;
          iVar2 = (int)OVar1;
        }
      }
      else {
        OVar1 = PrintErr;
        PrClose();
        _Alert(0x15c,(ModalFilterUPP)0x0);
        iVar2 = (int)OVar1;
      }
    }
  }
  else {
    OVar1 = PrintErr;
    PrClose();
    _Alert(0x15c,(ModalFilterUPP)0x0);
    iVar2 = (int)OVar1;
  }
  return iVar2;
}


// ==== PrintEnd @ 00070168  size 78  callers: CmdPrintObjects,CmdPrintText

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrintEnd(void)

{
  OSErr OVar1;
  undefined *frameMarker;
  
  PrintEndPage();
  PrCloseDocGlue();
  if (((*gPrintRec)->prJob).bJDocLoop != 0) {
    PrPicFileGlue();
  }
  gPrintPortOrVRFlag = (GrafPtr)0x0;
  PrClose();
  _DisposeDialog(gPrintProgressDlg);
  OVar1 = PrintErr;
  return;
}


// ==== PrintStartPage @ 000701b6  size 324  callers: CmdPrintObjects,PrintBegin,PrintNewLine,PrintPicture

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrintStartPage(void)

{
  OSErr OVar1;
  short sVar2;
  INTEGER IVar3;
  uint8_t auStack_10c [260];
  undefined *frameMarker;
  
  frameMarker = auStack_10c + 0x108;
  PrOpenPageGlue();
  OVar1 = PrintErr;
  if (OVar1 == noErr) {
    _SetPort(gPrintPortOrVRFlag);
    _TextFont(0xf2);
    _TextSize(0xc);
    sVar2 = FontCharWidth();
    gPrintCharsPerLine =
         (short)((gPrintPortOrVRFlag->portRect).right - (gPrintPortOrVRFlag->portRect).left) / sVar2
    ;
    sVar2 = FontLineHeight();
    gLinesPerPage =
         (short)((gPrintPortOrVRFlag->portRect).bottom - (gPrintPortOrVRFlag->portRect).top) /
         (short)(sVar2 + 2) + -4;
    gPageNo = gPageNo + 1;
    gPrintLine = 1;
    gPrintColumn = 1;
    IVar3 = 0;
    sVar2 = FontLineHeight();
    _MoveTo(IVar3,sVar2);
    _HLock((Handle)gListingHeader);
    _DrawString(*gListingHeader);
    _HUnlock((Handle)gListingHeader);
    if ((gPrintFlags._0_1_ & 0x80) != 0) {
      sVar2 = FontCharWidth();
      _MoveTo((gPrintPortOrVRFlag->portRect).right + sVar2 * -8,0);
      IVar3 = 0;
      sVar2 = FontLineHeight();
      _Move(IVar3,sVar2);
      _DrawText("Page",0,4);
      sVar2 = FontCharWidth();
      _Move(sVar2,0);
      NumToString();
      _DrawString(auStack_10c);
    }
    _MoveTo(0,0);
    IVar3 = 0;
    sVar2 = FontLineHeight();
    _Move(IVar3,sVar2 + 4);
    _Line((gPrintPortOrVRFlag->portRect).right,0);
    IVar3 = 0;
    sVar2 = FontLineHeight();
    _MoveTo(IVar3,sVar2 * 2 + 4);
  }
  else {
    OVar1 = PrintErr;
    PrClosePageGlue();
    PrCloseDocGlue();
    PrClose();
  }
  return;
}


// ==== PrintEndPage @ 000702fa  size 248  callers: CmdPrintObjects,PrintEnd,PrintNewLine,PrintPicture

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrintEndPage(void)

{
  OSErr OVar1;
  short sVar2;
  INTEGER dh;
  byte abStack_10c [260];
  undefined *frameMarker;
  
  frameMarker = abStack_10c + 0x108;
  _MoveTo(0,(gPrintPortOrVRFlag->portRect).bottom + -10);
  dh = 0;
  sVar2 = FontLineHeight();
  _Move(dh,-(sVar2 + 4));
  _Line((gPrintPortOrVRFlag->portRect).right,0);
  if ((gPrintFlags._0_1_ & 0x10) != 0) {
    sVar2 = FontCharWidth();
    _MoveTo((gPrintPortOrVRFlag->portRect).right + sVar2 * -0x14,
            (gPrintPortOrVRFlag->portRect).bottom + -10);
    FormatDateTime(gPrintTime,abStack_10c);
    _DrawString(abStack_10c);
  }
  if ((gPrintFlags._0_1_ & 4) != 0) {
    _MoveTo(0,(gPrintPortOrVRFlag->portRect).bottom + -10);
    _DrawText((Ptr)(gTasks[gCurTask].wsName + 1),0,(short)(char)gTasks[gCurTask].wsName[0]);
  }
  PrClosePageGlue();
  OVar1 = PrintErr;
  if (OVar1 == noErr) {
    OVar1 = PrintErr;
  }
  else {
    OVar1 = PrintErr;
    PrCloseDocGlue();
    PrClose();
  }
  return;
}


// ==== PrintNewLine @ 000703f2  size 92  callers: PrintChar,PrintPicture

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrintNewLine(void)

{
  OSErr OVar1;
  undefined *frameMarker;
  
  if (gLinesPerPage < gPrintLine) {
    gPrintLine = gPrintLine + 1;
    PrintEndPage();
    OVar1 = PrintErr;
    if (OVar1 == noErr) {
      PrintStartPage();
      OVar1 = PrintErr;
    }
    else {
      OVar1 = PrintErr;
    }
  }
  else {
    gPrintLine = gPrintLine + 1;
    _Move(-(gPrintPortOrVRFlag->pnLoc).h,0);
    _Move(0,0xe);
    gPrintColumn = 0;
  }
  return;
}


// ==== PrintChar @ 0007044e  size 70  callers: PrintBuffer,PrintChar,PutChar

/*  [high; E_ui] */

short __consulair PrintChar(byte c0)

{
  short extraout_D0w;
  short sVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (c0 == 0xd) {
    PrintNewLine();
    sVar1 = extraout_D0w;
  }
  else {
    _DrawChar((ushort)c0);
    if (gPrintCharsPerLine < gPrintColumn) {
      sVar1 = 0x3f2;
      gPrintColumn = gPrintColumn + 1;
    }
    else {
      sVar1 = 0;
      gPrintColumn = gPrintColumn + 1;
    }
  }
  return sVar1;
}


// ==== PrintBuffer @ 00070494  size 88  callers: CmdPrintText

/*  [high; E_ui] */

short __consulair PrintBuffer(int n0,int n1,int n2)

{
  short sVar1;
  byte *local_1c;
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  local_1c = (byte *)(n1 + n0);
  local_10 = n2;
  do {
    local_10 = local_10 + -1;
    if (local_10 == -1) {
      return 0;
    }
    sVar1 = PrintChar(*local_1c);
    local_1c = local_1c + 1;
  } while (sVar1 == 0);
  return sVar1;
}


// ==== PrintPicture @ 000704ec  size 274  callers: CmdPrintObjects

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [medium; E_ui] */

int __consulair PrintPicture(Handle h0)

{
  Ptr pcVar1;
  OSErr OVar2;
  ushort uVar3;
  byte bVar4;
  UDivResult UVar5;
  Rect local_20;
  int local_18;
  Handle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = h0;
  uVar3 = FontLineHeight();
  UVar5 = LDIVU((uint)uVar3,*(uint *)(*local_10 + 0x10));
  local_18 = UVar5.quot + 1;
  if ((int)gLinesPerPage < local_18 + gPrintLine) {
    PrintEndPage();
    OVar2 = PrintErr;
    if (OVar2 != noErr) {
      OVar2 = PrintErr;
      return (int)OVar2;
    }
    PrintStartPage();
    OVar2 = PrintErr;
    if (OVar2 != noErr) {
      OVar2 = PrintErr;
      return (int)OVar2;
    }
  }
  _HLock(local_10);
  pcVar1 = *local_10;
  bVar4 = (*local_10)[0xd] << 2;
  ((BitMap *)(pcVar1 + bVar4 + 0x10))->baseAddr = pcVar1 + bVar4 + 0x1e;
  local_20._0_4_ = *(undefined4 *)(pcVar1 + bVar4 + 0x16);
  local_20._4_4_ = *(undefined4 *)(pcVar1 + bVar4 + 0x1a);
  _OffsetRect(&local_20,8,(gPrintPortOrVRFlag->pnLoc).v + (gPrintPortOrVRFlag->portBits).bounds.top)
  ;
  _CopyBits((BitMap *)(pcVar1 + bVar4 + 0x10),&gPrintPortOrVRFlag->portBits,
            (Rect *)(pcVar1 + bVar4 + 0x16),&local_20,0,(RgnHandle)0x0);
  _HUnlock(local_10);
  while (local_18 = local_18 + -1, local_18 != -1) {
    PrintNewLine();
  }
  return 0;
}


// ==== CmdPrintText @ 000705fe  size 326  callers: CmdPrintText,DoMenuCommand

/*  [high; E_ui] */

int __consulair CmdPrintText(void)

{
  Handle h;
  short sVar1;
  int iVar2;
  WindowPtr pWVar3;
  LONGINT LVar4;
  int iStack_14;
  int iStack_10;
  undefined *frameMarker;
  
  sVar1 = MonkeyLives;
  if (sVar1 < 0) {
    pWVar3 = _FrontWindow();
    switch(pWVar3->windowKind) {
    case kMacAPLSession:
      pWVar3 = _FrontWindow();
      LVar4 = _GetWRefCon(pWVar3);
      iVar2 = LMULS(LVar4,0x19a);
      gScrollTE = *(TEHandle *)(gTasks[0].wsName + iVar2 + -0x3a);
      break;
    case kMacAPLClipboard:
      gScrollTE = gClipTE;
      break;
    default:
      _SysBeep(1);
      return 0;
    case kMacAPLReference:
      gScrollTE = gRefTE;
      break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
      pWVar3 = _FrontWindow();
      LVar4 = _GetWRefCon(pWVar3);
      iVar2 = LMULS(LVar4,0xd2);
      gScrollTE = *(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar2);
    }
    h = (*gScrollTE)->hText;
    if ((*gScrollTE)->selStart == (*gScrollTE)->selEnd) {
      iStack_10 = 0;
      iStack_14 = (int)(*gScrollTE)->teLength;
    }
    else {
      iStack_10 = (int)(*gScrollTE)->selStart;
      iStack_14 = (*gScrollTE)->selEnd - iStack_10;
    }
    iVar2 = PrintBegin();
    if ((short)iVar2 == 0) {
      _HLock(h);
      PrintBuffer((int)*h,iStack_10,iStack_14);
      _HUnlock(h);
      PrintEnd();
    }
  }
  return 0;
}


// ==== CmdPrintObjects @ 00070756  size 1398  callers: CmdPrintObjects,DoMenuCommand,InitApplication

/*  [high; E_ui] */

int __consulair CmdPrintObjects(void)

{
  int iVar1;
  short sVar2;
  ListHandle extraout_A0;
  WindowPtr pWVar3;
  LONGINT LVar4;
  StringHandle h;
  int iStack_16a;
  ControlHandle appCStack_15a [7];
  uint uStack_13e;
  Handle ppcStack_136;
  APLValueHandle ppAStack_132;
  Rect RStack_12e;
  Rect RStack_126;
  Str255 objName;
  Handle ppcStack_1e;
  short sStack_14;
  INTEGER IStack_12;
  DialogPtr pDStack_10;
  undefined *frameMarker;
  
  frameMarker = objName + 0x11a;
  pWVar3 = _FrontWindow();
  if (pWVar3->windowKind == kMacAPLSession) {
    pWVar3 = _FrontWindow();
    LVar4 = _GetWRefCon(pWVar3);
    gCurTask = (short)LVar4;
    _GetWTitle(gTasks[gCurTask].window,objName);
    _ParamText(objName,(ConstStringPtr)"",(ConstStringPtr)"",(ConstStringPtr)"");
    SetWatchCursor();
    pDStack_10 = _GetNewDialog(0x153,(void *)0x0,(WindowPtr)0xffffffff);
    _GetDialogItem(pDStack_10,1,&sStack_14,(Handle *)appCStack_15a,&RStack_126);
    _HiliteControl(appCStack_15a[0],0xff);
    _SetPort((GrafPtr)pDStack_10);
    _GetDialogItem(pDStack_10,3,&sStack_14,&ppcStack_136,&RStack_126);
    RStack_126.right = RStack_126.right + -0xf;
    _SetRect(&RStack_12e,0,0,1,0);
    LNewGlue();
    gDlgList = extraout_A0;
    (*extraout_A0)->selFlags = (*extraout_A0)->selFlags | 0x54;
    _GetDialogItem(pDStack_10,3,&sStack_14,&ppcStack_136,&RStack_126);
    _InsetRect(&RStack_126,-1,-1);
    _FrameRect(&RStack_126);
    _GetDialogItem(pDStack_10,1,&sStack_14,&ppcStack_136,&RStack_126);
    _InsetRect(&RStack_126,-4,-4);
    _PenSize(3,3);
    _FrameRoundRect(&RStack_126,0x10,0x10);
    _PenNormal();
    _GetDialogItem(pDStack_10,3,&sStack_14,&ppcStack_136,&RStack_126);
    SetWatchCursor();
    LDelRowGlue();
    LDoDrawGlue();
    iVar1 = FillObjectList(gDlgList,0);
    _UnloadSeg(FillObjectList);
    LDoDrawGlue();
    _InvalRect(&RStack_126);
    LDrawGlue();
    LUpdateGlue();
    if (iVar1 == 0) {
      RStack_12e.top = RStack_126.top;
      RStack_12e.left = RStack_126.left;
      RStack_12e.bottom = RStack_126.bottom;
      RStack_12e.right = RStack_126.right;
      _InsetRect(&RStack_12e,4,4);
      h = _GetString(0x154);
      _HLock((Handle)h);
      _TETextBox((Ptr)(*h + 1),(LONGINT)*h,&RStack_12e,0);
      _HUnlock((Handle)h);
      _HPurge((Handle)h);
    }
    _InitCursor();
    do {
      _ModalDialog((ModalFilterUPP)&LAB_00070ccc,&IStack_12);
      if (IStack_12 != 1) {
        if (IStack_12 == 2) {
          LDisposeGlue();
          _DisposeDialog(pDStack_10);
          return 0;
        }
        IStack_12 = 0;
      }
    } while (IStack_12 == 0);
    _HideWindow(&pDStack_10->window);
    ppcStack_136 = (Handle)0x0;
    ppcStack_136 = (Handle)PrintBegin();
    if (ppcStack_136 == (Handle)0x0) {
      iStack_16a = gTasks[gCurTask].outputMode;
      ppcStack_1e = gTasks[gCurTask].captureHandle;
      gTasks[gCurTask].outputMode = 7;
      gTasks[gCurTask].captureHandle = (Handle)gPrintPortOrVRFlag;
      sVar2 = LGetSelectGlue();
      if (sVar2 == 0) {
        LGetSelectGlue();
      }
      while( true ) {
        LFindGlue();
        _HLock((Handle)(*gDlgList)->cells);
        ppcStack_136 = (Handle)LookupName((HandleVectorHandle)0x0,
                                          (char *)(**(*gDlgList)->cells + IStack_12 + 1),
                                          (int)(short)(sStack_14 + -1),&ppAStack_132,
                                          (SymbolTableHandle *)0x0,(int *)0x0);
        if (ppcStack_136 != (Handle)0x0) break;
        if ((*ppAStack_132)->sysId != sidNone) {
          CallSystemName(ppAStack_132,0);
        }
        if ((*ppAStack_132)->type != tFunction) {
          PutChars(strCRSixBlanks,7);
          if ((gPrintFlags._0_1_ & 0x20) != 0) {
            PutChar(tokRho);
            PutChars(**(*gDlgList)->cells + IStack_12,(int)sStack_14);
            PutChar(tokCR);
            for (uStack_13e = 0; uStack_13e < (*ppAStack_132)->rank; uStack_13e = uStack_13e + 1) {
              NumToString();
              PutChars(objName + 1,(int)(short)(char)objName[0]);
              PutChar(tokSpace);
            }
            PutChars(strCRSixBlanks,7);
          }
          PutChars(**(*gDlgList)->cells + IStack_12,(int)sStack_14);
        }
        _HUnlock((Handle)(*gDlgList)->cells);
        PutChar(tokCR);
        if ((gPrintFlags._0_1_ & 0x40) != 0) {
          if (((*ppAStack_132)->type == tPict) || ((*ppAStack_132)->type == tPictureBits)) {
            ppcStack_136 = (Handle)PrintPicture((Handle)ppAStack_132);
          }
          else {
            ppcStack_136 = (Handle)PushValue(ppAStack_132);
            ppcStack_136 = (Handle)DisplayValueLine();
            ppcStack_136 = (Handle)PopValue(&ppAStack_132);
          }
        }
        sVar2 = LNextCellGlue();
        if ((sVar2 == 0) || (sVar2 = LGetSelectGlue(), sVar2 == 0)) goto LAB_00070c8a;
        if ((gPrintFlags._0_1_ & 8) != 0) {
          PrintEndPage();
          PrintStartPage();
        }
      }
      _HUnlock((Handle)(*gDlgList)->cells);
LAB_00070c8a:
      PrintEnd();
    }
    LDisposeGlue();
    _DisposeDialog(pDStack_10);
    gTasks[gCurTask].outputMode = iStack_16a;
    gTasks[gCurTask].captureHandle = ppcStack_1e;
  }
  else {
    _SysBeep(1);
    ppcStack_136 = (Handle)&UNK_00000001;
  }
  return (int)ppcStack_136;
}


// ==== ListDialogFilter @ 00070ce4  size 272  callers: 

/*  [high; E_ui] */

short __consulair ListDialogFilter(DialogPtr dialogPtr0,short *p1,undefined2 *p2)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  undefined2 uVar4;
  Boolean BVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  Point local_2a;
  Rect RStack_26;
  Handle ppcStack_1e;
  INTEGER IStack_1a;
  DialogPtr local_18;
  short *local_14;
  undefined2 *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_18 = dialogPtr0;
  local_14 = p1;
  local_10 = p2;
  if (*p1 == 1) {
    local_2a = *(Point *)(p1 + 5);
    _GlobalToLocal(&local_2a);
    _GetDialogItem(local_18,3,&IStack_1a,&ppcStack_1e,&RStack_26);
    BVar5 = _PtInRect(local_2a,&RStack_26);
    if (BVar5 != 0) {
      LClickGlue();
      _GetDialogItem(local_18,1,&IStack_1a,&ppcStack_1e,&RStack_26);
      uVar4 = (undefined2)((uint)ppcStack_1e >> 0x10);
      uVar6 = (undefined1)((uint)ppcStack_1e >> 8);
      uVar7 = SUB41(ppcStack_1e,0);
      iVar2 = ListHasSelection(gDlgList);
      if (iVar2 == 0) {
        cVar3 = -1;
      }
      else {
        cVar3 = '\0';
      }
      _HiliteControl((ControlHandle)CONCAT31(CONCAT21(uVar4,uVar6),uVar7),(short)cVar3);
    }
  }
  else if (*p1 == 3) {
    uVar1 = *(uint *)(p1 + 1) & 0xff;
    if (uVar1 != 3) {
      if (uVar1 == 9) {
        *p2 = 0x28;
        return -1;
      }
      if (uVar1 != 0xd) {
        return 0;
      }
    }
    frameMarker = (undefined *)((int)register_SP + -4);
    iVar2 = ListHasSelection(gDlgList);
    if (iVar2 == 0) {
      _SysBeep(1);
      *local_10 = 0;
    }
    else {
      *local_10 = 1;
    }
    return -1;
  }
  return 0;
}


