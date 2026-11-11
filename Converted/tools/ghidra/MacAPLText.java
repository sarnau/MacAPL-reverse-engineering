// Text output and line input: PutChars, ReadLineChar/GetInputChar/InputAvailable, the
// constant output strings, and the Str255 buffers whose length byte callers pass to PutChars.
// Run after MacAPLDisplay (TokenByte/TokenCode, PutChar).
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLText extends GhidraScript {
    DataTypeManager dtm;

    void setLocals(long faddr, Object[][] vars) throws Exception {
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

    void proto(long addr, DataType ret, Object[][] params, String comment) throws Exception {
        Function f = getFunctionAt(toAddr(addr));
        List<Variable> ps = new ArrayList<>();
        for (Object[] p : params) ps.add(new ParameterImpl((String) p[0], (DataType) p[1], currentProgram));
        f.updateFunction("__consulair", new ReturnParameterImpl(ret, currentProgram), ps,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        if (comment != null) f.setComment(comment);
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
        DataType TB = dtm.getDataType(APL, "TokenByte"), APLError = dtm.getDataType(APL, "APLError");
        DataType TBP = new PointerDataType(TB, dtm), lg = IntegerDataType.dataType;
        DataType VecH = dtm.getDataType(APL, "APLVectorHandle");
        DataType Str255 = dtm.getDataType(MAC, "Str255");
        if (Str255 == null) Str255 = new ArrayDataType(UnsignedCharDataType.dataType, 256, 1);

        // PutChars: PutChar each byte (sign-extended); the result is the exhausted loop counter, i.e. errNone,
        // and errors from PutChar are dropped
        proto(0x50300L, APLError, new Object[][] {{"text", TBP}, {"len", lg}},
            "PutChar(text[0..len-1]); always returns errNone (D0 = the exhausted counter), PutChar errors are ignored; "
            + "len < 0 would loop ~2^32 times");
        setLocals(0x50300L, new Object[][] {{-0x14, TBP, "p"}, {-0x10, lg, "n"}});

        // line input
        proto(0x50000L, lg, new Object[][] {}, "non-zero when the task's input queue has a character");
        proto(0x5004EL, TB, new Object[][] {}, "next character from the task's input queue");
        proto(0xF0018L, lg, new Object[][] {{"line", VecH}},
            "Read one queued character into the char vector *line, echoing it: backspace removes the last character "
            + "(beep when empty); CR ends the line (returns -1); otherwise appended (returns 0). The growth is not checked.");
        setLocals(0xF0018L, new Object[][] {{-0x10, VecH, "lineArg"}, {-0x12, TB, "ch"}, {-0x16, TBP, "elem"}});

        // constant output strings (TokenByte arrays, so calls show the label)
        Object[][] strs = {
            {0x2D163DL, 3, "strBoolOne", "\" 1\": a true boolean"}, {0x2D1640L, 3, "strBoolZero", "\" 0\": a false boolean"},
            {0x2D1643L, 6, "strVRHeader", "\"    del\" before a function header (quad-VR numbering)"},
            {0x2D1649L, 4, "strLinePad", "blanks after [n] line numbers"},
            {0x2D164DL, 7, "strVRClose", "CR + \"    del\" after the last line"},
            {0x41B15L, 3, "strErrLBracket", "\" [\" before the line number in an error report"},
            {0x41B18L, 3, "strErrRBracket", "\"] \" after it"}, {0x41B1BL, 7, "strSixBlanks", "6 blanks: prompt / error indent"},
            {0x41B22L, 3, "strCaretCR", "caret (APL-font $BC) + CR under the error position"},
            {0x70E02L, 8, "strCRSixBlanks", "CR + 6 blanks (print listing)"}};
        SymbolTable st = currentProgram.getSymbolTable(); Listing lst = currentProgram.getListing();
        for (Object[] x : strs) {
            Address a = toAddr((Long) x[0]); int n = (Integer) x[1];
            lst.clearCodeUnits(a, a.add(n - 1), false);
            for (Symbol s : st.getSymbols(a)) if (s.getSource() != SourceType.USER_DEFINED) s.delete();
            createData(a, new ArrayDataType(TB, n, 1));
            st.createLabel(a, (String) x[2], SourceType.USER_DEFINED).setPrimary();
            lst.setComment(a, CodeUnit.EOL_COMMENT, (String) x[3]);
        }

        // Pascal-string buffers split by the decompiler into a length byte + characters
        Object[][] pstr = {{0x70756L, -0x11E, "objName"}, {0x40F8EL, -0x118, "lineText"}, {0x2C0484L, -0x1A4, "dateText"}};
        for (Object[] p : pstr) setLocals((Long) p[0], new Object[][] {{(Integer) p[1], Str255, (String) p[2]}});
        println("PutChars, line input, 10 output strings and 3 Str255 buffers typed");
    }
}
