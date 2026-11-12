/* CODE 5 - session I/O queues and the value runtime: NewValue, DisposeValue,
 * element access, the value and exec stacks, and the symbol tables.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * DisposeValue, ValueCount, ElementPtr, GetBit and SetBit keep their
 * arguments in registers in the binary. That is not hand-written entry code:
 * they are plain C with 'register' parameters, which Consulair leaves in the
 * registers they arrive in (see consulair/CODE05.c). Here they are ordinary
 * functions.
 */
#include "MacAPL.h"

/* Set or clear mask in field, depending on on (DefineName's bit-field copies) */
#define SetFlag(field, mask, on)    ((field) = (on) ? ((field) | (mask)) : ((field) & ~(mask)))

/* Non-zero when the task's input queue has a character (only in input mode 1). ($50000) */
long InputAvailable(void)
{
    if (CurTask.inputMode == 1) {
        FlushSessionOutput();
        return ((CharQueue *)*CurTask.inputQueue)->count;
    }
    return 0;
}

/* The next character from the task's input queue, 0 when it is empty.
   The result is a long: the queue's char is sign-extended (ext.w/ext.l).
   ($5004E) */
long GetInputChar(void)
{
    CharQueue *q;

    if (CurTask.inputMode == 1) {
        q = (CharQueue *)*CurTask.inputQueue;
        if (q->count == 0)
            return 0;
        q->count--;
        q->readPos++;
        return q->data[q->readPos - 1];
    }
    return 0;
}

/* Insert the pending output at the end of the session text and empty the buffer. ($500BC) */
void FlushSessionOutput(void)
{
    Handle out;
    CharQueue *buf;
    long len;
    TEHandle te;

    out = CurTask.outputBuffer;
    buf = (CharQueue *)*out;
    len = buf->count;
    if (buf->count != 0) {
        HLock(out);
        te = CurTask.te;
        TESetSelect(0x7FFF, 0x7FFF, te);
        TEInsert((Ptr)buf->data + buf->readPos, len, te);
        TESetSelect(0x7FFF, 0x7FFF, te);
        buf->readPos = 0;
        buf->writePos = 0;
        buf->count = 0;
        HUnlock(out);
        TEShowCaret(CurTask.te);
    }
}

/* Column of the insertion point at the end of the text: 0 right after a CR,
   else the length of the last line. ($50186) */
long TECurrentColumn(TEHandle te)
{
    TEPtr t;

    t = *te;
    /* BUG: with an empty text this reads the byte before it */
    if ((*t->hText)[(short)(t->teLength - 1)] == tokCR)
        return 0;
    return (short)(t->teLength - t->lineStarts[(short)(t->nLines - 1)]);
}

/* Output one character in the task's output mode: 1 session window (wraps at
   quad-PW), 6 capture into captureHandle, 7 printer. ($501E0)
   The name is consulair/'s: Leptonic's is unknown, but it can't have been
   PutChar, since Consulair's Standard Library defines PUTCHAR and the linker
   refuses a second definition. ch is a char: the code reads the low byte of
   its parameter slot. */
APLError SessionPutChar(char ch)
{
    Handle out;

    switch (CurTask.outputMode) {
    case 1:
        out = CurTask.outputBuffer;
        if (ch == tokBackspace) {
            FlushSessionOutput();
            TEKey(ch, CurTask.te);
        } else {
            CharQueueAppend(out, ch);
            if (ch == tokCR)
                FlushSessionOutput();
            else if (TECurrentColumn(CurTask.te) + ((CharQueue *)*out)->count >= CurTask.quadPW)
                return SessionPutChar(tokCR);
        }
        break;
    case 6:
        if (PtrAndHand(&ch, CurTask.captureHandle, 1) != noErr)
            return errWSFull;
        break;
    case 7:
        PrintChar((unsigned char)ch);
        break;
    default:
        return errNotInThisVersion;
    }
    return errNone;
}

/* SessionPutChar each of the len characters at text. ($50300)
   The original is defined without a type and returns nothing; D0 is left 0
   by the loop's last test, which is what the callers that read the result
   (CODE 45) get: errNone. */
APLError PutChars(TokenByte *text, long len)
{
    /* BUG: SessionPutChar's errors are ignored; a negative len loops about 2^32 times */
    while (len-- != 0)
        SessionPutChar(*text++);
    return errNone;
}

/* Create a value of type with rank shape longs (zeroed; the caller sets them)
   and count elements (not cleared). A value without a name is a temporary;
   a name is copied into a handle of its own. ($50334) */
APLError NewValue(APLValueHandle *result, char *name, APLType type, unsigned char rank, unsigned long count)
{
    APLValueHandle h;
    APLValue *p;
    struct FunctionValue *fn;
    struct Workspace *ws;
    BitMap *map;
    unsigned long size, i, nameLen;
    short rowBytes;             /* deliberately uninitialized: unset when count is 0 (see below) */
    APLError err;

    if (type == tBits || type == tPictureBits) {
        /* BUG: the bit width comes from the global gScalarExtent, which the
           caller must have set; a width of 0 divides by zero */
        if (gScalarExtent > 0x7FFF)
            return errLength;
        if (count == 0)
            size = 0;
        else {
            size = (((unsigned long)gScalarExtent >> 4) + ((gScalarExtent & 0xF) != 0)) * 2;
            rowBytes = size;
            size = size * (count / (unsigned long)gScalarExtent);
        }
        size += 14;                                 /* the embedded BitMap record */
    } else
        size = count * gElemSize[type];
    /* BUG: the header is $10 + (byte)(rank << 2), so a rank of 64 or more wraps
       it and the shape loop below writes past the block */
    size += (unsigned char)(rank << 2);
    size += 0x10;

    if ((h = (APLValueHandle)NewHandle(size)) == NULL)
        return errWSFull;
    /* BUG: the data is not cleared, and every error below leaks the block
       (and the name or children made so far) */
    HLock((Handle)h);
    p = *h;
    p->size = size;
    p->type = type;
    p->rank = rank;
    p->sysId = sidNone;
    p->flags = vfNone;
    p->flags2 = vf2None;
    p->reserved = 0;
    if (name != NULL) {
        nameLen = CStrLen(name);
        p->name = NewHandle(nameLen);
        if (p->name == NULL) {
            err = errWSFull;
            goto done;
        }
        BlockMove(name, *p->name, nameLen);
        p->flags &= ~vfTemporary;
        while (nameLen != 0)                        /* a $EF anywhere hides the name */
            if (name[--nameLen] == (char)0xEF)
                p->flags |= vfHidden;
    } else {
        p->name = NULL;
        p->flags |= vfTemporary;
    }
    for (i = 0; i < rank; i++)
        VShape(p)[i] = 0;

    switch (type) {
    case tSymbolTable:
    case tValueStack:
    case tExecStack:
        p->rank = 1;
        VShape(p)[0] = count;
        break;
    case tFunction:
        /* a function owns a (non-temporary) symbol table for its locals */
        p->rank = 1;
        VShape(p)[0] = count;
        fn = (struct FunctionValue *)p;
        if (count != 0) {
            p->flags |= vfHasChildren;
            if ((err = NewValue((APLValueHandle *)&fn->locals, NULL, tSymbolTable, 1, 0)) != errNone)
                goto done;
            (*fn->locals)->hdr.flags &= ~vfTemporary;
        }
        break;
    case tWorkspace:
        p->flags |= vfHasChildren;
        p->rank = 1;
        ws = (struct Workspace *)p;
        ws->count = 3;
        if ((err = NewValue((APLValueHandle *)&ws->symbols, "$Wsy", tSymbolTable, 1, 0)) != errNone)
            goto done;
        if ((err = NewValue((APLValueHandle *)&ws->execStack, "$WSI", tExecStack, 1, 0)) != errNone)
            goto done;
        if ((err = NewValue((APLValueHandle *)&ws->valueStack, "$Wos", tValueStack, 1, 0)) != errNone)
            goto done;
        break;
    case tBits:
    case tPictureBits:
        /* the BitMap record at the start of the data; baseAddr is not set */
        map = (BitMap *)VData(p);
        map->bounds.top = 0;
        map->bounds.left = 0;
        map->bounds.right = (short)gScalarExtent;
        map->bounds.bottom = count / (unsigned long)gScalarExtent;  /* BUG: rows truncated to 16 bits */
        /* BUG (new): with count 0 rowBytes was never computed ($506A8); the
           binary stores a stale stack word here */
        map->rowBytes = rowBytes & 0x7FFF;
        break;
    }
    *result = h;
    err = errNone;
done:
    HUnlock((Handle)h);
    return err;
}

/* Set up gTasks[gCurTask] for a new workspace named title: the workspace
   value, its session window, the I/O queues and the TextEdit record. ($50700) */
APLError NewWorkspaceTask(WorkspaceHandle *wsRootOut, ConstStringPtr title)
{
    WorkspaceHandle ws;
    WindowPtr w;
    CharQueue *q;
    Rect viewRect, destRect;
    APLError err;

    /* BUG: title is a Pascal string; NewValue measures it as a C string, so the
       name gets the length byte and whatever follows up to a zero byte */
    if ((err = NewValue((APLValueHandle *)&ws, (char *)title, tWorkspace, 1, 3)) != errNone)
        return err;
    *wsRootOut = ws;

    /* BUG: GetNewWindow, NewHandle, TENew and NewControl are not checked */
    w = GetNewWindow(323, &CurTask.windowRecord, (WindowPtr)-1);
    CurTask.window = w;
    ((WindowPeek)w)->windowKind = kMacAPLSession;
    SetWRefCon(w, gCurTask);
    SetWTitle(w, title);
    CurTask.fileInfoValid = 0xFF;
    CurTask.fileType = 'APLw';
    CurTask.fileVersion = 0;
    CurTask.fileVRefNum = 0;
    BlockMove(title, CurTask.wsName, 64);           /* BUG: reads past a short STR */
    SetPort(w);
    if (gCurTask != 0) {                            /* stagger the windows by (8, 20) */
        viewRect = w->portRect;
        LocalToGlobal((Point *)&viewRect);
        viewRect.top += gCurTask * 20;
        viewRect.left += gCurTask * 8;
        MoveWindow(w, viewRect.left, viewRect.top, false);
    }

    /* BUG: a failed NewHandle makes these clear low memory 4..$F */
    CurTask.inputQueue = NewHandle(0xA6);
    q = (CharQueue *)*CurTask.inputQueue;
    q->readPos = 0;
    q->count = 0;
    q->writePos = 0;
    CurTask.outputBuffer = NewHandle(0x110);
    q = (CharQueue *)*CurTask.outputBuffer;
    q->readPos = 0;
    q->count = 0;
    q->writePos = 0;
    /* BUG: on failure the task is left half built (wsRoot and the window set) */
    if ((err = NewValue((APLValueHandle *)&CurTask.inputLine, "$Wst", tChar, 1, 0)) != errNone)
        return err;

    TextFont(242);                                  /* the APL font */
    viewRect = w->portRect;
    viewRect.right -= 15;
    viewRect.bottom -= 15;
    destRect = viewRect;
    destRect.left += 4;
    destRect.right = 1152;
    CurTask.te = TENew(&destRect, &viewRect);
    (*CurTask.te)->crOnly = -1;

    viewRect = w->portRect;                         /* vertical scroll bar */
    viewRect.left = viewRect.right - 15;
    viewRect.right += 1;
    viewRect.bottom -= 14;
    viewRect.top -= 1;
    CurTask.vScroll = NewControl(w, &viewRect, (ConstStringPtr)"", 0xFF, 0, 0,
                                 destRect.bottom - 12, scrollBarProc, 0);
    viewRect = w->portRect;                         /* horizontal scroll bar */
    viewRect.top = viewRect.bottom - 15;
    viewRect.left -= 1;
    viewRect.right -= 14;
    viewRect.bottom += 1;
    CurTask.hScroll = NewControl(w, &viewRect, (ConstStringPtr)"", 0xFF, 0, 0,
                                 destRect.right - 7, scrollBarProc, 0);

    CurTask.flags &= ~TF_ZOOMED;
    CurTask.outputMode = 1;
    CurTask.inputMode = 1;
    CurTask.flags &= ~TF_08;
    CurTask.flags &= ~TF_LINE_PENDING;
    CurTask.flags &= ~TF_MODIFIED;
    CurTask.flags |= TF_INIT;
    CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
    CurTask.editWindowIndex = -1;
    CurTask.siWindow = NULL;
    CurTask.valueDepth = 0;
    CurTask.execDepth = 0;
    CurTask.reserved_18E = 0;
    CurTask.lineEnd = NULL;
    gOpenWSCount++;
    return errNone;
}

/* Free a value and what it owns. ($50B6E) */
APLError DisposeValue(APLValueHandle value)
{
    unsigned char *tok;
    APLValueHandle *elem;
    struct SymEntry *entry;
    Handle *item;
    long n;

    /* the picture window's bitmap: a temporary one is kept, otherwise the window goes */
    if (value == gPictBitmap) {
        if ((*value)->flags & vfTemporary)
            return errNone;
        gPictBitmap = NULL;
        if (gPictWindow != NULL) {
            CloseWindow(gPictWindow);
            gPictWindow = NULL;
        }
    }
    if ((*value)->name != NULL)
        DisposeHandle((*value)->name);

    switch ((*value)->type) {
    case tTokens:
        /* BUG: every '%' byte is taken as a constant marker, also one in a
           comment; a constant counts 5 bytes but advances 6, so the scan reads
           one byte past the end of the line for each constant */
        HLock((Handle)value);
        n = VShape(*value)[0];
        tok = VData(*value);
        while (n > 0) {
            if (*tok == tokConst) {
                tok++;
                DisposeValue(*(APLValueHandle *)tok);
                tok += 5;
                n -= 5;
            } else {
                n--;
                tok++;
            }
        }
        HUnlock((Handle)value);
        break;
    case tNested:
    case tValueStack:
        HLock((Handle)value);
        elem = VData(*value);
        n = ValueCount(value);
        while (n-- != 0) {
            if (*elem != NULL)
                DisposeIfTemp(*elem);
            elem++;
        }
        HUnlock((Handle)value);
        break;
    case tSymbolTable:
        HLock((Handle)value);
        entry = VData(*value);
        n = ValueCount(value);
        while (n-- != 0) {
            DisposeValue(entry->value);
            entry++;
        }
        HUnlock((Handle)value);
        break;
    case tFunction:
        /* [0] locals table, [1] header handle, [2..] lines; system functions own nothing */
        if ((*value)->sysId != sidNone)
            break;
        HLock((Handle)value);
        n = ValueCount(value);
        if (n < 1)
            break;
        item = VData(*value);
        /* BUG: the locals table is freed with a plain DisposeHandle, so its
           variables (names and values) leak */
        if (item[0] != NULL)
            DisposeHandle(item[0]);
        if (n < 2)
            break;
        item++;
        if (*item != NULL)
            DisposeHandle(*item);
        n -= 2;
        while (n-- != 0) {
            item++;
            DisposeValue((APLValueHandle)*item);
        }
        HUnlock((Handle)value);
        break;
    case tWorkspace:
        DisposeValue((APLValueHandle)(*(WorkspaceHandle)value)->execStack);
        DisposeValue((APLValueHandle)(*(WorkspaceHandle)value)->valueStack);
        DisposeValue((APLValueHandle)(*(WorkspaceHandle)value)->symbols);
        break;
    case tPict:
        DisposeHandle((Handle)((struct APLPictValue *)*value)->pic);
        break;
    /* BUG: no case for tExecStack, so the tokenized lines its items own leak */
    }
    DisposeHandle((Handle)value);
    return errNone;
}

/* DisposeValue(value) only when it is a temporary. ($50EA2) */
APLError DisposeIfTemp(APLValueHandle value)
{
    if ((*value)->flags & vfTemporary)
        return DisposeValue(value);
    return errNone;
}

/* Number of elements of value. ($50ECC) */
long ValueCount(APLValueHandle value)
{
    APLValue *p;
    BitMap *map;
    Rect *frame;

    p = *value;
    switch (p->type) {
    case tPict:
        frame = &(**(PicHandle *)VData(p))->picFrame;
        return (long)(short)(frame->bottom - frame->top) * (short)(frame->right - frame->left);
    case tBits:
    case tPictureBits:
        map = VData(p);
        return (long)map->bounds.right * map->bounds.bottom;
    default:
        /* BUG: gElemSize is 0 for tNone (and type 15): divide by zero */
        return (long)(p->size - 0x10 - (unsigned char)(p->rank << 2)) / gElemSize[p->type];
    }
}

/* *elem = the address of element index of value: errDomain for a negative
   index, errIndex past the end. ($50FBE) */
APLError ElementPtr(struct APLValue *value, void **elem, long index)
{
    unsigned long offset;

    if (index < 0)
        return errDomain;
    /* the header size is computed in 8 bits, $10 included, so it wraps
       already at rank 60 (VData wraps at 64) */
    offset = (unsigned char)((value->rank << 2) + 0x10)
             + index * gElemSize[value->type];
    if (offset >= (unsigned long)value->size)
        return errIndex;
    *elem = (char *)value + offset;
    return errNone;
}

/* Bit index of a packed-bit value (row-major, rows padded to rowBytes). ($5101C) */
long GetBit(BitMap *bits, unsigned long index)
{
    unsigned long width;
    Ptr row;

    /* BUG: baseAddr is ignored; the bits are taken to follow the BitMap record,
       so a BitMap copied elsewhere reads whatever follows the copy */
    width = (unsigned short)bits->bounds.right;
    row = (Ptr)bits + 14 + (index / width) * (unsigned short)bits->rowBytes;
    return BitTst(row, index % width) != 0;
}

/* Set (on) or clear bit index of a packed-bit value; see GetBit. ($51096) */
void SetBit(BitMap *bits, unsigned long index, long on)
{
    unsigned long width;
    Ptr row;

    width = (unsigned short)bits->bounds.right;
    row = (Ptr)bits + 14 + (index / width) * (unsigned short)bits->rowBytes;
    if (on)
        BitSet(row, index % width);
    else
        BitClr(row, index % width);
}

/* Make value hold count elements: only the size field changes, not the shape.
   The handle grows when needed and shrinks when more than 96 bytes come free. ($51126) */
APLError SetValueCount(APLValueHandle value, long count)
{
    APLValue *p;
    long elemSize, size, oldCount, delta, newSize;

    p = *value;
    elemSize = gElemSize[p->type];
    size = p->size;
    /* BUG: divides by zero for tNone; count * elemSize is not checked for
       overflow and a negative count is accepted */
    oldCount = (size - 0x10 - (unsigned char)(p->rank << 2)) / elemSize;
    delta = (count - oldCount) * elemSize;
    if (delta == 0)
        return errNone;
    newSize = size + delta;
    if (GetHandleSize((Handle)value) < newSize || delta < -0x60) {
        SetHandleSize((Handle)value, newSize + 16);
        /* BUG: tests ResErr ($A60, the Resource Manager's result) instead of
           MemErr, so a failed grow returns errNone */
        if (ResErr != noErr)
            return errWSFull;
    }
    (*value)->size = newSize;
    return errNone;
}

/* Append length bytes from data to value; a rank-1 value also gets its count
   raised by length / element size. ($5121C) */
APLError AppendData(APLValueHandle value, void *data, long length)
{
    APLValue *p;
    long newSize;

    newSize = (*value)->size + length;
    if (GetHandleSize((Handle)value) < newSize) {
        SetHandleSize((Handle)value, newSize + 16);
        if (ResErr != noErr)                 /* BUG: ResErr, not MemErr (see SetValueCount) */
            return errWSFull;
    }
    HLock((Handle)value);
    p = *value;
    BlockMove(data, (char *)*value + (*value)->size, length);
    p->size = newSize;
    if (p->rank == 1)                               /* truncating: 0 divides by zero */
        VShape(p)[0] += length / gElemSize[p->type];
    /* BUG: always unlocks, dropping a lock the caller might hold */
    HUnlock((Handle)value);
    return errNone;
}

/* Push value (the handle itself) on the task's value stack. ($512D8) */
APLError PushValue(APLValueHandle value)
{
    ValueStackHandle stack;
    long count;
    APLError err;

    stack = (*CurTask.wsRoot)->valueStack;
    count = (*stack)->count + 1;
    if ((err = SetValueCount((APLValueHandle)stack, count)) != errNone)
        return err;
    (*stack)->count = count;
    CurTask.valueDepth++;
    (*stack)->items[count - 1] = value;
    return errNone;
}

/* Pop the top of the task's value stack into *value; nothing is disposed. ($51362) */
APLError PopValue(APLValueHandle *value)
{
    ValueStackHandle stack;
    APLValueHandle *elem, popped;
    unsigned long count;                /* unsigned: the original tests count <= 0 (bhi) */
    APLError err;

    stack = (*CurTask.wsRoot)->valueStack;
    count = (*stack)->count;
    if (count == 0)
        return errInternalStack;
    count--;
    if ((err = ElementPtr(&(*stack)->hdr, (void **)&elem, count)) != errNone)
        return err;
    popped = *elem;
    if ((err = SetValueCount((APLValueHandle)stack, count)) != errNone)
        return err;
    (*stack)->count = count;
    /* BUG: no lower bound, so pop-everything loops can drive valueDepth negative */
    CurTask.valueDepth--;
    *value = popped;
    return errNone;
}

/* Pop the top value and dispose of it if it is a temporary. ($51422) */
APLError PopAndDispose(void)
{
    APLValueHandle value;
    APLError err;

    if ((err = PopValue(&value)) != errNone)
        return err;
    return DisposeIfTemp(value);
}

/* *value = the value depth places below the top of the value stack. ($51452) */
APLError PeekValue(APLValueHandle *value, long depth)
{
    ValueStackHandle stack;
    APLValueHandle *elem;
    unsigned long n;
    APLError err;

    stack = (*CurTask.wsRoot)->valueStack;
    n = (*stack)->count - depth;
    if (n == 0)
        return errInternalStack;
    if ((err = ElementPtr(&(*stack)->hdr, (void **)&elem, n - 1)) != errNone)
        return err;
    *value = *elem;
    return errNone;
}

/* Push a copy of item on the task's exec stack. ($514D0) */
APLError PushExec(struct ExecItem *item)
{
    ExecStackHandle stack;
    unsigned long count;
    APLError err;

    stack = (*CurTask.wsRoot)->execStack;
    count = (*stack)->count + 1;
    if ((err = SetValueCount((APLValueHandle)stack, count)) != errNone)
        return err;
    (*stack)->count = count;
    CurTask.execDepth++;
    (*stack)->items[count - 1].f = *item;
    if (item->code > ecSIVisibleLimit && CurTask.siWindow != NULL)
        UpdateSIWindow(CurTask.siWindow);
    return errNone;
}

/* Pop the top of the task's exec stack into *item. ($515AC) */
APLError PopExec(struct ExecItem *item)
{
    ExecStackHandle stack;
    struct ExecItem *elem, popped;
    unsigned long count;
    APLError err;

    stack = (*CurTask.wsRoot)->execStack;
    count = (*stack)->count;
    if (count == 0)
        return errInternalStack;
    count--;
    if ((err = ElementPtr(&(*stack)->hdr, (void **)&elem, count)) != errNone)
        return err;
    popped = *elem;
    if ((err = SetValueCount((APLValueHandle)stack, count)) != errNone)
        return err;
    (*stack)->count = count;
    CurTask.execDepth--;
    *item = popped;
    /* BUG: reads the code through elem, which points past the shrunk stack;
       it works only because shrinking a handle never moves it */
    if (elem->code > ecSIVisibleLimit && CurTask.siWindow != NULL)
        UpdateSIWindow(CurTask.siWindow);
    return errNone;
}

/* *item = the exec item depth places below the top. ($516BE) */
APLError PeekExec(struct ExecItem *item, long depth)
{
    ExecStack *s;
    struct ExecItem *elem;
    unsigned long n;
    APLError err;

    s = *(*CurTask.wsRoot)->execStack;
    n = s->count - depth;
    if (n == 0)
        return errInternalStack;
    if ((err = ElementPtr(&s->hdr, (void **)&elem, n - 1)) != errNone)
        return err;
    *item = *elem;
    return errNone;
}

/* Overwrite the exec item depth places below the top with *item. ($51746) */
APLError PokeExec(struct ExecItem *item, long depth)
{
    ExecStack *s;
    struct ExecItem *elem;
    unsigned long n;
    APLError err;

    s = *(*CurTask.wsRoot)->execStack;
    n = s->count - depth;
    if (n == 0)
        return errInternalStack;
    if ((err = ElementPtr(&s->hdr, (void **)&elem, n - 1)) != errNone)
        return err;
    *elem = *item;
    if (elem->code > ecSIVisibleLimit && CurTask.siWindow != NULL)
        UpdateSIWindow(CurTask.siWindow);
    return errNone;
}

/* Search one symbol table, sorted by key (the first 4 name bytes, zero
   padded, as an unsigned long) and then by the rest of the name. errNone:
   found with a value; errValue: absent (*found = 0) or without a value.
   *index = the position or the insertion point. ($51804) */
APLError SymTabSearch(SymbolTableHandle table, char *name, long len, APLValueHandle *found, long *index)
{
    union { unsigned long l; unsigned char b[4]; } key;
    unsigned char foldCase, ch, stored;
    long i, j, count, storedLen, cmp;
    struct SymEntry *entry;
    APLValueHandle obj;
    APLError err;

    /* BUG: a quad name is upper-cased here (key and bytes 4..) but compared
       with the stored name as is, and DefineName stores the raw key */
    if ((unsigned char)name[0] == 0xC2) {           /* quad */
        foldCase = 0xFF;
        for (i = 0; i < 4; i++)
            key.b[i] = i < len ? ToUpperASCII(name[i]) : 0;
    } else {
        foldCase = 0;
        for (i = 0; i < 4; i++)
            key.b[i] = i < len ? name[i] : 0;
    }
    *found = NULL;                                  /* BUG: before the NULL test below */
    err = errValue;
    HLock((Handle)table);
    entry = VData(&(*table)->hdr);
    count = ValueCount((APLValueHandle)table);
    for (i = 0; i < count; i++) {                   /* linear */
        if (key.l < entry->key)
            break;
        if (entry->key != key.l) {
            entry++;
            continue;
        }
        obj = entry->value;
        storedLen = GetHandleSize((*obj)->name);
        if (!(len == storedLen && len <= 4)) {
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
                if (ch != stored) {
                    cmp = ch < stored ? -1 : 1;
                    break;
                }
            }
            if (cmp == 0 && len < storedLen)
                cmp = -1;
            if (cmp == -1)
                break;
            if (cmp == 1) {
                entry++;
                continue;
            }
        }
        err = ((*obj)->flags2 & vf2NoValue) ? errValue : errNone;
        if (found != NULL)
            *found = entry->value;
        break;
    }
    HUnlock((Handle)table);
    if (index != NULL)
        *index = i;
    return err;
}

/* Dynamic-scope lookup of name. context 0 = the current workspace: the
   functions on the exec stack from the top, then the global table; a
   function: its locals, then the global table; a symbol table: just that. ($51AB0) */
APLError LookupName(HandleVectorHandle context, char *name, long len, APLValueHandle *found, SymbolTableHandle *table, long *index)
{
    ExecStackHandle stack;
    struct ExecItem *frame;
    APLValueHandle hit;
    SymbolTableHandle tbl = NULL;   /* set on every path that reads it */
    long depth, idx;
    APLError err;

    if (context == NULL)
        context = (HandleVectorHandle)CurTask.wsRoot;
    switch ((*context)->hdr.type) {
    case tWorkspace:
        stack = (ExecStackHandle)(*context)->items[1];
        HLock((Handle)stack);
        depth = ValueCount((APLValueHandle)stack);
        /* unchecked: index -1 when the stack is empty, but then the loop doesn't run */
        ElementPtr(&(*stack)->hdr, (void **)&frame, depth - 1);
        err = errValue;
        hit = NULL;
        while (depth-- != 0) {
            if (frame->code != ecCallPending) {
                frame--;
                continue;
            }
            /* BUG: every ecCallPending item is a scope, also the one for a
               dyadic function whose left argument is still being evaluated;
               and a count-0 function (quad-EDIT) has no locals table at +$14 */
            hit = frame->handle;
            if ((*hit)->flags & vfHasChildren) {
                tbl = (*(FunctionHandle)hit)->locals;
                err = SymTabSearch(tbl, name, len, &hit, &idx);
                if (err == errNone)
                    break;
                if (err != errValue) {              /* dead: SymTabSearch gives only 0 or errValue */
                    HUnlock((Handle)stack);
                    return err;
                }
                if (hit != NULL)
                    break;
            }
            frame--;
            hit = NULL;
        }
        HUnlock((Handle)stack);
        if (err == errValue) {
            if (hit != NULL)
                break;
            tbl = (SymbolTableHandle)(*context)->items[0];
            err = SymTabSearch(tbl, name, len, &hit, &idx);
        }
        break;
    case tSymbolTable:
        tbl = (SymbolTableHandle)context;
        err = SymTabSearch(tbl, name, len, &hit, &idx);
        break;
    case tFunction:
        tbl = (SymbolTableHandle)(*context)->items[0];
        err = SymTabSearch(tbl, name, len, &hit, &idx);
        if (err != errValue || hit != NULL)
            break;
        tbl = (*CurTask.wsRoot)->symbols;
        err = SymTabSearch(tbl, name, len, &hit, &idx);
        break;
    default:
        return errNotInThisVersion;
    }
    if (found != NULL)
        *found = hit;
    if (index != NULL)
        *index = idx;
    if (table != NULL)
        *table = tbl;
    return err;
}

/* Bind value under its own name in the scope LookupName finds: replace the
   object there, or insert a new entry. ($51D26) */
APLError DefineName(SymbolTableHandle table, APLValueHandle value, SymbolTableHandle *tableOut, long *indexOut)
{
    union { unsigned long l; unsigned char b[4]; } key;
    Handle nameH;
    char *namePtr;
    long nameLen, idx, n, i;
    APLValueHandle existing;
    SymbolTableHandle tbl;
    struct SymEntry *entry;
    APLValue *newPtr, *oldPtr;
    APLError err;

    nameH = (*value)->name;
    HLock(nameH);
    namePtr = *nameH;
    nameLen = GetHandleSize(nameH);
    err = LookupName((HandleVectorHandle)table, namePtr, nameLen, &existing, &tbl, &idx);
    if (err != errNone && err != errValue)
        goto done;

    if (existing != NULL) {
        if (err != errNone) {
            /* the name has no value: the new object inherits the old one's attributes */
            newPtr = *value;
            oldPtr = *existing;
            newPtr->sysId = oldPtr->sysId;
            SetFlag(newPtr->flags, vfLocked, oldPtr->flags & vfLocked);
            SetFlag(newPtr->flags, vfHidden, oldPtr->flags & vfHidden);
            SetFlag(newPtr->flags, vfSystem, oldPtr->flags & vfSystem);
            SetFlag(newPtr->flags, vfFnResult, oldPtr->flags & vfFnResult);
            SetFlag(newPtr->flags, vfFnLeftArg, oldPtr->flags & vfFnLeftArg);
            SetFlag(newPtr->flags, vfFnRightArg, oldPtr->flags & vfFnRightArg);
            SetFlag(newPtr->flags2, 0x80, oldPtr->flags2 & 0x80);
            /* BUG: copy-paste: these four flags2 bits all take the old vfLocked bit */
            SetFlag(newPtr->flags2, vf2Trace, oldPtr->flags & vfLocked);
            SetFlag(newPtr->flags2, 0x10, oldPtr->flags & vfLocked);
            SetFlag(newPtr->flags2, vf2Stop, oldPtr->flags & vfLocked);
            SetFlag(newPtr->flags2, 0x04, oldPtr->flags & vfLocked);
        }
        HLock((Handle)tbl);
        if ((err = ElementPtr(&(*tbl)->hdr, (void **)&entry, idx)) != errNone) {
            HUnlock((Handle)tbl);
            goto done;
        }
        /* BUG: the old object is disposed unchecked: a locked or running
           function, a variable, a system name, or value itself */
        err = DisposeValue(existing);
    } else {
        /* BUG: the count goes up before the grow and SetValueCount's error is
           dropped, so a failed grow shifts entries past the end of the handle.
           A name found nowhere goes into the last table searched. */
        n = ++(*tbl)->count - 1;
        err = SetValueCount((APLValueHandle)tbl, n + 1);
        HLock((Handle)tbl);
        err = ElementPtr(&(*tbl)->hdr, (void **)&entry, idx);
        n -= idx;
        if (n > 0)
            BlockMove(entry, entry + 1, n * 8);
    }
    entry->value = value;
    /* BUG: the key is built from the raw name (SymTabSearch upper-cases quad names) */
    for (i = 0; i < 4; i++)
        key.b[i] = i < nameLen ? namePtr[i] : 0;
    entry->key = key.l;
    HUnlock((Handle)tbl);
    if (indexOut != NULL)
        *indexOut = idx;
    if (tableOut != NULL)
        *tableOut = tbl;
done:
    HUnlock(nameH);
    return err;
}

/* Remove the symbol-table entry for value's name (the object itself is kept). ($5203C) */
APLError RemoveName(SymbolTableHandle tableArg, APLValueHandle value, long unused)
{
    Handle nameH;
    APLValueHandle found;
    SymbolTableHandle table;
    struct SymEntry *entry;
    long index, count;
    APLError err;

    nameH = (*value)->name;
    HLock(nameH);
    err = LookupName((HandleVectorHandle)tableArg, *nameH, GetHandleSize(nameH), &found, &table, &index);
    HUnlock(nameH);
    if (err != errNone)                             /* also a name without a value */
        return err;
    HLock((Handle)table);
    index++;
    ElementPtr(&(*table)->hdr, (void **)&entry, index - 1);     /* unchecked */
    count = ValueCount((APLValueHandle)table);
    BlockMove(entry + 1, entry, (count - index) * 8);
    HUnlock((Handle)table);
    count--;
    err = SetValueCount((APLValueHandle)table, count);
    (*table)->count--;
    return err;
}
