// FormatExtended (CODE 45 $2D00DC) and its helpers: number -> text for DisplayValue.
//   char FormatExtended(char **pp, extended80 *x, char expChar, char general, short digits,
//                       short plusSign, short spaceSign, long keepZeros)   // 7 register args + 1 on the stack
//   returns the sign character ('-', '+', ' ' or 0); the sign is not written into the text.
//   char *UIntToRadixStr(char *dst @D0, uint value @D1, short radix @D2w) -> end @A0
//   char *StrNCopy(char *dst @D0, const char *src @D1, short n @D2w) -> dst @A0   (strncpy)
//   void SANE_X2Dec(extended80 *x @D0, Decimal *d @D1, DecForm *f @D2)          (FOB2D)
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLFormat extends GhidraScript {
    DataTypeManager dtm;
    VariableStorage reg(String r) throws Exception { return new VariableStorage(currentProgram, currentProgram.getRegister(r)); }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        CategoryPath MAC = new CategoryPath("/MacOS");
        DataType ch = CharDataType.dataType, sh = ShortDataType.dataType, lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType;
        DataType cp = new PointerDataType(ch, dtm), cpp = new PointerDataType(cp, dtm);
        DataType X = dtm.getDataType(MAC, "extended80"), XP = new PointerDataType(X, dtm);
        DataType Dec = dtm.getDataType(MAC, "Decimal"), Form = dtm.getDataType(MAC, "DecForm");

        Function fe = getFunctionAt(toAddr(0x2D00DCL));
        fe.updateFunction("__consulair", new ReturnParameterImpl(ch, currentProgram),
            List.of(new ParameterImpl("pp", cpp, currentProgram), new ParameterImpl("x", XP, currentProgram),
                    new ParameterImpl("expChar", ch, currentProgram), new ParameterImpl("general", ch, currentProgram),
                    new ParameterImpl("digits", sh, currentProgram), new ParameterImpl("plusSign", sh, currentProgram),
                    new ParameterImpl("spaceSign", sh, currentProgram), new ParameterImpl("keepZeros", lg, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        fe.setComment("Format *x as text at *pp (advanced past it); returns the sign char ('-', or '+'/' ' for x >= 0 when "
            + "plusSign/spaceSign), the sign itself is not written. expChar 0 = fixed with `digits` decimals; else scientific with "
            + "digits+1 significant digits and that exponent letter, exponent written as sign + at least 2 digits (E+05). "
            + "general: in scientific mode use fixed when -3 <= exponent <= digits (one recursion), and strip trailing zeros and "
            + "the point unless keepZeros. Specials: 0, '?', INF, NAN(code). DisplayValue: (&p, x, 'E', -1, quad-PP-1, 0, 0, 0).");
        Object[][] loc = {{-0x28, cpp, "ppArg"}, {-0x24, XP, "xArg"}, {-0x20, lg, "expCharArg"}, {-0x1C, lg, "generalArg"},
            {-0x18, lg, "digitsArg"}, {-0x14, lg, "plusArg"}, {-0x10, lg, "spaceArg"}, {-0x2C, cp, "point"}, {-0x30, cp, "p"},
            {-0x34, cpp, "ppCopy"}, {-0x36, ch, "sign"}, {-0x38, sh, "i"}, {-0x3A, sh, "pos"}, {-0x3C, sh, "pointPos"},
            {-0x54, Dec, "dec"}, {-0x58, Form, "form"}};
        StackFrame fr = fe.getStackFrame();
        for (Object[] l : loc) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            if (t == null) continue;
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }

        // register helpers with their real interfaces
        Function u = getFunctionAt(toAddr(0x2D0000L));
        u.updateFunction("__consulair", new ReturnParameterImpl(cp, reg("A0"), currentProgram),
            List.of(new ParameterImpl("dst", cp, reg("D0"), currentProgram), new ParameterImpl("value", ulg, reg("D1"), currentProgram),
                    new ParameterImpl("radix", sh, reg("D2w"), currentProgram)),
            Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
        u.setName("UIntToRadixStr", SourceType.USER_DEFINED);
        u.setComment("Write value in base radix (digits 0-9 then A-Z) at dst, most significant first (recursive); returns the end in A0");
        Function s = getFunctionAt(toAddr(0x2D00C2L));
        s.updateFunction("__consulair", new ReturnParameterImpl(cp, reg("A0"), currentProgram),
            List.of(new ParameterImpl("dst", cp, reg("D0"), currentProgram), new ParameterImpl("src", cp, reg("D1"), currentProgram),
                    new ParameterImpl("n", sh, reg("D2w"), currentProgram)),
            Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
        s.setName("StrNCopy", SourceType.USER_DEFINED);
        s.setComment("strncpy: copy n bytes, padding with NULs after the end of src; returns dst in A0");
        Function b = getFunctionAt(toAddr(0x2D00B4L));
        b.updateFunction("__consulair", new ReturnParameterImpl(VoidDataType.dataType, VariableStorage.VOID_STORAGE, currentProgram),
            List.of(new ParameterImpl("x", XP, reg("D0"), currentProgram), new ParameterImpl("d", new PointerDataType(Dec, dtm), reg("D1"), currentProgram),
                    new ParameterImpl("f", new PointerDataType(Form, dtm), reg("D2"), currentProgram)),
            Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
        b.setName("SANE_X2Dec", SourceType.USER_DEFINED);
        b.setComment("SANE FOB2D: *d = decimal record of *x in format *f");
        println("FormatExtended and helpers typed");
    }
}
