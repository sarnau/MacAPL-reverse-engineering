// Name and type the remaining stack locals of the Consulair C runtime and SANE conversion glue. Run after MacAPLBugComments.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class MacAPLLocals2Runtime extends GhidraScript {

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

    @Override
    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        DataType ext = dtm.getDataType(new CategoryPath("/MacOS"), "extended80");
        if (ext == null) throw new Exception("extended80 not found");
        DataType i4 = IntegerDataType.dataType;
        DataType u4 = UnsignedIntegerDataType.dataType;

        // Shared X2CM/X2IM/X2LM tail (clamp pushed, then link -0xE): A6-4 long result, A6-0xE extended temp
        Object[][] toInt = { { -0xc, i4, "result" }, { -0x16, ext, "xCopy" } };
        // _CP2C: comp -> char via X2CM
        locals(0x102d2, toInt);
        // _CP2I: comp -> short via X2IM
        locals(0x102d8, toInt);
        // X2CM: push char clamp, enter shared tail
        locals(0x102de, toInt);
        // X2IM: push short clamp, enter shared tail
        locals(0x102e6, toInt);
        // _CP2L: comp -> long via X2LM
        locals(0x102ee, toInt);
        // X2LM: shared convert/truncate/clamp tail
        locals(0x102f2, toInt);
        // _F2C: float -> char
        locals(0x10342, toInt);
        // _F2I: float -> short
        locals(0x10348, toInt);
        // _F2L: float -> long
        locals(0x1034e, toInt);
        // _D2C: double -> char
        locals(0x10354, toInt);
        // _D2I: double -> short
        locals(0x1035a, toInt);
        // _D2L: double -> long
        locals(0x10360, toInt);
        // _X2C: extended -> char
        locals(0x10366, toInt);
        // _X2I: extended -> short
        locals(0x1036e, toInt);
        // _X2L: extended -> long
        locals(0x10376, toInt);

        // Shared unsigned tail (link -0xE at entry): A6-4 unsigned result, A6-0xE extended temp
        Object[][] toUns = { { -8, u4, "result" }, { -0x12, ext, "xCopy" } };
        // _CP2U: comp -> unsigned long
        locals(0x10382, toUns);
        // _F2U: float -> unsigned long
        locals(0x103c8, toUns);
        // _D2U: double -> unsigned long
        locals(0x103ce, toUns);

        // Shared long -> float-format tail (link -0xE): A6-4 long value copy, A6-0xE extended temp
        Object[][] fromInt = { { -8, i4, "valueCopy" }, { -0x12, ext, "valueExt" } };
        // _C2CP: char -> comp
        locals(0x10410, fromInt);
        // _I2CP: short -> comp
        locals(0x10412, fromInt);
        // _L2CP: long -> comp
        locals(0x10414, fromInt);
        // _C2F: char -> float
        locals(0x1043a, fromInt);
        // _I2F: short -> float
        locals(0x1043c, fromInt);
        // _L2F: long -> float
        locals(0x1043e, fromInt);
        // _C2D: char -> double
        locals(0x10444, fromInt);
        // _I2D: short -> double
        locals(0x10446, fromInt);
        // _L2D: long -> double
        locals(0x10448, fromInt);
    }
}
