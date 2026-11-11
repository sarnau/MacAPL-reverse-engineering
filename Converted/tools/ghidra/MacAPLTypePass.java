// Fill in return types left 'undefined': a function whose callers never read D0 after the call is void; otherwise
// the width the callers use (D0 long / word / byte) gives int, short or char, and a long result is APLError when the
// function returns err* constants. Functions without callers are left alone. Then name param_N by type.
// Set DRY = true to only report. Run after all the other passes.
// @category MacAPL
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLTypePass extends GhidraScript {
    static final boolean DRY = false;

    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        DataType APLError = dtm.getDataType(new CategoryPath("/MacAPL"), "APLError");
        DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
        Map<Function, List<Address>> thunksOf = new HashMap<>();
        for (Function th : currentProgram.getFunctionManager().getFunctions(true))
            if (th.isThunk() && th.getThunkedFunction(true) != null)
                thunksOf.computeIfAbsent(th.getThunkedFunction(true), k -> new ArrayList<>()).add(th.getEntryPoint());
        int toVoid = 0, toInt = 0, toErr = 0, toShort = 0, toChar = 0, noCallers = 0;
        StringBuilder log = new StringBuilder();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.isThunk() || !f.getReturnType().getName().startsWith("undefined")) continue;
            if (f.getEntryPoint().getOffset() >= 0x800000L) continue;
            List<Address> targets = new ArrayList<>(); targets.add(f.getEntryPoint());
            targets.addAll(thunksOf.getOrDefault(f, List.of()));
            int calls = 0; char width = 0;
            for (Address t : targets) for (Reference r : getReferencesTo(t)) {
                if (!r.getReferenceType().isCall()) continue;
                Instruction ins = getInstructionAt(r.getFromAddress()); if (ins == null) continue;
                calls++;
                // skip the register restores Consulair puts after some calls
                Instruction n = ins.getNext();
                while (n != null && n.toString().matches("(movea\\.l \\(SP\\)\\+,A[0-7]|movem\\.l \\(SP\\)\\+.*|adda?\\.[wl] #.*,SP|addq\\.[wl] #.*,SP).*")) n = n.getNext();
                if (n == null) continue;
                String s = n.toString();
                java.util.regex.Matcher m = java.util.regex.Pattern.compile("^(move|tst|cmp|cmpi|and|or|ext|neg|not|swap|add|sub|exg)\\.?([lwb])?\\b.*\\bD0([wb])?\\b").matcher(s);
                if (s.matches("^(move|tst)\\.[lwb] D0.*") || s.matches("^(exg|ext|swap|neg|not) .*D0.*") || s.matches("^cmp.*,D0.*") || s.matches("^move\\.[lwb] D0[wb]?,.*")) {
                    char w = s.charAt(s.indexOf('.') + 1);
                    if (s.contains("D0b")) w = 'b'; else if (s.contains("D0w")) w = 'w';
                    if (width == 0 || w == 'l') width = w;
                }
            }
            if (calls == 0) { noCallers++; continue; }
            DataType rt; String why;
            if (width == 0) { rt = VoidDataType.dataType; toVoid++; why = "void"; }
            else if (width == 'b') { rt = CharDataType.dataType; toChar++; why = "char"; }
            else if (width == 'w') { rt = ShortDataType.dataType; toShort++; why = "short"; }
            else {
                DecompileResults dr = di.decompileFunction(f, 30, monitor);
                String c = dr != null && dr.getDecompiledFunction() != null ? dr.getDecompiledFunction().getC() : "";
                if (c.matches("(?s).*return err[A-Z].*")) { rt = APLError; toErr++; why = "APLError"; }
                else { rt = IntegerDataType.dataType; toInt++; why = "int"; }
            }
            log.append(f.getName()).append("->").append(why).append(" ");
            if (!DRY) f.setReturnType(rt, SourceType.USER_DEFINED);
        }
        // functions without callers whose result is known from their code
        Object[][] known = {{"DyEqualReturnOK", APLError}, {"DyNotEqualReturnOK", APLError}, {"ReturnErrNone_120A26", APLError},
            {"MemEqual", IntegerDataType.dataType}, {"PrinterToPoints", IntegerDataType.dataType}, {"RemX", VoidDataType.dataType},
            {"ScrollStepActionGlue", VoidDataType.dataType}, {"ReturnZeroPascalGlue", VoidDataType.dataType}, {"NewWindowTE", VoidDataType.dataType},
            {"EditObjectDlgFilterGlue", VoidDataType.dataType}, {"ObjectListDlgFilterGlue", VoidDataType.dataType}};
        for (Object[] k : known) for (Function f : getGlobalFunctions((String) k[0]))
            if (!DRY && f.getReturnType().getName().startsWith("undefined")) f.setReturnType((DataType) k[1], SourceType.USER_DEFINED);
        // param_N -> a name from the type
        int renamed = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.isThunk()) continue;
            Set<String> used = new HashSet<>(); for (Parameter p : f.getParameters()) used.add(p.getName());
            for (Parameter p : f.getParameters()) {
                if (!p.getName().startsWith("param_")) continue;
                String tn = p.getDataType().getName(), base;
                if (tn.endsWith("Handle")) base = tn.equals("Handle") ? "h" : Character.toLowerCase(tn.charAt(0)) + tn.substring(1, tn.length() - 6);
                else if (tn.equals("char *")) base = "str"; else if (tn.endsWith("*")) base = "p";
                else if (tn.matches("(int|uint|long|ulong|undefined4)")) base = "n"; else if (tn.matches("(short|ushort|undefined2|INTEGER)")) base = "w";
                else if (tn.matches("(char|byte|uchar|undefined1|Boolean)")) base = "c"; else base = Character.toLowerCase(tn.charAt(0)) + tn.replaceAll("[^A-Za-z0-9]", "").substring(1);
                String nm = base + p.getOrdinal(); int k = 2; while (used.contains(nm)) nm = base + p.getOrdinal() + "_" + k++;
                used.add(nm); renamed++;
                if (!DRY) p.setName(nm, SourceType.USER_DEFINED);
            }
        }
        di.dispose();
        println("void " + toVoid + ", APLError " + toErr + ", int " + toInt + ", short " + toShort + ", char " + toChar
            + ", left (no callers) " + noCallers + "; params renamed " + renamed + (DRY ? " [dry run]" : ""));
        println(log.toString());
    }
}
