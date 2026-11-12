/* CODE 5 (the session I/O queues, values and the value/exec stacks, the symbol tables:
 * InputAvailable ... NewValue, NewWorkspaceTask, DisposeValue, ValueCount, ElementPtr,
 * GetBit/SetBit, SetValueCount, AppendData, Push/Pop/PeekValue, Push/Pop/Peek/PokeExec,
 * SymTabSearch, LookupName, DefineName, RemoveName) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 8476 bytes of the segment (28 functions and the
 * five pooled literals "$Wsy" "$WSI" "$Wos" "$Wst" ""), 876 bytes in 391 fields filled by
 * the linker and consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE05.c 5
 *
 * ValueCount is ValueCount.c unchanged. Same behaviour as src/CODE05_values.c, bugs
 * included (SetValueCount/AppendData test ResErr at $A60, NewWorkspaceTask's unchecked
 * NewHandles, DisposeValue's '%' scan, the stale rowBytes, DefineName's copies of the
 * locked bit, PopExec reading elem after the shrink). What the exact form showed:
 *  - DisposeValue, ElementPtr, GetBit and SetBit are not hand-written entry code (as
 *    src/ says): they are plain C with register parameters. Consulair moves a register
 *    pointer parameter to A4/A3 and leaves a register long where it arrives (index in
 *    D2 for ElementPtr, D1 for GetBit/SetBit); with every parameter register there is no
 *    movem, only move.l A6,-4(A6). DisposeValue has one register Handle h (A3), one
 *    char *p (A2, stepped by 1, 4 or 8) and one long n (D6) for all its cases;
 *  - InputAvailable and GetInputChar are switch (CurTask.inputMode) { case 1: ... }
 *    then return 0; the jmp after the last case of every switch is the compiler's own,
 *    and a final 'break' adds a second one (none of these switches ends with break);
 *  - GetInputChar returns long (ext.w/ext.l), q is register, data[q->readPos++];
 *    PutChar's parameter is a char (the low byte of its slot); PutChars and SetBit
 *    return nothing; FlushSessionOutput tests 'if (len = buf->count)';
 *  - multiplication operands: the right one goes to D0 (gElemSize[type] * count,
 *    gElemSize[t] * index, elemSize * (count - oldCount), quotient * rowBytes);
 *    GetBit/SetBit's address is (index / width) * rowBytes + (long)bits + 14, and
 *    SetBit's width is loaded with (unsigned) (a (unsigned short) cast goes through D0);
 *  - NewValue clears the flag word at +4 with one clr.l (a long over the bit fields);
 *    rowBytes = size = size * 2; size *= count / gScalarExtent; one counter n for the
 *    name length and the shape loop; p becomes the BitMap pointer; an unused long at
 *    A6-$24; locals h, (unused), size, n, p, ws, fn, err, rowBytes;
 *  - NewWorkspaceTask, PushValue and PopValue have an unused long at the bottom of
 *    the frame; GetNewWindow's behind is -1L (move.l #-1, not pea);
 *  - DisposeValue's cases are in the order 5, 6/10, 8, 9, 7, 12; DisposHandle is the
 *    trap spelling (DisposeHandle compiles to a C call);
 *  - the stack counts are unsigned: 'if (count <= 0)' is the bhi; Peek*: n = t->count;
 *    n -= depth (a depth past the top is not caught either); ++count / --count go into
 *    the calls; Push/Pop/PokeExec: if (code > -10) if (siw = CurTask.siWindow) ...;
 *  - SymTabSearch keeps t = *table; 'if (len == storedLen && len <= 4) goto match;'
 *    (the && is materialised in D0.b), the later test is two nested ifs, the found
 *    handle goes through obj; key is a long/4-byte union, foldCase a char;
 *  - LookupName's function case is two ifs (err != 10, hit), not '||';
 *  - DefineName: n = (*tbl)->count++ (addq, load, subq); frame holes at A6-$34 and
 *    A6-$3C; the bit copies are one-bit field assignments (_SETBITS); RemoveName passes
 *    index++ to ElementPtr.
 * The declarations below are only what CODE 5 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct Point { short v, h; } Point;
typedef struct Picture { short picSize; Rect picFrame; } Picture;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct WindowRecord {
    short device;                       /* +$00 */
    BitMap portBits;                    /* +$02 */
    Rect portRect;                      /* +$10 */
    char pad0[0x6C - 0x18];
    short windowKind;                   /* +$6C */
    char pad1[0x9C - 0x6E];
} WindowRecord, *WindowPeek, *WindowPtr;
typedef struct TERec {
    char pad0[0x3C];
    short teLength;                     /* +$3C */
    Handle hText;                       /* +$3E */
    char pad1[0x48 - 0x42];
    short crOnly;                       /* +$48 */
    char pad2[0x5E - 0x4A];
    short nLines;                       /* +$5E */
    short lineStarts[1];                /* +$60 */
} TERec, *TEPtr, **TEHandle;
typedef Handle ControlHandle;
typedef struct SFReply {
    char good, copy;
    long fType;
    short vRefNum, version;
    char fName[64];
} SFReply;
typedef struct CharQueue {
    long reserved;
    long count;                         /* +$4 */
    long writePos;                      /* +$8 */
    long readPos;                       /* +$C */
    char data[1];                       /* +$10 */
} CharQueue;
struct ValueFlags {
    unsigned temporary : 1;             /* +$4, bit 7 */
    unsigned hasChildren : 1;           /* bit 6 */
    unsigned locked : 1;                /* bit 5 */
    unsigned hidden : 1;                /* bit 4 */
    unsigned system : 1;                /* bit 3 */
    unsigned fnResult : 1;              /* bit 2 */
    unsigned fnRightArg : 1;            /* bit 1 */
    unsigned fnLeftArg : 1;             /* bit 0 */
    unsigned flag27 : 1;                /* +$5, bit 7 */
    unsigned flag26 : 1;
    unsigned trace : 1;                 /* bit 5 */
    unsigned flag24 : 1;
    unsigned stop : 1;                  /* bit 3 */
    unsigned flag22 : 1;
    unsigned noValue : 1;               /* bit 1 */
    unsigned flag20 : 1;
};
typedef struct APLValue {
    long size;
    union { long all; struct ValueFlags b; } f;   /* +$4 */
    Handle name;                        /* +$8 */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E */
    unsigned long shape[1];             /* +$10 */
} APLValue, **APLValueHandle;
struct Workspace {
    char hdr[0x10];
    long count;                         /* +$10 */
    APLValueHandle symbols;             /* +$14 */
    APLValueHandle execStack;           /* +$18 */
    APLValueHandle valueStack;          /* +$1C */
};
struct FunctionValue {
    char hdr[0x14];
    APLValueHandle locals;              /* +$14 */
};
struct PictValue {
    char hdr[0x18];
    Handle pic;                         /* +$18 */
};
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct ValueStack {
    char hdr[0x10];
    unsigned long count;                /* +$10 */
    APLValueHandle items[1];            /* +$14 */
};
struct ExecStack {
    char hdr[0x10];
    unsigned long count;                /* +$10 */
    ExecItem items[1];                  /* +$14 */
};
struct SymEntry {
    APLValueHandle value;
    unsigned long key;
};
struct TaskRecord {
    APLValueHandle wsRoot;              /* +$0 */
    WindowPtr window;                   /* +$4 */
    WindowRecord windowRecord;          /* +$8 */
    TEHandle te;                        /* +$A4 */
    long inputMode;                     /* +$A8 */
    long outputMode;                    /* +$AC */
    Handle inputQueue;                  /* +$B0 */
    Handle outputBuffer;                /* +$B4 */
    APLValueHandle inputLine;           /* +$B8 */
    char pad0[0xD0 - 0xBC];
    Handle captureHandle;               /* +$D0 */
    SFReply fileInfo;                   /* +$D4 */
    char pad1[0x12A - 0x11E];
    long editWindowIndex;               /* +$12A */
    WindowPtr siWindow;                 /* +$12E */
    char pad2[0x136 - 0x132];
    ControlHandle hScroll;              /* +$136 */
    ControlHandle vScroll;              /* +$13A */
    char pad3[0x150 - 0x13E];
    long quadPW;                        /* +$150 */
    char pad4[0x17E - 0x154];
    short valueDepth;                   /* +$17E */
    short execDepth;                    /* +$180 */
    char pad5[0x18E - 0x182];
    short reserved18E;                  /* +$18E */
    char *lineEnd;                      /* +$190 */
    char *lineCur;                      /* +$194 */
    unsigned noResultDisplay : 1;       /* +$198, bit 7 */
    unsigned modified : 1;              /* bit 6 */
    unsigned zoomed : 1;                /* bit 5 */
    unsigned init : 1;                  /* bit 4 */
    unsigned flag3 : 1;                 /* bit 3 */
    unsigned linePending : 1;           /* bit 2 */
};
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern long gScalarExtent;
extern long gOpenWSCount;
extern WindowPtr gPictWindow;
extern APLValueHandle gPictBitmap;
extern char gElemSize[16];
extern void TEShowCaret();
extern void CharQueueAppend();
extern void PrintChar();
extern long CStrLen();
extern long ToUpperASCII();
extern void UpdateSIWindow();
void FlushSessionOutput();
long TECurrentColumn();
long PutChar();
long NewValue();
long DisposeValue();
long DisposeIfTemp();
long ValueCount();
long ElementPtr();
long SetValueCount();
long PopValue();
long SymTabSearch();
long LookupName();
#define CurTask (gTasks[gCurTask])
#define ResErr (*(short *)0xA60)
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long InputAvailable()
{
    switch (CurTask.inputMode) {
    case 1:
        FlushSessionOutput();
        return (*(CharQueue **)CurTask.inputQueue)->count;
    }
    return 0;
}

long GetInputChar()
{
    register CharQueue *q;

    switch (CurTask.inputMode) {
    case 1:
        q = *(CharQueue **)CurTask.inputQueue;
        if (q->count) {
            q->count--;
            return q->data[q->readPos++];
        }
        return 0;
    }
    return 0;
}

void FlushSessionOutput()
{
    Handle out;
    CharQueue *buf;
    long len;
    TEHandle te;

    out = CurTask.outputBuffer;
    buf = *(CharQueue **)out;
    if (len = buf->count) {
        HLock(out);
        te = CurTask.te;
        TESetSelect(0x7FFF, 0x7FFF, te);
        TEInsert(buf->data + buf->readPos, len, te);
        TESetSelect(0x7FFF, 0x7FFF, te);
        buf->readPos = 0;
        buf->writePos = 0;
        buf->count = 0;
        HUnlock(out);
        TEShowCaret(CurTask.te);
    }
}

long TECurrentColumn(te)
TEHandle te;
{
    TEPtr t;

    t = *te;
    if ((*t->hText)[t->teLength - 1] == 13)
        return 0;
    return t->teLength - t->lineStarts[t->nLines - 1];
}

long PutChar(ch)
char ch;
{
    Handle out;

    switch (CurTask.outputMode) {
    case 1:
        out = CurTask.outputBuffer;
        if (ch == 8) {
            FlushSessionOutput();
            TEKey(ch, CurTask.te);
        } else {
            CharQueueAppend(out, ch);
            if (ch == 13)
                FlushSessionOutput();
            else if (TECurrentColumn(CurTask.te) + (*(CharQueue **)out)->count >= CurTask.quadPW)
                return PutChar(13);
        }
        break;
    case 6:
        if (PtrAndHand(&ch, CurTask.captureHandle, 1))
            return 3;
        break;
    case 7:
        PrintChar(ch);
        break;
    default:
        return 17;
    }
    return 0;
}

PutChars(text, len)
char *text;
long len;
{
    while (len--)
        PutChar(*text++);
}

long NewValue(result, name, type, rank, count)
APLValueHandle *result;
char *name;
unsigned char type;
unsigned char rank;
unsigned long count;
{
    APLValueHandle h;
    long unused;
    unsigned long size;
    unsigned long n;
    APLValue *p;
    struct Workspace *ws;
    struct FunctionValue *fn;
    long err;
    short rowBytes;

    if (type == 13 || type == 14) {
        if (gScalarExtent > 0x7FFF)
            return 9;
        if (count == 0)
            size = 0;
        else {
            size = (gScalarExtent >> 4) + (gScalarExtent & 0xF ? 1 : 0);
            rowBytes = size = size * 2;
            size *= count / gScalarExtent;
        }
        size += 14;
    } else
        size = gElemSize[type] * count;
    size += (unsigned char)(rank << 2);
    size += 0x10;
    h = (APLValueHandle)NewHandle(size);
    if (h == 0)
        return 3;
    HLock(h);
    p = *h;
    p->size = size;
    p->type = type;
    p->rank = rank;
    p->sysId = 0;
    p->f.all = 0;
    if (name) {
        n = CStrLen(name);
        p->name = (Handle)NewHandle(n);
        if (p->name == 0) {
            err = 3;
            goto done;
        }
        BlockMove(name, *p->name, n);
        p->f.b.temporary = 0;
        while (n)
            if (name[--n] == (char)0xEF)
                p->f.b.hidden = 1;
    } else {
        p->name = 0;
        p->f.b.temporary = 1;
    }
    for (n = 0; n < rank; n++)
        p->shape[n] = 0;
    switch (type) {
    case 9:
        p->f.b.hasChildren = 1;
        p->rank = 1;
        ws = (struct Workspace *)p;
        ws->count = 3;
        err = NewValue(&ws->symbols, "$Wsy", 7, 1, 0);
        if (err)
            goto done;
        err = NewValue(&ws->execStack, "$WSI", 11, 1, 0);
        if (err)
            goto done;
        err = NewValue(&ws->valueStack, "$Wos", 10, 1, 0);
        if (err)
            goto done;
        break;
    case 8:
        p->rank = 1;
        p->shape[0] = count;
        fn = (struct FunctionValue *)p;
        if (count) {
            p->f.b.hasChildren = 1;
            err = NewValue(&fn->locals, 0, 7, 1, 0);
            if (err)
                goto done;
            (*fn->locals)->f.b.temporary = 0;
        }
        break;
    case 7:
    case 10:
    case 11:
        p->rank = 1;
        p->shape[0] = count;
        break;
    case 13:
    case 14:
        p = (APLValue *)VData(p);
        ((BitMap *)p)->bounds.top = 0;
        ((BitMap *)p)->bounds.left = 0;
        ((BitMap *)p)->bounds.right = gScalarExtent;
        ((BitMap *)p)->bounds.bottom = count / gScalarExtent;
        ((BitMap *)p)->rowBytes = rowBytes & 0x7FFF;
    }
    *result = h;
    err = 0;
done:
    HUnlock(h);
    return err;
}

long NewWorkspaceTask(wsRootOut, title)
APLValueHandle *wsRootOut;
char *title;
{
    APLValueHandle ws;
    long err;
    CharQueue *q;
    WindowPtr w;
    Rect viewRect;
    Rect destRect;
    long unused;

    err = NewValue(&ws, title, 9, 1, 3);
    if (err)
        return err;
    *wsRootOut = ws;
    w = (WindowPtr)GetNewWindow(323, &CurTask.windowRecord, -1L);
    CurTask.window = w;
    ((WindowPeek)w)->windowKind = 128;
    SetWRefCon(w, (long)gCurTask);
    SetWTitle(w, title);
    CurTask.fileInfo.good = -1;
    CurTask.fileInfo.fType = 'APLw';
    CurTask.fileInfo.version = 0;
    CurTask.fileInfo.vRefNum = 0;
    BlockMove(title, CurTask.fileInfo.fName, 64);
    SetPort(w);
    if (gCurTask) {
        viewRect = w->portRect;
        LocalToGlobal((Point *)&viewRect);
        viewRect.top += gCurTask * 20;
        viewRect.left += gCurTask * 8;
        MoveWindow(w, viewRect.left, viewRect.top, 0);
    }
    CurTask.inputQueue = (Handle)NewHandle(0xA6);
    q = *(CharQueue **)CurTask.inputQueue;
    q->readPos = 0;
    q->count = 0;
    q->writePos = 0;
    CurTask.outputBuffer = (Handle)NewHandle(0x110);
    q = *(CharQueue **)CurTask.outputBuffer;
    q->readPos = 0;
    q->count = 0;
    q->writePos = 0;
    err = NewValue(&CurTask.inputLine, "$Wst", 1, 1, 0);
    if (err)
        return err;
    TextFont(242);
    viewRect = w->portRect;
    viewRect.right -= 15;
    viewRect.bottom -= 15;
    destRect = viewRect;
    destRect.left += 4;
    destRect.right = 1152;
    CurTask.te = (TEHandle)TENew(&destRect, &viewRect);
    (*CurTask.te)->crOnly = -1;
    viewRect = w->portRect;
    viewRect.left = viewRect.right - 15;
    viewRect.right += 1;
    viewRect.bottom -= 14;
    viewRect.top -= 1;
    CurTask.vScroll = (ControlHandle)NewControl(w, &viewRect, "", -1, 0, 0, destRect.bottom - 12, 16, 0L);
    viewRect = w->portRect;
    viewRect.top = viewRect.bottom - 15;
    viewRect.left -= 1;
    viewRect.right -= 14;
    viewRect.bottom += 1;
    CurTask.hScroll = (ControlHandle)NewControl(w, &viewRect, "", -1, 0, 0, destRect.right - 7, 16, 0L);
    CurTask.zoomed = 0;
    CurTask.outputMode = 1;
    CurTask.inputMode = 1;
    CurTask.flag3 = 0;
    CurTask.linePending = 0;
    CurTask.modified = 0;
    CurTask.init = 1;
    CurTask.noResultDisplay = 0;
    CurTask.editWindowIndex = -1;
    CurTask.siWindow = 0;
    CurTask.valueDepth = 0;
    CurTask.execDepth = 0;
    CurTask.reserved18E = 0;
    CurTask.lineEnd = 0;
    gOpenWSCount++;
    return 0;
}

long DisposeValue(value)
register APLValueHandle value;
{
    register Handle h;
    register char *p;
    register long n;

    if (value == gPictBitmap) {
        if ((*value)->f.b.temporary)
            return 0;
        gPictBitmap = 0;
        if (gPictWindow) {
            CloseWindow(gPictWindow);
            gPictWindow = 0;
        }
    }
    h = (*value)->name;
    if (h)
        DisposHandle(h);
    switch ((*value)->type) {
    case 5:
        HLock(value);
        n = (*value)->shape[0];
        p = VData(*value);
        while (n > 0) {
            if (*p != 0x25) {
                n--;
                p++;
            } else {
                p++;
                DisposeValue(*(APLValueHandle *)p);
                p += 5;
                n -= 5;
            }
        }
        HUnlock(value);
        break;
    case 6:
    case 10:
        HLock(value);
        p = VData(*value);
        n = ValueCount(value);
        while (n--) {
            h = *(Handle *)p;
            if (h)
                DisposeIfTemp(h);
            p += 4;
        }
        HUnlock(value);
        break;
    case 8:
        if ((*value)->sysId)
            break;
        HLock(value);
        n = ValueCount(value);
        if (n < 1)
            break;
        p = VData(*value);
        h = *(Handle *)p;
        if (h)
            DisposHandle(h);
        if (n < 2)
            break;
        p += 4;
        h = *(Handle *)p;
        if (h)
            DisposHandle(h);
        n -= 2;
        while (n--) {
            p += 4;
            DisposeValue(*(APLValueHandle *)p);
        }
        HUnlock(value);
        break;
    case 9:
        DisposeValue(((struct Workspace *)*value)->execStack);
        DisposeValue(((struct Workspace *)*value)->valueStack);
        DisposeValue(((struct Workspace *)*value)->symbols);
        break;
    case 7:
        HLock(value);
        p = VData(*value);
        n = ValueCount(value);
        while (n--) {
            DisposeValue(*(APLValueHandle *)p);
            p += 8;
        }
        HUnlock(value);
        break;
    case 12:
        h = ((struct PictValue *)*value)->pic;
        DisposHandle(h);
    }
    DisposHandle(value);
    return 0;
}

long DisposeIfTemp(value)
APLValueHandle value;
{
    if ((*value)->f.b.temporary)
        return DisposeValue(value);
    return 0;
}

long ValueCount(value)
APLValueHandle value;
{
    register APLValue *p;
    register long n;

    p = *value;
    switch (p->type) {
    case 13:
    case 14:
        p = (APLValue *)VData(p);
        n = ((BitMap *)p)->bounds.right;
        n *= ((BitMap *)p)->bounds.bottom;
        break;
    case 12:
        p = (APLValue *)VData(p);
        p = *(APLValue **)p;
        p = *(APLValue **)p;
        n = (short)(((Picture *)p)->picFrame.bottom - ((Picture *)p)->picFrame.top);
        n *= (short)(((Picture *)p)->picFrame.right - ((Picture *)p)->picFrame.left);
        break;
    default:
        n = p->size - 0x10 - (unsigned char)(p->rank << 2);
        n /= gElemSize[p->type];
    }
    return n;
}

long ElementPtr(value, elem, index)
register APLValue *value;
register char **elem;
register long index;
{
    register unsigned long offset;

    if (index < 0)
        return 12;
    offset = (unsigned char)((value->rank << 2) + 0x10) + gElemSize[value->type] * index;
    if (offset >= value->size)
        return 7;
    *elem = (char *)value + offset;
    return 0;
}

long GetBit(bits, index)
register BitMap *bits;
register unsigned long index;
{
    return BitTst(index / (unsigned short)bits->bounds.right * (unsigned short)bits->rowBytes + (long)bits + 14,
                  index % (unsigned short)bits->bounds.right) ? 1 : 0;
}

SetBit(bits, index, on)
register BitMap *bits;
register unsigned long index;
long on;
{
    register unsigned long n;
    long bit;

    n = (unsigned)bits->bounds.right;
    n = index / n * (unsigned short)bits->rowBytes + (long)bits + 14;
    bit = index % (unsigned short)bits->bounds.right;
    if (on)
        BitSet(n, bit);
    else
        BitClr(n, bit);
}

long SetValueCount(value, count)
APLValueHandle value;
long count;
{
    register APLValue *p;
    long x;
    long elemSize;
    long oldCount;
    long delta;
    long handleSize;
    long size;
    long newSize;

    p = *value;
    elemSize = gElemSize[p->type];
    size = p->size;
    x = size - 0x10;
    x -= (unsigned char)(p->rank << 2);
    oldCount = x / gElemSize[p->type];
    delta = elemSize * (count - oldCount);
    if (delta == 0)
        return 0;
    handleSize = GetHandleSize(value);
    newSize = size + delta;
    if (handleSize < newSize || delta < -0x60) {
        SetHandleSize(value, newSize + 16);
        if (ResErr)
            return 3;
    }
    (*value)->size = newSize;
    return 0;
}

long AppendData(value, data, length)
APLValueHandle value;
char *data;
long length;
{
    register APLValue *p;
    long newSize;

    newSize = (*value)->size + length;
    if (GetHandleSize(value) < newSize) {
        SetHandleSize(value, newSize + 16);
        if (ResErr)
            return 3;
    }
    HLock(value);
    p = *value;
    BlockMove(data, (char *)p + (*value)->size, length);
    p->size = newSize;
    if (p->rank == 1)
        p->shape[0] += length / gElemSize[p->type];
    HUnlock(value);
    return 0;
}

long PushValue(value)
APLValueHandle value;
{
    register struct ValueStack *p;
    APLValueHandle stack;
    long count;
    long err;
    long unused;

    stack = ((struct Workspace *)*CurTask.wsRoot)->valueStack;
    p = *(struct ValueStack **)stack;
    count = p->count;
    err = SetValueCount(stack, ++count);
    if (err)
        return err;
    p = *(struct ValueStack **)stack;
    p->count = count;
    CurTask.valueDepth++;
    p->items[count - 1] = value;
    return 0;
}

long PopValue(value)
APLValueHandle *value;
{
    register struct ValueStack *p;
    APLValueHandle stack;
    unsigned long count;
    long err;
    APLValueHandle popped;
    APLValueHandle *elem;
    long unused;

    stack = ((struct Workspace *)*CurTask.wsRoot)->valueStack;
    p = *(struct ValueStack **)stack;
    count = p->count;
    if (count <= 0)
        return 21;
    err = ElementPtr(*stack, &elem, --count);
    if (err)
        return err;
    popped = *elem;
    err = SetValueCount(stack, count);
    if (err)
        return err;
    p = *(struct ValueStack **)stack;
    p->count = count;
    CurTask.valueDepth--;
    *value = popped;
    return 0;
}

long PopAndDispose()
{
    long err;
    APLValueHandle value;

    err = PopValue(&value);
    if (err)
        return err;
    return DisposeIfTemp(value);
}

long PeekValue(value, depth)
APLValueHandle *value;
long depth;
{
    register unsigned long n;
    APLValueHandle stack;
    struct ValueStack *t;
    long err;
    APLValueHandle *elem;

    stack = ((struct Workspace *)*CurTask.wsRoot)->valueStack;
    t = *(struct ValueStack **)stack;
    n = t->count;
    n -= depth;
    if (n <= 0)
        return 21;
    err = ElementPtr(*stack, &elem, n - 1);
    if (err)
        return err;
    *value = *elem;
    return 0;
}

long PushExec(item)
ExecItem *item;
{
    register unsigned long count;
    APLValueHandle stack;
    struct ExecStack *t;
    long err;
    WindowPtr siw;

    stack = ((struct Workspace *)*CurTask.wsRoot)->execStack;
    t = *(struct ExecStack **)stack;
    count = t->count;
    err = SetValueCount(stack, ++count);
    if (err)
        return err;
    t = *(struct ExecStack **)stack;
    t->count = count;
    CurTask.execDepth++;
    t->items[count - 1] = *item;
    if (item->code > -10)
        if (siw = CurTask.siWindow)
            UpdateSIWindow(siw);
    return 0;
}

long PopExec(item)
ExecItem *item;
{
    register struct ExecStack *p;
    register unsigned long count;
    APLValueHandle stack;
    long err;
    ExecItem popped;
    ExecItem *elem;
    WindowPtr siw;

    stack = ((struct Workspace *)*CurTask.wsRoot)->execStack;
    p = *(struct ExecStack **)stack;
    count = p->count;
    if (count <= 0)
        return 21;
    err = ElementPtr(p, &elem, --count);
    if (err)
        return err;
    popped = *elem;
    err = SetValueCount(stack, count);
    if (err)
        return err;
    p = *(struct ExecStack **)stack;
    p->count = count;
    CurTask.execDepth--;
    *item = popped;
    if (elem->code > -10)
        if (siw = CurTask.siWindow)
            UpdateSIWindow(siw);
    return 0;
}

long PeekExec(item, depth)
ExecItem *item;
long depth;
{
    register unsigned long n;
    APLValueHandle stack;
    struct ExecStack *t;
    long err;
    ExecItem *elem;

    stack = ((struct Workspace *)*CurTask.wsRoot)->execStack;
    t = *(struct ExecStack **)stack;
    n = t->count;
    n -= depth;
    if (n <= 0)
        return 21;
    err = ElementPtr(t, &elem, n - 1);
    if (err)
        return err;
    *item = *elem;
    return 0;
}

long PokeExec(item, depth)
ExecItem *item;
long depth;
{
    register ExecItem *elem;
    register unsigned long n;
    APLValueHandle stack;
    struct ExecStack *t;
    long err;
    WindowPtr siw;

    stack = ((struct Workspace *)*CurTask.wsRoot)->execStack;
    t = *(struct ExecStack **)stack;
    n = t->count;
    n -= depth;
    if (n <= 0)
        return 21;
    err = ElementPtr(t, &elem, n - 1);
    if (err)
        return err;
    *elem = *item;
    if (elem->code > -10)
        if (siw = CurTask.siWindow)
            UpdateSIWindow(siw);
    return 0;
}

long SymTabSearch(table, name, len, found, index)
APLValueHandle table;
unsigned char *name;
long len;
APLValueHandle *found;
long *index;
{
    APLValue *t;
    struct SymEntry *entry;
    long err;
    long j;
    long storedLen;
    long i;
    long count;
    long cmp;
    union { unsigned long l; unsigned char b[4]; } key;
    char foldCase;
    APLValueHandle obj;
    unsigned char ch;
    unsigned char stored;

    if (name[0] == 0xC2) {
        foldCase = -1;
        for (i = 0; i < 4; i++)
            key.b[i] = i < len ? ToUpperASCII(name[i]) : 0;
    } else {
        foldCase = 0;
        for (i = 0; i < 4; i++)
            key.b[i] = i < len ? name[i] : 0;
    }
    *found = 0;
    err = 10;
    HLock(table);
    t = *table;
    entry = (struct SymEntry *)VData(t);
    count = ValueCount(table);
    for (i = 0; i < count; i++) {
        if (key.l < entry->key)
            break;
        if (entry->key != key.l) {
            entry++;
            continue;
        }
        obj = entry->value;
        storedLen = GetHandleSize((*obj)->name);
        if (len == storedLen && len <= 4)
            goto match;
        {
            cmp = 0;
            for (j = 4; j < len; j++) {
                if (j >= storedLen) {
                    cmp = 1;
                    break;
                }
                ch = name[j];
                if (foldCase)
                    ch = ToUpperASCII(ch);
                stored = (*(*obj)->name)[j];
                if (ch == stored)
                    continue;
                if (ch < stored)
                    cmp = -1;
                else
                    cmp = 1;
                break;
            }
            if (cmp == 0)
                if (len < storedLen)
                    cmp = -1;
            if (cmp == -1)
                break;
            if (cmp == 1) {
                entry++;
                continue;
            }
        }
match:
        if ((*obj)->f.b.noValue)
            err = 10;
        else
            err = 0;
        if (found) {
            obj = entry->value;
            *found = obj;
        }
        break;
    }
    HUnlock(table);
    if (index)
        *index = i;
    return err;
}

long LookupName(context, name, len, found, table, index)
APLValueHandle context;
char *name;
long len;
APLValueHandle *found;
APLValueHandle *table;
long *index;
{
    APLValueHandle tbl;
    APLValueHandle hit;
    long err;
    long depth;
    long idx;
    ExecItem *frame;
    APLValueHandle stack;

    if (!context)
        context = CurTask.wsRoot;
    switch ((*context)->type) {
    case 9:
        stack = ((struct Workspace *)*context)->execStack;
        HLock(stack);
        depth = ValueCount(stack);
        ElementPtr(*stack, &frame, depth - 1);
        err = 10;
        hit = 0;
        while (depth--) {
            if (frame->code) {
                frame--;
                continue;
            }
            hit = frame->handle;
            if ((*hit)->f.b.hasChildren) {
                tbl = ((struct FunctionValue *)*hit)->locals;
                err = SymTabSearch(tbl, name, len, &hit, &idx);
                if (!err)
                    break;
                if (err != 10) {
                    HUnlock(stack);
                    return err;
                }
                if (hit)
                    break;
            }
            frame--;
            hit = 0;
        }
        HUnlock(stack);
        if (err == 10) {
            if (hit)
                break;
            tbl = ((struct Workspace *)*context)->symbols;
            err = SymTabSearch(tbl, name, len, &hit, &idx);
        }
        break;
    case 7:
        tbl = context;
        err = SymTabSearch(tbl, name, len, &hit, &idx);
        break;
    case 8:
        tbl = ((struct FunctionValue *)*context)->locals;
        err = SymTabSearch(tbl, name, len, &hit, &idx);
        if (err != 10)
            break;
        if (hit)
            break;
        tbl = ((struct Workspace *)*CurTask.wsRoot)->symbols;
        err = SymTabSearch(tbl, name, len, &hit, &idx);
        break;
    default:
        return 17;
    }
    if (found)
        *found = hit;
    if (index)
        *index = idx;
    if (table)
        *table = tbl;
    return err;
}

long DefineName(table, value, tableOut, indexOut)
APLValueHandle table;
APLValueHandle value;
APLValueHandle *tableOut;
long *indexOut;
{
    APLValueHandle tbl;
    APLValueHandle existing;
    long err;
    long n;
    long idx;
    long nameLen;
    long unused1;
    struct SymEntry *entry;
    long unused2;
    Handle nameH;
    char *namePtr;
    union { unsigned long l; unsigned char b[4]; } key;
    APLValue *newPtr;
    APLValue *oldPtr;

    nameH = (*value)->name;
    HLock(nameH);
    namePtr = *nameH;
    nameLen = GetHandleSize(nameH);
    err = LookupName(table, namePtr, nameLen, &existing, &tbl, &idx);
    if (err && err != 10)
        goto out;
    if (existing) {
        if (err) {
            newPtr = *value;
            oldPtr = *existing;
            newPtr->sysId = oldPtr->sysId;
            newPtr->f.b.locked = oldPtr->f.b.locked;
            newPtr->f.b.hidden = oldPtr->f.b.hidden;
            newPtr->f.b.system = oldPtr->f.b.system;
            newPtr->f.b.fnResult = oldPtr->f.b.fnResult;
            newPtr->f.b.fnLeftArg = oldPtr->f.b.fnLeftArg;
            newPtr->f.b.fnRightArg = oldPtr->f.b.fnRightArg;
            newPtr->f.b.flag27 = oldPtr->f.b.flag27;
            newPtr->f.b.trace = oldPtr->f.b.locked;
            newPtr->f.b.flag24 = oldPtr->f.b.locked;
            newPtr->f.b.stop = oldPtr->f.b.locked;
            newPtr->f.b.flag22 = oldPtr->f.b.locked;
        }
        HLock(tbl);
        err = ElementPtr(*tbl, &entry, idx);
        if (err) {
            HUnlock(tbl);
            goto out;
        }
        err = DisposeValue(existing);
    } else {
        n = (*(struct ValueStack **)tbl)->count++;
        err = SetValueCount(tbl, n + 1);
        HLock(tbl);
        err = ElementPtr(*tbl, &entry, idx);
        n -= idx;
        if (n > 0)
            BlockMove(entry, entry + 1, n * 8);
    }
    entry->value = value;
    for (n = 0; n < 4; n++)
        key.b[n] = n < nameLen ? namePtr[n] : 0;
    entry->key = key.l;
    HUnlock(tbl);
    if (indexOut)
        *indexOut = idx;
    if (tableOut)
        *tableOut = tbl;
out:
    HUnlock(nameH);
    return err;
}

long RemoveName(tableArg, value, unused)
APLValueHandle tableArg;
APLValueHandle value;
long unused;
{
    long err;
    long index;
    long count;
    Handle nameH;
    APLValueHandle table;
    struct SymEntry *entry;
    APLValueHandle found;

    nameH = (*value)->name;
    HLock(nameH);
    err = LookupName(tableArg, *nameH, GetHandleSize(nameH), &found, &table, &index);
    HUnlock(nameH);
    if (err)
        return err;
    HLock(table);
    ElementPtr(*table, &entry, index++);
    count = ValueCount(table);
    BlockMove(entry + 1, entry, (count - index) * 8);
    HUnlock(table);
    count--;
    err = SetValueCount(table, count);
    (*(struct ValueStack **)table)->count--;
    return err;
}
