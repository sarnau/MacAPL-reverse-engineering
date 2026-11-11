// ==== GetIndString @ 00090000  size 54  callers: CloseEditWindow,CmdEditObject,GetIndString,ObjectListCommand,ReportAPLError

/*  [high; E_ui] */

void __consulair GetIndString(void)

{
  void *in_D0;
  INTEGER in_D1w;
  short in_D2w;
  byte *src;
  Handle local_10;
  
  local_10 = _GetResource(0x53545223,in_D1w);
  src = (byte *)((int)*local_10 + 2);
  if (in_D2w <= *(short *)*local_10) {
    while( true ) {
      in_D2w = in_D2w + -1;
      if (in_D2w == 0) break;
      src = src + *src + 1;
    }
    _BlockMove(src,in_D0,*src + 1);
  }
  return;
}


// ==== NumToString @ 00090036  size 10  callers: CloseEditWindow,CmdPrintObjects,DisplayValue,DoMenuCommand,DrawFnLineNumbers,NumToString,PrintStartPage,QuadSI_Get,ReportAPLError

/*  [high; E_ui] */

void __consulair NumToString(void)

{
  _Pack7(0);
  return;
}


// ==== StringToNum @ 00090040  size 16  callers: ParseNumericLiteral,StringToNum

/*  [high; E_ui] */

void __consulair StringToNum(void)

{
  undefined4 uVar1;
  undefined4 in_D1;
  undefined2 local_4;
  
  local_4 = (undefined2)((uint)in_D1 >> 0x10);
  uVar1 = _Pack7();
  *(undefined4 *)CONCAT22(1,local_4) = uVar1;
  return;
}


// ==== SFGetFile @ 00090050  size 24  callers: CmdCopyObjects,MenuOpenWorkspace,OpenReferenceWindow,QuadLoadCommon,SFGetFile

/* Consulair Mac C library module SFGETFILE
   (Standard Library.Rel, 24 bytes) */

void __consulair SFGetFile(void)

{
  undefined4 *in_D0;
  
  _Pack3(2,*in_D0);
  return;
}


// ==== SFPutFile @ 00090068  size 20  callers: SFPutFile

/* Consulair Mac C library module SFPUTFILE
   (Standard Library.Rel, 20 bytes) */

void __consulair SFPutFile(void)

{
  undefined4 *in_D0;
  
  _Pack3(1,*in_D0);
  return;
}


// ==== PrintDefaultGlue @ 0009007c  size 8  callers: 

/*  [high; E_ui] */

void __consulair PrintDefaultGlue(void)

{
  PrintDefault();
  return;
}


// ==== PrStlDialogGlue @ 00090084  size 12  callers: CmdPageSetup,PrStlDialogGlue

/*  [high; E_ui] */

void __consulair PrStlDialogGlue(void)

{
  PrStlDialog();
  return;
}


// ==== PrJobDialogGlue @ 00090090  size 12  callers: PrJobDialogGlue,PrintBegin

/*  [high; E_ui] */

int __consulair PrJobDialogGlue(void)

{
  undefined4 in_D0;
  undefined4 extraout_D0;
  undefined1 local_6;
  
  PrJobDialog();
  local_6 = (undefined1)((uint)in_D0 >> 0x18);
  return CONCAT31((int3)((uint)extraout_D0 >> 8),local_6);
}


// ==== PrValidateGlue @ 0009009c  size 12  callers: 

/*  [high; E_ui] */

undefined1 __consulair PrValidateGlue(undefined4 param_1)

{
  undefined1 local_6;
  
  PrValidate();
  local_6 = (undefined1)((uint)param_1 >> 0x18);
  return local_6;
}


// ==== PrPicFileGlue @ 000900a8  size 16  callers: PrPicFileGlue,PrintEnd

/*  [high; E_ui] */

void __consulair PrPicFileGlue(void)

{
  PrPicFile();
  return;
}


// ==== PrOpenDocGlue @ 000900b8  size 16  callers: PrOpenDocGlue,PrintBegin

/*  [high; E_ui] */

void __consulair PrOpenDocGlue(void)

{
  PrOpenDoc();
  return;
}


// ==== PrOpenPageGlue @ 000900c8  size 10  callers: PrOpenPageGlue,PrintStartPage

/*  [high; E_ui] */

void __consulair PrOpenPageGlue(void)

{
  PrOpenPage();
  return;
}


// ==== PrClosePageGlue @ 000900d2  size 8  callers: PrClosePageGlue,PrintEndPage,PrintStartPage

/*  [high; E_ui] */

void __consulair PrClosePageGlue(void)

{
  PrClosePage();
  return;
}


// ==== PrCloseDocGlue @ 000900da  size 8  callers: PrCloseDocGlue,PrintBegin,PrintEnd,PrintEndPage,PrintStartPage

/*  [high; E_ui] */

void __consulair PrCloseDocGlue(void)

{
  PrCloseDoc();
  return;
}


// ==== TEFromScrapGlue @ 000900e2  size 54  callers: EditPaste,QuadCLIPBOARD_Get,TEFromScrapGlue,UpdateClipboardWindow

/*  [high; E_ui] */

void __consulair TEFromScrapGlue(void)

{
  Handle h;
  short sVar1;
  LONGINT local_40;
  LONGINT aLStack_14 [3];
  undefined *frameMarker;
  
  frameMarker = (undefined *)(aLStack_14 + 4);
  h = TEScrpHandle;
  local_40 = _GetScrap(h,0x54455854,aLStack_14);
  if (local_40 < 0) {
    sVar1 = 0;
  }
  else {
    sVar1 = (short)local_40;
  }
  TEScrpLength = sVar1;
  return;
}


// ==== TEToScrapGlue @ 00090118  size 54  callers: CmdQuit,DoMenuCommand,ExportScrap

/*  [high; E_ui] */

void __consulair TEToScrapGlue(void)

{
  short sVar1;
  Handle ppcVar2;
  undefined *frameMarker;
  
  ppcVar2 = TEScrpHandle;
  _HLock(ppcVar2);
  sVar1 = TEScrpLength;
  ppcVar2 = TEScrpHandle;
  _PutScrap((int)sVar1,0x54455854,*ppcVar2);
  ppcVar2 = TEScrpHandle;
  _HUnlock(ppcVar2);
  return;
}


// ==== IUDateStringGlue @ 0009014e  size 14  callers: FormatDateTime,IUDateStringGlue

/*  [high; E_ui] */

void __consulair IUDateStringGlue(void)

{
  _Pack6(0);
  return;
}


// ==== IUTimeStringGlue @ 0009015c  size 14  callers: FormatDateTime,IUTimeStringGlue

/*  [high; E_ui] */

void __consulair IUTimeStringGlue(void)

{
  _Pack6(2);
  return;
}


// ==== LNewGlue @ 0009016a  size 38  callers: CmdCopyObjects,CmdEditObject,CmdPrintObjects,LNewGlue,ObjectListCommand

/*  [high; E_ui] */

void __consulair LNewGlue(void)

{
  _Pack0(0x44);
  return;
}


// ==== LDisposeGlue @ 00090190  size 10  callers: CmdCopyObjects,CmdEditObject,CmdPrintObjects,LDisposeGlue,ObjectListCommand

/*  [high; E_ui] */

void __consulair LDisposeGlue(void)

{
  _Pack0(0x28);
  return;
}


// ==== LAddColumnGlue @ 0009019a  size 18  callers: 

/* List Manager glue: LAddColumn(count D0, colNum D1, lHandle D2) via Pack0 selector 4; returns the
   column.
    Unreferenced. */

undefined2 LAddColumnGlue(void)

{
  __m68k_trap(0xa9e7);
  return 4;
}


// ==== LAddRowGlue @ 000901ac  size 18  callers: CmdCopyObjects,FillObjectList,LAddRowGlue

/*  [high; E_ui] */

void __consulair LAddRowGlue(void)

{
  _Pack0(8,0);
  return;
}


// ==== LDelColumnGlue @ 000901be  size 14  callers: 

/*  [high; E_ui] */

void __consulair LDelColumnGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LDelRowGlue @ 000901cc  size 14  callers: CmdCopyObjects,CmdEditObject,CmdPrintObjects,FillObjectList,LDelRowGlue,ObjectListCommand

/*  [high; E_ui] */

void __consulair LDelRowGlue(void)

{
  _Pack0(0x24);
  return;
}


// ==== LAddToCellGlue @ 000901da  size 16  callers: CmdCopyObjects,FillObjectList,LAddToCellGlue

/*  [high; E_ui] */

void __consulair LAddToCellGlue(void)

{
  _Pack0(0xc);
  return;
}


// ==== LClrCellGlue @ 000901ea  size 12  callers: 

/*  [high; E_ui] */

void __consulair LClrCellGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LGetCellGlue @ 000901f6  size 16  callers: CmdCopyObjects,CmdEditObject,LGetCellGlue

/*  [high; E_ui] */

void __consulair LGetCellGlue(void)

{
  _Pack0(0x38);
  return;
}


// ==== LSetCellGlue @ 00090206  size 16  callers: 

/*  [high; E_ui] */

void __consulair LSetCellGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LCellSizeGlue @ 00090216  size 12  callers: 

/*  [high; E_ui] */

void __consulair LCellSizeGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LGetSelectGlue @ 00090222  size 18  callers: CmdCopyObjects,CmdEditObject,CmdPrintObjects,EditObjectDlgFilter,LGetSelectGlue,ListHasSelection,ObjectListCommand

/*  [high; E_ui] */

short __consulair LGetSelectGlue(void)

{
  _Pack0(0);
  return 0x3c;
}


// ==== LSetSelectGlue @ 00090234  size 14  callers: CmdEditObject,EditObjectDlgFilter,LSetSelectGlue

/*  [high; E_ui] */

void __consulair LSetSelectGlue(void)

{
  _Pack0(0x5c);
  return;
}


// ==== LClickGlue @ 00090242  size 18  callers: CopyObjectsDlgFilter,EditObjectDlgFilter,LClickGlue,ListDialogFilter,ObjectListDlgFilter

/*  [high; E_ui] */

short __consulair LClickGlue(void)

{
  _Pack0(0);
  return 0x18;
}


// ==== LLastClickGlue @ 00090254  size 14  callers: 

/*  [high; E_ui] */

undefined4 __consulair LLastClickGlue(undefined4 param_1)

{
  undefined2 local_8;
  
  local_8 = (undefined2)((uint)param_1 >> 0x10);
  __m68k_trap(0xa9e7);
  return CONCAT22(0x40,local_8);
}


// ==== LFindGlue @ 00090262  size 16  callers: CmdPrintObjects,LFindGlue,ObjectListCommand

/*  [high; E_ui] */

void __consulair LFindGlue(void)

{
  _Pack0(0x34);
  return;
}


// ==== LNextCellGlue @ 00090272  size 20  callers: CmdPrintObjects,LNextCellGlue,ObjectListCommand

/*  [high; E_ui] */

short __consulair LNextCellGlue(void)

{
  _Pack0(0);
  return 0x48;
}


// ==== LRectGlue @ 00090286  size 14  callers: 

/*  [high; E_ui] */

void __consulair LRectGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LSearchGlue @ 00090294  size 22  callers: 

/*  [high; E_ui] */

undefined4 __consulair LSearchGlue(void)

{
  __m68k_trap(0xa9e7);
  return 0x54;
}


// ==== LSizeGlue @ 000902aa  size 14  callers: 

/*  [high; E_ui] */

void __consulair LSizeGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LDrawGlue @ 000902b8  size 12  callers: CmdCopyObjects,CmdEditObject,CmdPrintObjects,LDrawGlue,ObjectListCommand

/*  [high; E_ui] */

void __consulair LDrawGlue(void)

{
  _Pack0(0x30);
  return;
}


// ==== LDoDrawGlue @ 000902c4  size 12  callers: CmdCopyObjects,CmdEditObject,CmdPrintObjects,LDoDrawGlue,ObjectListCommand

/*  [high; E_ui] */

void __consulair LDoDrawGlue(void)

{
  _Pack0(0x2c);
  return;
}


// ==== LScrollGlue @ 000902d0  size 14  callers: 

/*  [high; E_ui] */

void __consulair LScrollGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LAutoScrollGlue @ 000902de  size 10  callers: 

/*  [high; E_ui] */

void __consulair LAutoScrollGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


// ==== LUpdateGlue @ 000902e8  size 12  callers: CmdCopyObjects,CmdEditObject,CmdPrintObjects,LUpdateGlue,ObjectListCommand

/*  [high; E_ui] */

void __consulair LUpdateGlue(void)

{
  _Pack0(100);
  return;
}


// ==== LActivateGlue @ 000902f4  size 12  callers: 

/*  [high; E_ui] */

void __consulair LActivateGlue(void)

{
  __m68k_trap(0xa9e7);
  return;
}


