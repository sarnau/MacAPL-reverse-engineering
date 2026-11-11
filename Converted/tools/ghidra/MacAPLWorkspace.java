// NewWorkspace (CODE 43 $2B0000): File > New and start-up. Run after MacAPLSysNames.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLWorkspace extends GhidraScript {
    public void run() throws Exception {
        Function f = getFunctionAt(toAddr(0x2B0000L));
        f.setComment("File > New (DoMenuCommand) and start-up (InitApplication). gCurTask = first slot with wsRoot 0 (none: errTooManyWorkspaces\n"
            + " with gCurTask left at 4); NewWorkspaceTask(&wsRoot, STR 331) builds the task and its window. Then 48 system names, each\n"
            + " NewValue(name from strSysNames) + sysId + flags + DefineName(0); any error returns at once, leaving the slot half built.\n"
            + " Functions (tFunction, count 0, vfLocked|vfSystem|vfHidden, vf2Permanent, valence/result flags): XLOAD VR TRACE SVR SVQ SVO\n"
            + " SVC STOP RESET NL NC MAC LOCK LOAD HIDE FX EX EDIT DUMP DL DEF CR; NC, EDIT and DEF also get vfHasChildren; DEF has\n"
            + " sysId sidVR (runs quad-VR). Variables (vfSystem|vfHidden; WA VERSION UL TT TS SI NLT LC EN DM AV also vfLocked):\n"
            + " IO 1, PP 10, PW 75, TT 60 (no sysId), CT ~1.42E-14 (extended at $2B19EE), RL 16807, SF 'quad:' CR + 6 blanks (gTasks.quadSF\n"
            + " = the variable), PICT 6 ints, PORTS 0x0 char matrix, AV 0..255, NLT from a string resource (no sysId), TS 7 ints, VERSION\n"
            + " 3 ints, empty LX/ELX/ALX/DM/SI/PR/CLIPBOARD, EN 0, LC empty; quad and quote-quad (vf2Permanent).");
        currentProgram.getListing().setComment(toAddr(0x2B19EEL), CodeUnit.EOL_COMMENT, "quad-CT default, SANE extended 3FD0 FFC00000C99D6631 = 1.4197e-14");
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
        DataType WH = dtm.getDataType(APL, "WorkspaceHandle"), APLError = dtm.getDataType(APL, "APLError");
        DataType CSP = dtm.getDataType(MAC, "ConstStringPtr"), Rect = dtm.getDataType(MAC, "Rect"), WP = dtm.getDataType(MAC, "WindowPtr");
        Function t = getFunctionAt(toAddr(0x50700L));
        t.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("wsRootOut", new PointerDataType(WH, dtm), currentProgram), new ParameterImpl("title", CSP, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        t.setComment("Set up gTasks[gCurTask] (NewWorkspace): *wsRootOut = NewValue(tWorkspace, 3 children) named title (a Pascal string\n"
            + " passed as a C name). Session window WIND 323 in the task's windowRecord, kind kMacAPLSession, refCon = task, title,\n"
            + " staggered by (8, 20) per slot. fileInfoValid $FF, fileType 'APLw', version/vRefNum 0, wsName = 64 bytes from title.\n"
            + " inputQueue = NewHandle($A6), outputBuffer = NewHandle($110) (not checked; +4..+$F cleared), inputLine = '$Wst' empty\n"
            + " char vector. TE in APL font 242, destRect 1152 wide, crOnly -1; v/h scroll bars. outputMode = inputMode = 1, flags:\n"
            + " TF_INIT set, ZOOMED/08/LINE_PENDING/MODIFIED/NO_RESULT_DISPLAY cleared; editWindowIndex -1, siWindow 0, depths 0,\n"
            + " lineEnd 0; gOpenWSCount++. A failing inputLine returns with wsRoot and the window already set.");
        Object[][] l = {{-0x10, CSP, "titleArg"}, {-0x14, new PointerDataType(WH, dtm), "wsRootOutArg"}, {-0x18, WH, "ws"},
            {-0x1C, APLError, "err"}, {-0x20, dtm.getDataType(MAC, "Ptr"), "buf"}, {-0x24, WP, "w"}, {-0x2C, Rect, "viewRect"}, {-0x34, Rect, "destRect"}};
        StackFrame fr = t.getStackFrame();
        for (Object[] x : l) {
            int off = (Integer) x[0]; DataType ty = (DataType) x[1];
            if (ty == null) continue;
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + ty.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable v = fr.getVariableContaining(off);
            if (v != null && v.getStackOffset() == off) { v.setDataType(ty, SourceType.USER_DEFINED); v.setName((String) x[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) x[2], off, ty, SourceType.USER_DEFINED);
        }
        println("NewWorkspace commented, NewWorkspaceTask typed (WorkspaceHandle " + (WH != null) + ")");
    }
}
