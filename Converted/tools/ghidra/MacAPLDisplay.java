// DisplayValue (CODE 45 $2D04AA): print the top of the value stack by type.
// Names its locals, and types PrintFunctionLine and DumpSymbolTable.
// Several stack slots are reused by the compiler for unrelated values; their names say so.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLDisplay extends GhidraScript {
    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL");
        DataType H = dtm.getDataType(APL, "APLValueHandle"), APLError = dtm.getDataType(APL, "APLError");
        DataType V = new PointerDataType(dtm.getDataType(APL, "APLValue"), dtm);
        DataType lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType, sh = ShortDataType.dataType;
        DataType STH = dtm.getDataType(APL, "SymbolTableHandle");

        Function dv = getFunctionAt(toAddr(0x2D04AAL));
        dv.setComment("Print the top of the value stack (PeekValue depth 0) by type:\n"
            + " tChar: cols chars per row; tInt: NumToString, right-aligned columns for rank > 1; tFloat: FormatExtended with quad-PP-1 digits;\n"
            + " tByteBool/tBits: ' 1'/' 0'; tTokens: PrintFunctionLine; tNested: each element recursively, no separators;\n"
            + " tSymbolTable: DumpSymbolTable; tFunction: header + numbered lines (quad-VR style when gPrintPortOrVRFlag is non-zero: quad-VR or printing);\n"
            + " tPict/tPictureBits: shown in the picture window (placed and sized by quad-PICT, else the picture size); others errNotInThisVersion.\n"
            + " After each row of planes (shape[rank-2] rows) one extra blank line. Polls DoOneEvent: attention -> errAttention.\n"
            + " Sets gHitPart = -1 (DisplayValueLine then ends the line) or 0 for pictures.");
        Object[][] loc = {
            {-0x10, H, "value"}, {-0x14, H, "elem"}, {-0x18, V, "v"}, {-0x1C, APLError, "err"},
            {-0x20, ulg, "type"}, {-0x24, ulg, "rank"}, {-0x2C, lg, "lineNo"}, {-0x30, lg, "elemSize"},
            {-0x34, ulg, "count"}, {-0x38, lg, "vrNumbering_or_width"}, {-0x3A, sh, "digits"},
            {-0x70, new ArrayDataType(UnsignedCharDataType.dataType, 54, 1), "numStr"},
            {-0x74, new PointerDataType(UnsignedCharDataType.dataType, dtm), "p"},
            {-0x98, ulg, "cols"}, {-0x9C, lg, "rowsPerPlane"}, {-0xA0, ulg, "col_or_len"},
            {-0xA4, lg, "row"}, {-0xA8, ulg, "colWidth"}, {-0xAC, ulg, "pad"}, {-0xB0, lg, "scratch"}};
        StackFrame fr = dv.getStackFrame();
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

        // TokenByte: the bytes of a tokenized line (tTokens) that the tokenizer, the executor and
        // PrintFunctionLine treat specially; every other byte is an APL-font character of a name or symbol
        EnumDataType te = new EnumDataType(APL, "TokenByte", 1, dtm);
        te.setDescription("APL-font character code: the markers of a tokenized line, the punctuation InterpStep dispatches on, and a few output characters; other values are plain characters");
        Object[][] tb = {{"tokBackspace", 0x08, "backspace (keyboard input / echo)"}, {"tokCR", 0x0D, "carriage return (output)"}, {"tokSpace", 0x20, "blank (output; dropped by the tokenizer)"},
            {"tokRho", 0xA8, "rho (output: object sizes in listings)"}, {"tokHighMinus", 0xAA, "high minus (output: negative numbers)"},
            {"tokConst", 0x25, "% before and after a constant's 4-byte handle"},
            {"tokName", 0x26, "& before and after a name"}, {"tokQuote", 0x27, "' (input text only; strings become constants)"},
            {"tokLParen", 0x28, "("}, {"tokRParen", 0x29, ")"}, {"tokLabel", 0x3A, ": after a leading label"},
            {"tokSemicolon", 0x3B, "; (index separator)"}, {"tokPad", 0x40, "@ pad so a constant's handle is at an even offset"},
            {"tokLBracket", 0x5B, "["}, {"tokRBracket", 0x5D, "]"},
            {"tokAltLParen", 0x83, "alternative ( (treated like tokLParen; not printed)"},
            {"tokAltRParen", 0x84, "alternative ) (treated like tokRParen; not printed)"},
            {"tokComment", 0xC7, "lamp before and after a comment"}, {"tokAssign", 0xD2, "left arrow"}, {"tokBranch", 0xD4, "right arrow"}};
        for (Object[] t : tb) te.add((String) t[0], ((Number) t[1]).longValue(), (String) t[2]);
        DataType TokenByte = dtm.addDataType(te, DataTypeConflictHandler.REPLACE_HANDLER);
        DataType tokp = new PointerDataType(TokenByte, dtm);
        Object[][] tg = {{0x7FFEF4L, tokp, "gScanPtr", "InterpStep's cursor into the tokenized line (scans right to left)"},
                         {0x7FFEB6L, TokenByte, "gScratchByte", "current token byte in InterpStep; also the scheduler's task-try counter"}};
        for (Object[] g : tg) {
            ghidra.program.model.address.Address a = toAddr((Long) g[0]); DataType t = (DataType) g[1];
            currentProgram.getListing().clearCodeUnits(a, a.add(t.getLength() - 1), false);
            createData(a, t);
            currentProgram.getSymbolTable().createLabel(a, (String) g[2], SourceType.USER_DEFINED).setPrimary();
            currentProgram.getListing().setComment(a, CodeUnit.EOL_COMMENT, (String) g[3]);
        }

        // PrintFunctionLine(tokens, len, caretPos): print a tokenized line as APL text; returns the display
        // column of byte position caretPos (ReportAPLError puts the caret there; DisplayValue passes 0)
        Function pf = getGlobalFunctions("PrintFunctionLine").get(0);
        DataType ucp = tokp;
        pf.updateFunction("__consulair", new ReturnParameterImpl(lg, currentProgram),
            List.of(new ParameterImpl("tokens", tokp, currentProgram),
                    new ParameterImpl("len", lg, currentProgram), new ParameterImpl("caretPos", lg, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        pf.setComment("Untokenize: skip &name& delimiters, @ pads and $83/$84; a blank only where a delimiter is directly followed by "
            + "& or %; a blank before a comment; %hhhh% constants printed by DisplayValue into a capture handle (outputMode 6), "
            + "quoted when tChar. Returns the output column of byte position caretPos (counting while caretPos > 0).");
        Object[][] pl = {{-0x10, lg, "caretLeft"}, {-0x14, lg, "lenArg"}, {-0x18, ucp, "p"}, {-0x1C, ucp, "end"},
            {-0x20, APLError, "dispErr"}, {-0x24, lg, "column"}, {-0x28, lg, "savedOutputMode"}, {-0x2C, lg, "capturedLen"},
            {-0x30, H, "constant"}, {-0x34, dtm.getDataType(new CategoryPath("/MacOS"), "Handle"), "capture"}};
        StackFrame pfr = pf.getStackFrame();
        for (Object[] l : pl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : pfr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) pfr.clearVariable(o);
            }
            Variable x = pfr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else pfr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        // the current byte is kept zero-extended in D6 (andi.l #$ff / cmpi.l): type that register variable
        // with TokenCode, a 32-bit twin of TokenByte, so its comparisons print as token names
        EnumDataType tc = new EnumDataType(APL, "TokenCode", 4, dtm);
        tc.setDescription("A TokenByte widened to 32 bits (register copies); same values");
        ghidra.program.model.data.Enum tbE = (ghidra.program.model.data.Enum) TokenByte;
        for (long val : tbE.getValues()) tc.add(tbE.getName(val), val, tbE.getComment(tbE.getName(val)));
        DataType TokenCode = dtm.addDataType(tc, DataTypeConflictHandler.REPLACE_HANDLER);
        ghidra.app.decompiler.DecompInterface di = new ghidra.app.decompiler.DecompInterface();
        di.openProgram(currentProgram);
        ghidra.program.model.pcode.HighFunction hf = di.decompileFunction(pf, 60, monitor).getHighFunction();
        if (hf != null)
            for (Iterator<ghidra.program.model.pcode.HighSymbol> it = hf.getLocalSymbolMap().getSymbols(); it.hasNext();) {
                ghidra.program.model.pcode.HighSymbol hs = it.next();
                VariableStorage vs = hs.getStorage();
                boolean d6 = vs.isRegisterStorage() && vs.getRegister() != null && vs.getRegister().getName().equals("D6");
                if (hs.getName().equals("ch") || (d6 && hs.getDataType().getLength() == 4))
                    ghidra.program.model.pcode.HighFunctionDBUtil.updateDBVariable(hs, "ch", TokenCode, SourceType.USER_DEFINED);
            }
        di.dispose();

        // PutChar(token): write one character to the current output (session TE, capture handle, printer)
        Function pc = getFunctionAt(toAddr(0x501E0L));
        pc.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("token", TokenCode, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);

        Function ds = getGlobalFunctions("DumpSymbolTable").get(0);
        ds.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("table", STH, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        currentProgram.getListing().setComment(toAddr(0x7FEDA4L), CodeUnit.EOL_COMMENT,
            "FindControl/TrackControl part code; also 'display needs a final CR' for DisplayValue/DisplayValueLine");
        println("DisplayValue locals named; PrintFunctionLine and DumpSymbolTable typed");
    }
}
