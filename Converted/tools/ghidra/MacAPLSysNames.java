// System names (quad variables and functions): SysNameId enum for APLValue.sysId,
// the SysHandler type, CallSystemName (CODE 8 $80C06) and its 69 handlers.
//
// CallSystemName(value, assign) dispatches on value->sysId + assign: every system
// variable owns two ids (read = sysId, assign = sysId + 1); system functions own one.
// The handler is reached through its jump-table slot and gets the value handle in D0.
// sysId 0 (ordinary object) returns errNone; id $36 (assign to quad-MAC) and anything
// outside 1..$46 return errNotInThisVersion.
// The names are a string pool at $2B18EE (strSysNames) that NewWorkspace (CODE 43) passes to NewValue one by one.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLSysNames extends GhidraScript {
    static final CategoryPath APL = new CategoryPath("/MacAPL");
    // id, APL name, enum name, read JT, assign JT (0 = none), function?, note
    static final Object[][] NAMES = {
        {0x01, "⎕IO", "IO", 249, 267, false, "index origin (0 or 1)"},
        {0x03, "⎕TS", "TS", 271, 286, false, "time stamp"},
        {0x05, "⎕CT", "CT", 291, 257, false, "comparison tolerance (absolute)"},
        {0x07, "⎕DM", "DM", 288, 251, false, "diagnostic message"},
        {0x09, "⎕PP", "PP", 263, 279, false, "print precision"},
        {0x0B, "⎕UL", "UL", 268, 283, false, "user load (open workspaces)"},
        {0x0D, "⎕WA", "WA", 260, 276, false, "workspace available"},
        {0x0F, "⎕SI", "SI", 259, 275, false, "state indicator"},
        {0x11, "⎕", "Quad", 290, 253, false, "evaluated input / output"},
        {0x13, "⍞", "QuoteQuad", 282, 256, false, "character input / output"},
        {0x15, "⎕ALX", "ALX", 247, 274, false, "attention latent expression"},
        {0x17, "⎕ELX", "ELX", 252, 287, false, "error latent expression"},
        {0x19, "⎕LX", "LX", 262, 278, false, "latent expression"},
        {0x1B, "⎕EN", "EN", 289, 255, false, "error number"},
        {0x1D, null, "Unnamed1D", 250, 270, false, "not in the name table: read does nothing, assign checks an integer 0..120 and discards it"},
        {0x1F, "⎕CR", "CR", 238, 0, true, "canonical representation"},
        {0x20, "⎕FX", "FX", 244, 0, true, "fix (define) a function"},
        {0x21, "⎕LC", "LC", 246, 258, false, "line counter"},
        {0x23, "⎕LOAD", "LOAD", 324, 0, true, "load a workspace"},
        {0x24, "⎕XLOAD", "XLOAD", 323, 0, true, "load a workspace without running quad-LX"},
        {0x25, "⎕PR", "PR", 265, 281, false, "prompt replacement"},
        {0x27, "⎕PW", "PW", 269, 284, false, "print width"},
        {0x29, "⎕CLIPBOARD", "CLIPBOARD", 248, 264, false, "Mac clipboard (PICT -> bit array)"},
        {0x2B, "⎕RL", "RL", 261, 277, false, "random link"},
        {0x2D, "⎕SF", "SF", 254, 273, false, "quad-input prompt"},
        {0x2F, "⎕NC", "NC", 242, 0, true, "name class"},
        {0x30, "⎕VR", "VR", 226, 0, true, "visual representation; also used by quad-DEF (same id)"},
        {0x31, "⎕VERSION", "VERSION", 272, 285, false, "2 11 31415 from 'APLi' 0; assign is a no-op"},
        {0x33, "⎕EDIT", "EDIT", 229, 0, true, "open the editor"},
        {0x34, "⎕DUMP", "DUMP", 231, 0, true, "always errSymbolName"},
        {0x35, "⎕MAC", "MAC", 230, 0, true, "run 68000 code; id $36 (assign) is errNotInThisVersion"},
        {0x37, "⎕DL", "DL", 234, 0, true, "delay (pushes an ecDelay frame)"},
        {0x38, "⎕RESET", "RESET", 235, 0, true, "clear the state indicator"},
        {0x39, "⎕STOP", "STOP", 227, 0, true, "stop vector"},
        {0x3A, "⎕TRACE", "TRACE", 228, 0, true, "trace vector"},
        {0x3B, "⎕LOCK", "LOCK", 237, 0, true, "lock objects"},
        {0x3C, "⎕HIDE", "HIDE", 241, 0, true, "hide objects"},
        {0x3D, "⎕EX", "EX", 243, 0, true, "expunge objects"},
        {0x3E, "⎕NL", "NL", 245, 0, true, "name list"},
        {0x3F, "⎕SVO", "SVO", 236, 0, true, "shared variable offer: errNotInThisVersion"},
        {0x40, "⎕SVC", "SVC", 233, 0, true, "shared variable control: errNotInThisVersion"},
        {0x41, "⎕SVR", "SVR", 240, 0, true, "shared variable retract: errNotInThisVersion"},
        {0x42, "⎕SVQ", "SVQ", 239, 0, true, "shared variable query: errNotInThisVersion"},
        {0x43, "⎕PICT", "PICT", 266, 280, false, "picture window geometry; read does nothing"},
        {0x45, "⎕PORTS", "PORTS", 332, 331, false, "AppleTalk users (NBP lookup); assign does nothing"},
    };

    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        Memory mem = currentProgram.getMemory();
        DataType H = dtm.getDataType(APL, "APLValueHandle"), APLError = dtm.getDataType(APL, "APLError");

        // ---- enum: read id = sysId, assign id = sysId + 1 (the switch index in CallSystemName)
        EnumDataType e = new EnumDataType(APL, "SysNameId", 2, dtm);
        e.setDescription("APLValue.sysId of a system name; CallSystemName dispatches on sysId + assign");
        e.add("sidNone", 0, "ordinary object");
        for (Object[] n : NAMES) {
            int id = (Integer) n[0]; String en = (String) n[2];
            e.add("sid" + en, id, (n[1] != null ? n[1] + ": " : "") + n[6]);
            if ((Integer) n[4] != 0) e.add("sid" + en + "_Set", id + 1, "assign to " + (n[1] != null ? n[1] : en));
        }
        e.add("sidMAC_Set", 0x36, "assign to quad-MAC: errNotInThisVersion");
        DataType SysNameId = dtm.addDataType(e, DataTypeConflictHandler.REPLACE_HANDLER);
        Structure v = (Structure) dtm.getDataType(APL, "APLValue");
        DataTypeComponent sc = v.getComponentAt(0x0E);
        v.replaceAtOffset(0x0E, SysNameId, 2, "sysId", sc.getComment());

        // ---- handler type
        FunctionDefinitionDataType fd = new FunctionDefinitionDataType(APL, "SysHandler", dtm);
        fd.setReturnType(APLError);
        fd.setArguments(new ParameterDefinition[] {new ParameterDefinitionImpl("value", H, "the system name's value (D0)")});
        fd.setCallingConvention("__consulair");
        DataType SysHandler = dtm.addDataType(fd, DataTypeConflictHandler.REPLACE_HANDLER);
        DataType SysHandlerPtr = dtm.addDataType(new TypedefDataType(APL, "SysHandlerPtr", new PointerDataType(SysHandler, dtm), dtm),
            DataTypeConflictHandler.REPLACE_HANDLER);

        // ---- the dispatcher
        Function cs = getFunctionAt(toAddr(0x80C06L));
        cs.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("value", H, currentProgram), new ParameterImpl("assign", IntegerDataType.dataType, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        cs.setName("CallSystemName", SourceType.USER_DEFINED);
        cs.setComment("Dispatch a system name: handler[(*value)->sysId + assign](value). assign = 0 to read "
            + "(or call a system function), 1 to assign. sysId 0 -> errNone; id $36 or > $46 -> errNotInThisVersion.");
        StackFrame fr = cs.getStackFrame();
        Object[][] loc = {{-0x4C, SysHandlerPtr, "handler"}, {-0x20, APLError, "err"}, {-0x1C, IntegerDataType.dataType, "id"},
                          {-0x14, H, "valueArg"}, {-0x10, IntegerDataType.dataType, "assignArg"}};
        for (Object[] l : loc) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else if (x == null) fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }

        // the indirect call JSR (A0) at $80F26 calls handler(value): give that call site the SysHandler signature
        ghidra.program.model.pcode.HighFunctionDBUtil.writeOverride(cs, toAddr(0x80F26L), (FunctionSignature) SysHandler);

        // CallDyadicPrim (CODE 8 $80520) has the same pattern: a jump-table slot per primitive and an
        // indirect JSR (A0) at $80666 that passes no arguments (the primitives use the value stack)
        FunctionDefinitionDataType pd = new FunctionDefinitionDataType(APL, "PrimHandler", dtm);
        pd.setReturnType(APLError); pd.setArguments(new ParameterDefinition[0]); pd.setCallingConvention("__consulair");
        DataType PrimHandler = dtm.addDataType(pd, DataTypeConflictHandler.REPLACE_HANDLER);
        ghidra.program.model.pcode.HighFunctionDBUtil.writeOverride(getFunctionAt(toAddr(0x80520L)), toAddr(0x80666L), (FunctionSignature) PrimHandler);

        // ---- handlers: QuadXX_Get / QuadXX_Set for variables, SysXX for functions
        int named = 0;
        for (Object[] n : NAMES) {
            String en = (String) n[2]; boolean fn = (Boolean) n[5];
            String apl = n[1] != null ? (String) n[1] : "(unnamed id $1D)";
            named += handler((Integer) n[3], fn ? "Sys" + en : "Quad" + en + "_Get", H, APLError,
                (fn ? apl + " " : "read " + apl + ": ") + n[6]);
            if ((Integer) n[4] != 0)
                named += handler((Integer) n[4], "Quad" + en + "_Set", H, APLError, "assign " + apl);
        }

        // ---- the name strings NewWorkspace (CODE 43) passes to NewValue: 0xC2-prefixed, NUL-terminated (first: quad-XLOAD)
        Address t = toAddr(0x2B18EEL), end = toAddr(0x2B19E3L);
        SymbolTable st = currentProgram.getSymbolTable();
        for (Symbol old : st.getSymbols(t)) if (old.getName().equals("gSysNameTable")) old.delete();
        st.createLabel(t, "strSysNames", SourceType.USER_DEFINED).setPrimary();
        int strings = 0;
        for (Address p = t; p.compareTo(end) < 0; ) {
            int len = 0;
            while (mem.getByte(p.add(len)) != 0) len++;
            currentProgram.getListing().clearCodeUnits(p, p.add(len), false);
            createData(p, new ArrayDataType(CharDataType.dataType, len + 1, 1));
            strings++;
            p = p.add(len + 1);
        }
        currentProgram.getListing().setComment(t, CodeUnit.PLATE_COMMENT,
            "System names created by NewWorkspace, reverse-alphabetical; byte $C2 is the quad and $B2 the quote-quad in the APL font");
        println("SysNameId enum, SysHandler type, CallSystemName and " + named + " handlers named; " + strings + " name strings");
    }

    int handler(int jt, String name, DataType H, DataType ret, String comment) throws Exception {
        Address slot = toAddr(0x800000L + 32 + 8L * jt + 2);
        Address tgt = toAddr(currentProgram.getMemory().getInt(slot.add(2)) & 0xFFFFFFFFL);
        Function f = getFunctionAt(tgt);
        if (f == null) { println("no function for JT" + jt); return 0; }
        f.updateFunction("__consulair", new ReturnParameterImpl(ret, currentProgram),
            List.of(new ParameterImpl("value", H, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setName(name, SourceType.USER_DEFINED);
        f.setComment(comment + " [JT" + jt + "; via CallSystemName]");
        // name the jump-table slot after the handler, so the dispatch cases read addr = jt_<handler>
        SymbolTable st = currentProgram.getSymbolTable();
        for (Symbol old : st.getSymbols(slot)) if (old.getSymbolType() == SymbolType.LABEL && old.getName().startsWith("jt_")) old.delete();
        Function thunk = getFunctionAt(slot);                     // the slot's thunk function (MacAPLThunks)
        if (thunk != null) thunk.setName("jt_" + name, SourceType.USER_DEFINED);
        else st.createLabel(slot, "jt_" + name, SourceType.USER_DEFINED).setPrimary();
        return 1;
    }
}
