// Name and type the stack locals of misc functions (system names, operators, UI, runtime). Run after MacAPLPrims.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class MacAPLLocalsMisc extends GhidraScript {

    void locals(long faddr, Object[][] vars) throws Exception {
        StackFrame fr = getFunctionAt(toAddr(faddr)).getStackFrame();
        for (Object[] l : vars) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
    }

    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
        DataType H = dtm.getDataType(APL, "APLValueHandle"), Err = dtm.getDataType(APL, "APLError");
        DataType Vp = new PointerDataType(dtm.getDataType(APL, "APLValue"), dtm);
        DataType VH = dtm.getDataType(APL, "APLVectorHandle"), SKA = dtm.getDataType(APL, "ScalarKernelArgs");
        DataType SKAp = new PointerDataType(SKA, dtm), EI = dtm.getDataType(APL, "ExecItem");
        DataType EIp = new PointerDataType(EI, dtm), ESH = dtm.getDataType(APL, "ExecStackHandle");
        DataType STH = dtm.getDataType(APL, "SymbolTableHandle"), SEp = new PointerDataType(dtm.getDataType(APL, "SymEntry"), dtm);
        DataType X = dtm.getDataType(MAC, "extended80"), Str255 = dtm.getDataType(MAC, "Str255"), Rect = dtm.getDataType(MAC, "Rect");
        DataType Hdl = dtm.getDataType(MAC, "Handle"), Ctl = dtm.getDataType(MAC, "ControlHandle"), Dlg = dtm.getDataType(MAC, "DialogPtr");
        DataType Win = dtm.getDataType(MAC, "WindowPtr"), StrH = dtm.getDataType(MAC, "StringHandle"), Cell = dtm.getDataType(MAC, "Cell");
        DataType OST = dtm.getDataType(MAC, "OSType"), SFR = dtm.getDataType(MAC, "SFReply"), Pt = dtm.getDataType(MAC, "Point");
        DataType TEH = dtm.getDataType(MAC, "TEHandle"), TEP = dtm.getDataType(MAC, "TEPtr"), Ptr = dtm.getDataType(MAC, "Ptr");
        DataType lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType, sh = ShortDataType.dataType;
        DataType vp = new PointerDataType(VoidDataType.dataType, dtm), ip = new PointerDataType(lg, dtm);
        DataType bp = new PointerDataType(ByteDataType.dataType, dtm);
        DataType str8 = new ArrayDataType(ByteDataType.dataType, 8, 1, dtm), pb44 = new ArrayDataType(ByteDataType.dataType, 0x2C, 1, dtm);

        // _X2U: SANE glue, extended -> unsigned (link -4: one result slot; xCopy is the copy of *x pushed just below the frame)
        locals(0x103D4L, new Object[][] {{-0x8, ulg, "result"}, {-0x12, X, "xCopy"}});
        // CmdCopyObjects: "Copy objects" dialog (SFGetFile, then a List of the current workspace's objects)
        locals(0xE0FBAL, new Object[][] {{-0x10, Dlg, "dlg"}, {-0x14, Win, "front"}, {-0x16, sh, "itemHit"},
            {-0x18, sh, "itemType_or_len"}, {-0x1E, StrH, "msg"}, {-0x11E, Str255, "name"}, {-0x126, Rect, "box"},
            {-0x12E, Rect, "dataBounds"}, {-0x136, Hdl, "itemH"}, {-0x13A, lg, "skipExisting"}, {-0x13E, Ctl, "checkBox"},
            {-0x142, Ctl, "okButton"}, {-0x146, Cell, "cell"}, {-0x14A, lg, "count"}, {-0x14E, lg, "i"},
            {-0x152, OST, "typeList"}, {-0x156, STH, "symtab"}, {-0x15A, SEp, "entry"}, {-0x15E, Vp, "v"},
            {-0x1A8, SFR, "reply"}, {-0x1AC, Pt, "where"}});
        // SysDL: quad-DL delay, pushes an ecDelay exec item
        locals(0x161146L, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, Err, "err"}, {-0x18, H, "delay"},
            {-0x1C, vp, "data"}, {-0x20, ulg, "ticks"}, {-0x2C, EI, "item"}, {-0x54, X, "ticksX"},
            {-0x7C, X, "product"}});  // product: 60 * x, built in the outgoing-argument area below the frame
        // SysSTOP / SysTRACE: lines quad-STOP / quad-TRACE 'fn' (identical code, different line flag bit)
        for (long a : new long[] {0x1612ECL, 0x161618L})
            locals(a, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "lines"}, {-0x18, H, "name"}, {-0x1C, H, "result"},
                {-0x20, H, "origLines"}, {-0x24, H, "fn"}, {-0x28, H, "line"}, {-0x2C, Err, "err"}, {-0x30, lg, "count"},
                {-0x34, lg, "lastLine"}, {-0x38, lg, "lineNo"}, {-0x3C, lg, "i"}, {-0x40, bp, "dst"}, {-0x44, ip, "lineNums"}});
        // SysNL: quad-NL name list (classes 1..3) over the SI frames' local tables and the global table
        locals(0x1621C4L, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "classes"}, {-0x18, H, "origClasses"},
            {-0x1C, H, "result"}, {-0x20, H, "fn"}, {-0x24, ip, "classPtr"}, {-0x28, Err, "err_or_class"}, {-0x2C, lg, "count"},
            {-0x30, lg, "i_or_size"}, {-0x34, ESH, "execStack"}, {-0x38, EIp, "item"}, {-0x3C, H, "localSymtab"}});
        // QuadSI_Get: read quad-SI (state indicator text)
        locals(0x170304L, new Object[][] {{-0x10, VH, "valueArg"}, {-0x14, Err, "err"}, {-0x18, lg, "depth"},
            {-0x1C, lg, "lineNo"}, {-0x20, lg, "linePos"}, {-0x30, EI, "item"}, {-0x130, Str255, "numStr"}, {-0x134, Hdl, "fnName"}});
        // OpScan: f\B
        locals(0x190000L, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, Vp, "v"}, {-0x26, lg, "axisLen"},
            {-0x2A, Err, "err"}, {-0x2E, lg, "rank"}, {-0x32, ulg, "count"}, {-0x36, lg, "rows"}, {-0x3E, lg, "i"}, {-0x42, lg, "j"},
            {-0x8E, SKA, "args"}, {-0x92, vp, "kernel"}, {-0x96, lg, "elemSize"}});
        // OpReduce: f/B
        locals(0x19035EL, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, Vp, "v"}, {-0x26, lg, "axisLen"},
            {-0x2A, Err, "err"}, {-0x2E, lg, "rank"}, {-0x32, lg, "rows"}, {-0x3E, lg, "i"},
            {-0x8A, SKA, "args"}, {-0x8E, vp, "kernel"}, {-0x92, lg, "elemSize"}});
        // CopyScalarConvert: copy args->count elements left -> dst converting to args->resultType (float -> int/bool within quad-CT)
        locals(0x19065CL, new Object[][] {{-0x10, SKAp, "argsArg"}, {-0x14, vp, "src"}, {-0x18, vp, "dst"}, {-0x1C, lg, "count"},
            {-0x20, lg, "srcIndex"}, {-0x24, lg, "dstIndex"}, {-0x28, lg, "n"}, {-0x32, X, "x"}, {-0x3C, X, "ct"},
            {-0x5A, X, "tmp2"}, {-0x64, X, "tmp"}});
        // OpInnerProduct: A f.g B (ranks <= 2)
        locals(0x1A0000L, new Object[][] {{-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "result"}, {-0x1C, H, "tmp"},
            {-0x50, SKA, "fArgs"}, {-0x84, SKA, "gArgs"}, {-0xB8, SKA, "copyArgs"}, {-0xBC, Err, "err"}, {-0xC0, lg, "leftRank"},
            {-0xC4, lg, "rightRank"}, {-0xC8, lg, "i_or_elemSize"}, {-0xCC, lg, "j"}, {-0xD0, lg, "row"}, {-0xD4, lg, "resultRank"},
            {-0xD8, ulg, "resultCount"}, {-0xDC, lg, "innerLen"}, {-0xE0, lg, "leftRows"}, {-0xE4, vp, "fKernel"}, {-0xE8, vp, "gKernel"}});
        // OpOuterProduct: A jot.g B
        locals(0x1A05E4L, new Object[][] {{-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "result"}, {-0x4C, SKA, "args"},
            {-0x50, Err, "err"}, {-0x54, lg, "leftCount"}, {-0x58, lg, "rightCount"}, {-0x5C, lg, "leftRank"}, {-0x60, lg, "rightRank"},
            {-0x64, lg, "i_or_elemSize"}, {-0x68, vp, "kernel"}});
        // TEShowCaret: trim long session text, scroll so the end-of-text caret is visible
        locals(0x30274L, new Object[][] {{-0x10, TEH, "teArg"}, {-0x12, sh, "textLen"}, {-0x14, sh, "nLines"}, {-0x18, sh, "caretH"},
            {-0x1A, sh, "caretV"}, {-0x22, Rect, "view"}, {-0x26, lg, "index_or_delta"}, {-0x2A, lg, "hDelta"},
            {-0x2E, Ctl, "vBar"}, {-0x32, Ctl, "hBar"}});
        // DrawFnLineNumbers: function editor gutter (del and [n])
        locals(0x40D94L, new Object[][] {{-0x10, TEH, "teArg"}, {-0x14, lg, "lineNo"}, {-0x18, lg, "lineHeight"}, {-0x1A, sh, "nLines"},
            {-0x1C, sh, "x"}, {-0x1E, sh, "y"}, {-0x26, str8, "numStr"}, {-0x2E, Rect, "box"}, {-0x32, TEP, "tp"}});
        // QuadLoadCommon: argument checks / SFGetFile, then LoadWorkspaceFile
        locals(0x2C0C5AL, new Object[][] {{-0x10, lg, "modeArg"}, {-0x5A, SFR, "reply"}, {-0x5E, Pt, "where"}, {-0x62, Err, "err"},
            {-0x66, OST, "typeList"}, {-0x6A, lg, "savedTask"}, {-0x6E, H, "result"}, {-0x72, H, "name"}});
        // QuadPORTS_Get: read quad-PORTS (NBP lookup of =:MacAPL@*)
        locals(0x2E038EL, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, Err, "err"}, {-0x18, lg, "count"},
            {-0x48, pb44, "nbpPB"}, {-0x4C, Ptr, "buf"}, {-0x50, bp, "p"}});
    }
}
