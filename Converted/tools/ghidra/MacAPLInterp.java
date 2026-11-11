// InterpStep (CODE 1 $10AB2): the scheduler and one micro-step of the current task's interpreter.
// Defines the function value (APLFunction) and its locals list, types the interpreter's A5 scratch
// globals, and gives the callees their prototypes. Run after MacAPLErrorReport.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLInterp extends GhidraScript {
    DataTypeManager dtm; CategoryPath APL = new CategoryPath("/MacAPL");
    DataType add(DataType t) { return dtm.addDataType(t, DataTypeConflictHandler.REPLACE_HANDLER); }
    DataType T(String n) { return dtm.getDataType(APL, n); }

    void place(long addr, DataType t, String name, String comment) throws Exception {
        Listing lst = currentProgram.getListing(); SymbolTable st = currentProgram.getSymbolTable();
        Address a = toAddr(addr), e = a.add(t.getLength() - 1);
        lst.clearCodeUnits(a, e, false);
        for (Symbol s : st.getSymbols(new AddressSet(a, e), SymbolType.LABEL, true))
            if (!s.getAddress().equals(a) || s.getSource() != SourceType.USER_DEFINED) s.delete();
        createData(a, t);
        st.createLabel(a, name, SourceType.USER_DEFINED).setPrimary();
        for (Symbol s : st.getSymbols(a)) if (!s.getName().equals(name)) s.delete();
        if (comment != null) lst.setComment(a, CodeUnit.EOL_COMMENT, comment);
    }

    void proto(String name, long addr, DataType ret, Object[][] ps, String comment) throws Exception {
        Function f = addr != 0 ? getFunctionAt(toAddr(addr)) : getGlobalFunctions(name).get(0);
        List<Variable> l = new ArrayList<>();
        for (Object[] p : ps) l.add(new ParameterImpl((String) p[0], (DataType) p[1], currentProgram));
        f.updateFunction("__consulair", new ReturnParameterImpl(ret, currentProgram), l,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        if (comment != null) f.setComment(comment);
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType V = T("APLValue"), H = T("APLValueHandle"), APLError = T("APLError"), TB = T("TokenByte");
        DataType lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType, sh = ShortDataType.dataType;

        // locals list (type 7): rank-1 vector of 8-byte entries
        StructureDataType le = new StructureDataType(APL, "LocalEntry", 0, dtm);
        le.setDescription("One local of a function: its own variable object. Flags on the variable: vfFnRightArg / vfFnLeftArg / "
            + "vfFnResult mark the header names; vfLocked marks a label (its value survives the return)");
        le.add(H, "var", "the local's variable (name, value); LookupName finds it while the function is active");
        le.add(lg, "unknown4", "never read by InterpStep");
        DataType LE = add(le), LEP = new PointerDataType(LE, dtm);
        StructureDataType ll = new StructureDataType(APL, "LocalsList", 0, dtm);
        ll.setDescription("type-7 value: the locals of a function (header names, ;-locals, labels)");
        ll.add(V, "hdr", null); ll.add(lg, "count", "number of entries");
        ll.add(new ArrayDataType(LE, 1, 8), "entries", "entries[count]");
        DataType LL = add(ll);
        DataType LLH = add(new TypedefDataType(APL, "LocalsListHandle", new PointerDataType(new PointerDataType(LL, dtm), dtm), dtm));

        // function value (type 8): rank-1 handle vector [locals, header, line 1 .. line n]
        StructureDataType fn = new StructureDataType(APL, "APLFunction", 0, dtm);
        fn.setDescription("type-8 value: count = number of lines + 2; lines are tokenized (type 5)");
        fn.add(V, "hdr", "name = the function's name; flags vfFnLeftArg/vfFnRightArg/vfFnResult = header shape");
        fn.add(lg, "count", "2 + number of lines");
        fn.add(LLH, "locals", "items[0]");
        fn.add(dtm.getDataType(new CategoryPath("/MacOS"), "Handle"), "header",
            "items[1]: plain handle, not a value: [len][result] [len][left arg] [len][right arg] (len 0 = none), then the locals as \";A;B\"");
        fn.add(new ArrayDataType(H, 1, 4), "lines", "items[2..]: lines[n-1] = line n (InterpStep reads +$18 + 4*n)");
        DataType FN = add(fn);
        DataType FNH = add(new TypedefDataType(APL, "APLFunctionHandle", new PointerDataType(new PointerDataType(FN, dtm), dtm), dtm));

        // ExecItem.pos is read as a long, as two words (hi < 0 = suspended; lo = argument count of a call)
        // and as bytes (operator operands): a union keeps the decompiler from splitting it
        StructureDataType w = new StructureDataType(APL, "ExecPosWords", 0, dtm);
        w.add(sh, "hi", "< 0: suspended line"); w.add(sh, "lo", "ecCallPending: argument count");
        StructureDataType o = new StructureDataType(APL, "ExecPosOperands", 0, dtm);
        o.add(sh, "zero", null); o.add(TB, "right", "product: function right of '.'");
        o.add(TB, "left", "product / reduce-scan: function left of the operator");
        UnionDataType un = new UnionDataType(APL, "ExecPos", dtm);
        un.add(lg, "n", "byte position in the line (counting down), Ticks deadline (ecDelay), ...");
        un.add(add(w), "w", null); un.add(add(o), "op", null);
        DataType EP = add(un);
        Structure item = (Structure) T("ExecItem");
        item.replaceAtOffset(6, EP, 4, "pos", item.getComponentAt(6).getComment());

        // interpreter scratch globals (A5 world)
        place(0x7FFEBCL, lg, "gMasterCount", "MoreMasters counter in main; in InterpStep 1 = 'the line ended without a branch: advance' (A != 1)");
        place(0x7FFEC8L, lg, "gScanCount", "name length / locals count while scanning");
        place(0x7FFECCL, ulg, "gCurCharClass", "gCharClass[current char], zero-extended");
        place(0x7FFED0L, lg, "gFrameDepth", "depth of the exec item being worked on (0 = top)");
        place(0x7FFED4L, H, "gTmpHandle", "looked-up name / constant / function being entered");
        place(0x7FFED8L, FNH, "gCallFn", "function being entered (the ecCallPending item's handle)");
        place(0x7FFEDCL, H, "gLeftArg", "second value popped at function entry (actually the right operand, see ANALYSIS.md)");
        place(0x7FFEE0L, H, "gRightArg", "first value popped at function entry (the top: actually the left operand); at return the current local");
        place(0x7FFEE4L, LLH, "gLocalsList", "locals list of the function being entered or left");
        place(0x7FFEF8L, LEP, "gLocalsIter", "iterator over gLocalsList entries");
        place(0x7FEDCAL, sh, "gArgCount", "valence of the call being set up: 0, 1 or 2");

        // callees
        proto("HasLeftOperand", 0x1238AL, lg, new Object[][] {{"p", new PointerDataType(TB, dtm)}},
            "non-zero when the token left of p ends an operand (value, name, ), ]), i.e. the function at p is used dyadically");
        proto("ObjCopyIntoVar", 0x100170L, APLError, new Object[][] {{"src", H}, {"dst", H}},
            "copy *src into dst keeping dst's name, sysId and header flags; dst 0 = a new temporary. Result handle in gTmpValue");
        proto("CallMonadicPrim", 0x80362L, APLError, new Object[][] {{"prim", TB}}, null);
        proto("CallDyadicPrim", 0x80520L, APLError, new Object[][] {{"prim", TB}}, null);

        Function is = getFunctionAt(toAddr(0x10AB2L));
        is.updateFunction("__consulair", new ReturnParameterImpl(VoidDataType.dataType, currentProgram), new ArrayList<Variable>(),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        is.setComment("One scheduler step (called from main's loop).\n"
            + " 1. gLastError pending: ReportAPLError(gLastError, first item with code >= ecSIVisibleFirst).\n"
            + " 2. DoOneEvent (an error such as errAttention goes to gLastError); round-robin gCurTask, up to 5 tries, over tasks with a wsRoot.\n"
            + " 3. Peek the top exec item into gCurItem. Empty stack or a suspended function line: read the immediate line\n"
            + "    (prompt, ReadLineChar, TokenizeLine, push ecImmediate with pos = length).\n"
            + " 4. Otherwise one action by item code: ecDelay (pop when Ticks >= pos), ecPendingProduct / ReduceScan / Monadic / Dyadic\n"
            + "    (apply when enough values, else scan the line further down), editor waits, quote-quad and quad input,\n"
            + "    ecCallPending (enter: system name -> CallSystemName, else push line 1 and bind the arguments to the header names).\n"
            + " 5. Line items: pos == 0 or ':' -> end of line (display or discard the value, advance or return from the function);\n"
            + "    else the byte left of pos: % constant, &name&, ( ) [ ] ; markers, @ pad, comment, primitives and operators.\n"
            + " Lines are scanned right to left; pos counts down. Scratch state lives in A5 globals (gScanPtr, gScratchByte, ...).");
        println("InterpStep, APLFunction, LocalsList and 11 globals typed");
    }
}
