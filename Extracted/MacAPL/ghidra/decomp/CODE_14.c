// ==== ShowSIWindow @ 000e0000  size 208  callers: DoMenuCommand,ShowSIWindow

/*  [high; E_ui] */

void __consulair ShowSIWindow(void)

{
  WindowPtr w;
  ControlHandle ppCVar1;
  StringHandle h;
  undefined *frameMarker;
  
  if (gTasks[gCurTask].siWindow == (WindowPtr)0x0) {
    w = _GetNewWindow(0x146,(void *)0x0,(WindowPtr)0xffffffff);
    gTasks[gCurTask].siWindow = w;
    w->windowKind = kMacAPLStateIndicator;
    _SetWRefCon(w,(int)gCurTask);
    ppCVar1 = _GetNewControl(0x141,w);
    gTasks[gCurTask].siSpeedControl = ppCVar1;
    _SetPort(&w->port);
    _TextFont(0xf2);
    h = _GetString(0x149);
    _HLock((Handle)h);
    _SetMenuItemText(gMenus[3],1,*h);
    _HUnlock((Handle)h);
    _ReleaseResource((Handle)h);
  }
  else {
    _SelectWindow(gTasks[gCurTask].siWindow);
  }
  return;
}


// ==== UpdateSIWindow @ 000e00d0  size 230  callers: DoUpdate,PokeExec,PopExec,PushExec,UpdateSIWindow

/*  [high; E_ui] */

void __consulair UpdateSIWindow(WindowPtr siWindow)

{
  undefined2 uVar1;
  undefined2 uVar2;
  LONGINT LVar3;
  INTEGER IVar4;
  Rect RStack_2c;
  GrafPtr pGStack_24;
  Ptr pcStack_20;
  APLValueHandle ppAStack_1c;
  undefined4 uStack_18;
  APLError AStack_14;
  WindowPtr local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = siWindow;
  _GetPort(&pGStack_24);
  _SetPort(&local_10->port);
  uStack_18 = (int)gCurTask;
  LVar3 = _GetWRefCon(local_10);
  gCurTask = (short)LVar3;
  AStack_14 = NewValue(&ppAStack_1c,(char *)0x0,tChar,1,0);
  (*ppAStack_1c)[1].size = 0;
  QuadSI_Get(ppAStack_1c);
  _HLock((Handle)ppAStack_1c);
  pcStack_20 = (Ptr)((int)&(*ppAStack_1c)[1].size + (uint)(byte)((*ppAStack_1c)->rank << 2));
  uVar1 = (local_10->port).portRect.top;
  uVar2 = (local_10->port).portRect.left;
  RStack_2c.bottom = (local_10->port).portRect.bottom;
  RStack_2c.right = (local_10->port).portRect.right;
  RStack_2c.top = uVar1 + 0x10;
  RStack_2c.left = uVar2;
  _TETextBox(pcStack_20,(*ppAStack_1c)[1].size,&RStack_2c,0);
  DisposeValue(ppAStack_1c);
  IVar4 = _GetControlValue(gTasks[gCurTask].siSpeedControl);
  _Delay((int)IVar4);
  _SetPort(pGStack_24);
  gCurTask = uStack_18._2_2_;
  return;
}


// ==== HideSIWindow @ 000e01b6  size 190  callers: CloseFrontWindow,CloseWorkspace,DoMenuCommand,HideSIWindow

/*  [high; E_ui] */

void __consulair HideSIWindow(void)

{
  Byte *pBVar1;
  int iVar2;
  WindowPtr w;
  LONGINT a;
  StringHandle h;
  undefined *frameMarker;
  
  w = _FrontWindow();
  if ((w->windowKind == kMacAPLSession) || (w->windowKind == kMacAPLStateIndicator)) {
    a = _GetWRefCon(w);
    iVar2 = LMULS(a,0x19a);
    if (*(WindowPtr *)(gTasks[0].wsName + iVar2 + 0x50) != (WindowPtr)0x0) {
      _DisposeWindow(*(WindowPtr *)(gTasks[0].wsName + iVar2 + 0x50));
      iVar2 = LMULS(a,0x19a);
      pBVar1 = gTasks[0].wsName + iVar2 + 0x50;
      pBVar1[0] = 0;
      pBVar1[1] = 0;
      pBVar1[2] = 0;
      pBVar1[3] = 0;
      h = _GetString(0x148);
      _HLock((Handle)h);
      _SetMenuItemText(gMenus[3],1,*h);
      _HUnlock((Handle)h);
      _ReleaseResource((Handle)h);
    }
  }
  else {
    _SysBeep(1);
  }
  return;
}


// ==== CmdLockObjects @ 000e0278  size 18  callers: CmdLockObjects,DoMenuCommand

/*  [high; E_ui] */

void __consulair CmdLockObjects(void)

{
  undefined *frameMarker;
  
  ObjectListCommand(4);
  return;
}


// ==== CmdExpungeObjects @ 000e028a  size 18  callers: CmdExpungeObjects,DoMenuCommand

/*  [high; E_ui] */

void __consulair CmdExpungeObjects(void)

{
  undefined *frameMarker;
  
  ObjectListCommand(3);
  return;
}


// ==== CmdHideObjects @ 000e029c  size 18  callers: CmdHideObjects,DoMenuCommand

/*  [high; E_ui] */

void __consulair CmdHideObjects(void)

{
  undefined *frameMarker;
  
  ObjectListCommand(5);
  return;
}


// ==== CmdEditObject @ 000e02ae  size 1524  callers: CmdEditObject,DoMenuCommand

/* Edit Object dialog (DLOG 331), only with a session window in front. Checks
   gTasks[gCurTask].editWindowIndex < 0
    BEFORE switching gCurTask to the front window's task (refCon) (bug). List item 5 filled by
   FillObjectList (1 = functions,
    radio 7; 2 = variables, radio 8; item $28 from the filter toggles). OK: the selected cell or
   edit text 3 is looked up
    (LookupName 0). Not found / no value: IsValidAPLName, NewValue(empty char vector or function),
   DefineName(0) (NewValue's
    error is overwritten). Other lookup/define errors: ReportAPLError(err, 0, 0). Char vector or
   unlocked function:
    system name -> get hook (an error returns with the dialog still open); OpenEditWindow. Rank != 1
   errRank, locked
    errLockedObject, other types errDomain: alert ALRT 344 and the dialog stays. The error lives in
   the item-handle slot,
    so the last alert is shown again after each radio toggle. */

void __consulair CmdEditObject(void)

{
  bool bVar1;
  int iVar2;
  short sVar3;
  char cVar4;
  APLType type;
  ListHandle extraout_A0;
  LONGINT LVar5;
  int cell;
  ControlHandle okButton;
  ControlHandle radioVariables;
  ControlHandle radioFunctions;
  int showFunctions;
  Handle itemHandle_or_err;
  APLValueHandle obj;
  Rect dataBounds;
  Rect itemRect;
  Str255 objName;
  StringHandle str_or_textItem;
  short itemType_or_len;
  short itemHit;
  WindowPtr front;
  DialogPtr dlg;
  undefined *frameMarker;
  
  frameMarker = objName + 0x11a;
  front = _FrontWindow();
  if (front->windowKind == kMacAPLSession) {
    if (gTasks[gCurTask].editWindowIndex < 0) {
      LVar5 = _GetWRefCon(front);
      gCurTask = (short)LVar5;
      SetWatchCursor();
      _GetWTitle(gTasks[gCurTask].window,objName);
      _ParamText(objName,&strEmptyP_E1E44,&strEmptyP_E1E44,&strEmptyP_E1E44);
      _InitCursor();
      dlg = _GetNewDialog(0x14b,(void *)0x0,(WindowPtr)0xffffffff);
      _GetDialogItem(dlg,7,&itemType_or_len,(Handle *)&radioFunctions,&itemRect);
      _GetDialogItem(dlg,8,&itemType_or_len,(Handle *)&radioVariables,&itemRect);
      _GetDialogItem(dlg,1,&itemType_or_len,(Handle *)&okButton,&itemRect);
      _SetControlValue(radioFunctions,1);
      showFunctions = -1;
      _HiliteControl(okButton,0xff);
      _SetPort((GrafPtr)dlg);
      _GetDialogItem(dlg,5,&itemType_or_len,&itemHandle_or_err,&itemRect);
      itemRect.right = itemRect.right + -0xf;
      _SetRect(&dataBounds,0,0,1,0);
      LNewGlue();
      gDlgList = extraout_A0;
      (*extraout_A0)->selFlags = (*extraout_A0)->selFlags | 0x80;
      _GetDialogItem(dlg,5,&itemType_or_len,&itemHandle_or_err,&itemRect);
      _InsetRect(&itemRect,-1,-1);
      _FrameRect(&itemRect);
      _GetDialogItem(dlg,1,&itemType_or_len,&itemHandle_or_err,&itemRect);
      _InsetRect(&itemRect,-4,-4);
      _PenSize(3,3);
      _FrameRoundRect(&itemRect,0x10,0x10);
      _PenNormal();
      _GetDialogItem(dlg,5,&itemType_or_len,&itemHandle_or_err,&itemRect);
LAB_000e049c:
      SetWatchCursor();
      LDelRowGlue();
      LDoDrawGlue();
      if (showFunctions == 0) {
        cVar4 = '\x02';
      }
      else {
        cVar4 = '\x01';
      }
      iVar2 = FillObjectList(gDlgList,(int)(short)cVar4);
      LDoDrawGlue();
      _InvalRect(&itemRect);
      LDrawGlue();
      LUpdateGlue();
      LSetSelectGlue();
      if (iVar2 == 0) {
        str_or_textItem = _GetString(0x154);
        _HLock((Handle)str_or_textItem);
        _MoveTo(itemRect.left + 4,itemRect.top + 0x10);
        _DrawString(*str_or_textItem);
        _HUnlock((Handle)str_or_textItem);
        _HPurge((Handle)str_or_textItem);
      }
      _InitCursor();
LAB_000e055c:
      do {
        if (itemHandle_or_err != (Handle)0x0) {
          if (((int)itemHandle_or_err < 0) || (0x24 < (int)itemHandle_or_err)) {
            bVar1 = true;
          }
          else {
            bVar1 = false;
          }
          if (bVar1) {
            itemHandle_or_err = (Handle)&UNK_00000001;
          }
          GetIndString();
          _ParamText(objName,&strEmptyP_E1E44,&strEmptyP_E1E44,&strEmptyP_E1E44);
          _Alert(0x158,(ModalFilterUPP)0x0);
        }
        do {
          _ModalDialog(EditObjectDlgFilterGlue,&itemHit);
          if (itemHit != 1) {
            if (itemHit == 2) {
              LDisposeGlue();
              _DisposeDialog(dlg);
              return;
            }
            if (itemHit != 5) {
              if (itemHit == 7) {
                if (showFunctions == 0) {
                  showFunctions = -1;
                  _SetControlValue(radioFunctions,1);
                  _SetControlValue(radioVariables,0);
                  goto LAB_000e049c;
                }
                itemHit = 0;
              }
              else if (itemHit == 8) {
                if (showFunctions != 0) {
                  showFunctions = 0;
                  _SetControlValue(radioFunctions,0);
                  _SetControlValue(radioVariables,1);
                  goto LAB_000e049c;
                }
                itemHit = 0;
              }
              else if (itemHit == 0x28) {
                if (showFunctions == 0) {
                  showFunctions = -1;
                  _SetControlValue(radioFunctions,1);
                  _SetControlValue(radioVariables,0);
                }
                else {
                  showFunctions = 0;
                  _SetControlValue(radioFunctions,0);
                  _SetControlValue(radioVariables,1);
                }
                goto LAB_000e049c;
              }
            }
          }
        } while (itemHit == 0);
        sVar3 = LGetSelectGlue();
        if (sVar3 == 0) {
          _GetDialogItem(dlg,3,&itemType_or_len,(Handle *)&str_or_textItem,&itemRect);
          _GetDialogItemText((Handle)str_or_textItem,objName);
        }
        else {
          itemType_or_len = 0xff;
          LGetCellGlue();
          objName[0] = (Byte)itemType_or_len;
        }
        itemType_or_len = _GetControlValue(radioFunctions);
        itemHandle_or_err =
             (Handle)LookupName((HandleVectorHandle)0x0,(char *)(objName + 1),
                                (int)(short)(char)objName[0],&obj,(SymbolTableHandle *)0x0,
                                (int *)0x0);
        if (itemHandle_or_err == (Handle)&UNK_0000000a) {
          iVar2 = IsValidAPLName(objName + 1,(int)(short)(char)objName[0]);
          if (iVar2 == 0) {
            itemHandle_or_err = (Handle)&UNK_00000017;
            goto LAB_000e055c;
          }
          PtoCStr(objName);
          if (itemType_or_len == 0) {
            type = tChar;
          }
          else {
            type = tFunction;
          }
          itemHandle_or_err = (Handle)NewValue(&obj,(char *)objName,type,1,0);
          itemHandle_or_err =
               (Handle)DefineName((HandleVectorHandle)0x0,obj,(SymbolTableHandle *)0x0,(int *)0x0);
        }
        if (itemHandle_or_err != (Handle)0x0) {
          LDisposeGlue();
          _DisposeDialog(dlg);
          ReportAPLError((APLError)itemHandle_or_err,(APLValueHandle)0x0,0);
          return;
        }
        if ((*obj)->type == tChar) {
          if ((*obj)->rank == 1) goto LAB_000e084e;
          itemHandle_or_err = (Handle)&UNK_00000008;
        }
        else if ((*obj)->type == tFunction) {
          if (((*obj)->flags & vfLocked) == vfNone) {
LAB_000e084e:
            if (((*obj)->sysId != sidNone) &&
               (itemHandle_or_err = (Handle)CallSystemName(obj,0), itemHandle_or_err != (Handle)0x0)
               ) {
              return;
            }
            _HiliteMenu(0);
            itemHandle_or_err = (Handle)OpenEditWindow(obj);
            if (itemHandle_or_err == (Handle)0x0) {
              LDisposeGlue();
              _DisposeDialog(dlg);
              return;
            }
          }
          else {
            itemHandle_or_err = (Handle)&UNK_00000019;
          }
        }
        else {
          itemHandle_or_err = (Handle)&UNK_0000000c;
        }
      } while( true );
    }
    _SysBeep(1);
  }
  else {
    _SysBeep(1);
  }
  return;
}


// ==== EditObjectDlgFilterGlue @ 000e08aa  size 20  callers: 

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Pascal-convention ModalDialog filter glue: calls EditObjectDlgFilter with the arguments reversed
    */

void EditObjectDlgFilterGlue(void)

{
  undefined2 *in_stack_00000004;
  short *in_stack_00000008;
  DialogPtr in_stack_0000000c;
  
  EditObjectDlgFilter(in_stack_0000000c,in_stack_00000008,in_stack_00000004);
  return;
}


// ==== EditObjectDlgFilter @ 000e08c2  size 550  callers: EditObjectDlgFilterGlue

/*  [high; E_ui] */

short __consulair EditObjectDlgFilter(DialogPtr dialogPtr0,short *p1,undefined2 *p2)

{
  uint uVar1;
  char cVar4;
  short sVar3;
  int iVar2;
  Boolean BVar5;
  Byte aBStack_60 [54];
  Point local_2a;
  Rect RStack_26;
  ControlHandle ppCStack_1e;
  INTEGER local_1a;
  DialogPtr local_18;
  short *local_14;
  undefined2 *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = aBStack_60 + 0x5c;
  savedA5 = &A5;
  local_18 = dialogPtr0;
  local_14 = p1;
  local_10 = p2;
  if (*p1 == 1) {
    local_2a = *(Point *)(p1 + 5);
    _GlobalToLocal(&local_2a);
    _GetDialogItem(local_18,5,&local_1a,(Handle *)&ppCStack_1e,&RStack_26);
    BVar5 = _PtInRect(local_2a,&RStack_26);
    if (BVar5 != 0) {
      local_1a = LClickGlue();
      sVar3 = LGetSelectGlue();
      if (sVar3 != 0) {
        _GetDialogItem(local_18,3,&RStack_26.top,(Handle *)&ppCStack_1e,&RStack_26);
        _SetDialogItemText((Handle)ppCStack_1e,&strEmptyP_E1E44);
      }
      if (local_1a != 0) {
        return -1;
      }
    }
  }
  else {
    frameMarker = aBStack_60 + 0x5c;
    if (*p1 == 3) {
      uVar1 = *(uint *)(p1 + 1) & 0xff;
      if (uVar1 != 3) {
        if (uVar1 == 9) {
          *p2 = 0x28;
          return -1;
        }
        if (uVar1 != 0xd) {
          local_2a.v = 0;
          local_2a.h = 0;
          frameMarker = aBStack_60 + 0x5c;
          sVar3 = LGetSelectGlue();
          if (sVar3 != 0) {
            LSetSelectGlue();
          }
          goto LAB_000e0a80;
        }
      }
      frameMarker = aBStack_60 + 0x5c;
      iVar2 = ListHasSelection(gDlgList);
      if (iVar2 == 0) {
        _GetDialogItem(local_18,3,&RStack_26.top,(Handle *)&ppCStack_1e,&RStack_26);
        _GetDialogItemText((Handle)ppCStack_1e,aBStack_60);
        if (aBStack_60[0] == 0) {
          cVar4 = -1;
        }
        else {
          cVar4 = '\0';
        }
        local_1a = (INTEGER)cVar4;
        _GetDialogItem(local_18,1,&RStack_26.top,(Handle *)&ppCStack_1e,&RStack_26);
        _HiliteControl(ppCStack_1e,local_1a);
        if (local_1a == 0) {
          *local_10 = 1;
          return -1;
        }
        _SysBeep(1);
        *local_10 = 0;
      }
      else {
        *local_10 = 1;
      }
      return -1;
    }
  }
LAB_000e0a80:
  iVar2 = ListHasSelection(gDlgList);
  if (iVar2 == 0) {
    _GetDialogItem(local_18,3,&RStack_26.top,(Handle *)&ppCStack_1e,&RStack_26);
    _GetDialogItemText((Handle)ppCStack_1e,aBStack_60);
    if (aBStack_60[0] == 0) {
      cVar4 = -1;
    }
    else {
      cVar4 = '\0';
    }
    local_1a = (INTEGER)cVar4;
  }
  else {
    local_1a = 0;
  }
  _GetDialogItem(local_18,1,&RStack_26.top,(Handle *)&ppCStack_1e,&RStack_26);
  _HiliteControl(ppCStack_1e,local_1a);
  return 0;
}


// ==== OpenEditWindow @ 000e0af0  size 1226  callers: CmdEditObject,OpenEditWindow,SysEDIT

/* Open an editor on obj (CmdEditObject, quad-EDIT). Char scalar/vector, or a function that no item
   on gCurTask's
    exec stack refers to (handles compared in 24 bits; else errSuspendedFunctions); others errRank /
   errDomain.
    First free gEdits slot (else errTooManyEditWindows): value, editWindowIndex and ownerTask =
   gCurTask, WIND 324 with
    windowKind function/variable editor, refCon = slot, staggered by slot (8, 20). TE in APL font
   242 size 12,
    crOnly = -1 (no wrap), 32-pixel left margin for functions; scroll bars (v max 1800). Title = the
   object's name.
    Text: DisplayValue(obj) captured into the TE's hText (outputMode 6, no quad-PW wrap); teLength =
   handle size (a short).
    New function (count < 3): caret at the end. Pushes ecWaitFnEditor / ecWaitVarEditor {obj, a = b
   = 0}.
    Errors from DisplayValue, PushValue/PopValue and PushExec are ignored. */

APLError __consulair OpenEditWindow(APLValueHandle obj)

{
  APLValue *pAVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar9;
  undefined2 uVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  undefined2 uVar13;
  Handle ppcVar7;
  int iVar8;
  short v_00;
  APLError AVar14;
  char cVar16;
  Size SVar15;
  WindowPtr w_00;
  TEHandle ppTVar17;
  ControlHandle ppCVar18;
  Str255 title;
  int depth;
  int savedOutputMode;
  APLValue *v;
  ExecItem item;
  Rect destRect;
  Rect viewRect;
  WindowPtr w;
  APLValueHandle objArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = title + 0x138;
  savedA5 = &A5;
  pAVar1 = *obj;
  objArg = obj;
  if (pAVar1->type == tChar) {
    if (pAVar1->rank < 2) {
LAB_000e0b80:
      for (gCurEdit = 0; gCurEdit != 4; gCurEdit = gCurEdit + 1) {
        if (gEdits[gCurEdit].value == (Handle)0x0) {
          gEdits[gCurEdit].value = (Handle)objArg;
          gTasks[gCurTask].editWindowIndex = (int)gCurEdit;
          gEdits[gCurEdit].ownerTask = (int)gCurTask;
          w_00 = _GetNewWindow(0x144,&gEdits[gCurEdit].windowRecord,(WindowPtr)0xffffffff);
          gEdits[gCurEdit].window = w_00;
          if ((*objArg)->type == tFunction) {
            w_00->windowKind = kMacAPLFunctionEditor;
          }
          else {
            w_00->windowKind = kMacAPLVariableEditor;
          }
          _SetWRefCon(w_00,(int)gCurEdit);
          if (gCurEdit != 0) {
            viewRect.top = (w_00->port).portRect.top;
            viewRect.left = (w_00->port).portRect.left;
            viewRect.bottom = (w_00->port).portRect.bottom;
            viewRect.right = (w_00->port).portRect.right;
            _LocalToGlobal((Point *)&viewRect);
            v_00 = gCurEdit * 0x14 + viewRect.top;
            viewRect.left = gCurEdit * 8 + viewRect.left;
            viewRect.top = v_00;
            _MoveWindow(w_00,viewRect.left,v_00,0);
          }
          _SetPort(&w_00->port);
          _TextFont(0xf2);
          _TextSize(0xc);
          uVar2 = (w_00->port).portRect.top;
          uVar9 = (w_00->port).portRect.left;
          uVar3 = (w_00->port).portRect.bottom;
          uVar10 = (w_00->port).portRect.right;
          viewRect.bottom = uVar3 + -0xf;
          viewRect.right = uVar10 + -0xf;
          if ((*objArg)->type == tFunction) {
            cVar16 = ' ';
          }
          else {
            cVar16 = '\0';
          }
          viewRect.top = uVar2;
          viewRect.left = (short)cVar16 + uVar9;
          destRect.bottom = uVar3 + -0xf;
          destRect.right = uVar10 + -0xf;
          destRect.top = uVar2;
          destRect.left = (short)cVar16 + uVar9 + 4;
          ppTVar17 = _TENew(&destRect,&viewRect);
          gEdits[gCurEdit].te = ppTVar17;
          (*gEdits[gCurEdit].te)->crOnly = -1;
          uVar4 = (w_00->port).portRect.top;
          uVar5 = (w_00->port).portRect.bottom;
          uVar11 = (w_00->port).portRect.right;
          viewRect.bottom = uVar5 + -0xe;
          viewRect.right = uVar11 + 1;
          viewRect.top = uVar4 + -1;
          viewRect.left = uVar11 + -0xf;
          ppCVar18 = _NewControl(w_00,&viewRect,&strEmptyP_E1E44,-1,0,0,0x708,0x10,0);
          gEdits[gCurEdit].vScroll = ppCVar18;
          uVar12 = (w_00->port).portRect.left;
          uVar6 = (w_00->port).portRect.bottom;
          uVar13 = (w_00->port).portRect.right;
          viewRect.top = uVar6 + -0xf;
          viewRect.left = uVar12 + -1;
          viewRect.bottom = uVar6 + 1;
          viewRect.right = uVar13 + -0xe;
          ppCVar18 = _NewControl(w_00,&viewRect,&strEmptyP_E1E44,-1,0,0,destRect.right + -7,0x10,0);
          gEdits[gCurEdit].hScroll = ppCVar18;
          gEdits[gCurEdit].flags = gEdits[gCurEdit].flags & 0xbf;
          ppcVar7 = (*objArg)->name;
          if (ppcVar7 != (Handle)0x0) {
            SVar15 = _GetHandleSize(ppcVar7);
            title[0] = (Byte)SVar15;
            _HLock(ppcVar7);
            _BlockMove(*ppcVar7,title + 1,(int)(short)(char)title[0]);
            _HUnlock(ppcVar7);
            _SetWTitle(w_00,title);
          }
          iVar8 = gTasks[gCurTask].outputMode;
          ppcVar7 = gTasks[gCurTask].captureHandle;
          gTasks[gCurTask].outputMode = 6;
          gTasks[gCurTask].captureHandle = (*gEdits[gCurEdit].te)->hText;
          PushValue(objArg);
          DisplayValue();
          PopValue(&objArg);
          SVar15 = _GetHandleSize(gTasks[gCurTask].captureHandle);
          (*gEdits[gCurEdit].te)->teLength = (INTEGER)SVar15;
          _TECalText(gEdits[gCurEdit].te);
          gTasks[gCurTask].outputMode = iVar8;
          gTasks[gCurTask].captureHandle = ppcVar7;
          if (((*objArg)->type == tFunction) && ((uint)(*objArg)[1].size < 3)) {
            _TESetSelect(32000,32000,gEdits[gCurEdit].te);
          }
          item.handle = objArg;
          if ((*objArg)->type == tFunction) {
            item.code = ecWaitFnEditor;
          }
          else {
            item.code = ecWaitVarEditor;
          }
          item.b = 0;
          item.a = 0;
          PushExec(&item);
          return errNone;
        }
      }
      AVar14 = errTooManyEditWindows;
    }
    else {
      AVar14 = errRank;
    }
  }
  else if (pAVar1->type == tFunction) {
    depth = 0;
    frameMarker = title + 0x138;
    do {
      iVar8 = depth + 1;
      AVar14 = PeekExec(&item,depth);
      if (AVar14 != errNone) goto LAB_000e0b80;
      depth = iVar8;
    } while ((item.handle == (APLValueHandle)0x0) ||
            (((uint)item.handle & 0xffffff) != ((uint)objArg & 0xffffff)));
    AVar14 = errSuspendedFunctions;
  }
  else {
    AVar14 = errDomain;
  }
  return AVar14;
}


// ==== CmdCopyObjects @ 000e0fba  size 1414  callers: CmdCopyObjects,DoMenuCommand

/*  [high; E_ui] */

void __consulair CmdCopyObjects(void)

{
  Size len;
  APLError AVar1;
  short sVar2;
  ListHandle extraout_A0;
  INTEGER IVar3;
  char cStack_1a8;
  uint8_t auStack_19e [64];
  int iStack_15e;
  undefined4 *puStack_15a;
  SymbolTableHandle ppSStack_156;
  undefined4 uStack_152;
  int iStack_14e;
  int iStack_14a;
  short sStack_146;
  undefined2 uStack_144;
  ControlHandle ppCStack_142;
  ControlHandle ppCStack_13e;
  int iStack_13a;
  Handle appcStack_136 [2];
  Rect RStack_12e;
  Rect RStack_126;
  Byte aBStack_11e [256];
  StringHandle ppBStack_1e;
  undefined2 uStack_18;
  short sStack_16;
  WindowPtr pWStack_14;
  DialogPtr pDStack_10;
  undefined *frameMarker;
  
  frameMarker = aBStack_11e + 0x11a;
  pWStack_14 = _FrontWindow();
  if (pWStack_14->windowKind == kMacAPLSession) {
    _InitCursor();
    uStack_152 = 0x41504c77;
    pDStack_10 = _GetNewDialog(0x15a,(void *)0x0,(WindowPtr)0xffffffff);
    _DrawDialog(pDStack_10);
    SFGetFile();
    _DisposeDialog(pDStack_10);
    if (cStack_1a8 != '\0') {
      SetWatchCursor();
      _GetWTitle(gTasks[gCurTask].window,aBStack_11e);
      _ParamText(auStack_19e,aBStack_11e,&strEmptyP_E1E44,&strEmptyP_E1E44);
      _InitCursor();
      pDStack_10 = _GetNewDialog(0x159,(void *)0x0,(WindowPtr)0xffffffff);
      _GetDialogItem(pDStack_10,3,&uStack_18,(Handle *)&ppCStack_13e,&RStack_126);
      _GetDialogItem(pDStack_10,1,&uStack_18,(Handle *)&ppCStack_142,&RStack_126);
      IVar3 = _GetControlValue(ppCStack_13e);
      if (IVar3 == 0) {
        iStack_13a = 0;
      }
      else {
        iStack_13a = -1;
      }
      _SetPort((GrafPtr)pDStack_10);
      _GetDialogItem(pDStack_10,4,&uStack_18,appcStack_136,&RStack_126);
      RStack_126.right = RStack_126.right + -0xf;
      _SetRect(&RStack_12e,0,0,1,0);
      uStack_144 = 200;
      sStack_146 = 0x10;
      LNewGlue();
      gDlgList = extraout_A0;
      (*extraout_A0)->selFlags = (*extraout_A0)->selFlags | 0x54;
      _GetDialogItem(pDStack_10,1,&uStack_18,appcStack_136,&RStack_126);
      _InsetRect(&RStack_126,-4,-4);
      _PenSize(3,3);
      _FrameRoundRect(&RStack_126,0x10,0x10);
      _PenNormal();
      _GetDialogItem(pDStack_10,4,&uStack_18,appcStack_136,&RStack_126);
      _InsetRect(&RStack_126,-1,-1);
      _FrameRect(&RStack_126);
      _HiliteControl(ppCStack_142,0xff);
      _GetDialogItem(pDStack_10,4,&uStack_18,appcStack_136,&RStack_126);
      _GetDialogItem(pDStack_10,4,&uStack_18,appcStack_136,&RStack_126);
LAB_000e11e4:
      SetWatchCursor();
      LDelRowGlue();
      LDoDrawGlue();
      ppSStack_156 = (*gTasks[gCurTask].wsRoot)->symbols;
      iStack_14a = ValueCount((APLValueHandle)ppSStack_156);
      _HLock((Handle)ppSStack_156);
      puStack_15a = (undefined4 *)
                    ((int)&(*ppSStack_156)->count + (uint)(byte)(((*ppSStack_156)->hdr).rank << 2));
      sStack_146 = 0;
      uStack_144 = 0;
      for (iStack_14e = 0; iStack_14e < iStack_14a; iStack_14e = iStack_14e + 1) {
        iStack_15e = *(int *)*puStack_15a;
        if ((((*(byte *)(iStack_15e + 4) & 0x10) == 0) && ((*(byte *)(iStack_15e + 5) & 2) == 0)) &&
           ((*(char *)(iStack_15e + 0xc) != '\b' || (*(short *)(iStack_15e + 0xe) == 0)))) {
          if (iStack_13a != 0) {
            _HLock(*(Handle *)(iStack_15e + 8));
            len = _GetHandleSize(*(Handle *)(iStack_15e + 8));
            AVar1 = LookupName((HandleVectorHandle)0x0,(char *)**(undefined4 **)(iStack_15e + 8),len
                               ,(APLValueHandle *)0x0,(SymbolTableHandle *)0x0,(int *)0x0);
            if (AVar1 == errNone) {
              _HUnlock(*(Handle *)(iStack_15e + 8));
              goto LAB_000e139a;
            }
            _HUnlock(*(Handle *)(iStack_15e + 8));
          }
          _HLock((Handle)*puStack_15a);
          LAddRowGlue();
          _HLock(*(Handle *)(iStack_15e + 8));
          if (*(char *)(iStack_15e + 0xc) == '\b') {
            LAddToCellGlue();
          }
          else {
            LAddToCellGlue();
          }
          _GetHandleSize(*(Handle *)(iStack_15e + 8));
          LAddToCellGlue();
          _HUnlock(*(Handle *)(iStack_15e + 8));
          sStack_146 = sStack_146 + 1;
          _HUnlock((Handle)*puStack_15a);
        }
LAB_000e139a:
        puStack_15a = puStack_15a + 2;
      }
      _HUnlock((Handle)ppSStack_156);
      LDoDrawGlue();
      _InvalRect(&RStack_126);
      sStack_146 = 0;
      uStack_144 = 0;
      LDrawGlue();
      LUpdateGlue();
      if (sStack_146 == 0) {
        ppBStack_1e = _GetString(0x154);
        _HLock((Handle)ppBStack_1e);
        _MoveTo(RStack_126.left + 4,RStack_126.top + 0x10);
        _DrawString(*ppBStack_1e);
        _HUnlock((Handle)ppBStack_1e);
        _HPurge((Handle)ppBStack_1e);
      }
      _InitCursor();
      do {
        _ModalDialog((ModalFilterUPP)&LAB_000e154c,&sStack_16);
        if (sStack_16 != 1) {
          if (sStack_16 == 2) {
            LDisposeGlue();
            _DisposeDialog(pDStack_10);
            return;
          }
          if (sStack_16 == 3) {
            IVar3 = _GetControlValue(ppCStack_13e);
            if (IVar3 == 0) {
              iStack_13a = -1;
              _SetControlValue(ppCStack_13e,1);
            }
            else {
              iStack_13a = 0;
              _SetControlValue(ppCStack_13e,0);
            }
            goto LAB_000e11e4;
          }
          if ((sStack_16 != 5) && (sStack_16 == 0x28)) goto LAB_000e148c;
        }
        if (sStack_16 != 0) {
          sStack_146 = 0;
          uStack_144 = 0;
          aBStack_11e[0] = 0;
          sVar2 = LGetSelectGlue();
          if (sVar2 != 0) {
            uStack_18 = 0;
            LGetCellGlue();
            aBStack_11e[0] = (Byte)uStack_18;
          }
          uStack_18 = _GetControlValue(ppCStack_13e);
          LDisposeGlue();
          _DisposeDialog(pDStack_10);
          return;
        }
      } while( true );
    }
  }
  else {
    _SysBeep(1);
  }
  return;
LAB_000e148c:
  if (iStack_13a == 0) {
    iStack_13a = -1;
    _SetControlValue(ppCStack_13e,1);
  }
  else {
    iStack_13a = 0;
    _SetControlValue(ppCStack_13e,0);
  }
  goto LAB_000e11e4;
}


// ==== CopyObjectsDlgFilter @ 000e1564  size 282  callers: 

/*  [high; E_ui] */

short __consulair CopyObjectsDlgFilter(DialogPtr dialogPtr0,short *p1,undefined2 *p2)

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
  short sStack_1a;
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
    _GetDialogItem(local_18,4,&sStack_1a,&ppcStack_1e,&RStack_26);
    BVar5 = _PtInRect(local_2a,&RStack_26);
    if (BVar5 != 0) {
      sStack_1a = LClickGlue();
      _GetDialogItem(local_18,1,&sStack_1a,&ppcStack_1e,&RStack_26);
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
        frameMarker = (undefined *)((int)register_SP + -4);
        _SysBeep(1);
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


// ==== FillObjectList @ 000e1686  size 764  callers: CmdEditObject,CmdPrintObjects,FillObjectList,ObjectListCommand

/*  [high; E_ui] */

int __consulair FillObjectList(undefined4 n0,undefined4 n1)

{
  int iVar1;
  SymbolTableHandle value;
  int iVar2;
  undefined4 *local_2c;
  int iStack_24;
  int local_20;
  short local_18;
  undefined *savedA5;
  undefined *frameMarker;
  
  LDelRowGlue();
  value = (*gTasks[gCurTask].wsRoot)->symbols;
  iVar2 = ValueCount((APLValueHandle)value);
  _HLock((Handle)value);
  local_2c = (undefined4 *)((int)&(*value)->count + (uint)(byte)(((*value)->hdr).rank << 2));
  local_18 = 0;
  local_20 = 0;
  do {
    if (iVar2 <= local_20) {
      _HUnlock((Handle)value);
      return (int)local_18;
    }
    iVar1 = *(int *)*local_2c;
    if ((*(byte *)(iVar1 + 5) & 2) == 0) {
      switch(n1) {
      case 0:
        if (((*(short *)(iVar1 + 0xe) != 0) || ((*(byte *)(iVar1 + 4) & 0x10) == 0)) &&
           ((*(byte *)(iVar1 + 5) & 1) == 0)) {
          iStack_24 = -1;
LAB_000e18dc:
          _HLock((Handle)*local_2c);
          LAddRowGlue();
          if (iStack_24 != 0) {
            if (*(char *)(iVar1 + 0xc) == '\b') {
              LAddToCellGlue();
            }
            else {
              LAddToCellGlue();
            }
          }
          _HLock(*(Handle *)(iVar1 + 8));
          _GetHandleSize(*(Handle *)(iVar1 + 8));
          LAddToCellGlue();
          _HUnlock(*(Handle *)(iVar1 + 8));
          local_18 = local_18 + 1;
          _HUnlock((Handle)*local_2c);
        }
        break;
      case 1:
        if (((((*(byte *)(iVar1 + 4) & 0x10) == 0) && (*(char *)(iVar1 + 0xc) == '\b')) &&
            (*(short *)(iVar1 + 0xe) == 0)) && ((*(byte *)(iVar1 + 4) & 0x20) == 0)) {
          iStack_24 = 0;
          goto LAB_000e18dc;
        }
        break;
      case 2:
        if ((((*(byte *)(iVar1 + 4) & 0x10) == 0) && (*(char *)(iVar1 + 0xc) == '\x01')) &&
           ((*(byte *)(iVar1 + 0xd) < 2 && ((*(byte *)(iVar1 + 4) & 0x20) == 0)))) {
          iStack_24 = 0;
          goto LAB_000e18dc;
        }
        break;
      case 3:
        if ((((*(byte *)(iVar1 + 4) & 0x10) == 0) && ((*(byte *)(iVar1 + 4) & 8) == 0)) &&
           (*(short *)(iVar1 + 0xe) == 0)) {
          iStack_24 = -1;
          goto LAB_000e18dc;
        }
        break;
      case 4:
        if ((((*(byte *)(iVar1 + 4) & 0x10) == 0) && ((*(byte *)(iVar1 + 4) & 0x20) == 0)) &&
           (*(short *)(iVar1 + 0xe) == 0)) {
          iStack_24 = -1;
          goto LAB_000e18dc;
        }
        break;
      case 5:
        if (((*(byte *)(iVar1 + 4) & 0x10) == 0) && (*(short *)(iVar1 + 0xe) == 0)) {
          iStack_24 = -1;
          goto LAB_000e18dc;
        }
        break;
      default:
        return 0;
      }
    }
    local_2c = local_2c + 2;
    local_20 = local_20 + 1;
  } while( true );
}


// ==== ObjectListCommand @ 000e1994  size 882  callers: CmdExpungeObjects,CmdHideObjects,CmdLockObjects

/* expunge/lock/hide [high; E_ui] */

void __consulair ObjectListCommand(int n0)

{
  int iVar1;
  short sVar2;
  ListHandle extraout_A0;
  ControlHandle appCStack_246 [3];
  Handle ppcStack_23a;
  APLValueHandle ppAStack_236;
  Rect RStack_232;
  Rect RStack_22a;
  Byte aBStack_222 [256];
  uint8_t auStack_122 [256];
  StringHandle ppBStack_22;
  short sStack_1c;
  short sStack_1a;
  WindowPtr pWStack_18;
  DialogPtr pDStack_14;
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_122 + 0x11e;
  savedA5 = &A5;
  local_10 = n0;
  pWStack_18 = _FrontWindow();
  if (pWStack_18->windowKind == kMacAPLSession) {
    SetWatchCursor();
    GetIndString();
    _GetWTitle(pWStack_18,aBStack_222);
    _ParamText(auStack_122,aBStack_222,&strEmptyP_E1E44,&strEmptyP_E1E44);
    pDStack_14 = _GetNewDialog(0x15b,(void *)0x0,(WindowPtr)0xffffffff);
    _GetDialogItem(pDStack_14,1,&sStack_1c,(Handle *)appCStack_246,&RStack_22a);
    _SetPort((GrafPtr)pDStack_14);
    _GetDialogItem(pDStack_14,3,&sStack_1c,&ppcStack_23a,&RStack_22a);
    RStack_22a.right = RStack_22a.right + -0xf;
    _SetRect(&RStack_232,0,0,1,0);
    LNewGlue();
    gDlgList = extraout_A0;
    (*extraout_A0)->selFlags = (*extraout_A0)->selFlags | 0x54;
    _GetDialogItem(pDStack_14,1,&sStack_1c,&ppcStack_23a,&RStack_22a);
    _InsetRect(&RStack_22a,-4,-4);
    _PenSize(3,3);
    _FrameRoundRect(&RStack_22a,0x10,0x10);
    _PenNormal();
    _GetDialogItem(pDStack_14,3,&sStack_1c,&ppcStack_23a,&RStack_22a);
    _InsetRect(&RStack_22a,-1,-1);
    _FrameRect(&RStack_22a);
    _HiliteControl(appCStack_246[0],0xff);
    _GetDialogItem(pDStack_14,3,&sStack_1c,&ppcStack_23a,&RStack_22a);
    SetWatchCursor();
    LDelRowGlue();
    LDoDrawGlue();
    iVar1 = FillObjectList(gDlgList,local_10);
    LDoDrawGlue();
    _InvalRect(&RStack_22a);
    LDrawGlue();
    LUpdateGlue();
    if (iVar1 == 0) {
      ppBStack_22 = _GetString(0x154);
      _HLock((Handle)ppBStack_22);
      _MoveTo(RStack_22a.left + 4,RStack_22a.top + 0x10);
      _DrawString(*ppBStack_22);
      _HUnlock((Handle)ppBStack_22);
      _HPurge((Handle)ppBStack_22);
    }
    _InitCursor();
    do {
      _ModalDialog((ModalFilterUPP)&LAB_000e1d0a,&sStack_1a);
      if ((sStack_1a != 1) && (sStack_1a == 2)) {
        LDisposeGlue();
        _DisposeDialog(pDStack_14);
        return;
      }
    } while (sStack_1a == 0);
    do {
      sVar2 = LGetSelectGlue();
      if (sVar2 == 0) break;
      LFindGlue();
      _HLock((Handle)(*gDlgList)->cells);
      ppcStack_23a = (Handle)LookupName((HandleVectorHandle)0x0,
                                        (char *)(**(*gDlgList)->cells + sStack_1a + 1),
                                        (int)(short)(sStack_1c + -1),&ppAStack_236,
                                        (SymbolTableHandle *)0x0,(int *)0x0);
      _HUnlock((Handle)(*gDlgList)->cells);
      if (local_10 == 3) {
        ppcStack_23a = (Handle)RemoveName((HandleVectorHandle)0x0,ppAStack_236,0);
        if (ppcStack_23a == (Handle)0x0) {
          ppcStack_23a = (Handle)DisposeValue(ppAStack_236);
        }
      }
      else {
        if (local_10 == 4) {
          (*ppAStack_236)->flags = (*ppAStack_236)->flags | vfLocked;
        }
        else if (local_10 != 5) goto LAB_000e1cde;
        (*ppAStack_236)->flags = (*ppAStack_236)->flags | vfHidden;
      }
LAB_000e1cde:
      sVar2 = LNextCellGlue();
    } while (sVar2 != 0);
    LDisposeGlue();
    _DisposeDialog(pDStack_14);
  }
  else {
    _SysBeep(1);
  }
  return;
}


// ==== ObjectListDlgFilterGlue @ 000e1d10  size 14  callers: 

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Pascal ModalDialog filter glue -> ObjectListDlgFilter */

void ObjectListDlgFilterGlue(void)

{
  short *in_D1;
  undefined2 *in_D2;
  DialogPtr in_stack_00000000;
  
  ObjectListDlgFilter(in_stack_00000000,in_D1,in_D2);
  return;
}


// ==== ObjectListDlgFilter @ 000e1d22  size 282  callers: ObjectListDlgFilterGlue

/* Filter for the object-list dialogs (copy/print/erase lists): clicks in the list (item 3)
   re-hilite OK (item 1) by ListHasSelection; Return/Enter = OK when something is selected (else
   beep), Tab -> item $28 (toggle), other keys beep */

short __consulair ObjectListDlgFilter(DialogPtr dialogPtr0,short *p1,undefined2 *p2)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  undefined2 uVar4;
  Boolean BVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  Point PStack_2a;
  Rect RStack_26;
  Handle ppcStack_1e;
  short sStack_1a;
  DialogPtr local_18;
  short *local_14;
  undefined2 *puStack_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_18 = dialogPtr0;
  local_14 = p1;
  puStack_10 = p2;
  if (*p1 == 1) {
    PStack_2a = *(Point *)(p1 + 5);
    _GlobalToLocal(&PStack_2a);
    _GetDialogItem(local_18,3,&sStack_1a,&ppcStack_1e,&RStack_26);
    BVar5 = _PtInRect(PStack_2a,&RStack_26);
    if (BVar5 != 0) {
      sStack_1a = LClickGlue();
      _GetDialogItem(local_18,1,&sStack_1a,&ppcStack_1e,&RStack_26);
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
        frameMarker = (undefined *)((int)register_SP + -4);
        _SysBeep(1);
        return 0;
      }
    }
    frameMarker = (undefined *)((int)register_SP + -4);
    iVar2 = ListHasSelection(gDlgList);
    if (iVar2 == 0) {
      _SysBeep(1);
      *puStack_10 = 0;
    }
    else {
      *puStack_10 = 1;
    }
    return -1;
  }
  return 0;
}


