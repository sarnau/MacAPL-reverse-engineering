// ==== NewWorkspace @ 002b0000  size 6382  callers: DoMenuCommand,InitApplication,NewWorkspace

/* File > New (DoMenuCommand) and start-up (InitApplication). gCurTask = first slot with wsRoot 0
   (none: errTooManyWorkspaces
    with gCurTask left at 4); NewWorkspaceTask(&wsRoot, STR 331) builds the task and its window.
   Then 48 system names, each
    NewValue(name from strSysNames) + sysId + flags + DefineName(0); any error returns at once,
   leaving the slot half built.
    Functions (tFunction, count 0, vfLocked|vfSystem|vfHidden, vf2Permanent, valence/result flags):
   XLOAD VR TRACE SVR SVQ SVO
    SVC STOP RESET NL NC MAC LOCK LOAD HIDE FX EX EDIT DUMP DL DEF CR; NC, EDIT and DEF also get
   vfHasChildren; DEF has
    sysId sidVR (runs quad-VR). Variables (vfSystem|vfHidden; WA VERSION UL TT TS SI NLT LC EN DM AV
   also vfLocked):
    IO 1, PP 10, PW 75, TT 60 (no sysId), CT ~1.42E-14 (extended at $2B19EE), RL 16807, SF 'quad:'
   CR + 6 blanks (gTasks.quadSF
    = the variable), PICT 6 ints, PORTS 0x0 char matrix, AV 0..255, NLT from a string resource (no
   sysId), TS 7 ints, VERSION
    3 ints, empty LX/ELX/ALX/DM/SI/PR/CLIPBOARD, EN 0, LC empty; quad and quote-quad (vf2Permanent).
    */

APLError __consulair NewWorkspace(void)

{
  APLValue *pAVar1;
  undefined4 uVar2;
  int iVar3;
  uint count;
  StringHandle res;
  APLValueHandle v;
  int i;
  APLError err;
  StringHandle str;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  gCurTask = 0;
  while( true ) {
    if (gCurTask == 4) {
      return errTooManyWorkspaces;
    }
    if (gTasks[gCurTask].wsRoot == (WorkspaceHandle)0x0) break;
    gCurTask = gCurTask + 1;
  }
  SetWatchCursor();
  str = _GetString(0x14b);
  _HLock((Handle)str);
  err = NewWorkspaceTask(&gTasks[gCurTask].wsRoot,*str);
  if (err != errNone) {
    return err;
  }
  _HUnlock((Handle)str);
  _ReleaseResource((Handle)str);
  err = NewValue(&v,strSysNames,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidXLOAD;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_WA_002b18f5,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidWA;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_VR_002b18f9,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidVR;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_VERSION_002b18fd,tInt,1,3);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 3;
  pAVar1->sysId = sidVERSION;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_UL_002b1906,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidUL;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_TT_002b190a,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  gTasks[gCurTask].quadTT = 0x3c;
  pAVar1[1].size = 0x3c;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_TS_002b190e,tInt,1,7);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidTS;
  pAVar1[1].size = 7;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_TRACE_002b1912,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidTRACE;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnLeftArg;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_SVR_002b1919,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidSVR;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_SVQ_002b191e,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidSVQ;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_SVO_002b1923,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidSVO;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnLeftArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_SVC_002b1928,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidSVC;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnLeftArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_STOP_002b192d,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidSTOP;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnLeftArg;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_SI_002b1933,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidSI;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_SF_002b1937,tChar,1,9);
  if (err != errNone) {
    return err;
  }
  gTasks[gCurTask].quadSF = (Handle)v;
  _HLock((Handle)v);
  pAVar1 = *v;
  pAVar1[1].size = 9;
  _BlockMove(s___002b193b,&pAVar1[1].flags,9);
  pAVar1->sysId = sidSF;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  _HUnlock((Handle)v);
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_RL_002b1945,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0x41a7;
  iVar3 = (int)gCurTask;
  *(undefined4 *)&gTasks[iVar3].quadRL = kQuadRLDefaultX._0_4_;
  *(undefined4 *)((int)&gTasks[iVar3].quadRL.mantissa + 2) = kQuadRLDefaultX.mantissa._2_4_;
  *(undefined2 *)((int)&gTasks[iVar3].quadRL.mantissa + 6) = kQuadRLDefaultX.mantissa._6_2_;
  pAVar1->sysId = sidRL;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_RESET_002b1949,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidRESET;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_PW_002b1950,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  gTasks[gCurTask].quadPW = 0x4b;
  pAVar1[1].size = 0x4b;
  pAVar1->sysId = sidPW;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_PR_002b1954,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidPR;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_PP_002b1958,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidPP;
  gTasks[gCurTask].quadPP = 10;
  pAVar1[1].size = 10;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_PORTS_002b195c,tChar,2,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidPORTS;
  pAVar1[1].size = 0;
  pAVar1[1].size = 0;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_PICT_002b1963,tInt,1,6);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidPICT;
  pAVar1[1].size = 6;
  gTasks[gCurTask].quadPICT.top = 0x16;
  pAVar1[1].flags = vfNone;
  pAVar1[1].flags2 = vf2None;
  pAVar1[1].reserved = 0x16;
  gTasks[gCurTask].quadPICT.left = 0x100;
  pAVar1[1].name = (Handle)&MonkeyLives;
  gTasks[gCurTask].quadPICT.height = 0;
  pAVar1[1].type = tNone;
  pAVar1[1].rank = 0;
  pAVar1[1].sysId = sidNone;
  gTasks[gCurTask].quadPICT.width = 0;
  pAVar1[2].size = 0;
  gTasks[gCurTask].quadPICT.unused4 = 0;
  pAVar1[2].flags = vfNone;
  pAVar1[2].flags2 = vf2None;
  pAVar1[2].reserved = 0;
  gTasks[gCurTask].quadPICT.unused5 = 2;
  pAVar1[2].name = (Handle)&UNK_00000002;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  res = _GetString(0x14d);
  count = (uint)(short)(char)**res;
  err = NewValue(&v,s_NLT_002b1969,tChar,1,count);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = count;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  _BlockMove(*res + 1,(void *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2)),count);
  _ReleaseResource((Handle)res);
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_NL_002b196e,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidNL;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_NC_002b1972,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidNC;
  pAVar1->flags = pAVar1->flags | vfHasChildren;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_MAC_002b1976,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidMAC;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_LX_002b197b,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0;
  pAVar1->sysId = sidLX;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_LOCK_002b197f,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidLOCK;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_LOAD_002b1985,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidLOAD;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_LC_002b198b,tInt,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0;
  pAVar1->sysId = sidLC;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_IO_002b198f,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidIO;
  gTasks[gCurTask].quadIO = 1;
  pAVar1[1].size = 1;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_HIDE_002b1993,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidHIDE;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_FX_002b1999,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidFX;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_EX_002b199d,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidEX;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_EN_002b19a1,tInt,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0;
  pAVar1->sysId = sidEN;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_ELX_002b19a5,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0;
  pAVar1->sysId = sidELX;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_EDIT_002b19aa,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidEDIT;
  pAVar1->flags = pAVar1->flags | vfHasChildren;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags = pAVar1->flags | vfFnLeftArg;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_DUMP_002b19b0,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidDUMP;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_DM_002b19b6,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0;
  pAVar1->sysId = sidDM;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_DL_002b19ba,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidDL;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_DEF_002b19be,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidVR;
  pAVar1->flags = pAVar1->flags | vfHasChildren;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_CT_002b19c3,tFloat,0,1);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidCT;
  iVar3 = (int)gCurTask;
  *(undefined4 *)&gTasks[iVar3].quadCT = kQuadCTDefaultX._0_4_;
  *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2) = kQuadCTDefaultX.mantissa._2_4_;
  *(undefined2 *)((int)&gTasks[iVar3].quadCT.mantissa + 6) = kQuadCTDefaultX.mantissa._6_2_;
  pAVar1[1].size = *(int *)&gTasks[iVar3].quadCT;
  uVar2 = *(undefined4 *)((int)&gTasks[iVar3].quadCT.mantissa + 2);
  pAVar1[1].flags = (char)((uint)uVar2 >> 0x18);
  pAVar1[1].flags2 = (char)((uint)uVar2 >> 0x10);
  pAVar1[1].reserved = (short)uVar2;
  *(short *)&pAVar1[1].name = (short)gTasks[iVar3].quadCT.mantissa;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_CR_002b19c7,tFunction,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidCR;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags = pAVar1->flags | vfFnRightArg;
  pAVar1->flags = pAVar1->flags | vfFnResult;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_CLIPBOARD_002b19cb,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0;
  pAVar1->sysId = sidCLIPBOARD;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_AV_002b19d6,tChar,1,0x100);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0x100;
  for (i = 0; i < 0x100; i = i + 1) {
    (&pAVar1[1].flags)[i] = (ValueFlags)i;
  }
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfLocked;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s_ALX_002b19da,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1[1].size = 0;
  pAVar1->sysId = sidALX;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s__002b19df,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidQuad;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err != errNone) {
    return err;
  }
  err = NewValue(&v,s__002b19e1,tChar,1,0);
  if (err != errNone) {
    return err;
  }
  pAVar1 = *v;
  pAVar1->sysId = sidQuoteQuad;
  pAVar1->flags = pAVar1->flags | vfSystem;
  pAVar1->flags = pAVar1->flags | vfHidden;
  pAVar1->flags2 = pAVar1->flags2 | vf2Permanent;
  err = DefineName((HandleVectorHandle)0x0,v,(SymbolTableHandle *)0x0,(int *)0x0);
  if (err == errNone) {
    _SelectWindow(gTasks[gCurTask].window);
    _ShowWindow(gTasks[gCurTask].window);
    str = _GetString(0x14a);
    _HLock((Handle)str);
    _TEInsert((Ptr)(*str + 1),(int)(short)(char)**str,gTasks[gCurTask].te);
    _HUnlock((Handle)str);
    _ReleaseResource((Handle)str);
    return errNone;
  }
  return err;
}


