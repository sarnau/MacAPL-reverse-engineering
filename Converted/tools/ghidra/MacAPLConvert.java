// Type conversion family in CODE 16: one "convert to type T" routine per APLType,
// laid out in type order (13 and 14 swapped). All take APLValueHandle *value (in/out):
//   if (*value) already has type T -> errNone, nothing changes;
//   otherwise a new temporary (vfTemporary) value of type T is built and stored in *value.
//   The original is NOT freed: callers keep a copy and do  if (cur != orig) DisposeIfTemp(cur).
// Types 1 and 6..12 cannot be converted to: those routines only accept the type itself
// (errNotInThisVersion otherwise) and nothing calls them.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLConvert extends GhidraScript {
    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL");
        DataType H = dtm.getDataType(APL, "APLValueHandle"), APLError = dtm.getDataType(APL, "APLError");
        DataType HP = new PointerDataType(H, dtm);
        String inout = " *value is in/out: replaced by a new temporary copy when a conversion is needed; the original is not freed.";
        Object[][] fam = {
            {0x100000L, "ObjDeepCopy", "Copy *value (recursively for nested arrays) unless it is a temporary; types 7..12 -> errNotInThisVersion." + inout},
            {0x10036CL, "ObjToChar", "Type 1 (tChar): no conversion; errNotInThisVersion unless *value is already tChar. Unreferenced."},
            {0x10039EL, "ObjToInteger", "Type 2 (tInt): from float (test trunc(x+1-CT) = rint(x): rounds (n-0.5, n+CT) to n, rejects negatives; see MacAPLPrims), byte boolean or packed bits; others errDomain." + inout},
            {0x1006BCL, "ObjToFloatInPlace", "Type 3 (tFloat): int converted in place; byte boolean / packed bits via ObjToByteBool first." + inout},
            {0x100754L, "ObjToByteBool", "Type 4 (tByteBool)." + inout},
            {0x10156EL, "ObjToNested", "Type 6 (tNested): no conversion; errNotInThisVersion unless already tNested. Unreferenced."},
            {0x1015A0L, "ObjToSymbolTable", "Type 7 (tSymbolTable): identity only, else errNotInThisVersion. Unreferenced."},
            {0x1015D2L, "ObjToFunction", "Type 8 (tFunction): identity only, else errNotInThisVersion. Unreferenced."},
            {0x101604L, "ObjToWorkspace", "Type 9 (tWorkspace): identity only, else errNotInThisVersion. Unreferenced."},
            {0x101636L, "ObjToValueStack", "Type 10 (tValueStack): identity only, else errNotInThisVersion. Unreferenced."},
            {0x101668L, "ObjToExecStack", "Type 11 (tExecStack): identity only, else errNotInThisVersion. Unreferenced."},
            {0x10169AL, "ObjToPict", "Type 12 (tPict): identity only, else errNotInThisVersion. Unreferenced."},
            {0x101C70L, "ObjToPackedBool", "Type 13 (tBits)." + inout},
            {0x101C26L, "ObjToPictureBitmap", "Type 14 (tPictureBits): ObjToPackedBool, then relabel the type as 14." + inout}};
        int n = 0;
        for (Object[] f : fam) {
            Function fn = getFunctionAt(toAddr((Long) f[0]));
            if (fn == null) { println("no function at " + Long.toHexString((Long) f[0])); continue; }
            fn.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
                List.of(new ParameterImpl("value", HP, currentProgram)),
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            fn.setName((String) f[1], SourceType.USER_DEFINED);
            fn.setComment((String) f[2]);
            n++;
        }
        // TokenizeLine (type 5 in the family): char vector -> token string, in/out like the others
        Function tk = getFunctionAt(toAddr(0x100AB0L));
        tk.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("line", HP, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        tk.setComment("Type 5 (tTokens): tokenize a char vector (rank <= 1) into *line; tTokens passes, other types errDomain. "
            + "Optional leading label 'NAME:' kept as is. Blanks dropped; names -> &name&; numbers and strings -> [@]%handle% "
            + "(@ pads to an even handle offset); comments -> (lamp)text(lamp); other symbol chars kept. Bytes go through gKeyMap. "
            + "Errors: errLabel, errSyntax (unterminated string; parens+brackets sum != 0), errIllegalChar.");
        DataType ucp = new PointerDataType(UnsignedCharDataType.dataType, dtm);
        Object[][] tl = {{-0x10, HP, "lineArg"}, {-0x14, H, "tokens"}, {-0x1C, APLError, "err"}, {-0x24, ucp, "litStart"},
            {-0x28, ucp, "end"}, {-0x2A, dtm.getDataType(APL, "TokenByte") != null ? dtm.getDataType(APL, "TokenByte") : UnsignedCharDataType.dataType, "ch"}, {-0x30, UnsignedIntegerDataType.dataType, "cls"},
            {-0x34, IntegerDataType.dataType, "n"}, {-0x38, IntegerDataType.dataType, "parens"}, {-0x3C, IntegerDataType.dataType, "brackets"},
            {-0x40, H, "constant"}, {-0x48, UnsignedIntegerDataType.dataType, "handleBytes"}};
        StackFrame tfr = tk.getStackFrame();
        for (Object[] l : tl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : tfr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) tfr.clearVariable(o);
            }
            Variable x = tfr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else tfr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        // the one-byte marker strings it appends
        Object[][] marks = {{0x102306L, "tokNameMark", "& around a name"}, {0x102308L, "tokPadMark", "@ pad before a constant"},
                            {0x10230AL, "tokConstMark", "% around a constant handle"}, {0x10230CL, "tokCommentMark", "lamp around a comment"}};
        for (Object[] m : marks) {
            ghidra.program.model.address.Address a = toAddr((Long) m[0]);
            currentProgram.getListing().clearCodeUnits(a, a.add(1), false);
            createData(a, new ArrayDataType(CharDataType.dataType, 2, 1));
            currentProgram.getSymbolTable().createLabel(a, (String) m[1], SourceType.USER_DEFINED).setPrimary();
            currentProgram.getListing().setComment(a, CodeUnit.EOL_COMMENT, (String) m[2]);
        }

        // ObjToInteger's locals (entry-SP offsets)
        DataType X = dtm.getDataType(new CategoryPath("/MacOS"), "extended80");
        Object[][] loc = {{-0x10, HP, "valueArg"}, {-0x14, H, "src"}, {-0x18, H, "result"}, {-0x1C, new PointerDataType(dtm.getDataType(APL, "APLValue"), dtm), "srcPtr"},
            {-0x20, APLError, "err"}, {-0x24, UnsignedIntegerDataType.dataType, "count"}, {-0x28, UnsignedIntegerDataType.dataType, "i"},
            {-0x2C, new PointerDataType(ByteDataType.dataType, dtm), "srcData"}, {-0x30, new PointerDataType(IntegerDataType.dataType, dtm), "dstData"},
            {-0x3A, X, "tolerance"}, {-0x44, X, "rounded"}};
        StackFrame fr = getFunctionAt(toAddr(0x10039EL)).getStackFrame();
        for (Object[] l : loc) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable v = fr.getVariableContaining(off);
            if (v != null && v.getStackOffset() == off) { v.setDataType(t, SourceType.USER_DEFINED); v.setName((String) l[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        println("conversion family typed: " + n + " routines; ObjToInteger locals named");
    }
}
