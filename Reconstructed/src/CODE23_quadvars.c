/* CODE 23 - the get and set hooks of the quad system variables.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * CallSystemName calls a _Get hook before a system variable's value is
 * read and a _Set hook after a new value has been assigned to it. The
 * variable keeps its own value object; a hook only refreshes it (⎕TS, ⎕WA,
 * ⎕SI ...) or checks it and copies it into the task record (⎕IO, ⎕PP ...).
 * Most hooks do nothing at all.
 */
#include "MacAPL.h"

/* read ⎕IO: the variable already holds the value. ($170000) */
APLError QuadIO_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕IO: an integer scalar 0 or 1. ($170010) */
APLError QuadIO_Set(APLValueHandle value)
{
    APLValueHandle conv;
    APLError err;

    if ((*value)->rank != 0)
        return errDomain;
    conv = value;
    if ((err = ObjToInteger(&conv)) != errNone)
        return err;
    /* BUG: checks and stores the number of the original value, not of the converted
       copy, so a float or boolean scalar is read as raw bytes */
    if (((APLScalar *)*value)->v.i < 0)
        return errDomain;
    if (((APLScalar *)*value)->v.i > 1)
        return errDomain;
    CurTask.quadIO = ((APLScalar *)*value)->v.i;
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

/* read ⎕TS: year month day hour minute second weekday, from Time. ($1700B2) */
APLError QuadTS_Get(APLValueHandle value)
{
    DateTimeRec dt;
    long i;

    SecondsToDate(Time, &dt);
    /* the 7 INTEGER fields of the DateTimeRec, widened, into the 7-element vector */
    for (i = 1; i < 8; i++)
        ((APLVector *)*value)->data.i[i - 1] = ((short *)&dt)[i - 1];
    return errNone;
}

/* assign ⎕TS: ignored. ($17010A) */
APLError QuadTS_Set(APLValueHandle value)
{
    return errNone;
}

/* read ⎕CT. ($17011A) */
APLError QuadCT_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕CT: a float scalar with 0 <= ct < 1. ($17012A) */
APLError QuadCT_Set(APLValueHandle value)
{
    APLScalar *p;
    extended ct;

    p = (APLScalar *)*value;
    if (p->hdr.type != tFloat)
        return errDomain;               /* so ⎕CT←0 (an integer) is a DOMAIN ERROR */
    if (p->hdr.rank != 0)
        return errDomain;
    ct = p->v.x;
    /* bcs, then blt: a NaN passes both tests and is accepted */
    if (ct < 0.0 || ct >= 1.0)
        return errDomain;
    CurTask.quadCT = ct;
    return errNone;
}

/* read ⎕DM. ($1701D6) */
APLError QuadDM_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕DM: ignored. ($1701E6) */
APLError QuadDM_Set(APLValueHandle value)
{
    return errNone;
}

/* read ⎕PP. ($1701F6) */
APLError QuadPP_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕PP: an integer scalar 4..19. ($170206) */
APLError QuadPP_Set(APLValueHandle value)
{
    APLValueHandle conv;
    APLError err;

    if ((*value)->rank != 0)
        return errDomain;
    conv = value;
    if ((err = ObjToInteger(&conv)) != errNone)
        return err;
    /* BUG: reads the original value, not the converted copy (see QuadIO_Set) */
    /* BUG: accepts 4..19 ($17024C, $170262); the manual says 3..19 */
    if (((APLScalar *)*value)->v.i < 4)
        return errDomain;
    if (((APLScalar *)*value)->v.i > 19)
        return errDomain;
    CurTask.quadPP = ((APLScalar *)*value)->v.i;
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

/* read ⎕UL: the number of open workspaces. ($1702AC) */
APLError QuadUL_Get(APLValueHandle value)
{
    ((APLScalar *)*value)->v.i = gOpenWSCount;
    return errNone;
}

/* assign ⎕UL: ignored. ($1702C8) */
APLError QuadUL_Set(APLValueHandle value)
{
    return errNone;
}

/* read ⎕WA: the free bytes in the application heap. ($1702D8) */
APLError QuadWA_Get(APLValueHandle value)
{
    ((APLScalar *)*value)->v.i = FreeMem();
    return errNone;
}

/* assign ⎕WA: ignored. ($1702F4) */
APLError QuadWA_Set(APLValueHandle value)
{
    return errNone;
}

/* read ⎕SI: one line per exec-stack item, top first: the APL-font quote-quad,
   execute or quad character for an input or execute item, and 'name [n]'
   (with ' *' when suspended) for each function call. ($170304)
   The pragmas only quiet the modern compiler about the uninitialized
   lineNo/linePos, which is the binary's bug. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
APLError QuadSI_Get(APLValueHandle value)
{
    Handle fnName;
    Str255 numStr;
    struct ExecItem item;
    long linePos, lineNo, depth;
    APLError err;

    if ((err = SetValueCount(value, 0)) != errNone)
        return err;
    VShape(*value)[0] = 0;
    depth = 0;
    do {
        numStr[1] = 0;
        if ((err = PeekExec(&item, depth++)) != errNone)
            break;
        switch (item.code) {
        case ecQuoteQuadInput:
            err = AppendData(value, "\xB2", 1);
            break;
        case ecExecute:
            err = AppendData(value, "\xB3", 1);
            break;
        case ecQuadInput:
            err = AppendData(value, "\xC2", 1);
            break;
        case ecCallPending:
            /* BUG: lineNo and linePos are uninitialized when no line item came
               before this call item ($1703F8); every AppendData result but the
               last is overwritten unchecked */
            fnName = (*item.handle)->name;
            HLock(fnName);
            err = AppendData(value, *fnName, GetHandleSize(fnName));
            HUnlock(fnName);
            err = AppendData(value, " [", 2);
            NumToString(lineNo, numStr);
            err = AppendData(value, numStr + 1, (signed char)numStr[0]);
            err = AppendData(value, "]", 1);
            if (linePos < 0)
                err = AppendData(value, " *", 2);
            err = AppendData(value, "\r", 1);
            break;
        default:
            /* a function line: remembered for the call item below it */
            if (item.code >= 0) {
                lineNo = item.code;
                linePos = item.pos.n;
            }
            break;
        }
    } while (err == errNone);
    /* running off the bottom of the exec stack ends the list (tested twice) */
    if (err == errInternalStack)
        err = errNone;
    if (err == errInternalStack)
        err = errNone;
    return err;
}
#pragma GCC diagnostic pop

/* assign ⎕SI: ignored. ($1704DA) */
APLError QuadSI_Set(APLValueHandle value)
{
    return errNone;
}

/* read ⎕: push a quad-input item; InterpStep reads and evaluates the input
   line into the emptied value. ($1704EA) */
APLError QuadQuad_Get(APLValueHandle value)
{
    APLError err;

    gCurItem.code = ecQuadInput;
    gCurItem.handle = value;
    gCurItem.b = 0;
    gCurItem.a = 1;
    if ((err = PushExec(&gCurItem)) != errNone)
        return err;
    err = SetValueCount(value, 0);
    VShape(*value)[0] = 0;
    CurTask.flags &= ~TF_LINE_PENDING;
    return err;
}

/* assign ⎕ (⎕←X): display X and end the line. The caller still owns X. ($17055A) */
APLError QuadQuad_Set(APLValueHandle value)
{
    APLError err;

    if ((err = PushValue(value)) != errNone)
        return err;
    err = DisplayValueLine();
    PopValue(&value);               /* result ignored */
    return err;
}

/* read ⍞: push a quote-quad input item for the emptied value. ($1705A6) */
APLError QuadQuoteQuad_Get(APLValueHandle value)
{
    APLError err;

    gCurItem.code = ecQuoteQuadInput;
    gCurItem.handle = value;
    gCurItem.b = 0;
    gCurItem.a = 1;
    if ((err = PushExec(&gCurItem)) != errNone)
        return err;
    err = SetValueCount(value, 0);
    VShape(*value)[0] = 0;
    return err;
}

/* assign ⍞ (⍞←X): display X without ending the line. ($170602) */
APLError QuadQuoteQuad_Set(APLValueHandle value)
{
    APLError err;

    if ((err = PushValue(value)) != errNone)
        return err;
    err = DisplayValue();
    PopValue(&value);
    return err;
}

/* read ⎕ALX. ($170640) */
APLError QuadALX_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕ALX: a character vector. ($170650) */
APLError QuadALX_Set(APLValueHandle value)
{
    if ((*value)->type != tChar)
        return errDomain;
    if ((*value)->rank != 1)
        return errDomain;
    return errNone;
}

/* read ⎕ELX. ($170688) */
APLError QuadELX_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕ELX: a character vector. ($170698) */
APLError QuadELX_Set(APLValueHandle value)
{
    if ((*value)->type != tChar)
        return errDomain;
    if ((*value)->rank != 1)
        return errDomain;
    return errNone;
}

/* read ⎕LX. ($1706D0) */
APLError QuadLX_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕LX: a character vector. ($1706E0) */
APLError QuadLX_Set(APLValueHandle value)
{
    if ((*value)->type != tChar)
        return errDomain;
    if ((*value)->rank != 1)
        return errDomain;
    return errNone;
}

/* read ⎕EN. ($170718) */
APLError QuadEN_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕EN: ignored. ($170728) */
APLError QuadEN_Set(APLValueHandle value)
{
    return errNone;
}

/* read system id $1D (no name in the table). ($170738) */
APLError QuadUnnamed1D_Get(APLValueHandle value)
{
    return errNone;
}

/* assign system id $1D: checks for an integer scalar 0..120 like ⎕PW, but
   stores it nowhere. ($170748) */
APLError QuadUnnamed1D_Set(APLValueHandle value)
{
    APLValueHandle conv;
    APLError err;

    if ((*value)->rank != 0)
        return errDomain;
    conv = value;
    if ((err = ObjToInteger(&conv)) != errNone)
        return err;
    /* BUG: reads the original value, not the converted copy (see QuadIO_Set) */
    if (((APLScalar *)*value)->v.i < 0)
        return errDomain;
    if (((APLScalar *)*value)->v.i > 120)
        return errDomain;
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

/* read ⎕LC: the line numbers of the function lines on the exec stack, top
   first. ($1707CE) */
APLError QuadLC_Get(APLValueHandle value)
{
    struct ExecItem item;
    long code, level;
    APLError err;

    if ((err = SetValueCount(value, 0)) != errNone)
        return err;
    VShape(*value)[0] = 0;
    level = 0;
    do {
        if ((err = PeekExec(&item, level++)) != errNone)
            break;
        if (item.code > 0) {
            code = item.code;
            if ((err = AppendData(value, &code, 4)) != errNone)
                return err;
        }
    } while (err == errNone);
    if (err == errInternalStack)
        err = errNone;
    return err;
}

/* assign ⎕LC: ignored. ($17087A) */
APLError QuadLC_Set(APLValueHandle value)
{
    return errNone;
}

/* read ⎕PR. ($17088A) */
APLError QuadPR_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕PR: a character scalar. ($17089A) */
APLError QuadPR_Set(APLValueHandle value)
{
    if ((*value)->type != tChar)
        return errDomain;
    if ((*value)->rank != 0)
        return errDomain;
    return errNone;
}

/* read ⎕PW. ($1708D0) */
APLError QuadPW_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕PW: an integer scalar 0..120. ($1708E0) */
APLError QuadPW_Set(APLValueHandle value)
{
    APLValueHandle conv;
    APLError err;

    if ((*value)->rank != 0)
        return errDomain;
    conv = value;
    if ((err = ObjToInteger(&conv)) != errNone)
        return err;
    /* BUG: reads the original value, not the converted copy ($170920), so ⎕PW←80.0
       reads the float's first bytes */
    /* BUG: accepts 0..120 ($17092A, $170938); the manual says 12..255 */
    if (((APLScalar *)*value)->v.i < 0)
        return errDomain;
    if (((APLScalar *)*value)->v.i > 120)
        return errDomain;
    CurTask.quadPW = ((APLScalar *)*value)->v.i;
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

/* read ⎕RL: the extended seed as an integer. ($170982) */
APLError QuadRL_Get(APLValueHandle value)
{
    extended rlX;
    long rl;

    rlX = CurTask.quadRL;
    rl = (long)rlX;                 /* _X2L: rounds to nearest */
    ((APLScalar *)*value)->v.i = rl;
    return errNone;
}

/* assign ⎕RL: any one-element integer value becomes the extended seed. ($1709CA) */
APLError QuadRL_Set(APLValueHandle value)
{
    extended seedX;
    long seed;
    APLValueHandle conv;
    APLError err;

    if (ValueCount(value) != 1)
        return errDomain;
    conv = value;
    if ((err = ObjToInteger(&conv)) != errNone)
        return err;
    /* BUG: reads the original value, not the converted copy (see QuadIO_Set) */
    /* BUG (new): the long at +$10 is the scalar's element only for a scalar; for a
       one-element vector or matrix it is shape[0] = 1, so ⎕RL←,5 sets the seed to 1
       ($170A14) */
    seed = ((APLScalar *)*value)->v.i;
    seedX = (extended)seed;
    CurTask.quadRL = seedX;
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

/* read ⎕SF. ($170A64) */
APLError QuadSF_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕SF: a character vector. ($170A74) */
APLError QuadSF_Set(APLValueHandle value)
{
    if ((*value)->type != tChar)
        return errDomain;
    if ((*value)->rank != 1)
        return errDomain;
    return errNone;
}

/* read ⎕VERSION: the three longs after the Pascal string in 'APLi' 0
   (2 11 31415). ($170AAC) */
APLError QuadVERSION_Get(APLValueHandle value)
{
    Handle res;
    unsigned char *p;
    long *version;

    res = GetResource('APLi', 0);   /* not checked */
    p = (unsigned char *)*res;
    version = (long *)(p + p[0] + 1);
    ((APLVector *)*value)->data.i[0] = version[0];
    ((APLVector *)*value)->data.i[1] = version[1];
    ((APLVector *)*value)->data.i[2] = version[2];
    ReleaseResource(res);
    return errNone;
}

/* assign ⎕VERSION: ignored. ($170B26) */
APLError QuadVERSION_Set(APLValueHandle value)
{
    return errNone;
}

/* read ⎕CLIPBOARD: the desk scrap's text as a character vector, or its PICT
   drawn into a picture bit matrix. ($170B36) */
APLError QuadCLIPBOARD_Get(APLValueHandle value)
{
    GrafPort offPort;
    BitMap *map;
    long rowBytes;
    long rows;                      /* also GetScrap's offset */

    switch (gClipboardState) {
    case csUnknown:
        if (GetScrap((Handle)gPrivScrap, 'PICT', &rows) > 0) {
            gClipboardState = csPicture;
            UnloadScrap();
            goto picture;
        }
        TEFromScrap();
        gClipboardState = csText;
        UnloadScrap();
        /* fall through */
    case csText:
        if ((*value)->type != tChar) {
            (*value)->type = tChar;
            (*value)->rank = 1;
        }
        /* BUG: SetHandleSize is not checked ($170BB8); when it fails the scrap is
           copied past the end of the handle */
        SetHandleSize((Handle)value, (short)(TEScrpLength + 0x14));
        VShape(*value)[0] = (unsigned short)TEScrpLength;
        HLock((Handle)value);
        HLock(TEScrpHandle);
        BlockMove(*TEScrpHandle, VData(*value), TEScrpLength);
        HUnlock(TEScrpHandle);
        break;
    case csPicture:
    picture:
        gScalarExtent = (short)((*gPrivScrap)->picFrame.right - (*gPrivScrap)->picFrame.left);
        rows = (short)((*gPrivScrap)->picFrame.bottom - (*gPrivScrap)->picFrame.top);
        rowBytes = (((unsigned long)gScalarExtent >> 4) + ((gScalarExtent & 15) != 0)) * 2;
        /* BUG: allocates rows x cols bytes for the bits instead of rows x rowBytes
           ($170C76-$170C90), and doesn't check SetHandleSize ($170C90) */
        SetHandleSize((Handle)value, rows * gScalarExtent + 0x18 + 0xE);
        (*value)->type = tPictureBits;
        (*value)->rank = 2;
        VShape(*value)[0] = rows;
        VShape(*value)[1] = gScalarExtent;
        HLock((Handle)value);
        map = (BitMap *)VData(*value);
        map->baseAddr = (Ptr)map + 14;
        map->rowBytes = rowBytes;
        map->bounds.top = 0;
        map->bounds.left = 0;
        map->bounds.right = gScalarExtent;
        map->bounds.bottom = rows;
        /* BUG: the bits are never erased, so pixels the picture doesn't paint keep
           whatever was in memory ($170C90-$170D60) */
        OpenPort(&offPort);
        SetPortBits(map);
        offPort.portRect = map->bounds;
        DrawPicture(gPrivScrap, &offPort.portRect);
        ClosePort(&offPort);
        break;
    }
    (*value)->size = GetHandleSize((Handle)value);
    HUnlock((Handle)value);
    return errNone;
}

/* assign ⎕CLIPBOARD: text goes to the TextEdit scrap, a picture or a boolean
   matrix becomes the private PICT scrap; the variable is then emptied. ($170D8E) */
APLError QuadCLIPBOARD_Set(APLValueHandle value)
{
    GrafPort offPort;
    APLError err;
    BitMap *bits;
    long len;
    Handle text;
    PicHandle pic;
    APLValueHandle original;

    switch ((*value)->type) {
    case tPict:
        pic = ((APLPictValue *)*value)->pic;
        if (pic != gPrivScrap) {
            HLock((Handle)pic);
            PtrToXHand(*pic, (Handle)gPrivScrap, GetHandleSize((Handle)pic));
            HUnlock((Handle)pic);
        }
        gClipboardState = csPicture;
        if (TEScrpLength != 0) {
            SetHandleSize(TEScrpHandle, 0);
            TEScrpLength = 0;
        }
        break;

    case tInt:
    case tFloat:
    case tByteBool:
        if ((*value)->rank != 2)
            return errRank;
        original = value;
        if ((err = ObjToPackedBool(&value)) != errNone)
            return err;
        goto drawBits;
    case tBits:
        if ((*value)->rank != 2)
            return errRank;
        /* fall through */
    case tPictureBits:
        original = NULL;
    drawBits:
        /* record the bit matrix as a picture: CopyBits into a port while a
           picture is open */
        OpenPort(&offPort);
        SetRectRgn(offPort.clipRgn, -16000, -16000, 16000, 16000);
        HLock((Handle)value);
        bits = (BitMap *)VData(*value);
        bits->baseAddr = (Ptr)bits + 14;
        if (gPrivScrap != NULL)
            DisposeHandle((Handle)gPrivScrap);
        gPrivScrap = OpenPicture(&bits->bounds);
        CopyBits(bits, &offPort.portBits, &bits->bounds, &bits->bounds, srcCopy, NULL);
        HUnlock((Handle)value);
        ClosePicture();
        ClosePort(&offPort);
        gClipboardState = csPicture;
        /* BUG: disposes the converted copy, which the code below then empties and
           writes through ($170F0E, $17101C-$171030): a use-after-free; the original
           value is never emptied */
        if (original != NULL)
            DisposeValue(value);
        if (TEScrpLength != 0) {
            SetHandleSize(TEScrpHandle, 0);
            TEScrpLength = 0;
        }
        break;

    case tChar:
        if ((*value)->rank > 1)
            return errRank;
        /* BUG: the old scrap is freed before the new one is allocated, so a WS FULL
           leaves TEScrpHandle dangling ($170F4C); for a scalar the "length" is the
           character itself in the high byte of +$10 ($170F54) */
        if (TEScrpHandle != NULL)
            DisposeHandle(TEScrpHandle);
        len = VShape(*value)[0];
        if ((text = NewHandle(len)) == NULL)
            return errWSFull;
        TEScrpHandle = text;
        TEScrpLength = (short)len;  /* BUG: only the low word; 32768 chars or more wrap ($170F78) */
        HLock(text);
        HLock((Handle)value);
        BlockMove(VData(*value), *text, len);
        HUnlock((Handle)value);
        HUnlock(text);
        gClipboardState = csText;
        if (gPrivScrap != NULL)
            SetHandleSize((Handle)gPrivScrap, 0);
        /* BUG: no break: text falls into the default case and always gives DOMAIN
           ERROR; the variable is never emptied nor the clipboard window redrawn
           ($170FC6-$170FE2) */
        /* fall through */
    default:
        return errDomain;
    }
    err = SetValueCount(value, 0);
    VShape(*value)[0] = 0;
    UpdateClipboardWindow();
    return err;
}

/* read ⎕PICT: does nothing, so it doesn't follow a dragged window. ($171040) */
APLError QuadPICT_Get(APLValueHandle value)
{
    return errNone;
}

/* assign ⎕PICT: 6 numbers, top left height width and two unused ones; moves
   (and, with both sizes non-zero, resizes) an open picture window. ($171050) */
APLError QuadPICT_Set(APLValueHandle value)
{
    APLValueHandle orig;
    long *elem;
    APLError err;

    if ((*value)->rank != 1)
        return errRank;
    if (VShape(*value)[0] != 6)
        return errLength;
    orig = value;
    if ((err = ObjToInteger(&value)) != errNone)
        return err;
    HLock((Handle)value);
    /* BUG: no range checks; each element is taken as its low word ($1710EC-$171174),
       and elements 5 and 6 are stored but never read */
    elem = (long *)VData(*value);
    CurTask.quadPICT.top = (short)elem[0];
    CurTask.quadPICT.left = (short)elem[1];
    CurTask.quadPICT.height = (short)elem[2];
    CurTask.quadPICT.width = (short)elem[3];
    CurTask.quadPICT.unused4 = (short)elem[4];
    CurTask.quadPICT.unused5 = (short)elem[5];
    if (gPictWindow != NULL) {
        MoveWindow(gPictWindow, CurTask.quadPICT.left, CurTask.quadPICT.top, false);
        if (CurTask.quadPICT.height != 0 && CurTask.quadPICT.width != 0) {
            /* BUG: negative sizes go straight to SizeWindow ($171202), and the
               current port is left set to the picture window ($171208) */
            SizeWindow(gPictWindow, CurTask.quadPICT.width, CurTask.quadPICT.height, false);
            SetPort(gPictWindow);
            InvalRect(&gPictWindow->portRect);
        }
    }
    HUnlock((Handle)value);
    if (orig != value)
        DisposeValue(value);
    return err;
}
