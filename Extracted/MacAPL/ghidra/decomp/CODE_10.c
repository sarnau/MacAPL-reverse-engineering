// ==== InitApplication @ 000a0000  size 960  callers: InitApplication,main

/* Toolbox, menus, key file, Finder docs [high; A_core] */

void __consulair InitApplication(void)

{
  Byte *pBVar1;
  short sVar2;
  Handle ppcVar3;
  undefined3 uVar4;
  int extraout_D1;
  int n1;
  undefined4 extraout_D1_00;
  uint uVar5;
  int extraout_D1_01;
  int extraout_D1_02;
  INTEGER IVar6;
  undefined1 auStack_6a [6];
  undefined2 uStack_64;
  undefined1 auStack_60 [64];
  Ptr pcStack_20;
  int iStack_1c;
  int iStack_18;
  APLError AStack_14;
  StringHandle ppBStack_10;
  undefined *frameMarker;
  
  frameMarker = auStack_60 + 0x5c;
  sVar2 = ROM85;
  if (sVar2 < 1) {
    _NewHandle(0x7fffffff);
  }
  else {
    frameMarker = auStack_60 + 0x5c;
    _MaxApplZone();
  }
  SetWatchCursor();
  _InitMenus();
  _TEInit();
  _InitDialogs((ProcPtr)QuitApp);
  ClearKey1TransFlag();
  gScrapInfo = _InfoScrap();
  if (0xfa < gScrapInfo->scrapSize) {
    _UnloadScrap();
  }
  gClipboardState = csUnknown;
  gPrivScrap = (PicHandle)_NewHandle(0);
  _InitPack(0);
  IVar6 = _OpenResFile((ConstStringPtr)0xa03c4);
  if (IVar6 == -1) {
    gNoKeyFile = -1;
  }
  else {
    gNoKeyFile = 0;
  }
  gMenus[0] = _GetMenu(0x13d);
  _InsertMenu(gMenus[0],0);
  gMenus[1] = _GetMenu(0x13e);
  _InsertMenu(gMenus[1],0);
  gMenus[2] = _GetMenu(0x13f);
  _InsertMenu(gMenus[2],0);
  gMenus[3] = _GetMenu(0x140);
  _InsertMenu(gMenus[3],0);
  if (gNoKeyFile != 0) {
    _DisableItem(gMenus[1],4);
    _DisableItem(gMenus[1],5);
  }
  _AppendResMenu(gMenus[0],0x44525652);
  _DrawMenuBar();
  gPrintRec = (THPrint)_NewHandle(0x78);
  gPrintFlags._0_1_ = gPrintFlags._0_1_ & 0xf7 | 0xf4;
  gListingHeader = _GetString(0x150);
  _DetachResource((Handle)gListingHeader);
  gPrintPortOrVRFlag = (GrafPtr)0x0;
  ppBStack_10 = _GetString(0x141);
  _HLock((Handle)ppBStack_10);
  _SetMenuItemText(gMenus[2],8,*ppBStack_10);
  _HUnlock((Handle)ppBStack_10);
  _ReleaseResource((Handle)ppBStack_10);
  ppBStack_10 = _GetString(0x148);
  _HLock((Handle)ppBStack_10);
  _SetMenuItemText(gMenus[3],1,*ppBStack_10);
  _HUnlock((Handle)ppBStack_10);
  _ReleaseResource((Handle)ppBStack_10);
  gDragRect.top = (gQD->screenBits).bounds.top;
  gDragRect.left = (gQD->screenBits).bounds.left;
  gDragRect.bottom = (gQD->screenBits).bounds.bottom;
  gDragRect.right = (gQD->screenBits).bounds.right;
  gZoomRect.top = gDragRect.top + 0x26;
  gZoomRect.left = gDragRect.left;
  gGrowLimits.top = 0x48;
  gGrowLimits.left = 0x90;
  gGrowLimits.right = gDragRect.right + 0x1b0;
  gGrowLimits.bottom = gDragRect.bottom;
  n1 = extraout_D1;
  gZoomRect._4_4_ = gDragRect._4_4_;
  for (AStack_14 = 0; (int)AStack_14 < 4; AStack_14 = AStack_14 + 1) {
    n1 = LMULS(AStack_14,0x19a);
    *(undefined4 *)((int)(&gTasks[0].windowRecord.port.bkPat + -5) + n1) = 0;
  }
  for (AStack_14 = errNone; (int)AStack_14 < 4; AStack_14 = AStack_14 + errUnexpected) {
    n1 = LMULS(AStack_14,0xd2);
    pBVar1 = gEdits[0].windowRecord.port.bkPat.pat + n1 + -0x24;
    pBVar1[0] = 0;
    pBVar1[1] = 0;
    pBVar1[2] = 0;
    pBVar1[3] = 0;
  }
  gPrevEvent.when = 0;
  ppcVar3 = AppParmHandle;
  _HLock(ppcVar3);
  ppcVar3 = AppParmHandle;
  pcStack_20 = *ppcVar3 + 4;
  iStack_1c = 0;
  ppcVar3 = AppParmHandle;
  iStack_18 = (int)*(short *)(*ppcVar3 + 2);
LAB_000a0268:
  do {
    iStack_18 = iStack_18 + -1;
    if (iStack_18 == -1) {
      ppcVar3 = AppParmHandle;
      _HUnlock(ppcVar3);
      ppcVar3 = AppParmHandle;
      if (*(short *)*ppcVar3 != 0) {
        CmdQuit();
      }
      _UnloadSeg(LoadWorkspaceFile);
      if (iStack_1c == 0) {
        AStack_14 = NewWorkspace();
        _UnloadSeg(NewWorkspace);
        if (AStack_14 != errNone) {
                    /* WARNING: Subroutine does not return */
          _ExitToShell();
        }
        gEventWindow = gTasks[gCurTask].window;
        _ShowWindow(gEventWindow);
        _SelectWindow(gEventWindow);
      }
      return;
    }
    if (*(int *)(pcStack_20 + 2) == 0x41504c77) {
      uStack_64 = *(undefined2 *)pcStack_20;
      _BlockMove(pcStack_20 + 8,auStack_60,0x40);
      AStack_14 = LoadWorkspaceFile(auStack_6a,n1);
      if (AStack_14 != errNone) {
        uVar5 = CONCAT31((int3)((uint)extraout_D1_00 >> 8),pcStack_20[8]) & 0xffffff01;
        uVar4 = (undefined3)(uVar5 >> 8);
        if ((char)uVar5 == '\0') {
          n1 = CONCAT31(uVar4,2);
        }
        else {
          n1 = CONCAT31(uVar4,1);
        }
        pcStack_20 = pcStack_20 + (byte)((char)n1 + pcStack_20[8] + '\b');
        goto LAB_000a0268;
      }
      iStack_1c = iStack_1c + 1;
      pcStack_20[2] = '\0';
      pcStack_20[3] = '\0';
      pcStack_20[4] = '\0';
      pcStack_20[5] = '\0';
      gEventWindow = gTasks[gCurTask].window;
      _ShowWindow(gEventWindow);
      _SelectWindow(gEventWindow);
      ppcVar3 = AppParmHandle;
      n1 = extraout_D1_01;
      if (*(short *)*ppcVar3 != 0) {
        CmdPrintObjects();
        CloseFrontWindow();
        n1 = extraout_D1_02;
      }
    }
    uVar5 = CONCAT31((int3)((uint)n1 >> 8),pcStack_20[8]) & 0xffffff01;
    uVar4 = (undefined3)(uVar5 >> 8);
    if ((char)uVar5 == '\0') {
      n1 = CONCAT31(uVar4,2);
    }
    else {
      n1 = CONCAT31(uVar4,1);
    }
    pcStack_20 = pcStack_20 + (byte)((char)n1 + pcStack_20[8] + '\b');
  } while( true );
}


