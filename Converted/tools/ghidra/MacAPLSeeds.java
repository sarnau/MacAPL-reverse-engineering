// Find Consulair Mac C function prologues in still-undefined CODE bytes and
// make functions there: LINK A6,#x followed by MOVEM.L regs,-x(A6) ($48EE)
// or MOVE.L A6,-4(A6) ($2D4E). Run MacAPLTraps afterwards.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.listing.*;

public class MacAPLSeeds extends GhidraScript {
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory(); Listing lst = currentProgram.getListing();
        int n = 0;
        for (MemoryBlock b : mem.getBlocks()) {
            if (!b.getName().startsWith("CODE_")) continue;
            for (Address p = b.getStart(); p.compareTo(b.getEnd().subtract(6)) < 0; p = p.add(2)) {
                if ((mem.getShort(p) & 0xFFFF) != 0x4E56) continue;
                int nx = mem.getShort(p.add(4)) & 0xFFFF;
                if (nx != 0x48EE && nx != 0x2D4E) continue;
                if (lst.getInstructionContaining(p) != null || lst.getDefinedDataContaining(p) != null) continue;
                new DisassembleCommand(p, null, true).applyTo(currentProgram, monitor);
                if (lst.getFunctionAt(p) == null && createFunction(p, null) != null) n++;
            }
        }
        println("seeded=" + n);
    }
}
