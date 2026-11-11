// Make every loaded jump-table slot (A5+32+8k+2: JMP abs.l) a thunk function of
// its target, so `jsr n(a5)` decompiles as a call to the real routine's name.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class MacAPLThunks extends GhidraScript {
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory(); Listing lst = currentProgram.getListing();
        SymbolTable st = currentProgram.getSymbolTable();
        Symbol jtSym = st.getGlobalSymbols("JumpTable").stream().findFirst().orElseThrow();
        Address jt = jtSym.getAddress(); MemoryBlock b = mem.getBlock(jt);
        int n = 0, k = 0, calls = 0;
        for (Address e = jt; e.add(7).compareTo(b.getEnd()) <= 0; e = e.add(8), k++) {
            Address slot = e.add(2);
            if ((mem.getShort(slot) & 0xFFFF) != 0x4EF9) continue;
            Address tgt = slot.getNewAddress(mem.getInt(slot.add(2)) & 0xFFFFFFFFL);
            Function tf = lst.getFunctionAt(tgt);
            if (tf == null || mem.getBlock(tgt) == null) continue;
            for (Symbol s : st.getSymbols(slot)) if (s.getName().startsWith("jt_JT")) s.delete();
            if (lst.getInstructionAt(slot) == null) new DisassembleCommand(slot, null, false).applyTo(currentProgram, monitor);
            Function f = lst.getFunctionAt(slot);
            if (f == null) f = createFunction(slot, null);
            if (f == null) continue;
            f.setThunkedFunction(tf);
            // the 68000 language treats JSR d16(A5) as indirect; override each call site
            ReferenceManager rm = currentProgram.getReferenceManager();
            for (Reference r : rm.getReferencesTo(slot)) {
                Instruction ci = lst.getInstructionAt(r.getFromAddress());
                if (ci == null) continue;
                // only direct JSR/JMP d16(A5); a computed JSR (An) that Ghidra linked to many slots
                // (e.g. the dispatch in CallSystemName) must stay an indirect call
                int op = mem.getShort(ci.getAddress()) & 0xFFFF;
                if (op != 0x4EAD && op != 0x4EED) continue;
                boolean has = false;
                for (Reference o : ci.getReferencesFrom())
                    if (o.getReferenceType().isOverride() && o.getToAddress().equals(tgt)) has = true;
                if (has) continue;
                RefType t = ci.getMnemonicString().startsWith("jsr") ? RefType.CALL_OVERRIDE_UNCONDITIONAL : RefType.JUMP_OVERRIDE_UNCONDITIONAL;
                Reference o = rm.addMemoryReference(ci.getAddress(), tgt, t, SourceType.USER_DEFINED, Reference.MNEMONIC);
                rm.setPrimary(o, true); calls++;
            }
            lst.setComment(slot, CodeUnit.EOL_COMMENT, "jump-table entry JT" + k + " (A5+$" + Long.toHexString(slot.subtract(jt) + 32).toUpperCase() + ")");
            n++;
        }
        // call sites disassembled while A5 was unknown have no reference to the slot:
        // decode JSR/JMP d16(A5) ($4EAD / $4EED) directly
        ReferenceManager rm = currentProgram.getReferenceManager();
        long a5 = 0x800000L;
        int direct = 0;
        for (Instruction ci : lst.getInstructions(true)) {
            MemoryBlock cb = mem.getBlock(ci.getAddress());
            if (cb == null || !cb.getName().startsWith("CODE_")) continue;
            int w = mem.getShort(ci.getAddress()) & 0xFFFF;
            if (w != 0x4EAD && w != 0x4EED) continue;
            Address slot = toAddr(a5 + mem.getShort(ci.getAddress().add(2)));
            if (slot.compareTo(jt) < 0 || slot.compareTo(b.getEnd()) > 0 || (mem.getShort(slot) & 0xFFFF) != 0x4EF9) continue;
            Address tgt = slot.getNewAddress(mem.getInt(slot.add(2)) & 0xFFFFFFFFL);
            if (lst.getFunctionAt(tgt) == null) continue;
            boolean has = false;
            for (Reference o : ci.getReferencesFrom()) if (o.getReferenceType().isOverride() && o.getToAddress().equals(tgt)) has = true;
            if (has) continue;
            Reference o = rm.addMemoryReference(ci.getAddress(), tgt,
                w == 0x4EAD ? RefType.CALL_OVERRIDE_UNCONDITIONAL : RefType.JUMP_OVERRIDE_UNCONDITIONAL, SourceType.USER_DEFINED, Reference.MNEMONIC);
            rm.setPrimary(o, true); direct++;
        }
        println("thunks=" + n + " call overrides=" + calls + " direct-decoded overrides=" + direct);
    }
}
