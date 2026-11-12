// Export decompiled C for every function, one file per memory block
// (CODE_n.c, LDEF_0.c, PACK_0.c), plus a profile (calls, traps, strings) in profile.tsv.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class MacAPLExport extends GhidraScript {
    static final String OUT = "/Users/sarnau/Downloads/MacAPL/Extracted/MacAPL/ghidra/decomp/";
    public void run() throws Exception {
        new File(OUT).mkdirs();
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        Memory mem = currentProgram.getMemory();
        Map<String, PrintWriter> files = new TreeMap<>();
        PrintWriter prof = new PrintWriter(new FileWriter(OUT + "profile.tsv"));
        prof.println("block\taddr\tname\tsize\tcallers\tcallees\ttraps");
        int n = 0, fail = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            MemoryBlock b = mem.getBlock(f.getEntryPoint());
            if (b == null || !(b.getName().startsWith("CODE_") || b.getName().equals("LDEF_0") || b.getName().equals("PACK_0")) || f.isThunk()) continue;
            PrintWriter w = files.computeIfAbsent(b.getName(), k -> {
                try { return new PrintWriter(new FileWriter(OUT + k + ".c")); } catch (IOException e) { throw new RuntimeException(e); } });
            Set<String> callees = new TreeSet<>(), traps = new TreeSet<>();
            for (Function c : f.getCalledFunctions(monitor)) {
                Function r = c.isThunk() ? c.getThunkedFunction(true) : c;
                MemoryBlock cb = mem.getBlock(r.getEntryPoint());
                if (cb != null && cb.getName().equals("Traps")) traps.add(r.getName()); else callees.add(r.getName());
            }
            Set<String> callers = new TreeSet<>();
            for (Function c : f.getCallingFunctions(monitor)) callers.add(c.getName());
            prof.println(b.getName() + "\t" + f.getEntryPoint() + "\t" + f.getName() + "\t" + f.getBody().getNumAddresses()
                + "\t" + String.join(",", callers) + "\t" + String.join(",", callees) + "\t" + String.join(",", traps));
            DecompileResults r = di.decompileFunction(f, 60, monitor);
            w.println("// ==== " + f.getName() + " @ " + f.getEntryPoint() + "  size " + f.getBody().getNumAddresses()
                + "  callers: " + String.join(",", callers));
            if (r.decompileCompleted()) w.println(r.getDecompiledFunction().getC());
            else { w.println("// decompile failed: " + r.getErrorMessage()); fail++; }
            n++;
        }
        for (PrintWriter w : files.values()) w.close();
        prof.close();
        println("exported=" + n + " failed=" + fail);
    }
}
