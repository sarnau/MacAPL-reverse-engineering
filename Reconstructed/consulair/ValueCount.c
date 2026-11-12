/* ValueCount (CODE 5, $50ECC) in the form Consulair Mac C 5.02 compiles into MacAPL's
 * exact bytes: all 219 bytes the compiler decides are identical, and the 23 the linker
 * fills in (jump targets, the LMULS/LDIVS calls, gElemSize's A5 offset) have MacAPL's shape.
 *
 *   python3 Converted/tools/macemu/consulair.py compare Reconstructed/consulair/ValueCount.c 5 ECC FBE
 *
 * What it took, compared with src/CODE05_values.c (same behaviour):
 *  - K&R parameters; p and n are register variables (A4 and D6 in MacAPL's code);
 *  - p is reused: p = VData(p), and for a picture p = **p;
 *  - n *= x and n /= x (n = n * x compiles to exg d6,d1 around the call instead);
 *  - gElemSize is plain char (Consulair's char is signed; it has no "signed");
 *  - no break after the default case (one jmp fewer).
 */
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct Picture { short picSize; Rect picFrame; } Picture;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
} APLValue, **APLValueHandle;
extern char gElemSize[16];
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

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
