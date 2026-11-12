// ==== MenuOpenWorkspace @ 002c0000  size 94  callers: DoMenuCommand,MenuOpenWorkspace

/* SFGetFile 'APLw' → LoadWorkspaceFile(run LX) [high; D_system] */

APLError __consulair MenuOpenWorkspace(void)

{
  APLError AVar1;
  OSType fileType;
  APLError err;
  SFReply reply;
  Point where;
  undefined *frameMarker;
  
  SFGetFile();
  if (reply.good == 0) {
    AVar1 = errNone;
  }
  else {
    AVar1 = LoadWorkspaceFile(&reply,-1);
  }
  return AVar1;
}


// ==== WS_ReadRecord @ 002c005e  size 250  callers: WS_ReadValueTree

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* read {id, size, data} into new handle [high; D_system] */

APLError __consulair WS_ReadRecord(ParamBlockRec *pb,uchar *idBuf,Handle *hOut)

{
  OSErr OVar2;
  APLError AVar1;
  short in_D3w;
  Handle ppcVar3;
  OSErr osErr;
  int size;
  ParmBlkPtr pbArg;
  Ptr idBufArg;
  Handle *hOutArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if (idBuf == (uchar *)0x0) {
    (pb->ioParam).ioBuffer = (Ptr)&size;
  }
  else {
    (pb->ioParam).ioBuffer = (Ptr)idBuf;
  }
  (pb->ioParam).ioReqCount = 4;
  pbArg = pb;
  idBufArg = (Ptr)idBuf;
  hOutArg = hOut;
  OVar2 = pbCall(pb,0,0xa002,in_D3w);
  if (OVar2 == noErr) {
    (pbArg->ioParam).ioBuffer = (Ptr)&size;
    (pbArg->ioParam).ioReqCount = 4;
    OVar2 = pbCall(pbArg,0,0xa002,in_D3w);
    if (OVar2 == noErr) {
      ppcVar3 = _NewHandle(size);
      *hOutArg = ppcVar3;
      if (*hOutArg == (Handle)0x0) {
        AVar1 = errWSFull;
      }
      else {
        _HLock(*hOutArg);
        (pbArg->ioParam).ioBuffer = **hOutArg;
        (pbArg->ioParam).ioReqCount = size;
        OVar2 = pbCall(pbArg,0,0xa002,in_D3w);
        _HUnlock(*hOutArg);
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

APLError __consulair WS_ReadValueTree(ParamBlockRec *pb,Handle *slot)

{
  APLType AVar1;
  byte *pbVar2;
  APLError AVar3;
  int iVar4;
  Handle newName;
  Handle savedName;
  int count;
  byte *tok;
  APLValue *v_or_slot;
  short err;
  ParmBlkPtr pbArg;
  Handle *hOutArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  pbArg = pb;
  hOutArg = slot;
  AVar3 = WS_ReadRecord(pb,(uchar *)0x0,slot);
  err = (short)AVar3;
  _HLock(*hOutArg);
  v_or_slot = (APLValue *)**hOutArg;
  if (v_or_slot->name != (Handle)0x0) {
    AVar3 = WS_ReadRecord(pbArg,(uchar *)&savedName,&newName);
    err = (short)AVar3;
    if (err != 0) goto LAB_002c0472;
    if (savedName != v_or_slot->name) {
      _HUnlock(*hOutArg);
      return errBadFileFormat;
    }
    v_or_slot->name = newName;
  }
  AVar1 = v_or_slot->type;
  if (AVar1 == tTokens) {
    count = ValueCount((APLValueHandle)*hOutArg);
    tok = (byte *)((int)&v_or_slot[1].size + (uint)(byte)(v_or_slot->rank << 2));
    while (count = count + -1, count != -1) {
      if (*tok == 0x25) {
        tok = tok + 1;
        WS_ReadValueTree(pbArg,(Handle *)tok);
        *(byte *)(**(int **)tok + 4) = *(byte *)(**(int **)tok + 4) & 0x7f;
        tok = tok + 5;
        count = count + -5;
      }
      else {
        tok = tok + 1;
      }
    }
    count = -1;
  }
  else if (AVar1 == tSymbolTable) {
    count = ValueCount((APLValueHandle)*hOutArg);
    v_or_slot = (APLValue *)((int)&v_or_slot[1].size + (uint)(byte)(v_or_slot->rank << 2));
    while (count = count + -1, count != -1) {
      AVar3 = WS_ReadValueTree(pbArg,(Handle *)v_or_slot);
      err = (short)AVar3;
      if (err != 0) break;
      v_or_slot = (APLValue *)&v_or_slot->name;
    }
  }
  else if (AVar1 == tFunction) {
    if (v_or_slot->sysId == sidNone) {
      AVar3 = WS_ReadValueTree(pbArg,(Handle *)&v_or_slot[1].flags);
      err = (short)AVar3;
      if (err == 0) {
        pbVar2 = (byte *)(**(int **)&v_or_slot[1].flags + 4);
        *pbVar2 = *pbVar2 & 0x7f;
        iVar4 = ValueCount((APLValueHandle)*hOutArg);
        count = iVar4 + -2;
        if (count != 0) {
          ElementPtr(v_or_slot,&v_or_slot,1);
          AVar3 = WS_ReadRecord(pbArg,(uchar *)&savedName,(Handle *)v_or_slot);
          err = (short)AVar3;
          if (err == 0) {
            while (count = count + -1, count != -1) {
              v_or_slot = (APLValue *)&v_or_slot->flags;
              AVar3 = WS_ReadValueTree(pbArg,(Handle *)v_or_slot);
              err = (short)AVar3;
              if (err != 0) break;
              pbVar2 = (byte *)(*(int *)v_or_slot->size + 4);
              *pbVar2 = *pbVar2 & 0x7f;
            }
          }
        }
      }
    }
  }
  else if (AVar1 == tWorkspace) {
    AVar3 = WS_ReadValueTree(pbArg,(Handle *)&v_or_slot[1].flags);
    err = (short)AVar3;
    if (err == 0) {
      AVar3 = WS_ReadValueTree(pbArg,&v_or_slot[1].name);
      err = (short)AVar3;
      if (err == 0) {
        AVar3 = WS_ReadValueTree(pbArg,(Handle *)&v_or_slot[1].type);
        err = (short)AVar3;
      }
    }
  }
  else if (AVar1 == tPict) {
    AVar3 = WS_ReadRecord(pbArg,(uchar *)0x0,
                          (Handle *)((int)&v_or_slot[1].size + (uint)(byte)(v_or_slot->rank << 2)));
    err = (short)AVar3;
  }
LAB_002c0472:
  _HUnlock(*hOutArg);
  return (int)err;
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

APLError __consulair LoadWorkspaceFile(SFReply *reply,int runLX)

{
  APLValue *pAVar1;
  undefined4 n0;
  APLError AVar2;
  int iVar3;
  undefined4 extraout_D3;
  undefined4 uVar4;
  undefined4 extraout_D3_00;
  undefined4 extraout_D3_01;
  uint modDate;
  Str255 dateText;
  short header [13];
  ParamBlockRec pb;
  OSErr err;
  APLValueHandle v;
  StringHandle str;
  void *fileInfoArg;
  int runLXArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  gCurTask = 0;
  while( true ) {
    if (gCurTask == 4) {
      return errTooManyWorkspaces;
    }
    if (gTasks[gCurTask].wsRoot == (WorkspaceHandle)0x0) break;
    gCurTask = gCurTask + 1;
  }
  fileInfoArg = reply;
  runLXArg = runLX;
  SetWatchCursor();
  pb.ioParam.ioNamePtr = (StringPtr)((int)fileInfoArg + 10);
  pb.ioParam.ioVRefNum = *(INTEGER *)((int)fileInfoArg + 6);
  pb.ioParam.ioVersNum = *(SignedByte *)((int)fileInfoArg + 9);
  pb.fileParam.ioFDirIndex = 0;
  err = pbCall(&pb,0,0xa00c,(short)extraout_D3);
  uVar4 = extraout_D3;
  while( true ) {
    do {
      do {
        do {
          n0 = pb._76_4_;
          if (err != noErr) {
            if (err == nsvErr || err == fnfErr) {
              err = ~corErr;
            }
            else if (err < noErr) {
              err = 0x1e;
            }
            return (int)err;
          }
          pb.ioParam.ioPermssn = 1;
          pb.ioParam.ioMisc = (IOMiscType)0x0;
          err = pbCall(&pb,0,0xa000,(short)uVar4);
        } while (err != noErr);
        pb.ioParam.ioPosMode = 1;
        pb.ioParam.ioPosOffset = 0;
        err = pbCall(&pb,0,0xa044,(short)uVar4);
      } while (err != noErr);
      str = _GetString(0x14b);
      _HLock((Handle)str);
      AVar2 = NewWorkspaceTask(&gTasks[gCurTask].wsRoot,*str);
      err = (OSErr)AVar2;
      _HUnlock((Handle)str);
      _ReleaseResource((Handle)str);
      pb.ioParam.ioBuffer = (Ptr)header;
      pb.ioParam.ioReqCount = 0x1a;
      err = pbCall(&pb,0,0xa002,(short)extraout_D3_00);
      uVar4 = extraout_D3_00;
    } while (err != noErr);
    if (header[0] != 6) break;
    AVar2 = WS_ReadValueTree(&pb,(Handle *)(gTasks + gCurTask));
    err = (OSErr)AVar2;
    uVar4 = extraout_D3_01;
    if ((err == noErr) && (err = pbCall(&pb,0,0xa001,(short)extraout_D3_01), err == noErr)) {
      _SetWTitle(gTasks[gCurTask].window,(ConstStringPtr)((int)fileInfoArg + 10));
      _BlockMove(fileInfoArg,&gTasks[gCurTask].fileInfoValid,0x4a);
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_MODIFIED;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_INIT;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_ZOOMED;
      gTasks[gCurTask].outputMode = 1;
      gTasks[gCurTask].inputMode = 1;
      _SelectWindow(gTasks[gCurTask].window);
      _ShowWindow(gTasks[gCurTask].window);
      AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadPW,3,&v,(SymbolTableHandle *)0x0,
                         (int *)0x0);
      err = (OSErr)AVar2;
      if (err == noErr) {
        gTasks[gCurTask].quadPW = (*v)[1].size;
        AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadRL,3,&v,(SymbolTableHandle *)0x0,
                           (int *)0x0);
        err = (OSErr)AVar2;
        if (err == noErr) {
          _L2X((*v)[1].size,&gTasks[gCurTask].quadRL);
          AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadIO,3,&v,(SymbolTableHandle *)0x0,
                             (int *)0x0);
          err = (OSErr)AVar2;
          if (err == noErr) {
            gTasks[gCurTask].quadIO = (*v)[1].size;
            AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadCT,3,&v,(SymbolTableHandle *)0x0,
                               (int *)0x0);
            err = (OSErr)AVar2;
            if (err == noErr) {
              pAVar1 = *v;
              iVar3 = (int)gCurTask;
              *(int *)&gTasks[iVar3].quadCT = pAVar1[1].size;
              *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2) =
                   *(undefined4 *)&pAVar1[1].flags;
              *(undefined2 *)((int)&gTasks[iVar3].quadCT.mantissa + 6) =
                   *(undefined2 *)&pAVar1[1].name;
              AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadPP,3,&v,(SymbolTableHandle *)0x0,
                                 (int *)0x0);
              err = (OSErr)AVar2;
              if (err == noErr) {
                gTasks[gCurTask].quadPP = (*v)[1].size;
                AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadSF,3,&v,(SymbolTableHandle *)0x0
                                   ,(int *)0x0);
                err = (OSErr)AVar2;
                if (err == noErr) {
                  gTasks[gCurTask].quadSF = (Handle)v;
                  AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadPICT,5,&v,
                                     (SymbolTableHandle *)0x0,(int *)0x0);
                  err = (OSErr)AVar2;
                  if (err == noErr) {
                    gTasks[gCurTask].quadPICT.top = (*v)[1].reserved;
                    gTasks[gCurTask].quadPICT.left = *(short *)((int)&(*v)[1].name + 2);
                    gTasks[gCurTask].quadPICT.height = (*v)[1].sysId;
                    gTasks[gCurTask].quadPICT.width = (short)(*v)[2].size;
                    gTasks[gCurTask].quadPICT.unused4 = (*v)[2].reserved;
                    gTasks[gCurTask].quadPICT.unused5 = *(short *)((int)&(*v)[2].name + 2);
                    str = _GetString(0x14c);
                    _HLock((Handle)str);
                    _TEInsert((Ptr)(*str + 1),(int)(short)(char)**str,gTasks[gCurTask].te);
                    _HUnlock((Handle)str);
                    _ReleaseResource((Handle)str);
                    PutChar(tokSpace);
                    FormatDateTime(n0,dateText);
                    PutChars(dateText + 1,(int)(short)(char)dateText[0]);
                    PutChar(tokCR);
                    if (runLXArg == 0) {
                      AVar2 = errNone;
                    }
                    else {
                      AVar2 = LookupName((HandleVectorHandle)0x0,strWsQuadLX,3,&v,
                                         (SymbolTableHandle *)0x0,(int *)0x0);
                      err = (OSErr)AVar2;
                      if (err == noErr) {
                        iVar3 = ValueCount(v);
                        if (iVar3 == 0) {
                          AVar2 = errNone;
                        }
                        else {
                          AVar2 = TokenizeLine(&v);
                          err = (OSErr)AVar2;
                          if (err == noErr) {
                            gCurItem.code = ecLatent;
                            gCurItem.handle = v;
                            (*v)->flags = (*v)->flags &
                                          (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|
                                           vfFnRightArg|vfFnLeftArg);
                            _HLock((Handle)v);
                            gCurItem.pos.w.hi = (short)((uint)(*v)[1].size >> 0x10);
                            gCurItem.pos.w.lo = (short)(*v)[1].size;
                            gTasks[gCurTask].lineCur =
                                 (byte *)((int)&(*v)[1].size + (uint)(byte)((*v)->rank << 2));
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
                            AVar2 = (APLError)err;
                          }
                        }
                      }
                      else {
                        AVar2 = (APLError)err;
                      }
                    }
                  }
                  else {
                    AVar2 = (APLError)err;
                  }
                }
                else {
                  AVar2 = (APLError)err;
                }
              }
              else {
                AVar2 = (APLError)err;
              }
            }
            else {
              AVar2 = (APLError)err;
            }
          }
          else {
            AVar2 = (APLError)err;
          }
        }
        else {
          AVar2 = (APLError)err;
        }
      }
      else {
        AVar2 = (APLError)err;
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


