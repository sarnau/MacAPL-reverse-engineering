// Symbol tables: types, prototypes and locals for SymTabSearch, LookupName,
// DefineName and RemoveName (CODE 5).
//   SymbolTable (tSymbolTable): APLValue header, count, SymEntry entries[count],
//     sorted by key = first 4 name bytes, big-endian, zero-padded (upper-cased for quad names, $C2);
//     equal keys are ordered by the rest of the name (the value's name handle).
//   FunctionValue (tFunction): [0] local SymbolTable, [1] header, [2..] tokenized lines.
//   HandleVector: rank-1 vector of handles (workspace and function layouts), used for lookup contexts.
// Run after MacAPLExecTypes (needs APLValue, Workspace, ExecItem).
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLSymTab extends GhidraScript {
    static final CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
    DataTypeManager dtm;
    DataType add(DataType t) { return dtm.addDataType(t, DataTypeConflictHandler.REPLACE_HANDLER); }
    DataType apl(String n) { return dtm.getDataType(APL, n); }
    DataType ptr(DataType t) { return new PointerDataType(t, dtm); }

    void proto(long addr, String name, DataType ret, Object[][] params, String comment) throws Exception {
        Function f = getFunctionAt(toAddr(addr));
        List<Variable> ps = new ArrayList<>();
        for (Object[] p : params) ps.add(new ParameterImpl((String) p[0], (DataType) p[1], currentProgram));
        f.updateFunction("__consulair", new ReturnParameterImpl(ret, currentProgram), ps,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setName(name, SourceType.USER_DEFINED);
        if (comment != null) f.setComment(comment);
    }

    void locals(long faddr, Object[][] vars) throws Exception {
        StackFrame fr = getFunctionAt(toAddr(faddr)).getStackFrame();
        for (Object[] v : vars) {
            int off = (Integer) v[0]; DataType t = (DataType) v[1];
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) v[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) v[2], off, t, SourceType.USER_DEFINED);
        }
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType, by = ByteDataType.dataType, ch = CharDataType.dataType;
        DataType APLValue = apl("APLValue"), H = apl("APLValueHandle"), APLError = apl("APLError");
        DataType Handle = dtm.getDataType(MAC, "Handle"), Ptr = dtm.getDataType(MAC, "Ptr");

        StructureDataType se = new StructureDataType(APL, "SymEntry", 0, dtm);
        se.setDescription("Symbol-table entry; the table is sorted by key, then by the rest of the name");
        se.add(H, "value", "named object (its name handle is value->name)");
        se.add(ulg, "key", "first 4 name bytes, big-endian, zero-padded; upper-cased for quad names");
        DataType SymEntry = add(se);

        StructureDataType st = new StructureDataType(APL, "SymbolTable", 0, dtm);
        st.setDescription("$Wsy / function locals: rank-1 value of type tSymbolTable");
        st.add(APLValue, "hdr", null); st.add(lg, "count", "number of entries");
        st.add(new ArrayDataType(SymEntry, 1, 8), "entries", "entries[count]");
        DataType SymbolTable = add(st);
        DataType SymbolTableHandle = add(new TypedefDataType(APL, "SymbolTableHandle", ptr(ptr(SymbolTable)), dtm));

        StructureDataType fv = new StructureDataType(APL, "FunctionValue", 0, dtm);
        fv.setDescription("Defined function (tFunction): count = lines + 2");
        fv.add(APLValue, "hdr", null); fv.add(lg, "count", null);
        fv.add(SymbolTableHandle, "locals", "[0] local symbol table");
        fv.add(Handle, "header", "[1] header names");
        fv.add(new ArrayDataType(H, 1, 4), "lines", "[2..] tokenized lines (tTokens): lines[k-1] is line k");
        DataType FunctionValue = add(fv);
        add(new TypedefDataType(APL, "FunctionHandle", ptr(ptr(FunctionValue)), dtm));

        Structure ws = (Structure) apl("Workspace");
        ws.replaceAtOffset(0x14, SymbolTableHandle, 4, "symbols", "$Wsy global symbol table");

        // a context may be a symbol table, a function or a workspace; functions and workspaces are
        // both rank-1 vectors of handles ([0] symbols/locals, [1] exec stack/header, [2] ...)
        StructureDataType hv = new StructureDataType(APL, "HandleVector", 0, dtm);
        hv.setDescription("Rank-1 vector of handles: workspace [symbols, execStack, valueStack], function [locals, header, lines...]");
        hv.add(APLValue, "hdr", null); hv.add(lg, "count", null);
        hv.add(new ArrayDataType(Handle, 3, 4), "items", "items[count] (declared with 3, the workspace size)");
        DataType HandleVector = add(hv);
        DataType APLObjectHandle = add(new TypedefDataType(APL, "HandleVectorHandle", ptr(ptr(HandleVector)), dtm));
        for (String gone : new String[] {"APLObjectHandle", "APLObject"}) {
            DataType g = apl(gone);
            if (g != null) dtm.remove(List.of(g), monitor);
        }

        DataType STH = SymbolTableHandle, ExecItemP = ptr(apl("ExecItem"));
        proto(0x51804L, "SymTabSearch", APLError, new Object[][] {{"table", STH}, {"name", ptr(ch)}, {"len", lg}, {"found", ptr(H)}, {"index", ptr(lg)}},
            "Search one symbol table (entries sorted by key, then by the rest of the name). key = first 4 name bytes, zero-padded, "
            + "compared as an unsigned big-endian long (= byte order); names starting with quad ($C2) are upper-cased (ToUpperASCII) first. "
            + "Linear scan, stopping at the first larger key; equal keys: names of the same length < 5 match, else bytes 4.. are compared "
            + "(unsigned; a shorter name sorts first). errNone: found with a value; errValue: absent (found = 0) or present without a value "
            + "(vf2NoValue). *index = position or insertion point. *found is cleared before the NULL check.");
        proto(0x51AB0L, "LookupName", APLError, new Object[][] {{"context", APLObjectHandle}, {"name", ptr(ch)}, {"len", lg}, {"found", ptr(H)}, {"table", ptr(STH)}, {"index", ptr(lg)}},
            "Dynamic-scope lookup. context 0 = current workspace: walk the exec stack from the top; every ecCallPending item (whose "
            + "function always has vfHasChildren) is a scope, searched in its locals table; then the globals. A function: its locals, then the "
            + "globals; a symbol table: that table. Other types: errNotInThisVersion. A name found without a value stops the search (errValue, "
            + "found != 0: a local shadows). Not found: errValue, found = 0, *table/*index = insertion point in the last table searched. "
            + "A dyadic call's item is pushed before its left argument is evaluated, so names there see the callee's locals (bug). "
            + "Other SymTabSearch errors return at once, without setting the outputs.");
        proto(0x51D26L, "DefineName", APLError, new Object[][] {{"context", APLObjectHandle}, {"value", H}, {"table", ptr(STH)}, {"index", ptr(lg)}},
            "Bind value under its own name (*value->name) via LookupName(context): absent -> insert an entry {key = first 4 name bytes, value} "
            + "at the insertion index of the last table searched (the globals for context 0 or a function); present -> DisposeValue(old) and "
            + "store value in its entry. When the old object had no value, value inherits its sysId and flag bits: lock, hidden, system, "
            + "result/left/right-arg and flags2 $80, but flags2 $20/$10/$08/$04 (trace, stop, ...) are all copied from the old vfLocked (bug). "
            + "No check that the old object is a variable, locked, running, or value itself. Insert: SetValueCount not checked. "
            + "Returns LookupName's error (except errValue), else errNone; *table/*index = where it went.");
        proto(0x5203CL, "RemoveName", APLError, new Object[][] {{"context", APLObjectHandle}, {"value", H}, {"unused", lg}},
            "Remove the entry for value's name (only when LookupName returns errNone).");

        DataType EntryP = ptr(SymEntry), TableP = ptr(SymbolTable), Bool = by;
        locals(0x51804L, new Object[][] {{-0x4C, by, "ch"}, {-0x46, Bool, "foldCase"}, {-0x44, ulg, "key"}, {-0x40, lg, "cmp"},
            {-0x3C, lg, "count"}, {-0x38, lg, "i"}, {-0x34, lg, "storedLen"}, {-0x30, lg, "j"}, {-0x2C, APLError, "err"},
            {-0x28, EntryP, "entry"}, {-0x24, TableP, "tablePtr"}, {-0x20, STH, "tableArg"}, {-0x1C, ptr(ch), "nameArg"},
            {-0x18, lg, "lenArg"}, {-0x14, ptr(H), "foundArg"}, {-0x10, ptr(lg), "indexArg"}});
        locals(0x51AB0L, new Object[][] {{-0x3C, ExecItemP, "frame"}, {-0x38, lg, "idx"}, {-0x34, lg, "depth"}, {-0x30, APLError, "err"},
            {-0x2C, H, "hit"}, {-0x28, STH, "tbl"}, {-0x24, APLObjectHandle, "ctx"}, {-0x20, ptr(ch), "nameArg"},
            {-0x1C, lg, "lenArg"}, {-0x18, ptr(H), "foundArg"}, {-0x14, ptr(STH), "tableArg"}, {-0x10, ptr(lg), "indexArg"}});
        locals(0x51D26L, new Object[][] {{-0x54, ptr(APLValue), "oldPtr"}, {-0x50, ptr(APLValue), "newPtr"}, {-0x4C, ulg, "key"},
            {-0x48, Ptr, "namePtr"}, {-0x44, Handle, "nameH"}, {-0x3C, EntryP, "entry"}, {-0x34, lg, "nameLen"},
            {-0x30, lg, "idx"}, {-0x2C, lg, "n"}, {-0x28, APLError, "err"}, {-0x24, H, "existing"}, {-0x20, STH, "tbl"},
            {-0x1C, APLObjectHandle, "ctxArg"}, {-0x18, H, "valueArg"}, {-0x14, ptr(STH), "tableArg"}, {-0x10, ptr(lg), "indexArg"}});
        locals(0x5203CL, new Object[][] {{-0x34, H, "found"}, {-0x30, EntryP, "entry"}, {-0x2C, STH, "table"}, {-0x28, Handle, "nameH"},
            {-0x24, lg, "count"}, {-0x20, lg, "index"}, {-0x1C, APLError, "err"}, {-0x18, APLObjectHandle, "ctxArg"},
            {-0x14, H, "valueArg"}, {-0x10, lg, "unusedArg"}});
        println("symbol-table types and prototypes applied");
    }
}
