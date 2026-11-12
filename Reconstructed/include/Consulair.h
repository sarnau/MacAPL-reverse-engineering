/* Consulair.h - what the MacAPL source took from Consulair Mac C 5.x.
 *
 * Built with Consulair Mac C, the source included the Consulair Toolbox and
 * SANE headers, where int is 32 bits and extended (the 80-bit SANE type) is
 * a native type that the compiler turns into Pack4 calls. To check the
 * reconstruction with a modern compiler (Retro68's m68k-apple-macos-gcc),
 * this header maps that environment onto Retro68's Multiverse.h:
 *  - extended is long double (12 bytes there, 10 in Consulair). Only the
 *    layout check (MACAPL_LAYOUT_CHECK) uses the 10-byte extended80, so that
 *    the struct offsets are right; it compiles no code.
 *  - The SANE library functions are declared with Consulair's names
 *    (sane.h): sqrt, log, rint, tint, power, ipower, randomx, ...
 */
#ifndef MACAPL_CONSULAIR_H
#define MACAPL_CONSULAIR_H

#include <Multiverse.h>

#ifdef MACAPL_LAYOUT_CHECK
typedef extended80 extended;
#else
typedef long double extended;
#endif

/* SANE (Consulair sane.h); arguments and results by value */
extern extended fabs(extended x);
extern extended remainder(extended x, extended y);
extern extended sqrt(extended x);
extern extended rint(extended x);
extern extended tint(extended x);          /* round toward zero: SANE's TruncX; Consulair's
                                               library calls it tint and has no trunc */
extern extended scalb(short n, extended x);
extern extended logb(extended x);
extern extended copysign(extended x, extended y);
extern extended log2(extended x);
extern extended log21(extended x);
extern extended log(extended x);
extern extended log1(extended x);
extern extended exp2(extended x);
extern extended exp21(extended x);
extern extended exp(extended x);
extern extended exp1(extended x);
extern extended power(extended x, extended y);
extern extended ipower(extended x, short i);  /* integer power: i is a 16-bit INTEGER. The source
                                                 passes a long; the XpwrI glue uses its low word */
extern extended tan(extended x);
extern extended sin(extended x);
extern extended cos(extended x);
extern extended atan(extended x);
extern extended randomx(extended *seed);
extern extended inf(void);
extern extended pi(void);

/* SANE decimal conversion (Consulair saneTypes.h) */
#define SIGDIGLEN 20
typedef struct decimal {
    char sign, unused;
    short exp;
    struct { unsigned char length, text[SIGDIGLEN], unused; } sig;
} decimal;
typedef struct decform {
    char style, unused;
    short digits;
} decform;
enum { FLOATDECIMAL = 0, FIXEDDECIMAL = 1 };
extern extended dec2num(decimal *d);
extern void num2dec(decform *f, extended x, decimal *d);
extern void str2dec(char *s, short *index, decimal *d, short *validPrefix);

/* Consulair library */
extern char *CtoPStr(char *s);              /* convert in place, returns s */
extern char *PtoCStr(char *s);
extern int CatchSignal(void);               /* setjmp-like: 0 now, the code passed to Signal later */
extern void Signal(int code);

#endif
