// ReportAPLError (CODE 4 $40F8E): set quad-EN/quad-DM, suspend the failing function, print the
// error report, then run quad-ELX / quad-ALX or display quad-DM. Run after MacAPLText.
// The register args are spilled to errCode/shownLine/caretPos; the last two are reset before they are read.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLErrorReport extends GhidraScript {
    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
        DataType APLError = dtm.getDataType(APL, "APLError"), H = dtm.getDataType(APL, "APLValueHandle");
        DataType Handle = dtm.getDataType(MAC, "Handle"), lg = IntegerDataType.dataType;

        Function f = getFunctionAt(toAddr(0x40F8EL));
        f.updateFunction("__consulair", new ReturnParameterImpl(VoidDataType.dataType, currentProgram),
            List.of(new ParameterImpl("err", APLError, currentProgram), new ParameterImpl("line", H, currentProgram),
                    new ParameterImpl("pos", lg, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setComment("Report err (InterpStep: gLastError + gErrFrame handle/pos; CmdEditObject: err, 0, 0).\n"
            + " line and pos are overwritten before use: the line is found again on the exec stack.\n"
            + " 1. Dispose the value stack; quad-EN := err; quad-DM emptied and made the capture target (outputMode 6).\n"
            + " 2. Walk the exec stack: pop items below ecImmediate; remember an immediate line; stop at quad-input (no line shown).\n"
            + "    At a function line: a locked function is popped (err becomes errDomain unless it is a system function) and the\n"
            + "    walk goes on in its caller; otherwise the frame is suspended (pos = -1) and, if the item under it is ecCallPending,\n"
            + "    the function's name is used and values above the call's saved depth are disposed. Exec stack empty: values cleared.\n"
            + " 3. Message STR# 339[err] (1..36, else 1). Workspace task: message + CR (not for errStopPoint), then\n"
            + "    'NAME[n] ' for a function line, else 6 blanks, the line via PrintFunctionLine, CR, and the caret under\n"
            + "    column pos when it is 0..99. Other tasks: ShowErrorAlert(message).\n"
            + " 4. quad-DM length = captured bytes - 1 (drops the final CR); output restored.\n"
            + " 5. errAttention: quad-ALX if non-empty, else quad-ELX; other errors: quad-ELX. If set and it tokenizes, it is\n"
            + "    pushed as an ecLatent item (also saved in latentItem, TF_LINE_PENDING); else quad-DM is displayed.\n"
            + " gErrorJustReported := $FF.");
        Object[][] loc = {
            {-0x18, APLError, "errCode"}, {-0x14, dtm.getDataType(APL, "APLValueHandle"), "shownLine"}, {-0x10, IntegerDataType.dataType, "caretPos"},
            {-0x11C, APLError, "status"}, {-0x120, lg, "lineNo_or_indent"}, {-0x124, lg, "savedOutputMode"},
            {-0x128, Handle, "fnName"}, {-0x12C, Handle, "savedCapture"}, {-0x130, H, "quadVar"}, {-0x134, H, "latentExpr"}};
        StackFrame fr = f.getStackFrame();
        for (Object[] l : loc) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }

        // system-variable names (APL-font $C2 = quad), C strings passed to LookupName
        Object[][] strs = {{0x41B0CL, 1, "strEmptyP", "empty Pascal string (ParamText filler)"},
            {0x41B0DL, 4, "strQuadEN", "quad-EN"}, {0x41B11L, 4, "strQuadDM", "quad-DM"},
            {0x41B25L, 5, "strQuadALX", "quad-ALX"}, {0x41B2AL, 5, "strQuadELX", "quad-ELX"}};
        SymbolTable st = currentProgram.getSymbolTable(); Listing lst = currentProgram.getListing();
        for (Object[] x : strs) {
            Address a = toAddr((Long) x[0]); int n = (Integer) x[1];
            lst.clearCodeUnits(a, a.add(n - 1), false);
            for (Symbol s : st.getSymbols(a)) if (s.getSource() != SourceType.USER_DEFINED) s.delete();
            createData(a, new ArrayDataType(CharDataType.dataType, n, 1));
            st.createLabel(a, (String) x[2], SourceType.USER_DEFINED).setPrimary();
            lst.setComment(a, CodeUnit.EOL_COMMENT, (String) x[3]);
        }

        // helpers
        Function sa = getFunctionAt(toAddr(0x41654L));
        sa.updateFunction("__consulair", new ReturnParameterImpl(VoidDataType.dataType, currentProgram),
            List.of(new ParameterImpl("message", new PointerDataType(CharDataType.dataType, dtm), currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        sa.setComment("ALRT 337 with ^0 = the C string message (converted to Pascal; length sign-extended for BlockMove)");
        Function tc = getFunctionAt(toAddr(0x50186L));
        tc.updateFunction("__consulair", new ReturnParameterImpl(lg, currentProgram),
            List.of(new ParameterImpl("te", dtm.getDataType(MAC, "TEHandle"), currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        tc.setComment("Column of the insertion end: 0 if the last character is CR, else teLength - lineStarts[nLines-1]. "
            + "Reads the byte before the text when teLength = 0.");
        Address ge = toAddr(0x7FEDC0L);
        lst.clearCodeUnits(ge, ge, false); createData(ge, ByteDataType.dataType);
        lst.setComment(ge, CodeUnit.EOL_COMMENT, "$FF after ReportAPLError");
        println("ReportAPLError typed");
    }
}
