// Undo Ghidra's "Shared Return Calls" damage: Consulair code branches
// (BRA/JMP d(PC)) into shared epilogues and switch tails inside one function,
// and the analyzer turned those branches into tail calls (flow override
// CALL_RETURN), splitting the tails off as tiny FUN_ functions. Clear the
// override on branches, delete the default-named fragments, and regrow the
// function bodies. Turn the "Shared Return Calls" analyzer off as well.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLUnsplit extends GhidraScript {
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory(); Listing lst = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        Set<Address> targets = new HashSet<>();
        int cleared = 0;
        for (Instruction i : lst.getInstructions(true)) {
            MemoryBlock b = mem.getBlock(i.getAddress());
            if (b == null || !b.getName().startsWith("CODE_")) continue;
            String m = i.getMnemonicString();
            if (i.getFlowOverride() != FlowOverride.CALL_RETURN || m.startsWith("jsr") || m.startsWith("bsr")) continue;
            i.setFlowOverride(FlowOverride.NONE); cleared++;
            for (Address t : i.getFlows()) targets.add(t);
        }
        int removed = 0;
        for (Address t : targets) {
            Function f = fm.getFunctionAt(t);
            if (f == null || f.getSymbol().getSource() != SourceType.DEFAULT) continue;
            boolean realCall = false;
            for (Reference r : getReferencesTo(t)) {
                Instruction ci = lst.getInstructionAt(r.getFromAddress());
                if (ci != null && r.getReferenceType().isCall() &&
                    (ci.getMnemonicString().startsWith("jsr") || ci.getMnemonicString().startsWith("bsr"))) realCall = true;
            }
            if (realCall) continue;
            fm.removeFunction(t); removed++;
        }
        // fragments inside other routines: default-named, never referenced, and entered only by
        // falling through from the previous instruction (left over from the early pass in which
        // trap stubs were wrongly marked non-returning)
        List<Address> inner = new ArrayList<>();
        for (Function f : fm.getFunctions(true)) {
            MemoryBlock b = mem.getBlock(f.getEntryPoint());
            if (b == null || !b.getName().startsWith("CODE_") || f.getSymbol().getSource() != SourceType.DEFAULT) continue;
            if (getReferencesTo(f.getEntryPoint()).length > 0) continue;
            Instruction prev = lst.getInstructionBefore(f.getEntryPoint());
            if (prev != null && f.getEntryPoint().equals(prev.getFallThrough())) inner.add(f.getEntryPoint());
        }
        for (Address a : inner) { fm.removeFunction(a); removed++; }
        int fixed = 0;
        for (Function f : fm.getFunctions(true)) {
            MemoryBlock b = mem.getBlock(f.getEntryPoint());
            if (b == null || !b.getName().startsWith("CODE_") || f.isThunk()) continue;
            if (CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor)) fixed++;
        }
        println("branch overrides cleared=" + cleared + " fragments removed=" + removed + " bodies fixed=" + fixed);
    }
}
