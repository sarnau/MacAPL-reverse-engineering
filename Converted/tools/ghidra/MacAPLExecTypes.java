// Types for MacAPL's execution machinery, applied to the control-stack routines
// (PushExec/PopExec/PeekExec/PokeExec) and what they touch:
//  - APLValue header + enums APLType/ValueFlags; Workspace, ExecStack, ValueStack objects
//  - ExecCode enum for ExecItem.code, APLError enum for returned error codes
//  - Consulair LMULS/LMULU/LDIVS/LDIVU register interface (D0,D1 in; D1 out; kills D0/D1/D7)
//  - prototypes of PushExec/PopExec/PeekExec/PokeExec, ElementPtr, SetValueCount, UpdateSIWindow
//  - typed locals in the four Exec routines; savedA5/frameMarker prologue slots everywhere
// Run after MacAPLTaskStruct and MacAPLApplyMacTypes.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLExecTypes extends GhidraScript {
    static final CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
    DataTypeManager dtm;
    DataType add(DataType t) { return dtm.addDataType(t, DataTypeConflictHandler.REPLACE_HANDLER); }
    EnumDataType en(String n, int size, Object... kv) {
        EnumDataType e = new EnumDataType(APL, n, size, dtm);
        for (int i = 0; i < kv.length; i += 2) e.add((String) kv[i], ((Number) kv[i + 1]).longValue());
        return e;
    }
    DataType ptr(DataType t) { return new PointerDataType(t, dtm); }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType sh = ShortDataType.dataType, lg = IntegerDataType.dataType, by = ByteDataType.dataType, ulg = UnsignedIntegerDataType.dataType;
        DataType Handle = dtm.getDataType(MAC, "Handle"), WindowPtr = dtm.getDataType(MAC, "WindowPtr");

        // ---- enums
        DataType APLType = add(en("APLType", 1, "tNone", 0, "tChar", 1, "tInt", 2, "tFloat", 3, "tByteBool", 4,
            "tTokens", 5, "tNested", 6, "tSymbolTable", 7, "tFunction", 8, "tWorkspace", 9, "tValueStack", 10,
            "tExecStack", 11, "tPict", 12, "tBits", 13, "tPictureBits", 14));
        DataType VFlags = add(en("ValueFlags", 1, "vfNone", 0, "vfFnLeftArg", 1, "vfFnRightArg", 2, "vfFnResult", 4, "vfSystem", 8,
            "vfHidden", 0x10, "vfLocked", 0x20, "vfHasChildren", 0x40, "vfTemporary", 0x80));
        DataType VFlags2 = add(en("ValueFlags2", 1, "vf2None", 0, "vf2Permanent", 1, "vf2NoValue", 2, "vf2Stop", 8, "vf2Trace", 0x20));
        EnumDataType ecE = en("ExecCode", 2, "ecCallPending", 0, "ecFirstLine", 1, "ecImmediate", -1, "ecLatent", -2,
            "ecQuadInputEval", -5, "ecQuadInput", -6, "ecExecute", -7, "ecSIVisibleFirst", -9, "ecSIVisibleLimit", -10,
            "ecQuoteQuadInput", -21, "ecWaitFnEditor", -22, "ecWaitVarEditor", -23, "ecPendingDyadic", -30,
            "ecPendingMonadic", -31, "ecPendingReduceScan", -40, "ecPendingProduct", -41, "ecRParen", -50,
            "ecRBracket", -51, "ecSemicolon", -52, "ecDelay", -60);
        ecE.setDescription("ExecItem.code; values >= 1 are function line numbers; codes > ecSIVisibleLimit are shown in the SI");
        DataType ExecCode = add(ecE);
        String[] errs = {"errNone", "errUnexpected", "errWSNotFound", "errWSFull", "errDefn", "errLabel", "errSyntax",
            "errIndex", "errRank", "errLength", "errValue", "errRange", "errDomain", "errAttention", "errEndOfFile",
            "errFileNotFound", "errTimeout", "errNotInThisVersion", "errResumedAfterSysErr", "errTooManyWorkspaces",
            "errTooManyEditWindows", "errInternalStack", "errIllegalChar", "errSymbolName", "errBadFileFormat",
            "errLockedObject", "errSuspendedFunctions", "errDiskLocked", "errFileLocked", "errDiskFull", "errDiskIO",
            "errNotInRuntime", "errStopPoint", "errTracePoint", "errNetNotAvailable", "errNetLinkLimit", "errNetError"};
        EnumDataType ee = new EnumDataType(APL, "APLError", 4, dtm);
        for (int i = 0; i < errs.length; i++) ee.add(errs[i], i);
        ee.setDescription("MacAPL error code: 1-based index into STR# 339; 0 = no error");
        DataType APLError = add(ee);

        // ---- value header and container objects
        StructureDataType v = new StructureDataType(APL, "APLValue", 0, dtm);
        v.setDescription("Header of every MacAPL value (a Memory Manager handle); shape follows at +$10, data at +$10+4*rank");
        v.add(lg, "size", "logical size: $10 + 4*rank + data bytes");
        v.add(VFlags, "flags", null); v.add(VFlags2, "flags2", null); v.add(sh, "reserved", null);
        v.add(Handle, "name", "C-string name handle, 0 for a temporary");
        v.add(APLType, "type", null); v.add(by, "rank", null); v.add(sh, "sysId", "system-name id (0 = ordinary)");
        DataType APLValue = add(v);
        DataType APLValueHandle = add(new TypedefDataType(APL, "APLValueHandle", ptr(ptr(APLValue)), dtm));

        Structure execItem = (Structure) dtm.getDataType(APL, "ExecItem");
        execItem.replaceAtOffset(0, APLValueHandle, 4, "handle", "tokenized line, function, or 0");
        execItem.replaceAtOffset(4, ExecCode, 2, "code", execItem.getComponentAt(4).getComment());
        DataType ExecItem = execItem;
        // the compiler copies a 12-byte frame as three longs (+0, +4, +8); +4 and +8 straddle
        // code/pos and pos/a/b, so copies are typed through this view: v.raw[1] = w.raw[1]
        UnionDataType uv = new UnionDataType(APL, "ExecItemView", dtm);
        uv.setDescription("ExecItem fields, or the three longs a struct assignment copies");
        uv.add(ExecItem, "f", "fields");
        uv.add(new ArrayDataType(ulg, 3, 4), "raw", "longs at +0, +4, +8");
        DataType ExecItemView = add(uv);

        StructureDataType es = new StructureDataType(APL, "ExecStack", 0, dtm);
        es.setDescription("$WSI control (execution) stack: rank-1 value of type tExecStack");
        es.add(APLValue, "hdr", null); es.add(lg, "count", "shape[0] = number of frames");
        es.add(new ArrayDataType(ExecItemView, 1, 12), "items", "items[count]; top = items[count-1]");
        DataType ExecStack = add(es);
        DataType ExecStackHandle = add(new TypedefDataType(APL, "ExecStackHandle", ptr(ptr(ExecStack)), dtm));

        StructureDataType vs = new StructureDataType(APL, "ValueStack", 0, dtm);
        vs.setDescription("$Wos operand stack: rank-1 value of type tValueStack");
        vs.add(APLValue, "hdr", null); vs.add(lg, "count", null);
        vs.add(new ArrayDataType(APLValueHandle, 1, 4), "items", "items[count]");
        DataType ValueStack = add(vs);
        DataType ValueStackHandle = add(new TypedefDataType(APL, "ValueStackHandle", ptr(ptr(ValueStack)), dtm));

        StructureDataType ws = new StructureDataType(APL, "Workspace", 0, dtm);
        ws.setDescription("Workspace root object (type tWorkspace, shape 3)");
        ws.add(APLValue, "hdr", null); ws.add(lg, "count", "3");
        ws.add(APLValueHandle, "symbols", "$Wsy symbol table (tSymbolTable)");
        ws.add(ExecStackHandle, "execStack", "$WSI");
        ws.add(ValueStackHandle, "valueStack", "$Wos");
        DataType Workspace = add(ws);
        DataType WorkspaceHandle = add(new TypedefDataType(APL, "WorkspaceHandle", ptr(ptr(Workspace)), dtm));

        Structure task = (Structure) dtm.getDataType(APL, "TaskRecord");
        task.replaceAtOffset(0, WorkspaceHandle, 4, "wsRoot", task.getComponentAt(0).getComment());

        // ---- globals
        SymbolTable st = currentProgram.getSymbolTable(); Listing lst = currentProgram.getListing();
        Object[][] gl = {{0x7FFEE8L, ExecItem, "gErrFrame", "frame being reported by ReportAPLError"},
                         {0x7FFEC0L, APLError, "gLastError", "error carried to the next InterpStep"},
                         {0x7FFEC4L, APLError, "gTmpErr", null},
                         {0x7FEDB8L, APLValueHandle, "gTmpValue", null}};
        for (Object[] g : gl) {
            Address a = toAddr((Long) g[0]); DataType t = (DataType) g[1];
            lst.clearCodeUnits(a, a.add(t.getLength() - 1), false);
            if (t.getLength() > 1) for (Symbol s : st.getSymbols(new AddressSet(a.add(1), a.add(t.getLength() - 1)), SymbolType.LABEL, true))
                if (s.getSource() == SourceType.USER_DEFINED) s.delete();
            createData(a, t);
            st.createLabel(a, (String) g[2], SourceType.USER_DEFINED).setPrimary();
        }

        // ---- Consulair runtime: 32-bit multiply/divide use registers, kill only D0/D1/D7
        ghidra.program.database.SpecExtension ext = new ghidra.program.database.SpecExtension(currentProgram);
        ext.addReplaceCompilerSpecExtension(
            "<prototype name=\"__consulair_rt\" extrapop=\"4\" stackshift=\"4\">\n" +
            "  <input><pentry minsize=\"1\" maxsize=\"4\"><register name=\"D0\"/></pentry><pentry minsize=\"1\" maxsize=\"4\"><register name=\"D1\"/></pentry></input>\n" +
            "  <output><pentry minsize=\"1\" maxsize=\"4\"><register name=\"D1\"/></pentry></output>\n" +
            "  <unaffected><register name=\"D2\"/><register name=\"D3\"/><register name=\"D4\"/><register name=\"D5\"/><register name=\"D6\"/>" +
            "<register name=\"A0\"/><register name=\"A1\"/><register name=\"A2\"/><register name=\"A3\"/><register name=\"A4\"/>" +
            "<register name=\"A5\"/><register name=\"A6\"/><register name=\"SP\"/></unaffected>\n" +
            "  <killedbycall><register name=\"D0\"/><register name=\"D1\"/><register name=\"D7\"/></killedbycall>\n</prototype>\n", monitor);
        Object[][] rt = {{0x10130L, "LMULS", lg, "a", "b", "D1 = D0 * D1 (signed)"},
                         {0x10154L, "LMULU", ulg, "a", "b", "D1 = D0 * D1 (unsigned)"},
                         {0x1016EL, "LDIVS", lg, "divisor", "dividend", "D1 = D1 / D0, D0 = D1 % D0 (signed; LMODS uses the D0 remainder)"},
                         {0x10194L, "LDIVU", ulg, "divisor", "dividend", "D1 = D1 / D0, D0 = D1 % D0 (unsigned; LMODU uses the D0 remainder)"}};
        for (Object[] r : rt) {
            Function f = getFunctionAt(toAddr((Long) r[0]));
            DataType t = (DataType) r[2];
            List<Variable> ps = List.of(
                new ParameterImpl((String) r[3], t, new VariableStorage(currentProgram, currentProgram.getRegister("D0")), currentProgram),
                new ParameterImpl((String) r[4], t, new VariableStorage(currentProgram, currentProgram.getRegister("D1")), currentProgram));
            f.updateFunction("__consulair_rt", new ReturnParameterImpl(t, new VariableStorage(currentProgram, currentProgram.getRegister("D1")), currentProgram),
                ps, Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
            f.setComment((String) r[5]);
        }

        // ---- prototypes (Consulair: arguments D0.., result D0)
        proto(0x514D0L, "PushExec", APLError, new Object[][] {{"item", ptr(ExecItem)}});
        proto(0x515ACL, "PopExec", APLError, new Object[][] {{"item", ptr(ExecItem)}});
        proto(0x516BEL, "PeekExec", APLError, new Object[][] {{"item", ptr(ExecItem)}, {"depth", lg}});
        proto(0x51746L, "PokeExec", APLError, new Object[][] {{"item", ptr(ExecItem)}, {"depth", lg}});
        proto(0x50FBEL, "ElementPtr", APLError, new Object[][] {{"value", ptr(APLValue)}, {"elem", ptr(ptr(VoidDataType.dataType))}, {"index", lg}});
        proto(0x51126L, "SetValueCount", APLError, new Object[][] {{"value", APLValueHandle}, {"count", lg}});
        proto(0xE00D0L, "UpdateSIWindow", VoidDataType.dataType, new Object[][] {{"siWindow", WindowPtr}});

        // ---- typed locals (entry-SP-relative stack offsets)
        DataType esp = ptr(ExecStack), eip = ptr(ExecItemView);
        locals(0x515ACL, new Object[][] {{-0x28, eip, "elem"}, {-0x24, ExecItemView, "popped"}, {-0x18, APLError, "err"},
            {-0x14, ExecStackHandle, "stack"}, {-0x10, eip, "itemArg"}});
        locals(0x516BEL, new Object[][] {{-0x24, eip, "elem"}, {-0x1C, esp, "stackPtr"}, {-0x18, ExecStackHandle, "stack"},
            {-0x14, eip, "itemArg"}, {-0x10, lg, "depthArg"}});
        locals(0x51746L, new Object[][] {{-0x50, eip, "elem"}, {-0x24, WindowPtr, "siWindow"}, {-0x20, APLError, "err"},
            {-0x1C, esp, "stackPtr"}, {-0x18, ExecStackHandle, "stack"}, {-0x14, eip, "itemArg"}, {-0x10, lg, "depthArg"}});
        locals(0x514D0L, new Object[][] {{-0x1C, APLError, "err"}, {-0x18, esp, "stackPtr"}, {-0x14, ExecStackHandle, "stack"}});

        // ---- prologue slots in every Consulair routine: A5 at -8(a6), A6 copy (Signal frame marker) at -4(a6)
        int named = 0;
        Memory mem = currentProgram.getMemory();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            MemoryBlock b = mem.getBlock(f.getEntryPoint());
            if (b == null || !b.getName().startsWith("CODE_") || f.isThunk()) continue;
            Instruction i0 = getInstructionAt(f.getEntryPoint());
            if (i0 == null || (mem.getShort(i0.getAddress()) & 0xFFFF) != 0x4E56) continue;
            Instruction i1 = i0.getNext();
            if (i1 == null) continue;
            int w1 = mem.getShort(i1.getAddress()) & 0xFFFF;
            boolean movem = w1 == 0x48EE && (mem.getShort(i1.getAddress().add(2)) & 0x6000) == 0x6000;
            boolean marker = w1 == 0x2D4E && mem.getShort(i1.getAddress().add(2)) == -4;
            if (!movem && !marker) continue;
            StackFrame fr = f.getStackFrame();
            try {
                if (movem) setLocal(fr, -0x0C, PointerDataType.dataType, "savedA5");
                setLocal(fr, -0x08, PointerDataType.dataType, "frameMarker");
                named++;
            } catch (Exception ex) { /* slot already used differently */ }
        }
        println("exec types applied; prologue slots named in " + named + " functions");
    }

    void proto(long addr, String name, DataType ret, Object[][] params) throws Exception {
        Function f = getFunctionAt(toAddr(addr));
        List<Variable> ps = new ArrayList<>();
        for (Object[] p : params) ps.add(new ParameterImpl((String) p[0], (DataType) p[1], currentProgram));
        f.updateFunction("__consulair", new ReturnParameterImpl(ret, currentProgram), ps,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setName(name, SourceType.USER_DEFINED);
    }

    void locals(long addr, Object[][] vars) throws Exception {
        StackFrame fr = getFunctionAt(toAddr(addr)).getStackFrame();
        for (Object[] v : vars) setLocal(fr, (Integer) v[0], (DataType) v[1], (String) v[2]);
    }

    void setLocal(StackFrame fr, int off, DataType t, String name) throws Exception {
        for (Variable old : fr.getStackVariables()) {
            int o = old.getStackOffset();
            if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
        }
        Variable v = fr.getVariableContaining(off);
        if (v != null && v.getStackOffset() == off) { v.setDataType(t, SourceType.USER_DEFINED); v.setName(name, SourceType.USER_DEFINED); }
        else fr.createVariable(name, off, t, SourceType.USER_DEFINED);
    }
}
