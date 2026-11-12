// ==== OpenReferenceWindow @ 00180000  size 928  callers: DoMenuCommand,OpenReferenceWindow

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* Load the Reference text file [high; A_core] */

APLError __consulair OpenReferenceWindow(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  APLError AVar6;
  char cVar8;
  OSErr OVar7;
  int newsize;
  undefined4 in_D3;
  short selector;
  undefined4 extraout_D3;
  Handle h;
  StringHandle h_00;
  DialogPtr dp;
  DialogPtr waitDlg;
  Point where;
  SFReply reply;
  StringHandle refPath;
  int len_or_tmp;
  OSErr err;
  ParamBlockRec pb;
  Rect destRect;
  Rect viewRect;
  undefined *frameMarker;
  
  if (gRefWindow == (WindowPtr)0x0) {
    h_00 = _GetString(0x152);
    if (h_00 == (StringHandle)0x0) {
      AVar6 = errWSFull;
    }
    else {
      while( true ) {
        _HLock((Handle)h_00);
        pb.ioParam.ioNamePtr = *h_00;
        pb.ioParam.ioVRefNum =
             *(INTEGER *)
              (*h_00 + (short)(char)(**h_00 + 1) + ((uint)(*h_00 + (short)(char)(**h_00 + 1)) & 1));
        pb.ioParam.ioVersNum = 0;
        pb.ioParam.ioMisc = (IOMiscType)((uint)pb.ioParam.ioMisc & 0xffff);
        selector = (short)in_D3;
        if ((gEvent.modifiers & optionKey) == 0) {
          err = pbCall(&pb,0,0xa00c,selector);
        }
        else {
          gEvent.modifiers = gEvent.modifiers & ~optionKey;
          err = ~vTypErr;
        }
        if (err == noErr) {
          _HUnlock((Handle)h_00);
          len_or_tmp = pb.fileParam.ioFlLgLen;
          if (32000 < pb.fileParam.ioFlLgLen) {
            len_or_tmp = 32000;
          }
          h = _NewHandle(len_or_tmp);
          if (h == (Handle)0x0) {
            return errWSFull;
          }
          pb.ioParam.ioPermssn = 1;
          pb.ioParam.ioMisc = (IOMiscType)0x0;
          OVar7 = pbCall(&pb,0,0xa000,selector);
          if (OVar7 != noErr) {
            return (int)OVar7;
          }
          pb.ioParam.ioPosMode = 1;
          pb.ioParam.ioPosOffset = 0;
          err = pbCall(&pb,0,0xa044,selector);
          if (err == noErr) {
            gRefWindow = _GetNewWindow(0x147,(void *)0x0,(WindowPtr)0xffffffff);
            gRefWindow->windowKind = kMacAPLReference;
            _SetPort(&gRefWindow->port);
            _TextFont(0xf2);
            uVar1 = (gRefWindow->port).portRect.top;
            uVar2 = (gRefWindow->port).portRect.bottom;
            uVar4 = (gRefWindow->port).portRect.right;
            viewRect.bottom = uVar2 + -0xe;
            viewRect.right = uVar4 + 1;
            viewRect.top = uVar1 + -1;
            viewRect.left = uVar4 + -0xf;
            gRefScroll = _NewControl(gRefWindow,&viewRect,&strEmptyP_1805EE,-1,0,0,0x240,0x10,0);
            viewRect.top = (gRefWindow->port).portRect.top;
            viewRect.left = (gRefWindow->port).portRect.left;
            uVar3 = (gRefWindow->port).portRect.bottom;
            uVar5 = (gRefWindow->port).portRect.right;
            viewRect.bottom = uVar3 + -0x10;
            viewRect.right = uVar5 + -0x10;
            destRect.bottom = uVar3 + -0x10;
            destRect.right = uVar5 + -0x10;
            destRect.top = viewRect.top;
            destRect.left = viewRect.left + 4;
            gRefTE = _TENew(&destRect,&viewRect);
            (*gRefTE)->crOnly = -1;
            _HLock(h);
            pb.ioParam.ioBuffer = *h;
            pb.ioParam.ioReqCount = len_or_tmp;
            err = pbCall(&pb,0,0xa002,selector);
            _HUnlock(h);
            if (err == noErr) {
              _DisposeHandle((*gRefTE)->hText);
              (*gRefTE)->hText = h;
              (*gRefTE)->teLength = len_or_tmp._2_2_;
              _TECalText(gRefTE);
              len_or_tmp._2_2_ = (*gRefTE)->lineHeight * ((*gRefTE)->nLines + -1);
              _SetControlMaximum(gRefScroll,len_or_tmp._2_2_);
              err = noErr;
            }
          }
          pbCall(&pb,0,0xa001,selector);
          return (int)err;
        }
        dp = _GetNewDialog(0x157,(void *)0x0,(WindowPtr)0xffffffff);
        _DrawDialog(dp);
        SFGetFile();
        _DisposeDialog(dp);
        if (reply.good == 0) break;
        pb.ioParam.ioNamePtr = reply.fName;
        pb.ioParam.ioVRefNum = reply.vRefNum;
        if ((reply.fName[0] & 1) == 0) {
          cVar8 = '\x04';
        }
        else {
          cVar8 = '\x03';
        }
        newsize = (int)(short)(char)(cVar8 + reply.fName[0]);
        _HUnlock((Handle)h_00);
        _SetHandleSize((Handle)h_00,newsize);
        _HLock((Handle)h_00);
        _BlockMove(reply.fName,*h_00,newsize);
        *(INTEGER *)(*h_00 + newsize + -2) = reply.vRefNum;
        _ChangedResource((Handle)h_00);
        _WriteResource((Handle)h_00);
        in_D3 = extraout_D3;
      }
      AVar6 = errNone;
    }
  }
  else {
    _SelectWindow(gRefWindow);
    AVar6 = errNone;
  }
  return AVar6;
}


// ==== CloseReferenceWindow @ 001803a0  size 34  callers: CloseFrontWindow,CloseReferenceWindow

/* Dispose the window [high; A_core] */

void __consulair CloseReferenceWindow(void)

{
  undefined *frameMarker;
  
  _DisposeControl(gRefScroll);
  _TEDispose(gRefTE);
  _DisposeWindow(gRefWindow);
  gRefWindow = (WindowPtr)0x0;
  return;
}


// ==== ReferenceFindKey @ 001803c2  size 486  callers: DoKeyDown,ReferenceFindKey

/* Single-char find in the Reference [high; A_core] */

int __consulair ReferenceFindKey(uint key)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  short sVar4;
  uchar uVar5;
  undefined *puVar6;
  Size SVar7;
  int iVar8;
  INTEGER IVar9;
  int line;
  int nLines_or_delta;
  int size_or_target;
  Rect findRect;
  int keyArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  keyArg = key;
  puVar6 = (undefined *)((int)register_SP + -4);
  if (gRefFindStr == (Handle)0x0) {
    gRefFindStr = _NewHandle(0);
    gRefFindPos = 0;
    puVar6 = frameMarker;
  }
  frameMarker = puVar6;
  uVar5 = gKeyMap[keyArg & 0xff];
  keyArg = CONCAT31(keyArg._0_3_,uVar5);
  if (uVar5 != '\x03') {
    if (uVar5 == '\b') {
      SVar7 = _GetHandleSize(gRefFindStr);
      if (SVar7 != 0) {
        _SetHandleSize(gRefFindStr,SVar7 + -1);
      }
    }
    else if (uVar5 == '\r') {
      _SetHandleSize(gRefFindStr,0);
    }
    else {
      _SetHandleSize(gRefFindStr,0);
      _PtrAndHand((void *)((int)&keyArg + 3),gRefFindStr,1);
    }
  }
  _SetPort(&gRefWindow->port);
  uVar2 = (gRefWindow->port).portRect.left;
  uVar1 = (gRefWindow->port).portRect.bottom;
  uVar3 = (gRefWindow->port).portRect.right;
  findRect.top = uVar1 + -0xe;
  findRect.left = uVar2;
  findRect.bottom = uVar1;
  findRect.right = uVar3 + -0x10;
  _InvalRect(&findRect);
  SVar7 = _GetHandleSize(gRefFindStr);
  if (SVar7 == 0) {
    iVar8 = 0;
  }
  else {
    _HLock((Handle)gRefTE);
    _HLock((*gRefTE)->hText);
    _HLock(gRefFindStr);
    sVar4 = (*gRefTE)->nLines;
    line = 0;
    while ((line < sVar4 && (**gRefFindStr != (*(*gRefTE)->hText)[(*gRefTE)->lineStarts[line]]))) {
      line = line + 1;
    }
    _HUnlock((Handle)gRefTE);
    _HUnlock((*gRefTE)->hText);
    _HUnlock(gRefFindStr);
    if (sVar4 == line) {
      _SysBeep(1);
      line = 0;
    }
    iVar8 = LMULS((int)(*gRefTE)->lineHeight,line);
    IVar9 = _GetControlValue(gRefScroll);
    if (IVar9 - iVar8 != 0) {
      nLines_or_delta._2_2_ = (INTEGER)(IVar9 - iVar8);
      _TEScroll(0,nLines_or_delta._2_2_,gRefTE);
      _TECalText(gRefTE);
      size_or_target._2_2_ = (INTEGER)iVar8;
      _SetControlValue(gRefScroll,size_or_target._2_2_);
    }
    iVar8 = -1;
  }
  return iVar8;
}


// ==== MemEqual @ 001805ac  size 66  callers: 

/* -1 when the n bytes at a and b are equal, else 0. Unreferenced */

int __consulair MemEqual(char *str0,char *str1,int n2)

{
  char cVar1;
  char cVar2;
  char *a;
  char *b;
  int remaining;
  undefined *savedA5;
  undefined *frameMarker;
  
  a = str0;
  b = str1;
  remaining = n2;
  do {
    remaining = remaining + -1;
    if (remaining == -1) {
      return -1;
    }
    cVar1 = *a;
    cVar2 = *b;
    a = a + 1;
    b = b + 1;
  } while (cVar1 == cVar2);
  return 0;
}


