// AssignName (CODE 21 $150774): N<-V, called by InterpStep with the name bytes between & & of the token line.
// Run after MacAPLSymTab and MacAPLInterp.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLAssign extends GhidraScript {
    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL");
        DataType H = dtm.getDataType(APL, "APLValueHandle"), APLError = dtm.getDataType(APL, "APLError");
        DataType STH = dtm.getDataType(APL, "SymbolTableHandle"), SID = dtm.getDataType(APL, "SysNameId");
        DataType ch = CharDataType.dataType, lg = IntegerDataType.dataType, cp = new PointerDataType(ch, dtm);

        Function f = getFunctionAt(toAddr(0x150774L));
        f.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("name", cp, currentProgram), new ParameterImpl("len", lg, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setComment("name<-V, V = top of the value stack (peeked, stays there as the result).\n"
            + " quad<-V: DisplayValueLine; quote-quad<-V: DisplayValue (no CR).\n"
            + " LookupName(0, name) (dynamic scope). Found (with or without a value):\n"
            + "   vfLocked -> errNone and nothing happens (labels, system functions, locked functions); tFunction -> errSyntax;\n"
            + "   system name -> its get handler first (CallSystemName(var, 0)); the picture variable (gPictBitmap): a bitmap value\n"
            + "   invalidates the picture window, any other value closes it.\n"
            + " Not found: len must be 1..255 (errSymbolName); a new global of V's type/rank/count is created and DefineName'd.\n"
            + " System name: the set handler runs with V temporarily carrying the target's sysId (CallSystemName(V, 1)).\n"
            + " Then ObjCopyIntoVar(V, var) copies the value; TF_MODIFIED is set.");
        Object[][] loc = {{-0x10, lg, "lenArg"}, {-0x14, cp, "nameArg"}, {-0x18, H, "var"}, {-0x1C, H, "value"},
            {-0x24, STH, "table"}, {-0x2C, APLError, "err"}, {-0x30, lg, "index"}, {-0x34, SID, "savedSysId"},
            {-0x136, new ArrayDataType(ch, 258, 1), "cName"}};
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
        Function oc = getFunctionAt(toAddr(0x100170L));
        oc.setComment("Copy the value *src into the variable dst; returns errNone, the copy in gTmpValue.\n"
            + " dst 0: NewHandle(src size) (not checked for NULL), name 0, vfTemporary set, result/arg flags cleared; its sysId is\n"
            + " read from the uninitialized new block. Otherwise SetHandleSize(dst, src size), not checked.\n"
            + " Keeps dst's name, sysId and flags vfFnResult/vfFnLeftArg/vfFnRightArg/vfTemporary/vfHidden/vfLocked (saved in a\n"
            + " bit-field byte around the BlockMove); everything else (type, rank, data, vfSystem, vfHasChildren, flags2) comes from\n"
            + " src. A shallow copy: nested elements and other child handles are shared, and dst's old children are not freed.");
        Object[][] ol = {{-0x10, H, "dstVar"}, {-0x14, H, "srcArg"}, {-0x16, ByteDataType.dataType, "savedBits"},
            {-0x28, new PointerDataType(dtm.getDataType(APL, "APLValue"), dtm), "d"}};
        StackFrame ofr = oc.getStackFrame();
        for (Object[] l : ol) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : ofr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) ofr.clearVariable(o);
            }
            Variable x = ofr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else ofr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        // value lifetime
        getFunctionAt(toAddr(0x50B6EL)).setComment("Free a value and what it owns; always errNone.\n"
            + " gPictBitmap: a temporary one is kept (return); otherwise gPictBitmap = 0 and the picture window is closed.\n"
            + " name handle freed. tTokens: every '%' byte is taken as a constant: DisposeValue(the 4 bytes after it), skip 6 bytes but\n"
            + " count 5 (also hits '%' in comments, reads past the end). tNested / tValueStack: DisposeIfTemp(each element).\n"
            + " tSymbolTable: DisposeValue(each entry's value). tFunction (sysId none): locals table with plain DisposeHandle (its\n"
            + " variables leak), header handle, DisposeValue(each line). tWorkspace: exec stack, value stack, symbols.\n"
            + " tPict: the PicHandle. tExecStack: nothing (items' tokenized lines leak). Finally DisposeHandle(value).");
        getFunctionAt(toAddr(0x50EA2L)).setComment("DisposeValue(value) only when it has vfTemporary (bit 7 of flags); variables, constants "
            + "(TokenizeLine clears the bit) and named values are kept. No NULL check. Temporaries: every nameless NewValue, ObjCopyIntoVar(src, 0) "
            + "copies, and the elements of a ';' list built by CollectIndexList (popped values stored as they are: temporaries stay temporaries, variables are stored as the variable objects), "
            + "so a nested array owns its elements. Callers: PopAndDispose, DisposeValue (nested / value-stack elements), DisplayValue, "
            + "PrimCompress, the quad-IO/PP/PW/RL/$1D set hooks.");
        getFunctionAt(toAddr(0x51422L)).setComment("PopValue, then DisposeIfTemp on the popped value; returns PopValue's error "
            + "(errInternalStack when the task's value stack is empty). PopValue decrements valueDepth on every pop, also below 0. "
            + "'Pop until error' loops (ReportAPLError entry, InterpStep before each prompt, SysRESET, NakedBranchUnwind) empty the "
            + "whole value stack, including the values of suspended lines.");
        getFunctionAt(toAddr(0x51362L)).setComment("Pop the top of the task's value stack ($Wos) into *value: errInternalStack when empty; "
            + "SetValueCount(stack, count-1) (the handle only shrinks when more than 96 bytes are free); valueDepth-- without a lower "
            + "bound or segment check. *value is set only on success; nothing is disposed.");
        getFunctionAt(toAddr(0x512D8L)).setComment("Push value: SetValueCount(stack, count+1), store it, valueDepth++. The handle itself is stored "
            + "(variables are pushed as themselves). Growth failures are missed by SetValueCount (ResErr bug).");
        {   // element size per APLType, read by SetValueCount / AppendData / ValueCount
            ghidra.program.model.address.Address ea = toAddr(0x7FFBA2L);
            currentProgram.getListing().clearCodeUnits(ea, ea.add(15), false);
            createData(ea, new ArrayDataType(ByteDataType.dataType, 16, 1));
            currentProgram.getSymbolTable().createLabel(ea, "gElemSize", SourceType.USER_DEFINED).setPrimary();
            currentProgram.getListing().setComment(ea, CodeUnit.EOL_COMMENT, "bytes per element by APLType: none 0, char 1, int 4, float 10, "
                + "bytebool 1, tokens 1, nested 4, symtab 8, function 4, workspace 4, valuestack 4, execstack 12, pict 4, bits 1 (bytes), "
                + "picturebits 1, [15] 0");
        }
        Function nv = getFunctionAt(toAddr(0x50334L));
        nv.setComment("Create a value: size = $10 + (byte)(4*rank) + data, data = count * gElemSize[type]; for tBits / tPictureBits the width\n"
            + " comes from the global gScalarExtent (<= $7FFF else errLength): rowBytes = 2*ceil(width/16), data = rowBytes*(count/width)\n"
            + " + 14 (an embedded BitMap: rowBytes, bounds 0,0,rows,width; baseAddr not set). NewHandle (not cleared) -> errWSFull.\n"
            + " Header: size, type, rank, sysId 0, flags 0, flags2 0. No name: vfTemporary. Name (C string): copied into a handle;\n"
            + " a byte $EF anywhere in it sets vfHidden. Shape zeroed (callers set it). tSymbolTable/tValueStack/tExecStack: rank 1,\n"
            + " shape = count. tFunction with count: vfHasChildren and items[0] = a new symbol table (not temporary). tWorkspace:\n"
            + " vfHasChildren, 3 items '$Wsy' symbols, '$WSI' exec stack, '$Wos' value stack. On an error the block (and the name\n"
            + " or children made so far) is leaked and *result is not set.");
        Object[][] nl = {{-0x2C, UnsignedIntegerDataType.dataType, "dataBytes"}, {-0x30, UnsignedIntegerDataType.dataType, "i_or_nameLen"},
            {-0x40, APLError, "err"}, {-0x42, ShortDataType.dataType, "rowBytes"}};
        StackFrame nfr = nv.getStackFrame();
        for (Object[] l : nl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : nfr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) nfr.clearVariable(o);
            }
            Variable x = nfr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else nfr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        getFunctionAt(toAddr(0x5121CL)).setComment("Append length bytes from data to the end of value (at its size field). Grows the handle to "
            + "size + length + 16 when needed; failure tested with ResErr instead of MemErr (bug, see SetValueCount). size += length; for "
            + "rank 1 also shape[0] += length / gElemSize[type] (truncating; 0 for tNone divides by zero); other ranks keep their shape. "
            + "HLock/HUnlock(value) around the copy: the unlock is unconditional (no caller holds a lock across the call). Callers: "
            + "TokenizeLine, CompileFunctionText, CollectIndexList, QuadSI_Get, NLCollectFromSymtab, QuadPORTS_Get.");
        getFunctionAt(toAddr(0x51126L)).setComment("Set the element count of a rank-1.. value: size = $10 + 4*rank + count*gElemSize[type]. "
            + "SetHandleSize(size + 16) when it must grow, or when more than 96 bytes are freed; otherwise only the size field. "
            + "Failure is tested with ResErr ($A60, Resource Manager) instead of MemErr ($220), so a failed grow returns errNone (bug). "
            + "The current count comes from the size field (not the shape) divided by gElemSize[type] (0 for tNone: divide by zero); "
            + "count*elemSize is not checked for overflow and a negative count is accepted. Only the size field changes, not the shape.");
        Function bl = getFunctionAt(toAddr(0x151882L));
        bl.setName("BuildIndexList_Dead", SourceType.USER_DEFINED);
        bl.setComment("Dyadic ';' (CallDyadicPrim char $3B -> JT225), unreachable: the line scanner turns ';' into an ecSemicolon marker\n"
            + " and CollectIndexList builds the list instead, so no ecPendingDyadic item ever carries ';'.\n"
            + " L;R (L = depth 0, R = depth 1): R a temporary rank-1 tNested -> L is prepended (SetValueCount not checked; a nested\n"
            + " R from parentheses or a function would be flattened); else a new 2-element tNested [L, R]. Operands go through\n"
            + " ObjDeepCopy (variables copied, temporaries kept) and stay vfTemporary.");
        getFunctionAt(toAddr(0x100000L)).setComment("Copy *value unless it is a temporary (then *value is unchanged). The copy: name 0, vfTemporary; "
            + "tNested elements copied recursively and their vfTemporary cleared (so DisposeValue of the copy keeps them); "
            + "types 7..12 -> errNotInThisVersion (copy kept). NewHandle checked; the original is not freed.");
        Function cil = getFunctionAt(toAddr(0x1245EL));
        cil.setComment("At '(', '[' or the line start (InterpStep): fold the ecSemicolon markers on top of the exec stack into one rank-1\n"
            + " tNested (nameless -> temporary), left to right. For each marker: the current segment's value (depth 0 -> 0 = empty slot,\n"
            + " 1 -> popped, more -> errSyntax) is appended, then valueDepth = marker.b (the depth to the right of that ';'). The last\n"
            + " segment is appended after the loop and the list pushed; no marker -> nothing happens. Elements are the popped values\n"
            + " as they are: temporaries (freed with the list) or the variable objects themselves (aliased).\n"
            + " An error inside the loop is overwritten by the last segment's PopValue/AppendData, and the list and popped values\n"
            + " are not freed on the error paths.");
        Object[][] cl = {{-0x18, dtm.getDataType(APL, "ExecItem"), "marker"}, {-0x1C, APLError, "err"}, {-0x20, H, "list"}, {-0x24, H, "elem"}};
        StackFrame cfr = cil.getStackFrame();
        for (Object[] l : cl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : cfr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) cfr.clearVariable(o);
            }
            Variable x = cfr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else cfr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        println("AssignName typed");
    }
}
