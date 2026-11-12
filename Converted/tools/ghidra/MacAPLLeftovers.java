// Names for the functions, globals and code constants that earlier passes left unnamed
// (FUN_*, JTnnn, jt_JTnnn thunks, DAT_* in the A5 world and in code). Run last.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLLeftovers extends GhidraScript {
    SymbolTable st; Listing lst; DataTypeManager dtm;

    void fn(long a, String name, String comment) throws Exception {
        Function f = getFunctionAt(toAddr(a));
        if (f == null) f = createFunction(toAddr(a), name);
        f.setName(name, SourceType.USER_DEFINED);
        if (comment != null) f.setComment(comment);
    }

    void data(long a, DataType t, String name, String comment) throws Exception {
        Address s = toAddr(a), e = s.add(t.getLength() - 1);
        if (!currentProgram.getMemory().contains(s, e)) { println("  skipped (no memory): " + s + " " + name); return; }
        lst.clearCodeUnits(s, e, false);
        for (Symbol sy : st.getSymbols(new AddressSet(s, e), SymbolType.LABEL, true))
            if (sy.getSource() != SourceType.USER_DEFINED || sy.getName().startsWith("DAT_")) sy.delete();
        createData(s, t);
        st.createLabel(s, name, SourceType.USER_DEFINED).setPrimary();
        if (comment != null) lst.setComment(s, CodeUnit.EOL_COMMENT, comment);
    }

    void str(long a, String name, String comment) throws Exception {
        int n = 0; while (getByte(toAddr(a + n)) != 0) n++;
        data(a, new ArrayDataType(CharDataType.dataType, n + 1, 1), name, comment);
    }

    public void run() throws Exception {
        st = currentProgram.getSymbolTable(); lst = currentProgram.getListing(); dtm = currentProgram.getDataTypeManager();
        CategoryPath MAC = new CategoryPath("/MacOS");
        DataType X = dtm.getDataType(MAC, "extended80"), sh = ShortDataType.dataType, lg = IntegerDataType.dataType, by = ByteDataType.dataType;

        // ---- functions
        fn(0x108BAL, "RemX", "SANE glue FOREM (opword $C): *A0 rem *A1 -> *A1, quotient word to *A2. Unreferenced");
        fn(0x131CEL, "ScrollStepAction", "TrackControl action: inUpButton -1, inDownButton +1, inPageUp -10, inPageDown +10, clamped to min/max. "
            + "Reached through ScrollStepActionGlue, the Speed slider's action procedure (DoMouseDown)");
        fn(0x132DCL, "ScrollStepActionGlue", "Pascal actionProc glue (ControlHandle, part) -> ScrollStepAction; MacAPLReconFixes moves its start to $132DA");
        fn(0x20000L, "ReturnZeroPascalGlue", "Pascal-convention glue around ReturnZero (stack arg -> D0, word result). Unreferenced");
        fn(0x40EDCL, "NewWindowTE", "TENew with view/dest = the window minus scroll bars, dest.left + 4. Unreferenced");
        fn(0x70034L, "PrinterToPoints", "x * 72 / 120 (120-dpi units to points). Unreferenced");
        fn(0xC0196L, "PrSetErrFromResErr", "PrintErr := ResErr (after the Print Manager resource calls in PrClose)");
        fn(0xE1D10L, "ObjectListDlgFilterGlue", "Pascal ModalDialog filter glue -> ObjectListDlgFilter");
        fn(0xE1D22L, "ObjectListDlgFilter", "Filter for the object-list dialogs (copy/print/erase lists): clicks in the list (item 3) re-hilite OK "
            + "(item 1) by ListHasSelection; Return/Enter = OK when something is selected (else beep), Tab -> item $28 (toggle), other keys beep");
        fn(0x11030AL, "StubNotAvailable1", "returns errNotInThisVersion; unreferenced");
        fn(0x110318L, "StubNotAvailable2", "returns errNotInThisVersion; unreferenced");
        fn(0x151CF4L, "StubNotAvailable3", "returns errNotInThisVersion; unreferenced");
        fn(0x151D02L, "StubNotAvailable4", "returns errNotInThisVersion; unreferenced");
        fn(0x120A26L, "ReturnErrNone_120A26", "shared 'return errNone' tail (DyBinomialInt jumps here through a thunk)");
        fn(0x1805ACL, "MemEqual", "-1 when the n bytes at a and b are equal, else 0. Unreferenced");
        fn(0x21091CL, "DyEqualReturnOK", "DyEqual's shared 'return errNone' exit");
        fn(0x211254L, "DyNotEqualReturnOK", "DyNotEqual's shared 'return errNone' exit");
        fn(0x30270L, "DoDiskEvent", "diskEvt handler (DoOneEvent): empty - no DIBadMount for unreadable disks");
        fn(0x30272L, "DoDriverEvent", "driverEvt handler (DoOneEvent): empty");
        for (Function th : currentProgram.getFunctionManager().getFunctions(true)) {
            if (!th.isThunk()) continue;
            Function t = th.getThunkedFunction(true);
            String n = th.getName();
            if (n.matches("jt_JT\\d+|thunk_FUN_.*|JT\\d+") && t != null && !t.getName().startsWith("FUN_"))
                th.setName(t.getName().equals(n) ? "jt_" + n : "jt_" + t.getName(), SourceType.USER_DEFINED);
        }

        // ---- A5 globals
        Object[][] g = {
            {0x7FEDDCL, sh, "gPrintLine", "line on the current printed page: 1 at a new page, +1 per line, 0 at PrintBegin"},
            {0x7FEDDEL, sh, "gPrintColumn", "column on the current printed line; PrintChar wraps at gPrintCharsPerLine"},
            {0x7FEDE2L, sh, "gPrintCharsPerLine", "printer port width / FontCharWidth (PrintStartPage)"},
            {0x7FEE2CL, by, "gClipFlag", "cleared by RelayoutWindow for the clipboard window, never read"},
            {0x7FEE46L, dtm.getDataType(MAC, "ControlHandle"), "gClipVScroll", "clipboard window vertical scroll bar"},
            {0x7FEE4AL, dtm.getDataType(MAC, "TEHandle"), "gClipTE", "clipboard window text"},
            {0x7FFAEEL, dtm.getDataType(MAC, "ControlHandle"), "gRefScroll", "APL Reference window scroll bar"},
            {0x7FFAF2L, dtm.getDataType(MAC, "TEHandle"), "gRefTE", "APL Reference window text"},
            {0x7FFAFAL, lg, "gRefFindPos", "APL Reference window: position of the last find"}};
        for (Object[] x : g) data((Long) x[0], (DataType) x[1], (String) x[2], (String) x[3]);
        Symbol vr = st.getGlobalSymbols("gVRNumberLines").isEmpty() ? null : st.getGlobalSymbols("gVRNumberLines").get(0);
        if (vr != null) vr.setName("gPrintPortOrVRFlag", SourceType.USER_DEFINED);
        lst.setComment(toAddr(0x7FEDD6L), CodeUnit.EOL_COMMENT, "dual use: the TPPrPort while printing (PrintBegin..), 1 while quad-VR formats; "
            + "DisplayValue numbers function lines whenever it is non-zero (so printed functions come out numbered)");

        // ---- SANE extended constants in code
        Object[][] xc = {
            {0x109C2L, "kNaNX", "quiet NaN"}, {0x109D4L, "kInfX", "+infinity (InfX)"},
            {0x10230EL, "kOneX_10230E", "1.0"}, {0x102318L, "kMaxLongX", "2147483647.0 (ObjToInteger range)"}, {0x102322L, "kZeroX_102322", "0.0"},
            {0x1239A8L, "kZeroX_1239A8", "0.0 (DyResidue)"}, {0x131D90L, "kFactorialLimitX", "479001600.0 = 12! (MonFactorial integer limit)"},
            {0x131D9AL, "kZeroX_131D9A", "0.0 (MonNegate, MonPiTimes)"}, {0x143BB6L, "kOneX_143BB6", "1.0 (logical functions)"},
            {0x162684L, "kSixtyX", "60.0 ticks per second (SysDL)"}, {0x17124AL, "kZeroX_17124A", "0.0 (QuadCT_Set)"},
            {0x190CD4L, "kOneX_190CD4", "1.0 (CopyScalarConvert)"}, {0x1C0C44L, "kZeroX_1C0C44", "0.0 fill (PrimDyadicTake)"},
            {0x1D13D4L, "kHalfX", "0.5 (CircleFunctionEval)"}, {0x1D13DEL, "kQuarterX", "0.25 (CircleFunctionEval)"},
            {0x2708FEL, "kZeroX_2708FE", "0.0 fill (PrimExpand)"}, {0x2B19E4L, "kQuadRLDefaultX", "16807.0 (quad-RL default)"}};
        for (Object[] x : xc) data((Long) x[0], X, (String) x[1], (String) x[2]);
        // (the quad-CT default at $2B19EE is labelled by MacAPLWorkspace)
        data(0x2B19EEL, X, "kQuadCTDefaultX", "quad-CT default, 3FD0 FFC00000C99D6631 = 1.4197e-14");

        // ---- strings
        Object[][] sc = {
            {0x17123AL, "strSIQuad", "quad (quad-SI line for a quad-input item)"}, {0x17123CL, "strSIQuoteQuad", "quote-quad"},
            {0x17123EL, "strSIExecute", "execute"}, {0x171240L, "strSILBracket", "' ['"}, {0x171243L, "strSIRBracket", "']'"},
            {0x171245L, "strSISuspended", "' *' after a suspended line"}, {0x171248L, "strSICR", "CR"},
            {0x2C0E52L, "strWsQuadPW", null}, {0x2C0E56L, "strWsQuadRL", null}, {0x2C0E5AL, "strWsQuadIO", null},
            {0x2C0E5EL, "strWsQuadCT", null}, {0x2C0E62L, "strWsQuadPP", null}, {0x2C0E66L, "strWsQuadSF", null},
            {0x2C0E6AL, "strWsQuadPICT", null}, {0x2C0E70L, "strWsQuadLX", "system variables LoadWorkspaceFile restores into the task"},
            {0x2E0552L, "strPortsAt", "'@' between name and zone (quad-PORTS)"}, {0x2E0554L, "strPortsCR", "CR between quad-PORTS rows"}};
        for (Object[] x : sc) str((Long) x[0], (String) x[1], (String) x[2]);
        data(0xC0116L, new ArrayDataType(by, 7, 1), "strPrintDriver", "Pascal '.Print' (Print Manager driver name)");
        Object[][] empty = {{0x55044L, "PrPicFile"}, {0x6074AL, "CloseEditWindow"}, {0xD07D6L, "ShowClipboard"},
            {0xE1E44L, "dialogs"}, {0x1805EEL, "OpenReferenceWindow"}};
        for (Object[] x : empty) data((Long) x[0], by, String.format("strEmptyP_%X", (Long) x[0]), "empty Pascal string (" + x[1] + ")");
        // two jump-table entries the thunk pass missed (never disassembled): JT78 -> RemoveName, JT108
        for (long jt : new long[] {0x80028AL, 0x80037AL}) {
            Address a = toAddr(jt);
            for (Symbol sy : st.getSymbols(a)) if (sy.getName().startsWith("DAT_")) sy.delete();
            if (getInstructionAt(a) == null) { lst.clearCodeUnits(a, a.add(5), false); disassemble(a); }
            Instruction ins = getInstructionAt(a);
            Address target = ins == null ? null : ins.getFlows().length > 0 ? ins.getFlows()[0] : null;
            Function tf = target == null ? null : getFunctionAt(target);
            if (tf == null && target != null) { disassemble(target); tf = createFunction(target, null); }
            Function th = getFunctionAt(a);
            if (th == null) th = createFunction(a, null);
            if (th != null && tf != null) { th.setThunkedFunction(tf); println("  JT thunk " + a + " -> " + tf.getName()); }
        }
        data(0xC00ECL, new ArrayDataType(by, 12, 1), "gPrPicFileSavedRegs", "PrPicFile glue saves D4/A3/A4 here (inside the CODE segment) "
            + "around the Print Manager call and reloads them");
        data(0x162680L, by, "kZeroLenByte", "0: length byte of an absent header name (CompileFunctionText)");
        // references that auto-analysis made from immediates to addresses with no memory: drop them and their DAT_ labels
        ReferenceManager rm = currentProgram.getReferenceManager(); int dropped = 0;
        for (SymbolIterator it = st.getAllSymbols(true); it.hasNext();) {
            Symbol sy = it.next();
            if (!sy.getName().startsWith("DAT_") || currentProgram.getMemory().contains(sy.getAddress())) continue;
            for (Reference r : getReferencesTo(sy.getAddress())) { rm.delete(r); dropped++; }
            sy.delete();
        }
        println("dropped " + dropped + " references to addresses without memory");
        println("leftover functions, thunks, globals and code constants named");
    }
}
