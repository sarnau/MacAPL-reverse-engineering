// ==== CloseFrontWindow @ 00060000  size 288  callers: CloseFrontWindow,CmdQuit,DoMenuCommand,DoMouseDown,InitApplication

/*  [high; E_ui] */

APLError __consulair CloseFrontWindow(void)

{
  WindowKind rn;
  APLValueHandle value;
  APLError AVar1;
  bool bVar2;
  WindowPtr w;
  LONGINT LVar3;
  undefined *frameMarker;
  
  gErrorJustReported = 0;
  w = _FrontWindow();
  if (w == gClipWindow) {
    HideClipboard();
  }
  else {
    rn = w->windowKind;
    if ((short)rn < 0) {
      _CloseDeskAcc(rn);
    }
    else {
      switch((int)(short)rn) {
      case 0x80:
        LVar3 = _GetWRefCon(w);
        gCurTask = (short)LVar3;
        CloseWorkspace((int)gCurTask);
        if (gErrorJustReported != 0) {
          return errNone;
        }
        break;
      default:
        _HideWindow(w);
        return errNone;
      case 0x82:
        HideSIWindow();
        break;
      case 0x83:
        CloseReferenceWindow();
        _UnloadSeg(CloseReferenceWindow);
        break;
      case 0x84:
      case 0x85:
        LVar3 = _GetWRefCon(w);
        CloseEditWindow(LVar3);
        break;
      case 0x86:
        _CloseWindow(gPictWindow);
        value = gPictBitmap;
        gPictWindow = (WindowPtr)0x0;
        bVar2 = gPictBitmap == (APLValueHandle)0x0;
        if (!bVar2) {
          bVar2 = ((*gPictBitmap)->flags & vfTemporary) == vfNone;
        }
        if (!bVar2) {
          gPictBitmap = (APLValueHandle)0x0;
          AVar1 = DisposeValue(value);
          if (AVar1 != errNone) {
            return AVar1;
          }
        }
      }
    }
  }
  return errNone;
}


// ==== CloseWorkspace @ 00060134  size 566  callers: CloseFrontWindow

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/*  [high; E_ui] */

APLError __consulair CloseWorkspace(int n0)

{
  Byte *pBVar1;
  bool bVar2;
  APLError AVar3;
  int iVar4;
  INTEGER IVar5;
  Byte aBStack_110 [256];
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = aBStack_110 + 0x10c;
  savedA5 = &A5;
  local_10 = n0;
  iVar4 = LMULS(n0,0x19a);
  if (*(int *)(gTasks[0].windowRecord.port.bkPat.pat + iVar4 + -0x24) == 0) {
    return errNone;
  }
  iVar4 = LMULS(local_10,0x19a);
  if (-1 < *(int *)(gTasks[0].wsName + iVar4 + 0x4c)) {
    iVar4 = LMULS(local_10,0x19a);
    CloseEditWindow(*(int *)(gTasks[0].wsName + iVar4 + 0x4c));
  }
  iVar4 = LMULS(local_10,0x19a);
  if (*(int *)(gTasks[0].wsName + iVar4 + 0x50) != 0) {
    HideSIWindow();
  }
  if ((gNoKeyFile == 0) &&
     (iVar4 = LMULS(local_10,0x19a), (gTasks[0].wsName[iVar4 + 0xba] & 0x40) != 0)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if (bVar2) {
    iVar4 = LMULS(local_10,0x19a);
    _GetWTitle(*(WindowPtr *)(gTasks[0].windowRecord.port.bkPat.pat + iVar4 + -0x24),aBStack_110);
    _ParamText(aBStack_110,&strEmptyP_6074A,&strEmptyP_6074A,&strEmptyP_6074A);
    _InitCursor();
    IVar5 = _Alert(0x146,(ModalFilterUPP)0x0);
    if (IVar5 == 1) {
      (*_jt_JT334)();
      if (gErrorJustReported != 0) {
        return errNone;
      }
    }
    else if (IVar5 == 3) {
      gErrorJustReported = 0xff;
      return errNone;
    }
  }
  SetWatchCursor();
  iVar4 = LMULS(local_10,0x19a);
  AVar3 = DisposeValue(*(APLValueHandle *)((int)(&gTasks[0].windowRecord.port.bkPat + -5) + iVar4));
  if (AVar3 == errNone) {
    iVar4 = LMULS(local_10,0x19a);
    _TEDispose(*(TEHandle *)(gTasks[0].wsName + iVar4 + -0x3a));
    iVar4 = LMULS(local_10,0x19a);
    _DisposeControl(*(ControlHandle *)(gTasks[0].wsName + iVar4 + 0x58));
    iVar4 = LMULS(local_10,0x19a);
    _DisposeControl(*(ControlHandle *)(gTasks[0].wsName + iVar4 + 0x5c));
    iVar4 = LMULS(local_10,0x19a);
    _CloseWindow(*(WindowPtr *)(gTasks[0].windowRecord.port.bkPat.pat + iVar4 + -0x24));
    iVar4 = LMULS(local_10,0x19a);
    _DisposeHandle(*(Handle *)(gTasks[0].wsName + iVar4 + -0x26));
    iVar4 = LMULS(local_10,0x19a);
    pBVar1 = gTasks[0].wsName + iVar4 + -0x26;
    pBVar1[0] = 0;
    pBVar1[1] = 0;
    pBVar1[2] = 0;
    pBVar1[3] = 0;
    iVar4 = LMULS(local_10,0x19a);
    pBVar1 = gTasks[0].windowRecord.port.bkPat.pat + iVar4 + -0x24;
    pBVar1[0] = 0;
    pBVar1[1] = 0;
    pBVar1[2] = 0;
    pBVar1[3] = 0;
    iVar4 = LMULS(local_10,0x19a);
    *(undefined4 *)((int)(&gTasks[0].windowRecord.port.bkPat + -5) + iVar4) = 0;
    gOpenWSCount = gOpenWSCount + -1;
    _DisableItem(gMenus[3],0);
    _DrawMenuBar();
    AVar3 = errNone;
  }
  return AVar3;
}


// ==== CloseEditWindow @ 0006036e  size 988  callers: CloseFrontWindow,CloseWorkspace

/* WARNING: Type propagation algorithm not settling */
/* Commit gEdits[editIndex] (CloseFrontWindow for window kinds $84/$85, CloseWorkspace). Peeks the
   exec stack of
    gCurTask (not the window's ownerTask; CloseFrontWindow doesn't switch for edit windows): the top
   item must be
    ecWaitVarEditor or ecWaitFnEditor, else errNotInThisVersion and the window stays open.
    Variable (a char vector): SetValueCount(var, teLength), copy the TE text into it,
   PushValue(var).
    Function: the TE text as a char vector -> CompileFunctionText; on error select
   lineStarts[errLine..errLine+1]
    and show ALRT 349 (message, line number), window stays open; else DefineName(0, fn) (context 0:
   current scope).
    Then item.b = $FF (InterpStep pops the wait item), PokeExec (its result overwrites PushValue's /
   DefineName's),
    CloseWindow, TEDispose, slot freed, gTasks[ownerTask].editWindowIndex = -1. */

APLError __consulair CloseEditWindow(int editIndex)

{
  Byte *pBVar1;
  bool bVar2;
  int stop;
  int iVar3;
  int iVar4;
  uint8_t auStack_25c [256];
  uint8_t auStack_15c [248];
  undefined4 uStack_64;
  APLValueHandle text;
  TERec *te;
  ExecItem item;
  int errLine;
  APLError err;
  int ownerTask;
  int editIndexArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_15c + 0x158;
  savedA5 = &A5;
  editIndexArg = editIndex;
  iVar3 = LMULS(editIndex,0xd2);
  _HLock(*(Handle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
  iVar3 = LMULS(editIndexArg,0xd2);
  te = (TERec *)**(undefined4 **)((int)(&gEdits[0].windowRecord + 1) + iVar3);
  iVar3 = LMULS(editIndexArg,0xd2);
  ownerTask = *(int *)((int)(&gEdits[0].windowRecord + 1) + iVar3 + 0x10);
  err = PeekExec(&item,0);
  if (err == errNone) {
    if (item.code == ecWaitVarEditor || item.code == ecWaitFnEditor) {
      if (item.code == ecWaitVarEditor) {
        text = item.handle;
        err = SetValueCount(item.handle,(int)te->teLength);
        if (err != errNone) {
          iVar3 = LMULS(editIndexArg,0xd2);
          _HUnlock(*(Handle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
          return err;
        }
        _BlockMove(*te->hText,(void *)((int)&(*text)[1].size + (uint)(byte)((*text)->rank << 2)),
                   (int)te->teLength);
        (*text)[1].size = (uint)(ushort)te->teLength;
        err = PushValue(text);
      }
      else {
        err = NewValue(&text,(char *)0x0,tChar,1,(int)te->teLength);
        if (err != errNone) {
          iVar3 = LMULS(editIndexArg,0xd2);
          _HUnlock(*(Handle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
          return err;
        }
        _BlockMove(*te->hText,(void *)((int)&(*text)[1].size + (uint)(byte)((*text)->rank << 2)),
                   (int)te->teLength);
        (*text)[1].size = (uint)(ushort)te->teLength;
        err = CompileFunctionText(text,(APLFunctionHandle *)&item,&errLine,(int *)0x0);
        if (err != errNone) {
          iVar3 = (int)te->lineStarts[errLine];
          stop = (int)te[1].lineStarts[errLine + -0x30];
          iVar4 = LMULS(editIndexArg,0xd2);
          _TESetSelect(iVar3,stop,*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar4));
          iVar3 = LMULS(editIndexArg,0xd2);
          _HUnlock(*(Handle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
          DisposeValue(text);
          if (((int)err < 0) || (0x24 < (int)err)) {
            bVar2 = true;
          }
          else {
            bVar2 = false;
          }
          if (bVar2) {
            err = errUnexpected;
          }
          GetIndString();
          NumToString();
          _ParamText(auStack_15c,auStack_25c,&strEmptyP_6074A,&strEmptyP_6074A);
          _Alert(0x15d,(ModalFilterUPP)0x0);
          return err;
        }
        err = DisposeValue(text);
        if (err != errNone) {
          iVar3 = LMULS(editIndexArg,0xd2);
          _HUnlock(*(Handle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
          return err;
        }
        err = DefineName((HandleVectorHandle)0x0,item.handle,(SymbolTableHandle *)0x0,(int *)0x0);
      }
      item.b = 0xff;
      err = PokeExec(&item,0);
      iVar3 = LMULS(editIndexArg,0xd2);
      uStack_64 = 0x606de;
      _CloseWindow(*(WindowPtr *)(gEdits[0].windowRecord.port.bkPat.pat + iVar3 + -0x24));
      iVar3 = LMULS(editIndexArg,0xd2);
      _HUnlock(*(Handle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
      iVar3 = LMULS(editIndexArg,0xd2);
      uStack_64 = 0x60712;
      _TEDispose(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
      iVar3 = LMULS(editIndexArg,0xd2);
      *(undefined4 *)((int)(&gEdits[0].windowRecord.port.bkPat + -7) + iVar3) = 0;
      iVar3 = LMULS(ownerTask,0x19a);
      pBVar1 = gTasks[0].wsName + iVar3 + 0x4c;
      pBVar1[0] = 0xff;
      pBVar1[1] = 0xff;
      pBVar1[2] = 0xff;
      pBVar1[3] = 0xff;
      err = errNone;
    }
    else {
      iVar3 = LMULS(editIndexArg,0xd2);
      _HUnlock(*(Handle *)((int)(&gEdits[0].windowRecord + 1) + iVar3));
      err = errNotInThisVersion;
    }
  }
  return err;
}


