// Character classes: CharClass enum for the 256-word table gCharClass (A5-$44E),
// the keyboard map gKeyMap (A5-$24E), and the prototype of IsValidAPLName.
// Bit meanings come from the table contents (A5World) and the code that tests them:
// TokenizeLine (CODE 16), InterpStep (CODE 1), IsValidAPLName and the CODE 22 scanners.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLCharClass extends GhidraScript {
    static final CategoryPath APL = new CategoryPath("/MacAPL");

    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        EnumDataType e = new EnumDataType(APL, "CharClass", 2, dtm);
        e.setDescription("gCharClass bits per APL-font byte (scanned right to left by InterpStep)");
        Object[][] bits = {
            {"ccNone", 0, "no class: quotes, comment, unused codes"},
            {"ccNameStart", 0x0001, "may start a name: letters _ delta, also quad and quote-quad (start only)"},
            {"ccNameChar", 0x0002, "may continue a name: letters, digits, _ delta"},
            {"ccNumberStart", 0x0004, "may start a number: digits, high minus, ."},
            {"ccNumberChar", 0x0008, "may continue a numeric vector: digits, E e, high minus, ., blank, tab"},
            {"ccMonadic", 0x0010, "has a monadic form (execute, assign, branch, to-picture, ambivalent functions)"},
            {"ccDyadic", 0x0020, "has a dyadic form (take, encode, decode, ;, ambivalent functions, / \\)"},
            {"ccScalar", 0x0040, "scalar function"},
            {"ccBlank", 0x0080, "blank or tab"},
            {"ccMonadicOperator", 0x0400, "/ \\ (and the first-axis forms), each: operator when the left neighbour is ccLeftOperand"},
            {"ccProductOperator", 0x0800, ". (inner/outer product)"},
            {"ccLeftOperand", 0x1000, "may be the function left of an operator (jot and the dyadic scalar functions)"},
            {"ccRightOperand", 0x2000, "may be the function right of . (dyadic scalar functions)"},
            {"ccBracket", 0x4000, "( ) [ ] and the tokenizer's alternative parentheses $83/$84"},
            {"ccUnused8000", 0x8000, "set for = * + /= max min or and times nor nand; never tested by the code"}};
        for (Object[] b : bits) e.add((String) b[0], ((Number) b[1]).longValue(), (String) b[2]);
        DataType CC = dtm.addDataType(e, DataTypeConflictHandler.REPLACE_HANDLER);

        Listing lst = currentProgram.getListing(); SymbolTable st = currentProgram.getSymbolTable();
        Object[][] place = {{0x7FFBB2L, new ArrayDataType(CC, 256, 2), "gCharClass", "CharClass of each APL-font byte"},
                            {0x7FFDB2L, new ArrayDataType(UnsignedCharDataType.dataType, 256, 1), "gKeyMap", "typed byte -> APL-font byte (e.g. ^ -> $E9 iota)"}};
        for (Object[] p : place) {
            Address a = toAddr((Long) p[0]); DataType t = (DataType) p[1];
            lst.clearCodeUnits(a, a.add(t.getLength() - 1), false);
            for (Symbol s : st.getSymbols(new AddressSet(a.add(1), a.add(t.getLength() - 1)), SymbolType.LABEL, true))
                if (s.getSource() == SourceType.USER_DEFINED) s.delete();
            createData(a, t);
            st.createLabel(a, (String) p[2], SourceType.USER_DEFINED).setPrimary();
            lst.setComment(a, CodeUnit.EOL_COMMENT, (String) p[3]);
        }

        // IsValidAPLName(name, len): -1 if name[0] is ccNameStart and name[1..len-1] are ccNameChar, else 0
        Function f = getFunctionAt(toAddr(0x1016CCL));
        List<Variable> ps = List.of(
            new ParameterImpl("name", new PointerDataType(UnsignedCharDataType.dataType, dtm), currentProgram),
            new ParameterImpl("len", IntegerDataType.dataType, currentProgram));
        f.updateFunction("__consulair", new ReturnParameterImpl(IntegerDataType.dataType, currentProgram), ps,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setComment("Name syntax test: returns -1 (true) when name[0] has ccNameStart and every following byte has ccNameChar; "
            + "0 otherwise, also for len <= 0. A lone quad/quote-quad passes; a quad inside a name does not.");

        // caller CmdEditObject: the name typed into the dialog is a Str255 at -0x11E
        StackFrame fr = getFunctionAt(toAddr(0xE02AEL)).getStackFrame();
        DataType Str255 = dtm.getDataType(new CategoryPath("/MacOS"), "Str255");
        if (Str255 == null) Str255 = new ArrayDataType(UnsignedCharDataType.dataType, 256, 1);
        for (Variable v : fr.getStackVariables()) {
            int o = v.getStackOffset();
            if (o != -0x11E && o < -0x11E + 256 && -0x11E < o + v.getLength()) fr.clearVariable(o);
        }
        Variable v = fr.getVariableContaining(-0x11E);
        if (v != null && v.getStackOffset() == -0x11E) { v.setDataType(Str255, SourceType.USER_DEFINED); v.setName("objName", SourceType.USER_DEFINED); }
        else fr.createVariable("objName", -0x11E, Str255, SourceType.USER_DEFINED);
        println("CharClass applied to gCharClass; IsValidAPLName prototype set");
    }
}
