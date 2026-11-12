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
