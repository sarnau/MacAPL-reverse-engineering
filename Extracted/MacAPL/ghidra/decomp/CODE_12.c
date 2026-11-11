// ==== PrOpenDoc @ 000c0000  size 30  callers: PrOpenDoc,PrOpenDocGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrOpenDoc(void)

{
  byte bVar1;
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar2;
  int *in_stack_0000000c;
  
  bVar1 = PrintVarsRest[0];
  PrintVarsRest[0] = bVar1 & 0xfc;
  bVar1 = PrintVarsRest[0];
  PrintVarsRest[0] = *(byte *)(*in_stack_0000000c + 0x44) & 3 | bVar1;
  bVar1 = PrintVarsRest[0];
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar2 = _GetResource(0x50444546,(ushort)(bVar1 & 3));
  if (ppcVar2 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar2 = *(byte *)ppcVar2 | 0x80;
    (*(code *)((uint)*ppcVar2 & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrCloseDoc @ 000c001e  size 8  callers: PrCloseDoc,PrCloseDocGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrCloseDoc(void)

{
  byte bVar1;
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar2;
  
  bVar1 = PrintVarsRest[0];
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar2 = _GetResource(0x50444546,(ushort)(bVar1 & 3));
  if (ppcVar2 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar2 = *(byte *)ppcVar2 | 0x80;
    (*(code *)((uint)(*ppcVar2 + 4) & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrOpenPage @ 000c0026  size 8  callers: PrOpenPage,PrOpenPageGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrOpenPage(void)

{
  byte bVar1;
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar2;
  
  bVar1 = PrintVarsRest[0];
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar2 = _GetResource(0x50444546,(ushort)(bVar1 & 3));
  if (ppcVar2 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar2 = *(byte *)ppcVar2 | 0x80;
    (*(code *)((uint)(*ppcVar2 + 8) & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrClosePage @ 000c002e  size 14  callers: PrClosePage,PrClosePageGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrClosePage(void)

{
  byte bVar1;
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar2;
  
  bVar1 = PrintVarsRest[0];
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar2 = _GetResource(0x50444546,(ushort)(bVar1 & 3));
  if (ppcVar2 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar2 = *(byte *)ppcVar2 | 0x80;
    (*(code *)((uint)(*ppcVar2 + 0xc) & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrintDefault @ 000c0050  size 8  callers: PrintDefault,PrintDefaultGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrintDefault(void)

{
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar1;
  
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar1 = _GetResource(0x50444546,4);
  if (ppcVar1 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar1 = *(byte *)ppcVar1 | 0x80;
    (*(code *)((uint)*ppcVar1 & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrStlDialog @ 000c0058  size 8  callers: PrStlDialog,PrStlDialogGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrStlDialog(void)

{
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar1;
  
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar1 = _GetResource(0x50444546,4);
  if (ppcVar1 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar1 = *(byte *)ppcVar1 | 0x80;
    (*(code *)((uint)(*ppcVar1 + 4) & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrJobDialog @ 000c0060  size 8  callers: PrJobDialog,PrJobDialogGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrJobDialog(void)

{
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar1;
  
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar1 = _GetResource(0x50444546,4);
  if (ppcVar1 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar1 = *(byte *)ppcVar1 | 0x80;
    (*(code *)((uint)(*ppcVar1 + 8) & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrValidate @ 000c0080  size 12  callers: PrValidate,PrValidateGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrValidate(void)

{
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar1;
  
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar1 = _GetResource(0x50444546,4);
  if (ppcVar1 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar1 = *(byte *)ppcVar1 | 0x80;
    (*(code *)((uint)(*ppcVar1 + 0x18) & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrPicFile @ 000c0092  size 90  callers: PrPicFile,PrPicFileGlue

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrPicFile(void)

{
  undefined4 in_D4;
  short extraout_D4w;
  undefined4 in_A3;
  code *extraout_A3;
  undefined4 in_A4;
  byte *extraout_A4;
  code *UNRECOVERED_JUMPTABLE;
  Handle ppcVar1;
  
  gPrPicFileSavedRegs._0_4_ = in_D4;
  gPrPicFileSavedRegs._4_4_ = in_A3;
  gPrPicFileSavedRegs._8_4_ = in_A4;
  ppcVar1 = _GetResource(0x50444546,5);
  if (ppcVar1 == (Handle)0x0) {
    PrintErr = resNotFound;
  }
  else {
    *(byte *)ppcVar1 = *(byte *)ppcVar1 | 0x80;
    (*(code *)((uint)*ppcVar1 & 0xffffff))();
    UNRECOVERED_JUMPTABLE = extraout_A3;
    if (extraout_D4w < 0) {
      *extraout_A4 = *extraout_A4 & 0x7f;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000c00de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(gPrPicFileSavedRegs._0_4_);
  return;
}


// ==== PrDrvrOpen @ 000c00f8  size 30  callers: PrOpen

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrDrvrOpen(void)

{
  undefined1 *puVar1;
  short sVar2;
  OSErr OVar3;
  undefined1 *puVar4;
  
  sVar2 = 0x18;
  puVar1 = (undefined1 *)register_SP;
  do {
    puVar4 = puVar1;
    *(undefined2 *)(puVar4 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar4 + -2;
  } while (sVar2 != -1);
  *(byte **)(puVar4 + 0x10) = strPrintDriver;
  *(undefined4 *)(puVar4 + -6) = 0xc010c;
  OVar3 = _PBOpenSync((ParmBlkPtr)(puVar4 + -2));
  PrintErr = OVar3;
  return;
}


// ==== PrOpen @ 000c015a  size 8  callers: CmdPageSetup,PrOpen,PrintBegin

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrOpen(void)

{
  INTEGER rn;
  short extraout_D1w;
  byte *extraout_A1;
  undefined1 in_ZF;
  Handle ppcVar1;
  
  PrDrvrOpen();
  if ((bool)in_ZF) {
    ppcVar1 = _GetResource(0x53545220,-0x2000);
    if (ppcVar1 == (Handle)0x0) {
      PrintErr = resNotFound;
      return;
    }
    *(byte *)ppcVar1 = *(byte *)ppcVar1 | 0x80;
    _OpenResFile((ConstStringPtr)*ppcVar1);
    *extraout_A1 = *extraout_A1 & 0x7f;
    PrSetErrFromResErr();
    if (extraout_D1w != 0) {
      _CloseResFile(rn);
      PrSetErrFromResErr();
    }
  }
  return;
}


// ==== PrClose @ 000c0162  size 60  callers: CmdPageSetup,PrClose,PrintBegin,PrintEnd,PrintEndPage,PrintStartPage

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/*  [high; E_ui] */

void __consulair PrClose(void)

{
  INTEGER rn;
  short extraout_D1w;
  byte *extraout_A1;
  Handle ppcVar1;
  
  ppcVar1 = _GetResource(0x53545220,-0x2000);
  if (ppcVar1 == (Handle)0x0) {
    PrintErr = resNotFound;
    return;
  }
  *(byte *)ppcVar1 = *(byte *)ppcVar1 | 0x80;
  _OpenResFile((ConstStringPtr)*ppcVar1);
  *extraout_A1 = *extraout_A1 & 0x7f;
  PrSetErrFromResErr();
  if (extraout_D1w != 0) {
    _CloseResFile(rn);
    PrSetErrFromResErr();
  }
  return;
}


// ==== PrSetErrFromResErr @ 000c0196  size 12  callers: PrClose

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* PrintErr := ResErr (after the Print Manager resource calls in PrClose) */

void __consulair PrSetErrFromResErr(void)

{
  OSErr OVar1;
  
  OVar1 = ResErr;
  PrintErr = OVar1;
  return;
}


