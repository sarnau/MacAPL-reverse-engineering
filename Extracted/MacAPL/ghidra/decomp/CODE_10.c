// ==== InitApplication @ 000a0000  size 960  callers: InitApplication,main

/* Toolbox, menus, key file, Finder docs [high; A_core] */

void __consulair InitApplication(void)

{
  Byte *pBVar1;
  short sVar2;
  Handle ppcVar3;
  APLError AVar4;
  undefined3 uVar5;
  int extraout_D1;
  int runLX;
  undefined4 extraout_D1_00;
  uint uVar6;
  int extraout_D1_01;
  int extraout_D1_02;
  INTEGER IVar8;
  StringHandle ppBVar7;
  SFReply reply;
  Ptr fileEntry;
  int opened;
  int filesLeft;
  int i_or_err;
  StringHandle menuStr;
  undefined *frameMarker;
  
  sVar2 = ROM85;
  if (sVar2 < 1) {
    _NewHandle(0x7fffffff);
  }
  else {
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
  IVar8 = _OpenResFile((ConstStringPtr)0xa03c4);
  if (IVar8 == -1) {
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
  ppBVar7 = _GetString(0x141);
  _HLock((Handle)ppBVar7);
  _SetMenuItemText(gMenus[2],8,*ppBVar7);
  _HUnlock((Handle)ppBVar7);
  _ReleaseResource((Handle)ppBVar7);
  ppBVar7 = _GetString(0x148);
  _HLock((Handle)ppBVar7);
  _SetMenuItemText(gMenus[3],1,*ppBVar7);
  _HUnlock((Handle)ppBVar7);
  _ReleaseResource((Handle)ppBVar7);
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
  runLX = extraout_D1;
  gZoomRect._4_4_ = gDragRect._4_4_;
  for (i_or_err = 0; i_or_err < 4; i_or_err = i_or_err + 1) {
    runLX = LMULS(i_or_err,0x19a);
    *(undefined4 *)((int)(&gTasks[0].windowRecord.port.bkPat + -5) + runLX) = 0;
  }
  for (i_or_err = 0; i_or_err < 4; i_or_err = i_or_err + 1) {
    runLX = LMULS(i_or_err,0xd2);
    pBVar1 = gEdits[0].windowRecord.port.bkPat.pat + runLX + -0x24;
    pBVar1[0] = 0;
    pBVar1[1] = 0;
    pBVar1[2] = 0;
    pBVar1[3] = 0;
  }
  gPrevEvent.when = 0;
  ppcVar3 = AppParmHandle;
  _HLock(ppcVar3);
  ppcVar3 = AppParmHandle;
  fileEntry = *ppcVar3 + 4;
  opened = 0;
  ppcVar3 = AppParmHandle;
  filesLeft = (int)*(short *)(*ppcVar3 + 2);
LAB_000a0268:
  do {
    filesLeft = filesLeft + -1;
    if (filesLeft == -1) {
      ppcVar3 = AppParmHandle;
      _HUnlock(ppcVar3);
      ppcVar3 = AppParmHandle;
      if (*(short *)*ppcVar3 != 0) {
        CmdQuit();
      }
      _UnloadSeg(LoadWorkspaceFile);
      if (opened == 0) {
        AVar4 = NewWorkspace();
        _UnloadSeg(NewWorkspace);
        if (AVar4 != errNone) {
                    /* WARNING: Subroutine does not return */
          _ExitToShell();
        }
        gEventWindow = gTasks[gCurTask].window;
        _ShowWindow(gEventWindow);
        _SelectWindow(gEventWindow);
      }
      return;
    }
    if (*(int *)(fileEntry + 2) == 0x41504c77) {
      reply.vRefNum = *(INTEGER *)fileEntry;
      _BlockMove(fileEntry + 8,reply.fName,0x40);
      AVar4 = LoadWorkspaceFile(&reply,runLX);
      if (AVar4 != errNone) {
        uVar6 = CONCAT31((int3)((uint)extraout_D1_00 >> 8),fileEntry[8]) & 0xffffff01;
        uVar5 = (undefined3)(uVar6 >> 8);
        if ((char)uVar6 == '\0') {
          runLX = CONCAT31(uVar5,2);
        }
        else {
          runLX = CONCAT31(uVar5,1);
        }
        fileEntry = fileEntry + (byte)((char)runLX + fileEntry[8] + '\b');
        goto LAB_000a0268;
      }
      opened = opened + 1;
      fileEntry[2] = '\0';
      fileEntry[3] = '\0';
      fileEntry[4] = '\0';
      fileEntry[5] = '\0';
      gEventWindow = gTasks[gCurTask].window;
      _ShowWindow(gEventWindow);
      _SelectWindow(gEventWindow);
      ppcVar3 = AppParmHandle;
      runLX = extraout_D1_01;
      if (*(short *)*ppcVar3 != 0) {
        CmdPrintObjects();
        CloseFrontWindow();
        runLX = extraout_D1_02;
      }
    }
    uVar6 = CONCAT31((int3)((uint)runLX >> 8),fileEntry[8]) & 0xffffff01;
    uVar5 = (undefined3)(uVar6 >> 8);
    if ((char)uVar6 == '\0') {
      runLX = CONCAT31(uVar5,2);
    }
    else {
      runLX = CONCAT31(uVar5,1);
    }
    fileEntry = fileEntry + (byte)((char)runLX + fileEntry[8] + '\b');
  } while( true );
}


