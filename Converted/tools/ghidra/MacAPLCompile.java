// CompileFunctionText (CODE 22 $160000): build a function value (APLFunction) from a character
// matrix (quad-FX) or a CR-separated character vector (the function editor). Run after MacAPLInterp.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLCompile extends GhidraScript {
    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL");
        DataType H = dtm.getDataType(APL, "APLValueHandle"), APLError = dtm.getDataType(APL, "APLError");
        DataType FNH = dtm.getDataType(APL, "APLFunctionHandle"), TB = dtm.getDataType(APL, "TokenByte");
        DataType V = dtm.getDataType(APL, "APLValue"), lg = IntegerDataType.dataType, by = ByteDataType.dataType;
        DataType TBP = new PointerDataType(TB, dtm), lgp = new PointerDataType(lg, dtm);

        Function f = getFunctionAt(toAddr(0x160000L));
        f.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("text", H, currentProgram), new ParameterImpl("fnOut", new PointerDataType(FNH, dtm), currentProgram),
                    new ParameterImpl("errLine", lgp, currentProgram), new ParameterImpl("unused", lgp, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setComment("Compile function text: a char matrix (rows = lines, width = row length) or a char vector with CR line ends.\n"
            + " Header (line 0): names separated by blanks; an optional 'Z<-' first; then F, X F, or X F Y (with a 4th name the first is dropped);\n"
            + " ';' starts the locals. Each header name and local becomes a variable (char scalar, vf2NoValue, vfSystem, plus\n"
            + " vfFnResult/vfFnLeftArg/vfFnRightArg) defined in fn->locals; fn->hdr.name = F; fn->header = packed names + ';' locals text.\n"
            + " Lines 1..n: leading blanks skipped; a leading 'NAME:' defines the label NAME = line number (int scalar, vfLocked|vfSystem);\n"
            + " the text is tokenized (TokenizeLine) and appended to fn->lines. Success: *fnOut = fn, TF_MODIFIED set.\n"
            + " Always: *errLine = current line (0 = header), *unused = 0. On error the function value is not disposed.");
        Object[][] loc = {
            {-0x10, lgp, "unusedArg"}, {-0x14, lgp, "errLineArg"}, {-0x18, new PointerDataType(FNH, dtm), "fnOutArg"}, {-0x1C, H, "textArg"},
            {-0x20, FNH, "fn"}, {-0x24, new PointerDataType(V, dtm), "t"}, {-0x26, TB, "ch"}, {-0x2A, TBP, "end"}, {-0x2E, TBP, "p"},
            {-0x32, TBP, "start"}, {-0x3A, APLError, "err"}, {-0x3E, lg, "lineNo"}, {-0x42, lg, "len"}, {-0x46, lg, "unused46"},
            {-0x48, by, "hdrState"}, {-0x4C, TBP, "resultName"}, {-0x50, TBP, "leftName"}, {-0x54, TBP, "fnName"},
            {-0x58, TBP, "rightName"}, {-0x5C, TBP, "localName"}, {-0x5E, by, "resultLen"}, {-0x60, by, "leftLen"},
            {-0x62, by, "fnNameLen"}, {-0x64, by, "rightLen"}, {-0x66, by, "localLen_or_inLabel"},
            {-0x6A, H, "lineText_or_label"}, {-0x6E, H, "var_or_tokens"}, {-0x7A, lg, "width"}, {-0x7E, lg, "left"}};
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
        // SysFX: quad-FX (CallSystemName handler)
        Function fx = getFunctionAt(toAddr(0x160B66L));
        fx.setComment("quad-FX R (R = top of the value stack; the quad-FX object itself is unused). R must be a char matrix\n"
            + " (errDomain / errRank otherwise). CompileFunctionText(R); success: DefineName in the workspace symbol table, which\n"
            + " replaces and disposes any existing object of that name (variable, locked or running function, system name),\n"
            + " result = the name as a char vector. errDefn/errLabel/errSyntax/errIllegalChar: result = int scalar, the failing\n"
            + " line (0 = header, not adjusted for quad-IO). Other errors are returned. R is popped and the result pushed.");
        Object[][] fl = {{-0x10, H, "valueArg"}, {-0x14, H, "arg"}, {-0x18, H, "result"}, {-0x1C, FNH, "fn"},
            {-0x20, APLError, "err"}, {-0x24, lg, "errLine"}, {-0x28, lg, "nameLen"}};
        StackFrame ffr = fx.getStackFrame();
        for (Object[] l : fl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            Variable x = ffr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off && x.getLength() == t.getLength()) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else { if (x != null) ffr.clearVariable(x.getStackOffset()); ffr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED); }
        }
        currentProgram.getListing().setComment(toAddr(0x162680L), CodeUnit.EOL_COMMENT, "0: length byte of an absent header name");
        println("CompileFunctionText typed");
    }
}
