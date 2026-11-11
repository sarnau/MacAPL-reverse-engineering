// Recover Consulair Mac C switch tables:
//     MOVE.W  tbl(PC,D0.W),D0      ; $303B xxxx
//     JMP     tbl(PC,D0.W)         ; $4EFB xxxx
//  tbl: DC.W  case0-tbl, case1-tbl, ...
// Offsets are usually negative (cases come before the table); the case count
// comes from the preceding CMPI.W #n,D0 / BHI. Adds jump references, marks
// the table as words, and disassembles every case. Run MacAPLTraps afterwards.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import java.util.*;

public class MacAPLSwitches extends GhidraScript {
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory(); Listing lst = currentProgram.getListing();
        ReferenceManager rm = currentProgram.getReferenceManager();
        int tables = 0, cases = 0;
        for (boolean again = true; again; ) {
            again = false;
            InstructionIterator it = lst.getInstructions(true);
            List<Instruction> jmps = new ArrayList<>();
            while (it.hasNext()) {
                Instruction j = it.next();
                if (!j.getMnemonicString().startsWith("jmp")) continue;
                MemoryBlock b = mem.getBlock(j.getAddress());
                if (b == null || !b.getName().startsWith("CODE_")) continue;
                int w = mem.getShort(j.getAddress()) & 0xFFFF;
                if (w != 0x4EFB) continue;
                if (rm.getReferencesFrom(j.getAddress()).length > 0) continue;   // done already
                jmps.add(j);
            }
            for (Instruction j : jmps) {
                Address ja = j.getAddress();
                int ext = mem.getShort(ja.add(2)) & 0xFFFF;
                if ((ext & 0xF800) != 0x0000) continue;            // D0.W, brief format
                Address tbl = ja.add(2 + (byte) (ext & 0xFF));
                MemoryBlock b = mem.getBlock(ja);
                long start = b.getStart().getOffset(), end = b.getEnd().getOffset();
                // case count from the bounds check: CMPI.W #n,D0 ... BHI default
                int count = -1;
                Instruction p0 = j;
                for (int k = 0; k < 6 && p0 != null; k++, p0 = p0.getPrevious()) {
                    String m = p0.getMnemonicString();
                    if (m.startsWith("cmpi.w") || m.startsWith("cmp.w") || m.startsWith("cmpi.l")) {
                        Object[] ops = p0.getOpObjects(0);
                        if (ops.length == 1 && ops[0] instanceof ghidra.program.model.scalar.Scalar)
                            count = (int) ((ghidra.program.model.scalar.Scalar) ops[0]).getUnsignedValue() + 1;
                        break;
                    }
                }
                if (count <= 0 || count > 512) { println("no bound at " + ja); continue; }
                List<Address> tg = new ArrayList<>();
                for (int k = 0; k < count; k++) {
                    long t = tbl.getOffset() + mem.getShort(tbl.add(2L * k));
                    if (t < start || t > end || (t & 1) != 0) { tg.clear(); break; }
                    tg.add(tbl.getAddressSpace().getAddress(t));
                }
                if (tg.isEmpty()) continue;
                if (lst.getInstructionContaining(tbl) == null && lst.getDefinedDataAt(tbl) == null)
                    createData(tbl, new ArrayDataType(WordDataType.dataType, tg.size(), 2));
                lst.setComment(tbl, CodeUnit.PLATE_COMMENT, "switch table: " + tg.size() + " cases, word offsets from here");
                for (Address t : new LinkedHashSet<>(tg)) {
                    rm.addMemoryReference(ja, t, RefType.COMPUTED_JUMP, SourceType.USER_DEFINED, 0);
                    if (lst.getInstructionAt(t) == null) {
                        new DisassembleCommand(t, null, true).applyTo(currentProgram, monitor); again = true;
                    }
                    cases++;
                }
                tables++;
            }
        }
        println("switch tables=" + tables + " case refs=" + cases);
    }
}
