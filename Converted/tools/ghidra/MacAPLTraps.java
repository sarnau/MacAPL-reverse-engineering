// Ghidra's 68000 language does not decode Mac A-line traps, so flow stops at
// every Toolbox/OS call. For each A-line word that disassembly actually reaches,
// replace it (in this program only) with JSR (A0) = $4E90 and add a
// CALL_OVERRIDE_UNCONDITIONAL reference to a stub named after the trap, then
// keep disassembling. Repeats until no more reachable traps. Safe to re-run.
// The original trap word stays in the EOL comment, e.g. "_InitGraf  ($A86E)".
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import com.google.gson.*;
import java.nio.file.*;
import java.util.*;

public class MacAPLTraps extends GhidraScript {
    static final String DIR = "/Users/sarnau/Downloads/MacAPL/Extracted/MacAPL/ghidra/";
    static final long STUBS = 0x00F00000L;
    Address a(long v) { return currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(v); }

    public void run() throws Exception {
        JsonObject s = JsonParser.parseString(new String(Files.readAllBytes(Paths.get(DIR + "symbols.json")))).getAsJsonObject();
        Memory mem = currentProgram.getMemory();
        Listing lst = currentProgram.getListing();
        ReferenceManager rm = currentProgram.getReferenceManager();
        SymbolTable st = currentProgram.getSymbolTable();
        BookmarkManager bm = currentProgram.getBookmarkManager();

        // trap sites from the capstone listing: addr -> (word, name)
        Map<Long, Integer> word = new HashMap<>(); Map<Long, String> name = new HashMap<>();
        TreeMap<Integer, String> words = new TreeMap<>();
        for (JsonElement e : s.getAsJsonArray("comments")) {
            JsonObject c = e.getAsJsonObject(); String t = c.get("text").getAsString();
            int w = Integer.parseInt(t.substring(t.indexOf("($") + 2, t.indexOf("($") + 6), 16);
            String n = t.substring(0, t.indexOf("  (")).replace(',', '_');
            word.put(c.get("addr").getAsLong(), w); name.put(c.get("addr").getAsLong(), n); words.put(w, n);
        }
        // stub block: one RTS per distinct trap word
        Map<Integer, Address> stub = new HashMap<>();
        if (mem.getBlock(a(STUBS)) == null) {
            MemoryBlock b = mem.createInitializedBlock("Traps", a(STUBS), words.size() * 4L, (byte) 0, monitor, false);
            b.setRead(true); b.setExecute(true);
            b.setComment("Synthetic stubs for Mac A-line traps (call targets for the patched JSR (A0) sites)");
        }
        int i = 0;
        for (Map.Entry<Integer, String> e : words.entrySet()) {
            Address sa = a(STUBS + 4L * i++); stub.put(e.getKey(), sa);
            if (lst.getFunctionAt(sa) != null) continue;
            mem.setBytes(sa, new byte[] {0x4E, 0x75, 0x4E, 0x71});           // rts; nop
            new DisassembleCommand(sa, null, false).applyTo(currentProgram, monitor);
            Function f = createFunction(sa, e.getValue());
            if (f != null) {
                f.setName(e.getValue(), SourceType.USER_DEFINED);
                f.setComment(String.format("A-line trap $%04X", e.getKey()));
                if (e.getValue().startsWith("_ExitToShell")) f.setNoReturn(true);
            }
        }
        // repair: only ExitToShell is no-return; undo analyzer guesses at the stubs
        // and at already-patched sites, and restore the call-override reference
        int repaired = 0;
        for (Map.Entry<Integer, Address> e : stub.entrySet()) {
            Function f = lst.getFunctionAt(e.getValue());
            if (f != null) f.setNoReturn(words.get(e.getKey()).startsWith("_ExitToShell"));
        }
        for (Long ad : word.keySet()) {
            Instruction ins = lst.getInstructionAt(a(ad));
            if (ins == null || (mem.getShort(a(ad)) & 0xFFFF) != 0x4E90) continue;
            boolean exit = name.get(ad).startsWith("_ExitToShell");
            FlowOverride want = exit ? FlowOverride.CALL_RETURN : FlowOverride.NONE;
            Reference[] refs = ins.getReferencesFrom();
            boolean refOk = refs.length == 1 && refs[0].getReferenceType() == RefType.CALL_OVERRIDE_UNCONDITIONAL;
            if (ins.getFlowOverride() == want && refOk) continue;
            ins.setFlowOverride(want);
            for (Reference r : refs) rm.delete(r);
            Reference r = rm.addMemoryReference(ins.getAddress(), stub.get(word.get(ad)), RefType.CALL_OVERRIDE_UNCONDITIONAL, SourceType.USER_DEFINED, Reference.MNEMONIC);
            rm.setPrimary(r, true);
            if (!exit) new DisassembleCommand(ins.getAddress().add(2), null, true).applyTo(currentProgram, monitor);
            repaired++;
        }
        println("repaired=" + repaired);
        // patch reachable sites until fixpoint
        int patched = 0, round = 0;
        while (true) {
            List<Long> todo = new ArrayList<>();
            for (Long ad : word.keySet()) {
                Address t = a(ad);
                if (lst.getInstructionAt(t) != null || lst.getDefinedDataAt(t) != null) continue;
                if ((mem.getShort(t) & 0xFFFF) != word.get(ad)) continue;      // already patched / changed
                boolean reached = false;
                Instruction prev = lst.getInstructionBefore(t);
                if (prev != null && t.equals(prev.getFallThrough())) reached = true;
                for (Reference r : rm.getReferencesTo(t)) if (r.getReferenceType().isFlow()) reached = true;
                if (reached) todo.add(ad);
            }
            if (todo.isEmpty()) break;
            round++;
            for (Long ad : todo) {
                Address t = a(ad);
                bm.removeBookmarks(new AddressSet(t, t.add(1)), BookmarkType.ERROR, monitor);
                mem.setBytes(t, new byte[] {0x4E, (byte) 0x90});                // jsr (a0)
                boolean exit = name.get(ad).startsWith("_ExitToShell");
                new DisassembleCommand(t, null, !exit).applyTo(currentProgram, monitor);
                Instruction ins = lst.getInstructionAt(t);
                if (exit && ins != null) ins.setFlowOverride(FlowOverride.CALL_RETURN);
                Reference r = rm.addMemoryReference(t, stub.get(word.get(ad)), RefType.CALL_OVERRIDE_UNCONDITIONAL, SourceType.USER_DEFINED, Reference.MNEMONIC);
                rm.setPrimary(r, true);
                patched++;
            }
        }
        println("stubs=" + words.size() + " patched=" + patched + " rounds=" + round + " unreached=" + (word.size() - countPatched(word, mem)));
    }
    int countPatched(Map<Long, Integer> word, Memory mem) throws Exception {
        int n = 0; for (Long ad : word.keySet()) if ((mem.getShort(a(ad)) & 0xFFFF) == 0x4E90) n++; return n;
    }
}
