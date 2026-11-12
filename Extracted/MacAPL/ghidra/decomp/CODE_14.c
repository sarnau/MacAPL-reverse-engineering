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
  Rect textRect;
  GrafPtr savedPort;
  Ptr text;
  APLValueHandle siText;
  int savedTask;
  APLError err;
  WindowPtr windowArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  windowArg = siWindow;
  _GetPort(&savedPort);
  _SetPort(&windowArg->port);
  savedTask = (int)gCurTask;
  LVar3 = _GetWRefCon(windowArg);
  gCurTask = (short)LVar3;
  err = NewValue(&siText,(char *)0x0,tChar,1,0);
  (*siText)[1].size = 0;
  QuadSI_Get(siText);
  _HLock((Handle)siText);
  text = (Ptr)((int)&(*siText)[1].size + (uint)(byte)((*siText)->rank << 2));
  uVar1 = (windowArg->port).portRect.top;
  uVar2 = (windowArg->port).portRect.left;
  textRect.bottom = (windowArg->port).portRect.bottom;
  textRect.right = (windowArg->port).portRect.right;
  textRect.top = uVar1 + 0x10;
  textRect.left = uVar2;
  _TETextBox(text,(*siText)[1].size,&textRect,0);
  DisposeValue(siText);
  IVar4 = _GetControlValue(gTasks[gCurTask].siSpeedControl);
  _Delay((int)IVar4);
  _SetPort(savedPort);
  gCurTask = savedTask._2_2_;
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
               (Handle)DefineName((SymbolTableHandle)0x0,obj,(SymbolTableHandle *)0x0,(int *)0x0);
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
  short *in_stack_00000004;
  EventRecord *in_stack_00000008;
  DialogPtr in_stack_0000000c;
  
  EditObjectDlgFilter(in_stack_0000000c,in_stack_00000008,in_stack_00000004);
  return;
}


// ==== EditObjectDlgFilter @ 000e08c2  size 550  callers: EditObjectDlgFilterGlue

/* Filter for the Edit Object (quad-EDIT name) dialog: on keys and item hits reads the name item and
   enables OK.
    BUG: GetDialogItemText writes a Str255 into a 54-byte buffer at A6-$5C ($E0910, $E0AB0), the
   bottom of the frame:
    a name over 53 characters overwrites the locals and saved argument registers, ~90 reach the
   saved A6/return. */

short __consulair EditObjectDlgFilter(DialogPtr dialog,EventRecord *event,short *itemHit)

{
  uint uVar1;
  char cVar4;
  short sVar3;
  int iVar2;
  Boolean BVar5;
  Byte itemText [54];
  Point where_or_cell;
  Rect itemRect;
  ControlHandle item;
  short itemType_or_hilite;
  DialogPtr dlgArg;
  EventRecord *eventArg;
  short *itemHitArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = itemText + 0x5c;
  savedA5 = &A5;
  dlgArg = dialog;
  eventArg = event;
  itemHitArg = itemHit;
  if (event->what == mouseDown) {
    where_or_cell = event->where;
    _GlobalToLocal(&where_or_cell);
    _GetDialogItem(dlgArg,5,&itemType_or_hilite,(Handle *)&item,&itemRect);
    BVar5 = _PtInRect(where_or_cell,&itemRect);
    if (BVar5 != 0) {
      itemType_or_hilite = LClickGlue();
      sVar3 = LGetSelectGlue();
      if (sVar3 != 0) {
        _GetDialogItem(dlgArg,3,&itemRect.top,(Handle *)&item,&itemRect);
        _SetDialogItemText((Handle)item,&strEmptyP_E1E44);
      }
      if (itemType_or_hilite != 0) {
        return -1;
      }
    }
  }
  else {
    frameMarker = itemText + 0x5c;
    if (event->what == keyDown) {
      uVar1 = event->message & 0xff;
      if (uVar1 != 3) {
        if (uVar1 == 9) {
          *itemHit = 0x28;
          return -1;
        }
        if (uVar1 != 0xd) {
          where_or_cell.v = 0;
          where_or_cell.h = 0;
          frameMarker = itemText + 0x5c;
          sVar3 = LGetSelectGlue();
          if (sVar3 != 0) {
            LSetSelectGlue();
          }
          goto LAB_000e0a80;
        }
      }
      frameMarker = itemText + 0x5c;
      iVar2 = ListHasSelection(gDlgList);
      if (iVar2 == 0) {
        _GetDialogItem(dlgArg,3,&itemRect.top,(Handle *)&item,&itemRect);
        _GetDialogItemText((Handle)item,itemText);
        if (itemText[0] == 0) {
          cVar4 = -1;
        }
        else {
          cVar4 = '\0';
        }
        itemType_or_hilite = (short)cVar4;
        _GetDialogItem(dlgArg,1,&itemRect.top,(Handle *)&item,&itemRect);
        _HiliteControl(item,itemType_or_hilite);
        if (itemType_or_hilite == 0) {
          *itemHitArg = 1;
          return -1;
        }
        _SysBeep(1);
        *itemHitArg = 0;
      }
      else {
        *itemHitArg = 1;
      }
      return -1;
    }
  }
LAB_000e0a80:
  iVar2 = ListHasSelection(gDlgList);
  if (iVar2 == 0) {
    _GetDialogItem(dlgArg,3,&itemRect.top,(Handle *)&item,&itemRect);
    _GetDialogItemText((Handle)item,itemText);
    if (itemText[0] == 0) {
      cVar4 = -1;
    }
    else {
      cVar4 = '\0';
    }
    itemType_or_hilite = (short)cVar4;
  }
  else {
    itemType_or_hilite = 0;
  }
  _GetDialogItem(dlgArg,1,&itemRect.top,(Handle *)&item,&itemRect);
  _HiliteControl(item,itemType_or_hilite);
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

/* Edit > Copy Objects...: SFGetFile for a workspace, then a dialog listing objects (checkbox 'skip
   existing names').
    BUG: copies nothing. The list is filled from the current workspace's own symbol table, not the
   chosen file, so
    'skip existing' hides every entry (each is found by LookupName); STR 340 '(empty list)' is drawn
   over the list
    every time; on OK the selection is read with LGetCell's data length 0, the checkbox is read, and
   it returns. */

void __consulair CmdCopyObjects(void)

{
  APLValue *pAVar1;
  SymbolTableHandle value;
  int iVar2;
  Size len;
  APLError AVar3;
  short sVar4;
  ListHandle extraout_A0;
  INTEGER IVar5;
  StringHandle h;
  Point where;
  SFReply reply;
  APLValue *v;
  SymEntry *entry;
  SymbolTableHandle symtab;
  OSType typeList;
  int i;
  int count;
  Cell cell;
  ControlHandle okButton;
  ControlHandle checkBox;
  int skipExisting;
  Handle itemH;
  Rect dataBounds;
  Rect box;
  Str255 name;
  StringHandle msg;
  short itemType_or_len;
  short itemHit;
  WindowPtr front;
  DialogPtr dlg;
  undefined *frameMarker;
  
  frameMarker = name + 0x11a;
  front = _FrontWindow();
  if (front->windowKind == kMacAPLSession) {
    _InitCursor();
    dlg = _GetNewDialog(0x15a,(void *)0x0,(WindowPtr)0xffffffff);
    _DrawDialog(dlg);
    SFGetFile();
    _DisposeDialog(dlg);
    if (reply.good != 0) {
      SetWatchCursor();
      _GetWTitle(gTasks[gCurTask].window,name);
      _ParamText(reply.fName,name,&strEmptyP_E1E44,&strEmptyP_E1E44);
      _InitCursor();
      dlg = _GetNewDialog(0x159,(void *)0x0,(WindowPtr)0xffffffff);
      _GetDialogItem(dlg,3,&itemType_or_len,(Handle *)&checkBox,&box);
      _GetDialogItem(dlg,1,&itemType_or_len,(Handle *)&okButton,&box);
      IVar5 = _GetControlValue(checkBox);
      if (IVar5 == 0) {
        skipExisting = 0;
      }
      else {
        skipExisting = -1;
      }
      _SetPort((GrafPtr)dlg);
      _GetDialogItem(dlg,4,&itemType_or_len,&itemH,&box);
      box.right = box.right + -0xf;
      _SetRect(&dataBounds,0,0,1,0);
      LNewGlue();
      gDlgList = extraout_A0;
      (*extraout_A0)->selFlags = (*extraout_A0)->selFlags | 0x54;
      _GetDialogItem(dlg,1,&itemType_or_len,&itemH,&box);
      _InsetRect(&box,-4,-4);
      _PenSize(3,3);
      _FrameRoundRect(&box,0x10,0x10);
      _PenNormal();
      _GetDialogItem(dlg,4,&itemType_or_len,&itemH,&box);
      _InsetRect(&box,-1,-1);
      _FrameRect(&box);
      _HiliteControl(okButton,0xff);
      _GetDialogItem(dlg,4,&itemType_or_len,&itemH,&box);
      _GetDialogItem(dlg,4,&itemType_or_len,&itemH,&box);
LAB_000e11e4:
      SetWatchCursor();
      LDelRowGlue();
      LDoDrawGlue();
      value = (*gTasks[gCurTask].wsRoot)->symbols;
      iVar2 = ValueCount((APLValueHandle)value);
      _HLock((Handle)value);
      entry = (SymEntry *)((int)&(*value)->count + (uint)(byte)(((*value)->hdr).rank << 2));
      for (i = 0; i < iVar2; i = i + 1) {
        pAVar1 = *entry->value;
        if ((((pAVar1->flags & vfHidden) == vfNone) && ((pAVar1->flags2 & vf2NoValue) == vf2None))
           && ((pAVar1->type != tFunction || (pAVar1->sysId == sidNone)))) {
          if (skipExisting != 0) {
            _HLock(pAVar1->name);
            len = _GetHandleSize(pAVar1->name);
            AVar3 = LookupName((HandleVectorHandle)0x0,*pAVar1->name,len,(APLValueHandle *)0x0,
                               (SymbolTableHandle *)0x0,(int *)0x0);
            if (AVar3 == errNone) {
              _HUnlock(pAVar1->name);
              goto LAB_000e139a;
            }
            _HUnlock(pAVar1->name);
          }
          _HLock((Handle)entry->value);
          LAddRowGlue();
          _HLock(pAVar1->name);
          if (pAVar1->type == tFunction) {
            LAddToCellGlue();
          }
          else {
            LAddToCellGlue();
          }
          _GetHandleSize(pAVar1->name);
          LAddToCellGlue();
          _HUnlock(pAVar1->name);
          _HUnlock((Handle)entry->value);
        }
LAB_000e139a:
        entry = entry + 1;
      }
      _HUnlock((Handle)value);
      LDoDrawGlue();
      _InvalRect(&box);
      LDrawGlue();
      LUpdateGlue();
      h = _GetString(0x154);
      _HLock((Handle)h);
      _MoveTo(box.left + 4,box.top + 0x10);
      _DrawString(*h);
      _HUnlock((Handle)h);
      _HPurge((Handle)h);
      _InitCursor();
      do {
        _ModalDialog(CopyObjectsDlgFilterGlue,&itemHit);
        if (itemHit != 1) {
          if (itemHit == 2) {
            LDisposeGlue();
            _DisposeDialog(dlg);
            return;
          }
          if (itemHit == 3) {
            IVar5 = _GetControlValue(checkBox);
            if (IVar5 == 0) {
              skipExisting = -1;
              _SetControlValue(checkBox,1);
            }
            else {
              skipExisting = 0;
              _SetControlValue(checkBox,0);
            }
            goto LAB_000e11e4;
          }
          if ((itemHit != 5) && (itemHit == 0x28)) goto LAB_000e148c;
        }
        if (itemHit != 0) {
          name[0] = 0;
          sVar4 = LGetSelectGlue();
          if (sVar4 != 0) {
            itemType_or_len = 0;
            LGetCellGlue();
            name[0] = (Byte)itemType_or_len;
          }
          itemType_or_len = _GetControlValue(checkBox);
          LDisposeGlue();
          _DisposeDialog(dlg);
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
  if (skipExisting == 0) {
    skipExisting = -1;
    _SetControlValue(checkBox,1);
  }
  else {
    skipExisting = 0;
    _SetControlValue(checkBox,0);
  }
  goto LAB_000e11e4;
}


// ==== CopyObjectsDlgFilterGlue @ 000e154c  size 20  callers: 

/* ModalDialog filter glue (CmdCopyObjects): pops (dialog, event, itemHit) into D0-D2, calls
   CopyObjectsDlgFilter, stores its D0 as the Pascal result */

void CopyObjectsDlgFilterGlue(short *param_1,EventRecord *param_2,DialogPtr param_3)

{
  CopyObjectsDlgFilter(param_3,param_2,param_1);
  return;
}


// ==== CopyObjectsDlgFilter @ 000e1564  size 282  callers: CopyObjectsDlgFilterGlue

/*  [high; E_ui] */

short __consulair CopyObjectsDlgFilter(DialogPtr dialog,EventRecord *event,short *itemHit)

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
  short itemType_or_dblClick;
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
    _GetDialogItem(dlgArg,4,&itemType_or_dblClick,&item,&itemRect);
    BVar5 = _PtInRect(where,&itemRect);
    if (BVar5 != 0) {
      itemType_or_dblClick = LClickGlue();
      _GetDialogItem(dlgArg,1,&itemType_or_dblClick,&item,&itemRect);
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
        frameMarker = (undefined *)((int)register_SP + -4);
        _SysBeep(1);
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


// ==== FillObjectList @ 000e1686  size 764  callers: CmdEditObject,CmdPrintObjects,FillObjectList,ObjectListCommand

/*  [high; E_ui] */

int __consulair FillObjectList(ListHandle list,int kind)

{
  APLValue *pAVar1;
  SymbolTableHandle value;
  int iVar2;
  APLValue *val;
  SymEntry *entry;
  SymbolTableHandle symtab;
  int showPrefix;
  int i;
  int symCount;
  Cell cell;
  ListHandle listArg;
  int filterKind;
  undefined *savedA5;
  undefined *frameMarker;
  
  LDelRowGlue();
  value = (*gTasks[gCurTask].wsRoot)->symbols;
  iVar2 = ValueCount((APLValueHandle)value);
  _HLock((Handle)value);
  entry = (SymEntry *)((int)&(*value)->count + (uint)(byte)(((*value)->hdr).rank << 2));
  cell.v = 0;
  i = 0;
  do {
    if (iVar2 <= i) {
      _HUnlock((Handle)value);
      return (int)cell.v;
    }
    pAVar1 = *entry->value;
    if ((pAVar1->flags2 & vf2NoValue) == vf2None) {
      switch(kind) {
      case 0:
        if (((pAVar1->sysId != sidNone) || ((pAVar1->flags & vfHidden) == vfNone)) &&
           ((pAVar1->flags2 & vf2Permanent) == vf2None)) {
          showPrefix = -1;
LAB_000e18dc:
          _HLock((Handle)entry->value);
          LAddRowGlue();
          if (showPrefix != 0) {
            if (pAVar1->type == tFunction) {
              LAddToCellGlue();
            }
            else {
              LAddToCellGlue();
            }
          }
          _HLock(pAVar1->name);
          _GetHandleSize(pAVar1->name);
          LAddToCellGlue();
          _HUnlock(pAVar1->name);
          cell.v = cell.v + 1;
          _HUnlock((Handle)entry->value);
        }
        break;
      case 1:
        if (((((pAVar1->flags & vfHidden) == vfNone) && (pAVar1->type == tFunction)) &&
            (pAVar1->sysId == sidNone)) && ((pAVar1->flags & vfLocked) == vfNone)) {
          showPrefix = 0;
          goto LAB_000e18dc;
        }
        break;
      case 2:
        if ((((pAVar1->flags & vfHidden) == vfNone) && (pAVar1->type == tChar)) &&
           ((pAVar1->rank < 2 && ((pAVar1->flags & vfLocked) == vfNone)))) {
          showPrefix = 0;
          goto LAB_000e18dc;
        }
        break;
      case 3:
        if ((((pAVar1->flags & vfHidden) == vfNone) && ((pAVar1->flags & vfSystem) == vfNone)) &&
           (pAVar1->sysId == sidNone)) {
          showPrefix = -1;
          goto LAB_000e18dc;
        }
        break;
      case 4:
        if ((((pAVar1->flags & vfHidden) == vfNone) && ((pAVar1->flags & vfLocked) == vfNone)) &&
           (pAVar1->sysId == sidNone)) {
          showPrefix = -1;
          goto LAB_000e18dc;
        }
        break;
      case 5:
        if (((pAVar1->flags & vfHidden) == vfNone) && (pAVar1->sysId == sidNone)) {
          showPrefix = -1;
          goto LAB_000e18dc;
        }
        break;
      default:
        return 0;
      }
    }
    entry = entry + 1;
    i = i + 1;
  } while( true );
}


// ==== ObjectListCommand @ 000e1994  size 882  callers: CmdExpungeObjects,CmdHideObjects,CmdLockObjects

/* expunge/lock/hide [high; E_ui] */

void __consulair ObjectListCommand(int n0)

{
  int iVar1;
  short sVar2;
  ListHandle extraout_A0;
  StringHandle h;
  int objCount;
  Cell cellSize_or_cell;
  ControlHandle okButton;
  int item_or_err;
  APLValueHandle value;
  Rect dataBounds;
  Rect itemRect;
  Str255 title;
  Str255 prompt;
  StringHandle emptyMsg;
  short itemType_or_cellLen;
  short itemHit_or_cellOffset;
  WindowPtr front;
  DialogPtr dlg;
  int command;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = prompt + 0x11e;
  savedA5 = &A5;
  command = n0;
  front = _FrontWindow();
  if (front->windowKind == kMacAPLSession) {
    SetWatchCursor();
    GetIndString();
    _GetWTitle(front,title);
    _ParamText(prompt,title,&strEmptyP_E1E44,&strEmptyP_E1E44);
    dlg = _GetNewDialog(0x15b,(void *)0x0,(WindowPtr)0xffffffff);
    _GetDialogItem(dlg,1,&itemType_or_cellLen,(Handle *)&okButton,&itemRect);
    _SetPort((GrafPtr)dlg);
    _GetDialogItem(dlg,3,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    itemRect.right = itemRect.right + -0xf;
    _SetRect(&dataBounds,0,0,1,0);
    LNewGlue();
    gDlgList = extraout_A0;
    (*extraout_A0)->selFlags = (*extraout_A0)->selFlags | 0x54;
    _GetDialogItem(dlg,1,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    _InsetRect(&itemRect,-4,-4);
    _PenSize(3,3);
    _FrameRoundRect(&itemRect,0x10,0x10);
    _PenNormal();
    _GetDialogItem(dlg,3,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    _InsetRect(&itemRect,-1,-1);
    _FrameRect(&itemRect);
    _HiliteControl(okButton,0xff);
    _GetDialogItem(dlg,3,&itemType_or_cellLen,(Handle *)&item_or_err,&itemRect);
    SetWatchCursor();
    LDelRowGlue();
    LDoDrawGlue();
    iVar1 = FillObjectList(gDlgList,command);
    LDoDrawGlue();
    _InvalRect(&itemRect);
    LDrawGlue();
    LUpdateGlue();
    if (iVar1 == 0) {
      h = _GetString(0x154);
      _HLock((Handle)h);
      _MoveTo(itemRect.left + 4,itemRect.top + 0x10);
      _DrawString(*h);
      _HUnlock((Handle)h);
      _HPurge((Handle)h);
    }
    _InitCursor();
    do {
      _ModalDialog(ObjectListDlgFilterGlue,&itemHit_or_cellOffset);
      if ((itemHit_or_cellOffset != 1) && (itemHit_or_cellOffset == 2)) {
        LDisposeGlue();
        _DisposeDialog(dlg);
        return;
      }
    } while (itemHit_or_cellOffset == 0);
    do {
      sVar2 = LGetSelectGlue();
      if (sVar2 == 0) break;
      LFindGlue();
      _HLock((Handle)(*gDlgList)->cells);
      item_or_err = LookupName((HandleVectorHandle)0x0,
                               (char *)(**(*gDlgList)->cells + itemHit_or_cellOffset + 1),
                               (int)(short)(itemType_or_cellLen + -1),&value,
                               (SymbolTableHandle *)0x0,(int *)0x0);
      _HUnlock((Handle)(*gDlgList)->cells);
      if (command == 3) {
        item_or_err = RemoveName((SymbolTableHandle)0x0,value,0);
        if (item_or_err == errNone) {
          item_or_err = DisposeValue(value);
        }
      }
      else {
        if (command == 4) {
          (*value)->flags = (*value)->flags | vfLocked;
        }
        else if (command != 5) goto LAB_000e1cde;
        (*value)->flags = (*value)->flags | vfHidden;
      }
LAB_000e1cde:
      sVar2 = LNextCellGlue();
    } while (sVar2 != 0);
    LDisposeGlue();
    _DisposeDialog(dlg);
  }
  else {
    _SysBeep(1);
  }
  return;
}


// ==== ObjectListDlgFilterGlue @ 000e1d0a  size 20  callers: 

/* ModalDialog filter glue (ObjectListCommand): pops (dialog, event, itemHit) into D0-D2, calls
   ObjectListDlgFilter, stores its D0 as the Pascal result */

void ObjectListDlgFilterGlue(short *param_1,EventRecord *param_2,DialogPtr param_3)

{
  ObjectListDlgFilter(param_3,param_2,param_1);
  return;
}


// ==== ObjectListDlgFilter @ 000e1d22  size 282  callers: ObjectListDlgFilterGlue

/* Filter for the object-list dialogs (copy/print/erase lists): clicks in the list (item 3)
   re-hilite OK (item 1) by ListHasSelection; Return/Enter = OK when something is selected (else
   beep), Tab -> item $28 (toggle), other keys beep */

short __consulair ObjectListDlgFilter(DialogPtr dialog,EventRecord *event,short *itemHit)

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
  short itemType_or_dblClick;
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
    _GetDialogItem(dlgArg,3,&itemType_or_dblClick,&item,&itemRect);
    BVar5 = _PtInRect(where,&itemRect);
    if (BVar5 != 0) {
      itemType_or_dblClick = LClickGlue();
      _GetDialogItem(dlgArg,1,&itemType_or_dblClick,&item,&itemRect);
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
        frameMarker = (undefined *)((int)register_SP + -4);
        _SysBeep(1);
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


