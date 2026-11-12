/* Glue.c - MacAPL 2.11 CODE 9: C-callable glue for the Toolbox [Pascal only] routines.

   A reconstruction from MacAPL's bytes, written for Consulair Mac C 5.02 (build.py
   compiles it and compares it with CODE 9). Arguments arrive in D0-D6, the
   Consulair convention; the glue pushes them as Pascal parameters and calls the
   package trap, or the Print Manager entry point in CODE 12 (PrLink.Asm here).

   Where each part has a counterpart on the Consulair disks (see README.md):
     GetIndString               IMLib ToolUtils.c has a C version; this one is assembler
     NumToString, StringToNum   IMLib Packages.Asm "Binary2Decimal" (StringToNum the
                                same; NumToString here does not save A0)
     SFGetFile, SFPutFile       Mac C 5.0 Standard Library stdfile.c, identical
     Pr...Glue                  none (IMLib 5.0 calls PrintCalls.Rel as pascal functions)
     TEFromScrap, TEToScrap     IMLib TECalls.c does the same through TEScrapHandle() etc.
     IUDateString, IUTimeString IMLib Packages.Asm "IntlTime" (IUTimeString here pushes
                                wantSeconds as a word, MOVE.W, not MOVE.B)
     L...                       Examples I LibList.c 1.0: same order and selectors;
                                Points and Cells here are passed by value and Booleans
                                as they are (LibList.c dereferences and normalises them)
*/

/* One module, no #Options M: MacAPL's CODE 9 has all 44 routines, though only 30 are
 * called from another segment; with a module per function the linker would leave the
 * uncalled ones out (link/README.md). */

#include "MacDefs.h"
#include "Memory.h"

/* PrLink's entry points (CODE 12) */
extern PrintDefault(), PrStlDialog(), PrJobDialog(), PrValidate(), PrPicFile(),
	PrOpenDoc(), PrOpenPage(), PrClosePage(), PrCloseDoc();

#define TEScrpLength	*((short *)0x0AB0)
#define TEScrpHandle	*((Handle *)0x0AB4)

/* GetIndString(theString D0, strListID D1, index D2) */
GetIndString()
{
	#asm
	MOVEM.L	D0-D2,-(SP)
	CLR.L	-(SP)
	MOVE.L	#$53545223,-(SP)	; 'STR#'
	MOVE.W	D1,-(SP)
	DC.W	$A9A0			; _GetResource
	MOVE.L	(SP)+,A2
	MOVEM.L	(SP)+,D0-D2
	MOVE.L	(A2),A2
	CMP.W	(A2)+,D2		; index > count: leave theString alone
	BGT.S	@3
	MOVEQ	#0,D3
@1:	MOVE.B	(A2),D3
	SUBQ.W	#1,D2
	BEQ.S	@2
	ADDA.L	D3,A2
	ADDQ.L	#1,A2
	BRA.S	@1
@2:	MOVE.L	D0,A1
	MOVE.L	A2,A0
	MOVE.L	D3,D0
	ADDQ.L	#1,D0
	DC.W	$A02E			; _BlockMove
@3:
	#endasm
}

/* NumToString(theNum D0, theString D1) */
NumToString()
{
	#asm
	MOVE.L	D1,A0
	MOVE	#0,-(SP)
	DC.W	$A9EE			; _Pack7
	#endasm
}

/* StringToNum(theString D0, theNum D1) */
StringToNum()
{
	#asm
	MOVE.L	D1,-(SP)
	MOVE.L	D0,A0
	MOVE	#1,-(SP)
	DC.W	$A9EE			; _Pack7
	MOVE.L	(SP)+,A0
	MOVE.L	D0,(A0)
	#endasm
}

/* SFGetFile(where, prompt, fileFilter, numTypes, typeList, dlgHook, reply) */
SFGetFile()
{
	#asm
	MOVE.L	D0,A0
	MOVE.L	(A0),-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	D3,-(SP)
	MOVE.L	D4,-(SP)
	MOVE.L	D5,-(SP)
	MOVE.L	D6,-(SP)
	MOVE	#2,-(SP)
	DC.W	$A9EA			; _Pack3
	#endasm
}

/* SFPutFile(where, prompt, origName, dlgHook, reply) */
SFPutFile()
{
	#asm
	MOVE.L	D0,A0
	MOVE.L	(A0),-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.L	D4,-(SP)
	MOVE	#1,-(SP)
	DC.W	$A9EA			; _Pack3
	#endasm
}

/* the Print Manager, through PrLink (CODE 12). The names are C_ + PrLink's: MacAPL's
 * jump table orders each segment's entries by the linker's hash of their names
 * (link/README.md), and the seven of these that have entries land in their slots only
 * as C_PrOpenDoc, C_PrJobDialog, C_PrPicFile, C_PrClosePage, C_PrStlDialog,
 * C_PrCloseDoc and C_PrOpenPage; no other prefix or suffix tried fits all seven. The
 * other 23 CODE 9 entries, the plain Toolbox names, are in hash order as they are. */
C_PrintDefault()
{
	#asm
	MOVE.L	D0,-(SP)
	JSR	PrintDefault
	#endasm
}

C_PrStlDialog()
{
	#asm
	CLR.B	-(SP)
	MOVE.L	D0,-(SP)
	JSR	PrStlDialog
	MOVE.B	(SP)+,D0
	#endasm
}

C_PrJobDialog()
{
	#asm
	CLR.B	-(SP)
	MOVE.L	D0,-(SP)
	JSR	PrJobDialog
	MOVE.B	(SP)+,D0
	#endasm
}

C_PrValidate()
{
	#asm
	CLR.B	-(SP)
	MOVE.L	D0,-(SP)
	JSR	PrValidate
	MOVE.B	(SP)+,D0
	#endasm
}

C_PrPicFile()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.L	D4,-(SP)
	JSR	PrPicFile
	#endasm
}

C_PrOpenDoc()
{
	#asm
	CLR.L	-(SP)
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	JSR	PrOpenDoc
	MOVE.L	(SP)+,A0
	#endasm
}

C_PrOpenPage()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	JSR	PrOpenPage
	#endasm
}

C_PrClosePage()
{
	#asm
	MOVE.L	D0,-(SP)
	JSR	PrClosePage
	#endasm
}

C_PrCloseDoc()
{
	#asm
	MOVE.L	D0,-(SP)
	JSR	PrCloseDoc
	#endasm
}

/* TextEdit scrap: TEScrpHandle <- desk scrap, and back */
TEFromScrap()
{
	long length, offset;

	length = GetScrap(TEScrpHandle, 'TEXT', &offset);
	TEScrpLength = (length >= 0) ? length : 0;
}

TEToScrap()
{
	long length;

	HLock(TEScrpHandle);
	length = PutScrap((long) TEScrpLength, 'TEXT', *TEScrpHandle);
	HUnlock(TEScrpHandle);
}

/* IUDateString(dateTime D0, form D1, theString D2) */
IUDateString()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE	#0,-(SP)
	DC.W	$A9ED			; _Pack6
	#endasm
}

/* IUTimeString(dateTime D0, wantSeconds D1, theString D2) */
IUTimeString()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE	#2,-(SP)
	DC.W	$A9ED			; _Pack6
	#endasm
}

/* the List Manager (Pack0, $A9E7) */
LNew()		/* rView, dataBounds, cSize, theProc, theWindow, drawIt, hasGrow; scrollHoriz, scrollVert on the stack */
{
	#asm
	MOVE.L	(SP)+,A2
	MOVE.L	(SP)+,A0
	MOVE.L	(SP)+,A1
	MOVE.L	A2,-(SP)
	CLR.L	-(SP)
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	D3,-(SP)
	MOVE.L	D4,-(SP)
	MOVE.W	D5,-(SP)
	MOVE.W	D6,-(SP)
	MOVE.W	A0,-(SP)
	MOVE.W	A1,-(SP)
	MOVE.W	#68,-(SP)
	DC.W	$A9E7
	MOVE.L	(SP)+,A0
	#endasm
}

LDispose()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.W	#40,-(SP)
	DC.W	$A9E7
	#endasm
}

LAddColumn()
{
	#asm
	CLR.W	-(SP)
	MOVE.W	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#4,-(SP)
	DC.W	$A9E7
	MOVE.W	(SP)+,D0
	#endasm
}

LAddRow()
{
	#asm
	CLR.W	-(SP)
	MOVE.W	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#8,-(SP)
	DC.W	$A9E7
	MOVE.W	(SP)+,D0
	#endasm
}

LDelColumn()
{
	#asm
	MOVE.W	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#32,-(SP)
	DC.W	$A9E7
	#endasm
}

LDelRow()
{
	#asm
	MOVE.W	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#36,-(SP)
	DC.W	$A9E7
	#endasm
}

LAddToCell()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.W	#12,-(SP)
	DC.W	$A9E7
	#endasm
}

LClrCell()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.W	#28,-(SP)
	DC.W	$A9E7
	#endasm
}

LGetCell()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.W	#56,-(SP)
	DC.W	$A9E7
	#endasm
}

LSetCell()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.W	#88,-(SP)
	DC.W	$A9E7
	#endasm
}

LCellSize()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.W	#20,-(SP)
	DC.W	$A9E7
	#endasm
}

LGetSelect()
{
	#asm
	CLR.W	-(SP)
	MOVE.W	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#60,-(SP)
	DC.W	$A9E7
	MOVE.W	(SP)+,D0
	#endasm
}

LSetSelect()
{
	#asm
	MOVE.W	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#92,-(SP)
	DC.W	$A9E7
	#endasm
}

LClick()
{
	#asm
	CLR.W	-(SP)
	MOVE.L	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#24,-(SP)
	DC.W	$A9E7
	MOVE.W	(SP)+,D0
	#endasm
}

LLastClick()
{
	#asm
	CLR.L	-(SP)
	MOVE.L	D0,-(SP)
	MOVE.W	#64,-(SP)
	DC.W	$A9E7
	MOVE.L	(SP)+,D0
	#endasm
}

LFind()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.W	#52,-(SP)
	DC.W	$A9E7
	#endasm
}

LNextCell()
{
	#asm
	CLR.W	-(SP)
	MOVE.W	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.W	#72,-(SP)
	DC.W	$A9E7
	MOVE.W	(SP)+,D0
	#endasm
}

LRect()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#76,-(SP)
	DC.W	$A9E7
	#endasm
}

LSearch()
{
	#asm
	CLR.W	-(SP)
	MOVE.L	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.L	D3,-(SP)
	MOVE.L	D4,-(SP)
	MOVE.W	#84,-(SP)
	DC.W	$A9E7
	MOVE.W	(SP)+,D0
	#endasm
}

LSize()
{
	#asm
	MOVE.W	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#96,-(SP)
	DC.W	$A9E7
	#endasm
}

LDraw()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.W	#48,-(SP)
	DC.W	$A9E7
	#endasm
}

LDoDraw()
{
	#asm
	MOVE.W	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.W	#44,-(SP)
	DC.W	$A9E7
	#endasm
}

LScroll()
{
	#asm
	MOVE.W	D0,-(SP)
	MOVE.W	D1,-(SP)
	MOVE.L	D2,-(SP)
	MOVE.W	#80,-(SP)
	DC.W	$A9E7
	#endasm
}

LAutoScroll()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.W	#16,-(SP)
	DC.W	$A9E7
	#endasm
}

LUpdate()
{
	#asm
	MOVE.L	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.W	#100,-(SP)
	DC.W	$A9E7
	#endasm
}

LActivate()
{
	#asm
	MOVE.W	D0,-(SP)
	MOVE.L	D1,-(SP)
	MOVE.W	#0,-(SP)
	DC.W	$A9E7
	#endasm
}
