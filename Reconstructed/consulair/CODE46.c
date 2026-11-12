/* CODE 46 (the AppleTalk layer behind quad-PORTS) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 1366 bytes of the segment (code and the five
 * string literals), 1230 decided by the compiler and identical, 136 filled in by the
 * linker (57 fields: A5 offsets, jump-table calls, label displacements), consistent.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE46.c 46
 *
 * Same behaviour as src/CODE46_network.c. What the exact form showed:
 *  - the driver calls are Consulair's PBDefs.h macros, PBOpen(pb, 0) and
 *    PBControl(pb, 0) = pbCall(pb, 0, 0xA000/0xA004): pbCall is the CODE 1 library
 *    routine (jsr $72(A5)), extern short, so its result is ext.l'd into a long err;
 *  - one 48-byte parameter-block type serves every call, QuadPORTS_Get's lookup too
 *    (the frame has no 44-byte block: the 4 bytes past numGotten are the block's
 *    tail); the clr.w at +$1A before PBOpen is its csCode (src: ioVersNum and
 *    ioPermssn, the same 16 bits);
 *  - NetOpen has no 'kind': the parameter port itself is set to 1; there is an extra
 *    long local, never used (A6-$14), after err;
 *  - NetOpen's driver block and the GetString/BlockMove block are two nested blocks
 *    with their own locals (the adda.w #-$30/#-8,SP pairs): { pb } and { h, dst };
 *  - the outer switch has its bodies in the order default, 2/3/4, 1 (Consulair
 *    puts bodies in source order); case 1 ends with break, then gNetKind = port;
 *  - every 'if (err)' is a separate statement after 'err = f(...)' (an assignment
 *    inside the condition compiles to tst.l d0); likewise if (gNetKind) { err =
 *    NetClose(); if (err) return err; };
 *  - the BlockMove count is plain **h + 1 (byte add, sign-extended: the (signed char)
 *    of src/ is the compiler's char promotion; an explicit cast extends twice); the
 *    advance is dst += (unsigned char)(**h + 1); the tail is *dst++ = 1; *dst = '*';
 *  - QuadPORTS_Get's p is a plain char * (AppendData's count is *p, sign-extended);
 *  - QuadPORTS_Set has no parameter (no movem of D0 at entry, like NetClose);
 *  - the low-memory bytes: PortBUse is char (blt), SPConfig unsigned char (andi.w #$FF
 *    in the inner switch); the NBP calls and ATP_OpenSocket return short.
 * The declarations below are only what CODE 46 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle StringHandle;
typedef struct AddrBlock { short aNet; unsigned char aNode, aSocket; } AddrBlock;
typedef struct NamesTableEntry {
    Ptr qNext;
    AddrBlock nteAddress;               /* +$4 */
    char nteData[100];                  /* +$8 */
} NamesTableEntry;
typedef struct NetPB {                  /* 48 bytes */
    Ptr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    Ptr ioCompletion;
    short ioResult;                     /* +$10 */
    char *ioNamePtr;                    /* +$12 */
    short ioVRefNum;
    short ioRefNum;                     /* +$18 */
    short csCode;                       /* +$1A */
    union {                             /* +$1C */
        struct {
            char interval, count;
            Ptr ntQElPtr;               /* +$1E */
            char verifyFlag;            /* +$22 */
        } reg;
        struct {
            char unused[2];
            Ptr entityPtr;              /* +$1E */
        } rem;
        struct {
            unsigned char atpSocket;    /* +$1C */
            char unused;
            AddrBlock addrBlock;        /* +$1E */
        } skt;
        struct {
            char interval, count;
            Ptr entityPtr;              /* +$1E */
            Ptr retBuffPtr;             /* +$22 */
            short retBuffSize;          /* +$26 */
            short maxToGet;             /* +$28 */
            short numGotten;            /* +$2A */
        } look;
        char filler[20];
    } u;
} NetPB;
typedef struct APLValue {
    long size;
    char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
extern long gNetKind;
extern NamesTableEntry gNBPEntry;
extern short pbCall();
extern long AppendData();
extern long TextToCharMatrix();
#define PBOpen(pb, a)       pbCall(pb, a, 0xA000)
#define PBControl(pb, a)    pbCall(pb, a, 0xA004)
#define SPConfig (*(unsigned char *)0x1FB)
#define PortBUse (*(char *)0x291)

short NBP_RegisterName(interval, count, nte)
long interval;
long count;
char *nte;
{
    NetPB pb;

    pb.ioRefNum = -10;
    pb.csCode = 253;
    pb.u.reg.interval = interval;
    pb.u.reg.count = count;
    pb.u.reg.verifyFlag = 1;
    pb.u.reg.ntQElPtr = nte;
    return PBControl(&pb, 0);
}

short NBP_RemoveName(entityName)
char *entityName;
{
    NetPB pb;

    pb.ioRefNum = -10;
    pb.csCode = 252;
    pb.u.rem.entityPtr = entityName;
    return PBControl(&pb, 0);
}

short ATP_OpenSocket(socketOut)
unsigned char *socketOut;
{
    NetPB pb;

    pb.ioRefNum = -11;
    pb.csCode = 254;
    pb.u.skt.atpSocket = 0;
    pb.u.skt.addrBlock.aNet = 0;
    pb.u.skt.addrBlock.aNode = 0;
    pb.u.skt.addrBlock.aSocket = 0;
    *socketOut = PBControl(&pb, 0) ? 0 : pb.u.skt.atpSocket;
    return pb.ioResult;
}

short ATP_CloseSocket(socket)
long socket;
{
    NetPB pb;

    pb.ioRefNum = -11;
    pb.csCode = 250;
    pb.u.skt.atpSocket = socket;
    return PBControl(&pb, 0);
}

long NetClose();

long NetOpen(port)
long port;
{
    long err;
    long unused;

    if (port == 0)
        port = 1;
    if (gNetKind == port)
        return 0;
    if (gNetKind) {
        err = NetClose();
        if (err)
            return err;
    }
    switch (port) {
    default:
        return 12;
    case 2:
    case 3:
    case 4:
        return 17;
    case 1:
        if (PortBUse >= 0) {
            if ((PortBUse & 0x0F) != 1)
                return 34;
        } else
            switch (SPConfig & 0x0F) {
            case 0:
            case 1:
                break;
            default:
                return 34;
            }
        {
            NetPB pb;

            pb.ioNamePtr = "\p.MPP";
            pb.csCode = 0;
            err = PBOpen(&pb, 0);
            if (err)
                return 36;
            pb.ioNamePtr = "\p.ATP";
            err = PBOpen(&pb, 0);
            if (err)
                return 36;
        }
        gNBPEntry.nteAddress.aNet = 0;
        gNBPEntry.nteAddress.aNode = 0;
        err = ATP_OpenSocket(&gNBPEntry.nteAddress.aSocket);
        if (err)
            return 36;
        {
            StringHandle h;
            char *dst;

            h = (StringHandle)GetString(-16096);
            if (!h || !**h)
                h = (StringHandle)GetString(341);
            dst = &gNBPEntry.nteData[2];
            BlockMove(*h, dst, **h + 1);
            dst += (unsigned char)(**h + 1);
            ReleaseResource(h);
            h = (StringHandle)GetString(342);
            BlockMove(*h, dst, **h + 1);
            dst += (unsigned char)(**h + 1);
            ReleaseResource(h);
            *dst++ = 1;
            *dst = '*';
            err = NBP_RegisterName(2, 8, &gNBPEntry);
            if (err)
                return 36;
        }
        break;
    }
    gNetKind = port;
    return 0;
}

long NetClose()
{
    long err;

    if (!gNetKind)
        return 0;
    err = NBP_RemoveName(&gNBPEntry.nteData[2]);
    err = ATP_CloseSocket(gNBPEntry.nteAddress.aSocket);
    gNetKind = 0;
    return 0;
}

long QuadPORTS_Get(value)
APLValueHandle value;
{
    long err;
    long count;
    NetPB nbpPB;
    Ptr buf;
    char *p;

    err = NetOpen(0);
    if (err)
        return err;
    buf = (Ptr)NewPtr(0x400);
    nbpPB.ioRefNum = -10;
    nbpPB.csCode = 251;
    nbpPB.u.look.interval = 5;
    nbpPB.u.look.count = 3;
    nbpPB.u.look.entityPtr = "\001=\006MacAPL\001=";
    nbpPB.u.look.retBuffPtr = buf;
    nbpPB.u.look.retBuffSize = 0x400;
    nbpPB.u.look.maxToGet = 222;
    err = PBControl(&nbpPB, 0);
    if (err)
        return 36;
    count = nbpPB.u.look.numGotten;
    SetHandleSize(value, 0x14);
    (*value)->size = 0x14;
    (*value)->rank = 1;
    (*value)->shape[0] = 0;
    p = buf;
    while (count--) {
        p += 5;
        AppendData(value, p + 1, *p);
        p += (unsigned char)(*p + 1);
        p += (unsigned char)(*p + 1);
        if (p[1] != '*') {
            AppendData(value, "@", 1);
            AppendData(value, p + 1, *p);
        }
        p += (unsigned char)(*p + 1);
        if (count)
            AppendData(value, "\r", 1);
    }
    err = TextToCharMatrix(value);
    DisposPtr(buf);
    return err;
}

long QuadPORTS_Set()
{
    return 0;
}
