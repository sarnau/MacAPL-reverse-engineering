/* CODE 46 - the AppleTalk layer behind quad-PORTS.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * MacAPL opens .MPP and .ATP, opens an ATP socket and registers the user
 * as <Chooser name>:MacAPL@* with NBP; quad-PORTS lists the MacAPL users
 * on the net. The driver calls go through Consulair's pbCall glue (a
 * synchronous PBOpen or PBControl).
 */
#include "MacAPL.h"


enum {
    mppRefNum = -10,                /* .MPP */
    atpRefNum = -11,                /* .ATP */
    csLookupName = 251,
    csRemoveName = 252,
    csRegisterName = 253,
    csOpenATPSkt = 254,
    csCloseATPSkt = 250
};

/* The .MPP/.ATP control block of Inside Macintosh II, which the Retro68
   interfaces lack: the CntrlParam header, then the fields of the call. (The
   binary's blocks are 48 bytes, 44 in QuadPORTS_Get.) */
typedef struct {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;                                 /* +$10 */
    StringPtr ioNamePtr;
    short ioVRefNum;
    short ioRefNum;                                 /* +$18 */
    short csCode;                                   /* +$1A */
    union {                                         /* +$1C */
        struct {
            unsigned char interval, count;
            Ptr ntQElPtr;                           /* +$1E */
            unsigned char verifyFlag;               /* +$22 */
        } registerName;
        struct {
            unsigned char interval, count;
            Ptr entityPtr;                          /* +$1E */
            Ptr retBuffPtr;                         /* +$22 */
            short retBuffSize;                      /* +$26 */
            short maxToGet;                         /* +$28 */
            short numGotten;                        /* +$2A */
        } lookupName;
        struct {
            unsigned char unused[2];
            Ptr entityPtr;                          /* +$1E */
        } removeName;
        struct {
            unsigned char atpSocket;                /* +$1C */
            unsigned char unused;
            AddrBlock addrBlock;                    /* +$1E */
        } openSkt;
    } u;
} NetPB;

/* NBP RegisterName of the names-table entry nte, with verification.
   ($2E0000) */
OSErr NBP_RegisterName(long interval, long count, unsigned char *nte)
{
    NetPB pb;

    pb.ioRefNum = mppRefNum;
    pb.csCode = csRegisterName;
    pb.u.registerName.interval = interval;
    pb.u.registerName.count = count;
    pb.u.registerName.verifyFlag = 1;
    pb.u.registerName.ntQElPtr = (Ptr)nte;
    return PBControlSync((ParmBlkPtr)&pb);
}

/* NBP RemoveName of an entity name. ($2E0044) */
OSErr NBP_RemoveName(unsigned char *entityName)
{
    NetPB pb;

    pb.ioRefNum = mppRefNum;
    pb.csCode = csRemoveName;
    pb.u.removeName.entityPtr = (Ptr)entityName;
    return PBControlSync((ParmBlkPtr)&pb);
}

/* Open a dynamic ATP socket; its number (0 on failure) goes to *socketOut.
   ($2E0076) */
OSErr ATP_OpenSocket(unsigned char *socketOut)
{
    NetPB pb;

    pb.ioRefNum = atpRefNum;
    pb.csCode = csOpenATPSkt;
    pb.u.openSkt.atpSocket = 0;             /* any socket */
    pb.u.openSkt.addrBlock.aNet = 0;        /* from anyone */
    pb.u.openSkt.addrBlock.aNode = 0;
    pb.u.openSkt.addrBlock.aSocket = 0;
    *socketOut = PBControlSync((ParmBlkPtr)&pb) != noErr ? 0 : pb.u.openSkt.atpSocket;
    return pb.ioResult;
}

/* ($2E00C8) */
OSErr ATP_CloseSocket(long socket)
{
    NetPB pb;

    pb.ioRefNum = atpRefNum;
    pb.csCode = csCloseATPSkt;
    pb.u.openSkt.atpSocket = socket;
    return PBControlSync((ParmBlkPtr)&pb);
}

/* Select the network kind port (0 means 1, AppleTalk): close the current
   one, then open the drivers, a socket and the NBP name. The serial kinds
   2..4 are not in this version. Every failure returns at once, leaving
   whatever was opened open. ($2E00FA) */
APLError NetOpen(long port)
{
    APLError err;
    long kind;

    kind = port;
    if (kind == 0)
        kind = 1;
    if (gNetKind == kind)
        return errNone;
    if (gNetKind != 0 && (err = NetClose()) != errNone)
        return err;

    switch (kind) {
    case 1: {
        ParamBlockRec pb;
        StringHandle h;
        unsigned char *dst;

        /* AppleTalk needs the printer port: free (bit 7) with no serial use
           configured, or already set to AppleTalk */
        if (PortBUse < 0) {
            switch (SPConfig & 0x0F) {
            case 0:
            case 1:
                break;
            default:
                return errNetNotAvailable;
            }
        } else if ((PortBUse & 0x0F) != 1)
            return errNetNotAvailable;

        pb.ioParam.ioNamePtr = (StringPtr)"\004.MPP";
        pb.ioParam.ioVersNum = 0;               /* (one clr.w for both) */
        pb.ioParam.ioPermssn = 0;
        if ((err = PBOpenSync(&pb)) != noErr)
            return errNetError;
        pb.ioParam.ioNamePtr = (StringPtr)"\004.ATP";
        if ((err = PBOpenSync(&pb)) != noErr)
            return errNetError;

        gNBPEntry.nteAddress.aNet = 0;
        gNBPEntry.nteAddress.aNode = 0;
        if ((err = ATP_OpenSocket(&gNBPEntry.nteAddress.aSocket)) != noErr)
            return errNetError;

        /* The entity: the Chooser name (STR -16096, or STR 341 "Anonymous"
           when there is none), STR 342 "MacAPL", and the zone "*".
           BUG: probably one byte late: it starts at entry + 10, where Inside
           Macintosh puts the entity tuple at + 9 */
        h = GetString(-16096);
        if (h == NULL || **h == 0)
            h = GetString(341);
        dst = (unsigned char *)gNBPEntry.nteData + 2;
        BlockMove(*h, dst, (signed char)(**h + 1));
        dst += (unsigned char)(**h + 1);
        ReleaseResource((Handle)h);
        h = GetString(342);
        BlockMove(*h, dst, (signed char)(**h + 1));
        dst += (unsigned char)(**h + 1);
        ReleaseResource((Handle)h);
        dst++;
        dst[-1] = 1;
        dst[0] = '*';
        if ((err = NBP_RegisterName(2, 8, (unsigned char *)&gNBPEntry)) != noErr)
            return errNetError;
        gNetKind = kind;
        return errNone;
    }
    case 2:
    case 3:
    case 4:
        return errNotInThisVersion;     /* modem or printer port */
    default:
        return errDomain;
    }
}

/* Remove the NBP name and close the socket (at Quit too); errors are
   ignored. ($2E034C) */
long NetClose(void)
{
    OSErr err;

    if (gNetKind == 0)
        return 0;
    err = NBP_RemoveName((unsigned char *)gNBPEntry.nteData + 2);
    err = ATP_CloseSocket(gNBPEntry.nteAddress.aSocket);
    (void)err;
    gNetKind = 0;
    return 0;
}

/* Read quad-PORTS: look up =:MacAPL@= and make the variable a character
   matrix, one line per user, "name" or "name@zone". ($2E038E) */
APLError QuadPORTS_Get(APLValueHandle value)
{
    unsigned char *p;
    Ptr buf;
    NetPB nbpPB;
    long count;
    APLError err;

    if ((err = NetOpen(0)) != errNone)
        return err;
    buf = NewPtr(0x400);                /* BUG: not checked */
    nbpPB.ioRefNum = mppRefNum;
    nbpPB.csCode = csLookupName;
    nbpPB.u.lookupName.interval = 5;
    nbpPB.u.lookupName.count = 3;
    nbpPB.u.lookupName.entityPtr = (Ptr)"\001=\006MacAPL\001=";
    nbpPB.u.lookupName.retBuffPtr = buf;
    nbpPB.u.lookupName.retBuffSize = 0x400;
    nbpPB.u.lookupName.maxToGet = 222;
    if ((err = PBControlSync((ParmBlkPtr)&nbpPB)) != noErr)
        return errNetError;             /* BUG: buf leaks */

    /* empty the variable to a char vector, then append the names */
    count = nbpPB.u.lookupName.numGotten;
    SetHandleSize((Handle)value, 0x14);
    (*value)->size = 0x14;
    (*value)->rank = 1;
    VShape(*value)[0] = 0;
    p = (unsigned char *)buf;
    while (count--) {
        /* each tuple: an AddrBlock, the enumerator, then three Pascal strings */
        p += 5;
        AppendData(value, p + 1, (signed char)*p);              /* object */
        p += (unsigned char)(*p + 1);                           /* type */
        p += (unsigned char)(*p + 1);                           /* zone */
        if (p[1] != '*') {
            AppendData(value, "@", 1);
            AppendData(value, p + 1, (signed char)*p);
        }
        p += (unsigned char)(*p + 1);
        if (count != 0)
            AppendData(value, "\015", 1);
    }
    err = TextToCharMatrix(value);
    DisposePtr(buf);
    return err;
}

/* Assigning quad-PORTS does nothing. The original declares no parameter
   (no movem of D0 at entry); value is here for the set hooks' type. ($2E052C) */
APLError QuadPORTS_Set(APLValueHandle value)
{
    return errNone;
}
