// CloseEditWindow (CODE 6 $6036E): commit and close an object editor window; CmdEditObject (CODE 14 $E02AE):
// the Edit Object dialog that opens one. Run after MacAPLCompile.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLEditor extends GhidraScript {
    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
        DataType H = dtm.getDataType(APL, "APLValueHandle"), APLError = dtm.getDataType(APL, "APLError");
        DataType lg = IntegerDataType.dataType, Item = dtm.getDataType(APL, "ExecItem");
        DataType TER = dtm.getDataType(MAC, "TERec"), Str255 = dtm.getDataType(MAC, "Str255");
        DataType TERP = TER != null ? new PointerDataType(TER, dtm) : new PointerDataType(ByteDataType.dataType, dtm);

        Function f = getFunctionAt(toAddr(0x6036EL));
        f.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("editIndex", lg, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        f.setComment("Commit gEdits[editIndex] (CloseFrontWindow for window kinds $84/$85, CloseWorkspace). Peeks the exec stack of\n"
            + " gCurTask (not the window's ownerTask; CloseFrontWindow doesn't switch for edit windows): the top item must be\n"
            + " ecWaitVarEditor or ecWaitFnEditor, else errNotInThisVersion and the window stays open.\n"
            + " Variable (a char vector): SetValueCount(var, teLength), copy the TE text into it, PushValue(var).\n"
            + " Function: the TE text as a char vector -> CompileFunctionText; on error select lineStarts[errLine..errLine+1]\n"
            + " and show ALRT 349 (message, line number), window stays open; else DefineName(0, fn) (context 0: current scope).\n"
            + " Then item.b = $FF (InterpStep pops the wait item), PokeExec (its result overwrites PushValue's / DefineName's),\n"
            + " CloseWindow, TEDispose, slot freed, gTasks[ownerTask].editWindowIndex = -1.");
        Object[][] loc = {{-0x10, lg, "editIndexArg"}, {-0x18, lg, "ownerTask"}, {-0x1C, APLError, "err"}, {-0x20, lg, "errLine"},
            {-0x2C, Item, "item"}, {-0x30, TERP, "te"}, {-0x34, H, "text"}};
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
        // CmdEditObject: Commands > Edit Object... (DLOG 331)
        DataType CH = dtm.getDataType(MAC, "ControlHandle"), DP = dtm.getDataType(MAC, "DialogPtr"), WP = dtm.getDataType(MAC, "WindowPtr");
        DataType Rect = dtm.getDataType(MAC, "Rect"), SH = dtm.getDataType(MAC, "StringHandle"), sh = ShortDataType.dataType;
        Function ce = getFunctionAt(toAddr(0xE02AEL));
        ce.setComment("Edit Object dialog (DLOG 331), only with a session window in front. Checks gTasks[gCurTask].editWindowIndex < 0\n"
            + " BEFORE switching gCurTask to the front window's task (refCon) (bug). List item 5 filled by FillObjectList (1 = functions,\n"
            + " radio 7; 2 = variables, radio 8; item $28 from the filter toggles). OK: the selected cell or edit text 3 is looked up\n"
            + " (LookupName 0). Not found / no value: IsValidAPLName, NewValue(empty char vector or function), DefineName(0) (NewValue's\n"
            + " error is overwritten). Other lookup/define errors: ReportAPLError(err, 0, 0). Char vector or unlocked function:\n"
            + " system name -> get hook (an error returns with the dialog still open); OpenEditWindow. Rank != 1 errRank, locked\n"
            + " errLockedObject, other types errDomain: alert ALRT 344 and the dialog stays. The error lives in the item-handle slot,\n"
            + " so the last alert is shown again after each radio toggle.");
        Object[][] cl = {{-0x10, DP, "dlg"}, {-0x14, WP, "front"}, {-0x16, sh, "itemHit"}, {-0x18, sh, "itemType_or_len"},
            {-0x1E, SH, "str_or_textItem"}, {-0x126, Rect, "itemRect"}, {-0x12E, Rect, "dataBounds"}, {-0x132, H, "obj"},
            {-0x136, dtm.getDataType(MAC, "Handle"), "itemHandle_or_err"}, {-0x13A, lg, "showFunctions"},
            {-0x13E, CH, "radioFunctions"}, {-0x142, CH, "radioVariables"}, {-0x146, CH, "okButton"}, {-0x14A, lg, "cell"}};
        StackFrame cfr = ce.getStackFrame();
        for (Object[] l : cl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            if (t == null) continue;
            for (Variable old : cfr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) cfr.clearVariable(o);
            }
            Variable x = cfr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else cfr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        Function glue = getFunctionAt(toAddr(0xE08AAL));
        glue.setName("EditObjectDlgFilterGlue", SourceType.USER_DEFINED);
        glue.setComment("Pascal-convention ModalDialog filter glue: calls EditObjectDlgFilter with the arguments reversed");
        // OpenEditWindow (CODE 14 $E0AF0)
        Function oe = getFunctionAt(toAddr(0xE0AF0L));
        oe.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("obj", H, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        oe.setComment("Open an editor on obj (CmdEditObject, quad-EDIT). Char scalar/vector, or a function that no item on gCurTask's\n"
            + " exec stack refers to (handles compared in 24 bits; else errSuspendedFunctions); others errRank / errDomain.\n"
            + " First free gEdits slot (else errTooManyEditWindows): value, editWindowIndex and ownerTask = gCurTask, WIND 324 with\n"
            + " windowKind function/variable editor, refCon = slot, staggered by slot (8, 20). TE in APL font 242 size 12,\n"
            + " crOnly = -1 (no wrap), 32-pixel left margin for functions; scroll bars (v max 1800). Title = the object's name.\n"
            + " Text: DisplayValue(obj) captured into the TE's hText (outputMode 6, no quad-PW wrap); teLength = handle size (a short).\n"
            + " New function (count < 3): caret at the end. Pushes ecWaitFnEditor / ecWaitVarEditor {obj, a = b = 0}.\n"
            + " Errors from DisplayValue, PushValue/PopValue and PushExec are ignored.");
        Object[][] ol = {{-0x10, H, "objArg"}, {-0x14, WP, "w"}, {-0x1C, Rect, "viewRect"}, {-0x24, Rect, "destRect"},
            {-0x30, Item, "item"}, {-0x34, new PointerDataType(dtm.getDataType(APL, "APLValue"), dtm), "v"},
            {-0x38, lg, "savedOutputMode"}, {-0x3C, lg, "depth"}, {-0x13C, Str255, "title"}};
        StackFrame ofr = oe.getStackFrame();
        for (Object[] l : ol) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            if (t == null) continue;
            for (Variable old : ofr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) ofr.clearVariable(o);
            }
            Variable x = ofr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else ofr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        // SysEDIT: title quad-EDIT text
        Function se = getFunctionAt(toAddr(0x160E66L));
        se.setComment("title quad-EDIT text: text = value-stack depth 1 (right), title = depth 0 (left); the quad-EDIT object is unused.\n"
            + " text must be a char scalar or vector (rank >= 2 errNotInThisVersion, other types errDomain). OpenEditWindow(text) edits\n"
            + " that very handle; then the front window's title = the first ValueCount(title) mod 256 bytes of title's data (type not\n"
            + " checked), and both arguments are popped with PopAndDispose (results ignored). No result is pushed; the task then waits\n"
            + " on the editor item. A temporary text is freed here while the editor still holds it; a constant is edited in place.");
        Object[][] sl = {{-0x10, H, "valueArg"}, {-0x14, H, "text"}, {-0x18, H, "titleVal"}, {-0x1C, APLError, "err"}, {-0x11C, Str255, "title"}};
        StackFrame sfr = se.getStackFrame();
        for (Object[] l : sl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            if (t == null) continue;
            for (Variable old : sfr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) sfr.clearVariable(o);
            }
            Variable x = sfr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else sfr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        println("CloseEditWindow typed (TERec " + (TER != null) + "), CmdEditObject, OpenEditWindow and SysEDIT typed");
    }
}
