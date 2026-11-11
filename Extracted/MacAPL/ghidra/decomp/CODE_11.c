// ==== FormatDateTime @ 000b0000  size 122  callers: FormatDateTime,LoadWorkspaceFile,PrintEndPage

/*  [high; E_ui] */

void __consulair FormatDateTime(undefined4 n0,byte *p1)

{
  byte bVar1;
  byte *tail;
  Byte timeStr [80];
  uint secsArg;
  byte *dstArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  IUDateStringGlue();
  bVar1 = *p1;
  p1[bVar1 + 1] = 0x20;
  *p1 = *p1 + 1;
  IUTimeStringGlue();
  _BlockMove(timeStr + 1,p1 + bVar1 + 2,(int)(short)(char)timeStr[0]);
  *p1 = timeStr[0] + *p1;
  return;
}


// ==== ListHasSelection @ 000b007a  size 72  callers: CopyObjectsDlgFilter,EditObjectDlgFilter,ListDialogFilter,ListHasSelection,ObjectListDlgFilter

/*  [high; E_ui] */

int __consulair ListHasSelection(ListHandle list)

{
  short sVar2;
  int iVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  sVar2 = LGetSelectGlue();
  if (sVar2 == 0) {
    sVar2 = LGetSelectGlue();
    if (sVar2 == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = -1;
    }
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}


// ==== CmdPageSetup @ 000b00c2  size 60  callers: CmdPageSetup,DoMenuCommand

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

int __consulair CmdPageSetup(void)

{
  OSErr OVar1;
  undefined *frameMarker;
  
  _InitCursor();
  PrOpen();
  OVar1 = PrintErr;
  if (OVar1 == noErr) {
    PrStlDialogGlue();
  }
  else {
    _Alert(0x15c,(ModalFilterUPP)0x0);
  }
  PrClose();
  OVar1 = PrintErr;
  return (int)OVar1;
}


// ==== CmdPageFormat @ 000b00fe  size 820  callers: CmdPageFormat,DoMenuCommand

/*  [high; E_ui] */

int __consulair CmdPageFormat(void)

{
  ushort newFlags;
  ControlHandle wsNameBox;
  Handle headerItem;
  ControlHandle valuesBox;
  ControlHandle shapeBox;
  ControlHandle newPageBox;
  ControlHandle dateBox;
  ControlHandle pageNumBox;
  Rect itemRect;
  Str255 header;
  short itemType;
  short itemHit;
  DialogPtr dlg;
  undefined *frameMarker;
  
  frameMarker = header + 0x11a;
  dlg = _GetNewDialog(0x156,(void *)0x0,(WindowPtr)0xffffffff);
  _GetDialogItem(dlg,3,&itemType,(Handle *)&shapeBox,&itemRect);
  _GetDialogItem(dlg,4,&itemType,(Handle *)&valuesBox,&itemRect);
  _GetDialogItem(dlg,5,&itemType,(Handle *)&pageNumBox,&itemRect);
  _GetDialogItem(dlg,6,&itemType,(Handle *)&dateBox,&itemRect);
  _GetDialogItem(dlg,7,&itemType,(Handle *)&newPageBox,&itemRect);
  _GetDialogItem(dlg,8,&itemType,(Handle *)&wsNameBox,&itemRect);
  _GetDialogItem(dlg,9,&itemType,&headerItem,&itemRect);
  newFlags = gPrintFlags;
  _SetControlValue(pageNumBox,(short)((gPrintFlags & 0x8000) != 0));
  _SetControlValue(dateBox,(short)((newFlags & 0x1000) != 0));
  _SetControlValue(shapeBox,(short)((newFlags & 0x2000) != 0));
  _SetControlValue(valuesBox,(short)((newFlags & 0x4000) != 0));
  _SetControlValue(newPageBox,(short)((newFlags & 0x800) != 0));
  _SetControlValue(wsNameBox,(short)((newFlags & 0x400) != 0));
  _HLock((Handle)gListingHeader);
  _SetDialogItemText(headerItem,*gListingHeader);
  _HUnlock((Handle)gListingHeader);
  _SelectDialogItemText(dlg,9,0,9999);
  _InitCursor();
  do {
    _ModalDialog((ModalFilterUPP)0x0,&itemHit);
    switch(itemHit) {
    case 1:
      break;
    case 2:
      _DisposeDialog(dlg);
      return 0;
    case 3:
      _SETBITS(&newFlags,0x201,(newFlags & 0x2000) == 0);
      _SetControlValue(shapeBox,(short)((newFlags & 0x2000) != 0));
      itemHit = 0;
      break;
    case 4:
      _SETBITS(&newFlags,0x101,(newFlags & 0x4000) == 0);
      _SetControlValue(valuesBox,(short)((newFlags & 0x4000) != 0));
      itemHit = 0;
      break;
    case 5:
      _SETBITS(&newFlags,1,(newFlags & 0x8000) == 0);
      _SetControlValue(pageNumBox,(short)((newFlags & 0x8000) != 0));
      itemHit = 0;
      break;
    case 6:
      _SETBITS(&newFlags,0x301,(newFlags & 0x1000) == 0);
      _SetControlValue(dateBox,(short)((newFlags & 0x1000) != 0));
      itemHit = 0;
      break;
    case 7:
      _SETBITS(&newFlags,0x401,(newFlags & 0x800) == 0);
      _SetControlValue(newPageBox,(short)((newFlags & 0x800) != 0));
      itemHit = 0;
      break;
    case 8:
      _SETBITS(&newFlags,0x501,(newFlags & 0x400) == 0);
      _SetControlValue(wsNameBox,(short)((newFlags & 0x400) != 0));
      itemHit = 0;
      break;
    default:
      itemHit = 0;
    }
  } while (itemHit == 0);
  _GetDialogItemText(headerItem,header);
  _DisposeDialog(dlg);
  if (itemHit != 2) {
    gPrintFlags = newFlags;
    _PtrToXHand(header,(Handle)gListingHeader,(int)(short)(char)(header[0] + 1));
  }
  return 0;
}


// ==== CmdQuit @ 000b0444  size 178  callers: CmdQuit,DoMenuCommand,InitApplication

/*  [high; E_ui] */

int __consulair CmdQuit(void)

{
  short sVar1;
  Size len;
  WindowPtr local_3c;
  WindowPtr prevFront;
  undefined *frameMarker;
  
  sVar1 = MonkeyLives;
  if (sVar1 < 0) {
    prevFront = (WindowPtr)0xffffffff;
    do {
      local_3c = _FrontWindow();
      if ((local_3c == (WindowPtr)0x0) || (local_3c = _FrontWindow(), local_3c == prevFront)) {
        SetWatchCursor();
        if (gClipboardState == csText) {
          _ZeroScrap();
          TEToScrapGlue();
        }
        else if (gClipboardState == csPicture) {
          _ZeroScrap();
          _HLock((Handle)gPrivScrap);
          len = _GetHandleSize((Handle)gPrivScrap);
          _PutScrap(len,0x50494354,(Ptr)*gPrivScrap);
        }
        NetClose();
        SetKey1TransFlag();
                    /* WARNING: Subroutine does not return */
        _ExitToShell();
      }
      local_3c = _FrontWindow();
      prevFront = local_3c;
      CloseFrontWindow();
    } while (gErrorJustReported == 0);
  }
  return 0;
}


