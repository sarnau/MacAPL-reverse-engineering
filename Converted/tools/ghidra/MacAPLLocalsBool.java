// Name and type the stack locals of the boolean / <= scalar kernels and monadic ~ (CODE 20). Run after MacAPLPrims.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class MacAPLLocalsBool extends GhidraScript {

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
        DataType bmp = new PointerDataType(macos("BitMap"));
        DataType kargs = new PointerDataType(mac("ScalarKernelArgs"));
        DataType vh = mac("APLValueHandle");
        DataType err = mac("APLError");

        // Shared layout of the AND / NAND / NOR / OR kernels (link -0x7a): the left and right
        // operands are int*, extended80* or packed BitMap* (with a bit index), the result is a
        // packed BitMap.  Float operands must be within quadCT of 0 or 1 (onePlusCT/oneMinusCT).
        Object[][] logic = {
            {-0x10, kargs, "argsSave"},
            {-0x14, vp, "leftP"},
            {-0x18, vp, "rightP"},
            {-0x1c, bmp, "dst"},
            {-0x20, i, "leftIndex"},
            {-0x24, i, "rightIndex"},
            {-0x28, i, "dstIndex"},
            {-0x2c, i, "count"},
            {-0x30, i, "leftBool"},
            {-0x34, i, "rightBool"},
            {-0x38, i, "bit_or_wordCount"},
            {-0x42, x80, "ct"},
            {-0x4c, x80, "oneMinusCT"},
            {-0x56, x80, "onePlusCT"},
            {-0x7e, x80, "tmpX"},
        };
        // ScalarAnd: A^B on booleans (int / float / packed bits), word-at-a-time for bits-bits.
        locals(0x140000L, logic);
        // ScalarNand: A nand B, same layout as ScalarAnd.
        locals(0x1413aeL, logic);
        // ScalarNor: A nor B, same layout as ScalarAnd.
        locals(0x141f88L, logic);
        // ScalarOr: A v B, same layout as ScalarAnd.
        locals(0x142b62L, logic);

        // ScalarLessEq: A<=B into a packed boolean result (link -0x5e).
        locals(0x140b90L, new Object[][] {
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
            {-0x58, x80, "intX"},
            {-0x62, x80, "tmpX"},
        });

        // PrimMonadicNot: ~B on int / float / byte-bool / packed bits / picture values (link -0x68).
        locals(0x1436f2L, new Object[][] {
            {-0x10, vh, "value"},
            {-0x14, vh, "result"},
            {-0x18, err, "err"},
            {-0x1c, i, "count"},
            {-0x20, i, "rank"},
            {-0x24, i, "resultType_or_i"},
            {-0x2c, vp, "src"},
            {-0x30, bmp, "dst"},
            {-0x3a, x80, "ct"},
            {-0x44, x80, "srcX"},
            {-0x6c, x80, "tmpX"},
        });
    }
}
