// ==== START @ 00010000  size 48  callers: START

/* Consulair Mac C library module QSTARTLIB_GLOBALS
   (Standard Library.Rel, 48 bytes) */

void __consulair START(void)

{
  int iVar1;
  undefined *frameMarker;
  
  __GetGlobals();
  gQD = &qd;
  _InitGraf(&qd.thePort);
  _InitFonts();
  _InitWindows();
  iVar1 = CatchSignal();
  if (iVar1 == 0) {
    main();
  }
                    /* WARNING: Subroutine does not return */
  _ExitToShell();
}


// ==== __GetGlobals @ 00010034  size 218  callers: START

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Consulair start-up: build the A5 world from CODE 255 (the global-initialisation resource; none ->
   return).
    Header words: flags (low 7 bits), size above A5, size below A5. Flags & $E: the globals get
   their own NewPtr block
    (A5 then points into it) instead of the Segment Loader's A5 world. The globals are zeroed, then
   8-byte records
    are applied: kind (bits 2..7 of byte 0: 0 absolute value, 1 an A5-relative address, else an
   address in CODE 1),
    width (bits 0..1: byte, word, long), A5 offset (word), value (long). Releases CODE 255; returns
   A5 in A1..A4. */

void __consulair __GetGlobals(void)

{
  ushort *puVar1;
  uint uVar2;
  ushort uVar3;
  byte bVar4;
  Size SVar5;
  ushort uVar6;
  short sVar7;
  byte bVar8;
  int size;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  Ptr pcVar12;
  Ptr pcVar13;
  bool bVar14;
  Handle ppcVar15;
  Handle local_4;
  
  local_4 = _GetResource(0x434f4445,0xff);
  if (local_4 == (Handle)0x0) {
    return;
  }
  ppcVar15 = _GetResource(0x434f4445,1);
  _SEGSTART = ((uint)*ppcVar15 & 0xffffff) + 4;
  SVar5 = _GetHandleSize(local_4);
  iVar9 = SVar5 + -6;
  _HLock(local_4);
  puVar1 = (ushort *)*local_4;
  uVar3 = puVar1[1];
  uVar6 = puVar1[2];
  size = (int)(short)uVar6;
  pcVar13 = (Ptr)((0x800000 - (short)uVar3) - size);
  pcVar12 = &A5;
  if ((*puVar1 & 0xe) != 0) {
    bVar14 = size == 0;
    pcVar13 = _NewPtr(size);
    if (!bVar14) goto WRAPUP;
    pcVar12 = pcVar13 + size + (short)uVar3;
  }
  uVar6 = uVar6 >> 1;
  while (uVar6 = uVar6 - 1, -1 < (int)((uint)uVar6 << 0x10)) {
    pcVar13[0] = '\0';
    pcVar13[1] = '\0';
    pcVar13 = pcVar13 + 2;
  }
  puVar10 = (uint *)(*local_4 + 6);
  while (iVar9 = iVar9 + -8, -1 < iVar9) {
    puVar11 = puVar10 + 1;
    uVar2 = *puVar10;
    puVar10 = puVar10 + 2;
    pcVar13 = (Ptr)*puVar11;
    sVar7 = (short)uVar2;
    bVar4 = (byte)(uVar2 >> 0x18);
    bVar8 = bVar4 >> 2;
    if (bVar8 != 0) {
      if (bVar8 == 1) {
        pcVar13 = pcVar12 + (short)pcVar13;
      }
      else {
        pcVar13 = pcVar13 + _SEGSTART;
      }
    }
    if ((uVar2 & 0x3000000) == 0) {
      pcVar12[sVar7] = (char)pcVar13;
    }
    else if ((bVar4 & 3) == 1) {
      *(short *)(pcVar12 + sVar7) = (short)pcVar13;
    }
    else {
      *(Ptr *)(pcVar12 + sVar7) = pcVar13;
    }
  }
WRAPUP:
  _HUnlock(local_4);
  _ReleaseResource(local_4);
  return;
}


// ==== CatchSignal @ 0001010e  size 16  callers: START

/* setjmp: saves SP at -8(a6) and the return address at -4(a6) of the caller; returns 0, or later
   the Signal code */

int __consulair_sig CatchSignal(void)

{
  int iVar1;
  int unaff_A6;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack00000004;
  
  *(undefined1 **)(unaff_A6 + -8) = &uStack00000004;
  *(code **)(unaff_A6 + -4) = UNRECOVERED_JUMPTABLE;
                    /* WARNING: Could not recover jumptable at 0x0001011c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = (*UNRECOVERED_JUMPTABLE)(0);
  return iVar1;
}


// ==== Signal @ 0001011e  size 2  callers: EditCopy,Signal

/* longjmp: unwinds to the nearest frame whose -4(a6) is not its own A6 and returns code from
   CatchSignal there */

void __consulair_sig Signal(int code)

{
  code *unaff_A6;
  
  do {
    unaff_A6 = *(code **)unaff_A6;
  } while (*(code **)(unaff_A6 + -4) == unaff_A6);
                    /* WARNING: Could not recover jumptable at 0x0001012e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(unaff_A6 + -4))();
  return;
}


// ==== localSignal @ 00010120  size 16  callers: 

/* Part of Signal (longjmp): a normal frame holds its own A6 at -4(A6) (every prologue does move.l
   A6,-4(A6)),
    so keep unwinding; a CatchSignal frame holds the resume address there: restore SP from -8(A6)
   and jump to it
    with the code in A0/D0. */

void __consulair localSignal(void)

{
  code *unaff_A6;
  
  for (; *(code **)(unaff_A6 + -4) == unaff_A6; unaff_A6 = *(code **)unaff_A6) {
  }
                    /* WARNING: Could not recover jumptable at 0x0001012e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(unaff_A6 + -4))();
  return;
}


// ==== LMULS @ 00010130  size 36  callers: ActivateWindow,AssignIndexed,BitmapFlipVertical,ByteBoolToFloatInPlace,CatenateBitMatrices,CloseEditWindow,CloseWorkspace,CmdPrintText,CopyScalarConvert,DeactivateWindow,DoKeyDown,DoOneEvent,DoUpdate,DyBinomialInt,DyEqual,DyLogarithm,DyMaximum,DyMinimum,DyNotEqual,DyPower,DyResidue,EditClear,EditCopy,EditCut,EditPaste,ElementPtr,HideSIWindow,InitApplication,IntFactorial,IntToFloatInPlace,LMULS,MonFactorial,OpInnerProduct,OpOuterProduct,PackedBoolToFloatInPlace,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicTake,PrimGradeDown,PrimGradeUp,PrimIndex,PrimMonadicTranspose,PrimReshape,PrimReverse,PrimReverseFirst,QuadCLIPBOARD_Get,ReferenceFindKey,ScalarAnd,ScalarKernelAdd,ScalarKernelCircle,ScalarKernelDivide,ScalarKernelGreater,ScalarKernelGreaterEq,ScalarKernelLess,ScalarKernelMultiply,ScalarKernelSubtract,ScalarLessEq,ScalarNand,ScalarNor,ScalarOr,SetValueCount,SysDL,TEShowCaret,TextToCharMatrix,ValueCount

/* D1 = D0 * D1 (signed) */

int __consulair_rt LMULS(int a,int b)

{
  uint uVar1;
  
  if (a < 0) {
    if (-1 < b) {
      a = -a;
      goto LAB_0001014a;
    }
    a = -a;
    b = -b;
  }
  else if (b < 0) {
    b = -b;
LAB_0001014a:
    uVar1 = LMULU(a,b);
    return -uVar1;
  }
  return (uint)(ushort)((short)((uint)b >> 0x10) * (short)a + (short)((uint)a >> 0x10) * (short)b) *
         0x10000 + (b & 0xffffU) * (a & 0xffffU);
}


// ==== LMULU @ 00010154  size 26  callers: AssignIndexed,CatenateAlongAxis,GetBit,LMULS,LMULU,NewValue,PrimCompress,PrimDyadicDrop,PrimDyadicRotate,PrimDyadicTake,PrimExpand,PrimIndex,PrimReshape,PrimReverse,PrimReverseFirst,PushExec,SetBit

/* D1 = D0 * D1 (unsigned) */

uint __consulair_rt LMULU(uint a,uint b)

{
  return (uint)(ushort)((short)(b >> 0x10) * (short)a + (short)(a >> 0x10) * (short)b) * 0x10000 +
         (b & 0xffff) * (a & 0xffff);
}


// ==== LDIVS @ 0001016e  size 38  callers: AppendData,DisplayValue,DyBinomialInt,DyResidue,LDIVS,MonRoll,OpReduce,OpScan,PrimDyadicDeal_Dead,PrimDyadicDrop,PrimDyadicRotate,PrinterToPoints,ScalarKernelDivide,SetValueCount,ValueCount

/* dividend / divisor: .quot (D1) and .rem (D0); the LMOD entry point is the same code */

DivResult __consulair_rt LDIVS(int divisor,int dividend)

{
  int iVar1;
  ushort uVar2;
  bool bVar3;
  UDivResult UVar4;
  DivResult DVar5;
  DivResult DVar6;
  DivResult DVar7;
  DivResult DVar8;
  
  if (divisor < 0) {
    if (-1 < dividend) {
      divisor = -divisor;
      goto LAB_00010188;
    }
    divisor = -divisor;
    dividend = -dividend;
  }
  else if (dividend < 0) {
    dividend = -dividend;
LAB_00010188:
    UVar4 = LDIVU(divisor,dividend);
    DVar5.quot = -UVar4.quot;
    DVar5.rem = -UVar4.rem;
    return DVar5;
  }
  if (divisor == 0) {
    DVar7.quot = 0x7fffffff;
    DVar7.rem = 0;
    return DVar7;
  }
  uVar2 = 0;
  for (; (uint)divisor <= (uint)dividend; divisor = divisor << 1) {
    uVar2 = uVar2 + 1;
    if (divisor < 0) goto LAB_000101b0;
  }
  if (uVar2 == 0) {
    DVar8.quot = 0;
    DVar8.rem = dividend;
    return DVar8;
  }
  divisor = (uint)divisor >> 1;
LAB_000101b0:
  iVar1 = 0;
  while( true ) {
    iVar1 = iVar1 << 1;
    if ((uint)divisor <= (uint)dividend) {
      dividend = dividend - divisor;
      iVar1 = CONCAT22((short)((uint)iVar1 >> 0x10),(short)iVar1 + 1);
    }
    bVar3 = SBORROW2(uVar2,1);
    uVar2 = uVar2 - 1;
    if (uVar2 == 0 || bVar3 != (int)((uint)uVar2 << 0x10) < 0) break;
    divisor = (uint)divisor >> 1;
  }
  DVar6.quot = iVar1;
  DVar6.rem = dividend;
  return DVar6;
}


// ==== LDIVU @ 00010194  size 74  callers: GetBit,LDIVS,LDIVU,NewValue,PrintPicture,SetBit,UIntToRadixStr

/* dividend / divisor: .quot (D1) and .rem (D0); the LMOD entry point is the same code */

UDivResult __consulair_rt LDIVU(uint divisor,uint dividend)

{
  uint uVar1;
  ushort uVar2;
  bool bVar3;
  UDivResult UVar4;
  UDivResult UVar5;
  UDivResult UVar6;
  
  if (divisor == 0) {
    UVar5.quot = 0x7fffffff;
    UVar5.rem = 0;
    return UVar5;
  }
  uVar2 = 0;
  for (; divisor <= dividend; divisor = divisor << 1) {
    uVar2 = uVar2 + 1;
    if ((int)divisor < 0) goto LAB_000101b0;
  }
  if (uVar2 == 0) {
    UVar6.quot = 0;
    UVar6.rem = dividend;
    return UVar6;
  }
  divisor = divisor >> 1;
LAB_000101b0:
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 << 1;
    if (divisor <= dividend) {
      dividend = dividend - divisor;
      uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)uVar1 + 1);
    }
    bVar3 = SBORROW2(uVar2,1);
    uVar2 = uVar2 - 1;
    if (uVar2 == 0 || bVar3 != (int)((uint)uVar2 << 0x10) < 0) break;
    divisor = divisor >> 1;
  }
  UVar4.quot = uVar1;
  UVar4.rem = dividend;
  return UVar4;
}


// ==== _GETBITS @ 000101de  size 50  callers: 

/* C bit-field read: desc = bit offset << 8 | width */

uint __consulair_fp _GETBITS(void *base,ushort desc)

{
  ushort uVar1;
  byte bVar2;
  uint uVar3;
  byte bVar4;
  byte *pbVar5;
  
  pbVar5 = (byte *)((int)(short)(desc >> 0xb) + (int)base);
  uVar1 = desc >> 8 & 7;
  uVar3 = (uint)(MASKTB[(short)uVar1] & *pbVar5);
  bVar4 = (char)uVar1 + (char)desc;
  while( true ) {
    pbVar5 = pbVar5 + 1;
    bVar2 = bVar4 - 8;
    if (bVar2 == 0 || (char)bVar4 < '\b') break;
    uVar3 = CONCAT31((int3)uVar3,*pbVar5);
    bVar4 = bVar2;
  }
  return uVar3 >> (-(ushort)bVar2 & 0x3f);
}


// ==== _SETBITS @ 00010218  size 96  callers: CmdPageFormat,DefineName,ObjCopyIntoVar,_SETBITS

/* C bit-field write: desc = bit offset (from the MSB of *base) << 8 | width; only D7 changes */

void __consulair_setbits _SETBITS(void *base,ushort desc,uchar value)

{
  undefined3 unaff_00000000;
  uint uVar1;
  uint uVar2;
  short sVar3;
  ushort uVar4;
  byte *pbVar5;
  
  uVar1 = CONCAT31(unaff_00000000,value);
  uVar4 = (ushort)(char)desc;
  sVar3 = uVar4 + (desc >> 8);
  uVar2 = (uint)MASKTB1[(short)(uVar4 & 7)];
  while ((ushort)(uVar4 - 8) != 0 && 7 < (short)uVar4) {
    uVar2 = CONCAT31((int3)uVar2,0xff);
    uVar4 = uVar4 - 8;
  }
  uVar4 = -(sVar3 + -8) & 7;
  if (uVar4 != 0) {
    uVar1 = uVar1 << uVar4;
    uVar2 = uVar2 << uVar4;
  }
  uVar1 = uVar2 & uVar1;
  uVar2 = ~uVar2;
  if (0 < sVar3) {
    pbVar5 = (byte *)((int)(short)((ushort)(sVar3 - 1U) >> 3) + (int)base);
    while( true ) {
      *pbVar5 = (byte)uVar1 | (byte)uVar2 & *pbVar5;
      if ((short)(sVar3 + -8) == 0 || sVar3 < 8) break;
      pbVar5 = pbVar5 + -1;
      uVar1 = uVar1 >> 8;
      uVar2 = uVar2 >> 8;
      sVar3 = sVar3 + -8;
    }
  }
  return;
}


// ==== CtoPStr @ 00010280  size 28  callers: CtoPStr,ParseNumericLiteral

/* C string -> Pascal string, in place */

void __consulair_str CtoPStr(char *s)

{
  uint uVar1;
  ushort uVar2;
  char *pcVar3;
  char *pcVar4;
  bool bVar5;
  
  pcVar3 = s;
  do {
    pcVar4 = pcVar3;
    pcVar3 = pcVar4 + 1;
  } while (*pcVar4 != '\0');
  uVar1 = (int)s - (int)pcVar4;
  if ((int)s < (int)pcVar4) {
    uVar2 = -(short)uVar1;
    uVar1 = (uint)uVar2;
    do {
      pcVar4 = pcVar4 + -1;
      pcVar3 = pcVar3 + -1;
      *pcVar3 = *pcVar4;
      bVar5 = SBORROW2(uVar2,1);
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0 && bVar5 == (int)((uint)uVar2 << 0x10) < 0);
  }
  *pcVar4 = (char)uVar1;
  return;
}


// ==== PtoCStr @ 0001029c  size 24  callers: CmdEditObject,PtoCStr,ReportAPLError

/* Pascal string -> C string, in place; returns s in A0 */

char * __consulair_str PtoCStr(StringPtr s)

{
  short sVar1;
  Byte *pBVar2;
  StringPtr pBVar4;
  StringPtr pBVar3;
  
  if (*s != 0) {
    sVar1 = *s - 1;
    pBVar4 = s;
    pBVar2 = s;
    do {
      pBVar2 = pBVar2 + 1;
      pBVar3 = pBVar4 + 1;
      *pBVar4 = *pBVar2;
      sVar1 = sVar1 + -1;
      pBVar4 = pBVar3;
    } while (sVar1 != -1);
    *pBVar3 = 0;
  }
  return (char *)s;
}


// ==== pbCall @ 000102b4  size 30  callers: ATP_CloseSocket,ATP_OpenSocket,LoadWorkspaceFile,NBP_RegisterName,NBP_RemoveName,NetOpen,OpenReferenceWindow,QuadPORTS_Get,WS_ReadRecord,pbCall

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* File Manager call through a self-modified trap word (async sets bit 10) */

OSErr __consulair_pb pbCall(ParmBlkPtr pb,Boolean async,ushort trapWord,short selector)

{
  uint uVar1;
  OSErr OVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  ParmBlkPtr pPStack_1a;
  undefined1 auStack_16 [10];
  int iStack_c;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  if (async != 0) {
    trapWord = trapWord | 0x400;
  }
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7f;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = auStack_16;
  uStack_20 = 0x300e;
  uRam000102ce = trapWord;
  pPStack_1a = pb;
  _Pack4(CONCAT31((int3)(CONCAT22((short)((uint)pb >> 0x10),selector) >> 8),(char)selector) | 0x75);
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&iStack_c);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((iStack_c <= (int)uVar1 && ((int)~uVar1 <= iStack_c)))) {
    return (OSErr)iStack_c;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  iStack_c = 0x1033e;
  OVar2 = _Pack4(uVar3);
  return OVar2;
}


// ==== _CP2C @ 000102d2  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _CP2C(longlong *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7f;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x300e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _CP2I @ 000102d8  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _CP2I(longlong *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7fff;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x300e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== X2CM @ 000102de  size 8  callers: 

/* SANE: extended -> char: X2L_COMMON with limit $7F (out of range gives $80). */

void __consulair X2CM(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 unaff_A6;
  undefined1 auStack_20 [2];
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7f;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  _Pack4();
  _Pack4(0x16,auStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return;
  }
  uVar2 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  _Pack4(uVar2);
  return;
}


// ==== X2IM @ 000102e6  size 8  callers: 

/* SANE: extended -> short: X2L_COMMON with limit $7FFF (out of range gives $8000). */

void __consulair X2IM(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 unaff_A6;
  undefined1 auStack_20 [2];
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7fff;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  _Pack4();
  _Pack4(0x16,auStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return;
  }
  uVar2 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  _Pack4(uVar2);
  return;
}


// ==== _CP2L @ 000102ee  size 4  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _CP2L(longlong *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x300e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== X2LM @ 000102f2  size 80  callers: 

/* SANE: extended -> long (X2L_COMMON, limit 0 = none): convert the source with opword D7, FOTTI
   (truncate),
    FX2L. With a limit, a result outside -limit-1..limit becomes limit+1 ($80/$8000) and 'invalid'
   is signalled
    through Pack4 opword 1 (SetEnvironment, not SetException: it also resets rounding and halts). */

void __consulair X2LM(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 unaff_A6;
  undefined1 local_20 [2];
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  _Pack4();
  _Pack4(0x16,local_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return;
  }
  uVar2 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  _Pack4(uVar2);
  return;
}


// ==== _F2C @ 00010342  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _F2C(float4 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7f;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x100e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _F2I @ 00010348  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _F2I(float4 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7fff;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x100e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _F2L @ 0001034e  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _F2L(float4 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x100e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _D2C @ 00010354  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _D2C(float8 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7f;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x80e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _D2I @ 0001035a  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _D2I(float8 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7fff;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x80e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _D2L @ 00010360  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _D2L(float8 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0x80e;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _X2C @ 00010366  size 8  callers: ObjToByteBool,_X2C

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _X2C(extended80 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7f;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0xe;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _X2I @ 0001036e  size 8  callers: 

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _X2I(extended80 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0x7fff;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0xe;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _X2L @ 00010376  size 8  callers: CopyScalarConvert,DyBinomialInt,MonCeiling,MonFloor,MonRoll,ObjToInteger,PrimDyadicDeal_Dead,QuadRL_Get,ScalarKernelCircle,_X2L

/* SANE: *x -> integer (truncated, clamped) */

int __consulair_fp _X2L(extended80 *x)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_A6;
  undefined2 uStack_20;
  undefined1 *puStack_1e;
  extended80 xCopy;
  int result;
  undefined2 uStack_8;
  undefined4 uStack_6;
  short sStack_2;
  
  uStack_6._2_2_ = 0;
  sStack_2 = 0;
  uStack_8 = (undefined2)((uint)unaff_A6 >> 0x10);
  uStack_6._0_2_ = (undefined2)unaff_A6;
  puStack_1e = (undefined1 *)&xCopy;
  uStack_20 = 0xe;
  _Pack4();
  _Pack4(0x16,&uStack_20);
  _Pack4(0x2810,&result);
  uVar1 = CONCAT22(uStack_6._2_2_,sStack_2);
  if ((uVar1 == 0) || ((result <= (int)uVar1 && ((int)~uVar1 <= result)))) {
    return result;
  }
  uVar3 = CONCAT22(uStack_6._2_2_,sStack_2 + 1);
  uStack_6 = &sStack_2;
  sStack_2 = 0x100;
  uStack_8 = 1;
  result = 0x1033e;
  iVar2 = _Pack4(uVar3);
  return iVar2;
}


// ==== _CP2U @ 00010382  size 18  callers: 

/* SANE: *x -> integer (truncated, clamped) */

uint __consulair_fp _CP2U(longlong *x)

{
  short sStack_2c;
  undefined1 *puStack_2a;
  long *plStack_26;
  undefined2 uStack_22;
  code *pcStack_20;
  undefined2 local_1c;
  undefined1 *puStack_1a;
  extended80 xCopy;
  uint result;
  
  puStack_1a = (undefined1 *)&xCopy;
  local_1c = 0x300e;
  pcStack_20 = X2U_X;
  _Pack4();
  pcStack_20 = (code *)&local_1c;
  uStack_22 = 0x16;
  plStack_26 = (long *)0x1039c;
  _Pack4();
  puStack_2a = (undefined1 *)&uStack_22;
  plStack_26 = &FLOAT232;
  sStack_2c = 0x100c;
  _Pack4();
  if (sStack_2c == 0x401e) {
    sStack_2c = -0x3fe2;
  }
  _Pack4(0x2810,&result,&sStack_2c);
  return result;
}


// ==== X2U_X @ 00010394  size 52  callers: 

/* SANE: extended -> unsigned long: FOTTI, then FOREM by FLOAT232 (2^32), which leaves -2^31..2^31;
   +2^31
    (exponent $401E) gets its sign bit set so that FX2L gives $80000000. Then FX2L: the bits are the
   value mod 2^32. */

undefined4 __consulair X2U_X(void)

{
  int unaff_A6;
  short sStack_10;
  undefined1 *puStack_e;
  long *plStack_a;
  undefined2 local_6;
  
  local_6 = 0x16;
  plStack_a = (long *)0x1039c;
  _Pack4();
  puStack_e = (undefined1 *)&local_6;
  plStack_a = &FLOAT232;
  sStack_10 = 0x100c;
  _Pack4();
  if (sStack_10 == 0x401e) {
    sStack_10 = -0x3fe2;
  }
  _Pack4(0x2810,unaff_A6 + -4,&sStack_10);
  return *(undefined4 *)(unaff_A6 + -4);
}


// ==== _F2U @ 000103c8  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

uint __consulair_fp _F2U(float4 *x)

{
  short sStack_2c;
  undefined1 *puStack_2a;
  long *plStack_26;
  undefined2 uStack_22;
  code *pcStack_20;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  extended80 xCopy;
  uint result;
  
  puStack_1a = (undefined1 *)&xCopy;
  uStack_1c = 0x100e;
  pcStack_20 = X2U_X;
  _Pack4();
  pcStack_20 = (code *)&uStack_1c;
  uStack_22 = 0x16;
  plStack_26 = (long *)0x1039c;
  _Pack4();
  puStack_2a = (undefined1 *)&uStack_22;
  plStack_26 = &FLOAT232;
  sStack_2c = 0x100c;
  _Pack4();
  if (sStack_2c == 0x401e) {
    sStack_2c = -0x3fe2;
  }
  _Pack4(0x2810,&result,&sStack_2c);
  return result;
}


// ==== _D2U @ 000103ce  size 6  callers: 

/* SANE: *x -> integer (truncated, clamped) */

uint __consulair_fp _D2U(float8 *x)

{
  short sStack_2c;
  undefined1 *puStack_2a;
  long *plStack_26;
  undefined2 uStack_22;
  code *pcStack_20;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  extended80 xCopy;
  uint result;
  
  puStack_1a = (undefined1 *)&xCopy;
  uStack_1c = 0x80e;
  pcStack_20 = X2U_X;
  _Pack4();
  pcStack_20 = (code *)&uStack_1c;
  uStack_22 = 0x16;
  plStack_26 = (long *)0x1039c;
  _Pack4();
  puStack_2a = (undefined1 *)&uStack_22;
  plStack_26 = &FLOAT232;
  sStack_2c = 0x100c;
  _Pack4();
  if (sStack_2c == 0x401e) {
    sStack_2c = -0x3fe2;
  }
  _Pack4(0x2810,&result,&sStack_2c);
  return result;
}


// ==== _X2U @ 000103d4  size 16  callers: SysDL,_X2U

/* SANE: *x -> integer (truncated, clamped) */

uint __consulair_fp _X2U(extended80 *x)

{
  short sStack_22;
  undefined1 *puStack_20;
  long *plStack_1c;
  undefined2 uStack_18;
  undefined1 *puStack_16;
  extended80 xCopy;
  uint result;
  
  xCopy.mantissa._6_2_ = (undefined2)x->mantissa;
  xCopy.mantissa._2_4_ = *(undefined4 *)((int)&x->mantissa + 2);
  xCopy._0_4_ = *(undefined4 *)x;
  puStack_16 = (undefined1 *)&xCopy;
  uStack_18 = 0x16;
  plStack_1c = (long *)0x1039c;
  _Pack4();
  puStack_20 = (undefined1 *)&uStack_18;
  plStack_1c = &FLOAT232;
  sStack_22 = 0x100c;
  _Pack4();
  if (sStack_22 == 0x401e) {
    sStack_22 = -0x3fe2;
  }
  _Pack4(0x2810,&result,&sStack_22);
  return result;
}


// ==== _CP2B @ 000103ee  size 4  callers: 

/* SANE: compare a comp with 0 (opword $3008, falls into X2B_COMMON); result only in the condition
   codes. */

void __consulair _CP2B(void)

{
  _Pack4(0x3008,FLOAT_ZERO);
  return;
}


// ==== X2B_COMMON @ 000103f2  size 12  callers: 

/* SANE: FOCMP *A0 with 0.0 using opword D7; the result is only in the condition codes (used by
   _F2B/_D2B/_X2B). */

void __consulair X2B_COMMON(void)

{
  _Pack4(FLOAT_ZERO);
  return;
}


// ==== _F2B @ 000103fe  size 6  callers: 

/* SANE: compare a float with 0 (opword $1008); result only in the condition codes. */

void __consulair _F2B(void)

{
  _Pack4(0x1008,FLOAT_ZERO);
  return;
}


// ==== _D2B @ 00010404  size 6  callers: 

/* SANE: compare a double with 0 (opword $0808); result only in the condition codes. */

void __consulair _D2B(void)

{
  _Pack4(0x808,FLOAT_ZERO);
  return;
}


// ==== _X2B @ 0001040a  size 6  callers: DyResidue,MonSignum,_X2B

/* SANE: compares *A0 with 0; the result is only in the condition codes (Z set if zero), so no
   prototype */

void __consulair _X2B(void)

{
  _Pack4(8,FLOAT_ZERO);
  return;
}


// ==== _C2CP @ 00010410  size 2  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _C2CP(char value,longlong *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  valueCopy = (int)(short)value;
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _I2CP @ 00010412  size 2  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _I2CP(short value,longlong *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  valueCopy = (int)value;
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _L2CP @ 00010414  size 38  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _L2CP(int value,longlong *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 local_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  local_1c = 0x280e;
  valueCopy = value;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&local_1c);
  return;
}


// ==== _C2F @ 0001043a  size 2  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _C2F(char value,float4 *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  valueCopy = (int)(short)value;
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _I2F @ 0001043c  size 2  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _I2F(short value,float4 *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  valueCopy = (int)value;
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _L2F @ 0001043e  size 6  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _L2F(int value,float4 *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  valueCopy = value;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _C2D @ 00010444  size 2  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _C2D(char value,float8 *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  valueCopy = (int)(short)value;
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _I2D @ 00010446  size 2  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _I2D(short value,float8 *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  valueCopy = (int)value;
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _L2D @ 00010448  size 6  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _L2D(int value,float8 *dst)

{
  undefined2 extraout_D7w;
  undefined4 uVar1;
  undefined2 uStack_1c;
  undefined1 *puStack_1a;
  int *piStack_16;
  extended80 valueExt;
  int valueCopy;
  
  puStack_1a = (undefined1 *)&valueExt;
  piStack_16 = &valueCopy;
  uStack_1c = 0x280e;
  valueCopy = value;
  uVar1 = _Pack4();
  _Pack4(extraout_D7w,uVar1,&uStack_1c);
  return;
}


// ==== _C2X @ 0001044e  size 2  callers: ByteBoolToFloatInPlace,CopyScalarConvert,MonExponential,MonNaturalLog,MonPiTimes,PrimIndexOf,PrimMembership,_C2X

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _C2X(char value,extended80 *dst)

{
  int iStack_4;
  
  iStack_4 = (int)(short)value;
  _Pack4(0x280e,dst,&iStack_4);
  return;
}


// ==== _I2X @ 00010450  size 2  callers: 

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _I2X(short value,extended80 *dst)

{
  int iStack_4;
  
  iStack_4 = (int)value;
  _Pack4(0x280e,dst,&iStack_4);
  return;
}


// ==== _L2X @ 00010452  size 16  callers: CircleFunctionEval,CopyScalarConvert,DyBinomialInt,DyEqual,DyLogarithm,DyMaximum,DyMinimum,DyNotEqual,DyPower,DyResidue,IntToFloatInPlace,LoadWorkspaceFile,MonCeiling,MonExponential,MonFactorial,MonFloor,MonNaturalLog,MonPiTimes,MonReciprocal,MonSignum,PackedBoolToFloatInPlace,PrimIndexOf,PrimMembership,QuadCT_Set,QuadRL_Set,ScalarKernelAdd,ScalarKernelCircle,ScalarKernelDivide,ScalarKernelGreater,ScalarKernelGreaterEq,ScalarKernelLess,ScalarKernelMultiply,ScalarKernelSubtract,ScalarLessEq,_L2X

/* SANE: *dst = value (A0 preserved) */

void __consulair_fp _L2X(int value,extended80 *dst)

{
  int local_4;
  
  local_4 = value;
  _Pack4(0x280e,dst,&local_4);
  return;
}


// ==== _NEGCP @ 00010462  size 4  callers: 

/* SANE: *dst = -*src */

void __consulair_fp _NEGCP(longlong *src,longlong *dst)

{
  byte *extraout_A1;
  
  _Pack4(0x300e,dst,src);
  *extraout_A1 = *extraout_A1 ^ 0x80;
  return;
}


// ==== _NEG_COMMON @ 00010466  size 14  callers: 

/* SANE: *A1 = -*A0: convert/copy with opword D7, then flip the sign bit of the destination (used by
   _NEGD/_NEGF/_NEGX). */

void __consulair _NEG_COMMON(void)

{
  byte *extraout_A1;
  
  _Pack4();
  *extraout_A1 = *extraout_A1 ^ 0x80;
  return;
}


// ==== _NEGD @ 00010474  size 6  callers: 

/* SANE: *dst = -*src */

void __consulair_fp _NEGD(float8 *src,float8 *dst)

{
  byte *extraout_A1;
  
  _Pack4(0x80e,dst,src);
  *extraout_A1 = *extraout_A1 ^ 0x80;
  return;
}


// ==== _NEGF @ 0001047a  size 6  callers: 

/* SANE: *dst = -*src */

void __consulair_fp _NEGF(float4 *src,float4 *dst)

{
  byte *extraout_A1;
  
  _Pack4(0x100e,dst,src);
  *extraout_A1 = *extraout_A1 ^ 0x80;
  return;
}


// ==== _NEGX @ 00010480  size 6  callers: CircleFunctionEval,CopyScalarConvert,ObjToInteger,PrimMonadicNot,ScalarAnd,ScalarNand,ScalarNor,ScalarOr,_NEGX

/* SANE: *dst = -*src */

void __consulair_fp _NEGX(extended80 *src,extended80 *dst)

{
  byte *extraout_A1;
  
  _Pack4(0xe,dst,src);
  *extraout_A1 = *extraout_A1 ^ 0x80;
  return;
}


// ==== str2dec @ 00010486  size 24  callers: ParseNumericLiteral,str2dec

/* SANE str2dec glue (s, &index, &decimal, &validPrefix in D0..D3): calls str2decScan, then widens
   the decimal
    record's sign byte to the C short. */

void __consulair str2dec(void)

{
  ushort *in_D3;
  
  str2decScan();
  *in_D3 = (ushort)*(byte *)in_D3;
  return;
}


// ==== str2decScan @ 000104a0  size 494  callers: str2dec

/* SANE-style str2dec scanner (Consulair library, hand-written assembly; stack arguments) */

void __consulair str2decScan(void)

{
  byte *pbVar1;
  undefined3 extraout_var;
  byte bVar4;
  byte bVar5;
  char cVar6;
  ushort uVar3;
  ushort uVar2;
  undefined4 extraout_D1;
  undefined4 extraout_D1_00;
  undefined4 uVar7;
  undefined4 extraout_D1_01;
  short extraout_D1w;
  undefined4 extraout_D1_02;
  short extraout_D1w_00;
  undefined4 extraout_D1_03;
  short sVar8;
  short extraout_D1w_01;
  short extraout_D1w_02;
  short extraout_D1w_03;
  short extraout_D1w_04;
  short extraout_D1w_05;
  short extraout_D1w_06;
  short extraout_D1w_07;
  short extraout_D1w_08;
  short extraout_D1w_09;
  undefined4 in_D2;
  int extraout_D2;
  int extraout_D2_00;
  int extraout_D2_01;
  int extraout_D2_02;
  int extraout_D2_03;
  int extraout_D2_04;
  int extraout_D2_05;
  int extraout_D2_06;
  int extraout_D2_07;
  int iVar9;
  int extraout_D2_08;
  int extraout_D2_09;
  int extraout_D2_10;
  int extraout_D2_11;
  int extraout_D2_12;
  int extraout_D2_13;
  int extraout_D2_14;
  undefined4 in_D3;
  short sVar10;
  undefined4 in_D4;
  uint extraout_D4;
  uint extraout_D4_00;
  uint extraout_D4_01;
  uint extraout_D4_02;
  uint extraout_D4_03;
  uint extraout_D4_04;
  uint extraout_D4_05;
  uint extraout_D4_06;
  uint extraout_D4_07;
  uint extraout_D4_08;
  uint extraout_D4_09;
  uint extraout_D4_10;
  uint extraout_D4_11;
  uint extraout_D4_12;
  uint extraout_D4_13;
  uint extraout_D4_14;
  uint extraout_D4_15;
  uint uVar11;
  undefined4 in_D5;
  undefined4 in_D6;
  byte *pbVar12;
  byte *extraout_A0;
  byte *extraout_A0_00;
  byte *extraout_A0_01;
  byte *extraout_A0_02;
  byte *extraout_A0_03;
  byte *extraout_A0_04;
  byte *extraout_A0_05;
  byte *extraout_A0_06;
  byte *extraout_A0_07;
  byte *extraout_A0_08;
  byte *extraout_A0_09;
  byte *extraout_A0_10;
  byte *pbVar13;
  undefined4 *extraout_A2;
  undefined4 *extraout_A2_00;
  undefined4 *extraout_A2_01;
  undefined4 *extraout_A2_02;
  undefined4 *extraout_A2_03;
  undefined4 *extraout_A2_04;
  undefined4 *extraout_A2_05;
  undefined4 *extraout_A2_06;
  undefined4 *extraout_A2_07;
  undefined4 *extraout_A2_08;
  undefined4 *extraout_A2_09;
  undefined4 *extraout_A2_10;
  undefined4 *extraout_A2_11;
  undefined4 *extraout_A2_12;
  ushort *extraout_A2_13;
  undefined4 *puVar14;
  undefined4 *extraout_A2_14;
  undefined4 *extraout_A2_15;
  bool bVar15;
  undefined1 uVar16;
  bool bVar17;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 *in_stack_00000004;
  char *in_stack_00000008;
  short *in_stack_0000000c;
  uint in_stack_00000010;
  
  pbVar1 = (byte *)(in_stack_00000010 & 0xffffff);
  bVar5 = *pbVar1;
  pbVar12 = pbVar1 + *in_stack_0000000c;
  uVar3 = 0;
  in_stack_00000008[0] = '\0';
  in_stack_00000008[1] = '\0';
  in_stack_00000008[2] = '\0';
  in_stack_00000008[3] = '\0';
  in_stack_00000008[4] = '\x05';
  in_stack_00000008[5] = 'N';
  in_stack_00000008[6] = '0';
  in_stack_00000008[7] = '0';
  in_stack_00000008[8] = '1';
  in_stack_00000008[9] = '1';
  do {
    do {
      bVar4 = ScanNextChar();
      uVar2 = (ushort)bVar4;
    } while (bVar4 == 0x20);
  } while ((bVar4 == 0xca) || (bVar4 == 9));
  if (bVar4 == 0x2b) {
LAB_0001051a:
    bVar4 = ScanNextChar();
    uVar2 = (ushort)bVar4;
    uVar7 = extraout_D1_00;
    iVar9 = extraout_D2_00;
    uVar11 = extraout_D4_00;
    pbVar13 = extraout_A0_00;
    puVar14 = extraout_A2_00;
  }
  else {
    uVar7 = extraout_D1;
    iVar9 = extraout_D2;
    uVar11 = extraout_D4;
    pbVar13 = extraout_A0;
    puVar14 = extraout_A2;
    if (bVar4 == 0x2d) {
      *in_stack_00000008 = *in_stack_00000008 + '\x01';
      goto LAB_0001051a;
    }
  }
  while( true ) {
    sVar8 = (short)uVar7;
    bVar4 = (byte)uVar2;
    if (bVar4 < 0x30) break;
    if (0x30 < bVar4) {
      if (bVar4 < 0x3a) {
        bVar15 = false;
        goto LAB_00010556;
      }
      if ((short)uVar11 < 0) goto LAB_000105e2;
      if (bVar4 != 0xb0) {
        bVar15 = false;
        bVar4 = ScanNextUpper();
        uVar2 = (ushort)bVar4;
        if (!bVar15) {
          iVar9 = extraout_D2_08;
          uVar11 = extraout_D4_08;
          puVar14 = extraout_A2_08;
          sVar8 = extraout_D1w_03;
          if (bVar4 != 0x4e) goto LAB_000106fe;
          bVar15 = false;
          bVar4 = ScanNextUpper();
          uVar2 = (ushort)bVar4;
          iVar9 = extraout_D2_09;
          uVar11 = extraout_D4_09;
          puVar14 = extraout_A2_09;
          sVar8 = extraout_D1w_04;
          if (!bVar15) goto LAB_000106fe;
          bVar15 = false;
          bVar4 = ScanNextUpper();
          uVar2 = (ushort)bVar4;
          iVar9 = extraout_D2_10;
          uVar11 = extraout_D4_10;
          puVar14 = extraout_A2_10;
          sVar8 = extraout_D1w_05;
          if (!bVar15) goto LAB_000106fe;
          *extraout_A2_10 = 0x54e3430;
          *(undefined2 *)(extraout_A2_10 + 1) = 0x3030;
          bVar4 = ScanNextChar();
          uVar2 = (ushort)bVar4;
          iVar9 = extraout_D2_11;
          uVar11 = extraout_D4_11;
          pbVar12 = extraout_A0_08;
          puVar14 = extraout_A2_11;
          sVar8 = extraout_D1w_06;
          if (bVar4 != 0x28) goto LAB_000106fe;
          sVar10 = 0;
          bVar15 = false;
          goto LAB_000106d2;
        }
        bVar15 = false;
        bVar4 = ScanNextUpper();
        uVar2 = (ushort)bVar4;
        iVar9 = extraout_D2_13;
        uVar11 = extraout_D4_14;
        puVar14 = extraout_A2_14;
        sVar8 = extraout_D1w_08;
        if (!bVar15) goto LAB_000106fe;
        bVar15 = false;
        bVar4 = ScanNextUpper();
        uVar2 = (ushort)bVar4;
        iVar9 = extraout_D2_14;
        uVar11 = extraout_D4_15;
        pbVar13 = extraout_A0_10;
        puVar14 = extraout_A2_15;
        sVar8 = extraout_D1w_09;
        if (!bVar15) goto LAB_000106fe;
      }
      *(undefined2 *)puVar14 = 0x149;
      goto LAB_00010714;
    }
    pbVar12 = (byte *)0xffffffff;
    bVar4 = ScanNextChar();
    uVar2 = (ushort)bVar4;
    uVar7 = extraout_D1_01;
    iVar9 = extraout_D2_01;
    uVar11 = extraout_D4_01;
    pbVar13 = extraout_A0_01;
    puVar14 = extraout_A2_01;
  }
  bVar15 = true;
  bVar17 = false;
  if (bVar4 == 0x2e) {
    while( true ) {
      bVar5 = ScanNextChar();
      uVar2 = (ushort)bVar5;
      if (!bVar15) break;
      pbVar12 = (byte *)0xffffffff;
      bVar17 = extraout_D1w_00 == 0;
      bVar15 = extraout_D1w_00 == 1;
    }
    iVar9 = extraout_D2_04;
    uVar11 = extraout_D4_04;
    pbVar13 = extraout_A0_04;
    puVar14 = extraout_A2_04;
    sVar8 = extraout_D1w_00;
    if (bVar17) goto LAB_00010632;
    if (bVar5 < 0x3a) goto LAB_000105d2;
    if ((short)extraout_D4_04 < 0) goto LAB_000105e2;
  }
  else if ((short)uVar11 < 0) goto LAB_00010632;
LAB_000106fe:
  pbVar13 = pbVar12;
LAB_00010634:
  if ((char)iVar9 == '\0') {
    if ((short)uVar11 < 0) {
      *(undefined2 *)puVar14 = 0x130;
    }
  }
  else {
    if (iVar9 < 0) {
      uVar3 = -uVar3;
    }
    while (in_stack_00000008[(short)iVar9 + 4] == '0') {
      cVar6 = (char)iVar9 + -1;
      iVar9 = CONCAT31((int3)((uint)iVar9 >> 8),cVar6);
      if (cVar6 != '\x13') {
        uVar3 = uVar3 + 1;
      }
    }
    in_stack_00000008[4] = (char)iVar9;
    *(ushort *)(in_stack_00000008 + 2) = sVar8 + uVar3;
  }
LAB_0001066a:
  *in_stack_0000000c = (short)pbVar13 - (short)in_stack_00000010;
  *in_stack_00000004 = (char)(uVar11 >> 0x10);
                    /* WARNING: Could not recover jumptable at 0x0001068c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2,in_D2,in_D3,in_D4,in_D5,in_D6);
  return;
  while (bVar15 = bVar5 < 0x39, bVar5 < 0x3a) {
LAB_00010556:
    bVar5 = ScanStoreDigit();
    uVar2 = (ushort)bVar5;
    if (bVar15) break;
  }
  uVar16 = bVar5 < 0x2e;
  iVar9 = extraout_D2_02;
  uVar11 = extraout_D4_02;
  pbVar13 = extraout_A0_02;
  puVar14 = extraout_A2_02;
  sVar8 = extraout_D1w;
  if (bVar5 == 0x2e) {
    bVar5 = ScanNextChar();
    sVar8 = (short)extraout_D1_02;
    uVar7 = extraout_D1_02;
    iVar9 = extraout_D2_03;
    uVar11 = extraout_D4_03;
    pbVar13 = extraout_A0_03;
    puVar14 = extraout_A2_03;
    while (uVar2 = (ushort)bVar5, !(bool)uVar16) {
      sVar8 = (short)uVar7;
      if (0x39 < bVar5) goto LAB_000105e2;
LAB_000105d2:
      uVar16 = sVar8 == 0;
      bVar5 = ScanStoreDigit();
      sVar8 = (short)extraout_D1_03;
      uVar7 = extraout_D1_03;
      iVar9 = extraout_D2_05;
      uVar11 = extraout_D4_05;
      pbVar13 = extraout_A0_05;
      puVar14 = extraout_A2_05;
    }
  }
  else {
LAB_000105e2:
    pbVar12 = pbVar13 + -1;
    if (((char)uVar2 == 'E') || ((char)uVar2 == 'e')) {
      bVar5 = ScanNextChar();
      if ((bVar5 != 0x2b) &&
         (iVar9 = extraout_D2_06, uVar11 = extraout_D4_06, pbVar13 = extraout_A0_06,
         puVar14 = extraout_A2_06, sVar8 = extraout_D1w_01, bVar5 != 0x2d)) goto LAB_00010608;
      while( true ) {
        bVar5 = ScanNextChar();
        iVar9 = extraout_D2_07;
        uVar11 = extraout_D4_07;
        pbVar13 = extraout_A0_07;
        puVar14 = extraout_A2_07;
        sVar8 = extraout_D1w_02;
LAB_00010608:
        uVar2 = (ushort)bVar5;
        if ((bVar5 < 0x30) || (0x39 < bVar5)) break;
        pbVar12 = (byte *)0xffffffff;
        uVar3 = (bVar5 & 0xf) + uVar3 * 10;
        if (0x1fff < uVar3) {
          uVar3 = 0x2000;
        }
      }
      if (-1 < (int)pbVar12) goto LAB_000106fe;
    }
  }
LAB_00010632:
  pbVar13 = pbVar13 + -1;
  goto LAB_00010634;
LAB_000106d2:
  bVar4 = ScanNextChar();
  uVar2 = (ushort)bVar4;
  iVar9 = extraout_D2_12;
  uVar11 = extraout_D4_12;
  puVar14 = extraout_A2_12;
  sVar8 = extraout_D1w_07;
  if (bVar15) goto LAB_000106ea;
  if (0x39 < bVar4) goto LAB_000106fe;
  bVar15 = CARRY2(bVar4 & 0xf,sVar10 * 10);
  sVar10 = (bVar4 & 0xf) + sVar10 * 10;
  goto LAB_000106d2;
LAB_000106ea:
  if (bVar4 == 0x29) {
    HexDigitChar();
    cVar6 = HexDigitChar();
    uVar3 = (ushort)CONCAT31(extraout_var,cVar6);
    uVar2 = uVar3 << 8 | uVar3 >> 8;
    *extraout_A2_13 = uVar2;
    uVar11 = extraout_D4_13;
    pbVar13 = extraout_A0_09;
LAB_00010714:
    if ((int)uVar11 < 0) {
      uVar2 = (ushort)*pbVar13;
      if (*pbVar13 != 0) goto LAB_0001066a;
    }
    else if ((int)pbVar13 <= (int)(pbVar1 + (short)(ushort)bVar5)) goto LAB_0001066a;
    uVar11 = uVar11 | 0x10000;
    goto LAB_0001066a;
  }
  goto LAB_000106fe;
}


// ==== ScanStoreDigit @ 00010574  size 24  callers: str2decScan

/* store digit D0 into the decimal record, then ScanNextChar */

char __consulair_scan ScanStoreDigit(void)

{
  code *UNRECOVERED_JUMPTABLE;
  byte in_D0b;
  char cVar1;
  short in_D1w;
  int in_D2;
  int in_D4;
  short unaff_D5w;
  int unaff_D6;
  char *in_A0;
  short sVar2;
  int unaff_A1;
  byte *in_A2;
  int unaff_A3;
  int unaff_A6;
  
  cVar1 = (char)in_D2;
  if (cVar1 < '\x13') {
LAB_0001057e:
    in_A2 = in_A2 + 1;
    *in_A2 = in_D0b;
    in_D2 = CONCAT31((int3)((uint)in_D2 >> 8),cVar1 + '\x01');
  }
  else {
    if (cVar1 < '\x14') {
      in_D1w = CONCAT11((char)((ushort)in_D1w >> 8),(char)in_D1w + '\x01');
      goto LAB_0001057e;
    }
    *in_A2 = in_D0b | *in_A2;
    in_D1w = in_D1w + 1;
  }
  if (in_D4 < 0) {
    cVar1 = *in_A0;
    if (cVar1 == '\0') {
LAB_000105a4:
      if (unaff_D6 < 0) {
        sVar2 = (short)in_A0;
      }
      else {
        sVar2 = (short)unaff_D6;
      }
      if ((char)in_D2 == '\0') {
        if ((short)in_D4 < 0) {
          in_A2[0] = 1;
          in_A2[1] = 0x30;
        }
      }
      else {
        if (in_D2 < 0) {
          unaff_D5w = -unaff_D5w;
        }
        while (*(char *)(unaff_A1 + 4 + (int)(short)in_D2) == '0') {
          cVar1 = (char)in_D2 + -1;
          in_D2 = CONCAT31((int3)((uint)in_D2 >> 8),cVar1);
          if (cVar1 != '\x13') {
            unaff_D5w = unaff_D5w + 1;
          }
        }
        *(char *)(unaff_A1 + 4) = (char)in_D2;
        *(short *)(unaff_A1 + 2) = in_D1w + unaff_D5w;
      }
      **(short **)(unaff_A6 + 0x10) = sVar2 - (short)*(undefined4 *)(unaff_A6 + 0x14);
      UNRECOVERED_JUMPTABLE = *(code **)(unaff_A6 + 4);
      **(byte **)(unaff_A6 + 8) = (byte)((uint)in_D4 >> 0x10) | 1;
                    /* WARNING: Could not recover jumptable at 0x0001068c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      cVar1 = (*UNRECOVERED_JUMPTABLE)
                        (*(undefined4 *)(unaff_A6 + -0x20),*(undefined4 *)(unaff_A6 + -0x1c),
                         *(undefined4 *)(unaff_A6 + -0x18),*(undefined4 *)(unaff_A6 + -0x14),
                         *(undefined4 *)(unaff_A6 + -0x10));
      return cVar1;
    }
  }
  else {
    if (unaff_A3 < (int)in_A0) goto LAB_000105a4;
    cVar1 = *in_A0;
  }
  return cVar1;
}


// ==== ScanNextChar @ 0001058c  size 136  callers: ScanNextUpper,str2decScan

/* D0 = next character (A0 advances, A3 = end); compares it with '0' */

char __consulair_scan ScanNextChar(void)

{
  code *UNRECOVERED_JUMPTABLE;
  char cVar1;
  short in_D1w;
  int in_D2;
  int in_D4;
  short unaff_D5w;
  int unaff_D6;
  char *in_A0;
  short sVar2;
  int unaff_A1;
  undefined2 *in_A2;
  int unaff_A3;
  int unaff_A6;
  
  if (in_D4 < 0) {
    cVar1 = *in_A0;
    if (cVar1 == '\0') {
LAB_000105a4:
      if (unaff_D6 < 0) {
        sVar2 = (short)in_A0;
      }
      else {
        sVar2 = (short)unaff_D6;
      }
      if ((char)in_D2 == '\0') {
        if ((short)in_D4 < 0) {
          *in_A2 = 0x130;
        }
      }
      else {
        if (in_D2 < 0) {
          unaff_D5w = -unaff_D5w;
        }
        while (*(char *)(unaff_A1 + 4 + (int)(short)in_D2) == '0') {
          cVar1 = (char)in_D2 + -1;
          in_D2 = CONCAT31((int3)((uint)in_D2 >> 8),cVar1);
          if (cVar1 != '\x13') {
            unaff_D5w = unaff_D5w + 1;
          }
        }
        *(char *)(unaff_A1 + 4) = (char)in_D2;
        *(short *)(unaff_A1 + 2) = in_D1w + unaff_D5w;
      }
      **(short **)(unaff_A6 + 0x10) = sVar2 - (short)*(undefined4 *)(unaff_A6 + 0x14);
      UNRECOVERED_JUMPTABLE = *(code **)(unaff_A6 + 4);
      **(byte **)(unaff_A6 + 8) = (byte)((uint)in_D4 >> 0x10) | 1;
                    /* WARNING: Could not recover jumptable at 0x0001068c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      cVar1 = (*UNRECOVERED_JUMPTABLE)
                        (*(undefined4 *)(unaff_A6 + -0x20),*(undefined4 *)(unaff_A6 + -0x1c),
                         *(undefined4 *)(unaff_A6 + -0x18),*(undefined4 *)(unaff_A6 + -0x14),
                         *(undefined4 *)(unaff_A6 + -0x10));
      return cVar1;
    }
  }
  else {
    if (unaff_A3 < (int)in_A0) goto LAB_000105a4;
    cVar1 = *in_A0;
  }
  return cVar1;
}


// ==== ScanNextUpper @ 00010730  size 24  callers: str2decScan

/* ScanNextChar, folded to upper case, compared with D3 */

char __consulair_scan ScanNextUpper(void)

{
  byte bVar1;
  
  bVar1 = ScanNextChar();
  if ((0x60 < bVar1) && (bVar1 < 0x7b)) {
    bVar1 = bVar1 - 0x20;
  }
  return bVar1;
}


// ==== HexDigitChar @ 00010748  size 20  callers: str2decScan

/* D0 = hex digit character for the low nibble of D3 */

char __consulair_scan HexDigitChar(void)

{
  byte bVar1;
  byte unaff_D3b;
  
  bVar1 = unaff_D3b & 0xf;
  if (9 < bVar1) {
    bVar1 = bVar1 + 7;
  }
  return bVar1 + 0x30;
}


// ==== SqrtX @ 0001075c  size 32  callers: CircleFunctionEval,SqrtX

/* SANE FOSQRT: *result = f(x) */

void __consulair_sane SqrtX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack4(0x12);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== RintX @ 0001077c  size 6  callers: ObjToByteBool,ObjToInteger,ObjToPackedBool,RintX,SysDL

/* SANE FORTI: *result = f(x) */

void __consulair_sane RintX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack4(0x14);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== TruncX @ 00010784  size 6  callers: MonCeiling,MonFloor,ObjToByteBool,ObjToInteger,ObjToPackedBool,TruncX

/* SANE FOTTI: *result = f(x) */

void __consulair_sane TruncX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack4(0x16);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== LogbX @ 0001078c  size 6  callers: 

/* SANE FOLOGB: *result = f(x) */

void __consulair_sane LogbX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack4(0x1a);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== AbsX @ 00010794  size 6  callers: AbsX,CircleFunctionEval,DyEqual,DyNotEqual,MonMagnitude

/* SANE FOABS: *result = f(x) */

void __consulair_sane AbsX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack4(0xf);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== CopySignX @ 00010808  size 28  callers: CircleFunctionEval,CopySignX

/* SANE FOCPYSGN */

void __consulair_sane CopySignX(extended80 x,extended80 y,extended80 *result)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)_Pack4(0x11,&x,&y);
  if (y._0_4_ != 0) {
    *(undefined4 *)y._0_4_ = *puVar1;
    *(undefined4 *)(y._0_4_ + 4) = puVar1[1];
    *(undefined2 *)(y._0_4_ + 8) = *(undefined2 *)(puVar1 + 2);
  }
  return;
}


// ==== ScalbX @ 00010882  size 24  callers: CircleFunctionEval,ScalbX

/* SANE FOSCALB: *result = x * 2^n */

void __consulair_sane ScalbX(int n,extended80 x,extended80 *result)

{
  undefined4 *puVar1;
  undefined4 *extraout_A1;
  
  puVar1 = (undefined4 *)_Pack4(0x2018,&x,(int)&n + 2);
  if (extraout_A1 != (undefined4 *)0x0) {
    *extraout_A1 = *puVar1;
    extraout_A1[1] = puVar1[1];
    *(undefined2 *)(extraout_A1 + 2) = *(undefined2 *)(puVar1 + 2);
  }
  return;
}


// ==== RemX @ 000108ba  size 30  callers: 

/* SANE glue FOREM (opword $C): *A0 rem *A1 -> *A1, quotient word to *A2. Unreferenced */

void __consulair RemX(void)

{
  undefined2 uVar1;
  undefined4 *extraout_A0;
  undefined4 *extraout_A1;
  undefined2 *extraout_A2;
  undefined1 uStack00000004;
  undefined1 uStack0000000e;
  
  uVar1 = _Pack4(0xc,&uStack00000004,&uStack0000000e);
  *extraout_A2 = uVar1;
  if (extraout_A1 != (undefined4 *)0x0) {
    *extraout_A1 = *extraout_A0;
    extraout_A1[1] = extraout_A0[1];
    *(undefined2 *)(extraout_A1 + 2) = *(undefined2 *)(extraout_A0 + 2);
  }
  return;
}


// ==== LnX @ 000108da  size 16  callers: DyLogarithm,LnX,MonNaturalLog

/* SANE FOLNX: *result = f(x) */

void __consulair_sane LnX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(0);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== Ln1X @ 000108ec  size 6  callers: CircleFunctionEval,Ln1X

/* SANE FOLN1X: *result = f(x) */

void __consulair_sane Ln1X(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(4);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== Log2X @ 000108f4  size 6  callers: 

/* SANE FOLOG2X: *result = f(x) */

void __consulair_sane Log2X(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(2);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== Log21X @ 000108fc  size 6  callers: 

/* SANE FOLOG21X: *result = f(x) */

void __consulair_sane Log21X(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(6);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== ExpX @ 00010904  size 6  callers: CircleFunctionEval,ExpX,MonExponential

/* SANE FOEXPX: *result = f(x) */

void __consulair_sane ExpX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(8);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== Exp1X @ 0001090c  size 6  callers: CircleFunctionEval,Exp1X

/* SANE FOEXP1X: *result = f(x) */

void __consulair_sane Exp1X(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(0xc);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== Exp2X @ 00010914  size 6  callers: 

/* SANE FOEXP2X: *result = f(x) */

void __consulair_sane Exp2X(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(10);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== Exp21X @ 0001091c  size 6  callers: 

/* SANE FOEXP21X: *result = f(x) */

void __consulair_sane Exp21X(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(0xe);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== SinX @ 00010924  size 6  callers: CircleFunctionEval,SinX

/* SANE FOSINX: *result = f(x) */

void __consulair_sane SinX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(0x18);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== CosX @ 0001092c  size 6  callers: CircleFunctionEval,CosX

/* SANE FOCOSX: *result = f(x) */

void __consulair_sane CosX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(0x1a);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== TanX @ 00010934  size 6  callers: CircleFunctionEval,TanX

/* SANE FOTANX: *result = f(x) */

void __consulair_sane TanX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(0x1c);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== AtanX @ 0001093c  size 6  callers: AtanX,CircleFunctionEval

/* SANE FOATANX: *result = f(x) */

void __consulair_sane AtanX(extended80 x,extended80 *result)

{
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 uStack_2;
  
  _Pack5(0x1e);
  if (x.mantissa._2_4_ != (undefined4 *)0x0) {
    *x.mantissa._2_4_ = CONCAT22((short)&x,in_stack_00000000);
    x.mantissa._2_4_[1] = CONCAT22(in_stack_00000002,x.sgn_and_exp);
    *(undefined2 *)(x.mantissa._2_4_ + 2) = x.mantissa._0_2_;
  }
  return;
}


// ==== RandomX @ 00010944  size 18  callers: MonRoll,PrimDyadicDeal_Dead,RandomX

/* SANE Elems FORANDX: advances *seed (16807 * seed mod 2^31-1), *result = new seed */

void __consulair_sane RandomX(extended80 *seed,extended80 *result)

{
  undefined4 *puVar1;
  undefined4 *extraout_A1;
  
  puVar1 = (undefined4 *)_Pack5(0x20,seed);
  if (extraout_A1 != (undefined4 *)0x0) {
    *extraout_A1 = *puVar1;
    extraout_A1[1] = puVar1[1];
    *(undefined2 *)(extraout_A1 + 2) = *(undefined2 *)(puVar1 + 2);
  }
  return;
}


// ==== XpwrY @ 00010958  size 28  callers: DyPower,XpwrY

/* SANE Elems FOXPWRY: *result = x^y */

void __consulair_sane XpwrY(extended80 x,extended80 y,extended80 *result)

{
  undefined4 *puVar1;
  undefined4 *extraout_A1;
  
  puVar1 = (undefined4 *)_Pack5(0x8012,&x,&y);
  if (extraout_A1 != (undefined4 *)0x0) {
    *extraout_A1 = *puVar1;
    extraout_A1[1] = puVar1[1];
    *(undefined2 *)(extraout_A1 + 2) = *(undefined2 *)(puVar1 + 2);
  }
  return;
}


// ==== XpwrI @ 00010976  size 14  callers: CircleFunctionEval,DyPower,XpwrI

/* SANE Elems FOXPWRI: *result = x^i (low 16 bits of i) */

void __consulair_sane XpwrI(extended80 x,int i,extended80 *result)

{
  undefined4 *puVar1;
  undefined4 *extraout_A1;
  
  puVar1 = (undefined4 *)_Pack5(0x8010,&x,(int)&i + 2);
  if (extraout_A1 != (undefined4 *)0x0) {
    *extraout_A1 = *puVar1;
    extraout_A1[1] = puVar1[1];
    *(undefined2 *)(extraout_A1 + 2) = *(undefined2 *)(puVar1 + 2);
  }
  return;
}


// ==== InfX @ 000109ce  size 14  callers: CircleFunctionEval,InfX

/* *result = +infinity */

void __consulair_sane InfX(extended80 *result)

{
  if (result != (extended80 *)0x0) {
    *(undefined4 *)result = kInfX._0_4_;
    *(undefined4 *)((int)&result->mantissa + 2) = kInfX.mantissa._2_4_;
    *(undefined2 *)((int)&result->mantissa + 6) = kInfX.mantissa._6_2_;
  }
  return;
}


// ==== PiX @ 000109e0  size 6  callers: MonPiTimes,PiX

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* *result = pi */

void __consulair_sane PiX(extended80 *result)

{
  if (result != (extended80 *)0x0) {
    *(undefined4 *)result = _LAB_000109e6;
    *(undefined4 *)((int)&result->mantissa + 2) = uRam000109ea;
    *(undefined2 *)((int)&result->mantissa + 6) = uRam000109ee;
  }
  return;
}


// ==== Dec2X @ 000109f2  size 18  callers: Dec2X,ParseNumericLiteral

/* SANE FOD2B: *result = decimal record *d */

void __consulair_sane Dec2X(Decimal *d,extended80 *result)

{
  if (result != (extended80 *)0x0) {
    _Pack4(9,result,d);
  }
  return;
}


// ==== BeepEvery64Seconds @ 00010a04  size 34  callers: 

/* SysBeep(1) when Time (seconds) is a multiple of 64; no callers (debug leftover?) */

void __consulair BeepEvery64Seconds(void)

{
  uint uVar1;
  undefined *frameMarker;
  
  uVar1 = Time;
  if ((uVar1 & 0x3f) == 0) {
    _SysBeep(1);
  }
  return;
}


// ==== SetSwitcherBackground @ 00010a26  size 64  callers: 

/* [inferred Switcher hook, no callers] gInBackground = inBackground ? -1 : 0;
   (*SwitcherGlobals->appInfo)+6 = inBackground */

void __consulair SetSwitcherBackground(int inBackground)

{
  SwitcherInfo *pSVar1;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (inBackground == 0) {
    gInBackground = 0;
  }
  else {
    gInBackground = -1;
  }
  pSVar1 = SwitcherGlobals;
  *(int *)(*pSVar1->appInfo + 6) = inBackground;
  return;
}


// ==== main @ 00010a66  size 72  callers: START

/* main: ApplLimit -= $3000 (12 KB more stack); MoreMasters 15 times (gMasterCount used as the loop
   counter,
    64 to 960 step 64); InitApplication; gLastError = 0, gCurItem = 0; then InterpStep forever. */

void __consulair main(void)

{
  Ptr pcVar1;
  undefined *frameMarker;
  
  pcVar1 = ApplLimit;
  ApplLimit = pcVar1 + -0x3000;
  for (gMasterCount = 64; (uint)gMasterCount < 1000; gMasterCount = gMasterCount + 64) {
    _MoreMasters();
  }
  InitApplication();
  _UnloadSeg(InitApplication);
  gLastError = errNone;
  gCurItem.handle = (APLValueHandle)0x0;
  do {
    InterpStep();
  } while( true );
}


// ==== InterpStep @ 00010ab2  size 6344  callers: main

/* One scheduler step (called from main's loop).
    1. gLastError pending: ReportAPLError(gLastError, first item with code >= ecSIVisibleFirst).
    2. DoOneEvent (an error such as errAttention goes to gLastError); round-robin gCurTask, up to 5
   tries, over tasks with a wsRoot.
    3. Peek the top exec item into gCurItem. Empty stack or a suspended function line: read the
   immediate line
       (prompt, ReadLineChar, TokenizeLine, push ecImmediate with pos = length).
    4. Otherwise one action by item code: ecDelay (pop when Ticks >= pos), ecPendingProduct /
   ReduceScan / Monadic / Dyadic
       (apply when enough values, else scan the line further down), editor waits, quote-quad and
   quad input,
       ecCallPending (enter: system name -> CallSystemName, else push line 1 and bind the arguments
   to the header names).
    5. Line items: pos == 0 or ':' -> end of line (display or discard the value, advance or return
   from the function);
       else the byte left of pos: % constant, &name&, ( ) [ ] ; markers, @ pad, comment, primitives
   and operators.
    Lines are scanned right to left; pos counts down. Scratch state lives in A5 globals (gScanPtr,
   gScratchByte, ...). */

void __consulair InterpStep(void)

{
  Ptr pcVar1;
  CharClass CVar2;
  ValueFlags2 *pVVar3;
  TokenByte TVar4;
  uint uVar5;
  ExecPos EVar6;
  ExecPos EVar7;
  ExecPos EVar8;
  ExecPos EVar9;
  int iVar10;
  TokenByte *pTVar11;
  APLError AVar12;
  int iVar13;
  char cVar14;
  bool bVar15;
  undefined *frameMarker;
  
  if (gCurItem.handle != (APLValueHandle)0x0) {
    _HUnlock((Handle)gCurItem.handle);
  }
  if (gLastError != errNone) {
    gErrFrame.pos.n = 0;
    gErrFrame.handle = (APLValueHandle)0x0;
    gFrameDepth = 0;
    while (((gFrameDepth < gTasks[gCurTask].execDepth &&
            (gTmpErr = PeekExec(&gErrFrame,gFrameDepth), gTmpErr == errNone)) &&
           (gErrFrame.code < ecSIVisibleFirst))) {
      gFrameDepth = gFrameDepth + 1;
    }
    ReportAPLError(gLastError,gErrFrame.handle,gErrFrame.pos.n);
    _UnloadSeg(ReportAPLError);
  }
  gErrorJustReported = 0;
  while( true ) {
    gLastError = DoOneEvent();
    if (gLastError != errNone) break;
    gScratchByte = 0;
    while( true ) {
      gCurTask = gCurTask + 1;
      if (3 < gCurTask) {
        gCurTask = 0;
      }
      TVar4 = gScratchByte + 1;
      if (4 < gScratchByte) break;
      gScratchByte = TVar4;
      if (gTasks[gCurTask].wsRoot != (WorkspaceHandle)0x0) {
        gFrameDepth = 0;
        gLastError = PeekExec(&gCurItem,0);
        if (gLastError == errInternalStack) {
LAB_00010bdc:
          bVar15 = true;
        }
        else {
          if ((gLastError == errNone) && (ecCallPending < gCurItem.code)) {
            bVar15 = true;
          }
          else {
            bVar15 = false;
          }
          if ((bVar15) && (gCurItem.pos.w.hi < 0)) {
            bVar15 = true;
          }
          else {
            bVar15 = false;
          }
          if (bVar15) goto LAB_00010bdc;
          bVar15 = false;
        }
        if (!bVar15) {
          if (gLastError != errNone) goto LAB_00012386;
          if (gCurItem.code == ecDelay) {
            uVar5 = Ticks;
            if (CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) <= uVar5) {
              gLastError = PopExec(&gCurItem);
            }
            goto LAB_00012386;
          }
          if (((gCurItem.code == ecSemicolon) || (gCurItem.code == ecRBracket)) ||
             (gCurItem.code == ecRParen)) {
            gFrameDepth = 1;
            goto LAB_0001132a;
          }
          if (gCurItem.code == ecPendingProduct) {
            if (gTasks[gCurTask].valueDepth < 1) {
              gLastError = errSyntax;
            }
            else {
              if (gTasks[gCurTask].valueDepth < 2) {
                gFrameDepth = 1;
                goto LAB_00011112;
              }
              gLastError = PopExec(&gCurItem);
              if (gLastError != errNone) goto LAB_00012386;
              gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
              gLastError = CallProduct();
            }
            goto LAB_00012386;
          }
          if (gCurItem.code == ecPendingReduceScan) {
            if (gTasks[gCurTask].valueDepth < 1) {
              gLastError = errSyntax;
            }
            else {
              gLastError = PopExec(&gCurItem);
              if (gLastError == errNone) {
                gLastError = CallMonadicOperator();
                _UnloadSeg(CallMonadicOperator);
                gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
              }
            }
            goto LAB_00012386;
          }
          if (gCurItem.code == ecPendingMonadic) {
            if (gTasks[gCurTask].valueDepth < 1) {
              gLastError = errSyntax;
              goto LAB_00012386;
            }
            gLastError = PeekExec(&gCurItem,0);
            if (gLastError != errNone) goto LAB_00012386;
            gScratchByte = gCurItem.a;
            gFrameDepth = 0;
            goto LAB_00011192;
          }
          if (gCurItem.code == ecPendingDyadic) {
            if (gTasks[gCurTask].valueDepth < 1) {
              gLastError = errSyntax;
            }
            else {
              if (gTasks[gCurTask].valueDepth < 2) {
                gFrameDepth = 1;
                goto LAB_00011060;
              }
              gLastError = PopExec(&gCurItem);
              if (gLastError != errNone) goto LAB_00012386;
              gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
              gLastError = CallDyadicPrim(gCurItem.a);
              _UnloadSeg(CallDyadicPrim);
            }
            goto LAB_00012386;
          }
          if ((gCurItem.code == ecWaitVarEditor) || (gCurItem.code == ecWaitFnEditor)) {
            if (gCurItem.b != 0) {
              gLastError = PopExec(&gCurItem);
            }
            goto LAB_00012386;
          }
          if (gCurItem.code == ecQuoteQuadInput) {
            iVar13 = ReadLineChar((APLVectorHandle)gCurItem.handle);
            if (iVar13 != 0) {
              gLastError = PopExec(&gCurItem);
            }
            goto LAB_00012386;
          }
          if (gCurItem.code != ecQuadInput) {
            if (gCurItem.code != ecCallPending) goto LAB_00011698;
            if (((*gCurItem.handle)->flags & vfFnLeftArg) == vfNone) {
              if (((*gCurItem.handle)->flags & vfFnRightArg) == vfNone) {
                gArgCount = 0;
              }
              else {
                if (gTasks[gCurTask].valueDepth < 1) {
                  gLastError = errSyntax;
                  goto LAB_00012386;
                }
                gArgCount = 1;
              }
            }
            else {
              if (gTasks[gCurTask].valueDepth == 0) {
                gLastError = errSyntax;
                goto LAB_00012386;
              }
              if (gTasks[gCurTask].valueDepth == 1) {
                gFrameDepth = 1;
                goto LAB_000113fe;
              }
              gArgCount = 2;
            }
            if ((*gCurItem.handle)->sysId == sidNone) {
              gCurItem.code = ecFirstLine;
              gCurItem.a = 0;
              gCallFn = (APLFunctionHandle)gCurItem.handle;
              gCurItem.handle = *(APLValueHandle *)&(*gCurItem.handle)[1].type;
              gCurItem.pos.w.hi = (short)((uint)(*gCurItem.handle)[1].size >> 0x10);
              gCurItem.pos.w.lo = (short)(*gCurItem.handle)[1].size;
              gTmpHandle = gCurItem.handle;
              gLastError = PushExec(&gCurItem);
              EVar9.w.hi = gCurItem.pos.w.hi;
              EVar9.w.lo = gCurItem.pos.w.lo;
              if (((*gTmpHandle)->flags2 & vf2Stop) == vf2None) {
                if ((((*gCallFn)->hdr).flags & vfFnRightArg) != vfNone) {
                  gLastError = PopValue(&gRightArg);
                  if ((((*gCallFn)->hdr).flags & vfFnLeftArg) != vfNone) {
                    gLeftArg = gRightArg;
                    gLastError = PopValue(&gLeftArg);
                  }
                  gLocalsList = (LocalsListHandle)(*gCallFn)->locals;
                  _HLock((Handle)gLocalsList);
                  gLocalsIter = (LocalEntry *)
                                ((int)(*gLocalsList)->entries +
                                ((byte)(((*gLocalsList)->hdr).rank << 2) - 4));
                  gScanCount = ValueCount((APLValueHandle)gLocalsList);
                  while (gScanCount = gScanCount + -1, gScanCount != -1) {
                    if (((*gLocalsIter->var)->flags & vfFnRightArg) == vfNone) {
                      if (((*gLocalsIter->var)->flags & vfFnLeftArg) != vfNone) {
                        gLastError = ObjCopyIntoVar(gLeftArg,gLocalsIter->var);
                      }
                    }
                    else {
                      gLastError = ObjCopyIntoVar(gRightArg,gLocalsIter->var);
                    }
                    gLocalsIter = gLocalsIter + 1;
                  }
                  _UnloadSeg(ObjCopyIntoVar);
                  _HUnlock((Handle)gLocalsList);
                }
              }
              else {
                gLastError = errStopPoint;
                gCurItem.pos.n = EVar9.n;
              }
            }
            else {
              gLastError = CallSystemName(gCurItem.handle,0);
              _UnloadSeg(CallSystemName);
              if (gLastError == errNone) {
                PopExec(&gCurItem);
              }
            }
            goto LAB_00012386;
          }
          if ((gTasks[gCurTask].flags & TF_LINE_PENDING) == 0) {
            _HLock(gTasks[gCurTask].quadSF);
            PutChars((TokenByte *)
                     (*gTasks[gCurTask].quadSF + (byte)((*gTasks[gCurTask].quadSF)[0xd] << 2) + 0x10
                     ),*(int *)(*gTasks[gCurTask].quadSF + 0x10));
            _UnloadSeg(PutChars);
            _HUnlock(gTasks[gCurTask].quadSF);
            gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_LINE_PENDING;
            gLastError = errNone;
          }
          else {
            iVar13 = ReadLineChar((APLVectorHandle)gCurItem.handle);
            if (iVar13 == 0) goto LAB_00012386;
            gLastError = TokenizeLine(&gCurItem.handle);
            _UnloadSeg(TokenizeLine);
            if (gLastError == errNone) {
              if ((*gCurItem.handle)[1].size != 0) {
                gLastError = PeekValue(&gTmpValue,0);
                if ((gLastError == errNone) && ((*gTmpValue)->sysId == sidQuad)) {
                  gLastError = PopValue(&gTmpValue);
                  if (gLastError != errNone) goto LAB_00012386;
                }
                gCurItem.code = ecQuadInputEval;
                goto LAB_00010d20;
              }
              gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
            }
          }
          SetValueCount(gCurItem.handle,0);
          _UnloadSeg(SetValueCount);
          (*gCurItem.handle)[1].size = 0;
          (*gCurItem.handle)->type = tChar;
          goto LAB_00012386;
        }
        gLastError = errNone;
        if ((gTasks[gCurTask].flags & TF_LINE_PENDING) == 0) {
          do {
            AVar12 = PopAndDispose();
          } while (AVar12 == errNone);
          PrintInputPrompt();
          gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_LINE_PENDING;
          _UnloadSeg(PrintInputPrompt);
          gLastError = SetValueCount((APLValueHandle)gTasks[gCurTask].inputLine,0);
          _UnloadSeg(SetValueCount);
          pcVar1 = *gTasks[gCurTask].inputLine;
          pcVar1[0x10] = '\0';
          pcVar1[0x11] = '\0';
          pcVar1[0x12] = '\0';
          pcVar1[0x13] = '\0';
          (*gTasks[gCurTask].inputLine)[0xc] = '\x01';
        }
        iVar13 = ReadLineChar((APLVectorHandle)gTasks[gCurTask].inputLine);
        if (iVar13 == 0) goto LAB_00012386;
        _UnloadSeg(ReadLineChar);
        gCurItem.code = ecImmediate;
        gCurItem.handle = (APLValueHandle)gTasks[gCurTask].inputLine;
        gLastError = TokenizeLine(&gCurItem.handle);
        _UnloadSeg(TokenizeLine);
        if (gLastError == errNone) {
          if (gCurItem.handle == (APLValueHandle)gTasks[gCurTask].inputLine) {
            gLastError = errUnexpected;
          }
          else {
LAB_00010d20:
            (*gCurItem.handle)->flags =
                 (*gCurItem.handle)->flags &
                 (vfHasChildren|vfLocked|vfHidden|vfSystem|vfFnResult|vfFnRightArg|vfFnLeftArg);
            gCurItem.pos.w.hi = (short)((uint)(*gCurItem.handle)[1].size >> 0x10);
            gCurItem.pos.w.lo = (short)(*gCurItem.handle)[1].size;
            gTasks[gCurTask].lineCur =
                 (byte *)((int)&(*gCurItem.handle)[1].size +
                         (uint)(byte)((*gCurItem.handle)->rank << 2));
            gTasks[gCurTask].lineEnd =
                 gTasks[gCurTask].lineCur + CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
            gCurItem.a = (byte)gTasks[gCurTask].valueDepth;
            gLastError = PushExec(&gCurItem);
            gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
            iVar13 = (int)gCurTask;
            gTasks[iVar13].latentItem.handle = gCurItem.handle;
            *(uint *)&gTasks[iVar13].latentItem.code = CONCAT22(gCurItem.code,gCurItem.pos.w.hi);
            *(uint *)&gTasks[iVar13].latentItem.pos.w.lo =
                 CONCAT31(CONCAT21(gCurItem.pos.w.lo,gCurItem.a),gCurItem.b);
          }
        }
        else {
          gCurItem.pos.w.hi = 0;
          gCurItem.pos.w.lo = 0;
          PushExec(&gCurItem);
        }
        goto LAB_00012386;
      }
    }
    gLastError = errNone;
    gScratchByte = TVar4;
  }
  goto LAB_00012386;
LAB_0001132a:
  gLastError = errNone;
  gLastError = PeekExec(&gCurItem,gFrameDepth);
  if (gLastError != errNone) goto LAB_00012386;
  if (ecSIVisibleLimit < gCurItem.code) goto LAB_00011698;
  gFrameDepth = gFrameDepth + 1;
  goto LAB_0001132a;
LAB_00011112:
  gLastError = errNone;
  gLastError = PeekExec(&gCurItem,gFrameDepth);
  if (gLastError != errNone) goto LAB_00012386;
  if (ecSIVisibleLimit < gCurItem.code) goto LAB_00011698;
  gFrameDepth = gFrameDepth + 1;
  goto LAB_00011112;
LAB_00011192:
  gLastError = errNone;
  gLastError = PeekExec(&gCurItem,gFrameDepth);
  if (gLastError != errNone) goto LAB_00012386;
  if (ecSIVisibleLimit < gCurItem.code) {
    _HLock((Handle)gCurItem.handle);
    gScanPtr = (TokenByte *)
               ((int)&(*gCurItem.handle)[1].size +
               CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) +
               (uint)(byte)((*gCurItem.handle)->rank << 2));
    if (gScratchByte == tokAssign) {
      gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_NO_RESULT_DISPLAY;
      gScanPtr = gScanPtr + -1;
      if (*gScanPtr == tokRBracket) goto LAB_00011698;
      if (*gScanPtr == tokName) {
        gScratchByte = 0;
        while (pTVar11 = gScanPtr, gScanPtr = gScanPtr + -1, *gScanPtr != tokName) {
          gScratchByte = gScratchByte + 1;
        }
        gLastError = AssignName((char *)pTVar11,(uint)gScratchByte);
        _UnloadSeg(AssignName);
        if (gLastError == errNone) {
          gScanPtr = gScanPtr + -1;
          gCurItem.pos.n =
               CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) - (uint)(byte)(gScratchByte + 2);
          gLastError = PokeExec(&gCurItem,gFrameDepth);
          gLastError = PopExec(&gCurItem);
        }
      }
      else {
        gLastError = errSyntax;
      }
    }
    else {
      gLastError = PopExec(&gCurItem);
      gCurCharClass = (uint)gCharClass[gScratchByte];
      gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
      gLastError = CallMonadicPrim(gScratchByte);
      _UnloadSeg(CallMonadicPrim);
      gScanPtr = gScanPtr + -1;
    }
    goto LAB_00012386;
  }
  gFrameDepth = gFrameDepth + 1;
  goto LAB_00011192;
LAB_00011060:
  gLastError = errNone;
  gLastError = PeekExec(&gCurItem,gFrameDepth);
  if (gLastError != errNone) goto LAB_00012386;
  if (ecSIVisibleLimit < gCurItem.code) goto LAB_00011698;
  gFrameDepth = gFrameDepth + 1;
  goto LAB_00011060;
LAB_000113fe:
  gLastError = errNone;
  gLastError = PeekExec(&gCurItem,gFrameDepth);
  if (gLastError != errNone) goto LAB_00012386;
  if (ecSIVisibleLimit < gCurItem.code) goto LAB_00011698;
  gFrameDepth = gFrameDepth + 1;
  goto LAB_000113fe;
LAB_00011698:
  if (gCurItem.pos.n == 0) {
LAB_00011fcc:
    gLastError = CollectIndexList();
    EVar6.w.hi = gCurItem.pos.w.hi;
    EVar6.w.lo = gCurItem.pos.w.lo;
    if (gLastError == errNone) {
      if (gCurItem.code == ecExecute) {
        _HUnlock((Handle)gCurItem.handle);
        gLastError = PopExec(&gCurItem);
      }
      else if (gCurItem.code == ecQuadInputEval) {
        if (gTasks[gCurTask].valueDepth < 1) {
          gLastError = errValue;
          gCurItem.pos.n = EVar6.n;
        }
        else {
          _HUnlock((Handle)gCurItem.handle);
          gLastError = PopExec(&gCurItem);
          if (gLastError == errNone) {
            gLastError = PopExec(&gCurItem);
            gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
          }
        }
      }
      else {
        if ((gTasks[gCurTask].flags & TF_NO_RESULT_DISPLAY) == 0) {
          if (gTasks[gCurTask].valueDepth != 0) {
            gLastError = DisplayValueLine();
            if (gLastError != errNone) goto LAB_00012386;
            gLastError = PopAndDispose();
          }
        }
        else {
          PopAndDispose();
          gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_NO_RESULT_DISPLAY;
        }
        EVar8.w.hi = gCurItem.pos.w.hi;
        EVar8.w.lo = gCurItem.pos.w.lo;
        EVar7.w.hi = gCurItem.pos.w.hi;
        EVar7.w.lo = gCurItem.pos.w.lo;
        if ((gCurItem.code == ecImmediate) && (gTasks[gCurTask].valueDepth != 0)) {
          bVar15 = true;
        }
        else {
          bVar15 = false;
        }
        if (bVar15) {
          gLastError = errSyntax;
        }
        if (gLastError == errNone) {
          if ((((gCurItem.code == ecRBracket) || (gCurItem.code == ecRParen)) ||
              (gCurItem.code == ecPendingProduct)) || (gCurItem.code == ecPendingDyadic)) {
            gLastError = errSyntax;
            gCurItem.pos.n = EVar8.n;
          }
          else if ((gCurItem.code == ecLatent) || (gCurItem.code == ecImmediate)) {
            gTasks[gCurTask].flags = gTasks[gCurTask].flags & ~TF_LINE_PENDING;
            _HUnlock((Handle)gCurItem.handle);
            gLastError = PopExec(&gCurItem);
            if (gLastError == errNone) {
              DisposeValue(gCurItem.handle);
              gCurItem.handle = (APLValueHandle)0x0;
            }
          }
          else if (gCurItem.code < ecSIVisibleFirst) {
            gLastError = errSyntax;
            gCurItem.pos.n = EVar7.n;
          }
          else {
            _HUnlock((Handle)gCurItem.handle);
            gMasterCount = (int)(ushort)(short)(gCurItem.a != 1);
            if (gMasterCount != 0) {
              gCurItem.code = gCurItem.code + ecFirstLine;
            }
            if ((gCurItem.code < ecFirstLine) || ((char)gCurItem.b < gCurItem.code)) {
              bVar15 = false;
            }
            else {
              bVar15 = true;
            }
            if (bVar15) {
              gLastError = PeekExec(&gErrFrame,gFrameDepth + 1);
              gCurItem.handle = (APLValueHandle)(&(*gErrFrame.handle)[1].name)[gCurItem.code];
              gCurItem.pos.w.hi = (short)((uint)(*gCurItem.handle)[1].size >> 0x10);
              gCurItem.pos.w.lo = (short)(*gCurItem.handle)[1].size;
              gCurItem.a = 0;
              gTmpHandle = gCurItem.handle;
              gLastError = PokeExec(&gCurItem,gFrameDepth);
              if ((gMasterCount != 0) && (((*gTmpHandle)->flags2 & vf2Stop) != vf2None)) {
                gLastError = errStopPoint;
              }
            }
            else {
              gLastError = PopExec(&gCurItem);
              gLastError = PopExec(&gCurItem);
              gLocalsList = *(LocalsListHandle *)&(*gCurItem.handle)[1].flags;
              _HLock((Handle)gLocalsList);
              gScanCount = ValueCount((APLValueHandle)gLocalsList);
              gLocalsIter = (LocalEntry *)
                            ((int)(*gLocalsList)->entries +
                            ((byte)(((*gLocalsList)->hdr).rank << 2) - 4));
              while (gScanCount = gScanCount + -1, gScanCount != -1) {
                gRightArg = gLocalsIter->var;
                if (((*gRightArg)->flags & vfFnResult) != vfNone) {
                  gLastError = ObjCopyIntoVar(gRightArg,(APLValueHandle)0x0);
                  _UnloadSeg(ObjCopyIntoVar);
                  if (gLastError != errNone) {
                    _HUnlock((Handle)gLocalsList);
                    goto LAB_00012386;
                  }
                  gLastError = PushValue(gTmpValue);
                  if (gLastError != errNone) {
                    _HUnlock((Handle)gLocalsList);
                    goto LAB_00012386;
                  }
                }
                if (((*gRightArg)->flags & vfLocked) == vfNone) {
                  gLastError = SetValueCount(gLocalsIter->var,0);
                  _UnloadSeg(SetValueCount);
                  pVVar3 = &(*gLocalsIter->var)->flags2;
                  *pVVar3 = *pVVar3 | vf2NoValue;
                }
                gLocalsIter = gLocalsIter + 1;
              }
              _HUnlock((Handle)gLocalsList);
            }
          }
        }
      }
    }
  }
  else {
    if (gCurItem.pos.w.hi < 0) goto LAB_00012386;
    _HLock((Handle)gCurItem.handle);
    iVar13 = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) +
             (uint)(byte)((*gCurItem.handle)->rank << 2);
    gScanPtr = (TokenByte *)((int)&(*gCurItem.handle)->sysId + iVar13 + 1);
    gScratchByte = *gScanPtr;
    if (gScratchByte == tokConst) {
      gScanPtr = (TokenByte *)((int)&(*gCurItem.handle)->name + iVar13 + 3);
      gTmpHandle = *(APLValueHandle *)gScanPtr;
      gLastError = PushValue(gTmpHandle);
      if (gLastError == errNone) {
        gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -6;
        gLastError = PokeExec(&gCurItem,gFrameDepth);
      }
      goto LAB_00012386;
    }
    if (gScratchByte == tokName) {
      gScanCount = 0;
      while (gScanPtr = gScanPtr + -1, *gScanPtr != tokName) {
        gScanCount = gScanCount + 1;
      }
      gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) - (gScanCount + 2);
      PokeExec(&gCurItem,gFrameDepth);
      gLastError = LookupName((HandleVectorHandle)0x0,(char *)(gScanPtr + 1),gScanCount,&gTmpHandle,
                              (SymbolTableHandle *)0x0,(int *)0x0);
      if (gLastError == errNone) {
        if ((*gTmpHandle)->type == tFunction) {
          gCurItem.code = ecCallPending;
          gCurItem.a = (byte)gTasks[gCurTask].valueDepth;
          gCurItem.b = (char)(*gTmpHandle)[1].size - 2;
          if (((*gTmpHandle)->flags & vfFnRightArg) == vfNone) {
            gArgCount = 0;
          }
          else {
            if ((char)gCurItem.a < '\x01') {
              gLastError = errSyntax;
              goto LAB_00012386;
            }
            iVar13 = HasLeftOperand(gScanPtr);
            if (iVar13 == 0) {
              cVar14 = '\x01';
            }
            else {
              cVar14 = '\x02';
            }
            gArgCount = (short)cVar14;
          }
          gCurItem.pos.w.hi = 0;
          gCurItem.pos.w.lo = gArgCount;
          bVar15 = gArgCount == 2;
          if (!bVar15) {
            bVar15 = ((*gTmpHandle)->flags & vfFnLeftArg) == vfNone;
          }
          gCurItem.pos.n = (int)gArgCount;
          if (bVar15) {
            bVar15 = false;
            if (gArgCount == 2) {
              bVar15 = ((*gTmpHandle)->flags & vfFnLeftArg) == vfNone;
            }
            if (bVar15) {
              gLastError = errSyntax;
            }
            else {
              _HUnlock((Handle)gCurItem.handle);
              gCurItem.handle = gTmpHandle;
              gLastError = PushExec(&gCurItem);
            }
          }
          else {
            gLastError = errSyntax;
          }
        }
        else {
          AVar12 = errNone;
          if ((*gTmpHandle)->sysId != sidNone) {
            gLastError = CallSystemName(gTmpHandle,0);
            _UnloadSeg(CallSystemName);
            AVar12 = gLastError;
            if (gLastError != errNone) goto LAB_00012386;
          }
          gLastError = AVar12;
          gLastError = PushValue(gTmpHandle);
        }
      }
      goto LAB_00012386;
    }
    if (gScratchByte == tokLParen) {
LAB_00011a00:
      _HUnlock((Handle)gCurItem.handle);
      gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
      gLastError = PokeExec(&gCurItem,gFrameDepth);
      gLastError = CollectIndexList();
      if (gLastError == errNone) {
        gLastError = PeekExec(&gCurItem,0);
        if (gCurItem.code == ecRParen) {
          gLastError = PopExec(&gCurItem);
          if (gTasks[gCurTask].valueDepth < 2) {
            if (gTasks[gCurTask].valueDepth == 1) {
              gTasks[gCurTask].valueDepth = (short)(char)gCurItem.b + gTasks[gCurTask].valueDepth;
            }
            else {
              gLastError = errValue;
            }
          }
          else {
            gLastError = errSyntax;
          }
        }
        else {
          gLastError = errSyntax;
        }
      }
      goto LAB_00012386;
    }
    if (gScratchByte != tokRParen) {
      if (gScratchByte == tokLabel) goto LAB_00011fcc;
      if (gScratchByte == tokSemicolon) {
        _HUnlock((Handle)gCurItem.handle);
        gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
        gLastError = PokeExec(&gCurItem,gFrameDepth);
        gCurItem.handle = (APLValueHandle)0x0;
        gCurItem.code = ecSemicolon;
        gCurItem.a = (byte)gTasks[gCurTask].execDepth;
        gCurItem.b = (byte)gTasks[gCurTask].valueDepth;
        gTasks[gCurTask].valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        goto LAB_00012386;
      }
      if (gScratchByte == tokPad) {
        gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
        gLastError = PokeExec(&gCurItem,gFrameDepth);
        goto LAB_00012386;
      }
      if (gScratchByte == tokLBracket) {
        gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
        gLastError = PokeExec(&gCurItem,gFrameDepth);
        if (gLastError == errNone) {
          gLastError = CollectIndexList();
          if (gLastError == errNone) {
            gLastError = PeekExec(&gCurItem,0);
            if (gCurItem.code == ecRBracket) {
              if (gTasks[gCurTask].valueDepth < 2) {
                if (gTasks[gCurTask].valueDepth == 1) {
                  gTasks[gCurTask].valueDepth =
                       (short)(char)gCurItem.b + gTasks[gCurTask].valueDepth;
                  gLastError = PeekExec(&gCurItem,1);
                  if ((gLastError == errNone) &&
                     (gCurItem.code == ecPendingMonadic && gCurItem.a == 0xd2)) {
                    gTasks[gCurTask].flags = gTasks[gCurTask].flags | TF_NO_RESULT_DISPLAY;
                    gScanPtr = gScanPtr + -1;
                    if (*gScanPtr == tokName) {
                      gScratchByte = 0;
                      while (pTVar11 = gScanPtr, gScanPtr = gScanPtr + -1, *gScanPtr != tokName) {
                        gScratchByte = gScratchByte + 1;
                      }
                      gLastError = AssignIndexed((char *)pTVar11,(uint)gScratchByte);
                      _UnloadSeg(AssignIndexed);
                      if (gLastError == errNone) {
                        gScanPtr = gScanPtr + -1;
                        gFrameDepth = 0;
                        while( true ) {
                          gLastError = PeekExec(&gCurItem,gFrameDepth);
                          if (gLastError != errNone) break;
                          if (ecSIVisibleLimit < gCurItem.code) {
                            _HUnlock((Handle)gCurItem.handle);
                            gCurItem.pos.n = gCurItem.pos.n - (uint)(byte)(gScratchByte + 2);
                            gLastError = PokeExec(&gCurItem,gFrameDepth);
                            if (gLastError == errNone) {
                              gLastError = PopExec(&gCurItem);
                              if (gLastError == errNone) {
                                gLastError = PopExec(&gCurItem);
                              }
                            }
                            break;
                          }
                          gFrameDepth = gFrameDepth + 1;
                          gLastError = errNone;
                        }
                      }
                    }
                    else {
                      gLastError = errSyntax;
                    }
                  }
                  else {
                    gCurItem.code = ecPendingDyadic;
                    gCurItem.a = 0x5b;
                    gCurItem.b = 0xff;
                    gLastError = PokeExec(&gCurItem,0);
                  }
                }
                else {
                  gLastError = errValue;
                }
              }
              else {
                gLastError = errSyntax;
              }
            }
            else {
              gLastError = errSyntax;
            }
          }
        }
        goto LAB_00012386;
      }
      if (gScratchByte == tokRBracket) {
        _HUnlock((Handle)gCurItem.handle);
        gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
        gLastError = PokeExec(&gCurItem,gFrameDepth);
        gCurItem.handle = (APLValueHandle)0x0;
        gCurItem.code = ecRBracket;
        gCurItem.a = (byte)gTasks[gCurTask].execDepth;
        gCurItem.b = (byte)gTasks[gCurTask].valueDepth;
        gTasks[gCurTask].valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        goto LAB_00012386;
      }
      if (gScratchByte == tokAltLParen) goto LAB_00011a00;
      if (gScratchByte != tokAltRParen) {
        if (gScratchByte == tokComment) {
          iVar13 = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo);
          do {
            iVar10 = iVar13;
            gScanPtr = gScanPtr + -1;
            iVar13 = iVar10 + -1;
          } while (*gScanPtr != tokComment);
          gCurItem.pos.n = iVar10 + -2;
          gLastError = PokeExec(&gCurItem,gFrameDepth);
        }
        else {
          gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
          gLastError = PokeExec(&gCurItem,gFrameDepth);
          if ((gScratchByte == tokBranch) && ((*gCurItem.handle)[1].size == 1)) {
            gLastError = NakedBranchUnwind();
            _UnloadSeg(NakedBranchUnwind);
          }
          else {
            CVar2 = gCharClass[gScratchByte];
            gCurCharClass = (uint)CVar2;
            if (((CVar2 & ccRightOperand) == ccNone) ||
               ((gCharClass[gScanPtr[-1]] & ccProductOperator) == ccNone)) {
              if ((CVar2 & ccProductOperator) != ccNone) {
                bVar15 = (gCharClass[gScanPtr[-1]] & ccLeftOperand) == ccNone;
                if (!bVar15) {
                  bVar15 = (gCharClass[gScanPtr[1]] & ccRightOperand) == ccNone;
                }
                if (!bVar15) {
                  gCurItem.pos.n = gCurItem.pos.n + -1;
                  gLastError = PokeExec(&gCurItem,gFrameDepth);
                  gCurItem.code = ecPendingProduct;
                  gCurItem.a = gScratchByte;
                  gCurItem.b = 0xff;
                  gCurItem.pos.w.hi = 0;
                  gCurItem.pos.op.right = gScanPtr[1];
                  gCurItem.pos.op.left = gScanPtr[-1];
                  gLastError = PushExec(&gCurItem);
                  goto LAB_00012386;
                }
              }
              if (((CVar2 & ccMonadicOperator) == ccNone) ||
                 ((gCharClass[gScanPtr[-1]] & ccLeftOperand) == ccNone)) {
                iVar13 = HasLeftOperand(gScanPtr);
                if (iVar13 == 0) {
                  gCurItem.code = ecPendingMonadic;
                }
                else {
                  gCurItem.code = ecPendingDyadic;
                }
                gCurItem.a = gScratchByte;
                gCurItem.b = 0xff;
                gLastError = PushExec(&gCurItem);
              }
              else {
                gCurItem.pos.n = gCurItem.pos.n + -1;
                gLastError = PokeExec(&gCurItem,gFrameDepth);
                gCurItem.code = ecPendingReduceScan;
                gCurItem.a = gScratchByte;
                gCurItem.b = 0xff;
                gCurItem.pos.w.hi = 0;
                gCurItem.pos.op.right = 0;
                gCurItem.pos.op.left = gScanPtr[-1];
                gLastError = PushExec(&gCurItem);
              }
            }
          }
        }
        goto LAB_00012386;
      }
    }
    gCurItem.pos.n = CONCAT22(gCurItem.pos.w.hi,gCurItem.pos.w.lo) + -1;
    gLastError = PokeExec(&gCurItem,gFrameDepth);
    _HUnlock((Handle)gCurItem.handle);
    gCurItem.handle = (APLValueHandle)0x0;
    gCurItem.code = ecRParen;
    gCurItem.a = (byte)gTasks[gCurTask].execDepth;
    gCurItem.b = (byte)gTasks[gCurTask].valueDepth;
    gTasks[gCurTask].valueDepth = 0;
    gLastError = PushExec(&gCurItem);
  }
LAB_00012386:
  return;
}


// ==== HasLeftOperand @ 0001238a  size 212  callers: InterpStep

/* non-zero when the token left of p ends an operand (value, name, ), ]), i.e. the function at p is
   used dyadically */

int __consulair HasLeftOperand(TokenByte *p)

{
  TokenByte TVar1;
  TokenByte *name;
  int iVar2;
  APLError AVar3;
  APLValueHandle fnValue;
  APLError err;
  int nameLen;
  TokenByte *cursor;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  if (*p == tokAssign) {
    iVar2 = 0;
  }
  else {
    cursor = p + -1;
    TVar1 = *cursor;
    if (TVar1 == tokConst) {
      iVar2 = 1;
    }
    else if (TVar1 == tokRParen) {
      iVar2 = 2;
    }
    else if (TVar1 == tokRBracket) {
      iVar2 = 3;
    }
    else if (TVar1 == tokName) {
      nameLen = 0;
      while (name = cursor, cursor = cursor + -1, *cursor != tokName) {
        nameLen = nameLen + 1;
      }
      AVar3 = LookupName((HandleVectorHandle)0x0,(char *)name,nameLen,&fnValue,
                         (SymbolTableHandle *)0x0,(int *)0x0);
      if (AVar3 == errNone) {
        if ((*fnValue)->type == tFunction) {
          if (((*fnValue)->flags & vfFnResult) == vfNone) {
            iVar2 = 0;
          }
          else {
            iVar2 = 5;
          }
        }
        else {
          iVar2 = 4;
        }
      }
      else {
        iVar2 = 0;
      }
    }
    else {
      iVar2 = 0;
    }
  }
  return iVar2;
}


// ==== CollectIndexList @ 0001245e  size 446  callers: InterpStep

/* At '(', '[' or the line start (InterpStep): fold the ecSemicolon markers on top of the exec stack
   into one rank-1
    tNested (nameless -> temporary), left to right. For each marker: the current segment's value
   (depth 0 -> 0 = empty slot,
    1 -> popped, more -> errSyntax) is appended, then valueDepth = marker.b (the depth to the right
   of that ';'). The last
    segment is appended after the loop and the list pushed; no marker -> nothing happens. Elements
   are the popped values
    as they are: temporaries (freed with the list) or the variable objects themselves (aliased).
    An error inside the loop is overwritten by the last segment's PopValue/AppendData, and the list
   and popped values
    are not freed on the error paths. */

APLError __consulair CollectIndexList(void)

{
  APLValueHandle elem;
  APLValueHandle list;
  APLError err;
  ExecItem marker;
  undefined *frameMarker;
  
  list = (APLValueHandle)0x0;
  do {
    err = PeekExec(&marker,0);
    if (((err != errNone) || (marker.code != ecSemicolon)) ||
       (err = PopExec(&marker), err != errNone)) break;
    if (list == (APLValueHandle)0x0) {
      err = NewValue(&list,(char *)0x0,tNested,1,0);
      _UnloadSeg(NewValue);
      if (err != errNone) {
        return err;
      }
    }
    if (gTasks[gCurTask].valueDepth == 0) {
      elem = (APLValueHandle)0x0;
    }
    else if (gTasks[gCurTask].valueDepth == 1) {
      err = PopValue(&elem);
    }
    else {
      err = errSyntax;
    }
    gTasks[gCurTask].valueDepth = (short)(char)marker.b;
    if (err != errNone) break;
    err = AppendData(list,&elem,4);
    _UnloadSeg(AppendData);
  } while (err == errNone);
  if (err == errInternalStack) {
    err = errNone;
  }
  if (list != (APLValueHandle)0x0) {
    if (gTasks[gCurTask].valueDepth == 0) {
      elem = (APLValueHandle)0x0;
    }
    else if (gTasks[gCurTask].valueDepth == 1) {
      err = PopValue(&elem);
    }
    else {
      err = errSyntax;
    }
    if (err != errNone) {
      return err;
    }
    err = AppendData(list,&elem,4);
    _UnloadSeg(AppendData);
    if (err != errNone) {
      return err;
    }
    err = PushValue(list);
  }
  return err;
}


// ==== DoOneEvent @ 00012624  size 602  callers: DisplayValue,DoOneEvent,DumpSymbolTable,InterpStep

/* One event: SystemTask, idle the front window's TextEdit and set the cursor, then
   GetNextEvent(everyEvent).
    Dispatch (table at $1286C): mouseDown, keyDown, autoKey (not with Cmd), updateEvt, diskEvt,
   activateEvt, driverEvt,
    app4Evt (suspend/resume). Event code 9, unused by the Event Manager, returns errAttention (13):
   an interrupt hook
    for an outside program (nothing here calls PostEvent). networkEvt (10) and the app events are
   ignored.
    Returns the handler's error; restores the port, gCurTask and gCurEdit. */

APLError __consulair DoOneEvent(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  Boolean BVar8;
  LONGINT LVar6;
  CursHandle ppCVar7;
  Point mouse;
  Rect contentRect;
  int savedEdit;
  int savedTask;
  APLError err;
  GrafPtr savedPort;
  WindowKind kind;
  WindowPtr front;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  ClearKey1TransFlag();
  err = errNone;
  _GetPort(&savedPort);
  sVar4 = gCurEdit;
  sVar3 = gCurTask;
  _SystemTask();
  front = _FrontWindow();
  kind = front->windowKind;
  if ((short)kind < 0) {
    if (gDAMenuState == 0) {
      gDAMenuState = 0xff;
      _DisableItem(gMenus[3],0);
      _DrawMenuBar();
      ExportScrap();
    }
  }
  else if (kind == dialogKind) {
LAB_000126dc:
    _InitCursor();
  }
  else {
    if (kind == kMacAPLSession) {
      LVar6 = _GetWRefCon(front);
      iVar5 = LMULS(LVar6,0x19a);
      _TEIdle(*(TEHandle *)(gTasks[0].wsName + iVar5 + -0x3a));
    }
    else {
      if (((kind == kMacAPLClipboard) || (kind == kMacAPLStateIndicator)) ||
         (kind == kMacAPLReference)) goto LAB_000126dc;
      if ((kind == kMacAPLFunctionEditor) || (kind == kMacAPLVariableEditor)) {
        LVar6 = _GetWRefCon(front);
        iVar5 = LMULS(LVar6,0xd2);
        _TEIdle(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar5));
      }
      else if (kind == kMacAPLPicture) goto LAB_000126dc;
    }
    _SetPort(&front->port);
    contentRect.top = (front->port).portRect.top;
    contentRect.left = (front->port).portRect.left;
    uVar1 = (front->port).portRect.bottom;
    uVar2 = (front->port).portRect.right;
    contentRect.bottom = uVar1 + -0xf;
    contentRect.right = uVar2 + -0xf;
    _GetMouse(&mouse);
    BVar8 = _PtInRect(mouse,&contentRect);
    if (BVar8 == 0) {
      _InitCursor();
    }
    else {
      ppCVar7 = _GetCursor(1);
      _SetCursor(*ppCVar7);
    }
  }
  do {
    BVar8 = _GetNextEvent(-1,&gEvent);
    if (BVar8 != 0) break;
  } while (gEvent.what != nullEvent);
  switch(gEvent.what) {
  case mouseDown:
    err = DoMouseDown();
    break;
  case autoKey:
    if ((gEvent.modifiers & cmdKey) != 0) break;
  case keyDown:
    err = DoKeyDown();
    break;
  case updateEvt:
    DoUpdate();
    _UnloadSeg(DoUpdate);
    break;
  case diskEvt:
    DoDiskEvent();
    _UnloadSeg(DoDiskEvent);
    break;
  case activateEvt:
    if ((gEvent.modifiers & activeFlag) == 0) {
      DeactivateWindow();
    }
    else {
      ActivateWindow();
    }
    _UnloadSeg(ActivateWindow);
    break;
  case activateEvt|mouseDown:
    err = errAttention;
    break;
  case driverEvt:
    DoDriverEvent();
    _UnloadSeg(DoDriverEvent);
    break;
  case app4Evt:
    if ((gEvent.message & 1U) == 0) {
      if ((gEvent.message & 2U) != 0) {
        ExportScrap();
      }
      gInBackground = -1;
    }
    else {
      if ((gEvent.message & 2U) != 0) {
        gClipboardState = csUnknown;
        UpdateClipboardWindow();
      }
      gInBackground = 0;
    }
  }
  _SetPort(savedPort);
  gCurTask = sVar3;
  gCurEdit = sVar4;
  return err;
}


// ==== DoMouseDown @ 000128a4  size 1608  callers: DoOneEvent

/* FindWindow dispatch [high; A_core] */

APLError __consulair DoMouseDown(void)

{
  int iVar1;
  undefined1 uVar3;
  LONGINT LVar2;
  undefined1 uVar4;
  Boolean BVar6;
  undefined1 uVar7;
  INTEGER IVar8;
  WindowPtr pWVar5;
  undefined1 uVar9;
  APLError err;
  undefined *frameMarker;
  
  err = errNone;
  IVar8 = _FindWindow(gEvent.where,&gEventWindow);
  switch(IVar8) {
  case 1:
    AdjustMenus();
    _UnloadSeg(AdjustMenus);
    gMenuChoice = _MenuSelect(gEvent.where);
    IVar8 = _HiWord(gMenuChoice);
    if (IVar8 != 0) {
      err = DoMenuCommand(gMenuChoice);
      _UnloadSeg(DoMenuCommand);
    }
    break;
  case 2:
    _SystemClick(&gEvent,gEventWindow);
    break;
  case 3:
    if (gEventWindow == gPictWindow) {
      _DragWindow(gEventWindow,gEvent.where,&gDragRect);
    }
    else {
      pWVar5 = _FrontWindow();
      if (pWVar5 == gEventWindow) {
        _SetPort(&gEventWindow->port);
        _GlobalToLocal(&gEvent.where);
        gHitPart = _FindControl(gEvent.where,gEventWindow,&gHitControl);
        switch(gEventWindow->windowKind) {
        case kMacAPLSession:
          LVar2 = _GetWRefCon(gEventWindow);
          gCurTask = (short)LVar2;
          if (gHitPart == 0) {
            if ((gEvent.modifiers & shiftKey) == 0) {
              BVar6 = 0;
            }
            else {
              BVar6 = -1;
            }
            _TEClick(gEvent.where,BVar6,gTasks[gCurTask].te);
          }
          else {
            gScrollTE = gTasks[gCurTask].te;
            if (gHitPart == 0x81) {
              IVar8 = _GetControlValue(gHitControl);
              uVar7 = (undefined1)((ushort)IVar8 >> 8);
              uVar9 = (undefined1)IVar8;
              gHitPart = _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)0x0);
              if (gHitPart != 0) {
                if (gHitControl == gTasks[gCurTask].hScroll) {
                  IVar8 = _GetControlValue(gHitControl);
                  _TEScroll(CONCAT11(uVar7,uVar9) - IVar8,0,gTasks[gCurTask].te);
                }
                else {
                  uVar3 = 0;
                  uVar4 = 0;
                  IVar8 = _GetControlValue(gHitControl);
                  _TEScroll(CONCAT11(uVar3,uVar4),CONCAT11(uVar7,uVar9) - IVar8,gTasks[gCurTask].te)
                  ;
                }
              }
            }
            else if (gHitControl == gTasks[gCurTask].hScroll) {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_0001305a);
            }
            else {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_000131b8);
            }
          }
          break;
        case kMacAPLClipboard:
          if (gHitPart != 0) {
            gScrollTE = gClipTE;
            if (gHitPart == 0x81) {
              IVar8 = _GetControlValue(gHitControl);
              uVar7 = (undefined1)((ushort)IVar8 >> 8);
              uVar9 = (undefined1)IVar8;
              gHitPart = _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)0x0);
              if (gHitPart != 0) {
                if (gHitControl == gClipHScroll) {
                  IVar8 = _GetControlValue(gHitControl);
                  _TEScroll(CONCAT11(uVar7,uVar9) - IVar8,0,gClipTE);
                }
                else {
                  uVar3 = 0;
                  uVar4 = 0;
                  IVar8 = _GetControlValue(gHitControl);
                  _TEScroll(CONCAT11(uVar3,uVar4),CONCAT11(uVar7,uVar9) - IVar8,gClipTE);
                }
                if (gClipboardState == csPicture) {
                  UpdateClipboardWindow();
                }
              }
            }
            else if (gHitControl == gClipHScroll) {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_0001305a);
            }
            else {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_000131b8);
            }
          }
          break;
        case kMacAPLStateIndicator:
          if (gHitPart != 0) {
            if (gHitPart == 0x81) {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)0x0);
            }
            else {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_000132da);
            }
          }
          break;
        case kMacAPLReference:
          if (gHitPart != 0) {
            gScrollTE = gRefTE;
            if (gHitPart == 0x81) {
              IVar8 = _GetControlValue(gHitControl);
              uVar7 = (undefined1)((ushort)IVar8 >> 8);
              uVar9 = (undefined1)IVar8;
              gHitPart = _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)0x0);
              if (gHitPart != 0) {
                uVar3 = 0;
                uVar4 = 0;
                IVar8 = _GetControlValue(gHitControl);
                _TEScroll(CONCAT11(uVar3,uVar4),CONCAT11(uVar7,uVar9) - IVar8,gRefTE);
              }
            }
            else {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_000131b8);
            }
          }
          break;
        case kMacAPLFunctionEditor:
        case kMacAPLVariableEditor:
          if (gHitPart == 0) {
            if ((gEvent.modifiers & shiftKey) == 0) {
              BVar6 = 0;
            }
            else {
              BVar6 = -1;
            }
            _TEClick(gEvent.where,BVar6,gEdits[gCurEdit].te);
          }
          else {
            LVar2 = _GetWRefCon(gEventWindow);
            gCurEdit = (short)LVar2;
            gScrollTE = gEdits[gCurEdit].te;
            if (gHitPart == 0x81) {
              IVar8 = _GetControlValue(gHitControl);
              uVar7 = (undefined1)((ushort)IVar8 >> 8);
              uVar9 = (undefined1)IVar8;
              gHitPart = _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)0x0);
              if (gHitPart != 0) {
                if (gHitControl == gEdits[gCurEdit].hScroll) {
                  IVar8 = _GetControlValue(gHitControl);
                  _TEScroll(CONCAT11(uVar7,uVar9) - IVar8,0,gScrollTE);
                }
                else {
                  uVar3 = 0;
                  uVar4 = 0;
                  IVar8 = _GetControlValue(gHitControl);
                  _TEScroll(CONCAT11(uVar3,uVar4),CONCAT11(uVar7,uVar9) - IVar8,gScrollTE);
                  if (gEventWindow->windowKind == kMacAPLFunctionEditor) {
                    DrawFnLineNumbers(gScrollTE);
                  }
                }
              }
            }
            else if (gHitControl == gEdits[gCurEdit].hScroll) {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_0001305a);
            }
            else {
              _TrackControl(gHitControl,gEvent.where,(ControlActionUPP)&LAB_000131b8);
            }
          }
        }
      }
      else {
        _SelectWindow(gEventWindow);
      }
    }
    break;
  case 4:
    iVar1 = IsDoubleClick();
    if ((iVar1 == 0) || (iVar1 = ToggleZoom(), iVar1 == 0)) {
      _DragWindow(gEventWindow,gEvent.where,&gDragRect);
    }
    break;
  case 5:
    _SetPort(&gEventWindow->port);
    iVar1 = IsDoubleClick();
    if (((iVar1 == 0) || (iVar1 = ToggleZoom(), iVar1 == 0)) &&
       (LVar2 = _GrowWindow(gEventWindow,gEvent.where,&gGrowLimits), LVar2 != 0)) {
      RelayoutWindow(gEventWindow,LVar2);
    }
    break;
  case 6:
    BVar6 = _TrackGoAway(gEventWindow,gEvent.where);
    if (BVar6 != 0) {
      CloseFrontWindow();
    }
    break;
  case 7:
    BVar6 = _TrackBox(gEventWindow,gEvent.where,7);
    if (BVar6 != 0) {
      _ZoomWindow(gEventWindow,7,-1);
      RelayoutWindow(gEventWindow,0);
    }
    break;
  case 8:
    BVar6 = _TrackBox(gEventWindow,gEvent.where,8);
    if (BVar6 != 0) {
      _ZoomWindow(gEventWindow,8,-1);
      RelayoutWindow(gEventWindow,0);
    }
  }
  _BlockMove(&gEvent,&gPrevEvent,0x10);
  return err;
}


// ==== HScrollAction @ 00012f10  size 330  callers: 

/* TrackControl action proc, horizontal [high; A_core] */

void __consulair HScrollAction(ControlHandle control0,short w1)

{
  INTEGER IVar1;
  short sVar2;
  int newValue;
  int upFlag;
  int delta;
  ControlHandle controlArg;
  short partArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (w1 == 0x14) {
    delta = 7;
  }
  else if (w1 == 0x15) {
    delta = -7;
  }
  else if (w1 == 0x16) {
    delta = 0x8c;
  }
  else if (w1 == 0x17) {
    delta = -0x8c;
  }
  else {
    delta = 0;
  }
  IVar1 = _GetControlValue(control0);
  newValue = IVar1 - delta;
  IVar1 = _GetControlMaximum(control0);
  if (IVar1 < newValue) {
    sVar2 = _GetControlMaximum(control0);
    IVar1 = _GetControlValue(control0);
    delta = (int)(short)(IVar1 - sVar2);
    IVar1 = _GetControlMaximum(control0);
    newValue = (int)IVar1;
  }
  else {
    IVar1 = _GetControlMinimum(control0);
    if (newValue < IVar1) {
      sVar2 = _GetControlMinimum(control0);
      IVar1 = _GetControlValue(control0);
      delta = (int)(short)(IVar1 - sVar2);
      IVar1 = _GetControlMinimum(control0);
      newValue = (int)IVar1;
    }
  }
  if (delta != 0) {
    _TEScroll(delta._2_2_,0,gScrollTE);
    _SetControlValue(control0,newValue._2_2_);
    if (gEventWindow == gClipWindow) {
      UpdateClipboardWindow();
    }
  }
  return;
}


// ==== VScrollAction @ 00013070  size 328  callers: 

/* TrackControl action proc, vertical [high; A_core] */

void __consulair VScrollAction(ControlHandle control0,short w1)

{
  INTEGER IVar1;
  short sVar2;
  int newValue;
  int delta;
  ControlHandle controlArg;
  short partArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (w1 == 0x14) {
    delta = 0xc;
  }
  else if (w1 == 0x15) {
    delta = -0xc;
  }
  else if (w1 == 0x16) {
    delta = 0x78;
  }
  else if (w1 == 0x17) {
    delta = -0x78;
  }
  else {
    delta = 0;
  }
  IVar1 = _GetControlValue(control0);
  newValue = IVar1 - delta;
  IVar1 = _GetControlMaximum(control0);
  if (IVar1 < newValue) {
    sVar2 = _GetControlMaximum(control0);
    IVar1 = _GetControlValue(control0);
    delta = (int)(short)(IVar1 - sVar2);
    IVar1 = _GetControlMaximum(control0);
    newValue = (int)IVar1;
  }
  else {
    IVar1 = _GetControlMinimum(control0);
    if (newValue < IVar1) {
      sVar2 = _GetControlMinimum(control0);
      IVar1 = _GetControlValue(control0);
      delta = (int)(short)(IVar1 - sVar2);
      IVar1 = _GetControlMinimum(control0);
      newValue = (int)IVar1;
    }
  }
  if (delta != 0) {
    _TEScroll(0,delta._2_2_,gScrollTE);
    if (gEventWindow->windowKind == kMacAPLFunctionEditor) {
      DrawFnLineNumbers(gScrollTE);
    }
    _SetControlValue(control0,newValue._2_2_);
    if (gEventWindow == gClipWindow) {
      UpdateClipboardWindow();
    }
  }
  return;
}


// ==== ScrollStepAction @ 000131ce  size 268  callers: ScrollStepActionGlue

/* TrackControl action: inUpButton -1, inDownButton +1, inPageUp -10, inPageDown +10, clamped to
   min/max. Reached only through ScrollStepActionGlue (no reference found) */

void __consulair ScrollStepAction(ControlHandle control0,short w1)

{
  INTEGER IVar1;
  int newValue;
  int delta;
  ControlHandle controlArg;
  short partArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  if (w1 == 0x14) {
    delta = 1;
  }
  else if (w1 == 0x15) {
    delta = -1;
  }
  else if (w1 == 0x16) {
    delta = 10;
  }
  else if (w1 == 0x17) {
    delta = -10;
  }
  else {
    delta = 0;
  }
  IVar1 = _GetControlValue(control0);
  newValue = IVar1 - delta;
  IVar1 = _GetControlMaximum(control0);
  if (IVar1 < newValue) {
    _GetControlMaximum(control0);
    _GetControlValue(control0);
    IVar1 = _GetControlMaximum(control0);
    newValue = (int)IVar1;
  }
  else {
    IVar1 = _GetControlMinimum(control0);
    if (newValue < IVar1) {
      _GetControlMinimum(control0);
      _GetControlValue(control0);
      IVar1 = _GetControlMinimum(control0);
      newValue = (int)IVar1;
    }
  }
  _SetControlValue(control0,newValue._2_2_);
  return;
}


// ==== ScrollStepActionGlue @ 000132dc  size 20  callers: 

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Pascal actionProc glue (ControlHandle, part) -> ScrollStepAction; no reference found */

void ScrollStepActionGlue(void)

{
  short in_stack_00000000;
  ControlHandle in_stack_00000002;
  
  ScrollStepAction(in_stack_00000002,in_stack_00000000);
  return;
}


// ==== IsDoubleClick @ 000132f0  size 32  callers: DoMouseDown

/* when − prev.when ≤ DoubleTime [high; A_core] */

int __consulair IsDoubleClick(void)

{
  uint uVar1;
  undefined *frameMarker;
  
  uVar1 = DoubleTime;
  return (int)(short)((uint)(gEvent.when - gPrevEvent.when) <= uVar1);
}


// ==== SetWatchCursor @ 00013310  size 26  callers: CatenateAlongAxis,CloseWorkspace,CmdCopyObjects,CmdEditObject,CmdPrintObjects,CmdQuit,DyEqual,DyNotEqual,InitApplication,LoadWorkspaceFile,NewWorkspace,ObjToByteBool,ObjToInteger,ObjectListCommand,ScalarAnd,ScalarKernelGreater,ScalarKernelGreaterEq,ScalarKernelLess,ScalarKernelMultiply,ScalarLessEq,ScalarNand,ScalarNor,ScalarOr,SetWatchCursor

/* SetCursor(GetCursor(4)) [high; A_core] */

void __consulair SetWatchCursor(void)

{
  CursHandle ppCVar1;
  undefined *frameMarker;
  
  ppCVar1 = _GetCursor(4);
  _SetCursor(*ppCVar1);
  return;
}


// ==== DoKeyDown @ 0001332a  size 544  callers: DoOneEvent

/* MenuKey, or keymap and route by window kind [high; A_core] */

int __consulair DoKeyDown(void)

{
  WindowKind WVar1;
  byte c1;
  byte *pbVar2;
  bool bVar3;
  int extraout_D0;
  int extraout_D0_00;
  int extraout_D0_01;
  int iVar4;
  INTEGER IVar6;
  WindowPtr w;
  LONGINT LVar5;
  ushort uVar7;
  byte ch;
  APLError err;
  int refCon;
  WindowPtr front;
  undefined *frameMarker;
  
  LVar5 = gEvent.message;
  err = errNone;
  if ((gEvent.modifiers & cmdKey) != 0) {
    AdjustMenus();
    _UnloadSeg(AdjustMenus);
    gMenuChoice = _MenuKey((ushort)LVar5 & 0xff);
    IVar6 = _HiWord(gMenuChoice);
    if (IVar6 != 0) {
      err = DoMenuCommand(gMenuChoice);
      _UnloadSeg(DoMenuCommand);
    }
    return err;
  }
  c1 = gKeyMap[gEvent.message & 0xff];
  w = _FrontWindow();
  LVar5 = _GetWRefCon(w);
  WVar1 = w->windowKind;
  if (WVar1 == kMacAPLSession) {
    iVar4 = LMULS(LVar5,0x19a);
    if ((*(int *)(gTasks[0].wsName + iVar4 + -0x36) == 1) &&
       (iVar4 = LMULS(LVar5,0x19a), *(int *)(gTasks[0].wsName + iVar4 + 0x4c) < 0)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
      _SysBeep(1);
      return extraout_D0;
    }
    iVar4 = LMULS(LVar5,0x19a);
    CharQueueAppend(*(Handle *)(gTasks[0].wsName + iVar4 + -0x2e),c1);
  }
  else if (WVar1 == kMacAPLReference) {
    ReferenceFindKey((uint)c1);
    _UnloadSeg(ReferenceFindKey);
  }
  else {
    if (WVar1 == kMacAPLFunctionEditor) {
      uVar7 = (ushort)c1;
      iVar4 = LMULS(LVar5,0xd2);
      _TEKey(uVar7,*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar4));
      if (c1 == 0xd || c1 == 8) {
        iVar4 = LMULS(LVar5,0xd2);
        DrawFnLineNumbers(*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar4));
      }
      iVar4 = LMULS(LVar5,0xd2);
      pbVar2 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar4 + 0x1c);
      *pbVar2 = *pbVar2 | 0x80;
      return extraout_D0_00;
    }
    if (WVar1 == kMacAPLVariableEditor) {
      uVar7 = (ushort)c1;
      iVar4 = LMULS(LVar5,0xd2);
      _TEKey(uVar7,*(TEHandle *)((int)(&gEdits[0].windowRecord + 1) + iVar4));
      iVar4 = LMULS(LVar5,0xd2);
      pbVar2 = (byte *)((int)(&gEdits[0].windowRecord + 1) + iVar4 + 0x1c);
      *pbVar2 = *pbVar2 | 0x80;
      return extraout_D0_01;
    }
    _SysBeep(1);
  }
  return 0;
}


// ==== CharQueueAppend @ 0001354a  size 296  callers: CharQueueAppend,DoKeyDown,EditPaste,PutChar

/* Append a byte to a type-ahead or output queue [high; A_core] */

void __consulair CharQueueAppend(Handle h0,char c1)

{
  Handle h;
  Ptr pcVar1;
  Size SVar2;
  undefined *savedA5;
  undefined *frameMarker;
  
  SVar2 = _GetHandleSize(h0);
  if (SVar2 + -0x10 == *(int *)(*h0 + 0xc)) {
    _HLock(h0);
    h = (Handle)*h0;
    if (h[2] == (Ptr)0x0) {
      _HUnlock(h);
      SVar2 = _GetHandleSize(h0);
      _SetHandleSize(h0,SVar2 + 100);
    }
    else {
      _BlockMove(h[2] + (int)h + 0x10,h + 4,(SVar2 + -0x10) - (int)h[2]);
      h[3] = h[3] + -(int)h[2];
      if (100 < (int)h[2]) {
        _HUnlock(h0);
        SVar2 = _GetHandleSize(h0);
        _SetHandleSize(h0,(SVar2 - (int)h[2]) + 100);
      }
      h[2] = (Ptr)0x0;
    }
    _HUnlock(h0);
  }
  pcVar1 = *h0;
  *(int *)(pcVar1 + 8) = *(int *)(pcVar1 + 8) + 1;
  pcVar1[*(int *)(pcVar1 + 8) + 0xf] = c1;
  *(int *)(pcVar1 + 4) = *(int *)(pcVar1 + 4) + 1;
  return;
}


// ==== QuitApp @ 00013672  size 14  callers: QuitApp

/* JT43, then ExitToShell (also the resume proc) [high; A_core] */

void __consulair QuitApp(void)

{
  undefined *frameMarker;
  
  SetKey1TransFlag();
                    /* WARNING: Subroutine does not return */
  _ExitToShell();
}


// ==== SetKey1TransFlag @ 00013684  size 24  callers: CmdQuit,QuitApp,SetKey1TransFlag

/* byte (Key1Trans)+2 := $FF; called by QuitApp/CmdQuit before ExitToShell. ClearKey1TransFlag
   clears it on
    start-up, activate and every event. Key1Trans ($29E) is the keyboard translator: in ROM the
   write is ignored,
    with the System file's RAM translator it patches that code. Nothing in the release installs a
   translator, so it is
    presumably a flag of a separately supplied APL keyboard translator [open]. */

void __consulair SetKey1TransFlag(void)

{
  byte *pbVar1;
  undefined *frameMarker;
  
  pbVar1 = Key1Trans;
  pbVar1[2] = 0xff;
  return;
}


