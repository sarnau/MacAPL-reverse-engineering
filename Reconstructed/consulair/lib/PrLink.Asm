; PrLink.Asm - MacAPL 2.11 CODE 12: the Print Manager interface.
;
; A reconstruction from MacAPL's bytes for the Consulair Mac C 5.02 assembler (build.py
; assembles it and compares it with CODE 12). The code is Apple's old PrLink (the
; Print Manager glue of the 1984/85 Software Supplement, before PrintCalls.Rel): every
; entry point is the Pascal routine of Inside Macintosh, which loads PDEF n from the
; printer resource file and jumps to the routine at offset (low byte of D1) in it; the
; high word of D1 is the number of bytes of parameters to remove if there is no PDEF.
; The labels are those of the MacASM 1.2 example PrLink.Asm, which has the same code
; (see README.md).

ChooserBits	EQU	$946
PrintErr	EQU	$944
ResErr		EQU	$A60

	XDEF	PrOpenDoc
	XDEF	PrCloseDoc
	XDEF	PrOpenPage
	XDEF	PrClosePage
	XDEF	PrCfgDialog
	XDEF	PrintDefault
	XDEF	PrStlDialog
	XDEF	PrJobDialog
	XDEF	PrStlInit
	XDEF	PrJobInit
	XDEF	PrDlgMain
	XDEF	PrValidate
	XDEF	PrJobMerge
	XDEF	PrPicFile
	XDEF	PrDrvrOpen
	XDEF	PrDrvrClose
	XDEF	PrCtlCall
	XDEF	PrOpen
	XDEF	PrClose
	XDEF	PrError
	XDEF	PrSetError

	Module	'PrLink'

; the document and page calls: PDEF 0-3, by the low two bits of the job's bJDocLoop
PrOpenDoc
	MOVE.L	12(A7),A0		; hPrint
	MOVE.L	(A0),A0
	MOVEQ	#3,D0
	AND.B	68(A0),D0		; prJob.bJDocLoop
	MOVEQ	#-4,D1
	AND.B	D1,ChooserBits
	OR.B	D0,ChooserBits
	MOVE.L	#$C0000,D1
	BRA.S	Pr_1
PrCloseDoc
	MOVE.L	#$48004,D1
	BRA.S	Pr_1
PrOpenPage
	MOVE.L	#$80008,D1
	BRA.S	Pr_1
PrClosePage
	MOVE.L	#$4000C,D1
Pr_1	MOVEQ	#3,D0
	AND.B	ChooserBits,D0
	BRA.S	Pr_3
PrCfgDialog
	MOVE.L	#$8000,D1
	MOVEQ	#6,D0
	BRA.S	Pr_3
					; (no label in PrLink.Asm either: PDEF 7)
	MOVE.L	#$C8000,D1
	MOVEQ	#7,D0
	BRA.S	Pr_3

; the dialogs: PDEF 4
PrintDefault
	MOVE.L	#$48000,D1
	BRA.S	Pr_2
PrStlDialog
	MOVE.L	#$48004,D1
	BRA.S	Pr_2
PrJobDialog
	MOVE.L	#$48008,D1
	BRA.S	Pr_2
PrStlInit
	MOVE.L	#$4000C,D1
	BRA.S	Pr_2
PrJobInit
	MOVE.L	#$40010,D1
	BRA.S	Pr_2
PrDlgMain
	MOVE.L	#$88014,D1
	BRA.S	Pr_2
PrValidate
	MOVE.L	#$48018,D1
	BRA.S	Pr_2
PrJobMerge
	MOVE.L	#$8801C,D1
Pr_2	MOVEQ	#4,D0
	BRA.S	Pr_3

; spooled printing: PDEF 5
PrPicFile
	MOVE.L	#$148000,D1
	MOVEQ	#5,D0

; D0 = PDEF id, D1 = parameter bytes << 16 | routine offset (bit 15: unlock afterwards)
Pr_3	LEA	Pr_6(PC),A0
	MOVEM.L	D4/A3-A4,(A0)
	MOVE.L	D1,D4
	MOVE.L	(SP)+,A3		; the return address
	SUBQ.L	#4,A7
	MOVE.L	#$50444546,-(SP)	; 'PDEF'
	MOVE	D0,-(SP)
	DC.W	$A9A0			; _GetResource
	MOVE.L	(SP)+,D0
	BEQ.S	Pr_5
	MOVE.L	D0,A4
	BSET	#7,(A4)			; lock it
	MOVE.L	(A4),A0
	MOVEQ	#0,D0
	MOVE.B	D4,D0
	ADD.L	D0,A0
	MOVE.L	A0,-(SP)
	CLR.B	(A7)
	MOVE.L	(SP)+,A0
	JSR	(A0)
	TST	D4
	BPL.S	Pr_4
	BCLR	#7,(A4)
Pr_4	MOVE.L	A3,A1
	LEA	Pr_6(PC),A0
	MOVEM.L	(A0),D4/A3-A4
	JMP	(A1)
Pr_5	MOVE	#-192,PrintErr		; resNotFound
	SWAP	D4
	ADD	D4,A7			; drop the parameters
	BRA.S	Pr_4
Pr_6	DC.L	0,0,0			; saved D4/A3/A4

; the driver
PrDrvrOpen
	MOVEQ	#24,D0
Pr_7	CLR	-(SP)
	DBRA	D0,Pr_7
	LEA	Pr_9(PC),A0
	MOVE.L	A0,18(A7)		; ioNamePtr
	MOVE.L	A7,A0
	DC.W	$A000			; _Open
Pr_8	ADD	#50,A7
	MOVE	D0,PrintErr
	RTS
Pr_9	DC.W	$062E,$5072,$696E,$7420	; ".Print"
PrDrvrClose
	SUB	#50,A7
	MOVE.L	A7,A0
	MOVE	#-3,24(A0)		; ioRefNum
	DC.W	$A001			; _Close
	BRA.S	Pr_8
PrCtlCall
	MOVE.L	(SP)+,A0
	MOVE.L	(SP)+,A1
	MOVE.L	(SP)+,D0
	MOVE.L	(SP)+,D1
	MOVE	(SP)+,D2
	MOVE.L	A0,-(SP)
	SUB	#50,A7
	MOVE	D2,26(A7)		; csCode
	MOVE.L	D1,28(A7)		; csParam
	MOVE.L	D0,32(A7)
	MOVE.L	A1,36(A7)
	MOVE	#-3,24(A7)		; ioRefNum
	MOVE.L	A7,A0
	DC.W	$A004			; _Control
	BRA.S	Pr_8

; PrOpen / PrClose: open the driver; open or close the printer resource file (STR -8192)
PrOpen
	BSR.S	PrDrvrOpen
	BNE.S	Pr_11
	MOVEQ	#0,D1
	BRA.S	Pr_10
PrClose
	MOVEQ	#1,D1
Pr_10	SUBQ	#4,A7
	MOVE.L	#$53545220,-(SP)	; 'STR '
	MOVE	#$E000,-(SP)
	DC.W	$A9A0			; _GetResource
	MOVE.L	(SP)+,D0
	BEQ.S	Pr_14
	MOVE.L	D0,A1
	SUBQ	#2,A7
	BSET	#7,(A1)
	MOVE.L	(A1),-(SP)
	DC.W	$A997			; _OpenResFile
	MOVE	(SP)+,D0
	BCLR	#7,(A1)
	BSR.S	Pr_12
	TST	D1
	BEQ.S	Pr_11
	MOVE	D0,-(SP)
	DC.W	$A99A			; _CloseResFile
	BSR.S	Pr_12
Pr_11	RTS
Pr_12	MOVE	ResErr,PrintErr
	BEQ.S	Pr_13
	ADDQ	#4,A7			; an error: return from the caller
Pr_13	RTS
Pr_14	MOVE	#-192,PrintErr
	RTS

PrError
	MOVE	PrintErr,4(A7)
	RTS
PrSetError
	MOVE.L	(SP)+,A0
	MOVE	(SP)+,PrintErr
	JMP	(A0)

	END
