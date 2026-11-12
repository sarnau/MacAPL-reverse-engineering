// ==== InputAvailable @ 00050000  size 74  callers: InputAvailable,ReadLineChar

/* non-zero when the task's input queue has a character */

int __consulair InputAvailable(void)

{
  int iVar1;
  undefined *frameMarker;
  
  if (gTasks[gCurTask].inputMode == 1) {
    FlushSessionOutput();
    iVar1 = *(int *)(*gTasks[gCurTask].inputQueue + 4);
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


// ==== GetInputChar @ 0005004e  size 106  callers: GetInputChar,ReadLineChar

/* next character from the task's input queue */

TokenByte __consulair GetInputChar(void)

{
  Ptr pcVar1;
  TokenByte TVar2;
  undefined *frameMarker;
  
  if (gTasks[gCurTask].inputMode == 1) {
    pcVar1 = *gTasks[gCurTask].inputQueue;
    if (*(int *)(pcVar1 + 4) == 0) {
      TVar2 = 0;
    }
    else {
      *(int *)(pcVar1 + 4) = *(int *)(pcVar1 + 4) + -1;
      *(int *)(pcVar1 + 0xc) = *(int *)(pcVar1 + 0xc) + 1;
      TVar2 = pcVar1[*(int *)(pcVar1 + 0xc) + 0xf];
    }
  }
  else {
    TVar2 = 0;
  }
  return TVar2;
}


// ==== FlushSessionOutput @ 000500bc  size 202  callers: FlushSessionOutput,InputAvailable,PutChar,ReportAPLError

/*  [high; E_ui] */

void __consulair FlushSessionOutput(void)

{
  Ptr pcVar1;
  Handle h;
  LONGINT ln;
  TEHandle teh;
  undefined *frameMarker;
  
  h = gTasks[gCurTask].outputBuffer;
  pcVar1 = *h;
  ln = *(LONGINT *)(pcVar1 + 4);
  if (*(int *)(pcVar1 + 4) != 0) {
    _HLock(h);
    teh = gTasks[gCurTask].te;
    _TESetSelect(0x7fff,0x7fff,teh);
    _TEInsert(pcVar1 + *(int *)(pcVar1 + 0xc) + 0x10,ln,teh);
    _TESetSelect(0x7fff,0x7fff,teh);
    pcVar1[0xc] = '\0';
    pcVar1[0xd] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0xf] = '\0';
    pcVar1[8] = '\0';
    pcVar1[9] = '\0';
    pcVar1[10] = '\0';
    pcVar1[0xb] = '\0';
    pcVar1[4] = '\0';
    pcVar1[5] = '\0';
    pcVar1[6] = '\0';
    pcVar1[7] = '\0';
    _HUnlock(h);
    TEShowCaret(gTasks[gCurTask].te);
  }
  return;
}


// ==== TECurrentColumn @ 00050186  size 90  callers: PutChar,ReportAPLError,TECurrentColumn

/* Column of the insertion end: 0 if the last character is CR, else teLength - lineStarts[nLines-1].
   Reads the byte before the text when teLength = 0. */

int __consulair TECurrentColumn(TEHandle te)

{
  TEPtr pTVar1;
  int iVar2;
  undefined *savedA5;
  undefined *frameMarker;
  
  pTVar1 = *te;
  if ((*pTVar1->hText)[(short)(pTVar1->teLength + -1)] == '\r') {
    iVar2 = 0;
  }
  else {
    iVar2 = (int)(short)(pTVar1->teLength - pTVar1->lineStarts[(short)(pTVar1->nLines + -1)]);
  }
  return iVar2;
}


// ==== PutChar @ 000501e0  size 284  callers: CmdPrintObjects,DisplayValue,DisplayValueLine,DumpSymbolTable,LoadWorkspaceFile,PrintFunctionLine,PutChar,PutChars,ReadLineChar,ReportAPLError

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* output-mode dispatch, ⎕PW wrap [high; E_ui] */

APLError __consulair PutChar(TokenCode token)

{
  Handle h0;
  undefined1 uVar1;
  int iVar2;
  APLError AVar3;
  OSErr OVar4;
  Handle outBuf;
  TokenCode tokenArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  iVar2 = gTasks[gCurTask].outputMode;
  tokenArg._3_1_ = (undefined1)token;
  tokenArg = token;
  if (iVar2 == 1) {
    h0 = gTasks[gCurTask].outputBuffer;
    if ((undefined1)tokenArg == 8) {
      frameMarker = (undefined *)((int)register_SP + -4);
      FlushSessionOutput();
      _TEKey((short)(char)(undefined1)tokenArg,gTasks[gCurTask].te);
    }
    else {
      uVar1 = (undefined1)tokenArg;
      CharQueueAppend(h0,uVar1);
      if ((undefined1)tokenArg == 0xd) {
        FlushSessionOutput();
      }
      else {
        iVar2 = TECurrentColumn(gTasks[gCurTask].te);
        if (gTasks[gCurTask].quadPW <= *(int *)(*h0 + 4) + iVar2) {
          AVar3 = PutChar(tokCR);
          return AVar3;
        }
      }
    }
  }
  else if (iVar2 == 6) {
    frameMarker = (undefined *)((int)register_SP + -4);
    OVar4 = _PtrAndHand((byte *)((int)&tokenArg + 3),gTasks[gCurTask].captureHandle,1);
    if (OVar4 != noErr) {
      return errWSFull;
    }
  }
  else {
    if (iVar2 != 7) {
      return errNotInThisVersion;
    }
    uVar1 = (undefined1)tokenArg;
    frameMarker = (undefined *)((int)register_SP + -4);
    PrintChar(uVar1);
  }
  return errNone;
}


// ==== PutChars @ 00050300  size 52  callers: CmdPrintObjects,DisplayValue,DumpSymbolTable,InterpStep,LoadWorkspaceFile,PrintFunctionLine,PrintInputPrompt,PutChars,ReportAPLError

/* PutChar(text[0..len-1]); always returns errNone (D0 = the exhausted counter), PutChar errors are
   ignored; len < 0 would loop ~2^32 times */

APLError __consulair PutChars(TokenByte *text,int len)

{
  TokenByte *p;
  int n;
  undefined *savedA5;
  undefined *frameMarker;
  
  p = text;
  n = len;
  while( true ) {
    if (n == 0) break;
    PutChar((int)(short)(char)*p);
    p = p + 1;
    n = n + -1;
  }
  return errNone;
}


// ==== NewValue @ 00050334  size 956  callers: AssignIndexed,AssignName,BuildIndexList_Dead,CatenateAlongAxis,CatenateBitMatrices,CloseEditWindow,CmdEditObject,CollectIndexList,CompileFunctionText,MonCeiling,MonExponential,MonFactorial,MonFloor,MonMagnitude,MonNaturalLog,MonNegate,MonPiTimes,MonReciprocal,MonSignum,NewValue,NewWorkspace,NewWorkspaceTask,ObjToByteBool,ObjToInteger,ObjToPackedBool,OpInnerProduct,OpOuterProduct,OpReduce,OpScan,ParseNumericLiteral,PrimCompress,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicTake,PrimExpand,PrimGradeDown,PrimGradeUp,PrimIndex,PrimIndexOf,PrimMembership,PrimMonadicFormat,PrimMonadicIota,PrimMonadicNot,PrimMonadicTranspose,PrimRavel,PrimReshape,PrimShape,QuadLoadCommon,ScalarDyadic,SysCR,SysEX,SysFX,SysHIDE,SysLOCK,SysMAC,SysNC,SysNL,SysSTOP,SysTRACE,SysVR,TokenizeLine,UpdateSIWindow

/* Create a value: size = $10 + (byte)(4*rank) + data, data = count * gElemSize[type]; for tBits /
   tPictureBits the width
    comes from the global gScalarExtent (<= $7FFF else errLength): rowBytes = 2*ceil(width/16), data
   = rowBytes*(count/width)
    + 14 (an embedded BitMap: rowBytes, bounds 0,0,rows,width; baseAddr not set). NewHandle (not
   cleared) -> errWSFull.
    Header: size, type, rank, sysId 0, flags 0, flags2 0. No name: vfTemporary. Name (C string):
   copied into a handle;
    a byte $EF anywhere in it sets vfHidden. Shape zeroed (callers set it).
   tSymbolTable/tValueStack/tExecStack: rank 1,
    shape = count. tFunction with count: vfHasChildren and items[0] = a new symbol table (not
   temporary). tWorkspace:
    vfHasChildren, 3 items '$Wsy' symbols, '$WSI' exec stack, '$Wos' value stack. On an error the
   block (and the name
    or children made so far) is leaked and *result is not set. */

APLError __consulair NewValue(APLValueHandle *result,char *name,APLType type,byte rank,uint count)

{
  APLValue *pAVar1;
  byte *pbVar2;
  int size;
  uint a;
  byte bVar3;
  APLValueHandle h;
  Handle ppcVar4;
  UDivResult UVar5;
  short rowBytes;
  APLError err;
  uint i_or_nameLen;
  uint dataBytes;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (type == tBits || type == tPictureBits) {
    if (0x7fff < gScalarExtent) {
      return errLength;
    }
    if (count == 0) {
      dataBytes = 0;
    }
    else {
      a = ((int)(short)((gScalarExtent & 0xfU) != 0) + ((uint)gScalarExtent >> 4)) * 2;
      rowBytes = (short)a;
      UVar5 = LDIVU(gScalarExtent,count);
      dataBytes = LMULU(a,UVar5.quot);
    }
    dataBytes = dataBytes + 0xe;
  }
  else {
    dataBytes = LMULU(count,(uint)gElemSize[type]);
  }
  size = (byte)(rank << 2) + dataBytes + 0x10;
  h = (APLValueHandle)_NewHandle(size);
  if (h == (APLValueHandle)0x0) {
    return errWSFull;
  }
  _HLock((Handle)h);
  pAVar1 = *h;
  pAVar1->size = size;
  pAVar1->type = type;
  pAVar1->rank = rank;
  pAVar1->sysId = sidNone;
  pAVar1->flags = vfNone;
  pAVar1->flags2 = vf2None;
  pAVar1->reserved = 0;
  if (name == (char *)0x0) {
    pAVar1->name = (Handle)0x0;
    pAVar1->flags = pAVar1->flags | vfTemporary;
  }
  else {
    i_or_nameLen = CStrLen(name);
    ppcVar4 = _NewHandle(i_or_nameLen);
    pAVar1->name = ppcVar4;
    if (pAVar1->name == (Handle)0x0) {
      err = errWSFull;
      goto LAB_000506f2;
    }
    _BlockMove(name,*pAVar1->name,i_or_nameLen);
    pAVar1->flags =
         pAVar1->flags &
         (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
    while (i_or_nameLen != 0) {
      i_or_nameLen = i_or_nameLen - 1;
      if (name[i_or_nameLen] == -0x11) {
        pAVar1->flags = pAVar1->flags | vfHidden;
      }
    }
  }
  for (i_or_nameLen = 0; i_or_nameLen < rank; i_or_nameLen = i_or_nameLen + 1) {
    (&pAVar1[1].size)[i_or_nameLen] = 0;
  }
  switch(type) {
  case tSymbolTable:
  case tValueStack:
  case tExecStack:
    pAVar1->rank = 1;
    pAVar1[1].size = count;
    break;
  case tFunction:
    pAVar1->rank = 1;
    pAVar1[1].size = count;
    if (count != 0) {
      pAVar1->flags = pAVar1->flags | vfHasChildren;
      err = NewValue((APLValueHandle *)&pAVar1[1].flags,(char *)0x0,tSymbolTable,1,0);
      if (err != errNone) goto LAB_000506f2;
      pbVar2 = (byte *)(**(int **)&pAVar1[1].flags + 4);
      *pbVar2 = *pbVar2 & 0x7f;
    }
    break;
  case tWorkspace:
    pAVar1->flags = pAVar1->flags | vfHasChildren;
    pAVar1->rank = 1;
    pAVar1[1].size = 3;
    err = NewValue((APLValueHandle *)&pAVar1[1].flags,"$Wsy",tSymbolTable,1,0);
    if (((err != errNone) ||
        (err = NewValue((APLValueHandle *)&pAVar1[1].name,"$WSI",tExecStack,1,0), err != errNone))
       || (err = NewValue((APLValueHandle *)&pAVar1[1].type,"$Wos",tValueStack,1,0), err != errNone)
       ) goto LAB_000506f2;
    break;
  case tBits:
  case tPictureBits:
    bVar3 = pAVar1->rank << 2;
    *(undefined2 *)((int)&pAVar1[1].reserved + (uint)bVar3) = 0;
    *(undefined2 *)((int)&pAVar1[1].name + (uint)bVar3) = 0;
    *(undefined2 *)(&pAVar1[1].type + bVar3) = gScalarExtent._2_2_;
    UVar5 = LDIVU(gScalarExtent,count);
    *(short *)((int)&pAVar1[1].name + bVar3 + 2) = UVar5.quot._2_2_;
    *(ushort *)(&pAVar1[1].flags + bVar3) = rowBytes & 0x7fff;
  }
  *result = h;
  err = errNone;
LAB_000506f2:
  _HUnlock((Handle)h);
  return err;
}


// ==== NewWorkspaceTask @ 00050700  size 1134  callers: LoadWorkspaceFile,NewWorkspace,NewWorkspaceTask

/* Set up gTasks[gCurTask] (NewWorkspace): *wsRootOut = NewValue(tWorkspace, 3 children) named title
   (a Pascal string
    passed as a C name). Session window WIND 323 in the task's windowRecord, kind kMacAPLSession,
   refCon = task, title,
    staggered by (8, 20) per slot. fileInfoValid $FF, fileType 'APLw', version/vRefNum 0, wsName =
   64 bytes from title.
    inputQueue = NewHandle($A6), outputBuffer = NewHandle($110) (not checked; +4..+$F cleared),
   inputLine = '$Wst' empty
    char vector. TE in APL font 242, destRect 1152 wide, crOnly -1; v/h scroll bars. outputMode =
   inputMode = 1, flags:
    TF_INIT set, ZOOMED/08/LINE_PENDING/MODIFIED/NO_RESULT_DISPLAY cleared; editWindowIndex -1,
   siWindow 0, depths 0,
    lineEnd 0; gOpenWSCount++. A failing inputLine returns with wsRoot and the window already set.
    */

APLError __consulair NewWorkspaceTask(WorkspaceHandle *wsRootOut,ConstStringPtr title)

{
  Ptr pcVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  short v;
  APLError AVar10;
  Handle ppcVar11;
  WindowPtr w_00;
  TEHandle ppTVar12;
  ControlHandle ppCVar13;
  Rect destRect;
  Rect viewRect;
  WindowPtr w;
  Ptr buf;
  APLError err;
  WorkspaceHandle ws;
  WorkspaceHandle *wsRootOutArg;
  ConstStringPtr titleArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  wsRootOutArg = wsRootOut;
  titleArg = title;
  AVar10 = NewValue((APLValueHandle *)&ws,(char *)title,tWorkspace,1,3);
  if (AVar10 == errNone) {
    *wsRootOutArg = ws;
    w_00 = _GetNewWindow(0x143,&gTasks[gCurTask].windowRecord,(WindowPtr)0xffffffff);
    gTasks[gCurTask].window = w_00;
    w_00->windowKind = kMacAPLSession;
    _SetWRefCon(w_00,(int)gCurTask);
    _SetWTitle(w_00,titleArg);
    gTasks[gCurTask].fileInfoValid = 0xff;
    gTasks[gCurTask].fileType = 0x41504c77;
    gTasks[gCurTask].fileVersion = 0;
    gTasks[gCurTask].fileVRefNum = 0;
    _BlockMove(titleArg,gTasks[gCurTask].wsName,0x40);
    _SetPort(&w_00->port);
    if (gCurTask != 0) {
      viewRect.top = (w_00->port).portRect.top;
      viewRect.left = (w_00->port).portRect.left;
      viewRect.bottom = (w_00->port).portRect.bottom;
      viewRect.right = (w_00->port).portRect.right;
      _LocalToGlobal((Point *)&viewRect);
      v = gCurTask * 0x14 + viewRect.top;
      viewRect.left = gCurTask * 8 + viewRect.left;
      viewRect.top = v;
      _MoveWindow(w_00,viewRect.left,v,0);
    }
    ppcVar11 = _NewHandle(0xa6);
    gTasks[gCurTask].inputQueue = ppcVar11;
    pcVar1 = *gTasks[gCurTask].inputQueue;
    pcVar1[0xc] = '\0';
    pcVar1[0xd] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0xf] = '\0';
    pcVar1[4] = '\0';
    pcVar1[5] = '\0';
    pcVar1[6] = '\0';
    pcVar1[7] = '\0';
    pcVar1[8] = '\0';
    pcVar1[9] = '\0';
    pcVar1[10] = '\0';
    pcVar1[0xb] = '\0';
    ppcVar11 = _NewHandle(0x110);
    gTasks[gCurTask].outputBuffer = ppcVar11;
    pcVar1 = *gTasks[gCurTask].outputBuffer;
    pcVar1[0xc] = '\0';
    pcVar1[0xd] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0xf] = '\0';
    pcVar1[4] = '\0';
    pcVar1[5] = '\0';
    pcVar1[6] = '\0';
    pcVar1[7] = '\0';
    pcVar1[8] = '\0';
    pcVar1[9] = '\0';
    pcVar1[10] = '\0';
    pcVar1[0xb] = '\0';
    AVar10 = NewValue((APLValueHandle *)&gTasks[gCurTask].inputLine,"$Wst",tChar,1,0);
    if (AVar10 == errNone) {
      _TextFont(0xf2);
      viewRect.top = (w_00->port).portRect.top;
      viewRect.left = (w_00->port).portRect.left;
      uVar2 = (w_00->port).portRect.bottom;
      uVar6 = (w_00->port).portRect.right;
      destRect.bottom = uVar2 + -0xf;
      viewRect.bottom = destRect.bottom;
      viewRect.right = uVar6 + -0xf;
      destRect.top = viewRect.top;
      destRect.left = viewRect.left + 4;
      destRect.right = 0x480;
      ppTVar12 = _TENew(&destRect,&viewRect);
      gTasks[gCurTask].te = ppTVar12;
      (*gTasks[gCurTask].te)->crOnly = -1;
      uVar3 = (w_00->port).portRect.top;
      uVar4 = (w_00->port).portRect.bottom;
      uVar7 = (w_00->port).portRect.right;
      viewRect.bottom = uVar4 + -0xe;
      viewRect.right = uVar7 + 1;
      viewRect.top = uVar3 + -1;
      viewRect.left = uVar7 + -0xf;
      ppCVar13 = _NewControl(w_00,&viewRect,(ConstStringPtr)"",-1,0,0,destRect.bottom + -0xc,0x10,0)
      ;
      gTasks[gCurTask].vScroll = ppCVar13;
      uVar8 = (w_00->port).portRect.left;
      uVar5 = (w_00->port).portRect.bottom;
      uVar9 = (w_00->port).portRect.right;
      viewRect.top = uVar5 + -0xf;
      viewRect.left = uVar8 + -1;
      viewRect.bottom = uVar5 + 1;
      viewRect.right = uVar9 + -0xe;
      ppCVar13 = _NewControl(w_00,&viewRect,(ConstStringPtr)"",-1,0,0,destRect.right + -7,0x10,0);
      gTasks[gCurTask].hScroll = ppCVar13;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_ZOOMED;
      gTasks[gCurTask].outputMode = 1;
      gTasks[gCurTask].inputMode = 1;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_08;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_MODIFIED;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_INIT;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
      gTasks[gCurTask].editWindowIndex = -1;
      gTasks[gCurTask].siWindow = (WindowPtr)0x0;
      gTasks[gCurTask].valueDepth = 0;
      gTasks[gCurTask].execDepth = 0;
      gTasks[gCurTask].reserved_18E = 0;
      gTasks[gCurTask].lineEnd = (byte *)0x0;
      gOpenWSCount = gOpenWSCount + 1;
      AVar10 = errNone;
    }
  }
  return AVar10;
}


// ==== DisposeValue @ 00050b6e  size 804  callers: AssignIndexed,AssignName,CatenateAlongAxis,CloseEditWindow,CloseFrontWindow,CloseWorkspace,CompileFunctionText,DefineName,DisposeIfTemp,DisposeValue,InterpStep,MonFactorial,MonPiTimes,MonReciprocal,MonRoll,ObjToByteBool,ObjToInteger,ObjToPackedBool,ObjectListCommand,OpInnerProduct,OpOuterProduct,OpReduce,OpScan,ParseNumericLiteral,PrimCompress,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicTake,PrimDyadicTranspose,PrimExpand,PrimGradeDown,PrimGradeUp,PrimIndex,PrimMembership,PrimMonadicFormat,PrimMonadicIota,PrimMonadicNot,PrimMonadicTranspose,PrimRavel,PrimReshape,PrimReverse,PrimReverseFirst,QuadCLIPBOARD_Set,QuadLoadCommon,QuadPICT_Set,ScalarDyadic,SysEX,SysFX,SysNL,SysSTOP,SysTRACE,TokenizeLine,UpdateSIWindow

/* Free a value and what it owns; always errNone.
    gPictBitmap: a temporary one is kept (return); otherwise gPictBitmap = 0 and the picture window
   is closed.
    name handle freed. tTokens: every '%' byte is taken as a constant: DisposeValue(the 4 bytes
   after it), skip 6 bytes but
    count 5 (also hits '%' in comments, reads past the end). tNested / tValueStack:
   DisposeIfTemp(each element).
    tSymbolTable: DisposeValue(each entry's value). tFunction (sysId none): locals table with plain
   DisposeHandle (its
    variables leak), header handle, DisposeValue(each line). tWorkspace: exec stack, value stack,
   symbols.
    tPict: the PicHandle. tExecStack: nothing (items' tokenized lines leak). Finally
   DisposeHandle(value). */

APLError __consulair DisposeValue(APLValueHandle value)

{
  APLValue *pAVar1;
  Handle h;
  int iVar2;
  byte bVar3;
  char *pcVar4;
  undefined4 *puVar5;
  Handle *pppcVar6;
  undefined *frameMarker;
  
  if (value == gPictBitmap) {
    if (((*value)->flags & vfTemporary) != vfNone) {
      return errNone;
    }
    gPictBitmap = (APLValueHandle)0x0;
    if (gPictWindow != (WindowPtr)0x0) {
      _CloseWindow(gPictWindow);
      gPictWindow = (WindowPtr)0x0;
    }
  }
  if ((*value)->name != (Handle)0x0) {
    _DisposeHandle((*value)->name);
  }
  switch((*value)->type) {
  case tTokens:
    _HLock((Handle)value);
    iVar2 = (*value)[1].size;
    pcVar4 = (char *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
    while (0 < iVar2) {
      if (*pcVar4 == '%') {
        DisposeValue(*(APLValueHandle *)(pcVar4 + 1));
        pcVar4 = pcVar4 + 6;
        iVar2 = iVar2 + -5;
      }
      else {
        iVar2 = iVar2 + -1;
        pcVar4 = pcVar4 + 1;
      }
    }
    _HUnlock((Handle)value);
    break;
  case tNested:
  case tValueStack:
    _HLock((Handle)value);
    puVar5 = (undefined4 *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
    iVar2 = ValueCount(value);
    while (iVar2 != 0) {
      if ((APLValueHandle)*puVar5 != (APLValueHandle)0x0) {
        DisposeIfTemp((APLValueHandle)*puVar5);
      }
      puVar5 = puVar5 + 1;
      iVar2 = iVar2 + -1;
    }
    _HUnlock((Handle)value);
    break;
  case tSymbolTable:
    _HLock((Handle)value);
    puVar5 = (undefined4 *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
    iVar2 = ValueCount(value);
    while (iVar2 != 0) {
      DisposeValue((APLValueHandle)*puVar5);
      puVar5 = puVar5 + 2;
      iVar2 = iVar2 + -1;
    }
    _HUnlock((Handle)value);
    break;
  case tFunction:
    if ((*value)->sysId == sidNone) {
      _HLock((Handle)value);
      iVar2 = ValueCount(value);
      if (0 < iVar2) {
        pAVar1 = *value;
        bVar3 = (*value)->rank << 2;
        h = *(Handle *)((int)&pAVar1[1].size + (uint)bVar3);
        if (h != (Handle)0x0) {
          _DisposeHandle(h);
        }
        if (1 < iVar2) {
          pppcVar6 = (Handle *)(&pAVar1[1].flags + bVar3);
          if (*pppcVar6 != (Handle)0x0) {
            _DisposeHandle(*pppcVar6);
          }
          iVar2 = iVar2 + -2;
          while (iVar2 != 0) {
            pppcVar6 = pppcVar6 + 1;
            DisposeValue((APLValueHandle)*pppcVar6);
            iVar2 = iVar2 + -1;
          }
          _HUnlock((Handle)value);
        }
      }
    }
    break;
  case tWorkspace:
    DisposeValue((APLValueHandle)(*value)[1].name);
    DisposeValue(*(APLValueHandle *)&(*value)[1].type);
    DisposeValue(*(APLValueHandle *)&(*value)[1].flags);
    break;
  case tPict:
    _DisposeHandle((*value)[1].name);
  }
  _DisposeHandle((Handle)value);
  return errNone;
}


// ==== DisposeIfTemp @ 00050ea2  size 42  callers: DisplayValue,DisposeIfTemp,DisposeValue,PopAndDispose,PrimCompress,QuadIO_Set,QuadPP_Set,QuadPW_Set,QuadRL_Set,QuadUnnamed1D_Set

/* DisposeValue(value) only when it has vfTemporary (bit 7 of flags); variables, constants
   (TokenizeLine clears the bit) and named values are kept. No NULL check. Temporaries: every
   nameless NewValue, ObjCopyIntoVar(src, 0) copies, and the elements of a ';' list built by
   CollectIndexList (popped values stored as they are: temporaries stay temporaries, variables are
   stored as the variable objects), so a nested array owns its elements. Callers: PopAndDispose,
   DisposeValue (nested / value-stack elements), DisplayValue, PrimCompress, the
   quad-IO/PP/PW/RL/$1D set hooks. */

APLError __consulair DisposeIfTemp(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (((*value)->flags & vfTemporary) == vfNone) {
    AVar1 = errNone;
  }
  else {
    AVar1 = DisposeValue(value);
  }
  return AVar1;
}


// ==== ValueCount @ 00050ecc  size 242  callers: AssignIndexed,AssignName,BuildIndexList_Dead,ByteBoolToFloatInPlace,ByteBoolToIntInPlace,CatenateAlongAxis,CmdCopyObjects,DisplayValue,DisposeValue,FillObjectList,IntToFloatInPlace,InterpStep,LoadWorkspaceFile,LookupName,MonCeiling,MonExponential,MonFactorial,MonFloor,MonMagnitude,MonNaturalLog,MonNegate,MonPiTimes,MonReciprocal,MonRoll,MonSignum,NLCollectFromSymtab,ObjDeepCopy,ObjToByteBool,ObjToInteger,ObjToPackedBool,OpOuterProduct,OpReduce,OpScan,PackedBoolToFloatInPlace,PackedBoolToIntInPlace,PrimBranch,PrimCompress,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicTake,PrimDyadicTranspose,PrimExpand,PrimGradeDown,PrimGradeUp,PrimIndex,PrimIndexOf,PrimMembership,PrimMonadicIota,PrimMonadicNot,PrimMonadicTranspose,PrimRavel,PrimReshape,PrimReverse,PrimReverseFirst,QuadLoadCommon,QuadRL_Set,RemoveName,ReportAPLError,ScalarDyadic,SymTabSearch,SysCR,SysDL,SysDUMP,SysEDIT,SysEX,SysHIDE,SysLOCK,SysNL,SysSTOP,SysTRACE,SysVR,TextToCharMatrix,ValueCount,WS_ReadValueTree

/*  [high; E_ui] */

int __consulair ValueCount(APLValueHandle value)

{
  APLValue *pAVar1;
  APLType AVar2;
  byte bVar3;
  int iVar4;
  DivResult DVar5;
  undefined *savedA5;
  undefined *frameMarker;
  
  pAVar1 = *value;
  AVar2 = pAVar1->type;
  if (AVar2 == tPict) {
    iVar4 = **(int **)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
    iVar4 = LMULS((int)(short)(*(short *)(iVar4 + 8) - *(short *)(iVar4 + 4)),
                  (int)(short)(*(short *)(iVar4 + 6) - *(short *)(iVar4 + 2)));
  }
  else if ((AVar2 == tBits) || (AVar2 == tPictureBits)) {
    bVar3 = pAVar1->rank << 2;
    iVar4 = LMULS((int)*(short *)((int)&pAVar1[1].name + bVar3 + 2),
                  (int)*(short *)(&pAVar1[1].type + bVar3));
  }
  else {
    DVar5 = LDIVS((int)(short)(char)gElemSize[pAVar1->type],
                  (pAVar1->size + -0x10) - (uint)(byte)(pAVar1->rank << 2));
    iVar4 = DVar5.quot;
  }
  return iVar4;
}


// ==== ElementPtr @ 00050fbe  size 94  callers: AssignIndexed,DefineName,ElementPtr,LookupName,ParseNumericLiteral,PeekExec,PeekValue,PokeExec,PopExec,PopValue,PrimIndex,ReadLineChar,RemoveName,SysNL,WS_ReadValueTree

/*  [high; E_ui] */

APLError __consulair ElementPtr(APLValue *value,void **elem,int index)

{
  byte bVar1;
  uint uVar2;
  APLError AVar3;
  int iVar4;
  undefined *frameMarker;
  
  if (index < 0) {
    AVar3 = errDomain;
  }
  else {
    bVar1 = value->rank;
    iVar4 = LMULS(index,(int)(short)(char)gElemSize[value->type]);
    uVar2 = iVar4 + (uint)(byte)(bVar1 * '\x04' + 0x10);
    if (uVar2 < (uint)value->size) {
      *elem = (void *)((int)&value->size + uVar2);
      AVar3 = errNone;
    }
    else {
      AVar3 = errIndex;
    }
  }
  return AVar3;
}


// ==== GetBit @ 0005101c  size 122  callers: AssignIndexed,CopyScalarConvert,DisplayValue,DyBinomialInt,DyEqual,DyLogarithm,DyMaximum,DyMinimum,DyNotEqual,DyPower,DyResidue,GetBit,MonNegate,MonPiTimes,ObjToByteBool,ObjToInteger,PackedBoolToFloatInPlace,PackedBoolToIntInPlace,PrimDyadicDrop,PrimDyadicTake,PrimReshape,ScalarAnd,ScalarKernelAdd,ScalarKernelCircle,ScalarKernelDivide,ScalarKernelGreater,ScalarKernelGreaterEq,ScalarKernelLess,ScalarKernelMultiply,ScalarKernelSubtract,ScalarLessEq,ScalarNand,ScalarNor,ScalarOr

/*  [medium; E_ui] */

int __consulair GetBit(BitMap *bits,uint index)

{
  uint uVar1;
  UDivResult UVar2;
  Ptr bp;
  Boolean local_3e;
  undefined *frameMarker;
  
  UVar2 = LDIVU((uint)(ushort)(bits->bounds).right,index);
  uVar1 = LMULU((uint)(ushort)bits->rowBytes,UVar2.quot);
  bp = (Ptr)((int)&bits[1].baseAddr + uVar1);
  UVar2 = LDIVU((uint)(ushort)(bits->bounds).right,index);
  local_3e = _BitTst(bp,UVar2.rem);
  return (int)(short)(local_3e != 0);
}


// ==== SetBit @ 00051096  size 144  callers: AssignIndexed,CopyScalarConvert,DyEqual,DyMaximum,DyMinimum,DyNotEqual,DyResidue,ObjToPackedBool,PrimDyadicDrop,PrimDyadicTake,PrimMonadicNot,ScalarAnd,ScalarKernelGreater,ScalarKernelGreaterEq,ScalarKernelLess,ScalarLessEq,ScalarNand,ScalarNor,ScalarOr,SetBit

/*  [medium; E_ui] */

void __consulair SetBit(BitMap *bits,uint index,int on)

{
  Ptr bp;
  uint uVar1;
  UDivResult UVar2;
  undefined *savedA5;
  undefined *frameMarker;
  
  UVar2 = LDIVU((uint)(ushort)(bits->bounds).right,index);
  uVar1 = LMULU(UVar2.quot,(uint)(ushort)bits->rowBytes);
  bp = (Ptr)((int)&bits[1].baseAddr + uVar1);
  UVar2 = LDIVU((uint)(ushort)(bits->bounds).right,index);
  if (on == 0) {
    _BitClr(bp,UVar2.rem);
  }
  else {
    _BitSet(bp,UVar2.rem);
  }
  return;
}


// ==== SetValueCount @ 00051126  size 246  callers: BuildIndexList_Dead,CloseEditWindow,DefineName,InterpStep,PopExec,PopValue,PrimReshape,PushExec,PushValue,QuadCLIPBOARD_Set,QuadLC_Get,QuadQuad_Get,QuadQuoteQuad_Get,QuadSI_Get,ReadLineChar,RemoveName,SetValueCount,TokenizeLine

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* Set the element count of a rank-1.. value: size = $10 + 4*rank + count*gElemSize[type].
   SetHandleSize(size + 16) when it must grow, or when more than 96 bytes are freed; otherwise only
   the size field. Failure is tested with ResErr ($A60, Resource Manager) instead of MemErr ($220),
   so a failed grow returns errNone (bug). The current count comes from the size field (not the
   shape) divided by gElemSize[type] (0 for tNone: divide by zero); count*elemSize is not checked
   for overflow and a negative count is accepted. Only the size field changes, not the shape. */

APLError __consulair SetValueCount(APLValueHandle value,int count)

{
  APLValue *pAVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  OSErr OVar5;
  Size SVar6;
  int iVar7;
  bool bVar8;
  DivResult DVar9;
  undefined *savedA5;
  undefined *frameMarker;
  
  pAVar1 = *value;
  bVar3 = gElemSize[pAVar1->type];
  iVar2 = pAVar1->size;
  DVar9 = LDIVS((int)(short)(char)gElemSize[pAVar1->type],
                (iVar2 + -0x10) - (uint)(byte)(pAVar1->rank << 2));
  iVar7 = LMULS(count - DVar9.quot,(int)(short)(char)bVar3);
  if (iVar7 != 0) {
    SVar6 = _GetHandleSize((Handle)value);
    iVar2 = iVar7 + iVar2;
    bVar8 = SBORROW4(SVar6,iVar2);
    iVar4 = SVar6 - iVar2;
    if (iVar2 <= SVar6) {
      bVar8 = SBORROW4(iVar7,-0x60);
      iVar4 = iVar7 + 0x60;
    }
    if (bVar8 != iVar4 < 0) {
      _SetHandleSize((Handle)value,iVar2 + 0x10);
      OVar5 = ResErr;
      if (OVar5 != noErr) {
        return errWSFull;
      }
    }
    (*value)->size = iVar2;
  }
  return errNone;
}


// ==== AppendData @ 0005121c  size 188  callers: AppendData,CollectIndexList,CompileFunctionText,NLCollectFromSymtab,QuadLC_Get,QuadPORTS_Get,QuadSI_Get,TokenizeLine

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* Append length bytes from data to the end of value (at its size field). Grows the handle to size +
   length + 16 when needed; failure tested with ResErr instead of MemErr (bug, see SetValueCount).
   size += length; for rank 1 also shape[0] += length / gElemSize[type] (truncating; 0 for tNone
   divides by zero); other ranks keep their shape. HLock/HUnlock(value) around the copy: the unlock
   is unconditional (no caller holds a lock across the call). Callers: TokenizeLine,
   CompileFunctionText, CollectIndexList, QuadSI_Get, NLCollectFromSymtab, QuadPORTS_Get. */

APLError __consulair AppendData(APLValueHandle value,void *data,int length)

{
  APLValue *pAVar1;
  int iVar2;
  OSErr OVar3;
  Size SVar4;
  DivResult DVar5;
  undefined *savedA5;
  undefined *frameMarker;
  
  iVar2 = length + (*value)->size;
  SVar4 = _GetHandleSize((Handle)value);
  if (SVar4 < iVar2) {
    _SetHandleSize((Handle)value,iVar2 + 0x10);
    OVar3 = ResErr;
    if (OVar3 != noErr) {
      return errWSFull;
    }
  }
  _HLock((Handle)value);
  pAVar1 = *value;
  _BlockMove(data,(void *)((int)&pAVar1->size + (*value)->size),length);
  pAVar1->size = iVar2;
  if (pAVar1->rank == 1) {
    DVar5 = LDIVS((int)(short)(char)gElemSize[pAVar1->type],length);
    pAVar1[1].size = DVar5.quot + pAVar1[1].size;
  }
  _HUnlock((Handle)value);
  return errNone;
}


// ==== PushValue @ 000512d8  size 138  callers: AssignIndexed,BitmapFlipVertical,BuildIndexList_Dead,CatenateAlongAxis,CloseEditWindow,CmdPrintObjects,CollectIndexList,DisplayValue,InterpStep,MonCeiling,MonConjugateIdentity,MonExponential,MonFactorial,MonFloor,MonMagnitude,MonNaturalLog,MonNegate,MonPiTimes,MonReciprocal,MonRoll,MonSignum,OpInnerProduct,OpOuterProduct,OpReduce,OpScan,OpenEditWindow,ParseNumericLiteral,PrimCompress,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicTake,PrimExpand,PrimGradeDown,PrimGradeUp,PrimIndex,PrimIndexOf,PrimMembership,PrimMonadicFormat,PrimMonadicIota,PrimMonadicNot,PrimMonadicTranspose,PrimRavel,PrimReshape,PrimReverse,PrimReverseFirst,PrimShape,PrimToPicture,PrintFunctionLine,PushValue,QuadLoadCommon,QuadQuad_Set,QuadQuoteQuad_Set,ReportAPLError,ScalarDyadic,SysCR,SysEX,SysFX,SysHIDE,SysLOCK,SysMAC,SysNC,SysNL,SysSTOP,SysTRACE,SysVR

/* Push value: SetValueCount(stack, count+1), store it, valueDepth++. The handle itself is stored
   (variables are pushed as themselves). Growth failures are missed by SetValueCount (ResErr bug).
    */

APLError __consulair PushValue(APLValueHandle value)

{
  ValueStack *pVVar1;
  ValueStackHandle value_00;
  int iVar2;
  int count;
  APLError AVar3;
  undefined *savedA5;
  undefined *frameMarker;
  
  value_00 = (*gTasks[gCurTask].wsRoot)->valueStack;
  iVar2 = (*value_00)->count;
  count = iVar2 + 1;
  AVar3 = SetValueCount((APLValueHandle)value_00,count);
  if (AVar3 == errNone) {
    pVVar1 = *value_00;
    pVVar1->count = count;
    gTasks[gCurTask].valueDepth = gTasks[gCurTask].valueDepth + 1;
    pVVar1->items[iVar2] = value;
    AVar3 = errNone;
  }
  return AVar3;
}


// ==== PopValue @ 00051362  size 192  callers: BuildIndexList_Dead,CmdPrintObjects,CollectIndexList,DisplayValue,InterpStep,MonRoll,OpenEditWindow,PopAndDispose,PopValue,PrimBranch,PrimDyadicRotate,PrimReshape,PrintFunctionLine,QuadQuad_Set,QuadQuoteQuad_Set,ReportAPLError,SysCR,SysSTOP,SysTRACE,SysVR,TokenizeLine

/* Pop the top of the task's value stack ($Wos) into *value: errInternalStack when empty;
   SetValueCount(stack, count-1) (the handle only shrinks when more than 96 bytes are free);
   valueDepth-- without a lower bound or segment check. *value is set only on success; nothing is
   disposed. */

APLError __consulair PopValue(APLValueHandle *value)

{
  APLValueHandle *elem;
  APLValueHandle popped;
  APLError err;
  int newCount;
  ValueStackHandle stack;
  APLValueHandle *valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  stack = (*gTasks[gCurTask].wsRoot)->valueStack;
  if ((*stack)->count == 0) {
    err = errInternalStack;
  }
  else {
    newCount = (*stack)->count + -1;
    valueArg = value;
    err = ElementPtr(&(*stack)->hdr,&elem,newCount);
    if (err == errNone) {
      popped = *elem;
      err = SetValueCount((APLValueHandle)stack,newCount);
      if (err == errNone) {
        (*stack)->count = newCount;
        gTasks[gCurTask].valueDepth = gTasks[gCurTask].valueDepth + -1;
        *valueArg = popped;
        err = errNone;
      }
    }
  }
  return err;
}


// ==== PopAndDispose @ 00051422  size 48  callers: AssignIndexed,BitmapFlipVertical,CatenateAlongAxis,InterpStep,MonCeiling,MonConjugateIdentity,MonExponential,MonFactorial,MonFloor,MonMagnitude,MonNaturalLog,MonNegate,MonPiTimes,MonReciprocal,MonSignum,NakedBranchUnwind,OpInnerProduct,OpOuterProduct,OpReduce,OpScan,PopAndDispose,PrimCompress,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicTake,PrimDyadicTranspose,PrimExecute,PrimExpand,PrimGradeDown,PrimGradeUp,PrimIndex,PrimIndexOf,PrimMembership,PrimMonadicFormat,PrimMonadicIota,PrimMonadicNot,PrimMonadicTranspose,PrimRavel,PrimReshape,PrimReverse,PrimReverseFirst,PrimShape,PrimToPicture,QuadLoadCommon,ReportAPLError,ScalarDyadic,SysCR,SysEDIT,SysEX,SysFX,SysHIDE,SysLOCK,SysMAC,SysNC,SysNL,SysRESET,SysVR

/* PopValue, then DisposeIfTemp on the popped value; returns PopValue's error (errInternalStack when
   the task's value stack is empty). PopValue decrements valueDepth on every pop, also below 0. 'Pop
   until error' loops (ReportAPLError entry, InterpStep before each prompt, SysRESET,
   NakedBranchUnwind) empty the whole value stack, including the values of suspended lines. */

APLError __consulair PopAndDispose(void)

{
  APLValueHandle value;
  APLError err;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PopValue(&value);
  if (err == errNone) {
    err = DisposeIfTemp(value);
  }
  return err;
}


// ==== PeekValue @ 00051452  size 126  callers: AssignIndexed,AssignName,BuildIndexList_Dead,CatenateAlongAxis,DisplayValue,InterpStep,MonCeiling,MonConjugateIdentity,MonExponential,MonFactorial,MonFloor,MonMagnitude,MonNaturalLog,MonNegate,MonPiTimes,MonReciprocal,MonRoll,MonSignum,OpInnerProduct,OpOuterProduct,OpReduce,OpScan,PeekValue,PrimCompress,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicRotateFirst,PrimDyadicTake,PrimDyadicTranspose,PrimExecute,PrimExpand,PrimGradeDown,PrimGradeUp,PrimIndex,PrimIndexOf,PrimMembership,PrimMonadicIota,PrimMonadicNot,PrimMonadicTranspose,PrimRavel,PrimReshape,PrimReverse,PrimReverseFirst,PrimShape,PrimToPicture,QuadLoadCommon,ScalarDyadic,SysCR,SysDL,SysDUMP,SysEDIT,SysEX,SysFX,SysHIDE,SysLOCK,SysMAC,SysNC,SysNL,SysSTOP,SysTRACE,SysVR

/*  [high; E_ui] */

APLError __consulair PeekValue(APLValueHandle *value,int depth)

{
  int iVar1;
  APLError AVar2;
  APLValueHandle *elem;
  ValueStack *stackPtr;
  ValueStackHandle stack;
  APLValueHandle *valueArg;
  int depthArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  stack = (*gTasks[gCurTask].wsRoot)->valueStack;
  stackPtr = *stack;
  iVar1 = stackPtr->count - depth;
  if (iVar1 == 0) {
    AVar2 = errInternalStack;
  }
  else {
    valueArg = value;
    depthArg = depth;
    AVar2 = ElementPtr(&(*stack)->hdr,&elem,iVar1 + -1);
    if (AVar2 == errNone) {
      *valueArg = *elem;
      AVar2 = errNone;
    }
  }
  return AVar2;
}


// ==== PushExec @ 000514d0  size 220  callers: InterpStep,LoadWorkspaceFile,OpenEditWindow,PrimExecute,PushExec,QuadQuad_Get,QuadQuoteQuad_Get,ReportAPLError,SysDL

/* WARNING: Type propagation algorithm not settling */
/*  [high; E_ui] */

APLError __consulair PushExec(ExecItem *item)

{
  ExecStack *pEVar1;
  ExecStackHandle value;
  int count;
  APLError AVar2;
  uint uVar3;
  APLError err;
  ExecStack *stackPtr;
  ExecStackHandle stack;
  undefined *savedA5;
  undefined *frameMarker;
  
  value = (*gTasks[gCurTask].wsRoot)->execStack;
  uVar3 = (*value)->count;
  count = uVar3 + 1;
  AVar2 = SetValueCount((APLValueHandle)value,count);
  if (AVar2 == errNone) {
    pEVar1 = *value;
    pEVar1->count = count;
    gTasks[gCurTask].execDepth = gTasks[gCurTask].execDepth + 1;
    uVar3 = LMULU(uVar3,0xc);
    *(APLValueHandle *)((int)&pEVar1->items[0].f.handle + uVar3) = item->handle;
    *(undefined4 *)((int)&pEVar1->items[0].f.code + uVar3) = *(undefined4 *)&item->code;
    *(undefined4 *)((int)&pEVar1->items[0].f.pos.n + uVar3 + 2) = *(undefined4 *)&(item->pos).w.lo;
    if ((ecSIVisibleLimit < item->code) && (gTasks[gCurTask].siWindow != (WindowPtr)0x0)) {
      UpdateSIWindow(gTasks[gCurTask].siWindow);
    }
    AVar2 = errNone;
  }
  return AVar2;
}


// ==== PopExec @ 000515ac  size 274  callers: CollectIndexList,EditUndo,InterpStep,NakedBranchUnwind,PopExec,PrimBranch,ReportAPLError,SysRESET

/*  [high; E_ui] */

APLError __consulair PopExec(ExecItem *item)

{
  int iVar1;
  ExecItemView *elem;
  ExecItemView popped;
  APLError err;
  ExecStackHandle stack;
  ExecItemView *itemArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  stack = (*gTasks[gCurTask].wsRoot)->execStack;
  iVar1 = (*stack)->count;
  if (iVar1 == 0) {
    err = errInternalStack;
  }
  else {
    iVar1 = iVar1 + -1;
    itemArg = (ExecItemView *)item;
    err = ElementPtr(&(*stack)->hdr,&elem,iVar1);
    if (err == errNone) {
      popped.f.handle = (elem->f).handle;
      popped.raw[1] = elem->raw[1];
      popped.raw[2] = elem->raw[2];
      err = SetValueCount((APLValueHandle)stack,iVar1);
      if (err == errNone) {
        (*stack)->count = iVar1;
        gTasks[gCurTask].execDepth = gTasks[gCurTask].execDepth + -1;
        (itemArg->f).handle = popped.f.handle;
        itemArg->raw[1] = popped.raw[1];
        itemArg->raw[2] = popped.raw[2];
        if ((ecSIVisibleLimit < (elem->f).code) && (gTasks[gCurTask].siWindow != (WindowPtr)0x0)) {
          UpdateSIWindow(gTasks[gCurTask].siWindow);
        }
        err = errNone;
      }
    }
  }
  return err;
}


// ==== PeekExec @ 000516be  size 136  callers: CloseEditWindow,CollectIndexList,EditUndo,InterpStep,NakedBranchUnwind,OpenEditWindow,PeekExec,PrimBranch,QuadLC_Get,QuadSI_Get,ReportAPLError

/*  [high; E_ui] */

APLError __consulair PeekExec(ExecItem *item,int depth)

{
  int iVar1;
  APLError AVar2;
  ExecItemView *elem;
  ExecStack *stackPtr;
  ExecStackHandle stack;
  ExecItemView *itemArg;
  int depthArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  stack = (*gTasks[gCurTask].wsRoot)->execStack;
  stackPtr = *stack;
  iVar1 = stackPtr->count - depth;
  if (iVar1 == 0) {
    AVar2 = errInternalStack;
  }
  else {
    itemArg = (ExecItemView *)item;
    depthArg = depth;
    AVar2 = ElementPtr(&stackPtr->hdr,&elem,iVar1 + -1);
    if (AVar2 == errNone) {
      (itemArg->f).handle = (elem->f).handle;
      itemArg->raw[1] = elem->raw[1];
      itemArg->raw[2] = elem->raw[2];
      AVar2 = errNone;
    }
  }
  return AVar2;
}


// ==== PokeExec @ 00051746  size 190  callers: CloseEditWindow,InterpStep,PokeExec,PrimBranch,ReportAPLError

/*  [high; E_ui] */

APLError __consulair PokeExec(ExecItem *item,int depth)

{
  int iVar1;
  ExecItemView *in_A4;
  ExecItemView *elem;
  WindowPtr siWindow;
  APLError err;
  ExecStack *stackPtr;
  ExecStackHandle stack;
  ExecItemView *itemArg;
  int depthArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  stack = (*gTasks[gCurTask].wsRoot)->execStack;
  stackPtr = *stack;
  iVar1 = stackPtr->count - depth;
  if (iVar1 == 0) {
    err = errInternalStack;
  }
  else {
    elem = (ExecItemView *)in_A4->raw;
    itemArg = (ExecItemView *)item;
    depthArg = depth;
    err = ElementPtr(&stackPtr->hdr,&elem,iVar1 + -1);
    if (err == errNone) {
      (elem->f).handle = (itemArg->f).handle;
      elem->raw[1] = itemArg->raw[1];
      elem->raw[2] = itemArg->raw[2];
      if ((ecSIVisibleLimit < (elem->f).code) &&
         (siWindow = gTasks[gCurTask].siWindow, gTasks[gCurTask].siWindow != (WindowPtr)0x0)) {
        UpdateSIWindow(siWindow);
      }
      err = errNone;
    }
  }
  return err;
}


// ==== SymTabSearch @ 00051804  size 684  callers: LookupName

/* Search one symbol table (entries sorted by key, then by the rest of the name). key = first 4 name
   bytes, zero-padded, compared as an unsigned big-endian long (= byte order); names starting with
   quad ($C2) are upper-cased (ToUpperASCII) first. Linear scan, stopping at the first larger key;
   equal keys: names of the same length < 5 match, else bytes 4.. are compared (unsigned; a shorter
   name sorts first). errNone: found with a value; errValue: absent (found = 0) or present without a
   value (vf2NoValue). *index = position or insertion point. *found is cleared before the NULL
   check. */

APLError __consulair
SymTabSearch(SymbolTableHandle table,char *name,int len,APLValueHandle *found,int *index)

{
  APLValueHandle ppAVar1;
  bool bVar2;
  char cVar3;
  byte ch;
  byte foldCase;
  uint key;
  int cmp;
  int count;
  int i;
  int storedLen;
  int j;
  APLError err;
  SymEntry *entry;
  SymbolTable *tablePtr;
  SymbolTableHandle tableArg;
  char *nameArg;
  int lenArg;
  APLValueHandle *foundArg;
  int *indexArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  tableArg = table;
  nameArg = name;
  lenArg = len;
  foundArg = found;
  indexArg = index;
  if (*name == -0x3e) {
    foldCase = 0xff;
    frameMarker = (undefined *)((int)register_SP + -4);
    for (i = 0; i < 4; i = i + 1) {
      if (i < lenArg) {
        cVar3 = ToUpperASCII(nameArg[i]);
      }
      else {
        cVar3 = '\0';
      }
      *(char *)((int)&key + i) = cVar3;
    }
  }
  else {
    foldCase = 0;
    for (i = 0; i < 4; i = i + 1) {
      if (i < lenArg) {
        cVar3 = nameArg[i];
      }
      else {
        cVar3 = '\0';
      }
      *(char *)((int)&key + i) = cVar3;
    }
  }
  *foundArg = (APLValueHandle)0x0;
  err = errValue;
  _HLock((Handle)tableArg);
  tablePtr = *tableArg;
  entry = (SymEntry *)((int)tablePtr->entries + ((byte)((tablePtr->hdr).rank << 2) - 4));
  count = ValueCount((APLValueHandle)tableArg);
  i = 0;
  while( true ) {
    if ((count <= i) || (key < entry->key)) goto LAB_00051a92;
    if (entry->key == key) break;
LAB_00051a8a:
    entry = entry + 1;
    i = i + 1;
  }
  ppAVar1 = entry->value;
  storedLen = _GetHandleSize((*ppAVar1)->name);
  if ((lenArg == storedLen) && (lenArg < 5)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if (!bVar2) {
    cmp = 0;
    for (j = 4; j < lenArg; j = j + 1) {
      if (storedLen <= j) {
        cmp = 1;
        break;
      }
      ch = nameArg[j];
      if (foldCase != 0) {
        ch = ToUpperASCII(ch);
      }
      if (ch != (*(*ppAVar1)->name)[j]) {
        if (ch < (byte)(*(*ppAVar1)->name)[j]) {
          cmp = -1;
        }
        else {
          cmp = 1;
        }
        break;
      }
    }
    if ((cmp == 0) && (lenArg < storedLen)) {
      cmp = -1;
    }
    if (cmp == -1) goto LAB_00051a92;
    if (cmp == 1) goto LAB_00051a8a;
  }
  if (((*ppAVar1)->flags2 & vf2NoValue) == vf2None) {
    err = errNone;
  }
  else {
    err = errValue;
  }
  if (foundArg != (APLValueHandle *)0x0) {
    *foundArg = entry->value;
  }
LAB_00051a92:
  _HUnlock((Handle)tableArg);
  if (indexArg != (int *)0x0) {
    *indexArg = i;
  }
  return err;
}


// ==== LookupName @ 00051ab0  size 626  callers: AssignIndexed,AssignName,CmdCopyObjects,CmdEditObject,CmdPrintObjects,DefineName,HasLeftOperand,InterpStep,LoadWorkspaceFile,LookupName,ObjectListCommand,RemoveName,ReportAPLError,SysCR,SysDUMP,SysEX,SysHIDE,SysLOCK,SysNC,SysSTOP,SysTRACE,SysVR

/* Dynamic-scope lookup. context 0 = current workspace: walk the exec stack from the top; every
   ecCallPending item (whose function always has vfHasChildren) is a scope, searched in its locals
   table; then the globals. A function: its locals, then the globals; a symbol table: that table.
   Other types: errNotInThisVersion. A name found without a value stops the search (errValue, found
   != 0: a local shadows). Not found: errValue, found = 0, *table/*index = insertion point in the
   last table searched. A dyadic call's item is pushed before its left argument is evaluated, so
   names there see the callee's locals (bug). Other SymTabSearch errors return at once, without
   setting the outputs. */

APLError __consulair
LookupName(HandleVectorHandle context,char *name,int len,APLValueHandle *found,
          SymbolTableHandle *table,int *index)

{
  APLValueHandle value;
  APLType AVar1;
  ExecItem *frame;
  int idx;
  int depth;
  APLError err;
  APLValueHandle hit;
  SymbolTableHandle tbl;
  HandleVectorHandle ctx;
  char *nameArg;
  int lenArg;
  APLValueHandle *foundArg;
  SymbolTableHandle *tableArg;
  int *indexArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  ctx = context;
  if (context == (HandleVectorHandle)0x0) {
    ctx = (HandleVectorHandle)gTasks[gCurTask].wsRoot;
  }
  AVar1 = ((*ctx)->hdr).type;
  nameArg = name;
  lenArg = len;
  foundArg = found;
  tableArg = table;
  indexArg = index;
  if (AVar1 == tSymbolTable) {
    tbl = (SymbolTableHandle)ctx;
    err = SymTabSearch((SymbolTableHandle)ctx,name,len,&hit,&idx);
  }
  else if (AVar1 == tFunction) {
    tbl = (SymbolTableHandle)(*ctx)->items[0];
    frameMarker = (undefined *)((int)register_SP + -4);
    err = SymTabSearch(tbl,name,len,&hit,&idx);
    if ((err == errValue) && (hit == (APLValueHandle)0x0)) {
      tbl = (*gTasks[gCurTask].wsRoot)->symbols;
      err = SymTabSearch(tbl,nameArg,lenArg,&hit,&idx);
    }
  }
  else {
    if (AVar1 != tWorkspace) {
      return errNotInThisVersion;
    }
    value = (APLValueHandle)(*ctx)->items[1];
    frameMarker = (undefined *)((int)register_SP + -4);
    _HLock((Handle)value);
    depth = ValueCount(value);
    ElementPtr(*value,&frame,depth + -1);
    err = errValue;
    while( true ) {
      hit = (APLValueHandle)0x0;
      depth = depth + -1;
      if (depth == -1) break;
      if (frame->code == ecCallPending) {
        hit = frame->handle;
        if (((*hit)->flags & vfHasChildren) != vfNone) {
          tbl = *(SymbolTableHandle *)&(*hit)[1].flags;
          err = SymTabSearch(tbl,nameArg,lenArg,&hit,&idx);
          if (err == errNone) break;
          if (err != errValue) {
            _HUnlock((Handle)value);
            return err;
          }
          if (hit != (APLValueHandle)0x0) break;
        }
        frame = frame + -1;
      }
      else {
        frame = frame + -1;
      }
    }
    _HUnlock((Handle)value);
    if ((err == errValue) && (hit == (APLValueHandle)0x0)) {
      tbl = (SymbolTableHandle)(*ctx)->items[0];
      err = SymTabSearch(tbl,nameArg,lenArg,&hit,&idx);
    }
  }
  if (foundArg != (APLValueHandle *)0x0) {
    *foundArg = hit;
  }
  if (indexArg != (int *)0x0) {
    *indexArg = idx;
  }
  if (tableArg != (SymbolTableHandle *)0x0) {
    *tableArg = tbl;
  }
  return err;
}


// ==== DefineName @ 00051d26  size 790  callers: AssignName,CloseEditWindow,CmdEditObject,CompileFunctionText,DefineName,NewWorkspace,SysFX

/* Bind value under its own name (*value->name) via LookupName(context): absent -> insert an entry
   {key = first 4 name bytes, value} at the insertion index of the last table searched (the globals
   for context 0 or a function); present -> DisposeValue(old) and store value in its entry. When the
   old object had no value, value inherits its sysId and flag bits: lock, hidden, system,
   result/left/right-arg and flags2 $80, but flags2 $20/$10/$08/$04 (trace, stop, ...) are all
   copied from the old vfLocked (bug). No check that the old object is a variable, locked, running,
   or value itself. Insert: SetValueCount not checked. Returns LookupName's error (except errValue),
   else errNone; *table/*index = where it went. */

APLError __consulair
DefineName(SymbolTableHandle table,APLValueHandle value,SymbolTableHandle *tableOut,int *indexOut)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  SymbolTable *pSVar3;
  int *piVar4;
  int count;
  char cVar5;
  APLValue *oldPtr;
  APLValue *newPtr;
  uint key;
  Ptr namePtr;
  Handle nameH;
  SymEntry *entry;
  int nameLen;
  int idx;
  int n;
  APLError err;
  APLValueHandle existing;
  SymbolTableHandle tbl;
  HandleVectorHandle ctxArg;
  APLValueHandle valueArg;
  SymbolTableHandle *tableArg;
  int *indexArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  nameH = (*value)->name;
  ctxArg = (HandleVectorHandle)table;
  valueArg = value;
  tableArg = tableOut;
  indexArg = indexOut;
  _HLock(nameH);
  namePtr = *nameH;
  nameLen = _GetHandleSize(nameH);
  err = LookupName(ctxArg,namePtr,nameLen,&existing,&tbl,&idx);
  if (err == errNone || err == errValue) {
    if (existing == (APLValueHandle)0x0) {
      pSVar3 = *tbl;
      piVar4 = &pSVar3->count;
      *piVar4 = *piVar4 + 1;
      count = pSVar3->count;
      n = count + -1;
      err = SetValueCount((APLValueHandle)tbl,count);
      _HLock((Handle)tbl);
      err = ElementPtr(&(*tbl)->hdr,&entry,idx);
      n = n - idx;
      if (0 < n) {
        _BlockMove(entry,entry + 1,n * 8);
      }
    }
    else {
      if (err != errNone) {
        pAVar1 = *valueArg;
        pAVar2 = *existing;
        pAVar1->sysId = pAVar2->sysId;
        _SETBITS(&pAVar1->flags,0x201,(pAVar2->flags & vfLocked) != vfNone);
        _SETBITS(&pAVar1->flags,0x301,(pAVar2->flags & vfHidden) != vfNone);
        _SETBITS(&pAVar1->flags,0x401,(pAVar2->flags & vfSystem) != vfNone);
        _SETBITS(&pAVar1->flags,0x501,(pAVar2->flags & vfFnResult) != vfNone);
        _SETBITS(&pAVar1->flags,0x701,(pAVar2->flags & vfFnLeftArg) != vfNone);
        _SETBITS(&pAVar1->flags,0x601,(pAVar2->flags & vfFnRightArg) != vfNone);
        _SETBITS(&pAVar1->flags,0x801,(pAVar2->flags2 & 0x80) != vf2None);
        _SETBITS(&pAVar1->flags,0xa01,(pAVar2->flags & vfLocked) != vfNone);
        _SETBITS(&pAVar1->flags,0xb01,(pAVar2->flags & vfLocked) != vfNone);
        _SETBITS(&pAVar1->flags,0xc01,(pAVar2->flags & vfLocked) != vfNone);
        _SETBITS(&pAVar1->flags,0xd01,(pAVar2->flags & vfLocked) != vfNone);
      }
      _HLock((Handle)tbl);
      err = ElementPtr(&(*tbl)->hdr,&entry,idx);
      if (err != errNone) {
        _HUnlock((Handle)tbl);
        goto LAB_0005202e;
      }
      err = DisposeValue(existing);
    }
    entry->value = valueArg;
    for (n = 0; n < 4; n = n + 1) {
      if (n < nameLen) {
        cVar5 = namePtr[n];
      }
      else {
        cVar5 = '\0';
      }
      *(char *)((int)&key + n) = cVar5;
    }
    entry->key = key;
    _HUnlock((Handle)tbl);
    if (indexArg != (int *)0x0) {
      *indexArg = idx;
    }
    if (tableArg != (SymbolTableHandle *)0x0) {
      *tableArg = tbl;
    }
  }
LAB_0005202e:
  _HUnlock(nameH);
  return err;
}


// ==== RemoveName @ 0005203c  size 202  callers: ObjectListCommand,SysEX

/* Remove the entry for value's name (only when LookupName returns errNone). */

APLError __consulair RemoveName(SymbolTableHandle tableArg,APLValueHandle value,int unused)

{
  int index_00;
  Size len;
  APLValueHandle found;
  SymEntry *entry;
  SymbolTableHandle table;
  Handle nameH;
  int count;
  int index;
  APLError err;
  HandleVectorHandle ctxArg;
  APLValueHandle valueArg;
  int unusedArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  nameH = (*value)->name;
  ctxArg = (HandleVectorHandle)tableArg;
  valueArg = value;
  unusedArg = unused;
  _HLock(nameH);
  len = _GetHandleSize(nameH);
  err = LookupName(ctxArg,*nameH,len,&found,&table,&index);
  _HUnlock(nameH);
  if (err == errNone) {
    _HLock((Handle)table);
    index_00 = index;
    index = index + 1;
    ElementPtr(&(*table)->hdr,&entry,index_00);
    count = ValueCount((APLValueHandle)table);
    _BlockMove(entry + 1,entry,(count - index) * 8);
    _HUnlock((Handle)table);
    count = count + -1;
    err = SetValueCount((APLValueHandle)table,count);
    (*table)->count = (*table)->count + -1;
  }
  return err;
}


