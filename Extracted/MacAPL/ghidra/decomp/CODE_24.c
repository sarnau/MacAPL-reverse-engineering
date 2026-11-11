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
  char cVar7;
  undefined4 in_D3;
  short selector;
  undefined4 extraout_D3;
  DialogPtr dp;
  char cStack_c4;
  undefined2 uStack_be;
  byte abStack_ba [64];
  StringHandle ppBStack_7a;
  undefined4 uStack_76;
  OSErr OStack_72;
  ParamBlockRec PStack_70;
  Rect RStack_20;
  Rect aRStack_18 [2];
  undefined *frameMarker;
  
  frameMarker = (undefined *)&aRStack_18[2].bottom;
  if (gRefWindow == (WindowPtr)0x0) {
    ppBStack_7a = _GetString(0x152);
    if (ppBStack_7a == (StringHandle)0x0) {
      AVar6 = errWSFull;
    }
    else {
      while( true ) {
        _HLock((Handle)ppBStack_7a);
        PStack_70.ioParam.ioNamePtr = *ppBStack_7a;
        uStack_76 = *ppBStack_7a + (short)(char)(**ppBStack_7a + 1) +
                    ((uint)(*ppBStack_7a + (short)(char)(**ppBStack_7a + 1)) & 1);
        PStack_70.ioParam.ioVRefNum = *(INTEGER *)uStack_76;
        PStack_70.ioParam.ioVersNum = 0;
        PStack_70.ioParam.ioMisc = (IOMiscType)((uint)PStack_70.ioParam.ioMisc & 0xffff);
        selector = (short)in_D3;
        if ((gEvent.modifiers & optionKey) == 0) {
          OStack_72 = pbCall(&PStack_70,0,0xa00c,selector);
        }
        else {
          gEvent.modifiers = gEvent.modifiers & ~optionKey;
          OStack_72 = ~vTypErr;
        }
        if (OStack_72 == noErr) {
          _HUnlock((Handle)ppBStack_7a);
          uStack_76 = (StringPtr)PStack_70.fileParam.ioFlLgLen;
          if (32000 < PStack_70.fileParam.ioFlLgLen) {
            uStack_76 = (StringPtr)0x7d00;
          }
          ppBStack_7a = (StringHandle)_NewHandle((Size)uStack_76);
          if (ppBStack_7a == (StringHandle)0x0) {
            return errWSFull;
          }
          PStack_70.ioParam.ioPermssn = 1;
          PStack_70.ioParam.ioMisc = (IOMiscType)0x0;
          OStack_72 = pbCall(&PStack_70,0,0xa000,selector);
          if (OStack_72 != noErr) {
            return (int)OStack_72;
          }
          PStack_70.ioParam.ioPosMode = 1;
          PStack_70.ioParam.ioPosOffset = 0;
          OStack_72 = pbCall(&PStack_70,0,0xa044,selector);
          if (OStack_72 == noErr) {
            gRefWindow = _GetNewWindow(0x147,(void *)0x0,(WindowPtr)0xffffffff);
            gRefWindow->windowKind = kMacAPLReference;
            _SetPort(&gRefWindow->port);
            _TextFont(0xf2);
            uVar1 = (gRefWindow->port).portRect.top;
            uVar2 = (gRefWindow->port).portRect.bottom;
            uVar4 = (gRefWindow->port).portRect.right;
            aRStack_18[0].bottom = uVar2 + -0xe;
            aRStack_18[0].right = uVar4 + 1;
            aRStack_18[0].top = uVar1 + -1;
            aRStack_18[0].left = uVar4 + -0xf;
            gRefScroll = _NewControl(gRefWindow,aRStack_18,&strEmptyP_1805EE,-1,0,0,0x240,0x10,0);
            aRStack_18[0].top = (gRefWindow->port).portRect.top;
            aRStack_18[0].left = (gRefWindow->port).portRect.left;
            uVar3 = (gRefWindow->port).portRect.bottom;
            uVar5 = (gRefWindow->port).portRect.right;
            aRStack_18[0].bottom = uVar3 + -0x10;
            aRStack_18[0].right = uVar5 + -0x10;
            RStack_20.bottom = uVar3 + -0x10;
            RStack_20.right = uVar5 + -0x10;
            RStack_20.top = aRStack_18[0].top;
            RStack_20.left = aRStack_18[0].left + 4;
            gRefTE = _TENew(&RStack_20,aRStack_18);
            (*gRefTE)->crOnly = -1;
            _HLock((Handle)ppBStack_7a);
            PStack_70.ioParam.ioBuffer = (Ptr)*ppBStack_7a;
            PStack_70.ioParam.ioReqCount = (LONGINT)uStack_76;
            OStack_72 = pbCall(&PStack_70,0,0xa002,selector);
            _HUnlock((Handle)ppBStack_7a);
            if (OStack_72 == noErr) {
              _DisposeHandle((*gRefTE)->hText);
              (*gRefTE)->hText = (Handle)ppBStack_7a;
              (*gRefTE)->teLength = uStack_76._2_2_;
              _TECalText(gRefTE);
              uStack_76 = (StringPtr)
                          ((int)(*gRefTE)->lineHeight * (int)(short)((*gRefTE)->nLines + -1));
              _SetControlMaximum(gRefScroll,uStack_76._2_2_);
              OStack_72 = noErr;
            }
          }
          pbCall(&PStack_70,0,0xa001,selector);
          return (int)OStack_72;
        }
        uStack_76 = (StringPtr)0x54455854;
        dp = _GetNewDialog(0x157,(void *)0x0,(WindowPtr)0xffffffff);
        _DrawDialog(dp);
        SFGetFile();
        _DisposeDialog(dp);
        if (cStack_c4 == '\0') break;
        PStack_70.ioParam.ioNamePtr = abStack_ba;
        if ((abStack_ba[0] & 1) == 0) {
          cVar7 = '\x04';
        }
        else {
          cVar7 = '\x03';
        }
        uStack_76 = (StringPtr)(int)(short)(char)(cVar7 + abStack_ba[0]);
        _HUnlock((Handle)ppBStack_7a);
        _SetHandleSize((Handle)ppBStack_7a,(Size)uStack_76);
        _HLock((Handle)ppBStack_7a);
        _BlockMove(abStack_ba,*ppBStack_7a,(Size)uStack_76);
        *(undefined2 *)(*ppBStack_7a + (int)uStack_76 + -2) = uStack_be;
        _ChangedResource((Handle)ppBStack_7a);
        _WriteResource((Handle)ppBStack_7a);
        in_D3 = extraout_D3;
      }
      AVar6 = errNone;
    }
  }
  else {
    frameMarker = (undefined *)&aRStack_18[2].bottom;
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

void __consulair ReferenceFindKey(uint n0)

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
  int local_24;
  INTEGER IStack_1e;
  INTEGER IStack_1a;
  Rect RStack_18;
  undefined4 local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = n0;
  puVar6 = (undefined *)((int)register_SP + -4);
  if (gRefFindStr == (Handle)0x0) {
    gRefFindStr = _NewHandle(0);
    gRefFindPos = 0;
    puVar6 = frameMarker;
  }
  frameMarker = puVar6;
  uVar5 = gKeyMap[local_10 & 0xff];
  local_10 = CONCAT31(local_10._0_3_,uVar5);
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
      _PtrAndHand((void *)((int)&local_10 + 3),gRefFindStr,1);
    }
  }
  _SetPort(&gRefWindow->port);
  uVar2 = (gRefWindow->port).portRect.left;
  uVar1 = (gRefWindow->port).portRect.bottom;
  uVar3 = (gRefWindow->port).portRect.right;
  RStack_18.top = uVar1 + -0xe;
  RStack_18.left = uVar2;
  RStack_18.bottom = uVar1;
  RStack_18.right = uVar3 + -0x10;
  _InvalRect(&RStack_18);
  SVar7 = _GetHandleSize(gRefFindStr);
  if (SVar7 != 0) {
    _HLock((Handle)gRefTE);
    _HLock((*gRefTE)->hText);
    _HLock(gRefFindStr);
    sVar4 = (*gRefTE)->nLines;
    local_24 = 0;
    while ((local_24 < sVar4 &&
           (**gRefFindStr != (*(*gRefTE)->hText)[(*gRefTE)->lineStarts[local_24]]))) {
      local_24 = local_24 + 1;
    }
    _HUnlock((Handle)gRefTE);
    _HUnlock((*gRefTE)->hText);
    _HUnlock(gRefFindStr);
    if (sVar4 == local_24) {
      _SysBeep(1);
      local_24 = 0;
    }
    iVar8 = LMULS((int)(*gRefTE)->lineHeight,local_24);
    IVar9 = _GetControlValue(gRefScroll);
    if (IVar9 - iVar8 != 0) {
      IStack_1e = (INTEGER)(IVar9 - iVar8);
      _TEScroll(0,IStack_1e,gRefTE);
      _TECalText(gRefTE);
      IStack_1a = (INTEGER)iVar8;
      _SetControlValue(gRefScroll,IStack_1a);
    }
  }
  return;
}


// ==== MemEqual @ 001805ac  size 66  callers: 

/* -1 when the n bytes at a and b are equal, else 0. Unreferenced */

int __consulair MemEqual(char *str0,char *str1,int n2)

{
  char cVar1;
  char cVar2;
  char *local_18;
  char *local_14;
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  local_18 = str0;
  local_14 = str1;
  local_10 = n2;
  do {
    local_10 = local_10 + -1;
    if (local_10 == -1) {
      return -1;
    }
    cVar1 = *local_18;
    cVar2 = *local_14;
    local_18 = local_18 + 1;
    local_14 = local_14 + 1;
  } while (cVar1 == cVar2);
  return 0;
}


