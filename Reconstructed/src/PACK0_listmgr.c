/* PACK 0 - the List Manager package, for Macs with the 64K ROM.
 *
 * A separate code resource, not a CODE segment: MacAPL carries it in its resource
 * fork so that its lists (the object lists of Edit Object, Print Objects and the
 * object dialogs) also work on a 64K-ROM Mac, whose System file may lack the
 * package. It is Apple's hand-written assembly List Manager of Inside Macintosh IV
 * (4542 bytes, version 4), not Consulair code: Pascal calling convention throughout,
 * every routine pops its own arguments. The 12-byte code-resource header (bra.s to
 * $0C, flags 0, 'PACK', id 0, version 4) has no C form. Reconstructed from
 * Extracted/MacAPL/raw/PACK/0.bin; the listing in disasm/PACK_0.s misreads the
 * dispatch table at $36 and the stub at $6A as instructions.
 *
 * Entry and dispatch ($0C-$34). Every List Manager call is `move.w #selector,-(sp);
 * _Pack0`, so the package is entered with the return address on top, the selector
 * word under it and the routine's own arguments under that. The entry code
 *   - finds its own handle (RecoverHandle of the code's first byte), keeps the
 *     master pointer's flags byte in D1 and HLocks itself;
 *   - pops the return address and the selector, and pushes the return address
 *     back, so the stack now looks as if the routine had been called directly;
 *   - indexes the word table at $36 by selector/2 (the selectors are multiples
 *     of 4) and jumps to $36 + offset, with A1 pointing at the exit stub $2C.
 * Every routine finally pops its arguments and jumps through A1. The stub at $2C
 * does RecoverHandle again and writes D1 back into the master pointer's flags
 * byte, an HSetState by hand (the 64K ROM has no HGetState/HSetState), so the
 * package is unlocked again if it was unlocked on entry. D1 survives the routine
 * because the shared prologue saves D1-D7/A1-A4. Nothing of this is C: the
 * dispatcher is not written as a function, the selector is not a C argument, the
 * per-routine argument pop (8 to 26 bytes, the `adda.w d0,sp` in the epilogue) is
 * what the `pascal` keyword gives each Pack0_ function, and the return through A1
 * is just the return of that function.
 *
 *   sel  routine                    sel  routine
 *   $00  LActivate      ($166)      $34  LFind          ($FC4)
 *   $04  LAddColumn     ($A36)      $38  LGetCell       ($10F8)
 *   $08  LAddRow        ($A2E)      $3C  LGetSelect     ($F36)
 *   $0C  LAddToCell     ($109A)     $40  LLastClick     ($E0)
 *   $10  LAutoScroll    ($1C6)      $44  LNew           ($84E)
 *   $14  LCellSize      ($6FC)      $48  LNextCell      ($F7C)
 *   $18  LClick         ($218)      $4C  LRect          ($C4C)
 *   $1C  LClrCell       ($1058)     $50  LScroll        ($CC6)
 *   $20  LDelColumn     ($B04)      $54  LSearch        ($112E)
 *   $24  LDelRow        ($AFC)      $58  LSetCell       ($1064)
 *   $28  LDispose       ($9E6)      $5C  LSetSelect     ($EF4)
 *   $2C  LDoDraw        ($82E)      $60  LSize          ($746)
 *   $30  LDraw          ($64E)      $64  LUpdate        ($DA6)
 * All 26 routines of Inside Macintosh IV exist. Retro68 calls LFind
 * `LGetCellDataLocation` and LDoDraw `LSetDrawingMode`.
 *
 * Shared prologue and epilogue ($6E/$82 and $98/$A0/$A4). A routine starts with
 * `bsr $6E`, which builds the common frame (link A6,#-$24), saves D1-D7/A1-A4,
 * loads A4 = the list handle (always the last argument, at 8(A6)), A3 = *A4 and
 * D7 = the long at $C(A6) (in most routines the Cell argument), pushes the list
 * handle's flags byte, HLocks the list, saves the current port at -4(A6) and sets
 * the port to list->port. ($6A is the same code without the link, for LNew, which
 * builds its frame itself.) The epilogue at $A0 reloads A4 from 8(A6), restores the
 * port, writes the flags byte back into the list's master pointer, restores the
 * registers, pops D0 bytes of arguments and jumps through A1. $A4 skips the reload
 * of A4 (LNew); $98 first patches the saved A1 to point at an `rts`, for the
 * package's internal Pascal routines (UpdateScrollBars, HiliteCell, ...), which are
 * called with `bsr` and have to return to their caller rather than to the exit
 * stub. Here these are EnterList/LockList and LeaveList, and the frame is the
 * ListFrame below. The frame slots are shared with the register-called helpers,
 * which in C take the ListFrame pointer.
 *
 * The definition procedure. LNew stores GetResource('LDEF', theProc) in
 * listDefProc. Each call ($6DC) does LoadResource and HLock on it and jumps to its
 * first byte with the Pascal arguments (message, select, rect, cell, dataOffset,
 * dataLen, list); afterwards ($6F2) it is HUnlocked again. lInitMsg is sent by LNew,
 * lCloseMsg by LDispose (both with the other arguments not meaningful), lDrawMsg by
 * LDraw, LUpdate and the cell-setting routines, and lHiliteMsg when a selection
 * changes. Drawing ($660) is clipped to the cell rectangle intersected with rView
 * and the old clip, and select is `selected && lActive`.
 *
 * The cell data. cells is a handle of all cells' bytes, back to back.
 * cellArray[] has one word per cell, rows times columns in row order, plus a final
 * entry: the low 15 bits are the cell's offset into cells (the next entry's offset
 * ends it) and bit 15 marks the cell as selected. maxIndex is the BYTE offset of the
 * final entry ((rows*cols)*2). Cell (v,h) is entry ((right-left)*v + h): the
 * package assumes dataBounds.topLeft is (0,0) for the index, while the range checks
 * use the real dataBounds. The helpers below keep the byte offsets, as the asm does.
 *
 * lReserved holds the package's private flags (below); listFlags bits 0 and 1 say
 * that there is a horizontal / vertical scroll bar and so autoscrolling that way.
 *
 * Toolbox calls are written with their Inside Macintosh names. Where the package
 * calls itself through the _Pack0 trap (LDraw, LRect, LScroll, LSetSelect, LUpdate,
 * ...) the Retro68 names are used, so the call goes through the trap again, nesting
 * the dispatcher, the list lock and the port save, exactly as in the binary.
 */
#include <Multiverse.h>

/* lReserved: the package's private flags */
enum {
    kPartialRow = 0x01,     /* the last visible row is only partly inside rView */
    kHasGrow    = 0x02,     /* LNew's hasGrow: leave room for a grow box */
    kPartialCol = 0x04,     /* the last visible column is only partly inside rView */
    kDrawOff    = 0x08      /* LDoDraw(false): no drawing at all */
};

/* listFlags, set by LNew for each scroll bar it makes */
enum { kHAutoScroll = 0x01, kVAutoScroll = 0x02 };

/* cellArray entries */
#define kSelected   0x8000
#define kOffsetMask 0x7FFF

/* the cellArray entry at a byte offset, as the asm addresses it ($56(A3,D3.W)) */
#define Entry(p, off)   (*(unsigned short *)((Ptr)(p)->cellArray + (short)(off)))

#define TopLeft(r)      (*(Point *)&(r).top)
#define BotRight(r)     (*(Point *)&(r).bottom)
#define SameCell(a, b)  ((a).v == (b).v && (a).h == (b).h)

typedef pascal void (*LDEFProc)(short lMessage, Boolean lSelect, Rect *lRect, Cell lCell,
                                short lDataOffset, short lDataLen, ListHandle lHandle);
typedef pascal short (*SearchProc)(Ptr aPtr, Ptr bPtr, short aLen, short bLen);

/* The common A6 frame of the shared prologue, plus A4/A3 and the pushed flags byte. */
typedef struct ListFrame {
    ListHandle h;           /* A4 */
    ListPtr    p;           /* A3, valid while the list is locked */
    Rect       extent;      /* -$24(A6): dataBounds, one longer for a partial row/column */
    Rect       work;        /* -$1C(A6): cell rectangle or new visible rectangle */
    short      index;       /* -$14(A6): byte offset of the cell's cellArray entry */
    short      dataLen;     /* -$10(A6) */
    short      dataOff;     /* -$0C(A6) */
    Boolean    inBounds;    /* -$08(A6) */
    GrafPtr    savedPort;   /* -$04(A6) */
    SignedByte savedState;  /* the list's flags byte, pushed by the prologue */
} ListFrame;

static Cell MakeCell(short v, short h)
{
    Cell c;

    c.v = v;
    c.h = h;
    return c;
}

/* The second half of the prologue ($82; LNew enters at $6A): lock the list, save
   the port and set the list's port. */
static void LockList(ListFrame *f)
{
    f->savedState = *(SignedByte *)f->h;
    HLock((Handle)f->h);
    GetPort(&f->savedPort);
    SetPort(f->p->port);
}

/* The shared prologue ($6E). A3 is read before the HLock, which does not move it. */
static void EnterList(ListFrame *f, ListHandle list)
{
    f->h = list;
    f->p = *list;
    LockList(f);
}

/* The shared epilogue ($A0, or $A4 with the handle already in A4; $98 for the
   internal routines). `list` is what the epilogue finds in 8(A6) (LNew: A4). */
static void LeaveList(ListFrame *f, ListHandle list)
{
    SetPort(f->savedPort);
    /* HSetState by hand. LDispose has set the argument to NIL first, so this byte
       goes to address 0 instead of into a freed master pointer. */
    *(volatile SignedByte *)list = f->savedState;
}

/* The range the visible rectangle may cover, in cells ($BA). */
static void GetScrollExtent(ListFrame *f)
{
    ListPtr p = f->p;

    f->extent = p->dataBounds;
    if (p->lReserved & kPartialCol)
        f->extent.right++;
    if (p->lReserved & kPartialRow)
        f->extent.bottom++;
}

/* ($E0) Not entered through the shared prologue: it copies lastClick into the
   result and returns with `rts` straight to the caller. */
pascal Cell Pack0_LLastClick(ListHandle lHandle)
{
    /* BUG (new, $EE): it returns past the exit stub, so the saved flags byte in D1 is
       never written back and the package stays locked after every LLastClick. */
    return (*lHandle)->lastClick;
}

/* Set one scroll bar's range and value ($124). `horiz` is D4 = 2, the hScroll half.
   With showAndHilite (the routine at $150, passed in A2) it is also shown and
   hilited first; the other caller passes the `rts` at $14E. */
static void AdjustOneBar(ListFrame *f, ControlHandle ctl, Boolean horiz, Boolean showAndHilite)
{
    ListPtr p = f->p;
    short min, max, value;

    if (ctl == NULL)
        return;
    if (horiz) {
        min = f->extent.left;
        value = p->visible.left;
        max = f->extent.right - p->visible.right + value;
    } else {
        min = f->extent.top;
        value = p->visible.top;
        max = f->extent.bottom - p->visible.bottom + value;
    }
    if (showAndHilite) {
        /* `sle d0` sets only D0's low byte, but the whole word is pushed: the high
           byte is whatever the previous trap left in D0. */
        if (p->lActive) {
            ShowControl(ctl);
            HiliteControl(ctl, max <= min ? 255 : 0);   /* nothing to scroll: inactive */
        } else
            HiliteControl(ctl, 255);                     /* not shown, only dimmed */
    }
    SetControlMinimum(ctl, min);
    SetControlMaximum(ctl, max);
    SetControlValue(ctl, value);
}

/* The common body of the two scroll-bar routines ($102); hScroll first. */
static void AdjustScrollBars(ListFrame *f, Boolean showAndHilite)
{
    if (!(f->p->lReserved & kDrawOff)) {
        GetScrollExtent(f);
        AdjustOneBar(f, f->p->hScroll, true, showAndHilite);
        AdjustOneBar(f, f->p->vScroll, false, showAndHilite);
    }
}

/* ($F0) An internal Pascal routine (own frame, exits through $98). */
static pascal void UpdateScrollBars(ListHandle list)
{
    ListFrame f;

    EnterList(&f, list);
    AdjustScrollBars(&f, true);
    LeaveList(&f, list);
}

/* ($FA) The same without ShowControl/HiliteControl; used by LScroll. */
static pascal void SetScrollBarValues(ListHandle list)
{
    ListFrame f;

    EnterList(&f, list);
    AdjustScrollBars(&f, false);
    LeaveList(&f, list);
}

/* Byte offset of a cell's cellArray entry ($102A): ((right-left)*v + h)*2, mulu
   and word arithmetic. */
static short CellIndex(ListPtr p, Cell c)
{
    unsigned short cols = p->dataBounds.right - p->dataBounds.left;

    return (short)(((unsigned short)(cols * (unsigned short)c.v) + c.h) << 1);
}

/* The cell of a cellArray byte offset ($103E): divu of offset/2 by the column count. */
static Cell IndexToCell(ListPtr p, short off)
{
    unsigned long n = (long)off;
    unsigned short cols;

    if (n == 0)
        return MakeCell(0, 0);
    n >>= 1;
    cols = p->dataBounds.right - p->dataBounds.left;
    return MakeCell((short)(n / cols), (short)(n % cols));
}

/* Offset and length of the cell at a byte offset ($1016) */
static void EntryRange(ListPtr p, short off, short *dataOff, short *dataLen)
{
    *dataOff = Entry(p, off) & kOffsetMask;
    *dataLen = (Entry(p, off + 2) & kOffsetMask) - *dataOff;
}

/* ($1002) Offset and length are 0 for a cell outside dataBounds, and the index is
   not computed. */
static Boolean LocateCell(ListPtr p, Cell c, short *index, short *dataOff, short *dataLen)
{
    Boolean in;

    *dataOff = 0;
    *dataLen = 0;
    in = PtInRect(c, &p->dataBounds);
    if (in) {
        *index = CellIndex(p, c);
        EntryRange(p, *index, dataOff, dataLen);
    }
    return in;
}

/* ($FE4) LocateCell into the frame. Saves all registers; its callers test the flags
   left by the final `move.b d4,-8(a6)`. For a cell outside dataBounds the index slot
   gets the caller's stale D3; here it is left as it was. */
static Boolean GetCellInfo(ListFrame *f, Cell c)
{
    short index = f->index;

    f->inBounds = LocateCell(f->p, c, &index, &f->dataOff, &f->dataLen);
    f->index = index;
    return f->inBounds;
}

/* Hide both scroll bars ($19C, $1A6 for each); hScroll first. */
static void HideScrollBars(ListFrame *f)
{
    if (f->p->hScroll != NULL)
        HideControl(f->p->hScroll);
    if (f->p->vScroll != NULL)
        HideControl(f->p->vScroll);
}

/* Force a scroll bar to be drawn ($1B0): clear contrlVis so ShowControl draws it. */
static void RedrawBar(ControlHandle ctl)
{
    ControlPtr c;

    if (ctl == NULL)
        return;
    c = *ctl;
    c->contrlVis = 0;
    ShowControl(ctl);
    ValidRect(&c->contrlRect);  /* BUG (new, $1BE): pointer taken before ShowControl,
                                   into an unlocked control */
}

/* Lock the definition procedure ($6DC). The asm passes the handle to HLock in A0,
   relying on LoadResource to leave A0 alone. */
static Boolean LockDefProc(ListPtr p, LDEFProc *proc)
{
    Handle def = p->listDefProc;

    if (def == NULL)
        return false;
    LoadResource(def);
    HLock(def);
    *proc = (LDEFProc)*def;
    return true;
}

/* ($6F2) */
static void UnlockDefProc(ListPtr p)
{
    /* BUG (new, $6F6): `movea.l` does not set the condition codes, so the `beq` meant
       to skip a NIL listDefProc tests the flags the definition procedure returned
       with. The handle is never NIL here (only called after the LDEF ran), but when
       those flags say "zero" the LDEF stays locked. Written as the intended test. */
    if (p->listDefProc != NULL)
        HUnlock(p->listDefProc);
}

/* Send a drawing message for one cell ($660; $65A with lDrawMsg, $646 with
   lHiliteMsg). Uses the caller's frame: the cell rectangle goes into f->work. */
static void DrawCellMsg(ListFrame *f, Cell c, short msg)
{
    ListPtr p = f->p;
    RgnHandle savedClip;
    LDEFProc def;

    if (p->lReserved & kDrawOff)
        return;
    if (!GetCellInfo(f, c))
        return;
    savedClip = NewRgn();
    GetClip(savedClip);
    LRect(&f->work, c, f->h);
    if (SectRect(&p->rView, &f->work, &f->work)) {
        /* clip to the visible part of the cell inside the old clip */
        ClipRect(&f->work);
        SectRgn(savedClip, p->port->clipRgn, p->port->clipRgn);
        if (LockDefProc(p, &def)) {
            def(msg, (Entry(p, f->index) & kSelected) ? p->lActive : 0, &f->work, c,
                f->dataOff, f->dataLen, f->h);
            UnlockDefProc(p);
        }
    }
    SetClip(savedClip);
    DisposeRgn(savedClip);
}

/* ($634) An internal Pascal routine: lHiliteMsg for a cell whose selection
   changed, only when the list is active. */
static pascal void HiliteCell(Cell c, ListHandle list)
{
    ListFrame f;

    EnterList(&f, list);
    if (f.p->lActive)
        DrawCellMsg(&f, c, lHiliteMsg);
    LeaveList(&f, list);
}

typedef void (*CellAction)(ListFrame *f, short index, void *ctx);

/* Call `action` for every selected entry ($E80). The routine is passed in A2 and the
   byte offset in D3; maxIndex is read once and the final entry is included. */
static void ForEachSelected(ListFrame *f, CellAction action, void *ctx)
{
    short index, last = f->p->maxIndex;

    for (index = 0; index <= last; index += 2)
        if (Entry(f->p, index) & kSelected)
            action(f, index, ctx);
}

/* LActivate's action ($EA0, $ED0): redraw a selected cell and validate it. */
static void RedrawSelected(ListFrame *f, short index, void *ctx)
{
    ListPtr p = f->p;
    Cell c;

    (void)ctx;
    if (p->lReserved & kDrawOff)
        return;
    c = IndexToCell(p, index);
    LDraw(c, f->h);
    LRect(&f->work, c, f->h);
    if (SectRect(&p->rView, &f->work, &f->work))
        ValidRect(&f->work);
}

/* LClick's action ($EE0, then $EEA): deselect a cell and unhilite it. */
static void DeselectCell(ListFrame *f, short index, void *ctx)
{
    (void)ctx;
    Entry(f->p, index) &= ~kSelected;
    HiliteCell(IndexToCell(f->p, index), f->h);
}

/* ($166) */
pascal void Pack0_LActivate(Boolean act, ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;

    EnterList(&f, lHandle);
    p = f.p;
    /* BUG (new, $16A): with drawing off the call is ignored entirely, so lActive is
       not updated either. */
    if (!(p->lReserved & kDrawOff)) {
        p->lActive = act;
        ForEachSelected(&f, RedrawSelected, NULL);
        if (p->lActive) {
            RedrawBar(p->hScroll);
            RedrawBar(p->vScroll);
        } else
            HideScrollBars(&f);
    }
    LeaveList(&f, lHandle);
}

/* ($1C6) */
pascal void Pack0_LAutoScroll(ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;
    Cell c;

    EnterList(&f, lHandle);
    p = f.p;
    c = TopLeft(p->dataBounds);
    if (LGetSelect(true, &c, lHandle) && !PtInRect(c, &p->visible))     /* $20A */
        LScroll(c.h - p->visible.left, c.v - p->visible.top, lHandle);
    LeaveList(&f, lHandle);
}

/* LClick's state. In the binary these are registers and reused argument slots. */
typedef struct ClickState {
    ListFrame f;
    unsigned char flags;    /* $E(A6), the high byte of pt.v: a working copy of selFlags */
    unsigned char sense;    /* $D(A6), the low byte of modifiers: $FF if the clicked
                               cell was not selected */
    Cell prev;              /* D7: the cell handled last */
    Cell anchor;            /* D6: the fixed corner of a range */
    Cell cur;               /* D3: the cell under the mouse */
    Rect oldRange;          /* 8 bytes reserved on the stack at $230 */
} ClickState;

typedef void (*TrackProc)(ClickState *s);

/* Plain clicks and lOnlyOne ($500, $508): deselect the previous cell, select the new
   one. On the first pass prev is ($8000,$8000), outside any list. */
static void SelectOnly(ClickState *s)
{
    LSetSelect(false, s->prev, s->f.h);
    s->prev = s->cur;
    LSetSelect(0xFF, s->cur, s->f.h);
}

/* GrowSelBounds' bounding box (D0 = topLeft, D1 = botRight) */
typedef struct { Point lo, hi; } SelBounds;

/* ($516) */
static void GrowSelBounds(ListFrame *f, short index, void *ctx)
{
    SelBounds *b = ctx;
    Cell c = IndexToCell(f->p, index);

    if (c.h < b->lo.h)
        b->lo.h = c.h;
    if (c.h > b->hi.h)
        b->hi.h = c.h;
    if (c.v < b->lo.v)
        b->lo.v = c.v;
    if (c.v > b->hi.v)
        b->hi.v = c.v;
}

/* Shift, command and extendDrag clicks ($534): set every cell of the rectangle from
   the anchor to the current cell, and clear the ones of the previous range that
   are no longer in it. */
static void SelectRange(ClickState *s)
{
    ListFrame *f = &s->f;
    Rect *range;
    short row, col, bottom, right;
    Boolean sel;

    Pt2Rect(s->anchor, s->cur, &f->work);
    f->work.bottom++;
    f->work.right++;
    range = &s->oldRange;
    if (s->flags & lNoRect) {
        s->anchor = s->cur;
        range = &f->work;
    }
    UnionRect(range, &f->work, range);
    /* both ends inclusive: the old range is a rectangle of corner cells, the new one
       already one longer */
    bottom = range->bottom;
    right = range->right;
    for (row = range->top; row <= bottom; row++)
        for (col = range->left; col <= right; col++) {
            sel = PtInRect(MakeCell(row, col), &f->work);
            if (!sel && ((s->flags & lNoRect) || (s->flags & lNoExtend)))
                continue;
            if (s->flags & lUseSense)
                sel &= s->sense;
            /* BUG? ($5A0): the row pushed is D1, not the loop's D5; D1 is whatever the
               ROM's PtInRect left in it. This is only right if PtInRect leaves the
               point's v coordinate in D1. Written as the row. */
            LSetSelect(sel, MakeCell(row, col), f->h);
        }
    s->oldRange = f->work;
    s->prev = s->cur;       /* `movem.l (sp)+,d7/a2` restores the saved D3 into D7 */
}

/* The scroll bar action procedure for the arrows and the gray area ($5C8). It runs
   inside TrackControl; LClick has put the list handle into the control's refCon. */
static pascal void ScrollAction(ControlHandle ctl, short part)
{
    ListHandle list = (ListHandle)(*ctl)->contrlRfCon;
    ListPtr p = *list;
    short k, amount = 1;

    k = part - inUpButton;
    if (k < 0)
        return;
    k -= 2;
    if (k >= 0) {           /* inPageUp, inPageDown: a page less one cell, at least 1 */
        if (k > 1)
            return;
        if (ctl == p->hScroll)
            amount = p->visible.right - p->visible.left - 1;
        else
            amount = p->visible.bottom - p->visible.top - 1;
        if (amount == 0)
            amount = 1;
    }
    if (!(k & 1))           /* inUpButton and inPageUp go back */
        amount = -amount;
    if (ctl == p->hScroll)
        LScroll(amount, 0, list);
    else
        LScroll(0, amount, list);
}

/* LClick in one of the list's scroll bars ($496) */
static void ClickScrollBar(ListFrame *f, ControlHandle ctl, short part, Point where)
{
    ListPtr p = f->p;
    short oldValue, delta;

    if (ctl != p->hScroll && ctl != p->vScroll)
        return;
    if (part > 128 && part < 254) {
        /* the thumb: scroll by the change of value. The action procedure is the long
           at MinusOne ($A06), i.e. -1: use the control's own contrlAction. */
        oldValue = GetControlValue(ctl);
        (void)TrackControl(ctl, where, (ControlActionUPP)LMGetMinusOne());
        delta = GetControlValue(ctl) - oldValue;
        if (delta == 0)
            return;
        if (ctl == p->hScroll)
            LScroll(delta, 0, f->h);
        else
            LScroll(0, delta, f->h);
    } else {
        SetControlReference(ctl, (long)f->h);   /* the refCon is overwritten for good */
        (void)TrackControl(ctl, where, ScrollAction);
    }
}

enum { kPlain, kToggle, kExtend };

/* ($218) */
pascal Boolean Pack0_LClick(Point pt, short modifiers, ListHandle lHandle)
{
    ClickState s;
    ListPtr p;
    ControlHandle ctl;
    short part, dh, dv, mode;
    Boolean dblClick = false;
    Boolean firstPass = true;   /* bit 15 of the modifiers argument, set at $224 */
    TrackProc track = NULL;     /* A2 */
    Point where, offset;        /* D5 */
    unsigned long now, elapsed;
    Rect slop;
    SelBounds b;

    EnterList(&s.f, lHandle);
    p = s.f.p;
    GetScrollExtent(&s.f);
    s.prev = MakeCell(-32768, -32768);
    where = pt;
    s.flags = p->selFlags;
    part = FindControl(where, p->port, &ctl);
    if (part != 0) {
        ClickScrollBar(&s.f, ctl, part, where);
        goto done;
    }
    if (!PtInRect(where, &p->rView))
        goto done;

    do {
        /* The asm calls lClikLoop with no result slot and tests the condition codes it
           returns with (`jsr (a0); beq`), so the routine must end with Z clear to go
           on, e.g. `moveq #1,d0; rts`. C can only call it as a function. */
        if (p->lClikLoop != NULL && !p->lClikLoop())
            break;

        /* the point, pinned into rView, right and bottom edge excluded */
        *(long *)&where = PinRect(&p->rView, where);
        if (where.h == p->rView.right)
            where.h--;
        if (where.v == p->rView.bottom)
            where.v--;

        /* autoscroll by one cell when the mouse is at an edge */
        dh = dv = 0;
        if (where.h <= p->rView.left && s.f.extent.left < p->visible.left
            && (p->listFlags & kHAutoScroll))
            dh = -1;
        if ((short)(where.h + 1) >= p->rView.right && s.f.extent.right > p->visible.right
            && (p->listFlags & kHAutoScroll))
            dh = 1;
        if (where.v <= p->rView.top && s.f.extent.top < p->visible.top
            && (p->listFlags & kVAutoScroll))
            dv = -1;
        if ((short)(where.v + 1) >= p->rView.bottom && s.f.extent.bottom > p->visible.bottom
            && (p->listFlags & kVAutoScroll))
            dv = 1;
        if (dh | dv)
            /* ($302: the extent's topLeft less one is computed into D3 and never used) */
            LScroll(dh, dv, lHandle);

        /* the cell under the point (unsigned divides) */
        offset = where;
        SubPt(TopLeft(p->rView), &offset);
        s.cur.v = (unsigned short)offset.v / (unsigned short)p->cellSize.v + p->visible.top;
        s.cur.h = (unsigned short)offset.h / (unsigned short)p->cellSize.h + p->visible.left;

        if (!SameCell(s.cur, s.prev)) {
            if (firstPass) {
                firstPass = false;
                dblClick = SameCell(s.cur, p->lastClick);
                p->lastClick = s.cur;
                /* BUG (new, $360): for a click below or right of the last cell the cell
                   is outside dataBounds and this reads past the end of cellArray. */
                s.sense = (Entry(p, CellIndex(p, s.cur)) & kSelected) ? 0 : 0xFF;
                /* a double click: same cell, already selected, within DoubleTime
                   ticks and within 3 pixels of the last click */
                now = TickCount();
                elapsed = now - p->clikTime;
                p->clikTime = now;
                dblClick &= ((long)elapsed <= LMGetDoubleTime()) & !s.sense;
                TopLeft(slop) = p->clikLoc;
                BotRight(slop) = p->clikLoc;
                InsetRect(&slop, -3, -3);
                dblClick &= PtInRect(where, &slop);
                p->clikLoc = where;

                /* the selection rule; s.flags gets the working bits */
                if (s.flags & lOnlyOne)
                    mode = kPlain;
                else if (modifiers & cmdKey) {
                    s.flags |= lUseSense;
                    mode = kToggle;
                } else if (modifiers & shiftKey)
                    mode = kExtend;
                else if (s.flags & lExtendDrag) {
                    s.flags |= lNoExtend;
                    if (!(s.flags & lNoRect))
                        mode = kExtend;
                    else {
                        s.flags &= ~lUseSense;
                        s.flags |= lNoDisjoint;
                        mode = kToggle;
                    }
                } else
                    mode = kPlain;

                if (mode == kToggle) {
                    /* cell by cell, never a rectangle */
                    s.flags |= lNoExtend | lNoRect;
                    s.anchor = s.cur;
                } else if (mode == kExtend) {
                    /* extend the bounding box of the selection from its far corner */
                    b.lo.v = b.lo.h = 0x7FFF;
                    b.hi.v = b.hi.h = (short)0x8000;
                    ForEachSelected(&s.f, GrowSelBounds, &b);
                    if ((b.hi.v == (short)0x8000 && b.hi.h == (short)0x8000)
                        || (s.flags & lNoExtend)) {
                        s.prev = s.cur;
                        b.lo = b.hi = s.cur;
                    }
                    TopLeft(s.oldRange) = b.lo;
                    BotRight(s.oldRange) = b.hi;
                    if (SameCell(s.cur, b.lo) || s.cur.h < b.lo.h || s.cur.v < b.lo.v)
                        s.anchor = b.hi;
                    else
                        s.anchor = b.lo;
                }

                if (mode == kPlain) {
                    track = SelectOnly;
                    /* BUG (new, possibly intended, $43A): the other cells are only
                       deselected if the clicked cell was not selected, so a plain
                       click on one cell of a multiple selection keeps the rest */
                    if (s.sense)
                        ForEachSelected(&s.f, DeselectCell, NULL);
                } else {
                    track = SelectRange;
                    if (s.flags & lNoDisjoint)
                        ForEachSelected(&s.f, DeselectCell, NULL);
                }
            }
            track(&s);      /* later passes: the routine chosen on the first one */
        }

        GetMouse(&where);
        p->mouseLoc = where;
    } while (StillDown());

done:
    LeaveList(&s.f, lHandle);
    return dblClick;
}

/* ($64E) */
pascal void Pack0_LDraw(Cell theCell, ListHandle lHandle)
{
    ListFrame f;

    EnterList(&f, lHandle);
    DrawCellMsg(&f, theCell, lDrawMsg);
    LeaveList(&f, lHandle);
}

/* visible.bottom (or .right) from rView and cellSize, and the partial-row (column)
   flag ($716; axis 0 is vertical, 2 horizontal) */
static void VisibleEnd(ListPtr p, Boolean horiz)
{
    unsigned short span, size, q, r;
    unsigned char bit = horiz ? kPartialCol : kPartialRow;

    if (horiz) {
        size = p->cellSize.h;
        span = p->rView.right - p->rView.left + size - 1;
    } else {
        size = p->cellSize.v;
        span = p->rView.bottom - p->rView.top + size - 1;
    }
    q = span / size;
    r = span % size;
    if (horiz)
        p->visible.right = q + p->visible.left;
    else
        p->visible.bottom = q + p->visible.top;
    p->lReserved &= ~bit;
    if ((unsigned short)(r + 1) != size)
        p->lReserved |= bit;
}

/* ($710) */
static void ComputeVisibleEnd(ListPtr p)
{
    VisibleEnd(p, false);
    VisibleEnd(p, true);
}

/* ($6FC) */
pascal void Pack0_LCellSize(Point cSize, ListHandle lHandle)
{
    ListFrame f;

    EnterList(&f, lHandle);
    f.p->cellSize = cSize;
    ComputeVisibleEnd(f.p);
    UpdateScrollBars(lHandle);
    LeaveList(&f, lHandle);
}

/* The scroll bar rectangle below (horiz) or to the right of rView ($9C8): 16
   pixels deep, overlapping the list's frame by one pixel. */
static void ScrollBarRect(Rect *r, Boolean horiz)
{
    short edge;

    if (horiz) {
        edge = r->bottom + 1;
        r->top = edge;
        r->bottom = edge + 14;
    } else {
        edge = r->right + 1;
        r->left = edge;
        r->right = edge + 14;
    }
    InsetRect(r, -1, -1);
}

/* ($7B4, $7C4) Before LSize: erase and invalidate the scroll bar strips of the old
   rView, each with the grow box corner, but only for a list with a grow box. */
static void EraseGrowAreas(ListFrame *f)
{
    Rect r;
    int i;

    if (!(f->p->lReserved & kHasGrow))
        return;
    for (i = 0; i < 2; i++) {
        r = f->p->rView;
        ScrollBarRect(&r, i == 0);
        if (i == 0)
            r.right += 16;
        else
            r.bottom += 16;
        EraseRect(&r);
        InvalRect(&r);
    }
}

/* ($7E6) After LSize: move and size a scroll bar to the new rView. Without the bar,
   its strip is erased if the list has a grow box. Either way the strip is
   validated. */
static void PlaceScrollBar(ListFrame *f, ControlHandle ctl, Boolean horiz)
{
    Rect r = f->p->rView;

    ScrollBarRect(&r, horiz);
    if (ctl == NULL) {
        if (f->p->lReserved & kHasGrow)
            EraseRect(&r);
    } else {
        HideControl(ctl);
        MoveControl(ctl, r.left, r.top);
        SizeControl(ctl, r.right - r.left, r.bottom - r.top);
        ShowControl(ctl);
    }
    ValidRect(&r);
}

/* Pin a point into a rectangle, both edges inclusive ($C92). An internal Pascal
   function without a frame. */
static pascal Point PinPoint(const Rect *r, Point pt)
{
    Point res = pt;

    if (pt.h < r->left)
        res.h = r->left;
    if (pt.h > r->right)
        res.h = r->right;
    if (pt.v < r->top)
        res.v = r->top;
    if (pt.v > r->bottom)
        res.v = r->bottom;
    return res;
}

/* Move f->work so that `corner` (one of its corners) lies in the extent ($D14) */
static void ClampCorner(ListFrame *f, Point *corner)
{
    Point pinned = PinPoint(&f->extent, *corner);

    if (!SameCell(pinned, *corner))
        OffsetRect(&f->work, pinned.h - corner->h, pinned.v - corner->v);
}

/* Clamp the proposed visible rectangle f->work into the scroll extent, bottom-right
   corner first so that top-left wins ($CF0). Returns true when it equals visible,
   i.e. nothing has to scroll: the callers branch on the Z flag of the final
   `tst.b`. */
static Boolean ClampVisible(ListFrame *f)
{
    GetScrollExtent(f);
    ClampCorner(f, &BotRight(f->work));
    ClampCorner(f, &TopLeft(f->work));
    return EqualRect(&f->work, &f->p->visible);
}

/* The pixel distance from f->work to visible ($D82); mulu, word results. */
static Point ScrollDelta(ListFrame *f)
{
    ListPtr p = f->p;
    Point d;

    d.h = (short)((unsigned short)(p->visible.left - f->work.left) * (unsigned short)p->cellSize.h);
    d.v = (short)((unsigned short)(p->visible.top - f->work.top) * (unsigned short)p->cellSize.v);
    return d;
}

/* Make f->work the visible rectangle, scrolling the bits ($D40). The asm starts
   with a `bne` that returns at once; both callers reach it with Z set (from
   ClampVisible's "changed" result or a `clr.w`), so it never fires. */
static void ScrollVisible(ListFrame *f, Boolean doUpdate)
{
    ListPtr p = f->p;
    RgnHandle rgn = NewRgn();
    Point d;

    if (!(p->lReserved & kDrawOff)) {
        d = ScrollDelta(f);
        ScrollRect(&p->rView, d.h, d.v, rgn);
    }
    p->visible = f->work;
    if (doUpdate)
        LUpdate(rgn, f->h);
    DisposeRgn(rgn);
}

/* ($746) */
pascal void Pack0_LSize(short listWidth, short listHeight, ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;
    Rect oldView;
    Point d;

    EnterList(&f, lHandle);
    p = f.p;
    EraseGrowAreas(&f);
    oldView = p->rView;
    p->rView.bottom = p->rView.top + listHeight;
    p->rView.right = p->rView.left + listWidth;
    ComputeVisibleEnd(p);
    PlaceScrollBar(&f, p->hScroll, true);
    PlaceScrollBar(&f, p->vScroll, false);
    f.work = p->visible;
    if (!ClampVisible(&f)) {
        /* the list has to scroll: everything is invalid except the old contents
           that ScrollRect will move into place */
        InvalRect(&p->rView);
        d = ScrollDelta(&f);
        OffsetRect(&oldView, d.h, d.v);
        (void)SectRect(&p->rView, &oldView, &oldView);  /* result ignored */
        ValidRect(&oldView);
        ScrollVisible(&f, false);
    }
    UpdateScrollBars(lHandle);
    LeaveList(&f, lHandle);
}

/* ($82E) */
pascal void Pack0_LDoDraw(Boolean drawIt, ListHandle lHandle)
{
    ListFrame f;

    EnterList(&f, lHandle);
    f.p->lReserved |= kDrawOff;
    if (drawIt) {
        f.p->lReserved &= ~kDrawOff;
        UpdateScrollBars(lHandle);
    }
    LeaveList(&f, lHandle);
}

/* A new scroll bar for LNew ($992): procID scrollBarProc, value, min and max 0,
   refCon 0, visible if drawIt. The empty title is the word at -$10(A6), cleared. */
static ControlHandle NewScrollBar(ListFrame *f, const Rect *rView, Boolean horiz,
                                  Boolean drawIt)
{
    Rect r = *rView;

    ScrollBarRect(&r, horiz);
    f->dataLen = 0;
    return NewControl(f->p->port, &r, (ConstStringPtr)&f->dataLen, drawIt, 0, 0, 0,
                      scrollBarProc, 0);
}

/* ($84E) Builds its own frame and locks the new list through $6A. */
pascal ListHandle Pack0_LNew(const Rect *rView, const Rect *dataBounds, Point cSize,
                             short theProc, WindowPtr theWindow, Boolean drawIt,
                             Boolean hasGrow, Boolean scrollHoriz, Boolean scrollVert)
{
    ListFrame f;
    ListPtr p;
    ListHandle result = NULL;
    unsigned long n;
    unsigned short height, width, cols;
    FontInfo fi;
    Handle cells;
    LDEFProc def;

    /* rows*cols with mulu, doubled with `lsl.w`: the high word of the product stays */
    n = (unsigned long)(unsigned short)(dataBounds->right - dataBounds->left)
        * (unsigned short)(dataBounds->bottom - dataBounds->top);
    n = (n & 0xFFFF0000UL) | (unsigned short)(n << 1);  /* BUG (new, $872): `lsl.w`, so
                                                       lists of 32K cells or more get
                                                       a wrong size and maxIndex */
    f.h = (ListHandle)NewHandleClear(n + 0x58);   /* the header and the final entry */
    /* BUG (new, $87E): no NIL check; a failed NewHandleClear writes through NIL */
    p = f.p = *f.h;
    p->port = theWindow;
    LockList(&f);
    p->dataBounds = *dataBounds;
    p->maxIndex = (short)n;
    p->rView = *rView;
    height = cSize.v;
    width = cSize.h;
    *(long *)&p->indent = 0;
    /* default cell size: one line of the window's font, and rView's width shared
       by the columns */
    GetFontInfo(&fi);
    if (height == 0)
        height = fi.ascent + fi.descent + fi.leading;
    if (width == 0) {
        width = rView->right - rView->left;
        cols = dataBounds->right - dataBounds->left;
        if (cols != 0)
            width = width / cols;
    }
    TopLeft(p->visible) = TopLeft(*dataBounds);
    LCellSize(MakeCell(height, width), f.h);
    p->lActive = true;
    LSetDrawingMode(drawIt, f.h);
    if (hasGrow)
        p->lReserved |= kHasGrow;
    if (scrollHoriz) {
        p->hScroll = NewScrollBar(&f, rView, true, drawIt);
        p->listFlags |= kHAutoScroll;
    }
    if (scrollVert) {
        p->vScroll = NewScrollBar(&f, rView, false, drawIt);
        p->listFlags |= kVAutoScroll;
    }
    UpdateScrollBars(f.h);
    *(long *)&p->lastClick = ~*(long *)&p->lastClick;  /* (-1,-1): no click yet */

    cells = NewHandleClear(0);
    if (cells != NULL) {
        p->cells = (DataHandle)cells;
        p->listDefProc = GetResource('LDEF', theProc);
        if (LockDefProc(p, &def)) {
            /* the asm pushes the message and leaves 14 bytes of stack garbage for the
               other arguments; C has to pass something */
            def(lInitMsg, 0, NULL, MakeCell(0, 0), 0, 0, f.h);
            UnlockDefProc(p);
        }
        result = f.h;
    }
    /* BUG (new, $956): if the cells handle cannot be made, NIL is returned and the
       list record is leaked; its scroll bars stay in the window until it closes */
    LeaveList(&f, f.h);
    return result;
}

/* ($9F4) */
static void DisposeList(ListFrame *f)
{
    ListPtr p = f->p;
    LDEFProc def;

    if (LockDefProc(p, &def)) {
        def(lCloseMsg, 0, NULL, MakeCell(0, 0), 0, 0, f->h);   /* all zeros */
        UnlockDefProc(p);
    }
    DisposeHandle((Handle)p->cells);
    if (p->hScroll != NULL)
        DisposeControl(p->hScroll);
    if (p->vScroll != NULL)
        DisposeControl(p->vScroll);
    DisposeHandle((Handle)f->h);
}

/* ($9E6) */
pascal void Pack0_LDispose(ListHandle lHandle)
{
    ListFrame f;

    EnterList(&f, lHandle);
    DisposeList(&f);
    /* `clr.l 8(a6)`: the epilogue's write of the saved flags byte then goes to
       address 0 instead of the freed master pointer */
    lHandle = NULL;
    LeaveList(&f, lHandle);
}

/* Grow or shrink the list record by `cells` cellArray entries ($ACE). Unlocked
   for SetHandleSize, locked again; A3 is reloaded. */
static void ResizeList(ListFrame *f, short cells)
{
    long size;

    HUnlock((Handle)f->h);
    size = GetHandleSize((Handle)f->h);
    /* BUG (new, $AD4): word arithmetic and `ext.l`: a list record over 32K gets a
       wrong size. The SetHandleSize result is not checked. */
    SetHandleSize((Handle)f->h, (short)((short)size + cells + cells));
    HLock((Handle)f->h);
    f->p = *f->h;
}

/* Move visible back to dataBounds' top-left ($AE2) */
static void HomeVisible(ListPtr p)
{
    OffsetRect(&p->visible, p->dataBounds.left - p->visible.left,
               p->dataBounds.top - p->visible.top);
}

/* dataBounds' sides along the axis rows/columns are added to, and across it */
static short *AxisStart(ListPtr p, Boolean rows) { return rows ? &p->dataBounds.top : &p->dataBounds.left; }
static short *AxisEnd(ListPtr p, Boolean rows)   { return rows ? &p->dataBounds.bottom : &p->dataBounds.right; }
static short *CrossStart(ListPtr p, Boolean rows) { return rows ? &p->dataBounds.left : &p->dataBounds.top; }
static short *CrossEnd(ListPtr p, Boolean rows)   { return rows ? &p->dataBounds.right : &p->dataBounds.bottom; }

/* The common tail of LAddRow/LAddColumn and LDelRow/LDelColumn ($BC8): clamp and
   scroll the visible rectangle, then erase and redraw everything from the first
   changed row (column) to the bottom right of rView. */
static void RedrawFrom(ListFrame *f, short where, Boolean rows)
{
    ListPtr p = f->p;
    RgnHandle rgn;

    if (p->lReserved & kDrawOff)
        return;
    f->work = p->visible;
    if (!ClampVisible(f))
        ScrollVisible(f, true);     /* `st d0` */
    TopLeft(f->work) = TopLeft(p->visible);
    if (rows) {
        if (where > f->work.top)
            f->work.top = where;
    } else {
        if (where > f->work.left)
            f->work.left = where;
    }
    LRect(&f->work, TopLeft(f->work), f->h);
    BotRight(f->work) = BotRight(p->rView);
    rgn = NewRgn();
    RectRgn(rgn, &f->work);
    EraseRgn(rgn);
    LUpdate(rgn, f->h);
    DisposeRgn(rgn);
    UpdateScrollBars(f->h);
}

/* LAddRow and LAddColumn ($A3C; D6 = 2 for rows, 0 for columns) */
static short AddCells(short count, short where, ListHandle list, Boolean rows)
{
    ListFrame f;
    ListPtr p;
    short end, cross, crossEnd, off, i;
    long bytes;
    unsigned short emptyAt;

    EnterList(&f, list);
    p = f.p;
    /* a position outside dataBounds means "at the end" */
    end = *AxisEnd(p, rows);
    if (where < *AxisStart(p, rows) || where > end)
        where = end;
    crossEnd = *CrossEnd(p, rows);
    cross = *CrossStart(p, rows);
    ResizeList(&f, (short)((unsigned short)(crossEnd - cross) * (unsigned short)count));
    p = f.p;
    *AxisEnd(p, rows) += count;

    /* For each cell across, open `count` empty entries at (where, cross) of the new
       layout. Each one gets the following entry's offset, so its data is empty. */
    for (; cross < crossEnd; cross++) {
        off = CellIndex(p, rows ? MakeCell(where, cross) : MakeCell(cross, where));
        bytes = (long)count * 2;
        BlockMove((Ptr)&Entry(p, off), (Ptr)&Entry(p, off) + bytes,
                  (short)(p->maxIndex + 2 - off));
        p->maxIndex += (short)bytes;
        i = count * 2;
        emptyAt = Entry(p, off + i) & ~kSelected;
        for (i -= 2; i >= 0; i -= 2)
            Entry(p, off + i) = emptyAt;
    }
    RedrawFrom(&f, where, rows);
    LeaveList(&f, list);
    return where;
}

/* ($A2E) */
pascal short Pack0_LAddRow(short count, short rowNum, ListHandle lHandle)
{
    return AddCells(count, rowNum, lHandle, true);
}

/* ($A36) */
pascal short Pack0_LAddColumn(short count, short colNum, ListHandle lHandle)
{
    return AddCells(count, colNum, lHandle, false);
}

/* Delete every cell ($C30): the record shrinks to the header and the final entry,
   the cells handle to nothing. The list stays locked, so A3 is kept. */
static void DeleteAllCells(ListFrame *f, Boolean rows)
{
    ListPtr p = f->p;

    SetHandleSize((Handle)f->h, 0x58);
    *AxisEnd(p, rows) = *AxisStart(p, rows);
    SetHandleSize((Handle)p->cells, 0);
    *(long *)&p->maxIndex = 0;      /* maxIndex and the final entry */
}

/* LDelRow and LDelColumn ($B0A; D6 = 2 for rows, 0 for columns) */
static void DeleteCells(short count, short where, ListHandle list, Boolean rows)
{
    ListFrame f;
    ListPtr p;
    short start, end, cross, crossStart, n, off, lastByte;
    SignedByte savedFlags;

    EnterList(&f, list);
    p = f.p;
    if (count < 0)
        goto done;
    if (count == 0) {
        where = 0;                  /* count 0: delete everything */
        goto deleteAll;
    }
    end = *AxisEnd(p, rows);
    start = *AxisStart(p, rows);
    if (where == start && count >= end - start)
        goto deleteAll;
    if (where < start || where >= end)
        goto done;
    if (where + count > end)
        count = end - where;

    /* Clear each cell's data (with drawing off, so LClrCell draws nothing) and remove
       its entry: `count` times at each (where, cross), from the last cross position
       back. The column count is the old one throughout. */
    savedFlags = p->lReserved;
    p->lReserved |= kDrawOff;
    crossStart = *CrossStart(p, rows);
    for (cross = *CrossEnd(p, rows) - 1; cross >= crossStart; cross--) {
        n = count;
        do {
            Cell c = rows ? MakeCell(where, cross) : MakeCell(cross, where);

            LClrCell(c, list);
            off = CellIndex(p, c);
            lastByte = p->maxIndex;
            p->maxIndex -= 2;
            BlockMove((Ptr)&Entry(p, off) + 2, (Ptr)&Entry(p, off), (short)(lastByte - off));
        } while (--n != 0);
    }
    p->lReserved = savedFlags;
    *AxisEnd(p, rows) -= count;
    ResizeList(&f, (short)((crossStart - *CrossEnd(p, rows)) * count));   /* muls */
    goto redraw;

deleteAll:
    DeleteAllCells(&f, rows);
    HomeVisible(p);
redraw:
    RedrawFrom(&f, where, rows);
done:
    LeaveList(&f, list);
}

/* ($AFC) */
pascal void Pack0_LDelRow(short count, short rowNum, ListHandle lHandle)
{
    DeleteCells(count, rowNum, lHandle, true);
}

/* ($B04) */
pascal void Pack0_LDelColumn(short count, short colNum, ListHandle lHandle)
{
    DeleteCells(count, colNum, lHandle, false);
}

/* ($C4C) Row and column relative to visible, word arithmetic. */
pascal void Pack0_LRect(Rect *cellRect, Cell theCell, ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;

    EnterList(&f, lHandle);
    p = f.p;
    TopLeft(*cellRect) = TopLeft(p->rView);
    cellRect->top += (theCell.v - p->visible.top) * p->cellSize.v;
    cellRect->bottom = cellRect->top + p->cellSize.v;
    /* BUG (new, $C72): a negative column skips the horizontal half, leaving left at
       rView.left and right as the caller had it; rows have no such test */
    if (theCell.h >= 0) {
        cellRect->left += (theCell.h - p->visible.left) * p->cellSize.h;
        cellRect->right = cellRect->left + p->cellSize.h;
    }
    LeaveList(&f, lHandle);
}

/* ($CC6) */
pascal void Pack0_LScroll(short dCols, short dRows, ListHandle lHandle)
{
    ListFrame f;

    EnterList(&f, lHandle);
    f.work = f.p->visible;
    OffsetRect(&f.work, dCols, dRows);
    if (!ClampVisible(&f)) {
        ScrollVisible(&f, true);
        SetScrollBarValues(lHandle);
    }
    LeaveList(&f, lHandle);
}

/* Does the rectangle meet the region? ($E14) An internal Pascal function with its own
   link. TRUE is returned as the byte $10 (`move.w #$1000`), not 1. */
static pascal Boolean RectMeetsRgn(const Rect *r, RgnHandle rgn)
{
    Boolean meets = false;
    RgnHandle tmp = NewRgn();

    RectRgn(tmp, r);
    SectRgn(tmp, rgn, tmp);
    if (!EmptyRgn(tmp))
        meets = 0x10;
    DisposeRgn(tmp);
    return meets;
}

/* Redraw a scroll bar that meets the update region ($E4E) */
static void RedrawBarInRgn(ListFrame *f, ControlHandle ctl, RgnHandle rgn)
{
    if (ctl == NULL || (f->p->lReserved & kDrawOff))
        return;
    /* BUG (new, $E5E): the rectangle is passed as a pointer into the unlocked control,
       and RectMeetsRgn calls NewRgn before reading it */
    if (RectMeetsRgn(&(*ctl)->contrlRect, rgn)) {
        (*ctl)->contrlVis = 0;
        ShowControl(ctl);
        ValidRect(&(*ctl)->contrlRect);
    }
}

/* ($DA6) Only cells in dataBounds are drawn; the rest of rView is not erased. */
pascal void Pack0_LUpdate(RgnHandle theRgn, ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;
    short row, col, bottom, right;
    Cell c;

    EnterList(&f, lHandle);
    p = f.p;
    bottom = p->visible.bottom;
    right = p->visible.right;
    for (row = p->visible.top; row < bottom; row++)
        for (col = p->visible.left; col < right; col++) {
            c = MakeCell(row, col);
            LRect(&f.work, c, lHandle);
            if (RectMeetsRgn(&f.work, theRgn))
                DrawCellMsg(&f, c, lDrawMsg);
        }
    if (!p->lActive)
        HideScrollBars(&f);
    else {
        UpdateScrollBars(lHandle);
        RedrawBarInRgn(&f, p->hScroll, theRgn);
        RedrawBarInRgn(&f, p->vScroll, theRgn);
    }
    LeaveList(&f, lHandle);
}

/* ($EF4) */
pascal void Pack0_LSetSelect(Boolean setIt, Cell theCell, ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;
    unsigned short *e;

    EnterList(&f, lHandle);
    p = f.p;
    if (!GetCellInfo(&f, theCell))
        goto done;
    /* BUG (new, $EFE): with lNoNilHilite an empty cell can't be deselected here either
       (LClick's deselect-all clears the bit directly, $EE0) */
    if ((p->selFlags & lNoNilHilite) && f.dataLen == 0)
        goto done;
    e = &Entry(p, CellIndex(p, theCell));
    if (!setIt) {
        if (!(*e & kSelected))
            goto done;
        *e &= ~kSelected;
    } else {
        if (*e & kSelected)
            goto done;
        *e |= kSelected;
    }
    if (!(p->lReserved & kDrawOff))
        HiliteCell(theCell, lHandle);
done:
    LeaveList(&f, lHandle);
}

/* ($F36) */
pascal Boolean Pack0_LGetSelect(Boolean next, Cell *theCell, ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;
    Boolean result = false;
    short index, last;

    EnterList(&f, lHandle);
    p = f.p;
    if (GetCellInfo(&f, *theCell)) {
        index = f.index;
        if (!next) {
            if (Entry(p, index) & kSelected)
                result = true;
        } else {
            /* from theCell on; the final entry is never looked at */
            last = p->maxIndex;
            do {
                if (Entry(p, index) & kSelected) {
                    *theCell = IndexToCell(p, index);
                    result = true;
                    break;
                }
                index += 2;
            } while (index != last);
        }
    }
    LeaveList(&f, lHandle);
    return result;
}

/* ($F7C) */
pascal Boolean Pack0_LNextCell(Boolean hNext, Boolean vNext, Cell *theCell, ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;
    Boolean result = false;
    Cell c;

    EnterList(&f, lHandle);
    p = f.p;
    c = *theCell;
    if (GetCellInfo(&f, c)) {
        if (hNext) {
            if (++c.h < p->dataBounds.right) {
                result = true;
                goto store;
            }
            c.h = p->dataBounds.left;
        }
        if (vNext) {
            if (++c.v < p->dataBounds.bottom)
                result = true;
        }
    }
store:
    /* also when there is no next cell: theCell then has h wrapped to left and/or
       v = dataBounds.bottom */
    *theCell = c;
    LeaveList(&f, lHandle);
    return result;
}

/* ($FC4) Retro68: LGetCellDataLocation. -1/-1 for a cell outside dataBounds. */
pascal void Pack0_LFind(short *offset, short *len, Cell theCell, ListHandle lHandle)
{
    ListFrame f;
    short index, dataOff, dataLen;

    EnterList(&f, lHandle);
    if (!LocateCell(f.p, theCell, &index, &dataOff, &dataLen)) {
        dataLen = -1;
        dataOff = -1;
    }
    *len = dataLen;
    *offset = dataOff;
    LeaveList(&f, lHandle);
}

/* Add delta to the offsets of all entries after the cell's, the final one included
   ($10DC). The add is to the whole word, selection bit and all. */
static void ShiftOffsets(ListFrame *f, short delta)
{
    unsigned short *e, *last;

    if (delta == 0)
        return;
    last = &Entry(f->p, f->p->maxIndex);
    for (e = &Entry(f->p, f->index + 2); e <= last; e++)
        *e += delta;
}

pascal void Pack0_LSetCell(Ptr dataPtr, short dataLen, Cell theCell, ListHandle lHandle);

/* ($1058) Not a call: it pops its return address, list and cell, pushes a NIL
   pointer and a 0 length under them and falls into LSetCell, which then pops 14
   bytes. */
pascal void Pack0_LClrCell(Cell theCell, ListHandle lHandle)
{
    Pack0_LSetCell(NULL, 0, theCell, lHandle);
}

/* ($1064) The Munger and offset shift are not checked for failure. */
pascal void Pack0_LSetCell(Ptr dataPtr, short dataLen, Cell theCell, ListHandle lHandle)
{
    ListFrame f;
    short oldLen;

    EnterList(&f, lHandle);
    if (GetCellInfo(&f, theCell)) {
        oldLen = f.dataLen;
        /* replace the old bytes; offsets and lengths zero-extended to longs */
        (void)Munger((Handle)f.p->cells, (unsigned short)f.dataOff, NULL, (unsigned short)oldLen,
                     dataPtr, (unsigned short)dataLen);
        ShiftOffsets(&f, dataLen - oldLen);
        DrawCellMsg(&f, theCell, lDrawMsg);
    }
    LeaveList(&f, lHandle);
}

/* ($109A) */
pascal void Pack0_LAddToCell(Ptr dataPtr, short dataLen, Cell theCell, ListHandle lHandle)
{
    ListFrame f;

    EnterList(&f, lHandle);
    if (GetCellInfo(&f, theCell) && dataLen != 0) {
        /* insert after the cell's bytes */
        (void)Munger((Handle)f.p->cells, (unsigned short)(f.dataOff + f.dataLen), NULL, 0,
                     dataPtr, (unsigned short)dataLen);
        ShiftOffsets(&f, dataLen);
        DrawCellMsg(&f, theCell, lDrawMsg);
    }
    LeaveList(&f, lHandle);
}

/* ($10F8) dataLen is not touched for a cell outside dataBounds. A negative *dataLen
   reaches BlockMove as a negative count. ($1114: two bytes of stack are reserved
   around the BlockMove for nothing.) */
pascal void Pack0_LGetCell(Ptr dataPtr, short *dataLen, Cell theCell, ListHandle lHandle)
{
    ListFrame f;
    short n;

    EnterList(&f, lHandle);
    if (GetCellInfo(&f, theCell)) {
        if (f.dataLen < *dataLen)
            *dataLen = f.dataLen;
        n = *dataLen;
        if (n != 0)
            BlockMove((Ptr)*f.p->cells + f.dataOff, dataPtr, n);
    }
    LeaveList(&f, lHandle);
}

/* ($112E) searchProc NIL means IUMagIDString; 0 from the comparison is a match.
   PACK 6 (the International Utilities, for IUMagIDString) and the cells are locked
   for the search and their flags bytes put back afterwards. */
pascal Boolean Pack0_LSearch(Ptr dataPtr, short dataLen, Ptr searchProc, Cell *theCell,
                             ListHandle lHandle)
{
    ListFrame f;
    ListPtr p;
    Boolean result = true;
    Cell c;
    Handle intl;
    SignedByte intlState, cellsState;
    short last, index, off, len, match;

    EnterList(&f, lHandle);
    p = f.p;
    c = *theCell;
    intl = GetResource('PACK', 6);
    /* BUG (new, $114A): no NIL check; without PACK 6 this reads and later writes
       address 0 */
    intlState = *(SignedByte *)intl;
    HLock(intl);
    cellsState = *(SignedByte *)p->cells;
    HLock((Handle)p->cells);
    last = p->maxIndex;
    index = CellIndex(p, c);        /* computed before the range check */
    if (GetCellInfo(&f, c)) {
        do {
            EntryRange(p, index, &off, &len);
            if (searchProc != NULL)
                match = ((SearchProc)searchProc)((Ptr)*p->cells + off, dataPtr, len, dataLen);
            else
                match = IUMagIDString((Ptr)*p->cells + off, dataPtr, len, dataLen);
            if (match == 0)
                goto found;
            index += 2;
        } while (index < last);
    }
    result = false;
found:
    /* also when nothing was found: then the cell after the last one (one row past
       the end), or for a start outside dataBounds the cell its index maps to */
    *theCell = IndexToCell(p, index);
    *(SignedByte *)p->cells = cellsState;
    *(SignedByte *)intl = intlState;
    LeaveList(&f, lHandle);
    return result;
}
