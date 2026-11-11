// ==== QuadIO_Get @ 00170000  size 16  callers: jt_QuadIO_Get

/* read ⎕IO: index origin (0 or 1) [JT249; via CallSystemName] */

APLError __consulair QuadIO_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadIO_Set @ 00170010  size 162  callers: jt_QuadIO_Set

/* assign ⎕IO [JT267; via CallSystemName] */

APLError __consulair QuadIO_Set(APLValueHandle value)

{
  APLError AVar1;
  APLError err;
  APLScalarHandle conv;
  APLScalarHandle orig;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if ((*value)->rank == 0) {
    conv = (APLScalarHandle)value;
    orig = (APLScalarHandle)value;
    AVar1 = ObjToInteger((APLValueHandle *)&conv);
    if (AVar1 == errNone) {
      if (((*orig)->v).i < 0) {
        AVar1 = errDomain;
      }
      else if (((*orig)->v).i < 2) {
        gTasks[gCurTask].quadIO = ((*orig)->v).i;
        if (conv != orig) {
          AVar1 = DisposeIfTemp((APLValueHandle)conv);
        }
      }
      else {
        AVar1 = errDomain;
      }
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadTS_Get @ 001700b2  size 88  callers: jt_QuadTS_Get

/* read ⎕TS: time stamp [JT271; via CallSystemName] */

APLError __consulair QuadTS_Get(APLValueHandle value)

{
  ULONGINT mactime;
  DateTimeRec dt;
  int i;
  APLVectorHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  mactime = Time;
  _SecondsToDate(mactime,&dt);
  for (i = 1; i < 8; i = i + 1) {
    (&(*value)[1].size)[i] = (int)*(short *)((int)&dt + (i + -1) * 2);
  }
  return errNone;
}


// ==== QuadTS_Set @ 0017010a  size 16  callers: jt_QuadTS_Set

/* assign ⎕TS [JT286; via CallSystemName] */

APLError __consulair QuadTS_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadCT_Get @ 0017011a  size 16  callers: jt_QuadCT_Get

/* read ⎕CT: comparison tolerance (absolute) [JT291; via CallSystemName] */

APLError __consulair QuadCT_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadCT_Set @ 0017012a  size 172  callers: jt_QuadCT_Set

/* assign ⎕CT [JT257; via CallSystemName] */

APLError __consulair QuadCT_Set(APLValueHandle value)

{
  APLValue *pAVar1;
  int iVar2;
  APLError AVar3;
  char cVar4;
  char cVar5;
  bool bVar6;
  extended80 oneX;
  extended80 ct;
  APLScalar *valuePtr;
  APLScalarHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  pAVar1 = *value;
  if (pAVar1->type != tFloat) {
    return errDomain;
  }
  if (pAVar1->rank != 0) {
    return errDomain;
  }
  ct._0_4_ = pAVar1[1].size;
  ct.mantissa._2_1_ = pAVar1[1].flags;
  ct.mantissa._3_1_ = pAVar1[1].flags2;
  ct.mantissa._4_2_ = pAVar1[1].reserved;
  ct.mantissa._6_2_ = *(undefined2 *)&pAVar1[1].name;
  bVar6 = false;
  _Pack4(10,&ct,&kZeroX_17124A);
  if (!bVar6) {
    _L2X(1,&oneX);
    cVar4 = '\0';
    cVar5 = '\0';
    _Pack4(10,&ct,&oneX);
    if (cVar5 != cVar4) {
      bVar6 = false;
      goto LAB_001701a6;
    }
  }
  bVar6 = true;
LAB_001701a6:
  if (bVar6) {
    AVar3 = errDomain;
  }
  else {
    iVar2 = (int)gCurTask;
    *(undefined4 *)&gTasks[iVar2].quadCT = ct._0_4_;
    *(undefined4 *)((int)&gTasks[iVar2].quadCT.mantissa + 2) = ct.mantissa._2_4_;
    *(undefined2 *)((int)&gTasks[iVar2].quadCT.mantissa + 6) = ct.mantissa._6_2_;
    AVar3 = errNone;
  }
  return AVar3;
}


// ==== QuadDM_Get @ 001701d6  size 16  callers: jt_QuadDM_Get

/* read ⎕DM: diagnostic message [JT288; via CallSystemName] */

APLError __consulair QuadDM_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadDM_Set @ 001701e6  size 16  callers: jt_QuadDM_Set

/* assign ⎕DM [JT251; via CallSystemName] */

APLError __consulair QuadDM_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadPP_Get @ 001701f6  size 16  callers: jt_QuadPP_Get

/* read ⎕PP: print precision [JT263; via CallSystemName] */

APLError __consulair QuadPP_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadPP_Set @ 00170206  size 166  callers: jt_QuadPP_Set

/* assign quad-PP: ObjToInteger; accepts 4..19 ($17024C, $170262; the manual says 3..19), else
   errDomain; the
    number stored is read from the original value, not the converted copy. [JT279; via
   CallSystemName] */

APLError __consulair QuadPP_Set(APLValueHandle value)

{
  APLError AVar1;
  APLError err;
  APLScalarHandle conv;
  APLScalarHandle orig;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if ((*value)->rank == 0) {
    conv = (APLScalarHandle)value;
    orig = (APLScalarHandle)value;
    AVar1 = ObjToInteger((APLValueHandle *)&conv);
    if (AVar1 == errNone) {
      if (((*orig)->v).i < 4) {
        AVar1 = errDomain;
      }
      else if (((*orig)->v).i < 0x14) {
        gTasks[gCurTask].quadPP = ((*orig)->v).i;
        if (conv != orig) {
          AVar1 = DisposeIfTemp((APLValueHandle)conv);
        }
      }
      else {
        AVar1 = errDomain;
      }
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadUL_Get @ 001702ac  size 28  callers: jt_QuadUL_Get

/* read ⎕UL: user load (open workspaces) [JT268; via CallSystemName] */

APLError __consulair QuadUL_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  (*value)[1].size = gOpenWSCount;
  return errNone;
}


// ==== QuadUL_Set @ 001702c8  size 16  callers: jt_QuadUL_Set

/* assign ⎕UL [JT283; via CallSystemName] */

APLError __consulair QuadUL_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadWA_Get @ 001702d8  size 28  callers: jt_QuadWA_Get

/* read ⎕WA: workspace available [JT260; via CallSystemName] */

APLError __consulair QuadWA_Get(APLValueHandle value)

{
  int iVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  iVar1 = _FreeMem();
  (*value)[1].size = iVar1;
  return errNone;
}


// ==== QuadWA_Set @ 001702f4  size 16  callers: jt_QuadWA_Set

/* assign ⎕WA [JT276; via CallSystemName] */

APLError __consulair QuadWA_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadSI_Get @ 00170304  size 466  callers: UpdateSIWindow,jt_QuadSI_Get

/* read quad-SI: the state indicator from the exec stack: an entry for quote-quad input, execute and
   quad input, and
    'name [line' for each pending call. BUG: for a call item with no
    line item before it, lineNo and linePos are uninitialized ($1703F8); every AppendData error but
   the last is
    overwritten unchecked. [JT259; via CallSystemName] */

APLError __consulair QuadSI_Get(APLValueHandle value)

{
  Handle h;
  Size length;
  Handle fnName;
  Str255 numStr;
  ExecItem item;
  int linePos;
  int lineNo;
  int depth;
  APLError err;
  APLVectorHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  err = SetValueCount(value,0);
  if (err == errNone) {
    (*value)[1].size = 0;
    depth = 0;
    do {
      numStr[1] = 0;
      err = PeekExec(&item,depth);
      if (err != errNone) break;
      if (item.code == ecQuoteQuadInput) {
        err = AppendData(value,strSIQuoteQuad,1);
      }
      else if (item.code == ecExecute) {
        err = AppendData(value,strSIExecute,1);
      }
      else if (item.code == ecQuadInput) {
        err = AppendData(value,strSIQuad,1);
      }
      else if (item.code == ecCallPending) {
        h = (*item.handle)->name;
        _HLock(h);
        length = _GetHandleSize(h);
        AppendData(value,*h,length);
        _HUnlock(h);
        AppendData(value," [",2);
        NumToString();
        AppendData(value,numStr + 1,(int)(short)(char)numStr[0]);
        AppendData(value,"]",1);
        if (linePos < 0) {
          AppendData(value," *",2);
        }
        err = AppendData(value,"\r",1);
      }
      else if (ecImmediate < item.code) {
        linePos = item.pos.n;
      }
      depth = depth + 1;
    } while (err == errNone);
    if (err == errInternalStack) {
      err = errNone;
    }
    if (err == errInternalStack) {
      err = errNone;
    }
  }
  return err;
}


// ==== QuadSI_Set @ 001704da  size 16  callers: jt_QuadSI_Set

/* assign ⎕SI [JT275; via CallSystemName] */

APLError __consulair QuadSI_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadQuad_Get @ 001704ea  size 112  callers: jt_QuadQuad_Get

/* read ⎕: evaluated input / output [JT290; via CallSystemName] */

APLError __consulair QuadQuad_Get(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  gCurItem.code = ecQuadInput;
  gCurItem.b = 0;
  gCurItem.a = 1;
  gCurItem.handle = value;
  AVar1 = PushExec(&gCurItem);
  if (AVar1 == errNone) {
    AVar1 = SetValueCount(value,0);
    (*value)[1].size = 0;
    gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
  }
  return AVar1;
}


// ==== QuadQuad_Set @ 0017055a  size 76  callers: jt_QuadQuad_Set

/* assign quad (quad <- X): push X, DisplayValueLine (print it and end the line), PopValue it back
    into the parameter's frame slot (result ignored), return the display error. The caller
   (CallSystemName) still
    owns X. [JT253] The bra at $1705A4 carries a RETURN flow override so that the decompiler can
   structure it. */

APLError __consulair QuadQuad_Set(APLValueHandle value)

{
  APLError AVar1;
  APLError err;
  APLValueHandle valueSlot;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  valueSlot = value;
  AVar1 = PushValue(value);
  if (AVar1 == errNone) {
    AVar1 = DisplayValueLine();
    PopValue(&valueSlot);
    if (AVar1 == errNone) {
      return errNone;
    }
  }
  return AVar1;
}


// ==== QuadQuoteQuad_Get @ 001705a6  size 92  callers: jt_QuadQuoteQuad_Get

/* read ⍞: character input / output [JT282; via CallSystemName] */

APLError __consulair QuadQuoteQuad_Get(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  gCurItem.code = ecQuoteQuadInput;
  gCurItem.b = 0;
  gCurItem.a = 1;
  gCurItem.handle = value;
  AVar1 = PushExec(&gCurItem);
  if (AVar1 == errNone) {
    AVar1 = SetValueCount(value,0);
    (*value)[1].size = 0;
  }
  return AVar1;
}


// ==== QuadQuoteQuad_Set @ 00170602  size 62  callers: jt_QuadQuoteQuad_Set

/* assign ⍞ [JT256; via CallSystemName] */

APLError __consulair QuadQuoteQuad_Set(APLValueHandle value)

{
  APLError AVar1;
  APLVectorHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  valueArg = (APLVectorHandle)value;
  AVar1 = PushValue(value);
  if (AVar1 == errNone) {
    AVar1 = DisplayValue();
    PopValue((APLValueHandle *)&valueArg);
  }
  return AVar1;
}


// ==== QuadALX_Get @ 00170640  size 16  callers: jt_QuadALX_Get

/* read ⎕ALX: attention latent expression [JT247; via CallSystemName] */

APLError __consulair QuadALX_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadALX_Set @ 00170650  size 56  callers: jt_QuadALX_Set

/* assign ⎕ALX [JT274; via CallSystemName] */

APLError __consulair QuadALX_Set(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((*value)->type == tChar) {
    if ((*value)->rank == 1) {
      AVar1 = errNone;
    }
    else {
      AVar1 = errDomain;
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadELX_Get @ 00170688  size 16  callers: jt_QuadELX_Get

/* read ⎕ELX: error latent expression [JT252; via CallSystemName] */

APLError __consulair QuadELX_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadELX_Set @ 00170698  size 56  callers: jt_QuadELX_Set

/* assign ⎕ELX [JT287; via CallSystemName] */

APLError __consulair QuadELX_Set(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((*value)->type == tChar) {
    if ((*value)->rank == 1) {
      AVar1 = errNone;
    }
    else {
      AVar1 = errDomain;
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadLX_Get @ 001706d0  size 16  callers: jt_QuadLX_Get

/* read ⎕LX: latent expression [JT262; via CallSystemName] */

APLError __consulair QuadLX_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadLX_Set @ 001706e0  size 56  callers: jt_QuadLX_Set

/* assign ⎕LX [JT278; via CallSystemName] */

APLError __consulair QuadLX_Set(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((*value)->type == tChar) {
    if ((*value)->rank == 1) {
      AVar1 = errNone;
    }
    else {
      AVar1 = errDomain;
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadEN_Get @ 00170718  size 16  callers: jt_QuadEN_Get

/* read ⎕EN: error number [JT289; via CallSystemName] */

APLError __consulair QuadEN_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadEN_Set @ 00170728  size 16  callers: jt_QuadEN_Set

/* assign ⎕EN [JT255; via CallSystemName] */

APLError __consulair QuadEN_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadUnnamed1D_Get @ 00170738  size 16  callers: jt_QuadUnnamed1D_Get

/* read (unnamed id $1D): not in the name table: read does nothing, assign checks an integer 0..120
   and discards it [JT250; via CallSystemName] */

APLError __consulair QuadUnnamed1D_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadUnnamed1D_Set @ 00170748  size 134  callers: jt_QuadUnnamed1D_Set

/* assign (unnamed id $1D) [JT270; via CallSystemName] */

APLError __consulair QuadUnnamed1D_Set(APLValueHandle value)

{
  APLError AVar1;
  APLError err;
  APLScalarHandle conv;
  APLScalarHandle orig;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if ((*value)->rank == 0) {
    conv = (APLScalarHandle)value;
    orig = (APLScalarHandle)value;
    AVar1 = ObjToInteger((APLValueHandle *)&conv);
    if (AVar1 == errNone) {
      if (((*orig)->v).i < 0) {
        AVar1 = errDomain;
      }
      else if (((*orig)->v).i < 0x79) {
        if (conv != orig) {
          AVar1 = DisposeIfTemp((APLValueHandle)conv);
        }
      }
      else {
        AVar1 = errDomain;
      }
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadLC_Get @ 001707ce  size 172  callers: jt_QuadLC_Get

/* read ⎕LC: line counter [JT246; via CallSystemName] */

APLError __consulair QuadLC_Get(APLValueHandle value)

{
  int depth;
  ExecItem item;
  int code;
  int level;
  APLError err;
  APLVectorHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  valueArg = (APLVectorHandle)value;
  err = SetValueCount(value,0);
  if (err == errNone) {
    (*valueArg)->len = 0;
    level = 0;
    err = errNone;
    do {
      depth = level;
      level = level + 1;
      err = PeekExec(&item,depth);
      if (err != errNone) break;
      if (ecCallPending < item.code) {
        code = (int)item.code;
        err = AppendData((APLValueHandle)valueArg,&code,4);
        if (err != errNone) {
          return err;
        }
      }
    } while (err == errNone);
    if (err == errInternalStack) {
      err = errNone;
    }
  }
  return err;
}


// ==== QuadLC_Set @ 0017087a  size 16  callers: jt_QuadLC_Set

/* assign ⎕LC [JT258; via CallSystemName] */

APLError __consulair QuadLC_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadPR_Get @ 0017088a  size 16  callers: jt_QuadPR_Get

/* read ⎕PR: prompt replacement [JT265; via CallSystemName] */

APLError __consulair QuadPR_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadPR_Set @ 0017089a  size 54  callers: jt_QuadPR_Set

/* assign ⎕PR [JT281; via CallSystemName] */

APLError __consulair QuadPR_Set(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((*value)->type == tChar) {
    if ((*value)->rank == 0) {
      AVar1 = errNone;
    }
    else {
      AVar1 = errDomain;
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadPW_Get @ 001708d0  size 16  callers: jt_QuadPW_Get

/* read ⎕PW: print width [JT269; via CallSystemName] */

APLError __consulair QuadPW_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadPW_Set @ 001708e0  size 162  callers: jt_QuadPW_Set

/* assign quad-PW: ObjToInteger; accepts 0..120 ($17092A, $170938; the manual says 12..255), else
   errDomain; the
    number stored is read from the original value, not the converted copy. [JT284; via
   CallSystemName] */

APLError __consulair QuadPW_Set(APLValueHandle value)

{
  APLError AVar1;
  APLError err;
  APLScalarHandle conv;
  APLScalarHandle orig;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if ((*value)->rank == 0) {
    conv = (APLScalarHandle)value;
    orig = (APLScalarHandle)value;
    AVar1 = ObjToInteger((APLValueHandle *)&conv);
    if (AVar1 == errNone) {
      if (((*orig)->v).i < 0) {
        AVar1 = errDomain;
      }
      else if (((*orig)->v).i < 0x79) {
        gTasks[gCurTask].quadPW = ((*orig)->v).i;
        if (conv != orig) {
          AVar1 = DisposeIfTemp((APLValueHandle)conv);
        }
      }
      else {
        AVar1 = errDomain;
      }
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadRL_Get @ 00170982  size 72  callers: jt_QuadRL_Get

/* read ⎕RL: random link [JT261; via CallSystemName] */

APLError __consulair QuadRL_Get(APLValueHandle value)

{
  int iVar1;
  extended80 rlX;
  int rl;
  APLScalarHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  iVar1 = (int)gCurTask;
  rlX._0_4_ = *(undefined4 *)&gTasks[iVar1].quadRL;
  rlX.mantissa._2_4_ = *(undefined4 *)((int)&gTasks[iVar1].quadRL.mantissa + 2);
  rlX.mantissa._6_2_ = (undefined2)gTasks[iVar1].quadRL.mantissa;
  iVar1 = _X2L(&rlX);
  (*value)[1].size = iVar1;
  return errNone;
}


// ==== QuadRL_Set @ 001709ca  size 154  callers: jt_QuadRL_Set

/* assign ⎕RL [JT277; via CallSystemName] */

APLError __consulair QuadRL_Set(APLValueHandle value)

{
  int iVar1;
  APLError AVar2;
  extended80 seedX;
  int seed;
  APLError err;
  APLScalarHandle conv;
  APLScalarHandle orig;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  orig = (APLScalarHandle)value;
  iVar1 = ValueCount(value);
  if (iVar1 == 1) {
    conv = orig;
    AVar2 = ObjToInteger((APLValueHandle *)&conv);
    if (AVar2 == errNone) {
      _L2X(((*orig)->v).i,&seedX);
      iVar1 = (int)gCurTask;
      *(undefined4 *)&gTasks[iVar1].quadRL = seedX._0_4_;
      *(undefined4 *)((int)&gTasks[iVar1].quadRL.mantissa + 2) = seedX.mantissa._2_4_;
      *(undefined2 *)((int)&gTasks[iVar1].quadRL.mantissa + 6) = seedX.mantissa._6_2_;
      if (conv != orig) {
        AVar2 = DisposeIfTemp((APLValueHandle)conv);
      }
    }
  }
  else {
    AVar2 = errDomain;
  }
  return AVar2;
}


// ==== QuadSF_Get @ 00170a64  size 16  callers: jt_QuadSF_Get

/* read ⎕SF: quad-input prompt [JT254; via CallSystemName] */

APLError __consulair QuadSF_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadSF_Set @ 00170a74  size 56  callers: jt_QuadSF_Set

/* assign ⎕SF [JT273; via CallSystemName] */

APLError __consulair QuadSF_Set(APLValueHandle value)

{
  APLError AVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((*value)->type == tChar) {
    if ((*value)->rank == 1) {
      AVar1 = errNone;
    }
    else {
      AVar1 = errDomain;
    }
  }
  else {
    AVar1 = errDomain;
  }
  return AVar1;
}


// ==== QuadVERSION_Get @ 00170aac  size 122  callers: jt_QuadVERSION_Get

/* read ⎕VERSION: 2 11 31415 from 'APLi' 0; assign is a no-op [JT272; via CallSystemName] */

APLError __consulair QuadVERSION_Get(APLValueHandle value)

{
  byte *pbVar1;
  APLValue *pAVar2;
  undefined4 uVar3;
  byte bVar4;
  Handle res;
  undefined *savedA5;
  undefined *frameMarker;
  
  res = _GetResource(0x41504c69,0);
  pbVar1 = (byte *)*res;
  bVar4 = *pbVar1;
  pAVar2 = *value;
  uVar3 = *(undefined4 *)(pbVar1 + bVar4 + 1);
  pAVar2[1].flags = (char)((uint)uVar3 >> 0x18);
  pAVar2[1].flags2 = (char)((uint)uVar3 >> 0x10);
  pAVar2[1].reserved = (short)uVar3;
  (*value)[1].name = *(Handle *)(pbVar1 + bVar4 + 5);
  pAVar2 = *value;
  uVar3 = *(undefined4 *)(pbVar1 + bVar4 + 9);
  pAVar2[1].type = (char)((uint)uVar3 >> 0x18);
  pAVar2[1].rank = (char)((uint)uVar3 >> 0x10);
  pAVar2[1].sysId = (short)uVar3;
  _ReleaseResource(res);
  return errNone;
}


// ==== QuadVERSION_Set @ 00170b26  size 16  callers: jt_QuadVERSION_Set

/* assign ⎕VERSION [JT285; via CallSystemName] */

APLError __consulair QuadVERSION_Set(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadCLIPBOARD_Get @ 00170b36  size 596  callers: jt_QuadCLIPBOARD_Get

/* read ⎕CLIPBOARD: Mac clipboard (PICT -> bit array) [JT248; via CallSystemName] */

APLError __consulair QuadCLIPBOARD_Get(APLValueHandle value)

{
  APLClipboardValue *pAVar1;
  short sVar2;
  ushort uVar3;
  Handle ppcVar4;
  APLClipboardValueHandle h;
  RgnHandle *pppRVar5;
  byte bVar7;
  Size SVar6;
  int iVar8;
  BitMap *bm;
  LONGINT LVar9;
  GrafPort offPort;
  BitMap *map;
  int rowBytes;
  int rows;
  APLClipboardValueHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&(&offPort)[1].clipRgn;
  savedA5 = &A5;
  valueArg = (APLClipboardValueHandle)value;
  if (gClipboardState == csUnknown) {
    LVar9 = _GetScrap((Handle)gPrivScrap,0x50494354,&rows);
    if (LVar9 < 1) {
      TEFromScrapGlue();
      gClipboardState = csText;
      _UnloadScrap();
      goto LAB_00170b82;
    }
    gClipboardState = csPicture;
    _UnloadScrap();
    pppRVar5 = (RgnHandle *)frameMarker;
  }
  else {
    frameMarker = (undefined *)&(&offPort)[1].clipRgn;
    if (gClipboardState == csText) {
LAB_00170b82:
      if (((*valueArg)->pict).hdr.type != tChar) {
        ((*valueArg)->pict).hdr.type = tChar;
        ((*valueArg)->pict).hdr.rank = 1;
      }
      sVar2 = TEScrpLength;
      _SetHandleSize((Handle)valueArg,(int)(short)(sVar2 + 0x14));
      uVar3 = TEScrpLength;
      ((*valueArg)->pict).rows = (uint)uVar3;
      _HLock((Handle)valueArg);
      ppcVar4 = TEScrpHandle;
      _HLock(ppcVar4);
      ppcVar4 = TEScrpHandle;
      sVar2 = TEScrpLength;
      _BlockMove(*ppcVar4,(void *)((int)&((*valueArg)->text).data +
                                  ((byte)(((*valueArg)->pict).hdr.rank << 2) - 4)),(int)sVar2);
      ppcVar4 = TEScrpHandle;
      _HUnlock(ppcVar4);
      goto LAB_00170d74;
    }
    frameMarker = (undefined *)&(&offPort)[1].clipRgn;
    pppRVar5 = &(&offPort)[1].clipRgn;
    if (gClipboardState != csPicture) goto LAB_00170d74;
  }
  frameMarker = (undefined *)pppRVar5;
  h = valueArg;
  gScalarExtent = (int)(short)(((*gPrivScrap)->picFrame).right - ((*gPrivScrap)->picFrame).left);
  rows = (int)(short)(((*gPrivScrap)->picFrame).bottom - ((*gPrivScrap)->picFrame).top);
  rowBytes._2_2_ = ((short)((gScalarExtent & 0xfU) != 0) + (short)((uint)gScalarExtent >> 4)) * 2;
  iVar8 = LMULS(rows,gScalarExtent);
  _SetHandleSize((Handle)h,iVar8 + 0x26);
  ((*valueArg)->pict).hdr.type = tPictureBits;
  ((*valueArg)->pict).hdr.rank = 2;
  ((*valueArg)->pict).rows = rows;
  ((*valueArg)->pict).cols = gScalarExtent;
  _HLock((Handle)valueArg);
  pAVar1 = *valueArg;
  bVar7 = ((*valueArg)->pict).hdr.rank << 2;
  bm = (BitMap *)((int)&(pAVar1->text).data + (bVar7 - 4));
  bm->baseAddr = (Ptr)((pAVar1->text).data.c + bVar7 + 10);
  *(short *)((int)&(pAVar1->text).data + (uint)bVar7) = rowBytes._2_2_;
  *(undefined2 *)((int)&(pAVar1->text).data + bVar7 + 2) = 0;
  *(undefined2 *)((int)&(pAVar1->text).data + bVar7 + 4) = 0;
  *(undefined2 *)((int)&(pAVar1->text).data + bVar7 + 8) = gScalarExtent._2_2_;
  *(undefined2 *)((int)&(pAVar1->text).data + bVar7 + 6) = rows._2_2_;
  _OpenPort(&offPort);
  _SetPortBits(bm);
  offPort.portRect._0_4_ = *(undefined4 *)((int)&(pAVar1->text).data + bVar7 + 2);
  offPort.portRect._4_4_ = *(undefined4 *)((int)&(pAVar1->text).data + bVar7 + 6);
  _DrawPicture(gPrivScrap,&offPort.portRect);
  _ClosePort(&offPort);
LAB_00170d74:
  SVar6 = _GetHandleSize((Handle)valueArg);
  ((*valueArg)->pict).hdr.size = SVar6;
  _HUnlock((Handle)valueArg);
  return errNone;
}


// ==== QuadCLIPBOARD_Set @ 00170d8e  size 656  callers: jt_QuadCLIPBOARD_Set

/* WARNING: Type propagation algorithm not settling */
/* assign ⎕CLIPBOARD [JT264; via CallSystemName] */

APLError __consulair QuadCLIPBOARD_Set(APLValueHandle value)

{
  APLClipboardValue *pAVar1;
  PicHandle h;
  short sVar2;
  RgnHandle *pppRVar3;
  Size SVar4;
  byte bVar6;
  APLError AVar5;
  BitMap *src_bitmap;
  Handle ppcVar7;
  PicHandle h_00;
  PicPtr p;
  GrafPort offPort;
  APLError err;
  BitMap *bitsOrLen;
  APLClipboardValueHandle original;
  APLClipboardValueHandle cur;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)&(&offPort)[1].visRgn;
  savedA5 = &A5;
  cur = (APLClipboardValueHandle)value;
  switch((*value)->type) {
  case tChar:
    if (1 < (*value)->rank) {
      return errRank;
    }
    ppcVar7 = TEScrpHandle;
    frameMarker = (undefined *)&(&offPort)[1].visRgn;
    if (ppcVar7 != (Handle)0x0) {
      ppcVar7 = TEScrpHandle;
      frameMarker = (undefined *)&(&offPort)[1].visRgn;
      _DisposeHandle(ppcVar7);
    }
    SVar4 = ((*cur)->pict).rows;
    ppcVar7 = _NewHandle(SVar4);
    if (ppcVar7 == (Handle)0x0) {
      return errWSFull;
    }
    TEScrpHandle = ppcVar7;
    bitsOrLen._2_2_ = (short)SVar4;
    TEScrpLength = bitsOrLen._2_2_;
    _HLock(ppcVar7);
    _HLock((Handle)cur);
    _BlockMove((void *)((int)&((*cur)->text).data + ((byte)(((*cur)->pict).hdr.rank << 2) - 4)),
               *ppcVar7,SVar4);
    _HUnlock((Handle)cur);
    _HUnlock(ppcVar7);
    gClipboardState = csText;
    if (gPrivScrap == (PicHandle)0x0) {
      gClipboardState = csText;
      return errDomain;
    }
    _SetHandleSize((Handle)gPrivScrap,0);
    return errDomain;
  case tInt:
  case tFloat:
  case tByteBool:
    if ((*value)->rank != 2) {
      return errRank;
    }
    frameMarker = (undefined *)&(&offPort)[1].visRgn;
    AVar5 = ObjToPackedBool((APLValueHandle *)&cur);
    original = (APLClipboardValueHandle)value;
    if (AVar5 != errNone) {
      return AVar5;
    }
    break;
  default:
    return errDomain;
  case tPict:
    h = (PicHandle)(*value)[1].name;
    pppRVar3 = &(&offPort)[1].visRgn;
    if (h != gPrivScrap) {
      _HLock((Handle)h);
      p = *h;
      h_00 = gPrivScrap;
      SVar4 = _GetHandleSize((Handle)h);
      _PtrToXHand(p,(Handle)h_00,SVar4);
      _HUnlock((Handle)h);
      pppRVar3 = (RgnHandle *)frameMarker;
    }
    frameMarker = (undefined *)pppRVar3;
    gClipboardState = csPicture;
    sVar2 = TEScrpLength;
    if (sVar2 != 0) {
      ppcVar7 = TEScrpHandle;
      _SetHandleSize(ppcVar7,0);
      TEScrpLength = 0;
    }
    goto LAB_0017101c;
  case tBits:
    if ((*value)->rank != 2) {
      return errRank;
    }
  case tPictureBits:
    original = (APLClipboardValueHandle)0x0;
    frameMarker = (undefined *)&(&offPort)[1].visRgn;
  }
  _OpenPort(&offPort);
  _SetRectRgn(offPort.clipRgn,-16000,-16000,16000,16000);
  _HLock((Handle)cur);
  pAVar1 = *cur;
  bVar6 = ((*cur)->pict).hdr.rank << 2;
  src_bitmap = (BitMap *)((int)&(pAVar1->text).data + (bVar6 - 4));
  src_bitmap->baseAddr = (Ptr)((pAVar1->text).data.c + bVar6 + 10);
  if (gPrivScrap != (PicHandle)0x0) {
    _DisposeHandle((Handle)gPrivScrap);
  }
  gPrivScrap = _OpenPicture((Rect *)((int)&(pAVar1->text).data + bVar6 + 2));
  _CopyBits(src_bitmap,&offPort.portBits,(Rect *)((int)&(pAVar1->text).data + bVar6 + 2),
            (Rect *)((int)&(pAVar1->text).data + bVar6 + 2),0,(RgnHandle)0x0);
  _HUnlock((Handle)cur);
  _ClosePicture();
  _ClosePort(&offPort);
  gClipboardState = csPicture;
  if (original != (APLClipboardValueHandle)0x0) {
    DisposeValue((APLValueHandle)cur);
  }
  sVar2 = TEScrpLength;
  if (sVar2 != 0) {
    ppcVar7 = TEScrpHandle;
    _SetHandleSize(ppcVar7,0);
    TEScrpLength = 0;
  }
LAB_0017101c:
  AVar5 = SetValueCount((APLValueHandle)cur,0);
  ((*cur)->pict).rows = 0;
  UpdateClipboardWindow();
  return AVar5;
}


// ==== QuadPICT_Get @ 00171040  size 16  callers: jt_QuadPICT_Get

/* read ⎕PICT: picture window geometry; read does nothing [JT266; via CallSystemName] */

APLError __consulair QuadPICT_Get(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNone;
}


// ==== QuadPICT_Set @ 00171050  size 490  callers: jt_QuadPICT_Set

/* assign ⎕PICT [JT280; via CallSystemName] */

APLError __consulair QuadPICT_Set(APLValueHandle value)

{
  APLVector *pAVar1;
  APLError AVar2;
  byte bVar3;
  bool bVar4;
  APLVectorHandle conv;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if ((*value)->rank == 1) {
    if ((*value)[1].size == 6) {
      conv = (APLVectorHandle)value;
      AVar2 = ObjToInteger((APLValueHandle *)&conv);
      if (AVar2 == errNone) {
        _HLock((Handle)conv);
        pAVar1 = *conv;
        bVar3 = ((*conv)->hdr).rank << 2;
        gTasks[gCurTask].quadPICT.top = *(short *)((pAVar1->data).c + (bVar3 - 2));
        gTasks[gCurTask].quadPICT.left = *(short *)((pAVar1->data).c + bVar3 + 2);
        gTasks[gCurTask].quadPICT.height = *(short *)((pAVar1->data).c + bVar3 + 6);
        gTasks[gCurTask].quadPICT.width = *(short *)((pAVar1->data).c + bVar3 + 10);
        gTasks[gCurTask].quadPICT.unused4 = *(short *)((pAVar1->data).c + bVar3 + 0xe);
        gTasks[gCurTask].quadPICT.unused5 = *(short *)((pAVar1->data).c + bVar3 + 0x12);
        if (gPictWindow != (WindowPtr)0x0) {
          _MoveWindow(gPictWindow,gTasks[gCurTask].quadPICT.left,gTasks[gCurTask].quadPICT.top,0);
          bVar4 = gTasks[gCurTask].quadPICT.height == 0;
          if (!bVar4) {
            bVar4 = gTasks[gCurTask].quadPICT.width == 0;
          }
          if (!bVar4) {
            _SizeWindow(gPictWindow,gTasks[gCurTask].quadPICT.width,gTasks[gCurTask].quadPICT.height
                        ,0);
            _SetPort(&gPictWindow->port);
            _InvalRect(&(gPictWindow->port).portRect);
          }
        }
        _HUnlock((Handle)conv);
        if ((APLVectorHandle)value != conv) {
          DisposeValue((APLValueHandle)conv);
        }
      }
    }
    else {
      AVar2 = errLength;
    }
  }
  else {
    AVar2 = errRank;
  }
  return AVar2;
}


