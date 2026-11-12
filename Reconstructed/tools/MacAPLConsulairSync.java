// Bring the Ghidra program in line with what the Consulair rebuild established (consulair/,
// consulair/lib/README.md, consulair/link/README.md), so that MacAPLGenHeaders.java gives back
// the hand-corrected tools/gen/ files instead of undoing them.
//
// Driven by the gen files: for every row of tools/gen/gen_protos.tsv the function at that address
// gets the row's name, prototype (result and parameter types and names) and the first line of
// its plate comment; every row of gen_globals.tsv and every low-memory line of gen_globals.h sets
// the label, data type and EOL comment of that global. Only what differs is changed.
// In addition (not in the gen files' scope): PrLink's entry points in CODE 12 that Ghidra had no
// function for (and Pr_12, the internal routine formerly called PrSetErrFromResErr), PrLink.Asm's
// local labels, and comments on the two dead jump-table entries (ReturnZero, SFPutFile).
// Idempotent. Prints every change.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class MacAPLConsulairSync extends GhidraScript {
    static final String GEN = "/Users/sarnau/Downloads/MacAPL/Reconstructed/tools/gen/";
    // Ghidra's comment is newer than the gen file's (it names the reference the gen file lacks)
    static final Set<String> KEEP_GHIDRA_COMMENT = new HashSet<>(Arrays.asList("ScrollStepAction"));
    DataTypeManager dtm;
    int changes = 0;

    // ---- C rendering: the same as MacAPLGenHeaders.java ----
    String cn(DataType d, String v) {
        if (d instanceof Pointer) { DataType t = ((Pointer) d).getDataType(); if (t == null) return "void *" + v;
            if (t instanceof FunctionDefinition) return cn(t, "(*" + v + ")");
            if (t instanceof Array) return cn(t, "(*" + v + ")"); return cn(t, "*" + v); }
        if (d instanceof Array) { Array a = (Array) d; return cn(a.getDataType(), v + "[" + a.getNumElements() + "]"); }
        if (d instanceof FunctionDefinition && v.startsWith("(")) { FunctionDefinition f = (FunctionDefinition) d; StringBuilder s = new StringBuilder();
            ParameterDefinition[] p = f.getArguments(); for (int i = 0; i < p.length; i++) { if (i > 0) s.append(", "); s.append(cn(p[i].getDataType(), p[i].getName())); } if (p.length == 0) s.append("void");
            return cn(f.getReturnType(), v + "(" + s + ")"); }
        String n = base(d); return v.isEmpty() ? n : n + " " + v; }
    String base(DataType d) { String n = d.getName();
        if (d instanceof ghidra.program.model.data.Enum || d instanceof Composite || d instanceof TypeDef || d instanceof FunctionDefinition) {
            if (d instanceof Composite && d.getCategoryPath().toString().equals("/MacAPL")) return (d instanceof Union ? "union " : "struct ") + n; return n; }
        switch (n) { case "undefined": case "undefined1": case "byte": case "uchar": return "unsigned char"; case "undefined2": case "ushort": case "word": return "unsigned short";
            case "undefined4": case "uint": case "dword": return "unsigned long"; case "int": return "long"; case "bool": return "Boolean"; case "pointer": return "void *"; case "void": return "void"; case "char": return "char"; case "short": return "short"; case "sbyte": return "signed char"; case "longlong": return "long long"; case "float": return "float"; case "double": return "double";
            case "undefined8": return "unsigned long long"; }
        return n; }
    String proto(Function f, String name) {
        StringBuilder s = new StringBuilder(); Parameter[] ps = f.getParameters();
        for (int i = 0; i < ps.length; i++) { if (i > 0) s.append(", "); s.append(cn(ps[i].getDataType(), ps[i].getName())); }
        if (ps.length == 0) s.append("void");
        return cn(f.getReturnType(), name + "(" + s + ")"); }

    // ---- C parsing: a type spelled as MacAPLGenHeaders spells it ----
    DataType t(String name) {
        for (String cat : new String[] {"/MacAPL", "/MacOS", "/"}) { DataType d = dtm.getDataType(new CategoryPath(cat), name); if (d != null) return d; }
        List<DataType> l = new ArrayList<>(); dtm.findDataTypes(name, l);
        if (l.isEmpty()) throw new RuntimeException("no type " + name);
        return l.get(0); }
    DataType parseType(String s) {
        s = s.trim(); int ptr = 0;
        Matcher am = Pattern.compile("^(.*?)\\s*\\[(\\d+)\\]$").matcher(s);
        if (am.matches()) { DataType e = parseType(am.group(1)); return new ArrayDataType(e, Integer.parseInt(am.group(2)), e.getLength(), dtm); }
        while (s.endsWith("*")) { ptr++; s = s.substring(0, s.length() - 1).trim(); }
        s = s.replaceFirst("^(struct|union) ", "");
        DataType d;
        switch (s) {
            case "long": d = IntegerDataType.dataType; break;
            case "unsigned long": d = UnsignedIntegerDataType.dataType; break;
            case "short": d = ShortDataType.dataType; break;
            case "unsigned short": d = UnsignedShortDataType.dataType; break;
            case "char": d = CharDataType.dataType; break;
            case "unsigned char": d = UnsignedCharDataType.dataType; break;
            case "signed char": d = SignedByteDataType.dataType; break;
            case "void": d = VoidDataType.dataType; break;
            case "Boolean": d = BooleanDataType.dataType; break;
            default: d = t(s);
        }
        for (int i = 0; i < ptr; i++) d = new PointerDataType(d, dtm);
        return d; }
    // "type name[dims]" -> {type, name}
    Object[] parseDecl(String decl) {
        Matcher m = Pattern.compile("^(.*?)\\b(\\w+)((?:\\[\\d+\\])*)$").matcher(decl.trim());
        if (!m.matches()) throw new RuntimeException("cannot parse " + decl);
        DataType d = parseType(m.group(1));
        Matcher dm = Pattern.compile("\\[(\\d+)\\]").matcher(m.group(3));
        List<Integer> dims = new ArrayList<>(); while (dm.find()) dims.add(Integer.parseInt(dm.group(1)));
        for (int i = dims.size() - 1; i >= 0; i--) d = new ArrayDataType(d, dims.get(i), d.getLength(), dtm);
        return new Object[] {d, m.group(2)}; }
    List<String> splitTop(String s) {
        List<String> out = new ArrayList<>(); int depth = 0, st = 0;
        for (int i = 0; i < s.length(); i++) { char c = s.charAt(i);
            if (c == '(') depth++; else if (c == ')') depth--;
            else if (c == ',' && depth == 0) { out.add(s.substring(st, i).trim()); st = i + 1; } }
        out.add(s.substring(st).trim()); return out; }

    void log(String s) { println(s); changes++; }

    // ---- storage of a narrowed/widened value at the same place (custom-storage functions) ----
    VariableStorage resize(VariableStorage old, int size) throws Exception {
        if (old.isStackStorage()) { int off = old.getStackOffset(); int slot = off & ~3;
            return new VariableStorage(currentProgram, size < 4 ? slot + 4 - size : slot, size); }
        if (old.isRegisterStorage()) { Register b = old.getRegister().getBaseRegister();
            Register r = size >= 4 ? b : currentProgram.getRegister(b.getName() + (size == 2 ? "w" : "b"));
            return new VariableStorage(currentProgram, r); }
        throw new RuntimeException("cannot resize " + old); }

    void applyProto(Function f, String name, String want) throws Exception {
        int k = want.indexOf(name + "(");
        String retS = want.substring(0, k).trim();
        String args = want.substring(k + name.length() + 1, want.lastIndexOf(')'));
        List<String> as = args.equals("void") ? new ArrayList<>() : splitTop(args);
        Parameter[] old = f.getParameters();
        DataType rt = cn(f.getReturnType(), "").equals(retS) ? f.getReturnType() : parseType(retS);
        List<String> names = new ArrayList<>(); List<DataType> types = new ArrayList<>();
        for (int i = 0; i < as.size(); i++) {
            String a = as.get(i);
            if (i < old.length && cn(old[i].getDataType(), old[i].getName()).equals(a)) { names.add(old[i].getName()); types.add(old[i].getDataType()); continue; }
            if (a.contains("(")) throw new RuntimeException(f.getName() + ": function-pointer parameter not handled: " + a);
            Object[] d = parseDecl(a); names.add((String) d[1]); types.add((DataType) d[0]);
        }
        // a parameter name a local already uses: rename the local
        for (Variable v : f.getLocalVariables()) if (names.contains(v.getName())) {
            String n = v.getName() + "_l"; println("  " + f.getName() + ": local " + v.getName() + " -> " + n); v.setName(n, SourceType.USER_DEFINED); }
        String cc = f.getCallingConventionName();
        if (f.hasCustomVariableStorage()) {
            if (as.size() != old.length) throw new RuntimeException(f.getName() + ": parameter count change on custom storage");
            List<ParameterImpl> ps = new ArrayList<>();
            for (int i = 0; i < old.length; i++) {
                VariableStorage st = old[i].getVariableStorage();
                if (types.get(i).getLength() != old[i].getLength()) st = resize(st, types.get(i).getLength());
                ps.add(new ParameterImpl(names.get(i), types.get(i), st, currentProgram));
            }
            VariableStorage rs = f.getReturn().getVariableStorage();
            if (rt.getLength() != f.getReturnType().getLength() && !(rt instanceof VoidDataType)) rs = resize(rs, rt.getLength());
            f.updateFunction(cc, new ReturnParameterImpl(rt, rs, currentProgram), ps, Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
        } else {
            List<ParameterImpl> ps = new ArrayList<>();
            for (int i = 0; i < names.size(); i++) ps.add(new ParameterImpl(names.get(i), types.get(i), currentProgram));
            f.updateFunction(cc, new ReturnParameterImpl(rt, currentProgram), ps, Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        }
    }

    void setPlateFirstLine(Function f, String first) {
        String c = f.getComment(); String cur = c == null ? "" : c.split("\n")[0];
        if (cur.equals(first)) return;
        int nl = c == null ? -1 : c.indexOf('\n');
        String nc = first + (nl >= 0 ? c.substring(nl) : "");
        f.setComment(nc.isEmpty() ? null : nc);
        log("comment " + f.getName() + ": '" + cur + "' -> '" + first + "'");
    }

    void protos() throws Exception {
        for (String l : Files.readAllLines(Paths.get(GEN + "gen_protos.tsv"))) {
            String[] r = l.split("\t", -1);
            Address a = toAddr(Long.parseLong(r[1], 16)); String name = r[2], want = r[3], cm = r.length > 5 ? r[5] : "";
            if (a.getOffset() == 0xC0196L) continue;  // PrSetErrFromResErr: PrLink's Pr_12, see prlink()
            Function f = getFunctionAt(a);
            if (f == null) { println("MISSING function at " + a + " " + name); continue; }
            if (!f.getName().equals(name)) { log("rename " + a + " " + f.getName() + " -> " + name); f.setName(name, SourceType.USER_DEFINED); }
            String have = proto(f, name);
            if (!have.equals(want)) {
                applyProto(f, name, want);
                String now = proto(f, name);
                log("proto " + name + ": " + have + "  ->  " + now + (now.equals(want) ? "" : "   !! wanted " + want));
            }
            if (!KEEP_GHIDRA_COMMENT.contains(name)) setPlateFirstLine(f, cm);
        }
    }

    void global(Address a, String name, DataType want, String cm, boolean lowmem) throws Exception {
        Symbol s = getSymbolAt(a);
        if (s == null || !s.getName().equals(name)) {
            log("label " + a + " " + (s == null ? "-" : s.getName()) + " -> " + name);
            if (s == null || s.getSource() == SourceType.DEFAULT) createLabel(a, name, true, SourceType.USER_DEFINED);
            else s.setName(name, SourceType.USER_DEFINED);
        }
        Data d = getDataAt(a);
        String have = d == null ? "unsigned char" : cn(d.getDataType(), "");
        if (!have.equals(cn(want, ""))) {
            clearListing(a, a.add(want.getLength() - 1));
            createData(a, want);
            log("type " + name + ": " + have + " -> " + cn(want, ""));
        }
        String ec = currentProgram.getListing().getComment(CodeUnit.EOL_COMMENT, a);
        String norm = ec == null ? "" : ec.replace('\n', ' ').replace('\t', ' ');
        if (!norm.equals(cm)) {
            if (lowmem && ec == null && cm.isEmpty()) return;
            setEOLComment(a, cm.isEmpty() ? null : cm);
            log("eol " + name + ": '" + norm + "' -> '" + cm + "'");
        }
    }

    void globals() throws Exception {
        for (String l : Files.readAllLines(Paths.get(GEN + "gen_globals.tsv"))) {
            String[] r = l.split("\t", -1);
            Object[] d = parseDecl(r[2]);
            if (!d[1].equals(r[1])) throw new RuntimeException("name mismatch " + l);
            global(toAddr(Long.parseLong(r[0], 16)), r[1], (DataType) d[0], r.length > 4 ? r[4] : "", false);
        }
        Pattern p = Pattern.compile("^/\\* low memory \\$(\\w+) (\\w+) : (.*?)(?: - (.*?))? \\*/$");
        for (String l : Files.readAllLines(Paths.get(GEN + "gen_globals.h"))) {
            Matcher m = p.matcher(l); if (!m.matches()) continue;
            global(toAddr(Long.parseLong(m.group(1), 16)), m.group(2), parseType(m.group(3)), m.group(4) == null ? "" : m.group(4), true);
        }
    }

    // ---- CODE 12: PrLink (consulair/lib/PrLink.Asm) ----
    void prlink() throws Exception {
        long B = 0xC0000;
        Function ref = getFunctionAt(toAddr(B));
        Object[][] entries = {
            {0x3C, "PrCfgDialog", "PrLink entry: PDEF 6, routine 0 (D1 = $8000: no parameter bytes, unlock afterwards). Not called by MacAPL"},
            {0x46, "PrLinkPDEF7", "PrLink entry without a label (in PrLink.Asm too): PDEF 7, routine 0, 12 parameter bytes (D1 = $C8000). Not called by MacAPL"},
            {0x68, "PrStlInit", "PrLink entry: PDEF 4, routine $0C. Not called by MacAPL"},
            {0x70, "PrJobInit", "PrLink entry: PDEF 4, routine $10. Not called by MacAPL"},
            {0x78, "PrDlgMain", "PrLink entry: PDEF 4, routine $14. Not called by MacAPL"},
            {0x88, "PrJobMerge", "PrLink entry: PDEF 4, routine $1C. Not called by MacAPL"},
            {0x11E, "PrDrvrClose", "PrLink entry: close the .Print driver (PBClose refNum -3). Not called by MacAPL"},
            {0x12E, "PrCtlCall", "PrLink entry: PrCtlCall(iWhichCtl, lParam1, lParam2, lParam3), a .Print Control call. Not called by MacAPL"},
            {0x1AA, "PrError", "PrLink entry: PrError := PrintErr. Not called by MacAPL"},
            {0x1B2, "PrSetError", "PrLink entry: PrintErr := iErr. Not called by MacAPL"},
        };
        // bodies of the existing CODE 12 functions, to keep them as they are
        Map<Address, AddressSetView> bodies = new HashMap<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(new AddressSet(toAddr(B), toAddr(B + 0x1BA)), true))
            bodies.put(f.getEntryPoint(), new AddressSet(f.getBody()));
        for (Object[] e : entries) {
            Address a = toAddr(B + (Integer) e[0]); String name = (String) e[1];
            Function f = getFunctionAt(a);
            if (f == null) {
                if (currentProgram.getListing().getInstructionAt(a) == null) disassemble(a);
                f = createFunction(a, name);
                if (f == null) { println("!! could not create " + name + " at " + a); continue; }
                log("function " + name + " at " + a + " body " + f.getBody());
            } else if (!f.getName().equals(name)) { log("rename " + a + " " + f.getName() + " -> " + name); f.setName(name, SourceType.USER_DEFINED); }
            if (!(f.getReturnType() instanceof VoidDataType) || f.getParameterCount() != 0 || !f.getCallingConventionName().equals(ref.getCallingConventionName())) {
                f.updateFunction(ref.getCallingConventionName(), new ReturnParameterImpl(VoidDataType.dataType, currentProgram), new ArrayList<ParameterImpl>(),
                    Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
                log("signature " + name + ": void " + name + "(void)");
            }
            if (f.getComment() == null || !f.getComment().equals(e[2])) { f.setComment((String) e[2]); log("comment " + name); }
        }
        // PrJobMerge falls through into Pr_2 ($8E), which Ghidra counts as PrValidate's (bra'd to from
        // there); keep Pr_2 in PrValidate, as before
        Function jm = getFunctionAt(toAddr(B + 0x88)), pv = getFunctionAt(toAddr(B + 0x80));
        AddressSet pvBody = new AddressSet(toAddr(B + 0x80), toAddr(B + 0x87)); pvBody.add(toAddr(B + 0x8E), toAddr(B + 0x91));
        if (jm != null && jm.getBody().intersects(pvBody)) { jm.setBody(jm.getBody().subtract(pvBody)); log("body PrJobMerge " + jm.getBody()); }
        if (pv != null && !pv.getBody().equals(pvBody)) { pv.setBody(pvBody); log("body PrValidate " + pvBody); }
        bodies.remove(toAddr(B + 0x80)); bodies.remove(toAddr(B + 0x88));
        for (Map.Entry<Address, AddressSetView> b : bodies.entrySet()) {
            Function f = getFunctionAt(b.getKey());
            if (f != null && !f.getBody().equals(b.getValue())) { println("  restoring body of " + f.getName() + " " + f.getBody() + " -> " + b.getValue()); f.setBody(b.getValue()); changes++; }
        }
        // Pr_12: PrintErr := ResErr, called with bsr by PrClose; on an error it also drops PrClose's return
        Function p12 = getFunctionAt(toAddr(B + 0x196));
        if (p12 != null && !p12.getName().equals("Pr_12")) { log("rename " + p12.getName() + " -> Pr_12"); p12.setName("Pr_12", SourceType.USER_DEFINED); }
        String c12 = "Pr_12 (PrLink.Asm's label; not an entry point): PrintErr := ResErr, after the resource calls in PrOpen/PrClose; on an error it pops its caller's return address (addq #4,SP), so PrClose returns at once";
        if (p12 != null && !c12.equals(p12.getComment())) { p12.setComment(c12); log("comment Pr_12"); }
        // PrLink.Asm's local labels in place of Ghidra's LAB_ names
        Object[][] labels = {{0x34, "Pr_1"}, {0x8E, "Pr_2"}, {0x9A, "Pr_3"}, {0xD4, "Pr_4"}, {0xE0, "Pr_5"}, {0xFA, "Pr_7"}, {0x10C, "Pr_8"},
            {0x164, "Pr_10"}, {0x194, "Pr_11"}, {0x1A0, "Pr_13"}, {0x1A2, "Pr_14"}};
        for (Object[] lb : labels) {
            Address a = toAddr(B + (Integer) lb[0]); Symbol s = getSymbolAt(a);
            if (s != null && s.getName().equals(lb[1])) continue;
            if (s != null && s.getSource() != SourceType.DEFAULT && s.getSymbolType() != SymbolType.LABEL) continue;
            createLabel(a, (String) lb[1], true, SourceType.USER_DEFINED); log("label " + a + " " + lb[1]);
        }
        String c3 = "Pr_3: the shared PDEF dispatcher. D0 = PDEF id, D1 = parameter bytes << 16 | routine offset (bit 15: unlock the PDEF afterwards)";
        Address a3 = toAddr(B + 0x9A);
        if (!c3.equals(currentProgram.getListing().getComment(CodeUnit.PLATE_COMMENT, a3))) { setPlateComment(a3, c3); log("plate Pr_3"); }
    }

    // ---- the jump-table entries no instruction uses (consulair/link/README.md) ----
    void deadEntries() throws Exception {
        Object[][] d = {
            {0x800192L, 0x20020L, "ReturnZero", "Dead entry: no instruction in MacAPL uses it. Consulair's linker makes an entry only for a reference from a module of another segment, so the reference is in the missing CODE 47 (the saver from the \"MacAPL Key\" file); consulair/CODE47.c refers to ReturnZero for it (consulair/link/README.md)"},
            {0x8003AAL, 0x90068L, "SFPutFile", "Dead entry: no instruction in MacAPL uses it. The reference is in the missing CODE 47 (the Save As... dialog); consulair/CODE47.c calls SFPutFile (consulair/link/README.md)"},
        };
        for (Object[] e : d) {
            Address a = toAddr((Long) e[0]);
            if (!e[3].equals(currentProgram.getListing().getComment(CodeUnit.PLATE_COMMENT, a))) { setPlateComment(a, (String) e[3]); log("plate JT entry " + a + " (" + e[2] + ")"); }
            Function f = getFunctionAt(toAddr((Long) e[1]));
            String jt = currentProgram.getListing().getComment(CodeUnit.EOL_COMMENT, a);
            String m = jt == null ? "jump-table entry" : jt.replaceAll(" *\\(.*", "").replace("jump-table entry ", "");
            String line = "Its jump-table entry " + m + " (A5+$" + Long.toHexString((Long) e[0] - 0x800000L).toUpperCase() + ") is used by no instruction in MacAPL: it points to the missing CODE 47.";
            String c = f.getComment();
            if (c == null || !c.contains("missing CODE 47")) { f.setComment((c == null ? "" : c) + "\n" + line); log("comment " + f.getName() + " += " + line); }
        }
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        protos();
        globals();
        prlink();
        deadEntries();
        println("changes: " + changes);
    }
}
