// Lay out MacAPL in a Ghidra program created from CODE 1 (raw 68000 import):
// CODE n at 0x10000*n, the A5 world (globals + loaded jump table) around A5,
// a low-memory block, then functions, labels and comments from symbols.json.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.lang.Register;
import com.google.gson.*;
import java.io.*;
import java.math.BigInteger;
import java.nio.file.*;

public class MacAPLSetup extends GhidraScript {
    static final String DIR = "/Users/sarnau/Downloads/MacAPL/Extracted/MacAPL/ghidra/";
    Address a(long v) { return currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(v); }

    public void run() throws Exception {
        JsonObject s = JsonParser.parseString(new String(Files.readAllBytes(Paths.get(DIR + "symbols.json")))).getAsJsonObject();
        Memory mem = currentProgram.getMemory();
        SymbolTable st = currentProgram.getSymbolTable();
        Listing lst = currentProgram.getListing();

        // segments
        for (JsonElement e : s.getAsJsonArray("segments")) {
            JsonObject g = e.getAsJsonObject();
            int id = g.get("id").getAsInt(); long base = g.get("base").getAsLong();
            MemoryBlock b;
            if (id == 1) {
                b = mem.getBlocks()[0];
                if (b.getStart().getOffset() != base) mem.moveBlock(b, a(base), monitor);
                b = mem.getBlock(a(base));
            } else if (mem.getBlock(a(base)) == null) {
                byte[] d = Files.readAllBytes(Paths.get(DIR + g.get("file").getAsString()));
                b = mem.createInitializedBlock("CODE_" + id, a(base), new ByteArrayInputStream(d), d.length, monitor, false);
            } else b = mem.getBlock(a(base));
            b.setName("CODE_" + id); b.setRead(true); b.setWrite(false); b.setExecute(true);
            b.setComment("MacAPL CODE resource " + id + " (code after the 4-byte segment header)");
        }
        // A5 world
        long a5 = s.get("A5").getAsLong(), a5s = s.get("a5_start").getAsLong();
        if (mem.getBlock(a(a5s)) == null) {
            byte[] d = Files.readAllBytes(Paths.get(DIR + "A5World.bin"));
            MemoryBlock b = mem.createInitializedBlock("A5World", a(a5s), new ByteArrayInputStream(d), d.length, monitor, false);
            b.setRead(true); b.setWrite(true); b.setExecute(true);
            b.setComment("A5 world: globals below A5 (initialized from CODE 255), app params + jump table above A5=0x" + Long.toHexString(a5));
        }
        // low memory (uninitialized, just so references resolve)
        if (mem.getBlock(a(0)) == null) {
            MemoryBlock b = mem.createUninitializedBlock("LowMem", a(0), 0x3000, false);
            b.setRead(true); b.setWrite(true); b.setVolatile(true);
        }
        // A5 is constant for the whole application
        Register r = currentProgram.getRegister("A5");
        for (MemoryBlock b : mem.getBlocks())
            if (b.getName().startsWith("CODE_"))
                currentProgram.getProgramContext().setValue(r, b.getStart(), b.getEnd(), BigInteger.valueOf(a5));
        st.createLabel(a(a5), "A5", SourceType.USER_DEFINED);
        long jt = a5 + s.get("jt_off").getAsLong();
        st.createLabel(a(jt), "JumpTable", SourceType.USER_DEFINED);
        lst.setComment(a(a5), CodeUnit.PLATE_COMMENT, "A5 = 0x" + Long.toHexString(a5) + "\nA5+0..+31: application parameters, A5+32: jump table (loaded form: seg.w / JMP abs.l)");

        // labels first (jump-table slots, aliases, library-internal labels)
        int nl = 0;
        for (JsonElement e : s.getAsJsonArray("labels")) {
            JsonObject l = e.getAsJsonObject();
            st.createLabel(a(l.get("addr").getAsLong()), l.get("name").getAsString(), SourceType.USER_DEFINED); nl++;
        }
        // jump-table entries are code
        for (int k = 0; k < (s.get("a5_size").getAsLong() - (a5 - a5s) - s.get("jt_off").getAsLong()) / 8; k++) {
            Address slot = a(jt + 8 * k + 2);
            int seg = mem.getShort(slot.subtract(2)) & 0xFFFF;
            if (mem.getBlock(a(0x10000L * seg)) == null) {      // segment not in this copy
                lst.setComment(slot, CodeUnit.EOL_COMMENT, "points into CODE " + seg + ", which is not in this (free) copy of MacAPL");
                continue;
            }
            new DisassembleCommand(slot, null, true).applyTo(currentProgram, monitor);
        }
        // functions
        int nf = 0;
        for (JsonElement e : s.getAsJsonArray("functions")) {
            JsonObject f = e.getAsJsonObject();
            Address ad = a(f.get("addr").getAsLong()); String name = f.get("name").getAsString();
            new DisassembleCommand(ad, null, true).applyTo(currentProgram, monitor);
            Function fn = lst.getFunctionAt(ad);
            if (fn == null) fn = createFunction(ad, name);
            if (fn != null) { fn.setName(name, SourceType.USER_DEFINED); nf++; }
            else st.createLabel(ad, name, SourceType.USER_DEFINED);
            StringBuilder sb = new StringBuilder();
            for (JsonElement k : f.getAsJsonArray("jt")) sb.append(sb.length() == 0 ? "jump table " : ", ").append("JT").append(k.getAsInt());
            if (sb.length() > 0) lst.setComment(ad, CodeUnit.REPEATABLE_COMMENT, sb.toString());
        }
        for (JsonElement e : s.getAsJsonArray("plates")) {
            JsonObject p = e.getAsJsonObject();
            lst.setComment(a(p.get("addr").getAsLong()), CodeUnit.PLATE_COMMENT, p.get("text").getAsString());
        }
        int nc = 0;
        for (JsonElement e : s.getAsJsonArray("comments")) {
            JsonObject c = e.getAsJsonObject();
            lst.setComment(a(c.get("addr").getAsLong()), CodeUnit.EOL_COMMENT, c.get("text").getAsString()); nc++;
        }
        Address start = a(0x10000);
        st.addExternalEntryPoint(start);
        println("blocks=" + mem.getBlocks().length + " functions=" + nf + " labels=" + nl + " comments=" + nc);
    }
}
