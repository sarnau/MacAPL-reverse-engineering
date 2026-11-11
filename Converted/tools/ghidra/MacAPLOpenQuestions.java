// Comments for the open questions settled in ANALYSIS.md §11: the →N stop-bit off-by-one,
// event 9 (Attention), the unused task flags and the Key1Trans byte. Also makes QuadQuad_Set
// decompile: its default-style structuring fails ("Could not finish collapsing block structure");
// a RETURN flow override on one of its two branches to the shared epilogue fixes that, and
// the C it then gives matches the asm. Idempotent. Run last.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;

public class MacAPLOpenQuestions extends GhidraScript {
    public void run() throws Exception {
        Object[][] c = {
            {0x151A24L, "branch B (JT224): an empty B is a no-op. Otherwise N = the first element (ObjToInteger); from immediate\n"
                + " execution it resumes the suspended function below; it stores N as the frame's line (code = low word of N),\n"
                + " sets a = 1 (entered by branch) and TF_NO_RESULT_DISPLAY, and returns errStopPoint when that line's stop bit is set.\n"
                + " BUG: function elements are [0] locals, [1] header, [k+1] line k (SysSTOP uses (k+2)*4+$10, InterpStep code+1),\n"
                + " but this reads element N ((N+1)*4+$10, $151BAA-$151BC0) = line N-1. InterpStep skips its own stop test for\n"
                + " branched lines (a == 1), so after ->N a stop on line N is missed and one on line N-1 fires.\n"
                + " BUG: N is not range-checked: N above the line count + 1 (the usual ->100 exit) or negative reads a long past the\n"
                + " element array and dereferences it as a handle: an address error on an odd value, else a random STOP POINT.\n"
                + " B and its integer copy are never disposed."},
            {0x12624L, "One event: SystemTask, idle the front window's TextEdit and set the cursor, then GetNextEvent(everyEvent).\n"
                + " Dispatch (table at $1286C): mouseDown, keyDown, autoKey (not with Cmd), updateEvt, diskEvt, activateEvt, driverEvt,\n"
                + " app4Evt (suspend/resume). Event code 9, unused by the Event Manager, returns errAttention (13): an interrupt hook\n"
                + " for an outside program (nothing here calls PostEvent). networkEvt (10) and the app events are ignored.\n"
                + " Returns the handler's error; restores the port, gCurTask and gCurEdit."},
            {0x13684L, "byte (Key1Trans)+2 := $FF; called by QuitApp/CmdQuit before ExitToShell. ClearKey1TransFlag clears it on\n"
                + " start-up, activate and every event. Key1Trans ($29E) is the keyboard translator: in ROM the write is ignored,\n"
                + " with the System file's RAM translator it patches that code. Nothing in the release installs a translator, so it is\n"
                + " presumably a flag of a separately supplied APL keyboard translator [open]."},
        };
        for (Object[] x : c) {
            Function f = getFunctionAt(toAddr((Long) x[0]));
            if (f == null) { println("no function at " + Long.toHexString((Long) x[0])); continue; }
            f.setComment((String) x[1]);
        }
        currentProgram.getListing().setComment(toAddr(0x127EAL), CodeUnit.EOL_COMMENT, "event 9 -> errAttention");

        Instruction qb = getInstructionAt(toAddr(0x1705A4L));   // bra.b $17057C (unlk; rts)
        qb.setFlowOverride(FlowOverride.RETURN);
        currentProgram.getListing().setComment(qb.getAddress(), CodeUnit.EOL_COMMENT,
            "flow override RETURN: a branch to the epilogue; without it the decompiler can't structure this function");
        getFunctionAt(toAddr(0x17055AL)).setComment("assign quad (quad <- X): push X, DisplayValueLine (print it and end the line), PopValue it back\n"
            + " into the parameter's frame slot (result ignored), return the display error. The caller (CallSystemName) still\n"
            + " owns X. [JT253] The bra at $1705A4 carries a RETURN flow override so that the decompiler can structure it.");

        DataTypeManager dtm = currentProgram.getDataTypeManager();
        ghidra.program.model.data.Enum tf = null;
        for (java.util.Iterator<DataType> it = dtm.getAllDataTypes(); it.hasNext();) {
            DataType d = it.next();
            if (d.getName().equals("TaskFlags") && d instanceof ghidra.program.model.data.Enum) tf = (ghidra.program.model.data.Enum) d;
        }
        if (tf != null) {
            Object[][] fl = {{"TF_02", 0x02L, "never set or tested"}, {"TF_08", 0x08L, "only cleared by NewWorkspaceTask ($50A9E); never set or read"}};
            for (Object[] f : fl) {
                if (tf.contains((String) f[0])) tf.remove((String) f[0]);
                tf.add((String) f[0], (Long) f[1], (String) f[2]);
            }
        } else println("TaskFlags not found");
        println("open-question comments set");
    }
}
