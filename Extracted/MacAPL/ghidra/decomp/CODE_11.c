// ==== FormatDateTime @ 000b0000  size 122  callers: FormatDateTime,LoadWorkspaceFile,PrintEndPage

/*  [high; E_ui] */

void __consulair FormatDateTime(undefined4 n0,byte *p1)

{
  byte *dst;
  char local_64;
  undefined1 auStack_63 [79];
  undefined4 local_14;
  byte *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_63 + 0x5f;
  savedA5 = &A5;
  local_14 = n0;
  local_10 = p1;
  IUDateStringGlue();
  dst = local_10 + *local_10 + 2;
  local_10[*local_10 + 1] = 0x20;
  *local_10 = *local_10 + 1;
  IUTimeStringGlue();
  _BlockMove(auStack_63,dst,(int)(short)local_64);
  *local_10 = local_64 + *local_10;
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
  ushort auStack_178 [15];
  ControlHandle appCStack_15a [2];
  Handle ppcStack_152;
  ControlHandle ppCStack_14e;
  ControlHandle ppCStack_14a;
  ControlHandle ppCStack_146;
  ControlHandle ppCStack_142;
  ControlHandle appCStack_13e [6];
  Rect RStack_126;
  Byte aBStack_11e [266];
  INTEGER IStack_14;
  INTEGER IStack_12;
  DialogPtr pDStack_10;
  undefined *frameMarker;
  
  frameMarker = aBStack_11e + 0x11a;
  pDStack_10 = _GetNewDialog(0x156,(void *)0x0,(WindowPtr)0xffffffff);
  _GetDialogItem(pDStack_10,3,&IStack_14,(Handle *)&ppCStack_14a,&RStack_126);
  _GetDialogItem(pDStack_10,4,&IStack_14,(Handle *)&ppCStack_14e,&RStack_126);
  _GetDialogItem(pDStack_10,5,&IStack_14,(Handle *)appCStack_13e,&RStack_126);
  _GetDialogItem(pDStack_10,6,&IStack_14,(Handle *)&ppCStack_142,&RStack_126);
  _GetDialogItem(pDStack_10,7,&IStack_14,(Handle *)&ppCStack_146,&RStack_126);
  _GetDialogItem(pDStack_10,8,&IStack_14,(Handle *)appCStack_15a,&RStack_126);
  _GetDialogItem(pDStack_10,9,&IStack_14,&ppcStack_152,&RStack_126);
  auStack_178[0] = gPrintFlags;
  _SetControlValue(appCStack_13e[0],(short)((gPrintFlags & 0x8000) != 0));
  _SetControlValue(ppCStack_142,(short)((auStack_178[0] & 0x1000) != 0));
  _SetControlValue(ppCStack_14a,(short)((auStack_178[0] & 0x2000) != 0));
  _SetControlValue(ppCStack_14e,(short)((auStack_178[0] & 0x4000) != 0));
  _SetControlValue(ppCStack_146,(short)((auStack_178[0] & 0x800) != 0));
  _SetControlValue(appCStack_15a[0],(short)((auStack_178[0] & 0x400) != 0));
  _HLock((Handle)gListingHeader);
  _SetDialogItemText(ppcStack_152,*gListingHeader);
  _HUnlock((Handle)gListingHeader);
  _SelectDialogItemText(pDStack_10,9,0,9999);
  _InitCursor();
  do {
    _ModalDialog((ModalFilterUPP)0x0,&IStack_12);
    switch(IStack_12) {
    case 1:
      break;
    case 2:
      _DisposeDialog(pDStack_10);
      return 0;
    case 3:
      _SETBITS(auStack_178,0x201,(auStack_178[0] & 0x2000) == 0);
      _SetControlValue(ppCStack_14a,(short)((auStack_178[0] & 0x2000) != 0));
      IStack_12 = 0;
      break;
    case 4:
      _SETBITS(auStack_178,0x101,(auStack_178[0] & 0x4000) == 0);
      _SetControlValue(ppCStack_14e,(short)((auStack_178[0] & 0x4000) != 0));
      IStack_12 = 0;
      break;
    case 5:
      _SETBITS(auStack_178,1,(auStack_178[0] & 0x8000) == 0);
      _SetControlValue(appCStack_13e[0],(short)((auStack_178[0] & 0x8000) != 0));
      IStack_12 = 0;
      break;
    case 6:
      _SETBITS(auStack_178,0x301,(auStack_178[0] & 0x1000) == 0);
      _SetControlValue(ppCStack_142,(short)((auStack_178[0] & 0x1000) != 0));
      IStack_12 = 0;
      break;
    case 7:
      _SETBITS(auStack_178,0x401,(auStack_178[0] & 0x800) == 0);
      _SetControlValue(ppCStack_146,(short)((auStack_178[0] & 0x800) != 0));
      IStack_12 = 0;
      break;
    case 8:
      _SETBITS(auStack_178,0x501,(auStack_178[0] & 0x400) == 0);
      _SetControlValue(appCStack_15a[0],(short)((auStack_178[0] & 0x400) != 0));
      IStack_12 = 0;
      break;
    default:
      IStack_12 = 0;
    }
  } while (IStack_12 == 0);
  _GetDialogItemText(ppcStack_152,aBStack_11e);
  _DisposeDialog(pDStack_10);
  if (IStack_12 != 2) {
    gPrintFlags = auStack_178[0];
    _PtrToXHand(aBStack_11e,(Handle)gListingHeader,(int)(short)(char)(aBStack_11e[0] + 1));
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
  WindowPtr local_10;
  undefined *frameMarker;
  
  sVar1 = MonkeyLives;
  if (sVar1 < 0) {
    local_10 = (WindowPtr)0xffffffff;
    do {
      local_3c = _FrontWindow();
      if ((local_3c == (WindowPtr)0x0) || (local_3c = _FrontWindow(), local_3c == local_10)) {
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
      local_10 = local_3c;
      CloseFrontWindow();
    } while (gErrorJustReported == 0);
  }
  return 0;
}


