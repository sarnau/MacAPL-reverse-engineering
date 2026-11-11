// Prototypes for MacAPL's value routines and the Consulair Mac C runtime helpers,
// plus APLError as the result type of every error-returning routine.
//  - value stack / value runtime: PushValue, PopValue, PeekValue, PopAndDispose,
//    NewValue, DisposeValue, DisposeIfTemp, ValueCount, GetBit, SetBit, AppendData
//  - runtime helpers with register interfaces (bit fields, strings, pbCall, float
//    conversions, CatchSignal/Signal) and the SANE wrappers with stack arguments
//    (extended argument by value at SP+4, result pointer after the arguments, caller pops)
//  - APLError on the routines listed in ghidra/error_routines.json (find_error_returns.py)
// Run after MacAPLExecTypes.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.*;
import ghidra.program.model.symbol.*;
import com.google.gson.*;
import java.nio.file.*;
import java.util.*;

public class MacAPLRuntime extends GhidraScript {
    static final String DIR = "/Users/sarnau/Downloads/MacAPL/Extracted/MacAPL/ghidra/";
    static final CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
    DataTypeManager dtm;
    DataType apl(String n) { return dtm.getDataType(APL, n); }
    DataType mac(String n) { return dtm.getDataType(MAC, n); }
    DataType ptr(DataType t) { return new PointerDataType(t, dtm); }

    VariableStorage reg(String r, int size) throws Exception {
        String n = r;
        if (r.startsWith("D") && size == 2) n = r + "w"; else if (r.startsWith("D") && size == 1) n = r + "b";
        return new VariableStorage(currentProgram, currentProgram.getRegister(n));
    }
    VariableStorage stk(int off, int size) throws Exception { return new VariableStorage(currentProgram, off, size); }

    String model(String name, String killed) {
        Set<String> k = new HashSet<>(Arrays.asList(killed.split(" ")));
        StringBuilder u = new StringBuilder(), kb = new StringBuilder();
        for (String r : "D0 D1 D2 D3 D4 D5 D6 D7 A0 A1 A2 A3 A4 A5 A6 SP".split(" "))
            (k.contains(r) ? kb : u).append("<register name=\"").append(r).append("\"/>");
        return "<prototype name=\"" + name + "\" extrapop=\"4\" stackshift=\"4\">\n"
            + "  <input><pentry minsize=\"1\" maxsize=\"500\" align=\"2\"><addr offset=\"4\" space=\"stack\"/></pentry></input>\n"
            + "  <output><pentry minsize=\"1\" maxsize=\"4\"><register name=\"D0\"/></pentry></output>\n"
            + "  <unaffected>" + u + "</unaffected>\n  <killedbycall>" + kb + "</killedbycall>\n</prototype>\n";
    }

    /** custom-storage prototype: params = {name, type, storage}, ret = {type, storage} or null */
    Function custom(long addr, String name, String conv, Object[] ret, Object[][] params, String comment, boolean noReturn) throws Exception {
        Address a = toAddr(addr);
        Function f = getFunctionAt(a);
        if (f == null) {
            if (getInstructionAt(a) == null) disassemble(a);
            f = createFunction(a, name);
            if (f == null) { println("could not create " + name); return null; }
        }
        List<Variable> ps = new ArrayList<>();
        for (Object[] p : params) ps.add(new ParameterImpl((String) p[0], (DataType) p[1], (VariableStorage) p[2], currentProgram));
        ReturnParameterImpl rp = ret == null ? new ReturnParameterImpl(VoidDataType.dataType, VariableStorage.VOID_STORAGE, currentProgram)
                                             : new ReturnParameterImpl((DataType) ret[0], (VariableStorage) ret[1], currentProgram);
        f.updateFunction(conv, rp, ps, Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
        f.setStackPurgeSize(0);
        f.setName(name, SourceType.USER_DEFINED);
        if (comment != null) f.setComment(comment);
        f.setNoReturn(noReturn);
        return f;
    }

    void consulair(long addr, String name, DataType ret, Object[][] params) throws Exception {
        Function f = getFunctionAt(toAddr(addr));
        List<Variable> ps = new ArrayList<>();
        for (Object[] p : params) ps.add(new ParameterImpl((String) p[0], (DataType) p[1], currentProgram));
        f.updateFunction("__consulair", new ReturnParameterImpl(ret, currentProgram), ps,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setName(name, SourceType.USER_DEFINED);
    }

    void setLocal(long faddr, int off, DataType t, String name) throws Exception {
        StackFrame fr = getFunctionAt(toAddr(faddr)).getStackFrame();
        for (Variable old : fr.getStackVariables()) {
            int o = old.getStackOffset();
            if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
        }
        Variable v = fr.getVariableContaining(off);
        if (v != null && v.getStackOffset() == off) { v.setDataType(t, SourceType.USER_DEFINED); v.setName(name, SourceType.USER_DEFINED); }
        else fr.createVariable(name, off, t, SourceType.USER_DEFINED);
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType, sh = ShortDataType.dataType,
                 ush = UnsignedShortDataType.dataType, by = ByteDataType.dataType, ch = CharDataType.dataType;
        DataType APLError = apl("APLError"), H = apl("APLValueHandle"), APLType = apl("APLType"),
                 VSH = apl("ValueStackHandle"), VS = apl("ValueStack");
        DataType X = mac("extended80"), XP = ptr(X), F4 = ptr(Float4DataType.dataType), F8 = ptr(Float8DataType.dataType),
                 CP = ptr(LongLongDataType.dataType), BitMap = mac("BitMap"), Bool = mac("Boolean");

        ghidra.program.database.SpecExtension ext = new ghidra.program.database.SpecExtension(currentProgram);
        ext.addReplaceCompilerSpecExtension(model("__consulair_fp", "D0 D7"), monitor);              // conversions, bit fields
        ext.addReplaceCompilerSpecExtension(model("__consulair_str", "D0 D1 A0 A1"), monitor);       // CtoPStr / PtoCStr
        ext.addReplaceCompilerSpecExtension(model("__consulair_pb", "D0 D1 D2 A0 A1"), monitor);     // pbCall
        ext.addReplaceCompilerSpecExtension(model("__consulair_sane", "D0 D1 D2 D6 D7 A0 A1 A2"), monitor); // SANE wrappers
        ext.addReplaceCompilerSpecExtension(model("__consulair_sig", "D0 A0 A1"), monitor);          // CatchSignal / Signal

        // ---- 1. value stack and value runtime (CODE 5)
        consulair(0x512D8L, "PushValue", APLError, new Object[][] {{"value", H}});
        consulair(0x51362L, "PopValue", APLError, new Object[][] {{"value", ptr(H)}});
        consulair(0x51452L, "PeekValue", APLError, new Object[][] {{"value", ptr(H)}, {"depth", lg}});
        consulair(0x51422L, "PopAndDispose", APLError, new Object[][] {});
        consulair(0x50334L, "NewValue", APLError, new Object[][] {{"result", ptr(H)}, {"name", ptr(ch)}, {"type", APLType}, {"rank", by}, {"count", ulg}});
        consulair(0x50B6EL, "DisposeValue", APLError, new Object[][] {{"value", H}});
        consulair(0x50EA2L, "DisposeIfTemp", APLError, new Object[][] {{"value", H}});
        consulair(0x50ECCL, "ValueCount", lg, new Object[][] {{"value", H}});
        consulair(0x5101CL, "GetBit", Bool, new Object[][] {{"bits", ptr(BitMap)}, {"index", ulg}});
        consulair(0x51096L, "SetBit", VoidDataType.dataType, new Object[][] {{"bits", ptr(BitMap)}, {"index", ulg}, {"on", lg}});
        consulair(0x5121CL, "AppendData", APLError, new Object[][] {{"value", H}, {"data", ptr(VoidDataType.dataType)}, {"length", lg}});
        DataType hp = ptr(H);
        setLocal(0x51362L, -0x24, hp, "elem"); setLocal(0x51362L, -0x20, H, "popped"); setLocal(0x51362L, -0x1C, APLError, "err");
        setLocal(0x51362L, -0x18, lg, "newCount"); setLocal(0x51362L, -0x14, VSH, "stack"); setLocal(0x51362L, -0x10, hp, "valueArg");
        setLocal(0x51452L, -0x24, hp, "elem"); setLocal(0x51452L, -0x1C, ptr(VS), "stackPtr"); setLocal(0x51452L, -0x18, VSH, "stack");
        setLocal(0x51452L, -0x14, hp, "valueArg"); setLocal(0x51452L, -0x10, lg, "depthArg");

        // ---- 2. Consulair runtime helpers (CODE 1)
        custom(0x1010EL, "CatchSignal", "__consulair_sig", new Object[] {lg, reg("D0", 4)}, new Object[][] {},
            "setjmp: saves SP at -8(a6) and the return address at -4(a6) of the caller; returns 0, or later the Signal code", false);
        custom(0x1011EL, "Signal", "__consulair_sig", null, new Object[][] {{"code", lg, reg("D0", 4)}},
            "longjmp: unwinds to the nearest frame whose -4(a6) is not its own A6 and returns code from CatchSignal there", true);
        custom(0x101DEL, "_GETBITS", "__consulair_fp", new Object[] {ulg, reg("D0", 4)},
            new Object[][] {{"base", ptr(VoidDataType.dataType), reg("A0", 4)}, {"desc", ush, reg("D0", 2)}},
            "C bit-field read: desc = bit offset << 8 | width", false);
        // _SETBITS saves D0-D5/A0 and changes only D7; MacAPL only writes 1-bit fields (value = low byte of D0)
        ext.addReplaceCompilerSpecExtension(model("__consulair_setbits", "D7"), monitor);
        custom(0x10218L, "_SETBITS", "__consulair_setbits", null,
            new Object[][] {{"base", ptr(VoidDataType.dataType), reg("A0", 4)}, {"desc", ush, reg("D7", 2)}, {"value", UnsignedCharDataType.dataType, reg("D0", 1)}},
            "C bit-field write: desc = bit offset (from the MSB of *base) << 8 | width; only D7 changes", false);
        custom(0x10280L, "CtoPStr", "__consulair_str", null, new Object[][] {{"s", ptr(ch), reg("D0", 4)}}, "C string -> Pascal string, in place", false);
        custom(0x1029CL, "PtoCStr", "__consulair_str", new Object[] {ptr(ch), reg("A0", 4)},
            new Object[][] {{"s", mac("StringPtr") != null ? mac("StringPtr") : ptr(by), reg("D0", 4)}}, "Pascal string -> C string, in place; returns s in A0", false);
        custom(0x102B4L, "pbCall", "__consulair_pb", new Object[] {mac("OSErr"), reg("D0", 2)},
            new Object[][] {{"pb", mac("ParmBlkPtr"), reg("D0", 4)}, {"async", Bool, reg("D1", 1)}, {"trapWord", ush, reg("D2", 2)}, {"selector", sh, reg("D3", 2)}},
            "File Manager call through a self-modified trap word (async sets bit 10)", false);
        // float -> integer (value pointed to by A0), clamped to the target range
        Object[][] toInt = {{0x10366L, "_X2C", XP, lg}, {0x1036EL, "_X2I", XP, lg}, {0x10376L, "_X2L", XP, lg}, {0x103D4L, "_X2U", XP, ulg},
            {0x10342L, "_F2C", F4, lg}, {0x10348L, "_F2I", F4, lg}, {0x1034EL, "_F2L", F4, lg}, {0x103C8L, "_F2U", F4, ulg},
            {0x10354L, "_D2C", F8, lg}, {0x1035AL, "_D2I", F8, lg}, {0x10360L, "_D2L", F8, lg}, {0x103CEL, "_D2U", F8, ulg},
            {0x102D2L, "_CP2C", CP, lg}, {0x102D8L, "_CP2I", CP, lg}, {0x102EEL, "_CP2L", CP, lg}, {0x10382L, "_CP2U", CP, ulg}};
        for (Object[] c : toInt)
            custom((Long) c[0], (String) c[1], "__consulair_fp", new Object[] {c[3], reg("D0", 4)},
                new Object[][] {{"x", (DataType) c[2], reg("A0", 4)}}, "SANE: *x -> integer (truncated, clamped)", false);
        // integer -> float (*dst = value)
        Object[][] toFlt = {{0x1044EL, "_C2X", ch, XP}, {0x10450L, "_I2X", sh, XP}, {0x10452L, "_L2X", lg, XP},
            {0x1043AL, "_C2F", ch, F4}, {0x1043CL, "_I2F", sh, F4}, {0x1043EL, "_L2F", lg, F4},
            {0x10444L, "_C2D", ch, F8}, {0x10446L, "_I2D", sh, F8}, {0x10448L, "_L2D", lg, F8},
            {0x10410L, "_C2CP", ch, CP}, {0x10412L, "_I2CP", sh, CP}, {0x10414L, "_L2CP", lg, CP}};
        for (Object[] c : toFlt)
            custom((Long) c[0], (String) c[1], "__consulair_fp", null,
                new Object[][] {{"value", (DataType) c[2], reg("D0", ((DataType) c[2]).getLength())}, {"dst", (DataType) c[3], reg("A0", 4)}},
                "SANE: *dst = value (A0 preserved)", false);
        Object[][] neg = {{0x10480L, "_NEGX", XP}, {0x10474L, "_NEGD", F8}, {0x1047AL, "_NEGF", F4}, {0x10462L, "_NEGCP", CP}};
        for (Object[] c : neg)
            custom((Long) c[0], (String) c[1], "__consulair_fp", null,
                new Object[][] {{"src", (DataType) c[2], reg("A0", 4)}, {"dst", (DataType) c[2], reg("A1", 4)}}, "SANE: *dst = -*src", false);
        // 32-bit divide returns both results: quotient in D1, remainder in D0 (LDIVx and LMODx share the code)
        for (Object[] d : new Object[][] {{0x1016EL, "LDIVS", lg, "DivResult"}, {0x10194L, "LDIVU", ulg, "UDivResult"}}) {
            DataType t = (DataType) d[2];
            StructureDataType s = new StructureDataType(APL, (String) d[3], 0, dtm);
            s.add(t, "quot", "D1"); s.add(t, "rem", "D0");
            s.setDescription("Consulair 32-bit divide result: quotient in D1, remainder in D0");
            DataType S = dtm.addDataType(s, DataTypeConflictHandler.REPLACE_HANDLER);
            custom((Long) d[0], (String) d[1], "__consulair_rt", new Object[] {S, new VariableStorage(currentProgram,
                    currentProgram.getRegister("D1"), currentProgram.getRegister("D0"))},
                new Object[][] {{"divisor", t, reg("D0", 4)}, {"dividend", t, reg("D1", 4)}},
                "dividend / divisor: .quot (D1) and .rem (D0); the LMOD entry point is the same code", false);
        }
        // str2dec's hand-written scanner (CODE 1 $04A0) and its local subroutines keep their state in
        // D1-D6/A0-A3; the subroutines change only the registers listed in __consulair_scan
        ext.addReplaceCompilerSpecExtension(model("__consulair_scan", "D0 D1 D2 D4 A0 A2"), monitor);
        Object[][] scan = {{0x10574L, "ScanStoreDigit", "store digit D0 into the decimal record, then ScanNextChar"},
            {0x1058CL, "ScanNextChar", "D0 = next character (A0 advances, A3 = end); compares it with '0'"},
            {0x10730L, "ScanNextUpper", "ScanNextChar, folded to upper case, compared with D3"},
            {0x10748L, "HexDigitChar", "D0 = hex digit character for the low nibble of D3"}};
        for (Object[] s : scan)
            custom((Long) s[0], (String) s[1], "__consulair_scan", new Object[] {ch, reg("D0", 1)}, new Object[][] {}, (String) s[2], false);
        Function scanner = getFunctionAt(toAddr(0x104A0L));
        if (scanner != null) { scanner.setName("str2decScan", SourceType.USER_DEFINED);
            scanner.setComment("SANE-style str2dec scanner (Consulair library, hand-written assembly; stack arguments)"); }
        Function x2b = getFunctionAt(toAddr(0x1040AL));
        if (x2b != null) x2b.setComment("SANE: compares *A0 with 0; the result is only in the condition codes (Z set if zero), so no prototype");

        // ---- 3. SANE wrappers: extended x by value at SP+4, result pointer after the arguments, caller pops
        Object[][] unary = {{0x1075CL, "SqrtX", "FOSQRT"}, {0x1077CL, "RintX", "FORTI"}, {0x10784L, "TruncX", "FOTTI"},
            {0x1078CL, "LogbX", "FOLOGB"}, {0x10794L, "AbsX", "FOABS"}, {0x108DAL, "LnX", "FOLNX"}, {0x108ECL, "Ln1X", "FOLN1X"},
            {0x108F4L, "Log2X", "FOLOG2X"}, {0x108FCL, "Log21X", "FOLOG21X"}, {0x10904L, "ExpX", "FOEXPX"}, {0x1090CL, "Exp1X", "FOEXP1X"},
            {0x10914L, "Exp2X", "FOEXP2X"}, {0x1091CL, "Exp21X", "FOEXP21X"}, {0x10924L, "SinX", "FOSINX"}, {0x1092CL, "CosX", "FOCOSX"},
            {0x10934L, "TanX", "FOTANX"}, {0x1093CL, "AtanX", "FOATANX"}};
        for (Object[] u : unary)
            custom((Long) u[0], (String) u[1], "__consulair_sane", null,
                new Object[][] {{"x", X, stk(4, 10)}, {"result", XP, stk(14, 4)}}, "SANE " + u[2] + ": *result = f(x)", false);
        custom(0x10808L, "CopySignX", "__consulair_sane", null, new Object[][] {{"x", X, stk(4, 10)}, {"y", X, stk(14, 10)}, {"result", XP, stk(24, 4)}}, "SANE FOCPYSGN", false);
        custom(0x10958L, "XpwrY", "__consulair_sane", null, new Object[][] {{"x", X, stk(4, 10)}, {"y", X, stk(14, 10)}, {"result", XP, stk(24, 4)}}, "SANE Elems FOXPWRY: *result = x^y", false);
        custom(0x10976L, "XpwrI", "__consulair_sane", null, new Object[][] {{"x", X, stk(4, 10)}, {"i", lg, stk(14, 4)}, {"result", XP, stk(18, 4)}}, "SANE Elems FOXPWRI: *result = x^i (low 16 bits of i)", false);
        custom(0x10882L, "ScalbX", "__consulair_sane", null, new Object[][] {{"n", lg, stk(4, 4)}, {"x", X, stk(8, 10)}, {"result", XP, stk(18, 4)}}, "SANE FOSCALB: *result = x * 2^n", false);
        custom(0x10944L, "RandomX", "__consulair_sane", null, new Object[][] {{"seed", XP, reg("D0", 4)}, {"result", XP, stk(4, 4)}}, "SANE Elems FORANDX: advances *seed (16807 * seed mod 2^31-1), *result = new seed", false);
        custom(0x109CEL, "InfX", "__consulair_sane", null, new Object[][] {{"result", XP, stk(4, 4)}}, "*result = +infinity", false);
        custom(0x109E0L, "PiX", "__consulair_sane", null, new Object[][] {{"result", XP, stk(4, 4)}}, "*result = pi", false);
        custom(0x109F2L, "Dec2X", "__consulair_sane", null, new Object[][] {{"d", ptr(mac("Decimal")), reg("D0", 4)}, {"result", XP, stk(4, 4)}}, "SANE FOD2B: *result = decimal record *d", false);

        // ---- 4. APLError on error-returning routines
        JsonArray list = JsonParser.parseString(new String(Files.readAllBytes(Paths.get(DIR + "error_routines.json")))).getAsJsonArray();
        DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
        int typed = 0, committed = 0, failed = 0;
        for (JsonElement e : list) {
            Function f = getFunctionAt(toAddr(e.getAsJsonObject().get("addr").getAsString()));
            if (f == null) { failed++; continue; }
            if (f.getSignatureSource() == SourceType.DEFAULT) {          // lock the inferred parameters first
                DecompileResults r = di.decompileFunction(f, 60, monitor);
                if (r.decompileCompleted()) {
                    HighFunctionDBUtil.commitParamsToDatabase(r.getHighFunction(), true, HighFunctionDBUtil.ReturnCommitOption.NO_COMMIT, SourceType.ANALYSIS);
                    committed++;
                } else { failed++; continue; }
            }
            f.setReturnType(APLError, SourceType.USER_DEFINED);
            typed++;
        }
        di.dispose();
        println("value routines typed; runtime helpers typed; APLError on " + typed + " routines (" + committed + " had their inferred parameters committed, " + failed + " skipped)");
    }
}
