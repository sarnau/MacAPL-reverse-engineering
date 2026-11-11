// Add the Consulair Mac C calling convention as a program spec extension
// (no change to the Ghidra install) and apply it to every routine in CODE_n:
//   arguments D0..D6 (then stack), result D0, only A5/A6/SP preserved.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.database.SpecExtension;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;

public class MacAPLConvention extends GhidraScript {
    static final String XML =
        "<prototype name=\"__consulair\" extrapop=\"4\" stackshift=\"4\">\n" +
        "  <input>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D0\"/></pentry>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D1\"/></pentry>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D2\"/></pentry>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D3\"/></pentry>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D4\"/></pentry>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D5\"/></pentry>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D6\"/></pentry>\n" +
        "    <pentry minsize=\"1\" maxsize=\"500\" align=\"2\"><addr offset=\"4\" space=\"stack\"/></pentry>\n" +
        "  </input>\n" +
        "  <output>\n" +
        "    <pentry minsize=\"1\" maxsize=\"4\"><register name=\"D0\"/></pentry>\n" +
        "  </output>\n" +
        "  <unaffected>\n" +
        "    <register name=\"A5\"/><register name=\"A6\"/><register name=\"SP\"/>\n" +
        "  </unaffected>\n" +
        "  <killedbycall>\n" +
        "    <register name=\"D0\"/><register name=\"D1\"/><register name=\"D2\"/><register name=\"D3\"/>\n" +
        "    <register name=\"D4\"/><register name=\"D5\"/><register name=\"D6\"/><register name=\"D7\"/>\n" +
        "    <register name=\"A0\"/><register name=\"A1\"/><register name=\"A2\"/><register name=\"A3\"/><register name=\"A4\"/>\n" +
        "  </killedbycall>\n" +
        "</prototype>\n";

    public void run() throws Exception {
        new SpecExtension(currentProgram).addReplaceCompilerSpecExtension(XML, monitor);
        Memory mem = currentProgram.getMemory();
        int n = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            MemoryBlock b = mem.getBlock(f.getEntryPoint());
            if (b == null || !b.getName().startsWith("CODE_") || f.isThunk()) continue;
            f.setCallingConvention("__consulair"); n++;
        }
        // re-assert A5 = 0x800000 over all code: later disassembly passes drop the value
        ghidra.program.model.lang.Register a5 = currentProgram.getRegister("A5");
        for (MemoryBlock b : mem.getBlocks())
            if (b.getName().startsWith("CODE_"))
                currentProgram.getProgramContext().setValue(a5, b.getStart(), b.getEnd(), java.math.BigInteger.valueOf(0x800000));
        println("convention __consulair applied to " + n + " functions; A5 re-asserted");
    }
}
