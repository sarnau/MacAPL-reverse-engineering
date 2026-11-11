// Name and type the stack locals of the arithmetic, circle and comparison scalar kernels (+ - x % circle = /= >= > <). Run after MacAPLPrims.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class MacAPLLocalsKernels extends GhidraScript {

    void locals(long faddr, Object[][] vars) throws Exception {
        StackFrame fr = getFunctionAt(toAddr(faddr)).getStackFrame();
        for (Object[] l : vars) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
    }

    DataType mac(String n) {
        DataType t = currentProgram.getDataTypeManager().getDataType(new CategoryPath("/MacAPL"), n);
        if (t == null) throw new RuntimeException("missing /MacAPL/" + n);
        return t;
    }

    DataType macos(String n) {
        DataType t = currentProgram.getDataTypeManager().getDataType(new CategoryPath("/MacOS"), n);
        if (t == null) throw new RuntimeException("missing /MacOS/" + n);
        return t;
    }

    @Override
    public void run() throws Exception {
        DataType i = IntegerDataType.dataType;
        DataType vp = new PointerDataType(VoidDataType.dataType);
        DataType x80 = macos("extended80");
        DataType x80p = new PointerDataType(x80);
        DataType bmp = new PointerDataType(macos("BitMap"));
        DataType kargs = new PointerDataType(mac("ScalarKernelArgs"));
        DataType err = mac("APLError");

        // Shared layout of the + and - kernels (link -0x50): operands are int*, extended80* or a
        // packed BitMap* plus bit index; dst is int* (tInt result) or extended80* (tFloat).
        // leftX doubles as the SANE destination/result, rightX holds a converted int operand.
        Object[][] addSub = {
            {-0x10, kargs, "argsSave"},
            {-0x14, vp, "leftP"},
            {-0x18, vp, "rightP"},
            {-0x1c, vp, "dst"},
            {-0x20, i, "leftIndex"},
            {-0x24, i, "rightIndex"},
            {-0x2c, i, "count"},
            {-0x4a, x80, "rightX"},
            {-0x54, x80, "leftX"},
        };
        // A+B
        locals(0x1b0000, addSub);
        // A-B
        locals(0x200000, addSub);

        // A circle B: selector from A (int, X2L of a float, or a bit), B as an extended passed
        // by value to CircleFunctionEval, which writes the float result to dst.
        locals(0x1d0000, new Object[][] {
            {-0x10, kargs, "argsSave"},
            {-0x14, vp, "leftP"},
            {-0x18, vp, "rightP"},
            {-0x1c, x80p, "dst"},
            {-0x20, i, "leftIndex"},
            {-0x24, i, "rightIndex"},
            {-0x2c, i, "count"},
            {-0x30, i, "selector"},
            {-0x34, err, "err"},
            {-0x3e, x80, "rightX"},
        });

        // A%B: result always float; leftX is the FODIV destination, rightX / tmpX hold a
        // converted int divisor (tmpX only in the int%int branch).
        locals(0x1e0000, new Object[][] {
            {-0x10, kargs, "argsSave"},
            {-0x14, vp, "leftP"},
            {-0x18, vp, "rightP"},
            {-0x1c, x80p, "dst"},
            {-0x20, i, "leftIndex"},
            {-0x24, i, "rightIndex"},
            {-0x2c, i, "count"},
            {-0x36, x80, "tmpX"},
            {-0x54, x80, "rightX"},
            {-0x5e, x80, "leftX"},
        });

        // AxB: result always float; accX is the FOMUL destination.  dstIndex is only ever read
        // (bits x bits fast-path test), never assigned.
        locals(0x1f0000, new Object[][] {
            {-0x10, kargs, "argsSave"},
            {-0x14, vp, "leftP"},
            {-0x18, vp, "rightP"},
            {-0x1c, vp, "dst"},
            {-0x20, i, "leftIndex"},
            {-0x24, i, "rightIndex"},
            {-0x28, i, "dstIndex"},
            {-0x2c, i, "count"},
            {-0x30, i, "wordCount"},
            {-0x3a, x80, "tmpX"},
            {-0x44, x80, "leftX"},
            {-0x62, x80, "rightX"},
            {-0x6c, x80, "accX"},
        });

        // Shared layout of the comparison kernels (link -0x5e): result is a packed BitMap with a
        // bit index; ct is a copy of the task's quadCT; tmpX is the SANE destination (operand
        // +- ct, or |a-b|), convX a converted int/bit operand.  bit_or_wordCount holds the
        // compare result per element, or the word count of the bits-bits fast path.
        Object[][] cmp = {
            {-0x10, kargs, "argsSave"},
            {-0x14, vp, "leftP"},
            {-0x18, vp, "rightP"},
            {-0x1c, bmp, "dst"},
            {-0x20, i, "leftIndex"},
            {-0x24, i, "rightIndex"},
            {-0x28, i, "dstIndex"},
            {-0x2c, i, "count"},
            {-0x30, i, "bit_or_wordCount"},
            {-0x3a, x80, "ct"},
            {-0x58, x80, "convX"},
            {-0x62, x80, "tmpX"},
        };
        // A=B; float=float also builds a-b in the pushed-argument area (A6-0x86) before AbsX
        locals(0x210000, cmp);
        locals(0x210000, new Object[][] {{-0x8a, x80, "diffX"}});
        // A/=B (not-equal), same layout as A=B
        locals(0x210922, cmp);
        locals(0x210922, new Object[][] {{-0x8a, x80, "diffX"}});
        // A>=B
        locals(0x220000, cmp);
        // A>B
        locals(0x230000, cmp);
        // A<B
        locals(0x240000, cmp);
    }
}
