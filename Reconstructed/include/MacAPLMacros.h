/* MacAPLMacros.h - accessors the source uses everywhere (hand-written).
 *
 * A value is a handle to an APLValue header, followed by rank shape longs
 * and then the data. The binary computes the data offset with 8-bit
 * arithmetic, $10 + (byte)(rank << 2), so VData does the same (it wraps for
 * rank >= 64; see ANALYSIS.md).
 */
#ifndef MACAPL_MACROS_H
#define MACAPL_MACROS_H

#define VShape(p)   ((long *)((char *)(p) + 0x10))                                  /* shape[rank] */
#define VData(p)    ((void *)((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))) /* first element */
#define CurTask     (gTasks[gCurTask])                                               /* the running workspace */

#endif
