// Name and type the remaining stack locals of the event loop, windows, menus, printing, dialogs and reference window. Run after MacAPLBugComments.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class MacAPLLocals2UI extends GhidraScript {

    void locals(long faddr, Object[][] vars) throws Exception {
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

    DataTypeManager dtm;
    DataType mac(String n) throws Exception { DataType t = dtm.getDataType(new CategoryPath("/MacOS"), n); if (t == null) throw new Exception("/MacOS/" + n + " not found"); return t; }
    DataType apl(String n) throws Exception { DataType t = dtm.getDataType(new CategoryPath("/MacAPL"), n); if (t == null) throw new Exception("/MacAPL/" + n + " not found"); return t; }
    DataType ptr(DataType t) { return new PointerDataType(t, dtm); }

    @Override
    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType i4 = IntegerDataType.dataType, u4 = UnsignedIntegerDataType.dataType;
        DataType i2 = ShortDataType.dataType, u2 = UnsignedShortDataType.dataType;
        DataType chp = ptr(CharDataType.dataType), bp = ptr(ByteDataType.dataType);
        DataType err = apl("APLError"), vh = apl("APLValueHandle");
        DataType win = mac("WindowPtr"), dlg = mac("DialogPtr"), ctl = mac("ControlHandle"), te = mac("TEHandle");
        DataType rect = mac("Rect"), pt = mac("Point"), cell = mac("Cell"), str = mac("Str255"), sh = mac("StringHandle");
        DataType h = mac("Handle"), p = mac("Ptr"), port = mac("GrafPtr"), oserr = mac("OSErr"), sfr = mac("SFReply");
        DataType evp = ptr(mac("EventRecord")), shp = ptr(i2);

        // HasLeftOperand: token cursor (D0 copy), name length, LookupName result
        locals(0x1238a, new Object[][] { { -0x10, ptr(apl("TokenByte")), "cursor" }, { -0x14, i4, "nameLen" }, { -0x18, err, "err" }, { -0x1c, vh, "fnValue" } });
        // DoOneEvent: front window, saved port/task/edit, content rect and mouse for the cursor shape
        locals(0x12624, new Object[][] { { -0x10, win, "front" }, { -0x12, mac("WindowKind"), "kind" }, { -0x16, port, "savedPort" }, { -0x1a, err, "err" },
            { -0x1e, i4, "savedTask" }, { -0x22, i4, "savedEdit" }, { -0x2a, rect, "contentRect" }, { -0x2e, pt, "mouse" } });
        // DoMouseDown: only the result slot is in the frame (A6-0x38 is below it)
        locals(0x128a4, new Object[][] { { -0x10, err, "err" } });
        // HScrollAction: control/part copies, scroll delta, unused direction flag, new control value
        locals(0x12f10, new Object[][] { { -0x14, ctl, "controlArg" }, { -0xe, i2, "partArg" }, { -0x18, i4, "delta" }, { -0x1c, i4, "upFlag" }, { -0x20, i4, "newValue" } });
        // VScrollAction
        locals(0x13070, new Object[][] { { -0x14, ctl, "controlArg" }, { -0xe, i2, "partArg" }, { -0x18, i4, "delta" }, { -0x20, i4, "newValue" } });
        // ScrollStepAction
        locals(0x131ce, new Object[][] { { -0x14, ctl, "controlArg" }, { -0xe, i2, "partArg" }, { -0x18, i4, "delta" }, { -0x20, i4, "newValue" } });
        // DoKeyDown: front window, its refCon (task/edit index), result, mapped key
        locals(0x1332a, new Object[][] { { -0x10, win, "front" }, { -0x14, i4, "refCon" }, { -0x18, err, "err" }, { -0x1a, ByteDataType.dataType, "ch" } });
        // AdjustMenus: front window
        locals(0x200a4, new Object[][] { { -0x10, win, "front" } });
        // DoUpdate: refCon (later the find-string length), SI icon rect, picture bitmap
        locals(0x30000, new Object[][] { { -0x10, i4, "refCon_or_len" }, { -0x18, rect, "iconRect" }, { -0x1c, ptr(mac("BitMap")), "pictBits" } });
        // DoMenuCommand: menu choice copy, menu id / item, result (A6-0xa2.. are block temps below the frame)
        locals(0x40000, new Object[][] { { -0x10, i4, "menuChoiceArg" }, { -0x12, i2, "menuId" }, { -0x14, i2, "menuItem" }, { -0x18, err, "err" } });
        // RelayoutWindow: window/size copies, task and edit index, port rect, scroll restore deltas
        locals(0x4049a, new Object[][] { { -0x14, win, "windowArg" }, { -0x10, i4, "sizeArg" }, { -0x16, i2, "taskIndex" }, { -0x18, i2, "editIndex" },
            { -0x20, rect, "portRect" }, { -0x28, i4, "dh" }, { -0x2c, i4, "dv" } });
        // PlaceVScrollBar
        locals(0x407a2, new Object[][] { { -0x14, win, "windowArg" }, { -0x10, ctl, "controlArg" }, { -0x1c, rect, "portRect" } });
        // PlaceHScrollBar
        locals(0x407fc, new Object[][] { { -0x14, win, "windowArg" }, { -0x10, ctl, "controlArg" }, { -0x1c, rect, "portRect" } });
        // ToggleZoom: task/edit search index, new size then scroll restore deltas, port rect
        locals(0x40858, new Object[][] { { -0xe, i2, "taskIndex" }, { -0x10, i2, "editIndex" }, { -0x14, i4, "width_or_dh" }, { -0x18, i4, "height_or_dv" }, { -0x24, rect, "portRect" } });
        // NewWindowTE: window copy, TENew dest and view rects
        locals(0x40edc, new Object[][] { { -0x10, win, "windowArg" }, { -0x18, rect, "destRect" }, { -0x20, rect, "viewRect" } });
        // ResizeTE: window/TE copies, port rect
        locals(0x40f18, new Object[][] { { -0x14, win, "windowArg" }, { -0x10, te, "teArg" }, { -0x1c, rect, "rect" } });
        // ShowErrorAlert: message copy, Pascal copy of it, saved port
        locals(0x41654, new Object[][] { { -0x10, chp, "messageArg" }, { -0x110, str, "msgP" }, { -0x114, port, "savedPort" } });
        // ActivateWindow: TE and scroll bars to activate, Windows-menu item string
        locals(0x416c2, new Object[][] { { -0x10, te, "te" }, { -0x14, ctl, "hScroll" }, { -0x18, ctl, "vScroll" }, { -0x1a, i2, "strId" }, { -0x1e, sh, "itemStr" } });
        // CStrLen
        locals(0x41aaa, new Object[][] { { -0x10, chp, "cursor" }, { -0x14, i4, "len" } });
        // CloseWorkspace: task index copy, window title, result
        locals(0x60134, new Object[][] { { -0x10, i4, "taskIndex" }, { -0x110, str, "title" }, { -0x114, err, "err" } });
        // FontLineHeight
        locals(0x70000, new Object[][] { { -0x14, mac("FontInfo"), "fontInfo" } });
        // PrintStartPage: page number string, PrintErr copy
        locals(0x701b6, new Object[][] { { -0x10c, str, "pageNumStr" }, { -0x10e, oserr, "prErr" } });
        // PrintEndPage: date/time string, PrintErr copy
        locals(0x702fa, new Object[][] { { -0x10c, str, "dateStr" }, { -0x10e, oserr, "prErr" } });
        // PrintBuffer: buffer/offset copies, remaining count, cursor, PrintChar result
        locals(0x70494, new Object[][] { { -0x18, chp, "bufArg" }, { -0x14, i4, "offsetArg" }, { -0x10, i4, "remaining" }, { -0x1c, bp, "cursor" }, { -0x1e, i2, "err" } });
        // PrintPicture: picture handle copy, lines used, destination rect, locked value pointer
        locals(0x704ec, new Object[][] { { -0x10, h, "pictArg" }, { -0x18, i4, "lines" }, { -0x20, rect, "dstRect" }, { -0x24, p, "pictPtr" } });
        // CmdPrintText: selection range, text handle, PrintBegin result
        locals(0x705fe, new Object[][] { { -0x10, i4, "selStart" }, { -0x14, i4, "selLen" }, { -0x18, h, "hText" }, { -0x1a, i2, "err" } });
        // CmdPrintObjects: dialog, item/cell scratch, list setup rects, looked-up value, saved output redirection
        locals(0x70756, new Object[][] { { -0x10, dlg, "dlg" }, { -0x12, i2, "itemHit_or_cellOffset" }, { -0x14, i2, "itemType_or_cellLen" },
            { -0x1a, sh, "emptyMsg" }, { -0x1e, h, "savedCapture" }, { -0x126, rect, "itemRect" }, { -0x12e, rect, "bounds_or_textRect" },
            { -0x132, vh, "value" }, { -0x136, i4, "item_or_err" }, { -0x13e, u4, "dim" }, { -0x15a, ctl, "okButton" },
            { -0x15e, cell, "cellSize_or_cell" }, { -0x16a, i4, "savedOutputMode" }, { -0x16e, i4, "objCount" } });
        // ListDialogFilter: argument copies, GetDialogItem outputs, local mouse point
        locals(0x70ce4, new Object[][] { { -0x18, dlg, "dlgArg" }, { -0x14, evp, "eventArg" }, { -0x10, shp, "itemHitArg" }, { -0x1a, i2, "itemType" },
            { -0x1e, h, "item" }, { -0x26, rect, "itemRect" }, { -0x2a, pt, "where" } });
        // InitApplication: menu string, loop index / error, Finder file count and cursor, SFReply built for LoadWorkspaceFile
        locals(0xa0000, new Object[][] { { -0x10, sh, "menuStr" }, { -0x14, i4, "i_or_err" }, { -0x18, i4, "filesLeft" }, { -0x1c, i4, "opened" },
            { -0x20, p, "fileEntry" }, { -0x6a, sfr, "reply" } });
        // FormatDateTime: seconds/destination copies, time string (80-byte buffer), append pointer
        locals(0xb0000, new Object[][] { { -0x14, u4, "secsArg" }, { -0x10, bp, "dstArg" }, { -0x64, new ArrayDataType(mac("Byte"), 80, 1), "timeStr" }, { -0x68, bp, "tail" } });
        // CmdPageFormat: dialog, items, check boxes, listing header text, working copy of gPrintFlags
        locals(0xb00fe, new Object[][] { { -0x10, dlg, "dlg" }, { -0x12, i2, "itemHit" }, { -0x14, i2, "itemType" }, { -0x11e, str, "header" },
            { -0x126, rect, "itemRect" }, { -0x13e, ctl, "pageNumBox" }, { -0x142, ctl, "dateBox" }, { -0x146, ctl, "newPageBox" },
            { -0x14a, ctl, "shapeBox" }, { -0x14e, ctl, "valuesBox" }, { -0x152, h, "headerItem" }, { -0x15a, ctl, "wsNameBox" }, { -0x178, u2, "newFlags" } });
        // CmdQuit: previous front window (A6-0x38 is below the frame)
        locals(0xb0444, new Object[][] { { -0x10, win, "prevFront" } });
        // EditPaste: front window, refCon, scrap byte count, task char queue, scrap cursor
        locals(0xd02a8, new Object[][] { { -0x10, win, "front" }, { -0x14, i4, "refCon" }, { -0x16, i2, "remaining" }, { -0x1a, h, "charQueue" }, { -0x22, chp, "src" } });
        // UpdateSIWindow: window copy, NewValue result, saved task, SI text value and data, saved port, text rect
        locals(0xe00d0, new Object[][] { { -0x10, win, "windowArg" }, { -0x14, err, "err" }, { -0x18, i4, "savedTask" }, { -0x1c, vh, "siText" },
            { -0x20, p, "text" }, { -0x24, port, "savedPort" }, { -0x2c, rect, "textRect" } });
        // EditObjectDlgFilter: argument copies, GetDialogItem outputs, mouse point / zero cell, 54-byte item text buffer
        locals(0xe08c2, new Object[][] { { -0x18, dlg, "dlgArg" }, { -0x14, evp, "eventArg" }, { -0x10, shp, "itemHitArg" }, { -0x1a, i2, "itemType_or_hilite" },
            { -0x1e, ctl, "item" }, { -0x26, rect, "itemRect" }, { -0x2a, pt, "where_or_cell" }, { -0x60, new ArrayDataType(mac("Byte"), 54, 1), "itemText" } });
        // CopyObjectsDlgFilter
        locals(0xe1564, new Object[][] { { -0x18, dlg, "dlgArg" }, { -0x14, evp, "eventArg" }, { -0x10, shp, "itemHitArg" }, { -0x1a, i2, "itemType_or_dblClick" },
            { -0x1e, h, "item" }, { -0x26, rect, "itemRect" }, { -0x2a, pt, "where" } });
        // FillObjectList: list/kind copies, row cell, symbol count and index, prefix flag, table, entry cursor, value record
        locals(0xe1686, new Object[][] { { -0x14, mac("ListHandle"), "listArg" }, { -0x10, i4, "filterKind" }, { -0x18, cell, "cell" }, { -0x1c, i4, "symCount" },
            { -0x20, i4, "i" }, { -0x24, i4, "showPrefix" }, { -0x28, apl("SymbolTableHandle"), "symtab" }, { -0x2c, ptr(apl("SymEntry")), "entry" },
            { -0x30, ptr(apl("APLValue")), "val" } });
        // ObjectListCommand: command copy, dialog, front window, item/cell scratch, prompt/title strings, list rects, value, saved results
        locals(0xe1994, new Object[][] { { -0x10, i4, "command" }, { -0x14, dlg, "dlg" }, { -0x18, win, "front" }, { -0x1a, i2, "itemHit_or_cellOffset" },
            { -0x1c, i2, "itemType_or_cellLen" }, { -0x22, sh, "emptyMsg" }, { -0x122, str, "prompt" }, { -0x222, str, "title" },
            { -0x22a, rect, "itemRect" }, { -0x232, rect, "dataBounds" }, { -0x236, vh, "value" }, { -0x23a, i4, "item_or_err" },
            { -0x246, ctl, "okButton" }, { -0x24a, cell, "cellSize_or_cell" }, { -0x25a, i4, "objCount" } });
        // ObjectListDlgFilter
        locals(0xe1d22, new Object[][] { { -0x18, dlg, "dlgArg" }, { -0x14, evp, "eventArg" }, { -0x10, shp, "itemHitArg" }, { -0x1a, i2, "itemType_or_dblClick" },
            { -0x1e, h, "item" }, { -0x26, rect, "itemRect" }, { -0x2a, pt, "where" } });
        // OpenReferenceWindow: TE rects, file param block, error, size/scratch long, path resource, SFGetFile reply, dialog
        locals(0x180000, new Object[][] { { -0x18, rect, "viewRect" }, { -0x20, rect, "destRect" }, { -0x70, mac("ParamBlockRec"), "pb" }, { -0x72, oserr, "err" },
            { -0x76, i4, "len_or_tmp" }, { -0x7a, sh, "refPath" }, { -0xc4, sfr, "reply" }, { -0xc8, pt, "where" }, { -0xcc, dlg, "waitDlg" } });
        // ReferenceFindKey: key copy, find-field rect, handle size then target, line count then delta, line index
        locals(0x1803c2, new Object[][] { { -0x10, i4, "keyArg" }, { -0x18, rect, "findRect" }, { -0x1c, i4, "size_or_target" }, { -0x20, i4, "nLines_or_delta" }, { -0x24, i4, "line" } });
        // MemEqual: argument copies used as cursors and countdown
        locals(0x1805ac, new Object[][] { { -0x18, chp, "a" }, { -0x14, chp, "b" }, { -0x10, i4, "remaining" } });
    }
}
