// Declaration audit fixes: functions whose Consulair prologue saves argument registers (movem.l D0..Dn) but which had
// no committed parameters get the decompiler's parameters committed (count checked against the prologue) and named
// by type; NetOpen takes one argument, not four. Run after MacAPLTypePass.
// @category MacAPL
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLDeclFix extends GhidraScript {
    int savedArgRegs(Function f) {
        Instruction i = getInstructionAt(f.getEntryPoint());
        if (i == null || !i.toString().startsWith("link.w A6")) return -1;
        String ms = i.getNext() == null ? "" : i.getNext().toString();
        if (!ms.startsWith("movem.l {")) return -1;
        int nd = 0; for (int r = 0; r < 8; r++) if (ms.contains("D" + r + " ") || ms.contains("D" + r + "}")) nd = Math.max(nd, r + 1);
        return nd;
    }

    public void run() throws Exception {
        DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
        int fixed = 0; StringBuilder log = new StringBuilder();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.isThunk() || f.hasCustomVariableStorage() || f.getEntryPoint().getOffset() >= 0x800000L) continue;
            int nd = savedArgRegs(f);
            if (nd <= 0 || nd == 7 || f.getParameterCount() != 0) continue;
            // a user-set return type locks the signature, and the decompiler then trusts "no parameters":
            // unlock it, let the decompiler infer the arguments again, and commit them (keeping the return type)
            DataType keepRet = f.getReturnType();
            f.setSignatureSource(SourceType.DEFAULT);
            DecompileResults dr = di.decompileFunction(f, 60, monitor);
            HighFunction hf = dr == null ? null : dr.getHighFunction();
            if (hf == null) { f.setReturnType(keepRet, SourceType.USER_DEFINED); continue; }
            int n = hf.getFunctionPrototype().getNumParams();
            if (n != nd) { log.append(f.getName() + ": decompiler " + n + " vs prologue " + nd + " (kept); "); f.setReturnType(keepRet, SourceType.USER_DEFINED); continue; }
            HighFunctionDBUtil.commitParamsToDatabase(hf, true, HighFunctionDBUtil.ReturnCommitOption.NO_COMMIT, SourceType.USER_DEFINED);
            f.setReturnType(keepRet, SourceType.USER_DEFINED);
            Set<String> used = new HashSet<>();
            for (Parameter p : f.getParameters()) {
                String tn = p.getDataType().getName(), base;
                if (tn.endsWith("Handle")) base = tn.equals("Handle") ? "h" : Character.toLowerCase(tn.charAt(0)) + tn.substring(1, tn.length() - 6);
                else if (tn.equals("char *")) base = "str"; else if (tn.endsWith("*")) base = "p";
                else if (tn.matches("(int|uint|long|ulong|undefined4)")) base = "n"; else if (tn.matches("(short|ushort|undefined2|INTEGER)")) base = "w";
                else if (tn.matches("(char|byte|uchar|undefined1|Boolean)")) base = "c";
                else base = Character.toLowerCase(tn.charAt(0)) + tn.replaceAll("[^A-Za-z0-9]", "").substring(1);
                String nm = base + p.getOrdinal(); int k = 2; while (used.contains(nm)) nm = base + p.getOrdinal() + "_" + k++;
                used.add(nm);
                if (p.getName().startsWith("param_")) p.setName(nm, SourceType.USER_DEFINED);
            }
            fixed++; log.append(f.getName() + "(" + n + ") ");
        }
        di.dispose();
        // NetOpen uses only D0 (the AppleTalk port selector), not four arguments
        Function no = getGlobalFunctions("NetOpen").get(0);
        DataType APLError = currentProgram.getDataTypeManager().getDataType(new CategoryPath("/MacAPL"), "APLError");
        no.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("port", IntegerDataType.dataType, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        // functions where the decompiler infers the wrong argument count: declared from the prologue and the callers
        CategoryPath MACp = new CategoryPath("/MacOS"); DataTypeManager dm = currentProgram.getDataTypeManager();
        DataType ptr = new PointerDataType(ByteDataType.dataType, dm);
        // the NBP/ATP helpers return the pbCall result / ioResult in D0 (NetOpen tests it); NBP_RegisterName's D0/D1
        // are the MPP retry interval and count (pb+$1C/$1D), D2 the names-table entry
        DataType osErr = dm.getDataType(MACp, "OSErr"); if (osErr == null) osErr = ShortDataType.dataType;
        Object[][] manual = {
            {"ReturnZero", new Object[][] {{"unused", IntegerDataType.dataType}}},
            {"RectMinusScrollBars", new Object[][] {{"w", dm.getDataType(MACp, "WindowPtr")}, {"r", new PointerDataType(dm.getDataType(MACp, "Rect"), dm)}}},
            {"ListHasSelection", new Object[][] {{"list", dm.getDataType(MACp, "ListHandle")}}},
            {"NBP_RegisterName", new Object[][] {{"interval", IntegerDataType.dataType}, {"count", IntegerDataType.dataType}, {"nte", ptr}}, osErr},
            {"NBP_RemoveName", new Object[][] {{"entityName", ptr}}, osErr},
            {"ATP_OpenSocket", new Object[][] {{"socketOut", ptr}}, osErr},
            {"ATP_CloseSocket", new Object[][] {{"socket", IntegerDataType.dataType}}, osErr}};
        for (Object[] m : manual) for (Function f : getGlobalFunctions((String) m[0])) {
            List<Variable> ps = new ArrayList<>();
            for (Object[] p : (Object[][]) m[1]) ps.add(new ParameterImpl((String) p[0], (DataType) p[1], currentProgram));
            DataType rt = m.length > 2 ? (DataType) m[2] : f.getReturnType();
            f.updateFunction("__consulair", new ReturnParameterImpl(rt, currentProgram), ps,
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        }
        // name/declaration review of the medium-confidence names
        for (Function f : getGlobalFunctions("RectMinusScrollBars"))
            f.setComment("Meant to set *r to w's portRect minus the scroll bars; instead it stores &w->portRect into r's own slot and "
                + "subtracts 15 from that rect's bottom/right, so it shrinks the window's portRect and never writes *r (latent: only the "
                + "unreferenced NewWindowTE calls it)");
        DataType KA = currentProgram.getDataTypeManager().getDataType(new CategoryPath("/MacAPL"), "ScalarKernelArgs");
        for (Function f : getGlobalFunctions("CopyScalarConvert")) if (KA != null) {
            f.updateFunction("__consulair", new ReturnParameterImpl(f.getReturnType(), currentProgram),
                List.of(new ParameterImpl("args", new PointerDataType(KA, currentProgram.getDataTypeManager()), currentProgram)),
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            f.setComment("Copy elements with type conversion (the reduce/scan identity path), using the ScalarKernelArgs block; float to "
                + "int with the quad-CT integer check");
        }
        Function s5 = getFunctionAt(toAddr(0x2708F0L));
        if (s5 != null) { s5.setName("StubNotAvailable5", SourceType.USER_DEFINED); s5.setComment("returns errNotInThisVersion; unreferenced"); }
        // GetBit sign-extends its 0/1 result to a long (ext.w / ext.l), and callers read all 32 bits
        for (Function f : getGlobalFunctions("GetBit")) f.setReturnType(IntegerDataType.dataType, SourceType.USER_DEFINED);
        // globals that had a name but no data type: types from their access widths and roles
        DataTypeManager gm = currentProgram.getDataTypeManager(); CategoryPath GA = new CategoryPath("/MacAPL"), GM = new CategoryPath("/MacOS");
        Object[][] gt = {{0x7FEE4EL, IntegerDataType.dataType}, {0x7FEE1EL, ByteDataType.dataType}, {0x7FEE16L, IntegerDataType.dataType},
            {0x7FEDECL, UnsignedShortDataType.dataType}, {0x7FEDE8L, gm.getDataType(GM, "StringHandle")}, {0x7FEDE4L, UnsignedIntegerDataType.dataType},
            {0x7FEDE0L, ShortDataType.dataType}, {0x7FEDDAL, ShortDataType.dataType}, {0x7FEDD6L, gm.getDataType(GM, "GrafPtr")},
            {0x7FEDCCL, IntegerDataType.dataType}, {0x7FEDA4L, ShortDataType.dataType}, {0x7FED7AL, ShortDataType.dataType},
            {0x7FFB9EL, gm.getDataType(GA, "APLValueHandle")}, {0x7FFAF6L, gm.getDataType(GM, "Handle")}, {0x7FF79CL, ShortDataType.dataType},
            {0x7FF798L, IntegerDataType.dataType}, {0x7FF12EL, ShortDataType.dataType}};
        for (Object[] x : gt) {
            ghidra.program.model.address.Address ga = toAddr((Long) x[0]); DataType t = (DataType) x[1];
            if (t == null) continue;
            Data old = getDataAt(ga);
            if (old != null && old.getDataType().getLength() == t.getLength() && old.getDataType().getName().equals(t.getName())) continue;
            currentProgram.getListing().clearCodeUnits(ga, ga.add(t.getLength() - 1), false);
            createData(ga, t);
        }
        // traps used without a prototype, and one function with no calling convention
        DataTypeManager dtm = currentProgram.getDataTypeManager(); CategoryPath MAC = new CategoryPath("/MacOS");
        Object[][] traps = {{"_HideWindow", new Object[][] {{"theWindow", dtm.getDataType(MAC, "WindowPtr")}}},
            {"_EnableItem", new Object[][] {{"theMenu", dtm.getDataType(MAC, "MenuHandle")}, {"item", ShortDataType.dataType}}}};
        for (Object[] t : traps) for (Function f : getGlobalFunctions((String) t[0])) {
            List<Variable> ps = new ArrayList<>();
            for (Object[] p : (Object[][]) t[1]) ps.add(new ParameterImpl((String) p[0], (DataType) p[1], currentProgram));
            f.updateFunction("__toolboxtrap", new ReturnParameterImpl(VoidDataType.dataType, currentProgram), ps,
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        }
        for (Function f : getGlobalFunctions("CloseReferenceWindow")) f.setCallingConvention("__consulair");
        println("parameters committed for " + fixed + " functions: " + log);
    }
}
