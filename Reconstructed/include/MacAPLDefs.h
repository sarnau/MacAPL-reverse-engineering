/* MacAPLDefs.h - constants and records shared by several segments (hand-written). */
#ifndef MACAPL_DEFS_H
#define MACAPL_DEFS_H

/* windowKind of MacAPL's windows (dialogs keep dialogKind) */
enum {
    kMacAPLSession = 128,           /* a workspace's session window */
    kMacAPLClipboard = 129,
    kMacAPLStateIndicator = 130,
    kMacAPLReference = 131,         /* the Reference text window */
    kMacAPLFunctionEditor = 132,
    kMacAPLVariableEditor = 133,
    kMacAPLPicture = 134
};

/* ALRT resources: the alerts MacAPL shows (Alert/CautionAlert ids). Tagged: Consulair
   skips an untagged enum without a word, defining none of its constants */
enum AlertID {
    kAlertAbout = 314,              /* About MacAPL: version, serial, licence (DITL 315) */
    kAlertSaveChanges = 326,        /* "Save ... before closing?": in the key file, not in MacAPL */
    kAlertDiscardEdits = 328,       /* Undo: close the editor without applying the changes */
    kAlertMessage = 337,            /* a message in ^0 (ShowErrorAlert) */
    kAlertCantEdit = 344,           /* "Can't edit this object - ^0" */
    kAlertNoPrinter = 348,          /* "Can't start printing": no printer driver file */
    kAlertCantDefine = 349,         /* "Can't define the function - ^0. Change line ^1" */
    kAlertBadUserName = 352         /* network name blank or too long; unused */
};

/* DLOG resources: MacAPL's dialogs (GetNewDialog ids) */
enum DialogID {
    kDialogEditObject = 331,        /* Edit Object...: choose or name an object */
    kDialogPrintObjects = 339,      /* Print Objects...: choose the objects */
    kDialogPrinting = 340,          /* "Printing in progress" (Pause, Continue, Cancel) */
    kDialogPageFormat = 342,        /* Page Format: listing options and heading */
    kDialogNoReference = 343,       /* "Can't locate the reference file" */
    kDialogCopyObjects = 345,       /* Copy Objects...: choose the objects to copy */
    kDialogCopyFrom = 346,          /* the prompt shown over Standard File for Copy Objects */
    kDialogObjectList = 347,        /* Erase, Lock or Hide Objects...: "Select the objects to ^0" */
    kDialogNetworkSetup = 350,      /* AppleTalk or serial port, user name; unused */
    kDialogNetworkMessage = 351     /* send a message to network users; unused */
};

/* EditRecord.flags */
enum {
    kEditZoomed = 0x40,
    kEditModified = 0x80
};

/* TaskRecord.inputQueue (type-ahead) and .outputBuffer (pending output):
   a handle with this header, the characters from +$10 to the end */
typedef struct CharQueue {
    long unused0;
    long count;                     /* characters not yet read */
    long writePos;
    long readPos;
    char data[1];                   /* plain char: GetInputChar sign-extends it */
} CharQueue;

/* File > Save As... and File > Save: in CODE 47, which comes with the "MacAPL Key" file */
extern APLError JT333(void);
extern APLError JT334(void);

#endif
