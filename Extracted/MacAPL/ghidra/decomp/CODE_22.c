// ==== CompileFunctionText @ 00160000  size 2918  callers: CloseEditWindow,CompileFunctionText,SysFX

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* Compile function text: a char matrix (rows = lines, width = row length) or a char vector with CR
   line ends.
    Header (line 0): names separated by blanks; an optional 'Z<-' first; then F, X F, or X F Y (with
   a 4th name the first is dropped);
    ';' starts the locals. Each header name and local becomes a variable (char scalar, vf2NoValue,
   vfSystem, plus
    vfFnResult/vfFnLeftArg/vfFnRightArg) defined in fn->locals; fn->hdr.name = F; fn->header =
   packed names + ';' locals text.
    Lines 1..n: leading blanks skipped; a leading 'NAME:' defines the label NAME = line number (int
   scalar, vfLocked|vfSystem);
    the text is tokenized (TokenizeLine) and appended to fn->lines. Success: *fnOut = fn,
   TF_MODIFIED set.
    Always: *errLine = current line (0 = header), *unused = 0. On error the function value is not
   disposed. */

APLError __consulair
CompileFunctionText(APLValueHandle text,APLFunctionHandle *fnOut,int *errLine,int *unused)

{
  Ptr p_00;
  HandleVectorHandle context;
  Handle h;
  ValueFlags *pVVar1;
  int iVar2;
  OSErr OVar3;
  Size s1;
  bool bVar4;
  Handle h_00;
  Handle extraout_A0;
  int left;
  int width;
  APLValueHandle var_or_tokens;
  APLValueHandle lineText_or_label;
  byte localLen_or_inLabel;
  byte rightLen;
  byte fnNameLen;
  byte leftLen;
  byte resultLen;
  TokenByte *localName;
  TokenByte *rightName;
  TokenByte *fnName;
  TokenByte *leftName;
  TokenByte *resultName;
  byte hdrState;
  int unused46;
  int len;
  int lineNo;
  APLError err;
  TokenByte *start;
  TokenByte *p;
  TokenByte *end;
  TokenByte ch;
  APLValue *t;
  APLFunctionHandle fn;
  APLValueHandle textArg;
  APLFunctionHandle *fnOutArg;
  int *errLineArg;
  int *unusedArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  hdrState = hdrState & 7;
  localLen_or_inLabel = 0;
  rightLen = 0;
  fnNameLen = 0;
  leftLen = 0;
  resultLen = 0;
  textArg = text;
  fnOutArg = fnOut;
  errLineArg = errLine;
  unusedArg = unused;
  h_00 = _NewHandle(0);
  if (h_00 == (Handle)0x0) {
    return errWSFull;
  }
  err = NewValue((APLValueHandle *)&fn,(char *)0x0,tFunction,1,2);
  if (err != errNone) {
    _DisposeHandle(h_00);
    return err;
  }
  _HLock((Handle)textArg);
  t = *textArg;
  if (t->rank == 2) {
    iVar2 = -1;
  }
  else {
    iVar2 = 0;
  }
  if (iVar2 == 0) {
    width = 0x7fffffff;
  }
  else {
    width._0_1_ = t[1].flags;
    width._1_1_ = t[1].flags2;
    width._2_2_ = t[1].reserved;
  }
  context = (HandleVectorHandle)(*fn)->locals;
  end = (TokenByte *)((int)&t->size + t->size);
  lineNo = 0;
  start = (TokenByte *)((int)&t[1].size + (uint)(byte)(t->rank << 2));
  unused46 = 0;
  len = 0;
  left = width;
  p = start;
  while( true ) {
    if ((left == 0) || (end <= p)) {
      bVar4 = false;
    }
    else {
      bVar4 = true;
    }
    if (!bVar4) break;
    while ((gCharClass[*p] & ccBlank) != ccNone) {
      p = p + 1;
      left = left + -1;
    }
    ch = *p;
    if ((ch == tokCR) || (left == 0)) break;
    if ((gCharClass[ch] & ccNameStart) == ccNone) {
      err = errSyntax;
      goto LAB_00160b1c;
    }
    start = p;
    len = 1;
    while( true ) {
      p = p + 1;
      left = left + -1;
      if ((left == 0) || (end <= p)) {
        bVar4 = false;
      }
      else {
        bVar4 = true;
      }
      if ((!bVar4) || ((gCharClass[*p] & ccNameChar) == ccNone)) break;
      len = len + 1;
    }
    while ((gCharClass[*p] & ccBlank) != ccNone) {
      p = p + 1;
      left = left + -1;
    }
    if (left == 0) {
      ch = tokCR;
    }
    else {
      ch = *p;
    }
    if (ch == tokAssign) {
      if ((((resultLen != 0 || leftLen != 0) || fnNameLen != 0) || rightLen != 0) ||
          localLen_or_inLabel != 0) {
        err = errSyntax;
        goto LAB_00160b1c;
      }
      pVVar1 = &((*fn)->hdr).flags;
      *pVVar1 = *pVVar1 | vfFnResult;
      hdrState = hdrState | 0x80;
      resultLen = (byte)len;
      p = p + 1;
      left = left + -1;
      resultName = start;
    }
    else if ((hdrState & 8) == 0) {
      if (ch == tokSemicolon) {
        hdrState = hdrState | 8;
        p = p + 1;
        left = left + -1;
      }
      if (fnNameLen == 0) {
        fnNameLen = (byte)len;
        fnName = start;
      }
      else if (rightLen == 0) {
        rightLen = (byte)len;
        rightName = start;
      }
      else {
        leftName = fnName;
        leftLen = fnNameLen;
        fnName = rightName;
        fnNameLen = rightLen;
        rightLen = (byte)len;
        rightName = start;
      }
    }
    else {
      localLen_or_inLabel = (byte)len;
      localName = start;
      OVar3 = _PtrAndHand(";",h_00,1);
      err = (APLError)OVar3;
      OVar3 = _PtrAndHand(start,h_00,len);
      err = (APLError)OVar3;
      ch = *p;
      *p = 0;
      err = NewValue(&var_or_tokens,(char *)start,tChar,0,1);
      *p = ch;
      if (left != 0 && ch != tokCR) {
        p = p + 1;
        left = left + -1;
      }
      err = DefineName(context,var_or_tokens,(SymbolTableHandle *)0x0,(int *)0x0);
      if (err != errNone) goto LAB_00160b1c;
      (*var_or_tokens)->flags2 = (*var_or_tokens)->flags2 | vf2NoValue;
      (*var_or_tokens)->flags = (*var_or_tokens)->flags | vfSystem;
      err = errNone;
    }
  }
  if (iVar2 == 0) {
    p = p + 1;
  }
  else {
    p = p + left;
  }
  if (fnNameLen == 0) {
    err = errSyntax;
  }
  else {
    _PtrToHand(fnName,(uint)fnNameLen);
    ((*fn)->hdr).name = extraout_A0;
    pVVar1 = &((*fn)->hdr).flags;
    *pVVar1 = *pVVar1 & (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|
                        vfFnLeftArg);
    var_or_tokens = (APLValueHandle)_NewHandle(0);
    if (var_or_tokens == (APLValueHandle)0x0) {
      err = errWSFull;
    }
    else {
      (*fn)->header = (Handle)var_or_tokens;
      if (resultLen == 0) {
        OVar3 = _PtrAndHand(&kZeroLenByte,(*fn)->header,1);
        err = (APLError)OVar3;
        if (err != errNone) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
      }
      else {
        pVVar1 = &((*fn)->hdr).flags;
        *pVVar1 = *pVVar1 | vfFnResult;
        ch = resultName[resultLen];
        resultName[resultLen] = 0;
        err = NewValue(&var_or_tokens,(char *)resultName,tChar,0,1);
        resultName[resultLen] = ch;
        if ((err != errNone) ||
           (err = DefineName(context,var_or_tokens,(SymbolTableHandle *)0x0,(int *)0x0),
           err != errNone)) goto LAB_00160b1c;
        (*var_or_tokens)->flags2 = (*var_or_tokens)->flags2 | vf2NoValue;
        (*var_or_tokens)->flags = (*var_or_tokens)->flags | vfSystem;
        (*var_or_tokens)->flags = (*var_or_tokens)->flags | vfFnResult;
        OVar3 = _PtrAndHand(&resultLen,(*fn)->header,1);
        err = (APLError)OVar3;
        if (err != errNone) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
        OVar3 = _PtrAndHand(resultName,(*fn)->header,(uint)resultLen);
        if (OVar3 != noErr) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
        err = errNone;
      }
      if (leftLen == 0) {
        OVar3 = _PtrAndHand(&kZeroLenByte,(*fn)->header,1);
        err = (APLError)OVar3;
        if (err != errNone) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
      }
      else {
        pVVar1 = &((*fn)->hdr).flags;
        *pVVar1 = *pVVar1 | vfFnLeftArg;
        ch = leftName[leftLen];
        leftName[leftLen] = 0;
        err = NewValue(&var_or_tokens,(char *)leftName,tChar,0,1);
        leftName[leftLen] = ch;
        if ((err != errNone) ||
           (err = DefineName(context,var_or_tokens,(SymbolTableHandle *)0x0,(int *)0x0),
           err != errNone)) goto LAB_00160b1c;
        (*var_or_tokens)->flags2 = (*var_or_tokens)->flags2 | vf2NoValue;
        (*var_or_tokens)->flags = (*var_or_tokens)->flags | vfSystem;
        (*var_or_tokens)->flags = (*var_or_tokens)->flags | vfFnLeftArg;
        OVar3 = _PtrAndHand(&leftLen,(*fn)->header,1);
        err = (APLError)OVar3;
        if (err != errNone) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
        OVar3 = _PtrAndHand(leftName,(*fn)->header,(uint)leftLen);
        if (OVar3 != noErr) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
        err = errNone;
      }
      if (rightLen == 0) {
        OVar3 = _PtrAndHand(&kZeroLenByte,(*fn)->header,1);
        err = (APLError)OVar3;
        if (err != errNone) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
      }
      else {
        pVVar1 = &((*fn)->hdr).flags;
        *pVVar1 = *pVVar1 | vfFnRightArg;
        ch = rightName[rightLen];
        rightName[rightLen] = 0;
        err = NewValue(&var_or_tokens,(char *)rightName,tChar,0,1);
        rightName[rightLen] = ch;
        if ((err != errNone) ||
           (err = DefineName(context,var_or_tokens,(SymbolTableHandle *)0x0,(int *)0x0),
           err != errNone)) goto LAB_00160b1c;
        (*var_or_tokens)->flags2 = (*var_or_tokens)->flags2 | vf2NoValue;
        (*var_or_tokens)->flags = (*var_or_tokens)->flags | vfSystem;
        (*var_or_tokens)->flags = (*var_or_tokens)->flags | vfFnRightArg;
        OVar3 = _PtrAndHand(&rightLen,(*fn)->header,1);
        err = (APLError)OVar3;
        if (err != errNone) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
        OVar3 = _PtrAndHand(rightName,(*fn)->header,(uint)rightLen);
        if (OVar3 != noErr) {
          err = errWSFull;
          goto LAB_00160b1c;
        }
        err = errNone;
      }
      _HLock(h_00);
      p_00 = *h_00;
      h = (*fn)->header;
      s1 = _GetHandleSize(h_00);
      OVar3 = _PtrAndHand(p_00,h,s1);
      err = (APLError)OVar3;
      _HUnlock(h_00);
      if (err == errNone) goto LAB_001608aa;
      err = errWSFull;
    }
  }
LAB_00160b1c:
  _HUnlock((Handle)textArg);
  _DisposeHandle(h_00);
  if ((err == errNone) && (fnOutArg != (APLFunctionHandle *)0x0)) {
    *fnOutArg = fn;
  }
  if (errLineArg != (int *)0x0) {
    *errLineArg = lineNo;
  }
  if (unusedArg != (int *)0x0) {
    *unusedArg = 0;
  }
  return err;
LAB_001608aa:
  if (end <= p) goto LAB_00160b08;
  left = width;
  lineNo = lineNo + 1;
  while ((gCharClass[*p] & ccBlank) != ccNone) {
    p = p + 1;
    left = left + -1;
  }
  if (end <= p) goto LAB_00160b08;
  start = p;
  len = 0;
  localLen_or_inLabel = 0xff;
  for (; ((ch = *p, ch != tokCR && (p < end)) && (left != 0)); left = left + -1) {
    if ((localLen_or_inLabel == 0) || (ch != tokLabel)) {
      bVar4 = false;
    }
    else {
      bVar4 = true;
    }
    if (bVar4) {
      localLen_or_inLabel = 0;
      *p = 0;
      err = NewValue(&lineText_or_label,(char *)start,tInt,0,1);
      *p = ch;
      if (err != errNone) goto LAB_00160b1c;
      (*lineText_or_label)[1].size = lineNo;
      err = DefineName(context,lineText_or_label,(SymbolTableHandle *)0x0,(int *)0x0);
      if (err != errNone) goto LAB_00160b1c;
      (*lineText_or_label)->flags = (*lineText_or_label)->flags | vfLocked;
      (*lineText_or_label)->flags = (*lineText_or_label)->flags | vfSystem;
      err = errNone;
    }
    if ((localLen_or_inLabel == 0) || ((gCharClass[ch] & ccNameChar) != ccNone)) {
      bVar4 = false;
    }
    else {
      bVar4 = true;
    }
    if (bVar4) {
      localLen_or_inLabel = 0;
    }
    p = p + 1;
    len = len + 1;
  }
  if (iVar2 == 0) {
    p = p + 1;
  }
  else {
    p = p + left;
  }
  err = NewValue(&lineText_or_label,(char *)0x0,tChar,1,len);
  if (err != errNone) goto LAB_00160b1c;
  _HLock((Handle)lineText_or_label);
  _BlockMove(start,(void *)((int)&(*lineText_or_label)[1].size +
                           (uint)(byte)((*lineText_or_label)->rank << 2)),len);
  (*lineText_or_label)[1].size = len;
  _HUnlock((Handle)lineText_or_label);
  var_or_tokens = lineText_or_label;
  err = TokenizeLine(&var_or_tokens);
  if (((err != errNone) || (err = DisposeValue(lineText_or_label), err != errNone)) ||
     (err = AppendData((APLValueHandle)fn,&var_or_tokens,4), err != errNone)) goto LAB_00160b1c;
  (*var_or_tokens)->flags =
       (*var_or_tokens)->flags &
       (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
  goto LAB_001608aa;
LAB_00160b08:
  gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_MODIFIED;
  goto LAB_00160b1c;
}


// ==== SysFX @ 00160b66  size 452  callers: jt_SysFX

/* ⎕FX fix (define) a function [JT244; via CallSystemName] */

APLError __consulair SysFX(APLValueHandle value)

{
  APLError AVar1;
  int nameLen;
  int errLine;
  APLError err;
  APLFunctionHandle fn;
  APLValueHandle result;
  APLValueHandle arg;
  APLValueHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  valueArg = value;
  err = PeekValue(&arg,0);
  if (err == errNone) {
    if ((*arg)->type == tChar) {
      if ((*arg)->rank == 2) {
        err = CompileFunctionText(arg,&fn,&errLine,&nameLen);
        if (err == errNone) {
          err = DefineName((HandleVectorHandle)(*gTasks[gCurTask].wsRoot)->symbols,
                           (APLValueHandle)fn,(SymbolTableHandle *)0x0,(int *)0x0);
          if (err != errNone) {
            DisposeValue((APLValueHandle)fn);
            return err;
          }
          nameLen = _GetHandleSize(((*fn)->hdr).name);
          err = NewValue(&result,(char *)0x0,tChar,1,nameLen);
          if (err != errNone) {
            return err;
          }
          (*result)[1].size = nameLen;
          _HLock((Handle)result);
          _HLock(((*fn)->hdr).name);
          _BlockMove(*((*fn)->hdr).name,
                     (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2)),nameLen)
          ;
          _HUnlock((Handle)result);
          _HUnlock(((*fn)->hdr).name);
        }
        else {
          if ((((err != errDefn) && (err != errLabel)) && (err != errSyntax)) &&
             (err != errIllegalChar)) {
            return err;
          }
          AVar1 = NewValue(&result,(char *)0x0,tInt,0,1);
          if (AVar1 != errNone) {
            return AVar1;
          }
          (*result)[1].size = errLine;
          err = errNone;
        }
        PopAndDispose();
        PushValue(result);
        err = errNone;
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


// ==== SysNC @ 00160d2e  size 312  callers: jt_SysNC

/* ⎕NC name class [JT242; via CallSystemName] */

APLError __consulair SysNC(APLValueHandle value)

{
  APLValue *pAVar1;
  APLError AVar2;
  int iStack_28;
  APLValueHandle ppAStack_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  PeekValue(&local_14,0);
  if ((*local_14)->type == tChar) {
    if ((*local_14)->rank == 1) {
      AVar2 = NewValue(&ppAStack_1c,(char *)0x0,tInt,0,1);
      if (AVar2 == errNone) {
        _HLock((Handle)local_14);
        pAVar1 = *local_14;
        AVar2 = LookupName((HandleVectorHandle)0x0,
                           (char *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2)),
                           pAVar1[1].size,&ppAStack_18,(SymbolTableHandle *)0x0,(int *)0x0);
        if (AVar2 == errValue) {
          iStack_28 = 0;
        }
        else {
          if (AVar2 != errNone) {
            _HUnlock((Handle)local_14);
            return AVar2;
          }
          if ((*ppAStack_18)->type == tFunction) {
            iStack_28 = 3;
          }
          else {
            iStack_28 = 2;
          }
        }
        (*ppAStack_1c)[1].size = iStack_28;
        _HUnlock((Handle)local_14);
        PopAndDispose();
        PushValue(ppAStack_1c);
        AVar2 = errNone;
      }
    }
    else {
      AVar2 = errNotInThisVersion;
    }
  }
  else {
    AVar2 = errDomain;
  }
  return AVar2;
}


// ==== SysEDIT @ 00160e66  size 252  callers: jt_SysEDIT

/* ⎕EDIT open the editor [JT229; via CallSystemName] */

APLError __consulair SysEDIT(APLValueHandle value)

{
  APLError AVar1;
  uint uVar2;
  WindowPtr w;
  Str255 title;
  APLError err;
  APLValueHandle titleVal;
  APLValueHandle text;
  APLValueHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = title + 0x118;
  savedA5 = &A5;
  valueArg = value;
  AVar1 = PeekValue(&text,1);
  if ((AVar1 == errNone) && (AVar1 = PeekValue(&titleVal,0), AVar1 == errNone)) {
    if ((*text)->type == tChar) {
      if ((*text)->rank < 2) {
        AVar1 = OpenEditWindow(text);
        if (AVar1 == errNone) {
          _HLock((Handle)titleVal);
          uVar2 = ValueCount(titleVal);
          title[0] = (Byte)uVar2;
          _BlockMove((void *)((int)&(*titleVal)[1].size + (uint)(byte)((*titleVal)->rank << 2)),
                     title + 1,uVar2 & 0xff);
          w = _FrontWindow();
          _SetWTitle(w,title);
          _HUnlock((Handle)titleVal);
          PopAndDispose();
          AVar1 = PopAndDispose();
        }
      }
      else {
        AVar1 = errNotInThisVersion;
      }
    }
    else {
      AVar1 = errDomain;
    }
  }
  return AVar1;
}


// ==== SysDUMP @ 00160f62  size 242  callers: jt_SysDUMP

/* ⎕DUMP always errSymbolName [JT231; via CallSystemName] */

APLError __consulair SysDUMP(APLValueHandle value)

{
  APLError AVar1;
  int len;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  AVar1 = PeekValue(&local_14,0);
  if (AVar1 == errNone) {
    if ((*local_14)->type == tChar) {
      _HLock((Handle)local_14);
      len = ValueCount(local_14);
      LookupName((HandleVectorHandle)0x0,
                 (char *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2)),len,
                 &ppAStack_18,(SymbolTableHandle *)0x0,(int *)0x0);
      _HUnlock((Handle)local_14);
    }
    AVar1 = errSymbolName;
  }
  return AVar1;
}


// ==== SysMAC @ 00161068  size 222  callers: jt_SysMAC

/* ⎕MAC run 68000 code; id $36 (assign) is errNotInThisVersion [JT230; via CallSystemName] */

APLError __consulair SysMAC(APLValueHandle value)

{
  APLValueHandle ppAVar1;
  APLValue *pAVar2;
  undefined4 extraout_D1;
  undefined4 extraout_D2;
  undefined4 extraout_D3;
  undefined4 extraout_D4;
  undefined4 extraout_D5;
  undefined4 extraout_D6;
  undefined4 extraout_A2;
  int *in_A3;
  APLValueHandle in_A4;
  APLValueHandle local_44 [11];
  APLValue *local_18;
  code *pcStack_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)(local_44 + 0x10);
  savedA5 = &A5;
  local_44[0] = in_A4;
  local_10 = value;
  local_18 = (APLValue *)PeekValue(local_44,0);
  if (local_18 == (APLValue *)0x0) {
    _HLock((Handle)local_44[0]);
    ppAVar1 = local_44[0];
    pAVar2 = *local_44[0];
    pcStack_14 = (code *)((int)&(*local_44[0])[1].size + (uint)(byte)(pAVar2->rank << 2));
    local_44[0] = (APLValueHandle)(local_44 + 0x10);
    pAVar2 = (APLValue *)
             (*pcStack_14)(extraout_D1,extraout_D2,extraout_D3,extraout_D4,extraout_D5,extraout_D6,0
                           ,pcStack_14,pAVar2,extraout_A2,ppAVar1,0x800000);
    local_44[0][-4] = pAVar2;
    _HUnlock((Handle)local_44[0][-0x10]);
    pAVar2 = (APLValue *)NewValue((APLValueHandle *)(local_44[0] + -0x11),(char *)0x0,tInt,0,1);
    local_44[0][-5] = pAVar2;
    if (local_44[0][-5] == (APLValue *)0x0) {
      *(APLValue **)(*in_A3 + 0x10) = local_44[0][-4];
      PopAndDispose();
      pAVar2 = (APLValue *)PushValue((APLValueHandle)local_44[0][-0x11]);
      local_44[0][-5] = pAVar2;
      local_18 = local_44[0][-5];
    }
    else {
      local_18 = local_44[0][-5];
    }
  }
  return (APLError)local_18;
}


// ==== SysDL @ 00161146  size 352  callers: jt_SysDL

/* WARNING: Removing unreachable block (ram,0x00161272) */
/* ⎕DL delay (pushes an ecDelay frame) [JT234; via CallSystemName] */

APLError __consulair SysDL(APLValueHandle value)

{
  ExecItem *item;
  APLType AVar1;
  extended80 x;
  int iVar2;
  extended80 *peVar3;
  undefined2 uVar4;
  extended80 **ppeVar5;
  int *piVar6;
  extended80 *peStack_7c;
  undefined4 uStack_78;
  undefined2 uStack_74;
  undefined4 uStack_62;
  undefined1 auStack_5e [6];
  undefined4 uStack_58;
  extended80 aeStack_54 [4];
  undefined4 uStack_2c;
  undefined2 uStack_28;
  int iStack_26;
  uint uStack_20;
  int *piStack_1c;
  APLValueHandle local_18;
  APLError local_14;
  undefined1 local_10 [4];
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)(aeStack_54 + 8);
  savedA5 = &A5;
  uStack_58 = 0x16115c;
  local_10 = (undefined1  [4])value;
  local_14 = PeekValue(&local_18,0);
  if (local_14 == errNone) {
    uStack_58 = 0x161178;
    iVar2 = ValueCount(local_18);
    if (iVar2 == 1) {
      uStack_58 = 0x16118c;
      _HLock((Handle)local_18);
      peVar3 = aeStack_54;
      piVar6 = (int *)((int)&(*local_18)[1].size + (uint)(byte)((*local_18)->rank << 2));
      AVar1 = (*local_18)->type;
      piStack_1c = piVar6;
      if (AVar1 == tInt) {
        uStack_58 = 0x1611ce;
        uStack_20 = LMULS(0x3c,*piVar6);
        peVar3 = aeStack_54;
      }
      else if (AVar1 == tFloat) {
        peStack_7c = (extended80 *)kSixtyX._0_4_;
        uStack_78 = kSixtyX.mantissa._2_4_;
        uStack_74 = kSixtyX.mantissa._6_2_;
        ppeVar5 = &peStack_7c;
        uVar4 = 4;
        _Pack4(aeStack_54);
        x.sgn_and_exp = uVar4;
        x.mantissa._0_4_ = ppeVar5;
        x.mantissa._4_4_ = piVar6;
        RintX(x,peStack_7c);
        uStack_62 = 0x16123a;
        uStack_20 = _X2U(aeStack_54);
        peVar3 = (extended80 *)auStack_5e;
      }
      else {
        if (AVar1 != tByteBool) {
          return errDomain;
        }
        uStack_20 = (short)*(char *)piVar6 * 0x3c;
      }
      *(undefined4 *)((int)peVar3 + -4) = 0x16126a;
      _HUnlock((Handle)local_18);
      if (uStack_20 == 0) {
        local_14 = errNone;
      }
      else {
        uStack_28 = 0xffc4;
        uStack_2c = 0;
        iStack_26 = Ticks;
        iStack_26 = uStack_20 + iStack_26;
        *(undefined4 **)((int)peVar3 + -4) = &uStack_2c;
        item = *(ExecItem **)((int)peVar3 + -4);
        *(undefined4 *)((int)peVar3 + -4) = 0x1612a6;
        local_14 = PushExec(item);
      }
    }
    else {
      local_14 = errLength;
    }
  }
  return local_14;
}


// ==== SysRESET @ 001612aa  size 66  callers: jt_SysRESET

/* ⎕RESET clear the state indicator [JT235; via CallSystemName] */

APLError __consulair SysRESET(APLValueHandle value)

{
  APLError AVar1;
  ExecItem EStack_20;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  do {
    AVar1 = PopAndDispose();
  } while (AVar1 == errNone);
  do {
    AVar1 = PopExec(&EStack_20);
  } while (AVar1 == errNone);
  gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
  return errNone;
}


// ==== SysSTOP @ 001612ec  size 812  callers: jt_SysSTOP

/* ⎕STOP stop vector [JT227; via CallSystemName] */

APLError __consulair SysSTOP(APLValueHandle value)

{
  APLValue *pAVar1;
  Handle ppcVar2;
  char cVar3;
  byte bVar4;
  byte *pbVar5;
  APLError AVar6;
  uint uVar7;
  int iVar8;
  uint count;
  undefined1 *puVar9;
  int iStack_3c;
  int iStack_38;
  APLValueHandle ppAStack_24;
  APLValueHandle local_20;
  APLValueHandle local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  AVar6 = PeekValue(&local_14,0);
  if ((AVar6 == errNone) && (AVar6 = PeekValue(&local_18,1), AVar6 == errNone)) {
    if ((*local_18)->type == tChar) {
      if ((*local_18)->rank < 2) {
        if ((*local_14)->rank < 2) {
          uVar7 = ValueCount(local_14);
          if (uVar7 != 0) {
            local_20 = local_14;
            AVar6 = ObjToInteger(&local_14);
            if (AVar6 != errNone) {
              return AVar6;
            }
          }
          if (uVar7 == 0) {
            count = 1;
          }
          else {
            count = uVar7;
          }
          AVar6 = NewValue(&local_1c,(char *)0x0,tByteBool,uVar7 != 0,count);
          if (AVar6 == errNone) {
            if (uVar7 != 0) {
              (*local_1c)[1].size = uVar7;
            }
            _HLock((Handle)local_1c);
            puVar9 = (undefined1 *)
                     ((int)local_1c + (byte)(*(char *)((int)local_1c + 0xd) << 2) + 0x10);
            for (iStack_3c = 0; iStack_3c < (int)uVar7; iStack_3c = iStack_3c + 1) {
              puVar9[iStack_3c] = 0;
            }
            if (uVar7 == 0) {
              *puVar9 = 0xff;
            }
            _HLock((Handle)local_18);
            iVar8 = ValueCount(local_18);
            AVar6 = LookupName((HandleVectorHandle)0x0,
                               (char *)((int)&(*local_18)[1].size +
                                       (uint)(byte)((*local_18)->rank << 2)),iVar8,&ppAStack_24,
                               (SymbolTableHandle *)0x0,(int *)0x0);
            _HUnlock((Handle)local_14);
            if (AVar6 != errValue) {
              if (AVar6 != errNone) {
                DisposeValue(local_1c);
                return AVar6;
              }
              if (((*ppAStack_24)->flags & vfLocked) != vfNone) {
                DisposeValue(local_1c);
                return errLockedObject;
              }
              _HLock((Handle)local_14);
              cVar3 = *(char *)((int)local_1c + 0xd);
              iVar8 = (*ppAStack_24)[1].size;
              pAVar1 = *local_14;
              bVar4 = (*local_14)->rank;
              for (iStack_38 = 1; iStack_38 <= iVar8 + -2; iStack_38 = iStack_38 + 1) {
                ppcVar2 = (&(*ppAStack_24)[1].name)[iStack_38];
                pbVar5 = (byte *)(*ppcVar2 + 5);
                *pbVar5 = *pbVar5 & 0xf7;
                for (iStack_3c = 0; iStack_3c < (int)uVar7; iStack_3c = iStack_3c + 1) {
                  if (iStack_38 ==
                      *(int *)((int)&pAVar1[1].size + iStack_3c * 4 + (uint)(byte)(bVar4 << 2))) {
                    pbVar5 = (byte *)(*ppcVar2 + 5);
                    *pbVar5 = *pbVar5 | 8;
                    *(undefined1 *)((int)local_1c + iStack_3c + (byte)(cVar3 << 2) + 0x10) = 0xff;
                    break;
                  }
                }
              }
            }
            _HUnlock((Handle)local_1c);
            _HUnlock((Handle)local_14);
            if (local_20 != local_14) {
              DisposeValue(local_14);
            }
            PopValue(&local_14);
            PopValue(&local_18);
            PushValue(local_1c);
          }
        }
        else {
          AVar6 = errRank;
        }
      }
      else {
        AVar6 = errRank;
      }
    }
    else {
      AVar6 = errDomain;
    }
  }
  return AVar6;
}


// ==== SysTRACE @ 00161618  size 812  callers: jt_SysTRACE

/* ⎕TRACE trace vector [JT228; via CallSystemName] */

APLError __consulair SysTRACE(APLValueHandle value)

{
  APLValue *pAVar1;
  Handle ppcVar2;
  char cVar3;
  byte bVar4;
  byte *pbVar5;
  APLError AVar6;
  uint uVar7;
  int iVar8;
  uint count;
  undefined1 *puVar9;
  int iStack_3c;
  int iStack_38;
  APLValueHandle ppAStack_24;
  APLValueHandle local_20;
  APLValueHandle local_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  AVar6 = PeekValue(&local_14,0);
  if ((AVar6 == errNone) && (AVar6 = PeekValue(&local_18,1), AVar6 == errNone)) {
    if ((*local_18)->type == tChar) {
      if ((*local_18)->rank < 2) {
        if ((*local_14)->rank < 2) {
          uVar7 = ValueCount(local_14);
          if (uVar7 != 0) {
            local_20 = local_14;
            AVar6 = ObjToInteger(&local_14);
            if (AVar6 != errNone) {
              return AVar6;
            }
          }
          if (uVar7 == 0) {
            count = 1;
          }
          else {
            count = uVar7;
          }
          AVar6 = NewValue(&local_1c,(char *)0x0,tByteBool,uVar7 != 0,count);
          if (AVar6 == errNone) {
            if (uVar7 != 0) {
              (*local_1c)[1].size = uVar7;
            }
            _HLock((Handle)local_1c);
            puVar9 = (undefined1 *)
                     ((int)local_1c + (byte)(*(char *)((int)local_1c + 0xd) << 2) + 0x10);
            for (iStack_3c = 0; iStack_3c < (int)uVar7; iStack_3c = iStack_3c + 1) {
              puVar9[iStack_3c] = 0;
            }
            if (uVar7 == 0) {
              *puVar9 = 0xff;
            }
            _HLock((Handle)local_18);
            iVar8 = ValueCount(local_18);
            AVar6 = LookupName((HandleVectorHandle)0x0,
                               (char *)((int)&(*local_18)[1].size +
                                       (uint)(byte)((*local_18)->rank << 2)),iVar8,&ppAStack_24,
                               (SymbolTableHandle *)0x0,(int *)0x0);
            _HUnlock((Handle)local_14);
            if (AVar6 != errValue) {
              if (AVar6 != errNone) {
                DisposeValue(local_1c);
                return AVar6;
              }
              if (((*ppAStack_24)->flags & vfLocked) != vfNone) {
                DisposeValue(local_1c);
                return errLockedObject;
              }
              _HLock((Handle)local_14);
              cVar3 = *(char *)((int)local_1c + 0xd);
              iVar8 = (*ppAStack_24)[1].size;
              pAVar1 = *local_14;
              bVar4 = (*local_14)->rank;
              for (iStack_38 = 1; iStack_38 <= iVar8 + -2; iStack_38 = iStack_38 + 1) {
                ppcVar2 = (&(*ppAStack_24)[1].name)[iStack_38];
                pbVar5 = (byte *)(*ppcVar2 + 5);
                *pbVar5 = *pbVar5 & 0xdf;
                for (iStack_3c = 0; iStack_3c < (int)uVar7; iStack_3c = iStack_3c + 1) {
                  if (iStack_38 ==
                      *(int *)((int)&pAVar1[1].size + iStack_3c * 4 + (uint)(byte)(bVar4 << 2))) {
                    pbVar5 = (byte *)(*ppcVar2 + 5);
                    *pbVar5 = *pbVar5 | 0x20;
                    *(undefined1 *)((int)local_1c + iStack_3c + (byte)(cVar3 << 2) + 0x10) = 0xff;
                    break;
                  }
                }
              }
            }
            _HUnlock((Handle)local_1c);
            _HUnlock((Handle)local_14);
            if (local_20 != local_14) {
              DisposeValue(local_14);
            }
            PopValue(&local_14);
            PopValue(&local_18);
            PushValue(local_1c);
          }
        }
        else {
          AVar6 = errRank;
        }
      }
      else {
        AVar6 = errRank;
      }
    }
    else {
      AVar6 = errDomain;
    }
  }
  return AVar6;
}


// ==== SysLOCK @ 00161944  size 286  callers: jt_SysLOCK

/* ⎕LOCK lock objects [JT237; via CallSystemName] */

APLError __consulair SysLOCK(APLValueHandle value)

{
  APLValue *pAVar1;
  APLError AVar2;
  int len;
  undefined1 uStack_26;
  APLValueHandle ppAStack_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  PeekValue(&local_14,0);
  if ((*local_14)->type == tChar) {
    if ((*local_14)->rank < 2) {
      AVar2 = NewValue(&ppAStack_1c,(char *)0x0,tByteBool,0,1);
      if (AVar2 == errNone) {
        _HLock((Handle)local_14);
        pAVar1 = *local_14;
        len = ValueCount(local_14);
        AVar2 = LookupName((HandleVectorHandle)0x0,
                           (char *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2)),len,
                           &ppAStack_18,(SymbolTableHandle *)0x0,(int *)0x0);
        if (AVar2 == errValue) {
          uStack_26 = 0;
        }
        else {
          if (AVar2 != errNone) {
            _HUnlock((Handle)local_14);
            return AVar2;
          }
          uStack_26 = 0xff;
          (*ppAStack_18)->flags = (*ppAStack_18)->flags | vfLocked;
        }
        *(undefined1 *)&(*ppAStack_1c)[1].size = uStack_26;
        _HUnlock((Handle)local_14);
        PopAndDispose();
        PushValue(ppAStack_1c);
        AVar2 = errNone;
      }
    }
    else {
      AVar2 = errNotInThisVersion;
    }
  }
  else {
    AVar2 = errDomain;
  }
  return AVar2;
}


// ==== SysHIDE @ 00161a62  size 286  callers: jt_SysHIDE

/* ⎕HIDE hide objects [JT241; via CallSystemName] */

APLError __consulair SysHIDE(APLValueHandle value)

{
  APLValue *pAVar1;
  APLError AVar2;
  int len;
  undefined1 uStack_26;
  APLValueHandle ppAStack_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  PeekValue(&local_14,0);
  if ((*local_14)->type == tChar) {
    if ((*local_14)->rank < 2) {
      AVar2 = NewValue(&ppAStack_1c,(char *)0x0,tByteBool,0,1);
      if (AVar2 == errNone) {
        _HLock((Handle)local_14);
        pAVar1 = *local_14;
        len = ValueCount(local_14);
        AVar2 = LookupName((HandleVectorHandle)0x0,
                           (char *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2)),len,
                           &ppAStack_18,(SymbolTableHandle *)0x0,(int *)0x0);
        if (AVar2 == errValue) {
          uStack_26 = 0;
        }
        else {
          if (AVar2 != errNone) {
            _HUnlock((Handle)local_14);
            return AVar2;
          }
          uStack_26 = 0xff;
          (*ppAStack_18)->flags = (*ppAStack_18)->flags | vfHidden;
        }
        *(undefined1 *)&(*ppAStack_1c)[1].size = uStack_26;
        _HUnlock((Handle)local_14);
        PopAndDispose();
        PushValue(ppAStack_1c);
        AVar2 = errNone;
      }
    }
    else {
      AVar2 = errNotInThisVersion;
    }
  }
  else {
    AVar2 = errDomain;
  }
  return AVar2;
}


// ==== SysEX @ 00161b80  size 380  callers: jt_SysEX

/* ⎕EX expunge objects [JT243; via CallSystemName] */

APLError __consulair SysEX(APLValueHandle value)

{
  int len;
  HandleVectorHandle ppHStack_2a;
  undefined1 uStack_26;
  APLError local_24;
  APLValue *pAStack_20;
  APLValueHandle ppAStack_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  local_24 = PeekValue(&local_14,0);
  if ((*local_14)->type == tChar) {
    if ((*local_14)->rank < 2) {
      local_24 = NewValue(&ppAStack_1c,(char *)0x0,tByteBool,0,1);
      if (local_24 == errNone) {
        _HLock((Handle)local_14);
        pAStack_20 = *local_14;
        len = ValueCount(local_14);
        local_24 = LookupName((HandleVectorHandle)0x0,
                              (char *)((int)&pAStack_20[1].size +
                                      (uint)(byte)(pAStack_20->rank << 2)),len,&ppAStack_18,
                              (SymbolTableHandle *)&ppHStack_2a,(int *)0x0);
        if (local_24 == errValue) {
          uStack_26 = 0;
        }
        else {
          if (local_24 != errNone) {
            _HUnlock((Handle)local_14);
            return local_24;
          }
          if (((*ppAStack_18)->flags & vfSystem) == vfNone) {
            if ((*ppAStack_18)->sysId == sidNone) {
              local_24 = RemoveName(ppHStack_2a,ppAStack_18,0);
              if (local_24 == errNone) {
                local_24 = DisposeValue(ppAStack_18);
                if (local_24 == errNone) {
                  uStack_26 = 0xff;
                }
                else {
                  uStack_26 = 0;
                }
              }
              else {
                uStack_26 = 0;
              }
            }
            else {
              uStack_26 = 0;
            }
          }
          else {
            uStack_26 = 0;
          }
        }
        *(undefined1 *)&(*ppAStack_1c)[1].size = uStack_26;
        _HUnlock((Handle)local_14);
        local_24 = PopAndDispose();
        local_24 = PushValue(ppAStack_1c);
      }
    }
    else {
      local_24 = errNotInThisVersion;
    }
  }
  else {
    local_24 = errDomain;
  }
  return local_24;
}


// ==== SysCR @ 00161cfc  size 614  callers: jt_SysCR

/* ⎕CR canonical representation [JT238; via CallSystemName] */

APLError __consulair SysCR(APLValueHandle value)

{
  APLValue *pAVar1;
  Handle ppcVar2;
  APLError AVar3;
  int iVar4;
  Size SVar5;
  APLValueHandle ppAStack_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  AVar3 = PeekValue(&local_14,0);
  if (AVar3 == errNone) {
    if ((*local_14)->type == tChar) {
      if ((*local_14)->rank < 2) {
        _HLock((Handle)local_14);
        iVar4 = ValueCount(local_14);
        AVar3 = LookupName((HandleVectorHandle)0x0,
                           (char *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2)
                                   ),iVar4,&ppAStack_1c,(SymbolTableHandle *)0x0,(int *)0x0);
        _HUnlock((Handle)local_14);
        if (AVar3 != errValue) {
          if (AVar3 != errNone) {
            return AVar3;
          }
          if (((((*ppAStack_1c)->type == tFunction) &&
               (((*ppAStack_1c)->flags & vfLocked) == vfNone)) &&
              (((*ppAStack_1c)->flags2 & vf2NoValue) == vf2None)) &&
             ((*ppAStack_1c)->sysId == sidNone)) {
            AVar3 = NewValue(&ppAStack_18,(char *)0x0,tChar,1,0);
            if (AVar3 == errNone) {
              iVar4 = gTasks[gCurTask].outputMode;
              ppcVar2 = gTasks[gCurTask].captureHandle;
              gTasks[gCurTask].outputMode = 6;
              gTasks[gCurTask].captureHandle = (Handle)ppAStack_18;
              PushValue(ppAStack_1c);
              DisplayValue();
              PopValue(&ppAStack_1c);
              gTasks[gCurTask].outputMode = iVar4;
              gTasks[gCurTask].captureHandle = ppcVar2;
              SVar5 = _GetHandleSize((Handle)ppAStack_18);
              (*ppAStack_18)->size = SVar5;
              SVar5 = _GetHandleSize((Handle)ppAStack_18);
              (*ppAStack_18)[1].size = SVar5 + -0x14;
              TextToCharMatrix(ppAStack_18);
              PopAndDispose();
              AVar3 = PushValue(ppAStack_18);
              return AVar3;
            }
            return AVar3;
          }
        }
        AVar3 = NewValue(&ppAStack_18,(char *)0x0,tChar,2,0);
        if (AVar3 == errNone) {
          pAVar1 = *ppAStack_18;
          pAVar1[1].flags = vfNone;
          pAVar1[1].flags2 = vf2None;
          pAVar1[1].reserved = 0;
          (*ppAStack_18)[1].size = 0;
          PopAndDispose();
          AVar3 = PushValue(ppAStack_18);
        }
      }
      else {
        AVar3 = errRank;
      }
    }
    else {
      AVar3 = errDomain;
    }
  }
  return AVar3;
}


// ==== SysVR @ 00161f62  size 610  callers: jt_SysVR

/* ⎕VR visual representation; also used by quad-DEF (same id) [JT226; via CallSystemName] */

APLError __consulair SysVR(APLValueHandle value)

{
  Handle ppcVar1;
  GrafPtr pGVar2;
  APLError AVar3;
  int iVar4;
  Size SVar5;
  APLValueHandle ppAStack_1c;
  APLValueHandle ppAStack_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  AVar3 = PeekValue(&local_14,0);
  if (AVar3 == errNone) {
    if ((*local_14)->type == tChar) {
      if ((*local_14)->rank < 2) {
        _HLock((Handle)local_14);
        iVar4 = ValueCount(local_14);
        AVar3 = LookupName((HandleVectorHandle)0x0,
                           (char *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2)
                                   ),iVar4,&ppAStack_1c,(SymbolTableHandle *)0x0,(int *)0x0);
        _HUnlock((Handle)local_14);
        if (AVar3 != errValue) {
          if (AVar3 != errNone) {
            return AVar3;
          }
          if (((((*ppAStack_1c)->type == tFunction) &&
               (((*ppAStack_1c)->flags & vfLocked) == vfNone)) &&
              (((*ppAStack_1c)->flags2 & vf2NoValue) == vf2None)) &&
             ((*ppAStack_1c)->sysId == sidNone)) {
            AVar3 = NewValue(&ppAStack_18,(char *)0x0,tChar,1,0);
            pGVar2 = gPrintPortOrVRFlag;
            if (AVar3 == errNone) {
              iVar4 = gTasks[gCurTask].outputMode;
              ppcVar1 = gTasks[gCurTask].captureHandle;
              gTasks[gCurTask].outputMode = 6;
              gTasks[gCurTask].captureHandle = (Handle)ppAStack_18;
              gPrintPortOrVRFlag = (GrafPtr)&UNK_00000001;
              PushValue(ppAStack_1c);
              DisplayValue();
              PopValue(&ppAStack_1c);
              gTasks[gCurTask].outputMode = iVar4;
              gTasks[gCurTask].captureHandle = ppcVar1;
              gPrintPortOrVRFlag = pGVar2;
              SVar5 = _GetHandleSize((Handle)ppAStack_18);
              (*ppAStack_18)->size = SVar5;
              SVar5 = _GetHandleSize((Handle)ppAStack_18);
              (*ppAStack_18)[1].size = SVar5 + -0x14;
              PopAndDispose();
              AVar3 = PushValue(ppAStack_18);
              return AVar3;
            }
            return AVar3;
          }
        }
        AVar3 = NewValue(&ppAStack_18,(char *)0x0,tChar,1,0);
        if (AVar3 == errNone) {
          (*ppAStack_18)[1].size = 0;
          PopAndDispose();
          AVar3 = PushValue(ppAStack_18);
        }
      }
      else {
        AVar3 = errRank;
      }
    }
    else {
      AVar3 = errDomain;
    }
  }
  return AVar3;
}


// ==== SysNL @ 001621c4  size 628  callers: jt_SysNL

/* ⎕NL name list [JT245; via CallSystemName] */

APLError __consulair SysNL(APLValueHandle value)

{
  APLValue *pAVar1;
  APLError *pAVar2;
  bool bVar3;
  undefined4 *puStack_38;
  ExecStackHandle ppEStack_34;
  int iStack_30;
  int local_2c;
  APLError local_28;
  APLError *pAStack_24;
  int *piStack_20;
  APLValueHandle ppAStack_1c;
  APLValueHandle local_18;
  APLValueHandle local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  local_10 = value;
  local_28 = PeekValue(&local_14,0);
  if (local_28 != errNone) {
    return local_28;
  }
  local_18 = local_14;
  local_28 = ObjToInteger(&local_14);
  if (local_28 != errNone) {
    return local_28;
  }
  local_2c = ValueCount(local_14);
  if (local_2c == 0) {
    local_28 = errLength;
  }
  else {
    _HLock((Handle)local_14);
    iStack_30 = local_2c;
    pAStack_24 = (APLError *)((int)&(*local_14)[1].size + (uint)(byte)((*local_14)->rank << 2));
    do {
      iStack_30 = iStack_30 + -1;
      if (iStack_30 == -1) {
        _HUnlock((Handle)local_14);
        local_28 = NewValue(&ppAStack_1c,(char *)0x0,tChar,1,0);
        if (local_28 != errNone) goto LAB_0016241c;
        (*ppAStack_1c)[1].size = 0;
        ppEStack_34 = (*gTasks[gCurTask].wsRoot)->execStack;
        _HLock((Handle)ppEStack_34);
        iStack_30 = ValueCount((APLValueHandle)ppEStack_34);
        ElementPtr(&(*ppEStack_34)->hdr,&puStack_38,iStack_30 + -1);
        goto LAB_0016232a;
      }
      pAVar2 = pAStack_24 + 1;
      local_28 = *pAStack_24;
      if (((int)local_28 < 1) || (3 < (int)local_28)) {
        bVar3 = true;
      }
      else {
        bVar3 = false;
      }
      pAStack_24 = pAVar2;
    } while (!bVar3);
    local_28 = errDomain;
    _HUnlock((Handle)local_14);
  }
LAB_0016241c:
  if (local_14 != local_18) {
    DisposeValue(local_14);
  }
  return local_28;
LAB_0016232a:
  iStack_30 = iStack_30 + -1;
  if (iStack_30 == -1) goto LAB_0016238e;
  piStack_20 = (int *)*puStack_38;
  if (((*(byte *)(*piStack_20 + 4) & 0x40) != 0) &&
     (local_28 = NLCollectFromSymtab(ppAStack_1c,*(APLValueHandle *)(*piStack_20 + 0x14),local_14),
     local_28 != errNone)) {
    _HUnlock((Handle)ppEStack_34);
    goto LAB_0016241c;
  }
  puStack_38 = puStack_38 + -3;
  goto LAB_0016232a;
LAB_0016238e:
  _HUnlock((Handle)ppEStack_34);
  local_28 = NLCollectFromSymtab(ppAStack_1c,(APLValueHandle)(*gTasks[gCurTask].wsRoot)->symbols,
                                 local_14);
  if (local_28 == errNone) {
    if ((*ppAStack_1c)[1].size != 0) {
      (*ppAStack_1c)[1].size = (*ppAStack_1c)[1].size + -1;
      pAVar1 = *ppAStack_1c;
      pAVar1->size = pAVar1->size + -1;
      iStack_30 = pAVar1->size;
      _SetHandleSize((Handle)ppAStack_1c,iStack_30);
    }
    local_28 = TextToCharMatrix(ppAStack_1c);
    if (local_28 == errNone) {
      PopAndDispose();
      local_28 = PushValue(ppAStack_1c);
    }
  }
  goto LAB_0016241c;
}


// ==== NLCollectFromSymtab @ 00162438  size 518  callers: SysNL

/* ⎕NL helper [high; B_objects] */

int __consulair
NLCollectFromSymtab(APLValueHandle aPLValue0,APLValueHandle aPLValue1,APLValueHandle aPLValue2)

{
  APLValue *pAVar1;
  APLValue *pAVar2;
  int *piVar3;
  Handle h;
  byte bVar4;
  byte bVar5;
  char cVar6;
  undefined4 *puVar7;
  int iVar8;
  bool bVar9;
  int iVar10;
  Size length;
  APLError AVar11;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  undefined4 *puStack_20;
  undefined *savedA5;
  undefined *frameMarker;
  
  _HLock((Handle)aPLValue2);
  pAVar1 = *aPLValue2;
  bVar4 = (*aPLValue2)->rank;
  iVar10 = ValueCount(aPLValue2);
  _HLock((Handle)aPLValue1);
  pAVar2 = *aPLValue1;
  bVar5 = (*aPLValue1)->rank;
  iStack_34 = ValueCount(aPLValue1);
  puStack_20 = (undefined4 *)((int)&pAVar2[1].size + (uint)(byte)(bVar5 << 2));
  while (iVar8 = iStack_34 + -1, iStack_34 != 0) {
    puVar7 = puStack_20 + 2;
    piVar3 = (int *)*puStack_20;
    iStack_34 = iVar8;
    puStack_20 = puVar7;
    if (((*(byte *)(*piVar3 + 4) & 0x10) == 0) && ((*(byte *)(*piVar3 + 5) & 2) == 0)) {
      cVar6 = *(char *)(*piVar3 + 0xc);
      if (cVar6 == '\x01') {
LAB_00162546:
        iStack_2c = 2;
      }
      else if (cVar6 == '\x02') {
        if ((*(short *)(*piVar3 + 0xe) == 0) && ((*(byte *)(*piVar3 + 4) & 8) != 0)) {
          bVar9 = true;
        }
        else {
          bVar9 = false;
        }
        if (!bVar9) goto LAB_00162546;
        iStack_2c = 1;
      }
      else {
        if ((cVar6 == '\x03') || (cVar6 == '\x04')) goto LAB_00162546;
        if (cVar6 == '\b') {
          iStack_2c = 3;
        }
        else {
          iStack_2c = 0;
        }
      }
      for (iStack_30 = 0; iStack_30 < iVar10; iStack_30 = iStack_30 + 1) {
        if (iStack_2c == *(int *)((int)&pAVar1[1].size + iStack_30 * 4 + (uint)(byte)(bVar4 << 2)))
        {
          iStack_2c = 99;
          break;
        }
      }
      if ((iStack_2c == 99) && (h = *(Handle *)(*piVar3 + 8), h != (Handle)0x0)) {
        _HLock(h);
        length = _GetHandleSize(h);
        AVar11 = AppendData(aPLValue0,*h,length);
        _HUnlock(h);
        if ((AVar11 != errNone) || (AVar11 = AppendData(aPLValue0,"\r",1), AVar11 != errNone))
        break;
      }
    }
  }
  _HUnlock((Handle)aPLValue2);
  _HUnlock((Handle)aPLValue1);
  return 0;
}


// ==== SysSVO @ 0016263e  size 16  callers: jt_SysSVO

/* ⎕SVO shared variable offer: errNotInThisVersion [JT236; via CallSystemName] */

APLError __consulair SysSVO(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== SysSVC @ 0016264e  size 16  callers: jt_SysSVC

/* ⎕SVC shared variable control: errNotInThisVersion [JT233; via CallSystemName] */

APLError __consulair SysSVC(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== SysSVR @ 0016265e  size 16  callers: jt_SysSVR

/* ⎕SVR shared variable retract: errNotInThisVersion [JT240; via CallSystemName] */

APLError __consulair SysSVR(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


// ==== SysSVQ @ 0016266e  size 16  callers: jt_SysSVQ

/* ⎕SVQ shared variable query: errNotInThisVersion [JT239; via CallSystemName] */

APLError __consulair SysSVQ(APLValueHandle value)

{
  undefined *savedA5;
  undefined *frameMarker;
  
  return errNotInThisVersion;
}


