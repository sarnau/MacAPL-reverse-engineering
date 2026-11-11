// ==== MenuOpenWorkspace @ 002c0000  size 94  callers: DoMenuCommand,MenuOpenWorkspace

/* SFGetFile 'APLw' → LoadWorkspaceFile(run LX) [high; D_system] */

APLError __consulair MenuOpenWorkspace(void)

{
  APLError AVar1;
  char local_5a [74];
  undefined2 local_10;
  undefined2 local_e;
  undefined *frameMarker;
  
  frameMarker = local_5a + 0x56;
  local_e = 0x3c;
  local_10 = 0x50;
  SFGetFile();
  if (local_5a[0] == '\0') {
    AVar1 = errNone;
  }
  else {
    AVar1 = LoadWorkspaceFile(local_5a,-1);
  }
  return AVar1;
}


// ==== WS_ReadRecord @ 002c005e  size 250  callers: WS_ReadValueTree

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* read {id, size, data} into new handle [high; D_system] */

APLError __consulair WS_ReadRecord(int n0,int n1,int *p2)

{
  OSErr OVar2;
  APLError AVar1;
  short in_D3w;
  Handle ppcVar3;
  Size local_1c;
  ParmBlkPtr local_18;
  int local_14;
  int *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if (n1 == 0) {
    *(Size **)(n0 + 0x20) = &local_1c;
  }
  else {
    *(int *)(n0 + 0x20) = n1;
  }
  *(undefined4 *)(n0 + 0x24) = 4;
  local_18 = (ParmBlkPtr)n0;
  local_14 = n1;
  local_10 = p2;
  OVar2 = pbCall((ParmBlkPtr)n0,0,0xa002,in_D3w);
  if (OVar2 == noErr) {
    (local_18->ioParam).ioBuffer = (Ptr)&local_1c;
    (local_18->ioParam).ioReqCount = 4;
    OVar2 = pbCall(local_18,0,0xa002,in_D3w);
    if (OVar2 == noErr) {
      ppcVar3 = _NewHandle(local_1c);
      *local_10 = (int)ppcVar3;
      if (*local_10 == 0) {
        AVar1 = errWSFull;
      }
      else {
        _HLock((Handle)*local_10);
        (local_18->ioParam).ioBuffer = *(Ptr *)*local_10;
        (local_18->ioParam).ioReqCount = local_1c;
        OVar2 = pbCall(local_18,0,0xa002,in_D3w);
        _HUnlock((Handle)*local_10);
        AVar1 = (APLError)OVar2;
      }
    }
    else {
      AVar1 = (APLError)OVar2;
    }
  }
  else {
    AVar1 = (APLError)OVar2;
  }
  return AVar1;
}


// ==== WS_ReadValueTree @ 002c0158  size 808  callers: LoadWorkspaceFile,WS_ReadValueTree

/* Read one value and its children: WS_ReadRecord for the value, its name (checked against the saved
   handle), then
    by type: tTokens (each %handle% constant, recursively), tSymbolTable (every entry), tFunction
   (header, locals,
    lines), tWorkspace (its three handles), tPict (the picture). BUGS: no tNested case, so a nested
   array's elements
    keep the saving session's handle values (dangling); the first WS_ReadRecord's error is ignored
   and the handle is
    locked anyway; errors from the token-constant recursion are ignored. */

APLError __consulair WS_ReadValueTree(int n0,int *p1)

{
  APLType AVar1;
  byte *pbVar2;
  APLError AVar3;
  Handle ppcStack_2a;
  Handle ppcStack_26;
  int iStack_22;
  int *piStack_1e;
  APLValue *pAStack_1a;
  short local_16;
  int local_14;
  int *local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_14 = n0;
  local_10 = p1;
  AVar3 = WS_ReadRecord(n0,0,p1);
  local_16 = (short)AVar3;
  _HLock((Handle)*local_10);
  pAStack_1a = *(APLValue **)*local_10;
  if (pAStack_1a->name != (Handle)0x0) {
    AVar3 = WS_ReadRecord(local_14,(int)&ppcStack_26,(int *)&ppcStack_2a);
    local_16 = (short)AVar3;
    if (local_16 != 0) goto LAB_002c0472;
    if (ppcStack_26 != pAStack_1a->name) {
      _HUnlock((Handle)*local_10);
      return errBadFileFormat;
    }
    pAStack_1a->name = ppcStack_2a;
  }
  AVar1 = pAStack_1a->type;
  if (AVar1 == tTokens) {
    iStack_22 = ValueCount((APLValueHandle)*local_10);
    piStack_1e = (int *)((int)&pAStack_1a[1].size + (uint)(byte)(pAStack_1a->rank << 2));
    while (iStack_22 = iStack_22 + -1, iStack_22 != -1) {
      if (*(char *)piStack_1e == '%') {
        piStack_1e = (int *)((int)piStack_1e + 1);
        WS_ReadValueTree(local_14,piStack_1e);
        *(byte *)(*(int *)*piStack_1e + 4) = *(byte *)(*(int *)*piStack_1e + 4) & 0x7f;
        piStack_1e = (int *)((int)piStack_1e + 5);
        iStack_22 = iStack_22 + -5;
      }
      else {
        piStack_1e = (int *)((int)piStack_1e + 1);
      }
    }
    iStack_22 = -1;
  }
  else if (AVar1 == tSymbolTable) {
    iStack_22 = ValueCount((APLValueHandle)*local_10);
    pAStack_1a = (APLValue *)((int)&pAStack_1a[1].size + (uint)(byte)(pAStack_1a->rank << 2));
    while (iStack_22 = iStack_22 + -1, iStack_22 != -1) {
      AVar3 = WS_ReadValueTree(local_14,&pAStack_1a->size);
      local_16 = (short)AVar3;
      if (local_16 != 0) break;
      pAStack_1a = (APLValue *)&pAStack_1a->name;
    }
  }
  else if (AVar1 == tFunction) {
    if (pAStack_1a->sysId == sidNone) {
      AVar3 = WS_ReadValueTree(local_14,(int *)&pAStack_1a[1].flags);
      local_16 = (short)AVar3;
      if (local_16 == 0) {
        pbVar2 = (byte *)(**(int **)&pAStack_1a[1].flags + 4);
        *pbVar2 = *pbVar2 & 0x7f;
        iStack_22 = ValueCount((APLValueHandle)*local_10);
        iStack_22 = iStack_22 + -2;
        if (iStack_22 != 0) {
          ElementPtr(pAStack_1a,&pAStack_1a,1);
          AVar3 = WS_ReadRecord(local_14,(int)&ppcStack_26,&pAStack_1a->size);
          local_16 = (short)AVar3;
          if (local_16 == 0) {
            while (iStack_22 = iStack_22 + -1, iStack_22 != -1) {
              pAStack_1a = (APLValue *)&pAStack_1a->flags;
              AVar3 = WS_ReadValueTree(local_14,(int *)pAStack_1a);
              local_16 = (short)AVar3;
              if (local_16 != 0) break;
              pbVar2 = (byte *)(*(int *)pAStack_1a->size + 4);
              *pbVar2 = *pbVar2 & 0x7f;
            }
          }
        }
      }
    }
  }
  else if (AVar1 == tWorkspace) {
    AVar3 = WS_ReadValueTree(local_14,(int *)&pAStack_1a[1].flags);
    local_16 = (short)AVar3;
    if (local_16 == 0) {
      AVar3 = WS_ReadValueTree(local_14,(int *)&pAStack_1a[1].name);
      local_16 = (short)AVar3;
      if (local_16 == 0) {
        AVar3 = WS_ReadValueTree(local_14,(int *)&pAStack_1a[1].type);
        local_16 = (short)AVar3;
      }
    }
  }
  else if (AVar1 == tPict) {
    AVar3 = WS_ReadRecord(local_14,0,
                          (int *)((int)&pAStack_1a[1].size + (uint)(byte)(pAStack_1a->rank << 2)));
    local_16 = (short)AVar3;
  }
LAB_002c0472:
  _HUnlock((Handle)*local_10);
  return (int)local_16;
}


// ==== LoadWorkspaceFile @ 002c0484  size 1966  callers: InitApplication,LoadWorkspaceFile,MenuOpenWorkspace,QuadLoadCommon

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* Load a workspace file (p0 = its file info, 74 bytes): GetFileInfo, Open, SetFPos 0,
   NewWorkspaceTask, read the
    26-byte header (version must be 6, else errBadFileFormat), WS_ReadValueTree, Close; then title,
   file info and
    flags, and quad-PW/RL/IO/CT/PP/SF/PICT read back from the loaded variables. File errors map
   nsvErr/fnfErr to 2,
    others to 30. BUGS: every error after Open (SetFPos, the header Read, a bad version, the tree
   reader) goes to
    the exit at $2C0508 without Close; the NewWorkspaceTask result is overwritten unchecked; a
   failed load leaves the
    half-built workspace in its slot. */

APLError __consulair LoadWorkspaceFile(void *p0,int n1)

{
  APLValue *pAVar1;
  undefined4 n0;
  APLError AVar2;
  int iVar3;
  undefined4 extraout_D3;
  undefined4 uVar4;
  undefined4 extraout_D3_00;
  undefined4 extraout_D3_01;
  Str255 dateText;
  short asStack_a4 [13];
  ParamBlockRec PStack_8a;
  OSErr local_3a;
  APLValueHandle appAStack_38 [8];
  StringHandle ppBStack_18;
  void *local_14;
  int iStack_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)(appAStack_38 + 0xd);
  savedA5 = &A5;
  gCurTask = 0;
  while( true ) {
    if (gCurTask == 4) {
      return errTooManyWorkspaces;
    }
    if (gTasks[gCurTask].wsRoot == (WorkspaceHandle)0x0) break;
    gCurTask = gCurTask + 1;
  }
  local_14 = p0;
  iStack_10 = n1;
  SetWatchCursor();
  PStack_8a.ioParam.ioNamePtr = (StringPtr)((int)local_14 + 10);
  PStack_8a.ioParam.ioVRefNum = *(INTEGER *)((int)local_14 + 6);
  PStack_8a.ioParam.ioVersNum = *(SignedByte *)((int)local_14 + 9);
  PStack_8a.fileParam.ioFDirIndex = 0;
  local_3a = pbCall(&PStack_8a,0,0xa00c,(short)extraout_D3);
  uVar4 = extraout_D3;
  while( true ) {
    do {
      do {
        do {
          n0 = PStack_8a._76_4_;
          if (local_3a != noErr) {
            if (local_3a == nsvErr || local_3a == fnfErr) {
              local_3a = ~corErr;
            }
            else if (local_3a < noErr) {
              local_3a = 0x1e;
            }
            return (int)local_3a;
          }
          PStack_8a.ioParam.ioPermssn = 1;
          PStack_8a.ioParam.ioMisc = (IOMiscType)0x0;
          local_3a = pbCall(&PStack_8a,0,0xa000,(short)uVar4);
        } while (local_3a != noErr);
        PStack_8a.ioParam.ioPosMode = 1;
        PStack_8a.ioParam.ioPosOffset = 0;
        local_3a = pbCall(&PStack_8a,0,0xa044,(short)uVar4);
      } while (local_3a != noErr);
      ppBStack_18 = _GetString(0x14b);
      _HLock((Handle)ppBStack_18);
      AVar2 = NewWorkspaceTask(&gTasks[gCurTask].wsRoot,*ppBStack_18);
      local_3a = (OSErr)AVar2;
      _HUnlock((Handle)ppBStack_18);
      _ReleaseResource((Handle)ppBStack_18);
      PStack_8a.ioParam.ioBuffer = (Ptr)asStack_a4;
      PStack_8a.ioParam.ioReqCount = 0x1a;
      local_3a = pbCall(&PStack_8a,0,0xa002,(short)extraout_D3_00);
      uVar4 = extraout_D3_00;
    } while (local_3a != noErr);
    if (asStack_a4[0] != 6) break;
    AVar2 = WS_ReadValueTree((int)&PStack_8a,(int *)(gTasks + gCurTask));
    local_3a = (OSErr)AVar2;
    uVar4 = extraout_D3_01;
    if ((local_3a == noErr) &&
       (local_3a = pbCall(&PStack_8a,0,0xa001,(short)extraout_D3_01), local_3a == noErr)) {
      _SetWTitle(gTasks[gCurTask].window,(ConstStringPtr)((int)local_14 + 10));
      _BlockMove(local_14,&gTasks[gCurTask].fileInfoValid,0x4a);
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_MODIFIED;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_INIT;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_ZOOMED;
      gTasks[gCurTask].outputMode = 1;
      gTasks[gCurTask].inputMode = 1;
      _SelectWindow(gTasks[gCurTask].window);
      _ShowWindow(gTasks[gCurTask].window);
      AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadPW,3,appAStack_38,(SymbolTableHandle *)0x0
                         ,(int *)0x0);
      local_3a = (OSErr)AVar2;
      if (local_3a == 0) {
        gTasks[gCurTask].quadPW = (*appAStack_38[0])[1].size;
        AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadRL,3,appAStack_38,
                           (SymbolTableHandle *)0x0,(int *)0x0);
        local_3a = (OSErr)AVar2;
        if (local_3a == 0) {
          _L2X((*appAStack_38[0])[1].size,&gTasks[gCurTask].quadRL);
          AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadIO,3,appAStack_38,
                             (SymbolTableHandle *)0x0,(int *)0x0);
          local_3a = (OSErr)AVar2;
          if (local_3a == 0) {
            gTasks[gCurTask].quadIO = (*appAStack_38[0])[1].size;
            AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadCT,3,appAStack_38,
                               (SymbolTableHandle *)0x0,(int *)0x0);
            local_3a = (OSErr)AVar2;
            if (local_3a == 0) {
              pAVar1 = *appAStack_38[0];
              iVar3 = (int)gCurTask;
              *(int *)&gTasks[iVar3].quadCT = pAVar1[1].size;
              *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2) =
                   *(undefined4 *)&pAVar1[1].flags;
              *(undefined2 *)((int)&gTasks[iVar3].quadCT.mantissa + 6) =
                   *(undefined2 *)&pAVar1[1].name;
              AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadPP,3,appAStack_38,
                                 (SymbolTableHandle *)0x0,(int *)0x0);
              local_3a = (OSErr)AVar2;
              if (local_3a == 0) {
                gTasks[gCurTask].quadPP = (*appAStack_38[0])[1].size;
                AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadSF,3,appAStack_38,
                                   (SymbolTableHandle *)0x0,(int *)0x0);
                local_3a = (OSErr)AVar2;
                if (local_3a == 0) {
                  gTasks[gCurTask].quadSF = (Handle)appAStack_38[0];
                  AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadPICT,5,appAStack_38,
                                     (SymbolTableHandle *)0x0,(int *)0x0);
                  local_3a = (OSErr)AVar2;
                  if (local_3a == 0) {
                    gTasks[gCurTask].quadPICT.top = (*appAStack_38[0])[1].reserved;
                    gTasks[gCurTask].quadPICT.left =
                         *(short *)((int)&(*appAStack_38[0])[1].name + 2);
                    gTasks[gCurTask].quadPICT.height = (*appAStack_38[0])[1].sysId;
                    gTasks[gCurTask].quadPICT.width = (short)(*appAStack_38[0])[2].size;
                    gTasks[gCurTask].quadPICT.unused4 = (*appAStack_38[0])[2].reserved;
                    gTasks[gCurTask].quadPICT.unused5 =
                         *(short *)((int)&(*appAStack_38[0])[2].name + 2);
                    ppBStack_18 = _GetString(0x14c);
                    _HLock((Handle)ppBStack_18);
                    _TEInsert((Ptr)(*ppBStack_18 + 1),(int)(short)(char)**ppBStack_18,
                              gTasks[gCurTask].te);
                    _HUnlock((Handle)ppBStack_18);
                    _ReleaseResource((Handle)ppBStack_18);
                    PutChar(tokSpace);
                    FormatDateTime(n0,dateText);
                    PutChars(dateText + 1,(int)(short)(char)dateText[0]);
                    PutChar(tokCR);
                    if (iStack_10 == 0) {
                      AVar2 = errNone;
                    }
                    else {
                      AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadLX,3,appAStack_38,
                                         (SymbolTableHandle *)0x0,(int *)0x0);
                      local_3a = (OSErr)AVar2;
                      if (local_3a == 0) {
                        iVar3 = ValueCount(appAStack_38[0]);
                        if (iVar3 == 0) {
                          AVar2 = errNone;
                        }
                        else {
                          AVar2 = TokenizeLine(appAStack_38);
                          local_3a = (OSErr)AVar2;
                          if (local_3a == 0) {
                            gCurItem.code = ecLatent;
                            gCurItem.handle = appAStack_38[0];
                            (*appAStack_38[0])->flags =
                                 (*appAStack_38[0])->flags &
                                 (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|
                                 vfFnLeftArg);
                            _HLock((Handle)appAStack_38[0]);
                            gCurItem.pos.w.hi = (short)((uint)(*appAStack_38[0])[1].size >> 0x10);
                            gCurItem.pos.w.lo = (short)(*appAStack_38[0])[1].size;
                            gTasks[gCurTask].lineCur =
                                 (byte *)((int)&(*appAStack_38[0])[1].size +
                                         (uint)(byte)((*appAStack_38[0])->rank << 2));
                            gTasks[gCurTask].lineEnd =
                                 gTasks[gCurTask].lineCur +
                                 CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
                            gCurItem.a = 0;
                            PushExec(&gCurItem);
                            gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
                            iVar3 = (int)gCurTask;
                            gTasks[iVar3].latentItem.handle = gCurItem.handle;
                            *(uint *)&gTasks[iVar3].latentItem.code =
                                 CONCAT22(gCurItem.code,gCurItem.pos.w.hi);
                            *(uint *)&gTasks[iVar3].latentItem.pos.w.lo =
                                 CONCAT31(CONCAT21(gCurItem.pos.w.lo,gCurItem.a),gCurItem.b);
                            gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_LINE_PENDING;
                            AVar2 = errNone;
                          }
                          else {
                            AVar2 = (APLError)local_3a;
                          }
                        }
                      }
                      else {
                        AVar2 = (APLError)local_3a;
                      }
                    }
                  }
                  else {
                    AVar2 = (APLError)local_3a;
                  }
                }
                else {
                  AVar2 = (APLError)local_3a;
                }
              }
              else {
                AVar2 = (APLError)local_3a;
              }
            }
            else {
              AVar2 = (APLError)local_3a;
            }
          }
          else {
            AVar2 = (APLError)local_3a;
          }
        }
        else {
          AVar2 = (APLError)local_3a;
        }
      }
      else {
        AVar2 = (APLError)local_3a;
      }
      return AVar2;
    }
  }
  return errBadFileFormat;
}


// ==== SysLOAD @ 002c0c32  size 20  callers: jt_SysLOAD

/* ⎕LOAD load a workspace [JT324; via CallSystemName] */

APLError __consulair SysLOAD(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  AVar1 = QuadLoadCommon(-1);
  return AVar1;
}


// ==== SysXLOAD @ 002c0c46  size 20  callers: jt_SysXLOAD

/* ⎕XLOAD load a workspace without running quad-LX [JT323; via CallSystemName] */

APLError __consulair SysXLOAD(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  AVar1 = QuadLoadCommon(0);
  return AVar1;
}


// ==== QuadLoadCommon @ 002c0c5a  size 504  callers: SysLOAD,SysXLOAD

/* argument checks / dialog, calls LoadWorkspaceFile [high; D_system] */

APLError __consulair QuadLoadCommon(int n0)

{
  int iVar1;
  APLValueHandle name;
  APLValueHandle result;
  int savedTask;
  OSType typeList;
  APLError err;
  Point where;
  SFReply reply;
  int modeArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  savedTask = (int)gCurTask;
  err = PeekValue(&name,0);
  if (err == errNone) {
    iVar1 = ValueCount(name);
    if (iVar1 == 0) {
      where.h = 0x3c;
      where.v = 0x50;
      typeList = 0x41504c77;
      SFGetFile();
      if (reply.good != 0) {
        err = LoadWorkspaceFile(&reply,n0);
      }
      gCurTask = savedTask._2_2_;
      if ((err == errNone) && (err = NewValue(&result,(char *)0x0,tInt,0,1), err == errNone)) {
        err = (APLError)(reply.good != 0);
        (*result)[1].size = err;
        PopAndDispose();
        PushValue(result);
        err = errNone;
      }
    }
    else if ((*name)->type == tChar) {
      if ((*name)->rank == 1) {
        if ((uint)(*name)[1].size < 0x40) {
          err = NewValue(&result,(char *)0x0,tInt,0,1);
          if (err == errNone) {
            reply.vRefNum = 0;
            reply.fName[0] = (Byte)(*name)[1].size;
            _BlockMove((void *)((int)&(*name)[1].size + (uint)(byte)((*name)->rank << 2)),
                       reply.fName + 1,(int)(short)(char)reply.fName[0]);
            err = LoadWorkspaceFile(&reply,n0);
            gCurTask = savedTask._2_2_;
            if (err == errNone) {
              (*result)[1].size = 1;
              PopAndDispose();
              PushValue(result);
              err = errNone;
            }
            else {
              DisposeValue(result);
            }
          }
        }
        else {
          err = errLength;
        }
      }
      else {
        err = errRank;
      }
    }
    else {
      err = errDomain;
    }
  }
  return err;
}


