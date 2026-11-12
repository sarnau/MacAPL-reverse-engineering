// ==== FontLineHeight @ 00070000  size 30  callers: PrintEndPage,PrintPicture,PrintStartPage

/*  [high; E_ui] */

short __consulair FontLineHeight(void)

{
  FontInfo fontInfo;
  undefined *frameMarker;
  
  _GetFontInfo(&fontInfo);
  return fontInfo.leading + fontInfo.descent + fontInfo.ascent;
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

short __consulair PrintEnd(void)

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
  return OVar1;
}


// ==== PrintStartPage @ 000701b6  size 324  callers: CmdPrintObjects,PrintBegin,PrintNewLine,PrintPicture

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

short __consulair PrintStartPage(void)

{
  OSErr OVar1;
  short sVar2;
  INTEGER IVar3;
  OSErr prErr;
  Str255 pageNumStr;
  undefined *frameMarker;
  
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
      _DrawString(pageNumStr);
    }
    _MoveTo(0,0);
    IVar3 = 0;
    sVar2 = FontLineHeight();
    _Move(IVar3,sVar2 + 4);
    _Line((gPrintPortOrVRFlag->portRect).right,0);
    IVar3 = 0;
    sVar2 = FontLineHeight();
    _MoveTo(IVar3,sVar2 * 2 + 4);
    OVar1 = noErr;
  }
  else {
    OVar1 = PrintErr;
    PrClosePageGlue();
    PrCloseDocGlue();
    PrClose();
  }
  return OVar1;
}


// ==== PrintEndPage @ 000702fa  size 248  callers: CmdPrintObjects,PrintEnd,PrintNewLine,PrintPicture

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

short __consulair PrintEndPage(void)

{
  short sVar1;
  OSErr OVar2;
  INTEGER dh;
  OSErr prErr;
  Str255 dateStr;
  undefined *frameMarker;
  
  _MoveTo(0,(gPrintPortOrVRFlag->portRect).bottom + -10);
  dh = 0;
  sVar1 = FontLineHeight();
  _Move(dh,-(sVar1 + 4));
  _Line((gPrintPortOrVRFlag->portRect).right,0);
  if ((gPrintFlags._0_1_ & 0x10) != 0) {
    sVar1 = FontCharWidth();
    _MoveTo((gPrintPortOrVRFlag->portRect).right + sVar1 * -0x14,
            (gPrintPortOrVRFlag->portRect).bottom + -10);
    FormatDateTime(gPrintTime,dateStr);
    _DrawString(dateStr);
  }
  if ((gPrintFlags._0_1_ & 4) != 0) {
    _MoveTo(0,(gPrintPortOrVRFlag->portRect).bottom + -10);
    _DrawText((Ptr)(gTasks[gCurTask].wsName + 1),0,(short)(char)gTasks[gCurTask].wsName[0]);
  }
  PrClosePageGlue();
  OVar2 = PrintErr;
  if (OVar2 == noErr) {
    OVar2 = PrintErr;
  }
  else {
    OVar2 = PrintErr;
    PrCloseDocGlue();
    PrClose();
  }
  return OVar2;
}


// ==== PrintNewLine @ 000703f2  size 92  callers: PrintChar,PrintPicture

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

short __consulair PrintNewLine(void)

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
    OVar1 = noErr;
  }
  return OVar1;
}


// ==== PrintChar @ 0007044e  size 70  callers: PrintBuffer,PrintChar,PutChar

/*  [high; E_ui] */

short __consulair PrintChar(byte c0)

{
  short sVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (c0 == 0xd) {
    sVar1 = PrintNewLine();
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

short __consulair PrintBuffer(char *buf,int offset,int count)

{
  short sVar1;
  short err;
  byte *cursor;
  char *bufArg;
  int offsetArg;
  int remaining;
  undefined *savedA5;
  undefined *frameMarker;
  
  cursor = (byte *)(buf + offset);
  remaining = count;
  do {
    remaining = remaining + -1;
    if (remaining == -1) {
      return 0;
    }
    sVar1 = PrintChar(*cursor);
    cursor = cursor + 1;
  } while (sVar1 == 0);
  return sVar1;
}


// ==== PrintPicture @ 000704ec  size 274  callers: CmdPrintObjects

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [medium; E_ui] */

int __consulair PrintPicture(APLValueHandle value)

{
  APLValue *pAVar1;
  OSErr OVar2;
  ushort uVar3;
  byte bVar4;
  BitMap *src_bitmap;
  UDivResult UVar5;
  Ptr pictPtr;
  Rect dstRect;
  int lines;
  Handle pictArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  uVar3 = FontLineHeight();
  UVar5 = LDIVU((uint)uVar3,(*value)[1].size);
  lines = UVar5.quot + 1;
  if ((int)gLinesPerPage < lines + gPrintLine) {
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
  _HLock((Handle)value);
  pAVar1 = *value;
  bVar4 = (*value)->rank << 2;
  src_bitmap = (BitMap *)((int)&pAVar1[1].size + (uint)bVar4);
  src_bitmap->baseAddr = (Ptr)((int)&pAVar1[1].sysId + (uint)bVar4);
  dstRect._0_4_ = *(undefined4 *)((int)&pAVar1[1].reserved + (uint)bVar4);
  dstRect._4_4_ = *(undefined4 *)((int)&pAVar1[1].name + bVar4 + 2);
  _OffsetRect(&dstRect,8,(gPrintPortOrVRFlag->pnLoc).v + (gPrintPortOrVRFlag->portBits).bounds.top);
  _CopyBits(src_bitmap,&gPrintPortOrVRFlag->portBits,
            (Rect *)((int)&pAVar1[1].reserved + (uint)bVar4),&dstRect,0,(RgnHandle)0x0);
  _HUnlock((Handle)value);
  while (lines = lines + -1, lines != -1) {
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
  short err;
  Handle hText;
  int selLen;
  int selStart;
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
      selStart = 0;
      selLen = (int)(*gScrollTE)->teLength;
    }
    else {
      selStart = (int)(*gScrollTE)->selStart;
      selLen = (*gScrollTE)->selEnd - selStart;
    }
    iVar2 = PrintBegin();
    if ((short)iVar2 == 0) {
      _HLock(h);
      PrintBuffer(*h,selStart,selLen);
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
  int objCount;
  int savedOutputMode;
  Cell cellSize_or_cell;
  ControlHandle okButton;
  uint dim;
  int item_or_err;
  APLValueHandle value;
  Rect bounds_or_textRect;
  Rect itemRect;
  Str255 objName;
  Handle savedCapture;
  StringHandle emptyMsg;
  short itemType_or_cellLen;
  short itemHit_or_cellOffset;
  DialogPtr dlg;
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
    dlg = _GetNewDialog(0x153,(void *)0x0,(WindowPtr)0xffffffff);
    _GetDialogItem(dlg,1,&itemType_or_cellLen,(Handle *)&okButton,&itemRect);
    _HiliteControl(okButton,0xff);
    _SetPort((GrafPtr)dlg);
    _GetDialogItem(dlg,3,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    itemRect.right = itemRect.right + -0xf;
    _SetRect(&bounds_or_textRect,0,0,1,0);
    LNewGlue();
    gDlgList = extraout_A0;
    (*extraout_A0)->selFlags = (*extraout_A0)->selFlags | 0x54;
    _GetDialogItem(dlg,3,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    _InsetRect(&itemRect,-1,-1);
    _FrameRect(&itemRect);
    _GetDialogItem(dlg,1,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    _InsetRect(&itemRect,-4,-4);
    _PenSize(3,3);
    _FrameRoundRect(&itemRect,0x10,0x10);
    _PenNormal();
    _GetDialogItem(dlg,3,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    SetWatchCursor();
    LDelRowGlue();
    LDoDrawGlue();
    iVar1 = FillObjectList(gDlgList,0);
    _UnloadSeg(FillObjectList);
    LDoDrawGlue();
    _InvalRect(&itemRect);
    LDrawGlue();
    LUpdateGlue();
    if (iVar1 == 0) {
      bounds_or_textRect.top = itemRect.top;
      bounds_or_textRect.left = itemRect.left;
      bounds_or_textRect.bottom = itemRect.bottom;
      bounds_or_textRect.right = itemRect.right;
      _InsetRect(&bounds_or_textRect,4,4);
      h = _GetString(0x154);
      _HLock((Handle)h);
      _TETextBox((Ptr)(*h + 1),(LONGINT)*h,&bounds_or_textRect,0);
      _HUnlock((Handle)h);
      _HPurge((Handle)h);
    }
    _InitCursor();
    do {
      _ModalDialog((ModalFilterUPP)&LAB_00070ccc,&itemHit_or_cellOffset);
      if (itemHit_or_cellOffset != 1) {
        if (itemHit_or_cellOffset == 2) {
          LDisposeGlue();
          _DisposeDialog(dlg);
          return 0;
        }
        itemHit_or_cellOffset = 0;
      }
    } while (itemHit_or_cellOffset == 0);
    _HideWindow(&dlg->window);
    item_or_err = 0;
    item_or_err = PrintBegin();
    if (item_or_err == 0) {
      savedOutputMode = gTasks[gCurTask].outputMode;
      savedCapture = gTasks[gCurTask].captureHandle;
      gTasks[gCurTask].outputMode = 7;
      gTasks[gCurTask].captureHandle = (Handle)gPrintPortOrVRFlag;
      sVar2 = LGetSelectGlue();
      if (sVar2 == 0) {
        LGetSelectGlue();
      }
      while( true ) {
        LFindGlue();
        _HLock((Handle)(*gDlgList)->cells);
        item_or_err = LookupName((HandleVectorHandle)0x0,
                                 (char *)(**(*gDlgList)->cells + itemHit_or_cellOffset + 1),
                                 (int)(short)(itemType_or_cellLen + -1),&value,
                                 (SymbolTableHandle *)0x0,(int *)0x0);
        if (item_or_err != errNone) break;
        if ((*value)->sysId != sidNone) {
          CallSystemName(value,0);
        }
        if ((*value)->type != tFunction) {
          PutChars(strCRSixBlanks,7);
          if ((gPrintFlags._0_1_ & 0x20) != 0) {
            PutChar(tokRho);
            PutChars(**(*gDlgList)->cells + itemHit_or_cellOffset,(int)itemType_or_cellLen);
            PutChar(tokCR);
            for (dim = 0; dim < (*value)->rank; dim = dim + 1) {
              NumToString();
              PutChars(objName + 1,(int)(short)(char)objName[0]);
              PutChar(tokSpace);
            }
            PutChars(strCRSixBlanks,7);
          }
          PutChars(**(*gDlgList)->cells + itemHit_or_cellOffset,(int)itemType_or_cellLen);
        }
        _HUnlock((Handle)(*gDlgList)->cells);
        PutChar(tokCR);
        if ((gPrintFlags._0_1_ & 0x40) != 0) {
          if (((*value)->type == tPict) || ((*value)->type == tPictureBits)) {
            item_or_err = PrintPicture(value);
          }
          else {
            item_or_err = PushValue(value);
            item_or_err = DisplayValueLine();
            item_or_err = PopValue(&value);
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
    _DisposeDialog(dlg);
    gTasks[gCurTask].outputMode = savedOutputMode;
    gTasks[gCurTask].captureHandle = savedCapture;
  }
  else {
    _SysBeep(1);
    item_or_err = 1;
  }
  return item_or_err;
}


// ==== ListDialogFilter @ 00070ce4  size 272  callers: 

/*  [high; E_ui] */

short __consulair ListDialogFilter(DialogPtr dialog,EventRecord *event,short *itemHit)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  undefined2 uVar4;
  Boolean BVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  Point where;
  Rect itemRect;
  Handle item;
  short itemType;
  DialogPtr dlgArg;
  EventRecord *eventArg;
  short *itemHitArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  dlgArg = dialog;
  eventArg = event;
  itemHitArg = itemHit;
  if (event->what == mouseDown) {
    where = event->where;
    _GlobalToLocal(&where);
    _GetDialogItem(dlgArg,3,&itemType,&item,&itemRect);
    BVar5 = _PtInRect(where,&itemRect);
    if (BVar5 != 0) {
      LClickGlue();
      _GetDialogItem(dlgArg,1,&itemType,&item,&itemRect);
      uVar4 = (undefined2)((uint)item >> 0x10);
      uVar6 = (undefined1)((uint)item >> 8);
      uVar7 = SUB41(item,0);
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
  else if (event->what == keyDown) {
    uVar1 = event->message & 0xff;
    if (uVar1 != 3) {
      if (uVar1 == 9) {
        *itemHit = 0x28;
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
      *itemHitArg = 0;
    }
    else {
      *itemHitArg = 1;
    }
    return -1;
  }
  return 0;
}


