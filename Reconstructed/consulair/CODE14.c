/* CODE 14 (the SI window, Edit Object, Copy Objects, the lock/erase/hide object lists
 * and opening an editor window) in the form Consulair Mac C 5.02 compiles into MacAPL's
 * exact bytes: all 7756 bytes of the segment (fourteen functions, three filter glues and
 * four literals), the compiler's bytes identical and the 1053 bytes in 440 fields the
 * linker fills in consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE14.c 14
 *
 * Same behaviour as src/CODE14_objdialogs.c, bugs included. What the exact form showed:
 *  - all three ModalDialog filter glues ($08AA, $154C, $1D0A) are inline '#asm' blocks
 *    after the dialog function's final 'return 0;', each followed by a bare 'return;'
 *    (the bra.w to the epilogue after the glue's rts), as in CODE 7;
 *  - CmdEditObject, CmdCopyObjects, ObjectListCommand, OpenEditWindow, FillObjectList and
 *    the three filters return long; the early exits are bare 'return;', the success
 *    exits 'return 0;'; CmdEditObject returns CallSystemName's error (src/: void);
 *    ShowSIWindow, UpdateSIWindow, HideSIWindow and the three Cmd*Objects are void;
 *  - CmdEditObject's error loop is a label and gotos (no for/continue); its ModalDialog
 *    cases are in the source order 1/5, 2, 7, 40, 8; the type switch is case 8 before
 *    case 1 and a default without break; LSetSelect is given the constant 0L as cell;
 *    selFlags |= 0x80; the && tests in OpenEditWindow and FillObjectList are nested ifs
 *    (an && in an if is materialised in D0.b here); the || chains are separate ifs;
 *  - CmdCopyObjects' item switch has case 1/5 'break' (src/: no case, then a test),
 *    and case 3 ends in dead code 'itemHit = 0; break;' after its two gotos;
 *  - a break on a last case gives a second jmp: ObjectListCommand's case 5 (falling
 *    through from 4) and CmdEditObject's default have none;
 *  - the value header flags are bit fields in one 32-bit unit at +4 (locked bit 5,
 *    hidden 4, system 3 of +4; noValue bit 1, permanent bit 0 of +5); btst/bset;
 *  - UpdateSIWindow's Delay takes one argument (no finalTicks local); err and savedTask
 *    are longs; HideSIWindow reuses 'front' for the SI window;
 *  - the filters: the keyDown case first; their "other key" code follows the inner
 *    switch (no default label); the hilite flags are (char)0 : (char)255;
 *  - OpenEditWindow: the hScroll rectangle is set top, left, right, bottom; item.b is
 *    cleared before item.a; the obj/handle compare loads obj first;
 *  - the for loops step entry++ before i++; FillObjectList has an unused 256-byte local;
 *  - frame holes kept as unused locals: a short after itemType in the three dialogs,
 *    8/12 bytes after cell and 12/90 bytes below objCount, a long after dataBounds in
 *    CmdCopyObjects, two longs before okButton in ObjectListCommand;
 *  - the literals are "" (pooled, the empty Pascal strings), "\251", "  ", " ".
 * The declarations below are only what CODE 14 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle StringHandle;
typedef Handle ControlHandle;
typedef Handle MenuHandle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct Point { short v, h; } Point;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct WindowRecord {
    short device;                       /* +$00 */
    BitMap portBits;                    /* +$02 */
    Rect portRect;                      /* +$10 */
    char pad0[0x6C - 0x18];
    short windowKind;                   /* +$6C */
    char pad1[0x76 - 0x6E];
    Handle contRgn;                     /* +$76 */
    char pad2[0x9C - 0x7A];
} WindowRecord, *WindowPeek, *WindowPtr, *DialogPtr, *GrafPtr;
typedef struct EventRecord {
    short what;                         /* +$0 */
    long message;                       /* +$2 */
    long when;                          /* +$6 */
    Point where;                        /* +$A */
    short modifiers;                    /* +$E */
} EventRecord;
typedef struct TERec {
    char pad0[0x3C];
    short teLength;                     /* +$3C */
    Handle hText;                       /* +$3E */
    char pad1[0x48 - 0x42];
    short crOnly;                       /* +$48 */
} TERec, *TEPtr, **TEHandle;
typedef struct ListRec {
    char pad0[0x24];
    char selFlags;                      /* +$24 */
    char pad1[0x50 - 0x25];
    Handle cells;                       /* +$50 */
} ListRec, *ListPtr, **ListHandle;
typedef struct SFReply {
    char good;                          /* +$0 */
    char copy;
    long fType;
    short vRefNum;
    short version;
    char fName[64];                     /* +$A */
} SFReply;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    unsigned flag6 : 1;
    unsigned locked : 1;                /* bit 5 */
    unsigned hidden : 1;                /* bit 4 */
    unsigned system : 1;                /* bit 3 */
    unsigned flag2 : 1;
    unsigned flag1 : 1;
    unsigned flag0 : 1;
    unsigned flag27 : 1;                /* +$5, bit 7 */
    unsigned flag26 : 1;
    unsigned flag25 : 1;
    unsigned flag24 : 1;
    unsigned flag23 : 1;
    unsigned flag22 : 1;
    unsigned noValue : 1;               /* +$5, bit 1 */
    unsigned permanent : 1;             /* +$5, bit 0 */
    char **name;                        /* +$8 */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E */
    unsigned long shape[1];             /* +$10 */
} APLValue, **APLValueHandle;
struct SymEntry {
    APLValueHandle value;
    long extra;
};
struct WSHeader {
    char pad0[0x14];
    APLValueHandle symbols;             /* +$14 */
};
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct TaskRecord {
    struct WSHeader **wsRoot;           /* +$0 */
    WindowPtr window;                   /* +$4 */
    char pad0[0xAC - 0x8];
    long outputMode;                    /* +$AC */
    char pad1[0xD0 - 0xB0];
    Handle captureHandle;               /* +$D0 */
    char pad2[0x12A - 0xD4];
    long editWindowIndex;               /* +$12A */
    WindowPtr siWindow;                 /* +$12E */
    ControlHandle siSpeedControl;       /* +$132 */
    char pad3[0x19A - 0x136];
};
struct EditRecord {
    APLValueHandle value;               /* +$0 */
    char pad0[0x14 - 0x4];
    WindowPtr window;                   /* +$14 */
    WindowRecord windowRecord;          /* +$18 */
    TEHandle te;                        /* +$B4 */
    char pad2[0xC4 - 0xB8];
    long ownerTask;                     /* +$C4 */
    ControlHandle hScroll;              /* +$C8 */
    ControlHandle vScroll;              /* +$CC */
    unsigned modified : 1;              /* +$D0, bit 7 */
    unsigned zoomed : 1;                /* bit 6 */
};
extern ListHandle gDlgList;
extern MenuHandle gMenus[4];
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern short gCurEdit;
extern struct EditRecord gEdits[4];
extern ListHandle LNew();
extern short LGetSelect();
extern short LNextCell();
extern short LClick();
extern long ListHasSelection();
extern void SetWatchCursor();
extern long NewValue();
extern long QuadSI_Get();
extern long DisposeValue();
extern long LookupName();
extern long IsValidAPLName();
extern long DefineName();
extern long ReportAPLError();
extern long CallSystemName();
extern long PeekExec();
extern long PushExec();
extern long PushValue();
extern long DisplayValue();
extern long PopValue();
extern long ValueCount();
extern long RemoveName();
extern short EditObjectFilterGlue();
extern short CopyObjectsFilterGlue();
extern short ObjectListFilterGlue();
long ObjectListCommand();
long OpenEditWindow();
long EditObjectDlgFilter();
long CopyObjectsDlgFilter();
long FillObjectList();
long ObjectListDlgFilter();
#define CurTask (gTasks[gCurTask])
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

void ShowSIWindow()
{
    WindowPtr w;
    StringHandle str;

    w = CurTask.siWindow;
    if (w) {
        SelectWindow(w);
        return;
    }
    w = (WindowPtr)GetNewWindow(326, 0L, -1L);
    CurTask.siWindow = w;
    ((WindowPeek)w)->windowKind = 130;
    SetWRefCon(w, gCurTask);
    CurTask.siSpeedControl = (ControlHandle)GetNewControl(321, w);
    SetPort(w);
    TextFont(242);
    str = (StringHandle)GetString(329);
    HLock(str);
    SetItem(gMenus[3], 1, *str);
    HUnlock(str);
    ReleaseResource(str);
}

void UpdateSIWindow(siWindow)
WindowPtr siWindow;
{
    long err;
    long savedTask;
    APLValueHandle siText;
    Ptr text;
    GrafPtr savedPort;
    Rect textRect;

    GetPort(&savedPort);
    SetPort(siWindow);
    savedTask = gCurTask;
    gCurTask = GetWRefCon(siWindow);
    err = NewValue(&siText, 0L, 1L, 1L, 0L);
    (*siText)->shape[0] = 0;
    QuadSI_Get(siText);
    HLock(siText);
    text = VData(*siText);
    textRect = siWindow->portRect;
    textRect.top += 16;
    TextBox(text, (*siText)->shape[0], &textRect, 0);
    DisposeValue(siText);
    Delay(GetCtlValue(CurTask.siSpeedControl));
    SetPort(savedPort);
    gCurTask = savedTask;
}

void HideSIWindow()
{
    WindowPtr front;
    long task;
    StringHandle str;

    front = (WindowPtr)FrontWindow();
    switch (((WindowPeek)front)->windowKind) {
    case 128:
    case 130:
        break;
    default:
        SysBeep(1);
        return;
    }
    task = GetWRefCon(front);
    front = gTasks[task].siWindow;
    if (!front)
        return;
    DisposeWindow(front);
    gTasks[task].siWindow = 0;
    str = (StringHandle)GetString(328);
    HLock(str);
    SetItem(gMenus[3], 1, *str);
    HUnlock(str);
    ReleaseResource(str);
}

void CmdLockObjects()
{
    ObjectListCommand(4);
}

void CmdExpungeObjects()
{
    ObjectListCommand(3);
}

void CmdHideObjects()
{
    ObjectListCommand(5);
}

long CmdEditObject()
{
    DialogPtr dlg;
    WindowPtr front;
    short itemHit;
    short itemType;
    short unused1;
    StringHandle str;
    char objName[256];
    Rect itemRect;
    Rect dataBounds;
    APLValueHandle obj;
    long err;
    long showFunctions;
    ControlHandle radioFunctions;
    ControlHandle radioVariables;
    ControlHandle okButton;
    Point cell;
    char unused2[8];
    long objCount;
    char unused3[12];

    front = (WindowPtr)FrontWindow();
    if (((WindowPeek)front)->windowKind != 128) {
        SysBeep(1);
        return;
    }
    if (CurTask.editWindowIndex >= 0) {
        SysBeep(1);
        return;
    }
    gCurTask = GetWRefCon(front);
    SetWatchCursor();
    GetWTitle(CurTask.window, objName);
    ParamText(objName, "", "", "");
    InitCursor();
    dlg = (DialogPtr)GetNewDialog(331, 0L, -1L);
    GetDItem(dlg, 7, &itemType, &radioFunctions, &itemRect);
    GetDItem(dlg, 8, &itemType, &radioVariables, &itemRect);
    GetDItem(dlg, 1, &itemType, &okButton, &itemRect);
    SetCtlValue(radioFunctions, 1);
    showFunctions = -1;
    HiliteControl(okButton, 255);
    SetPort(dlg);
    GetDItem(dlg, 5, &itemType, &err, &itemRect);
    itemRect.right -= 15;
    SetRect(&dataBounds, 0, 0, 1, 0);
    cell.h = 200;
    cell.v = 16;
    gDlgList = LNew(&itemRect, &dataBounds, cell, 0L, dlg, -1, 0, 0, -1);
    (*gDlgList)->selFlags |= 0x80;
    GetDItem(dlg, 5, &itemType, &err, &itemRect);
    InsetRect(&itemRect, -1, -1);
    FrameRect(&itemRect);
    GetDItem(dlg, 1, &itemType, &err, &itemRect);
    InsetRect(&itemRect, -4, -4);
    PenSize(3, 3);
    FrameRoundRect(&itemRect, 16, 16);
    PenNormal();
    GetDItem(dlg, 5, &itemType, &err, &itemRect);
refill:
    SetWatchCursor();
    LDelRow(0, 0, gDlgList);
    LDoDraw(0, gDlgList);
    objCount = FillObjectList(gDlgList, showFunctions ? (char)1 : (char)2);
    LDoDraw(-1, gDlgList);
    InvalRect(&itemRect);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(dlg->contRgn, gDlgList);
    LSetSelect(-1, 0L, gDlgList);
    if (!objCount) {
        str = (StringHandle)GetString(340);
        HLock(str);
        MoveTo(itemRect.left + 4, itemRect.top + 16);
        DrawString(*str);
        HUnlock(str);
        HPurge(str);
    }
    InitCursor();
again:
    if (err) {
        if (err < 0 || err > 36)
            err = 1;
        GetIndString(objName, 339L, err);
        ParamText(objName, "", "", "");
        Alert(344, 0L);
    }
    do {
        ModalDialog(EditObjectFilterGlue, &itemHit);
        switch (itemHit) {
        case 1:
        case 5:
            break;
        case 2:
            LDispose(gDlgList);
            DisposeDialog(dlg);
            return;
        case 7:
            if (!showFunctions) {
                showFunctions = -1;
                SetCtlValue(radioFunctions, 1);
                SetCtlValue(radioVariables, 0);
                goto refill;
            }
            itemHit = 0;
            break;
        case 40:
            if (showFunctions) {
                showFunctions = 0;
                SetCtlValue(radioFunctions, 0);
                SetCtlValue(radioVariables, 1);
                goto refill;
            }
            showFunctions = -1;
            SetCtlValue(radioFunctions, 1);
            SetCtlValue(radioVariables, 0);
            goto refill;
        case 8:
            if (showFunctions) {
                showFunctions = 0;
                SetCtlValue(radioFunctions, 0);
                SetCtlValue(radioVariables, 1);
                goto refill;
            }
            itemHit = 0;
            break;
        }
    } while (itemHit == 0);
    cell.v = 0;
    cell.h = 0;
    if (LGetSelect(-1, &cell, gDlgList)) {
        itemType = 255;
        LGetCell(objName + 1, &itemType, cell, gDlgList);
        objName[0] = itemType;
    } else {
        GetDItem(dlg, 3, &itemType, &str, &itemRect);
        GetIText(str, objName);
    }
    itemType = GetCtlValue(radioFunctions);
    err = LookupName(0L, objName + 1, objName[0], &obj, 0L, 0L);
    if (err == 10) {
        if (!IsValidAPLName(objName + 1, objName[0])) {
            err = 23;
            goto again;
        }
        PtoCStr(objName);
        err = NewValue(&obj, objName, itemType ? (char)8 : (char)1, 1L, 0L);
        err = DefineName(0L, obj, 0L, 0L);
    }
    if (err) {
        LDispose(gDlgList);
        DisposeDialog(dlg);
        ReportAPLError(err, 0L, 0L);
        return;
    }
    switch ((*obj)->type) {
    case 8:
        if ((*obj)->locked) {
            err = 25;
            goto again;
        }
        break;
    case 1:
        if ((*obj)->rank != 1) {
            err = 8;
            goto again;
        }
        break;
    default:
        err = 12;
        goto again;
    }
    if ((*obj)->sysId) {
        err = CallSystemName(obj, 0L);
        if (err)
            return err;
    }
    HiliteMenu(0);
    err = OpenEditWindow(obj);
    if (err)
        goto again;
    LDispose(gDlgList);
    DisposeDialog(dlg);
    return 0;
#asm
EditObjectFilterGlue
	MOVE.L	(A7)+,A4
	MOVE.L	(A7)+,D2
	MOVE.L	(A7)+,D1
	MOVE.L	(A7)+,D0
	MOVE.L	A4,-(A7)
	JSR	EditObjectDlgFilter
	MOVE.W	D0,4(A7)
	RTS
#endasm
    return;
}

long EditObjectDlgFilter(dlg, event, itemHit)
DialogPtr dlg;
EventRecord *event;
short *itemHit;
{
    short itemType;
    Handle item;
    Rect itemRect;
    Point where;
    char itemText[54];

    switch (event->what) {
    case 3:
        switch (event->message & 0xFF) {
        case 3:
        case 13:
            if (!ListHasSelection(gDlgList)) {
                GetDItem(dlg, 3, &itemRect.top, &item, &itemRect);
                GetIText(item, itemText);
                itemType = itemText[0] ? (char)0 : (char)255;
                GetDItem(dlg, 1, &itemRect.top, &item, &itemRect);
                HiliteControl(item, itemType);
                if (!itemType) {
                    *itemHit = 1;
                    return -1;
                }
                SysBeep(1);
                *itemHit = 0;
            } else
                *itemHit = 1;
            return -1;
        case 9:
            *itemHit = 40;
            return -1;
        }
        where.v = 0;
        where.h = 0;
        if (LGetSelect(-1, &where, gDlgList))
            LSetSelect(0, where, gDlgList);
        break;
    case 1:
        where = event->where;
        GlobalToLocal(&where);
        GetDItem(dlg, 5, &itemType, &item, &itemRect);
        if (PtInRect(&where, &itemRect)) {
            itemType = LClick(where, event->modifiers, gDlgList);
            if (LGetSelect(-1, &item, gDlgList)) {
                GetDItem(dlg, 3, &itemRect.top, &item, &itemRect);
                SetIText(item, "");
            }
            if (itemType)
                return -1;
        }
        break;
    }
    if (ListHasSelection(gDlgList))
        itemType = 0;
    else {
        GetDItem(dlg, 3, &itemRect.top, &item, &itemRect);
        GetIText(item, itemText);
        itemType = itemText[0] ? (char)0 : (char)255;
    }
    GetDItem(dlg, 1, &itemRect.top, &item, &itemRect);
    HiliteControl(item, itemType);
    return 0;
}

long OpenEditWindow(obj)
APLValueHandle obj;
{
    WindowPtr w;
    Rect viewRect;
    Rect destRect;
    ExecItem item;
    APLValue *v;
    long savedOutputMode;
    long depth;
    char title[256];
    Handle h;

    v = *obj;
    if (v->type == 1) {
        if (v->rank > 1)
            return 8;
    } else {
        if (v->type != 8)
            return 12;
        for (depth = 0; !PeekExec(&item, depth++); )
            if (item.handle)
                if (((long)obj & 0xFFFFFF) == ((long)item.handle & 0xFFFFFF))
                    return 26;
    }
    for (gCurEdit = 0; ; gCurEdit++) {
        if (gCurEdit == 4)
            return 20;
        if (!gEdits[gCurEdit].value)
            break;
    }
    gEdits[gCurEdit].value = obj;
    CurTask.editWindowIndex = gCurEdit;
    gEdits[gCurEdit].ownerTask = gCurTask;
    w = (WindowPtr)GetNewWindow(324, &gEdits[gCurEdit].windowRecord, -1L);
    gEdits[gCurEdit].window = w;
    if ((*obj)->type == 8)
        ((WindowPeek)w)->windowKind = 132;
    else
        ((WindowPeek)w)->windowKind = 133;
    SetWRefCon(w, gCurEdit);
    if (gCurEdit) {
        viewRect = w->portRect;
        LocalToGlobal(&viewRect);
        viewRect.top += gCurEdit * 20;
        viewRect.left += gCurEdit << 3;
        MoveWindow(w, viewRect.left, viewRect.top, 0);
    }
    SetPort(w);
    TextFont(242);
    TextSize(12);
    viewRect = w->portRect;
    viewRect.right -= 15;
    viewRect.bottom -= 15;
    viewRect.left += (*obj)->type == 8 ? (char)32 : (char)0;
    destRect = viewRect;
    destRect.left += 4;
    gEdits[gCurEdit].te = (TEHandle)TENew(&destRect, &viewRect);
    (*gEdits[gCurEdit].te)->crOnly = -1;
    viewRect = w->portRect;
    viewRect.left = viewRect.right - 15;
    viewRect.right += 1;
    viewRect.bottom -= 14;
    viewRect.top -= 1;
    gEdits[gCurEdit].vScroll = (ControlHandle)NewControl(w, &viewRect, "", -1, 0, 0, 1800, 16, 0L);
    viewRect = w->portRect;
    viewRect.top = viewRect.bottom - 15;
    viewRect.left -= 1;
    viewRect.right -= 14;
    viewRect.bottom += 1;
    gEdits[gCurEdit].hScroll = (ControlHandle)NewControl(w, &viewRect, "", -1, 0, 0,
                                                         destRect.right - 7, 16, 0L);
    gEdits[gCurEdit].zoomed = 0;
    h = (*obj)->name;
    if (h) {
        title[0] = GetHandleSize(h);
        HLock(h);
        BlockMove(*h, title + 1, (long)title[0]);
        HUnlock(h);
        SetWTitle(w, title);
    }
    savedOutputMode = CurTask.outputMode;
    h = CurTask.captureHandle;
    CurTask.outputMode = 6;
    CurTask.captureHandle = (*gEdits[gCurEdit].te)->hText;
    PushValue(obj);
    DisplayValue();
    PopValue(&obj);
    (*gEdits[gCurEdit].te)->teLength = GetHandleSize(CurTask.captureHandle);
    TECalText(gEdits[gCurEdit].te);
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = h;
    if ((*obj)->type == 8)
        if ((*obj)->shape[0] < 3)
            TESetSelect(32000L, 32000L, gEdits[gCurEdit].te);
    item.handle = obj;
    item.code = (*obj)->type == 8 ? -22 : -23;
    item.b = 0;
    item.a = 0;
    PushExec(&item);
    return 0;
}

long CmdCopyObjects()
{
    DialogPtr dlg;
    WindowPtr front;
    short itemHit;
    short itemType;
    short unused1;
    StringHandle msg;
    char name[256];
    Rect box;
    Rect dataBounds;
    long unused2;
    Handle itemH;
    long skipExisting;
    ControlHandle checkBox;
    ControlHandle okButton;
    Point cell;
    long count;
    long i;
    long typeList;
    APLValueHandle symtab;
    struct SymEntry *entry;
    APLValue *v;
    SFReply reply;
    Point where;

    front = (WindowPtr)FrontWindow();
    if (((WindowPeek)front)->windowKind != 128) {
        SysBeep(1);
        return;
    }
    InitCursor();
    where.h = 60;
    where.v = 80;
    typeList = 'APLw';
    dlg = (DialogPtr)GetNewDialog(346, 0L, -1L);
    DrawDialog(dlg);
    SFGetFile(&where, 0L, 0L, 1, &typeList, 0L, &reply);
    DisposeDialog(dlg);
    if (!reply.good)
        return 0;
    SetWatchCursor();
    GetWTitle(CurTask.window, name);
    ParamText(reply.fName, name, "", "");
    InitCursor();
    dlg = (DialogPtr)GetNewDialog(345, 0L, -1L);
    GetDItem(dlg, 3, &itemType, &checkBox, &box);
    GetDItem(dlg, 1, &itemType, &okButton, &box);
    skipExisting = GetCtlValue(checkBox) ? -1 : 0;
    SetPort(dlg);
    GetDItem(dlg, 4, &itemType, &itemH, &box);
    box.right -= 15;
    SetRect(&dataBounds, 0, 0, 1, 0);
    cell.h = 200;
    cell.v = 16;
    gDlgList = LNew(&box, &dataBounds, cell, 0L, dlg, -1, 0, 0, -1);
    (*gDlgList)->selFlags |= 0x54;
    GetDItem(dlg, 1, &itemType, &itemH, &box);
    InsetRect(&box, -4, -4);
    PenSize(3, 3);
    FrameRoundRect(&box, 16, 16);
    PenNormal();
    GetDItem(dlg, 4, &itemType, &itemH, &box);
    InsetRect(&box, -1, -1);
    FrameRect(&box);
    HiliteControl(okButton, 255);
    GetDItem(dlg, 4, &itemType, &itemH, &box);
    GetDItem(dlg, 4, &itemType, &itemH, &box);
reload:
    SetWatchCursor();
    LDelRow(0, 0, gDlgList);
    LDoDraw(0, gDlgList);
    symtab = (*CurTask.wsRoot)->symbols;
    count = ValueCount(symtab);
    HLock(symtab);
    entry = (struct SymEntry *)VData(*symtab);
    cell.v = 0;
    cell.h = 0;
    for (i = 0; i < count; entry++, i++) {
        v = *entry->value;
        if (v->hidden)
            continue;
        if (v->noValue)
            continue;
        if (v->type == 8)
            if (v->sysId)
                continue;
        if (skipExisting) {
            HLock(v->name);
            if (!LookupName(0L, *v->name, GetHandleSize(v->name), 0L, 0L, 0L)) {
                HUnlock(v->name);
                continue;
            }
            HUnlock(v->name);
        }
        HLock(entry->value);
        LAddRow(1, cell.v, gDlgList);
        HLock(v->name);
        if (v->type == 8)
            LAddToCell("\251", 1, cell, gDlgList);
        else
            LAddToCell("  ", 2, cell, gDlgList);
        LAddToCell(*v->name, GetHandleSize(v->name), cell, gDlgList);
        HUnlock(v->name);
        cell.v++;
        HUnlock(entry->value);
    }
    HUnlock(symtab);
    LDoDraw(-1, gDlgList);
    InvalRect(&box);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(dlg->contRgn, gDlgList);
    if (!cell.v) {
        msg = (StringHandle)GetString(340);
        HLock(msg);
        MoveTo(box.left + 4, box.top + 16);
        DrawString(*msg);
        HUnlock(msg);
        HPurge(msg);
    }
    InitCursor();
    do {
        ModalDialog(CopyObjectsFilterGlue, &itemHit);
        switch (itemHit) {
        case 1:
        case 5:
            break;
        case 2:
            LDispose(gDlgList);
            DisposeDialog(dlg);
            return;
        case 3:
            if (!GetCtlValue(checkBox)) {
                skipExisting = -1;
                SetCtlValue(checkBox, 1);
                goto reload;
            }
            skipExisting = 0;
            SetCtlValue(checkBox, 0);
            goto reload;
            itemHit = 0;
            break;
        case 40:
            if (skipExisting) {
                skipExisting = 0;
                SetCtlValue(checkBox, 0);
                goto reload;
            }
            skipExisting = -1;
            SetCtlValue(checkBox, 1);
            goto reload;
        }
    } while (itemHit == 0);
    cell.v = 0;
    cell.h = 0;
    name[0] = 0;
    if (LGetSelect(-1, &cell, gDlgList)) {
        itemType = 0;
        LGetCell(name + 1, &itemType, cell, gDlgList);
        name[0] = itemType;
    }
    itemType = GetCtlValue(checkBox);
    LDispose(gDlgList);
    DisposeDialog(dlg);
    return 0;
#asm
CopyObjectsFilterGlue
	MOVE.L	(A7)+,A4
	MOVE.L	(A7)+,D2
	MOVE.L	(A7)+,D1
	MOVE.L	(A7)+,D0
	MOVE.L	A4,-(A7)
	JSR	CopyObjectsDlgFilter
	MOVE.W	D0,4(A7)
	RTS
#endasm
    return;
}

long CopyObjectsDlgFilter(dlg, event, itemHit)
DialogPtr dlg;
EventRecord *event;
short *itemHit;
{
    short itemType;
    Handle item;
    Rect itemRect;
    Point where;

    switch (event->what) {
    case 3:
        switch (event->message & 0xFF) {
        case 3:
        case 13:
            if (!ListHasSelection(gDlgList)) {
                SysBeep(1);
                *itemHit = 0;
            } else
                *itemHit = 1;
            return -1;
        case 9:
            *itemHit = 40;
            return -1;
        }
        SysBeep(1);
        break;
    case 1:
        where = event->where;
        GlobalToLocal(&where);
        GetDItem(dlg, 4, &itemType, &item, &itemRect);
        if (PtInRect(&where, &itemRect)) {
            itemType = LClick(where, event->modifiers, gDlgList);
            GetDItem(dlg, 1, &itemType, &item, &itemRect);
            HiliteControl(item, ListHasSelection(gDlgList) ? (char)0 : (char)255);
        }
        break;
    }
    return 0;
}

long FillObjectList(list, kind)
ListHandle list;
long kind;
{
    Point cell;
    long count;
    long i;
    long showPrefix;
    APLValueHandle symtab;
    struct SymEntry *entry;
    APLValue *v;
    char unused[256];

    LDelRow(0, 0, list);
    symtab = (*CurTask.wsRoot)->symbols;
    count = ValueCount(symtab);
    HLock(symtab);
    entry = (struct SymEntry *)VData(*symtab);
    cell.v = 0;
    cell.h = 0;
    for (i = 0; i < count; entry++, i++) {
        v = *entry->value;
        if (v->noValue)
            continue;
        switch (kind) {
        case 0:
            if (!v->sysId)
                if (v->hidden)
                    continue;
            if (v->permanent)
                continue;
            showPrefix = -1;
            break;
        case 1:
            if (v->hidden)
                continue;
            if (v->type != 8)
                continue;
            if (v->sysId)
                continue;
            if (v->locked)
                continue;
            showPrefix = 0;
            break;
        case 2:
            if (v->hidden)
                continue;
            if (v->type != 1)
                continue;
            if (v->rank > 1)
                continue;
            if (v->locked)
                continue;
            showPrefix = 0;
            break;
        case 3:
            if (v->hidden)
                continue;
            if (v->system)
                continue;
            if (v->sysId)
                continue;
            showPrefix = -1;
            break;
        case 4:
            if (v->hidden)
                continue;
            if (v->locked)
                continue;
            if (v->sysId)
                continue;
            showPrefix = -1;
            break;
        case 5:
            if (v->hidden)
                continue;
            if (v->sysId)
                continue;
            showPrefix = -1;
            break;
        default:
            return 0;
        }
        HLock(entry->value);
        LAddRow(1, cell.v, list);
        if (showPrefix) {
            if (v->type == 8)
                LAddToCell("\251", 1, cell, list);
            else
                LAddToCell(" ", 1, cell, list);
        }
        HLock(v->name);
        LAddToCell(*v->name, GetHandleSize(v->name), cell, list);
        HUnlock(v->name);
        cell.v++;
        HUnlock(entry->value);
    }
    HUnlock(symtab);
    return cell.v;
}

long ObjectListCommand(command)
long command;
{
    DialogPtr dlg;
    WindowPtr front;
    short itemHit;
    short itemType;
    short unused1;
    StringHandle emptyMsg;
    char prompt[256];
    char title[256];
    Rect itemRect;
    Rect dataBounds;
    APLValueHandle value;
    long err;
    long unused2;
    long unused3;
    ControlHandle okButton;
    Point cell;
    char unused4[12];
    long objCount;
    char unused5[90];

    front = (WindowPtr)FrontWindow();
    if (((WindowPeek)front)->windowKind != 128) {
        SysBeep(1);
        return;
    }
    SetWatchCursor();
    GetIndString(prompt, 340L, command);
    GetWTitle(front, title);
    ParamText(prompt, title, "", "");
    dlg = (DialogPtr)GetNewDialog(347, 0L, -1L);
    GetDItem(dlg, 1, &itemType, &okButton, &itemRect);
    SetPort(dlg);
    GetDItem(dlg, 3, &itemType, &err, &itemRect);
    itemRect.right -= 15;
    SetRect(&dataBounds, 0, 0, 1, 0);
    cell.h = 200;
    cell.v = 16;
    gDlgList = LNew(&itemRect, &dataBounds, cell, 0L, dlg, -1, 0, 0, -1);
    (*gDlgList)->selFlags |= 0x54;
    GetDItem(dlg, 1, &itemType, &err, &itemRect);
    InsetRect(&itemRect, -4, -4);
    PenSize(3, 3);
    FrameRoundRect(&itemRect, 16, 16);
    PenNormal();
    GetDItem(dlg, 3, &itemType, &err, &itemRect);
    InsetRect(&itemRect, -1, -1);
    FrameRect(&itemRect);
    HiliteControl(okButton, 255);
    GetDItem(dlg, 3, &itemType, &err, &itemRect);
    SetWatchCursor();
    LDelRow(0, 0, gDlgList);
    LDoDraw(0, gDlgList);
    objCount = FillObjectList(gDlgList, command);
    LDoDraw(-1, gDlgList);
    InvalRect(&itemRect);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(dlg->contRgn, gDlgList);
    if (!objCount) {
        emptyMsg = (StringHandle)GetString(340);
        HLock(emptyMsg);
        MoveTo(itemRect.left + 4, itemRect.top + 16);
        DrawString(*emptyMsg);
        HUnlock(emptyMsg);
        HPurge(emptyMsg);
    }
    InitCursor();
    do {
        ModalDialog(ObjectListFilterGlue, &itemHit);
        switch (itemHit) {
        case 1:
            break;
        case 2:
            LDispose(gDlgList);
            DisposeDialog(dlg);
            return;
        }
    } while (itemHit == 0);
    cell.v = 0;
    cell.h = 0;
    do {
        if (!LGetSelect(-1, &cell, gDlgList))
            break;
        LFind(&itemHit, &itemType, cell, gDlgList);
        HLock((*gDlgList)->cells);
        err = LookupName(0L, *(*gDlgList)->cells + itemHit + 1, itemType - 1, &value, 0L, 0L);
        HUnlock((*gDlgList)->cells);
        switch (command) {
        case 3:
            err = RemoveName(0L, value, 0L);
            if (!err)
                err = DisposeValue(value);
            break;
        case 4:
            (*value)->locked = 1;
        case 5:
            (*value)->hidden = 1;
        }
    } while (LNextCell(-1, -1, &cell, gDlgList));
    LDispose(gDlgList);
    DisposeDialog(dlg);
    return 0;
#asm
ObjectListFilterGlue
	MOVE.L	(A7)+,A4
	MOVE.L	(A7)+,D2
	MOVE.L	(A7)+,D1
	MOVE.L	(A7)+,D0
	MOVE.L	A4,-(A7)
	JSR	ObjectListDlgFilter
	MOVE.W	D0,4(A7)
	RTS
#endasm
    return;
}

long ObjectListDlgFilter(dlg, event, itemHit)
DialogPtr dlg;
EventRecord *event;
short *itemHit;
{
    short itemType;
    Handle item;
    Rect itemRect;
    Point where;

    switch (event->what) {
    case 3:
        switch (event->message & 0xFF) {
        case 3:
        case 13:
            if (!ListHasSelection(gDlgList)) {
                SysBeep(1);
                *itemHit = 0;
            } else
                *itemHit = 1;
            return -1;
        case 9:
            *itemHit = 40;
            return -1;
        }
        SysBeep(1);
        break;
    case 1:
        where = event->where;
        GlobalToLocal(&where);
        GetDItem(dlg, 3, &itemType, &item, &itemRect);
        if (PtInRect(&where, &itemRect)) {
            itemType = LClick(where, event->modifiers, gDlgList);
            GetDItem(dlg, 1, &itemType, &item, &itemRect);
            HiliteControl(item, ListHasSelection(gDlgList) ? (char)0 : (char)255);
        }
        break;
    }
    return 0;
}
