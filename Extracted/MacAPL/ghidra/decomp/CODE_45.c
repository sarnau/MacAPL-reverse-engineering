// ==== UIntToRadixStr @ 002d0000  size 180  callers: FormatExtended,UIntToRadixStr

/* Write value in base radix (digits 0-9 then A-Z) at dst, most significant first (recursive);
   returns the end in A0 */

char * __consulair UIntToRadixStr(char *dst,uint value,short radix)

{
  char cVar1;
  char *pcVar2;
  UDivResult UVar3;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (value < (ushort)radix) {
    if (value < 10) {
      cVar1 = (char)value + '0';
    }
    else {
      cVar1 = (char)value + '7';
    }
    *dst = cVar1;
    pcVar2 = dst + 1;
  }
  else {
    UVar3 = LDIVU((uint)(ushort)radix,value);
    pcVar2 = UIntToRadixStr(dst,UVar3.quot,radix);
    UVar3 = LDIVU((uint)(ushort)radix,value);
    pcVar2 = UIntToRadixStr(pcVar2,UVar3.rem,radix);
  }
  return pcVar2;
}


// ==== SANE_X2Dec @ 002d00b4  size 14  callers: FormatExtended

/* SANE FOB2D: *d = decimal record of *x in format *f */

void __consulair SANE_X2Dec(extended80 *x,Decimal *d,DecForm *f)

{
  _Pack4(0xb,d,x,f);
  return;
}


// ==== StrNCopy @ 002d00c2  size 26  callers: FormatExtended

/* strncpy: copy n bytes, padding with NULs after the end of src; returns dst in A0 */

char * __consulair StrNCopy(char *dst,char *src,short n)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  char *pcVar4;
  char *pcVar5;
  
  uVar3 = n & 0x7fff;
  pcVar4 = dst;
  while (uVar2 = uVar3 - 1, 0 < (short)uVar3) {
    cVar1 = *src;
    pcVar5 = pcVar4 + 1;
    *pcVar4 = cVar1;
    uVar3 = uVar2;
    pcVar4 = pcVar5;
    if (cVar1 != '\0') {
      src = src + 1;
    }
  }
  return dst;
}


// ==== FormatExtended @ 002d00dc  size 974  callers: DisplayValue,FormatExtended

/* Format *x as text at *pp (advanced past it); returns the sign char ('-', or '+'/' ' for x >= 0
   when plusSign/spaceSign), the sign itself is not written. expChar 0 = fixed with `digits`
   decimals; else scientific with digits+1 significant digits and that exponent letter, exponent
   written as sign + at least 2 digits (E+05). general: in scientific mode use fixed when -3 <=
   exponent <= digits (one recursion), and strip trailing zeros and the point unless keepZeros.
   Specials: 0, '?', INF, NAN(code). DisplayValue: (&p, x, 'E', -1, quad-PP-1, 0, 0, 0). */

char __consulair
FormatExtended(char **pp,extended80 *x,char expChar,char general,short digits,short plusSign,
              short spaceSign,int keepZeros)

{
  uint8_t *dst;
  bool bVar1;
  char cVar2;
  char *pcVar3;
  DecForm form;
  Decimal dec;
  short pointPos;
  short pos;
  short i;
  char sign;
  char **ppCopy;
  char *p;
  char *point;
  char **ppArg;
  extended80 *xArg;
  int expCharArg;
  int generalArg;
  int digitsArg;
  int plusArg;
  int spaceArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  dst = (uint8_t *)*pp;
  form.style._0_1_ = expChar == '\0';
  if ((bool)form.style._0_1_) {
    form.digits = digits;
  }
  else {
    form.digits = digits + 1;
  }
  SANE_X2Dec(x,&dec,&form);
  sign = '\0';
  if ((dec._0_2_ & 0xff00) == 0) {
    if (plusSign == 0) {
      if (spaceSign != 0) {
        sign = ' ';
      }
    }
    else {
      sign = '+';
    }
  }
  else {
    sign = '-';
  }
  if (dec.sig[1] == 0x30) {
    dec.exp = 0;
    dec.sig[0] = 1;
LAB_002d01e8:
    point = (char *)0x0;
    if (expChar == '\0') {
      pointPos = -dec.exp;
      p = (char *)dst;
      if ((char)dec.sig[0] <= pointPos) {
        *dst = 0x30;
        point = (char *)(dst + 2);
        dst[1] = 0x2e;
        p = point;
        for (; (char)dec.sig[0] < pointPos; pointPos = pointPos + -1) {
          *p = '0';
          p = p + 1;
        }
        pointPos = pointPos + 1;
      }
      i = 0;
    }
    else {
      pointPos = (short)(char)dec.sig[0];
      dec.exp = pointPos + -1 + dec.exp;
      if (general != '\0') {
        if ((digits < dec.exp) || (dec.exp < -3)) {
          bVar1 = false;
        }
        else {
          bVar1 = true;
        }
        if (bVar1) {
          cVar2 = FormatExtended(pp,x,'\0',general,digits - dec.exp,plusSign,spaceSign,
                                 (int)keepZeros._2_2_);
          return cVar2;
        }
      }
      p = (char *)(dst + 1);
      *dst = dec.sig[1];
      i = 1;
    }
    pos = (short)(char)dec.sig[0];
    while( true ) {
      if (pos == pointPos) {
        point = p + 1;
        *p = '.';
        p = point;
      }
      if ((char)dec.sig[0] <= i) break;
      *p = dec.sig[i + 1];
      i = i + 1;
      pos = pos + -1;
      p = p + 1;
    }
    if (point == (char *)0x0) {
      point = p + 1;
      *p = '.';
      p = point;
    }
    if ((general == '\0') || (keepZeros._2_2_ != 0)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      for (; p[-1] == '0'; p = p + -1) {
      }
      if (p[-1] == '.') {
        p = p + -1;
      }
    }
    else {
      if (digits == 0) {
        if (keepZeros._2_2_ == 0) {
          point = point + -1;
        }
      }
      else {
        while ((int)p - (int)point < (int)digits) {
          *p = '0';
          p = p + 1;
        }
      }
      if (point != (char *)0x0) {
        p = point + digits;
      }
    }
    pcVar3 = p;
    if (expChar != '\0') {
      *p = expChar;
      if (dec.exp < 0) {
        p[1] = '-';
        dec.exp = -dec.exp;
      }
      else {
        p[1] = '+';
      }
      p = p + 2;
      if (dec.exp < 10) {
        p = pcVar3 + 3;
        pcVar3[2] = '0';
      }
      p = UIntToRadixStr(p,(int)dec.exp,10);
    }
    goto LAB_002d049a;
  }
  if (dec.sig[1] == 0x3f) {
    p = (char *)(dst + 1);
    *dst = 0x3f;
    goto LAB_002d049a;
  }
  if (dec.sig[1] == 0x49) {
LAB_002d01c6:
    StrNCopy((char *)dst,"INF",3);
    p = (char *)(dst + 3);
  }
  else {
    if (dec.sig[1] != 0x4e) {
      if (dec.sig[1] == 0x69) goto LAB_002d01c6;
      if (dec.sig[1] != 0x6e) goto LAB_002d01e8;
    }
    StrNCopy((char *)dst,"NAN(",4);
    pcVar3 = UIntToRadixStr((char *)(dst + 4),(uint)*(byte *)((int)&x->mantissa + 1),10);
    p = pcVar3 + 1;
    *pcVar3 = ')';
  }
LAB_002d049a:
  *pp = p;
  return sign;
}


// ==== DisplayValue @ 002d04aa  size 3542  callers: AssignName,DisplayValue,DisplayValueLine,OpenEditWindow,PrimMonadicFormat,PrintFunctionLine,QuadQuoteQuad_Set,SysCR,SysVR

/* Print the top of the value stack (PeekValue depth 0) by type:
    tChar: cols chars per row; tInt: NumToString, right-aligned columns for rank > 1; tFloat:
   FormatExtended with quad-PP-1 digits;
    tByteBool/tBits: ' 1'/' 0'; tTokens: PrintFunctionLine; tNested: each element recursively, no
   separators;
    tSymbolTable: DumpSymbolTable; tFunction: header + numbered lines (quad-VR style when
   gPrintPortOrVRFlag is non-zero: quad-VR or printing);
    tPict/tPictureBits: shown in the picture window (placed and sized by quad-PICT, else the picture
   size); others errNotInThisVersion.
    After each row of planes (shape[rank-2] rows) one extra blank line. Polls DoOneEvent: attention
   -> errAttention.
    Sets gHitPart = -1 (DisplayValueLine then ends the line) or 0 for pictures. */

APLError __consulair DisplayValue(void)

{
  APLValue *pAVar1;
  byte bVar2;
  APLValueHandle value_00;
  APLError AVar3;
  uint uVar4;
  int iVar5;
  short digits_00;
  char cVar8;
  Size SVar6;
  uint uVar7;
  TokenByte *pTVar9;
  BitMap *bits;
  extended80 *x;
  byte *pbVar10;
  char *pcVar11;
  undefined4 *puVar12;
  bool bVar13;
  DivResult DVar14;
  int scratch;
  uint pad;
  uint colWidth;
  int row;
  uint col_or_len;
  int rowsPerPlane;
  uint cols;
  uchar *p;
  uchar numStr [54];
  short digits;
  int vrNumbering_or_width;
  uint count;
  int elemSize;
  int lineNo;
  uint rank;
  uint type;
  APLError err;
  APLValue *v;
  APLValueHandle elem;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = numStr + 0x6c;
  AVar3 = PeekValue(&value,0);
  if (AVar3 != errNone) {
    return AVar3;
  }
  gHitPart = -1;
  _HLock((Handle)value);
  pAVar1 = *value;
  uVar7 = (uint)pAVar1->type;
  uVar4 = (uint)pAVar1->rank;
  if (uVar4 == 0) {
    rowsPerPlane = 1;
    cols = 1;
  }
  else {
    cols = *(uint *)(&pAVar1->type + uVar4 * 4);
    if (uVar4 == 1) {
      rowsPerPlane = 1;
    }
    else {
      rowsPerPlane = (int)(&pAVar1->name)[uVar4];
    }
  }
  bVar2 = gElemSize[uVar7];
  count = ValueCount(value);
  bits = (BitMap *)((int)&pAVar1[1].size + (uint)(byte)(pAVar1->rank << 2));
  err = errNone;
  switch(uVar7) {
  case 1:
    if (count != 0) {
      row = 0;
      do {
        if (count < cols) {
          uVar7 = count;
        }
        else {
          uVar7 = cols;
        }
        err = PutChars((TokenByte *)bits,uVar7);
        count = count - cols;
        if ((int)count < 1) goto LAB_002d128c;
        bits = (BitMap *)((int)&bits->baseAddr + cols);
        PutChar(tokCR);
        row = row + 1;
        if ((uint)rowsPerPlane <= (uint)row) {
          row = 0;
          PutChar(tokCR);
        }
        err = DoOneEvent();
        if (err != errNone) goto LAB_002d128c;
      } while (gErrorJustReported == 0);
      err = errAttention;
    }
    break;
  case 2:
    if (count != 0) {
      colWidth = 1;
      if (1 < uVar4) {
        for (row = 0; row < (int)count; row = row + 1) {
          scratch = (int)bits->baseAddr;
          if (scratch < 0) {
            scratch = -scratch;
          }
          bits = (BitMap *)&bits->rowBytes;
          col_or_len = 1;
          if (scratch < 0) {
            col_or_len = 2;
          }
          while( true ) {
            DVar14 = LDIVS(10,scratch);
            scratch = DVar14.quot;
            if (scratch == 0) break;
            col_or_len = col_or_len + 1;
          }
          if ((int)colWidth < (int)col_or_len) {
            colWidth = col_or_len;
          }
        }
      }
      row = 0;
      do {
        col_or_len = cols;
        while (col_or_len != 0) {
          NumToString();
          if (numStr[1] == '-') {
            numStr[1] = 0xaa;
          }
          for (pad = colWidth; numStr[0] < pad; pad = pad - 1) {
            PutChar(tokSpace);
          }
          PutChars(numStr + 1,(uint)numStr[0]);
          col_or_len = col_or_len - 1;
          if (col_or_len == 0) break;
          PutChar(tokSpace);
          err = DoOneEvent();
          if (err != errNone) goto LAB_002d128c;
          if (gErrorJustReported != 0) {
            err = errAttention;
            goto LAB_002d128c;
          }
        }
        count = count - cols;
        if ((int)count < 1) break;
        err = PutChar(tokCR);
        row = row + 1;
        if ((uint)rowsPerPlane <= (uint)row) {
          row = 0;
          err = PutChar(tokCR);
        }
      } while( true );
    }
    break;
  case 3:
    if (count != 0) {
      digits_00 = (short)gTasks[gCurTask].quadPP + -1;
      colWidth = 1;
      if (1 < uVar4) {
        for (row = 0; row < (int)count; row = row + 1) {
          p = numStr;
          cVar8 = FormatExtended((char **)&p,(extended80 *)bits,'E',-1,digits_00,0,0,0);
          col_or_len = (int)p - (int)numStr;
          if (cVar8 != ' ') {
            col_or_len = col_or_len + 1;
          }
          if ((int)colWidth < (int)col_or_len) {
            colWidth = col_or_len;
          }
          bits = (BitMap *)&(bits->bounds).bottom;
          err = DoOneEvent();
          if (gErrorJustReported != 0) {
            err = errAttention;
            goto LAB_002d128c;
          }
          if (err != errNone) goto LAB_002d128c;
        }
      }
      x = (extended80 *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
      row = 0;
      do {
        col_or_len = cols;
        while (col_or_len != 0) {
          p = numStr;
          cVar8 = FormatExtended((char **)&p,x,'E',-1,digits_00,0,0,0);
          if (cVar8 == '-') {
            PutChar(tokHighMinus);
          }
          *p = '\0';
          x = x + 1;
          iVar5 = CStrLen((char *)numStr);
          for (pad = (colWidth - (int)(short)(cVar8 == '-')) - iVar5; 0 < (int)pad; pad = pad - 1) {
            PutChar(tokSpace);
          }
          for (p = numStr; *p != '\0'; p = p + 1) {
            if (*p == '-') {
              *p = 0xaa;
            }
          }
          iVar5 = CStrLen((char *)numStr);
          PutChars(numStr,iVar5);
          col_or_len = col_or_len - 1;
          if (col_or_len == 0) break;
          PutChar(tokSpace);
          err = DoOneEvent();
          if (gErrorJustReported != 0) {
            err = errAttention;
            goto LAB_002d128c;
          }
          if (err != errNone) goto LAB_002d128c;
        }
        count = count - cols;
        if ((int)count < 1) break;
        err = PutChar(tokCR);
        row = row + 1;
        if ((uint)rowsPerPlane <= (uint)row) {
          row = 0;
          err = PutChar(tokCR);
        }
      } while( true );
    }
    break;
  case 4:
    if (count != 0) {
      row = 0;
      while( true ) {
        col_or_len = cols;
        while (col_or_len = col_or_len - 1, col_or_len != 0xffffffff) {
          if (*(char *)&bits->baseAddr == '\0') {
            pTVar9 = strBoolZero;
          }
          else {
            pTVar9 = strBoolOne;
          }
          PutChars(pTVar9,2);
          bits = (BitMap *)((int)&bits->baseAddr + 1);
          err = DoOneEvent();
          if (gErrorJustReported != 0) {
            err = errAttention;
            goto LAB_002d128c;
          }
          if (err != errNone) goto LAB_002d128c;
        }
        count = count - cols;
        if ((int)count < 1) break;
        err = PutChar(tokCR);
        row = row + 1;
        if ((uint)rowsPerPlane <= (uint)row) {
          row = 0;
          err = PutChar(tokCR);
        }
      }
    }
    break;
  case 5:
    if (count != 0) {
      PrintFunctionLine((TokenByte *)bits,count,0);
    }
    break;
  case 6:
    do {
      count = count - 1;
      if (count == 0xffffffff) break;
      elem = (APLValueHandle)bits->baseAddr;
      bits = (BitMap *)((int)&bits->baseAddr + (int)(short)(char)bVar2);
      if ((elem != (APLValueHandle)0x0) &&
         (((err = PushValue(elem), err != errNone || (err = DisplayValue(), err != errNone)) ||
          (err = PopValue(&elem), err != errNone)))) break;
      err = DoOneEvent();
      if (gErrorJustReported != 0) {
        err = errAttention;
        break;
      }
    } while (err == errNone);
    break;
  case 7:
    DumpSymbolTable((SymbolTableHandle)value);
    break;
  case 8:
    bVar13 = gPrintPortOrVRFlag != (GrafPtr)0x0;
    if (bVar13) {
      PutChars(strVRHeader,5);
    }
    if ((pAVar1->flags & vfFnResult) != vfNone) {
      elem = (APLValueHandle)pAVar1[1].name;
      _HLock((Handle)elem);
      PutChars((TokenByte *)((int)&(*elem)->size + 1),(uint)*(byte *)&(*elem)->size);
      PutChar(tokAssign);
      _HUnlock((Handle)elem);
    }
    if ((pAVar1->flags & vfFnLeftArg) != vfNone) {
      elem = (APLValueHandle)pAVar1[1].name;
      _HLock((Handle)elem);
      pbVar10 = (byte *)((int)&(*elem)->size + (uint)(byte)(*(char *)&(*elem)->size + 1));
      PutChars(pbVar10 + 1,(uint)*pbVar10);
      PutChar(tokSpace);
      _HUnlock((Handle)elem);
    }
    elem = (APLValueHandle)pAVar1->name;
    _HLock((Handle)elem);
    SVar6 = _GetHandleSize((Handle)elem);
    PutChars((TokenByte *)*elem,SVar6);
    _HUnlock((Handle)elem);
    if (count != 0) {
      elem = (APLValueHandle)pAVar1[1].name;
      _HLock((Handle)elem);
      if ((pAVar1->flags & vfFnRightArg) != vfNone) {
        PutChar(tokSpace);
        pcVar11 = (char *)((int)&(*elem)->size + (uint)(byte)(*(char *)&(*elem)->size + 1));
        pbVar10 = (byte *)(pcVar11 + (byte)(*pcVar11 + 1));
        PutChars(pbVar10 + 1,(uint)*pbVar10);
      }
      pcVar11 = (char *)((int)&(*elem)->size + (uint)(byte)(*(char *)&(*elem)->size + 1));
      pcVar11 = pcVar11 + (byte)(*pcVar11 + 1);
      cVar8 = *pcVar11;
      pAVar1 = *elem;
      SVar6 = _GetHandleSize((Handle)elem);
      PutChars((TokenByte *)(pcVar11 + (byte)(cVar8 + 1)),
               SVar6 - ((int)(pcVar11 + (byte)(cVar8 + 1)) - (int)pAVar1));
      _HUnlock((Handle)elem);
      count = count - 2;
      puVar12 = (undefined4 *)((int)&(*value)[1].name + (uint)(byte)((*value)->rank << 2));
      while (count = count - 1, count != 0xffffffff) {
        PutChar(tokCR);
        if (bVar13) {
          PutChar(tokLBracket);
          NumToString();
          PutChars(numStr + 1,(uint)numStr[0]);
          PutChar(tokRBracket);
          PutChars(strLinePad,(uint)(byte)(3 - numStr[0]));
        }
        elem = (APLValueHandle)*puVar12;
        _HLock((Handle)elem);
        iVar5 = ValueCount(elem);
        PrintFunctionLine((TokenByte *)((int)&(*elem)[1].size + (uint)(byte)((*elem)->rank << 2)),
                          iVar5,0);
        _HUnlock((Handle)elem);
        puVar12 = puVar12 + 1;
      }
      if (bVar13) {
        PutChars(strVRClose,6);
      }
    }
    break;
  default:
    err = errNotInThisVersion;
    break;
  case 0xc:
  case 0xe:
    gHitPart = 0;
    if (gPictWindow == (WindowPtr)0x0) {
      gPictWindow = _GetNewWindow(0x148,&gPictWindowRec,(WindowPtr)0xffffffff);
      gPictWindowRec.windowKind = kMacAPLPicture;
      _MoveWindow(gPictWindow,gTasks[gCurTask].quadPICT.left,gTasks[gCurTask].quadPICT.top,0);
    }
    else if (gPictBitmap == value) {
      _SetPort(&gPictWindow->port);
      _InvalRect(&gPictWindowRec.port.portRect);
      break;
    }
    _SetPort(&gPictWindow->port);
    value_00 = gPictBitmap;
    if (gPictBitmap != (APLValueHandle)0x0) {
      elem = gPictBitmap;
      gPictBitmap = (APLValueHandle)0x0;
      DisposeIfTemp(value_00);
    }
    gPictBitmap = value;
    if (uVar7 == 0xc) {
      _SetWindowPic(gPictWindow,(PicHandle)(*value)[1].name);
    }
    else {
      _SetWindowPic(gPictWindow,(PicHandle)0x0);
    }
    vrNumbering_or_width = (int)gTasks[gCurTask].quadPICT.width;
    if (vrNumbering_or_width == 0) {
      pAVar1 = *value;
      vrNumbering_or_width._0_1_ = pAVar1[1].flags;
      vrNumbering_or_width._1_1_ = pAVar1[1].flags2;
      vrNumbering_or_width._2_2_ = pAVar1[1].reserved;
    }
    if (vrNumbering_or_width < 0x10) {
      vrNumbering_or_width = 0x10;
    }
    scratch = (int)gTasks[gCurTask].quadPICT.height;
    if (scratch == 0) {
      scratch = (*value)[1].size;
    }
    if (scratch < 0x10) {
      scratch = 0x10;
    }
    _SizeWindow(gPictWindow,vrNumbering_or_width._2_2_,scratch._2_2_,0);
    if ((*value)->name != (Handle)0x0) {
      uVar7 = _GetHandleSize((*value)->name);
      numStr[0] = (uchar)uVar7;
      _BlockMove(*(*value)->name,numStr + 1,uVar7 & 0xff);
      _SetWTitle(gPictWindow,numStr);
    }
    _ShowWindow(gPictWindow);
    _InvalRect(&gPictWindowRec.port.portRect);
    break;
  case 0xd:
    if (count != 0) {
      scratch = 0;
      row = 0;
      while( true ) {
        col_or_len = cols;
        while (col_or_len = col_or_len - 1, col_or_len != 0xffffffff) {
          iVar5 = GetBit(bits,scratch);
          if (iVar5 == 0) {
            pTVar9 = strBoolZero;
          }
          else {
            pTVar9 = strBoolOne;
          }
          PutChars(pTVar9,2);
          err = DoOneEvent();
          if (gErrorJustReported != 0) {
            err = errAttention;
            goto LAB_002d128c;
          }
          scratch = scratch + 1;
          if (err != errNone) goto LAB_002d128c;
        }
        count = count - cols;
        if ((int)count < 1) break;
        err = PutChar(tokCR);
        row = row + 1;
        if ((uint)rowsPerPlane <= (uint)row) {
          row = 0;
          err = PutChar(tokCR);
        }
      }
    }
  }
LAB_002d128c:
  _HUnlock((Handle)value);
  return err;
}


// ==== DisplayValueLine @ 002d129e  size 50  callers: AssignName,CmdPrintObjects,DisplayValueLine,InterpStep,QuadQuad_Set,ReportAPLError

/* DisplayValue + newline [high; D_system] */

APLError __consulair DisplayValueLine(void)

{
  APLError AVar1;
  undefined *frameMarker;
  
  AVar1 = DisplayValue();
  if (AVar1 == errNone) {
    if (gHitPart != 0) {
      PutChar(tokCR);
    }
    AVar1 = errNone;
  }
  return AVar1;
}


// ==== PrintFunctionLine @ 002d12d0  size 654  callers: DisplayValue,PrintFunctionLine,ReportAPLError

/* Untokenize: skip &name& delimiters, @ pads and $83/$84; a blank only where a delimiter is
   directly followed by & or %; a blank before a comment; %hhhh% constants printed by DisplayValue
   into a capture handle (outputMode 6), quoted when tChar. Returns the output column of byte
   position caretPos (counting while caretPos > 0). */

int __consulair PrintFunctionLine(TokenByte *tokens,int len,int caretPos)

{
  Handle ppcVar1;
  TokenByte *pTVar2;
  Handle h;
  bool bVar3;
  Handle capture;
  APLValueHandle constant;
  int capturedLen;
  int savedOutputMode;
  int column;
  APLError dispErr;
  TokenByte *end;
  TokenByte *p;
  int lenArg;
  int caretLeft;
  undefined *savedA5;
  undefined *frameMarker;
  TokenCode ch;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  p = tokens;
  lenArg = len;
  caretLeft = caretPos;
  h = _NewHandle(0);
  column = 0;
  end = p + lenArg;
LAB_002d12f6:
  do {
    if (end <= p) {
      _DisposeHandle(h);
      return column;
    }
    pTVar2 = p + 1;
    ch = (TokenCode)*p;
    p = pTVar2;
    if (ch == tokName || ch == tokConst) {
      bVar3 = *pTVar2 == tokName;
      if (!bVar3) {
        bVar3 = *pTVar2 == tokConst;
      }
      if ((bVar3) && (PutChar(tokSpace), 0 < caretLeft)) {
        column = column + 1;
      }
    }
  } while (((ch == tokPad || ch == tokName) || ch == tokAltLParen) || ch == tokAltRParen);
  if (ch == tokComment) goto code_r0x002d1384;
  goto LAB_002d13aa;
code_r0x002d1384:
  if (p < end) {
    PutChar(tokSpace);
    if (0 < caretLeft) {
      column = column + 1;
    }
LAB_002d13aa:
    if (ch == tokConst) {
      constant = *(APLValueHandle *)p;
      bVar3 = (*constant)->type == tChar;
      if ((bVar3) && (PutChar(tokQuote), 0 < caretLeft)) {
        column = column + 1;
      }
      savedOutputMode = gTasks[gCurTask].outputMode;
      ppcVar1 = gTasks[gCurTask].captureHandle;
      gTasks[gCurTask].outputMode = 6;
      gTasks[gCurTask].captureHandle = h;
      PushValue(constant);
      dispErr = DisplayValue();
      PopValue(&constant);
      gTasks[gCurTask].outputMode = savedOutputMode;
      gTasks[gCurTask].captureHandle = ppcVar1;
      if (dispErr != errNone) {
        _DisposeHandle(h);
        return column;
      }
      capturedLen = _GetHandleSize(h);
      _HLock(h);
      PutChars((TokenByte *)*h,capturedLen);
      _HUnlock(h);
      _SetHandleSize(h,0);
      if (0 < caretLeft) {
        column = capturedLen + column;
      }
      if ((bVar3) && (PutChar(tokQuote), 0 < caretLeft)) {
        column = column + 1;
      }
      p = p + 5;
      if (0 < caretLeft) {
        caretLeft = caretLeft + -6;
      }
    }
    else {
      PutChar(ch);
      if (0 < caretLeft) {
        caretLeft = caretLeft + -1;
        column = column + 1;
      }
    }
  }
  goto LAB_002d12f6;
}


// ==== DumpSymbolTable @ 002d155e  size 214  callers: DisplayValue

/* "[Symbol table]" … "[End of table]" [high; D_system] */

APLError __consulair DumpSymbolTable(SymbolTableHandle table)

{
  APLValue *pAVar1;
  Size len;
  APLError AVar2;
  APLValue *v;
  SymEntry *entry;
  APLError err;
  int count;
  SymbolTable *tbl;
  SymbolTableHandle tableArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  PutChars((TokenByte *)"[Symbol table]\r",0xf);
  _HLock((Handle)table);
  count = (*table)->count;
  entry = (*table)->entries;
  do {
    count = count + -1;
    if (count == -1) {
      PutChars((TokenByte *)"[End of table]",0xe);
      _HUnlock((Handle)table);
      return errNone;
    }
    _HLock((Handle)entry->value);
    pAVar1 = *entry->value;
    _HLock(pAVar1->name);
    len = _GetHandleSize(pAVar1->name);
    PutChars((TokenByte *)*pAVar1->name,len);
    PutChar(tokCR);
    _HUnlock(pAVar1->name);
    _HUnlock((Handle)entry->value);
    entry = entry + 1;
    AVar2 = DoOneEvent();
  } while (AVar2 == errNone);
  _HUnlock((Handle)table);
  return AVar2;
}


