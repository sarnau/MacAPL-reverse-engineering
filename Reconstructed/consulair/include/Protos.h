/* Protos.h - the result type of every function of MacAPL, K&R style, by segment (the
 * order of the definitions in Reconstructed/consulair/CODEnn.c). MacAPL.h includes it.
 *
 * Only the result type matters to Consulair: the arguments go in D0, D1, ... whatever
 * is declared. void and long compile the same at a call; char and short don't (the
 * caller extends D0), and a pointer type must match where the result is assigned. A
 * declaration that differs from the definition in the same file is an error
 * ("Identifier Type does not Match Previous Decl or Use").
 */
#ifndef ProtosLoaded
#define ProtosLoaded

/* CODE 1 */
extern void BeepEvery64Seconds();
extern void SetSwitcherBackground();
/* main */
extern void InterpStep();
extern long HasLeftOperand();
extern long CollectIndexList();
extern long DoOneEvent();
extern long DoMouseDown();
extern void HScrollAction();
extern void VScrollAction();
extern void ScrollStepAction();
extern long IsDoubleClick();
extern void SetWatchCursor();
extern long DoKeyDown();
extern void CharQueueAppend();
extern void QuitApp();
extern void SetKey1TransFlag();

/* CODE 2 */
/* ReturnZeroPascalGlue: pascal; only its address is used (CODE 2) */
extern int ReturnZero();
extern void ExportScrap();
extern void AdjustMenus();

/* CODE 3 */
extern void DoUpdate();
extern void DoDiskEvent();
extern void DoDriverEvent();
extern void TEShowCaret();

/* CODE 4 */
extern long DoMenuCommand();
extern void RelayoutWindow();
extern void PlaceVScrollBar();
extern void PlaceHScrollBar();
extern long ToggleZoom();
extern void DrawFnLineNumbers();
extern void RectMinusScrollBars();
extern void NewWindowTE();
extern void ResizeTE();
extern void ReportAPLError();
extern void ShowErrorAlert();
extern void ClearKey1TransFlag();
extern void ActivateWindow();
extern void DeactivateWindow();
extern long CStrLen();
/* ToUpperASCII: char in CODE 4; CODE 5, its one caller, calls it undeclared (as int:
 * a char declaration there adds ext.w/ext.l and differs), so it is not declared here */

/* CODE 5 */
extern long InputAvailable();
extern long GetInputChar();
extern void FlushSessionOutput();
extern long TECurrentColumn();
extern long SessionPutChar();
extern int PutChars();
extern long NewValue();
extern long NewWorkspaceTask();
extern long DisposeValue();
extern long DisposeIfTemp();
extern long ValueCount();
extern long ElementPtr();
extern long GetBit();
extern int SetBit();
extern long SetValueCount();
extern long AppendData();
extern long PushValue();
extern long PopValue();
extern long PopAndDispose();
extern long PeekValue();
extern long PushExec();
extern long PopExec();
extern long PeekExec();
extern long PokeExec();
extern long SymTabSearch();
extern long LookupName();
extern long DefineName();
extern long RemoveName();

/* CODE 6 */
extern long CloseFrontWindow();
extern long CloseWorkspace();
extern long CloseEditWindow();

/* CODE 7 */
extern short FontLineHeight();
extern short FontCharWidth();
extern long PrinterToPoints();
extern long PrintBegin();
extern long PrintEnd();
extern long PrintStartPage();
extern long PrintEndPage();
extern long PrintNewLine();
extern long PrintChar();
extern long PrintBuffer();
extern long PrintPicture();
extern long CmdPrintText();
extern long CmdPrintObjects();
extern long ListDialogFilter();

/* CODE 8 */
extern long SelectScalarKernel();
extern long CallMonadicPrim();
extern long CallDyadicPrim();
extern long ScalarDyadic();
extern long CallMonadicOperator();
extern long CallProduct();
extern long CallSystemName();

/* CODE 10 */
extern void InitApplication();

/* CODE 11 */
extern long FormatDateTime();
extern long ListHasSelection();
extern long CmdPageSetup();
extern long CmdPageFormat();
extern long CmdQuit();

/* CODE 13 */
extern long EditUndo();
extern long EditCut();
extern void EditCopy();
extern long EditPaste();
extern void EditClear();
extern void ShowClipboard();
extern void HideClipboard();
extern void UpdateClipboardWindow();

/* CODE 14 */
extern void ShowSIWindow();
extern void UpdateSIWindow();
extern void HideSIWindow();
extern void CmdLockObjects();
extern void CmdExpungeObjects();
extern void CmdHideObjects();
extern long CmdEditObject();
extern long EditObjectDlgFilter();
extern long OpenEditWindow();
extern long CmdCopyObjects();
extern long CopyObjectsDlgFilter();
extern long FillObjectList();
extern long ObjectListCommand();
extern long ObjectListDlgFilter();

/* CODE 15 */
extern void PrintInputPrompt();
extern long ReadLineChar();

/* CODE 16 */
extern long ObjDeepCopy();
extern long ObjCopyIntoVar();
extern long ObjToChar();
extern long ObjToInteger();
extern long ObjToFloatInPlace();
extern long ObjToByteBool();
extern long TokenizeLine();
extern long ParseNumericLiteral();
extern long ObjToNested();
extern long ObjToSymbolTable();
extern long ObjToFunction();
extern long ObjToWorkspace();
extern long ObjToValueStack();
extern long ObjToExecStack();
extern long ObjToPict();
extern long IsValidAPLName();
extern long ByteBoolToIntInPlace();
extern long ByteBoolToFloatInPlace();
extern long IntToFloatInPlace();
extern long TextToCharMatrix();
extern long ObjToPictureBitmap();
extern long ObjToPackedBool();
extern long PackedBoolToIntInPlace();
extern long PackedBoolToFloatInPlace();

/* CODE 17 */
extern long PrimDyadicDeal();
extern long PrimDecode();
extern long PrimEncode();
extern long StubNotAvailable1();
extern long StubNotAvailable2();
extern long PrimDyadicRotate();
extern long PrimDyadicRotateFirst();
extern long PrimMonadicFormat();
extern long PrimMonadicIota();
extern long PrimDomino();
extern long PrimRavel();
extern long PrimReverse();
extern long PrimReverseFirst();
extern long BitmapFlipVertical();
extern long PrimExecute();
extern long PrimMonadicTranspose();
extern long PrimDyadicTranspose();
extern long PrimToPicture();

/* CODE 18 */
extern long IntFactorial();
extern long DyBinomialInt();
extern long DyLogarithm();
extern long DyMaximum();
extern long DyMinimum();
extern long DyResidue();
extern long DyPower();

/* CODE 19 */
extern long MonMagnitude();
extern long MonCeiling();
extern long MonNaturalLog();
extern long MonExponential();
extern long MonFactorial();
extern long MonFloor();
extern long MonConjugateIdentity();
extern long MonNegate();
extern long MonPiTimes();
extern long MonReciprocal();
extern long MonRoll();
extern long MonSignum();

/* CODE 20 */
extern long ScalarAnd();
extern long ScalarLessEq();
extern long ScalarNand();
extern long ScalarNor();
extern long ScalarOr();
extern long PrimMonadicNot();

/* CODE 21 */
extern long PrimIndex();
extern long AssignName();
extern long AssignIndexed();
extern long BuildIndexList_Dead();
extern long PrimBranch();
extern long NakedBranchUnwind();
extern long StubNotAvailable3();
extern long StubNotAvailable4();

/* CODE 22 */
extern long CompileFunctionText();
extern long SysFX();
extern long SysNC();
extern long SysEDIT();
extern long SysDUMP();
extern long SysMAC();
extern long SysDL();
extern long SysRESET();
extern long SysSTOP();
extern long SysTRACE();
extern long SysLOCK();
extern long SysHIDE();
extern long SysEX();
extern long SysCR();
extern long SysVR();
extern long SysNL();
extern long NLCollectFromSymtab();
extern long SysSVO();
extern long SysSVC();
extern long SysSVR();
extern long SysSVQ();

/* CODE 23 */
extern long QuadIO_Get();
extern long QuadIO_Set();
extern long QuadTS_Get();
extern long QuadTS_Set();
extern long QuadCT_Get();
extern long QuadCT_Set();
extern long QuadDM_Get();
extern long QuadDM_Set();
extern long QuadPP_Get();
extern long QuadPP_Set();
extern long QuadUL_Get();
extern long QuadUL_Set();
extern long QuadWA_Get();
extern long QuadWA_Set();
extern long QuadSI_Get();
extern long QuadSI_Set();
extern long QuadQuad_Get();
extern long QuadQuad_Set();
extern long QuadQuoteQuad_Get();
extern long QuadQuoteQuad_Set();
extern long QuadALX_Get();
extern long QuadALX_Set();
extern long QuadELX_Get();
extern long QuadELX_Set();
extern long QuadLX_Get();
extern long QuadLX_Set();
extern long QuadEN_Get();
extern long QuadEN_Set();
extern long QuadUnnamed1D_Get();
extern long QuadUnnamed1D_Set();
extern long QuadLC_Get();
extern long QuadLC_Set();
extern long QuadPR_Get();
extern long QuadPR_Set();
extern long QuadPW_Get();
extern long QuadPW_Set();
extern long QuadRL_Get();
extern long QuadRL_Set();
extern long QuadSF_Get();
extern long QuadSF_Set();
extern long QuadVERSION_Get();
extern long QuadVERSION_Set();
extern long QuadCLIPBOARD_Get();
extern long QuadCLIPBOARD_Set();
extern long QuadPICT_Get();
extern long QuadPICT_Set();

/* CODE 24 */
extern long OpenReferenceWindow();
extern void CloseReferenceWindow();
extern long ReferenceFindKey();
extern long MemEqual();

/* CODE 25 */
extern long OpScan();
extern long OpReduce();
extern long CopyScalarConvert();

/* CODE 26 */
extern long OpInnerProduct();
extern long OpOuterProduct();

/* CODE 27 */
extern long ScalarKernelAdd();

/* CODE 28 */
extern long PrimDyadicTake();
extern long PrimDyadicDrop();

/* CODE 29 */
extern long ScalarKernelCircle();
extern long CircleFunctionEval();

/* CODE 30 */
extern long ScalarKernelDivide();

/* CODE 31 */
extern long ScalarKernelMultiply();

/* CODE 32 */
extern long ScalarKernelSubtract();

/* CODE 33 */
extern long DyEqual();
extern long DyNotEqual();

/* CODE 34 */
extern long ScalarKernelGreaterEq();

/* CODE 35 */
extern long ScalarKernelGreater();

/* CODE 36 */
extern long ScalarKernelLess();

/* CODE 37 */
extern long PrimGradeDown();
extern long PrimGradeUp();

/* CODE 38 */
extern long PrimMembership();

/* CODE 39 */
extern long PrimCompress();
extern long PrimExpand();
extern long StubNotAvailable5();

/* CODE 40 */
extern long PrimCatenate();
extern long PrimCatenateFirst();
extern long CatenateAlongAxis();
extern long CatenateBitMatrices();

/* CODE 41 */
extern long PrimIndexOf();

/* CODE 42 */
extern long PrimReshape();
extern long PrimShape();

/* CODE 43 */
extern long NewWorkspace();

/* CODE 44 */
extern long MenuOpenWorkspace();
extern long WS_ReadRecord();
extern long WS_ReadValueTree();
extern long LoadWorkspaceFile();
extern long SysLOAD();
extern long SysXLOAD();
extern long QuadLoadCommon();

/* CODE 45 */
extern char *UIntToRadixStr();
extern char FormatExtended();
extern long DisplayValue();
extern long DisplayValueLine();
extern long PrintFunctionLine();
extern long DumpSymbolTable();

/* CODE 46 */
extern short NBP_RegisterName();
extern short NBP_RemoveName();
extern short ATP_OpenSocket();
extern short ATP_CloseSocket();
extern long NetOpen();
extern long NetClose();
extern long QuadPORTS_Get();
extern long QuadPORTS_Set();

/* entry points written in #asm inside the segments: the pascal-to-C glue of the
 * dialog filters and control actions (their addresses are passed to the Toolbox) */
extern short HScrollActionGlue();       /* CODE 1 */
extern short VScrollActionGlue();       /* CODE 1 */
extern short ScrollStepActionGlue();    /* CODE 1 */
extern short ListFilterGlue();          /* CODE 7 */
extern short EditObjectFilterGlue();    /* CODE 14 */
extern short CopyObjectsFilterGlue();   /* CODE 14 */
extern short ObjectListFilterGlue();    /* CODE 14 */

/* CODE 47 (not in MacAPL's file: Save As..., Save; link/CODE47.c is a stand-in) */
extern long JT333();
extern long JT334();

#endif
