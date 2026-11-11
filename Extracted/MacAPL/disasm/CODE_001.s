; CODE 1  (13980 bytes; first jump-table entry at A5+$0020, 45 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


; ----------------------------------------------------------------------
; Consulair Mac C library module QSTARTLIB_GLOBALS (Standard Library.Rel, 48 bytes)
; ----------------------------------------------------------------------

START:                        ; JT0
  000000  4e56ffdc             link.w   a6, #$ffdc
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  4eba002a             jsr      __GetGlobals(pc)
  00000C  200d                 move.l   a5, d0
  00000E  5980                 subq.l   #$4, d0
  000010  2f00                 move.l   d0, -(a7)
  000012  0480000000ca         subi.l   #$ca, d0
  000018  2b40fefc             move.l   d0, -$104(a5)
  00001C  a86e                 _InitGraf                                ; trap $A86E
  00001E  a8fe                 _InitFonts                               ; trap $A8FE
  000020  a912                 _InitWindows                             ; trap $A912
  000022  4eba00ea             jsr      CatchSignal(pc)
  000026  4a80                 tst.l    d0
  000028  6604                 bne.b    FINISH
  00002A  4eba0a3a             jsr      main(pc)

FINISH:
  00002E  a9f4                 _ExitToShell                             ; trap $A9F4

; ----------------------------------------------------------------------
; Consulair Mac C library module GLOBAL (Standard Library.Rel, 222 bytes)
; ----------------------------------------------------------------------

SEGSTART:
  000030  00000000             ori.b    #$0, d0

__GetGlobals:
  000034  42a7                 clr.l    -(a7)
  000036  2f3c434f4445         move.l   #$434f4445, -(a7)
  00003C  3f3c00ff             move.w   #$ff, -(a7)
  000040  a9a0                 _GetResource                             ; trap $A9A0
  000042  201f                 move.l   (a7)+, d0
  000044  670000c6             beq.w    NOTTHERE
  000048  2f00                 move.l   d0, -(a7)
  00004A  42a7                 clr.l    -(a7)
  00004C  2f3c434f4445         move.l   #$434f4445, -(a7)
  000052  3f3c0001             move.w   #$1, -(a7)
  000056  a9a0                 _GetResource                             ; trap $A9A0
  000058  41faffd6             lea.l    $30(pc), a0
  00005C  225f                 movea.l  (a7)+, a1
  00005E  2011                 move.l   (a1), d0
  000060  028000ffffff         andi.l   #$ffffff, d0
  000066  5880                 addq.l   #$4, d0
  000068  2080                 move.l   d0, (a0)
  00006A  205f                 movea.l  (a7)+, a0
  00006C  2848                 movea.l  a0, a4
  00006E  a025                 _GetHandleSize                           ; trap $A025
  000070  2800                 move.l   d0, d4
  000072  5d84                 subq.l   #$6, d4
  000074  a029                 _HLock                                   ; trap $A029
  000076  2050                 movea.l  (a0), a0
  000078  3218                 move.w   (a0)+, d1
  00007A  0241007f             andi.w   #$7f, d1
  00007E  3418                 move.w   (a0)+, d2
  000080  3618                 move.w   (a0)+, d3
  000082  48c2                 ext.l    d2
  000084  48c3                 ext.l    d3
  000086  264d                 movea.l  a5, a3
  000088  97c2                 suba.l   d2, a3
  00008A  97c3                 suba.l   d3, a3
  00008C  244d                 movea.l  a5, a2
  00008E  3e01                 move.w   d1, d7
  000090  0241000e             andi.w   #$e, d1
  000094  67000010             beq.w    loc_00A6
  000098  2003                 move.l   d3, d0
  00009A  a11e                 _NewPtr                                  ; trap $A11E
  00009C  665c                 bne.b    WRAPUP
  00009E  2648                 movea.l  a0, a3
  0000A0  2448                 movea.l  a0, a2
  0000A2  d5c2                 adda.l   d2, a2
  0000A4  d5c3                 adda.l   d3, a2

loc_00A6:
  0000A6  3003                 move.w   d3, d0
  0000A8  e248                 lsr.w    #$1, d0

loc_00AA:
  0000AA  5340                 subq.w   #$1, d0
  0000AC  6b04                 bmi.b    loc_00B2
  0000AE  425b                 clr.w    (a3)+
  0000B0  60f8                 bra.b    loc_00AA

loc_00B2:
  0000B2  2054                 movea.l  (a4), a0
  0000B4  5c48                 addq.w   #$6, a0

GLOBLOOP:
  0000B6  5184                 subq.l   #$8, d4
  0000B8  6b40                 bmi.b    WRAPUP
  0000BA  2018                 move.l   (a0)+, d0
  0000BC  2218                 move.l   (a0)+, d1
  0000BE  3a00                 move.w   d0, d5
  0000C0  4840                 swap     d0
  0000C2  e048                 lsr.w    #$8, d0
  0000C4  3c00                 move.w   d0, d6
  0000C6  e408                 lsr.b    #$2, d0
  0000C8  6700000e             beq.w    ABSVALUE
  0000CC  5300                 subq.b   #$1, d0
  0000CE  6724                 beq.b    A5ADDR
  0000D0  227aff5e             movea.l  $30(pc), a1
  0000D4  d3c1                 adda.l   d1, a1

A1VALUE:
  0000D6  2209                 move.l   a1, d1

ABSVALUE:
  0000D8  02460003             andi.w   #$3, d6
  0000DC  6710                 beq.b    STOREB
  0000DE  5346                 subq.w   #$1, d6
  0000E0  6706                 beq.b    STOREW
  0000E2  25815000             move.l   d1, (a2, d5.w)
  0000E6  60ce                 bra.b    GLOBLOOP

STOREW:
  0000E8  35815000             move.w   d1, (a2, d5.w)
  0000EC  60c8                 bra.b    GLOBLOOP

STOREB:
  0000EE  15815000             move.b   d1, (a2, d5.w)
  0000F2  60c2                 bra.b    GLOBLOOP

A5ADDR:
  0000F4  43f21000             lea.l    (a2, d1.w), a1
  0000F8  60dc                 bra.b    A1VALUE

WRAPUP:
  0000FA  2f0a                 move.l   a2, -(a7)
  0000FC  204c                 movea.l  a4, a0
  0000FE  a02a                 _HUnlock                                 ; trap $A02A
  000100  2f0c                 move.l   a4, -(a7)
  000102  a9a3                 _ReleaseResource                         ; trap $A9A3
  000104  245f                 movea.l  (a7)+, a2
  000106  224a                 movea.l  a2, a1
  000108  264a                 movea.l  a2, a3
  00010A  284a                 movea.l  a2, a4

NOTTHERE:
  00010C  4e75                 rts

; ----------------------------------------------------------------------
; Consulair Mac C library module SIGNALS (Standard Library.Rel, 34 bytes)
; ----------------------------------------------------------------------

CatchSignal:
  00010E  225f                 movea.l  (a7)+, a1
  000110  2d4ffff8             move.l   a7, -$8(a6)
  000114  2d49fffc             move.l   a1, -$4(a6)
  000118  4280                 clr.l    d0
  00011A  2040                 movea.l  d0, a0
  00011C  4ed1                 jmp      (a1)

Signal:                        ; JT27
FINDSTACK:
  00011E  4e5e                 unlk     a6

localSignal:
  000120  286efffc             movea.l  -$4(a6), a4
  000124  b9ce                 cmpa.l   a6, a4
  000126  67f6                 beq.b    Signal

GOTERRSTACK:
  000128  2e6efff8             movea.l  -$8(a6), a7
  00012C  2040                 movea.l  d0, a0
  00012E  4ed4                 jmp      (a4)

; ----------------------------------------------------------------------
; Consulair Mac C library module MATH (Standard Library.Rel, 174 bytes)
; ----------------------------------------------------------------------

LMULS:                        ; JT22
  000130  4a80                 tst.l    d0
  000132  6b08                 bmi.b    loc_013C
  000134  4a81                 tst.l    d1
  000136  6b000010             bmi.w    loc_0148
  00013A  600a                 bra.b    loc_0146

loc_013C:
  00013C  4a81                 tst.l    d1
  00013E  6c000010             bge.w    loc_0150
  000142  4480                 neg.l    d0
  000144  4481                 neg.l    d1

loc_0146:
  000146  600c                 bra.b    LMULU

loc_0148:
  000148  4481                 neg.l    d1

loc_014A:
  00014A  6108                 bsr.b    LMULU
  00014C  4481                 neg.l    d1
  00014E  4e75                 rts

loc_0150:
  000150  4480                 neg.l    d0
  000152  60f6                 bra.b    loc_014A

LMULU:                        ; JT25
  000154  2e01                 move.l   d1, d7
  000156  4847                 swap     d7
  000158  cec0                 mulu.w   d0, d7
  00015A  3f07                 move.w   d7, -(a7)
  00015C  2e00                 move.l   d0, d7
  00015E  4847                 swap     d7
  000160  cec1                 mulu.w   d1, d7
  000162  c2c0                 mulu.w   d0, d1
  000164  de5f                 add.w    (a7)+, d7
  000166  4847                 swap     d7
  000168  4247                 clr.w    d7
  00016A  d287                 add.l    d7, d1
  00016C  4e75                 rts

LDIVS:                        ; JT42
LMODS:
  00016E  4a80                 tst.l    d0
  000170  6b08                 bmi.b    loc_017A
  000172  4a81                 tst.l    d1
  000174  6b000010             bmi.w    loc_0186
  000178  600a                 bra.b    loc_0184

loc_017A:
  00017A  4a81                 tst.l    d1
  00017C  6c000012             bge.w    loc_0190
  000180  4480                 neg.l    d0
  000182  4481                 neg.l    d1

loc_0184:
  000184  600e                 bra.b    LDIVU

loc_0186:
  000186  4481                 neg.l    d1

loc_0188:
  000188  610a                 bsr.b    LDIVU
  00018A  4480                 neg.l    d0
  00018C  4481                 neg.l    d1
  00018E  4e75                 rts

loc_0190:
  000190  4480                 neg.l    d0
  000192  60f4                 bra.b    loc_0188

LDIVU:                        ; JT44
LMODU:
  000194  4a80                 tst.l    d0
  000196  6736                 beq.b    OVERFLOW
  000198  4247                 clr.w    d7

loc_019A:
  00019A  b280                 cmp.l    d0, d1
  00019C  650c                 bcs.b    loc_01AA
  00019E  5247                 addq.w   #$1, d7
  0001A0  4a80                 tst.l    d0
  0001A2  6b00000c             bmi.w    loc_01B0
  0001A6  e388                 lsl.l    #$1, d0
  0001A8  60f0                 bra.b    loc_019A

loc_01AA:
  0001AA  4a47                 tst.w    d7
  0001AC  672a                 beq.b    UNDERFLOW
  0001AE  e288                 lsr.l    #$1, d0

loc_01B0:
  0001B0  2f02                 move.l   d2, -(a7)
  0001B2  2401                 move.l   d1, d2
  0001B4  4281                 clr.l    d1

loc_01B6:
  0001B6  e389                 lsl.l    #$1, d1
  0001B8  b480                 cmp.l    d0, d2
  0001BA  6504                 bcs.b    loc_01C0
  0001BC  9480                 sub.l    d0, d2
  0001BE  5241                 addq.w   #$1, d1

loc_01C0:
  0001C0  5347                 subq.w   #$1, d7
  0001C2  6f04                 ble.b    loc_01C8
  0001C4  e288                 lsr.l    #$1, d0
  0001C6  60ee                 bra.b    loc_01B6

loc_01C8:
  0001C8  2002                 move.l   d2, d0
  0001CA  241f                 move.l   (a7)+, d2
  0001CC  4e75                 rts

OVERFLOW:
  0001CE  223c7fffffff         move.l   #$7fffffff, d1
  0001D4  4280                 clr.l    d0
  0001D6  4e75                 rts

UNDERFLOW:
  0001D8  2001                 move.l   d1, d0
  0001DA  4281                 clr.l    d1
  0001DC  4e75                 rts

; ----------------------------------------------------------------------
; Consulair Mac C library module BITFIELDS (Standard Library.Rel, 162 bytes)
; ----------------------------------------------------------------------

_GETBITS:
  0001DE  48e74080             movem.l  d1/a0, -(a7)
  0001E2  3e00                 move.w   d0, d7
  0001E4  e048                 lsr.w    #$8, d0
  0001E6  3200                 move.w   d0, d1
  0001E8  e648                 lsr.w    #$3, d0
  0001EA  d0c0                 adda.w   d0, a0
  0001EC  02410007             andi.w   #$7, d1
  0001F0  de01                 add.b    d1, d7
  0001F2  4280                 clr.l    d0
  0001F4  1018                 move.b   (a0)+, d0
  0001F6  c03b1018             and.b    $210(pc, d1.w), d0
  0001FA  6002                 bra.b    loc_01FE

loc_01FC:
  0001FC  1018                 move.b   (a0)+, d0

loc_01FE:
  0001FE  5107                 subq.b   #$8, d7
  000200  6f04                 ble.b    loc_0206
  000202  e188                 lsl.l    #$8, d0
  000204  60f6                 bra.b    loc_01FC

loc_0206:
  000206  4447                 neg.w    d7
  000208  eea8                 lsr.l    d7, d0
  00020A  4cdf0102             movem.l  (a7)+, d1/a0
  00020E  4e75                 rts

MASKTB:
  000210  ff7f                 dc.w     $ff7f
  000212  3f1f                 move.w   (a7)+, -(a7)
  000214  0f07                 btst.l   d7, d7
  000216  0301                 btst.l   d1, d1

_SETBITS:                        ; JT23
  000218  48e7fc80             movem.l  d0-d5/a0, -(a7)
  00021C  4282                 clr.l    d2
  00021E  3407                 move.w   d7, d2
  000220  e04a                 lsr.w    #$8, d2
  000222  4887                 ext.w    d7
  000224  2602                 move.l   d2, d3
  000226  d647                 add.w    d7, d3
  000228  3a07                 move.w   d7, d5
  00022A  02450007             andi.w   #$7, d5
  00022E  4281                 clr.l    d1
  000230  123b5046             move.b   $278(pc, d5.w), d1
  000234  3807                 move.w   d7, d4

loc_0236:
  000236  5144                 subq.w   #$8, d4
  000238  6f06                 ble.b    loc_0240
  00023A  e189                 lsl.l    #$8, d1
  00023C  4601                 not.b    d1
  00023E  60f6                 bra.b    loc_0236

loc_0240:
  000240  3803                 move.w   d3, d4
  000242  5144                 subq.w   #$8, d4
  000244  4444                 neg.w    d4
  000246  02440007             andi.w   #$7, d4
  00024A  6704                 beq.b    loc_0250
  00024C  e9a8                 lsl.l    d4, d0
  00024E  e9a9                 lsl.l    d4, d1

loc_0250:
  000250  c081                 and.l    d1, d0
  000252  4681                 not.l    d1
  000254  3803                 move.w   d3, d4
  000256  5344                 subq.w   #$1, d4
  000258  6d18                 blt.b    loc_0272
  00025A  e64c                 lsr.w    #$3, d4
  00025C  d0c4                 adda.w   d4, a0

loc_025E:
  00025E  1410                 move.b   (a0), d2
  000260  c401                 and.b    d1, d2
  000262  8400                 or.b     d0, d2
  000264  1082                 move.b   d2, (a0)
  000266  5143                 subq.w   #$8, d3
  000268  6f08                 ble.b    loc_0272
  00026A  5348                 subq.w   #$1, a0
  00026C  e088                 lsr.l    #$8, d0
  00026E  e089                 lsr.l    #$8, d1
  000270  60ec                 bra.b    loc_025E

loc_0272:
  000272  4cdf013f             movem.l  (a7)+, d0-d5/a0
  000276  4e75                 rts

MASKTB1:
  000278  ff01                 dc.w     $ff01
  00027A  0307                 btst.l   d1, d7
  00027C  0f1f                 btst.l   d7, (a7)+
  00027E  3f7f                 dc.w $3F7F

; ----------------------------------------------------------------------
; Consulair Mac C library module PASCALSTRINGS (Standard Library.Rel, 52 bytes)
; ----------------------------------------------------------------------

CtoPStr:                        ; JT14
  000280  2040                 movea.l  d0, a0

loc_0282:
  000282  4a18                 tst.b    (a0)+
  000284  66fc                 bne.b    loc_0282
  000286  2248                 movea.l  a0, a1
  000288  5348                 subq.w   #$1, a0
  00028A  9088                 sub.l    a0, d0
  00028C  6c0a                 bge.b    loc_0298
  00028E  4440                 neg.w    d0
  000290  3200                 move.w   d0, d1

loc_0292:
  000292  1320                 move.b   -(a0), -(a1)
  000294  5341                 subq.w   #$1, d1
  000296  6efa                 bgt.b    loc_0292

loc_0298:
  000298  1080                 move.b   d0, (a0)
  00029A  4e75                 rts

PtoCStr:                        ; JT6
  00029C  2040                 movea.l  d0, a0
  00029E  2240                 movea.l  d0, a1
  0002A0  4281                 clr.l    d1
  0002A2  1218                 move.b   (a0)+, d1
  0002A4  670a                 beq.b    loc_02B0
  0002A6  5341                 subq.w   #$1, d1

loc_02A8:
  0002A8  12d8                 move.b   (a0)+, (a1)+
  0002AA  51c9fffc             dbra     d1, loc_02A8
  0002AE  4211                 clr.b    (a1)

loc_02B0:
  0002B0  2040                 movea.l  d0, a0
  0002B2  4e75                 rts

; ----------------------------------------------------------------------
; Consulair Mac C library module PBCALLS (Standard Library.Rel, 30 bytes)
; ----------------------------------------------------------------------

pbCall:                        ; JT10
  0002B4  4a01                 tst.b    d1
  0002B6  6704                 beq.b    loc_02BC
  0002B8  00420400             ori.w    #$400, d2

loc_02BC:
  0002BC  41fa0010             lea.l    $2ce(pc), a0
  0002C0  3082                 move.w   d2, (a0)
  0002C2  2040                 movea.l  d0, a0
  0002C4  3003                 move.w   d3, d0
  0002C6  4e71                 nop
  0002C8  4e71                 nop
  0002CA  4e71                 nop
  0002CC  4e71                 nop
  0002CE  00004e75             ori.b    #$75, d0

; ----------------------------------------------------------------------
; Consulair Mac C library module FLOATTOSIGNED (Standard Library.Rel, 172 bytes)
; ----------------------------------------------------------------------

_CP2C:
  0002D2  3e3c300e             move.w   #$300e, d7
  0002D6  6006                 bra.b    X2CM

_CP2I:
  0002D8  3e3c300e             move.w   #$300e, d7
  0002DC  6008                 bra.b    X2IM

X2CM:
  0002DE  2f3c0000007f         move.l   #$7f, -(a7)
  0002E4  600e                 bra.b    X2L_COMMON

X2IM:
  0002E6  2f3c00007fff         move.l   #$7fff, -(a7)
  0002EC  6006                 bra.b    X2L_COMMON

_CP2L:
  0002EE  3e3c300e             move.w   #$300e, d7

X2LM:
  0002F2  42a7                 clr.l    -(a7)

X2L_COMMON:
  0002F4  4e56fff2             link.w   a6, #$fff2
  0002F8  2f08                 move.l   a0, -(a7)
  0002FA  486f0004             pea.l    $4(a7)
  0002FE  3f07                 move.w   d7, -(a7)
  000300  a9eb                 _Pack4                                   ; trap $A9EB
  000302  4857                 pea.l    (a7)

X2L_X:
  000304  2f17                 move.l   (a7), -(a7)
  000306  3f3c0016             move.w   #$16, -(a7)
  00030A  a9eb                 _Pack4                                   ; trap $A9EB  FOTTI.ext
  00030C  486efffc             pea.l    -$4(a6)
  000310  3f3c2810             move.w   #$2810, -(a7)
  000314  a9eb                 _Pack4                                   ; trap $A9EB  FOX2Z.comp
  000316  202efffc             move.l   -$4(a6), d0
  00031A  4e5e                 unlk     a6
  00031C  2e1f                 move.l   (a7)+, d7
  00031E  670a                 beq.b    loc_032A
  000320  b087                 cmp.l    d7, d0
  000322  6e0a                 bgt.b    loc_032E
  000324  4687                 not.l    d7
  000326  b087                 cmp.l    d7, d0
  000328  6d02                 blt.b    loc_032C

loc_032A:
  00032A  4e75                 rts

loc_032C:
  00032C  4687                 not.l    d7

loc_032E:
  00032E  5247                 addq.w   #$1, d7
  000330  2007                 move.l   d7, d0
  000332  3f3c0100             move.w   #$100, -(a7)
  000336  4857                 pea.l    (a7)
  000338  3f3c0001             move.w   #$1, -(a7)
  00033C  a9eb                 _Pack4                                   ; trap $A9EB  FOSETENV.ext
  00033E  548f                 addq.l   #$2, a7
  000340  4e75                 rts

_F2C:
  000342  3e3c100e             move.w   #$100e, d7
  000346  6096                 bra.b    X2CM

_F2I:
  000348  3e3c100e             move.w   #$100e, d7
  00034C  6098                 bra.b    X2IM

_F2L:
  00034E  3e3c100e             move.w   #$100e, d7
  000352  609e                 bra.b    X2LM

_D2C:
  000354  3e3c080e             move.w   #$80e, d7
  000358  6084                 bra.b    X2CM

_D2I:
  00035A  3e3c080e             move.w   #$80e, d7
  00035E  6086                 bra.b    X2IM

_D2L:
  000360  3e3c080e             move.w   #$80e, d7
  000364  608c                 bra.b    X2LM

_X2C:                        ; JT19
  000366  3e3c000e             move.w   #$e, d7
  00036A  6000ff72             bra.w    X2CM

_X2I:
  00036E  3e3c000e             move.w   #$e, d7
  000372  6000ff72             bra.w    X2IM

_X2L:                        ; JT29
  000376  3e3c000e             move.w   #$e, d7
  00037A  6000ff76             bra.w    X2LM

; ----------------------------------------------------------------------
; Consulair Mac C library module FLOATTOUNSIGNED (Standard Library.Rel, 102 bytes)
; ----------------------------------------------------------------------

FLOAT232:
  00037E  4f80                 chk.w    d0, d7
  000380  00003e3c             ori.b    #$3c, d0
  000384  300e                 move.w   a6, d0

X2U_COMMON:
  000386  4e56fff2             link.w   a6, #$fff2
  00038A  2f08                 move.l   a0, -(a7)
  00038C  486f0004             pea.l    $4(a7)
  000390  3f07                 move.w   d7, -(a7)
  000392  a9eb                 _Pack4                                   ; trap $A9EB

X2U_X:
  000394  4857                 pea.l    (a7)
  000396  3f3c0016             move.w   #$16, -(a7)
  00039A  a9eb                 _Pack4                                   ; trap $A9EB  FOTTI.ext
  00039C  487affe0             pea.l    $37e(pc)
  0003A0  486f0004             pea.l    $4(a7)
  0003A4  3f3c100c             move.w   #$100c, -(a7)
  0003A8  a9eb                 _Pack4                                   ; trap $A9EB  FOREM.sgl
  0003AA  0c57401e             cmpi.w   #$401e, (a7)
  0003AE  6604                 bne.b    loc_03B4
  0003B0  08d70007             bset.b   #$7, (a7)

loc_03B4:
  0003B4  4857                 pea.l    (a7)
  0003B6  486efffc             pea.l    -$4(a6)
  0003BA  3f3c2810             move.w   #$2810, -(a7)
  0003BE  a9eb                 _Pack4                                   ; trap $A9EB  FOX2Z.comp
  0003C0  202efffc             move.l   -$4(a6), d0
  0003C4  4e5e                 unlk     a6
  0003C6  4e75                 rts

_F2U:
  0003C8  3e3c100e             move.w   #$100e, d7
  0003CC  60b8                 bra.b    X2U_COMMON

_D2U:
  0003CE  3e3c080e             move.w   #$80e, d7
  0003D2  60b2                 bra.b    X2U_COMMON

_X2U:                        ; JT34
  0003D4  4e56fffc             link.w   a6, #$fffc
  0003D8  3f280008             move.w   $8(a0), -(a7)
  0003DC  2f280004             move.l   $4(a0), -(a7)
  0003E0  2f10                 move.l   (a0), -(a7)
  0003E2  60b0                 bra.b    X2U_X

; ----------------------------------------------------------------------
; Consulair Mac C library module FLOATTOBOOL (Standard Library.Rel, 44 bytes)
; ----------------------------------------------------------------------

FLOAT_ZERO:
  0003E4  00000000             ori.b    #$0, d0
  0003E8  00000000             ori.b    #$0, d0
  0003EC  00003e3c             ori.b    #$3c, d0
  0003F0  3008                 move.w   a0, d0

X2B_COMMON:
  0003F2  2f08                 move.l   a0, -(a7)
  0003F4  487affee             pea.l    $3e4(pc)
  0003F8  3f07                 move.w   d7, -(a7)
  0003FA  a9eb                 _Pack4                                   ; trap $A9EB
  0003FC  4e75                 rts

_F2B:
  0003FE  3e3c1008             move.w   #$1008, d7
  000402  60ee                 bra.b    X2B_COMMON

_D2B:
  000404  3e3c0808             move.w   #$808, d7
  000408  60e8                 bra.b    X2B_COMMON

_X2B:                        ; JT16
  00040A  3e3c0008             move.w   #$8, d7
  00040E  60e2                 bra.b    X2B_COMMON

; ----------------------------------------------------------------------
; Consulair Mac C library module SIGNEDTOFLOAT (Standard Library.Rel, 82 bytes)
; ----------------------------------------------------------------------

_C2CP:
  000410  4880                 ext.w    d0

_I2CP:
  000412  48c0                 ext.l    d0

_L2CP:
  000414  3e3c3010             move.w   #$3010, d7

_2Z_COMMON:
  000418  4e56fff2             link.w   a6, #$fff2
  00041C  2d40fffc             move.l   d0, -$4(a6)
  000420  486efffc             pea.l    -$4(a6)
  000424  486f0004             pea.l    $4(a7)
  000428  3f3c280e             move.w   #$280e, -(a7)
  00042C  a9eb                 _Pack4                                   ; trap $A9EB  FOZ2X.comp

__2Z_COMMON:
  00042E  4857                 pea.l    (a7)
  000430  2f08                 move.l   a0, -(a7)
  000432  3f07                 move.w   d7, -(a7)
  000434  a9eb                 _Pack4                                   ; trap $A9EB
  000436  4e5e                 unlk     a6
  000438  4e75                 rts

_C2F:
  00043A  4880                 ext.w    d0

_I2F:
  00043C  48c0                 ext.l    d0

_L2F:
  00043E  3e3c1010             move.w   #$1010, d7
  000442  60d4                 bra.b    _2Z_COMMON

_C2D:
  000444  4880                 ext.w    d0

_I2D:
  000446  48c0                 ext.l    d0

_L2D:
  000448  3e3c0810             move.w   #$810, d7
  00044C  60ca                 bra.b    _2Z_COMMON

_C2X:                        ; JT18
  00044E  4880                 ext.w    d0

_I2X:
  000450  48c0                 ext.l    d0

_L2X:                        ; JT5
  000452  2f00                 move.l   d0, -(a7)
  000454  4857                 pea.l    (a7)
  000456  2f08                 move.l   a0, -(a7)
  000458  3f3c280e             move.w   #$280e, -(a7)
  00045C  a9eb                 _Pack4                                   ; trap $A9EB  FOZ2X.comp
  00045E  588f                 addq.l   #$4, a7
  000460  4e75                 rts

; ----------------------------------------------------------------------
; Consulair Mac C library module FLOATTONEG (Standard Library.Rel, 36 bytes)
; ----------------------------------------------------------------------

_NEGCP:
  000462  3e3c300e             move.w   #$300e, d7

_NEG_COMMON:
  000466  2f08                 move.l   a0, -(a7)
  000468  2f09                 move.l   a1, -(a7)
  00046A  3f07                 move.w   d7, -(a7)
  00046C  a9eb                 _Pack4                                   ; trap $A9EB
  00046E  08510007             bchg.b   #$7, (a1)
  000472  4e75                 rts

_NEGD:
  000474  3e3c080e             move.w   #$80e, d7
  000478  60ec                 bra.b    _NEG_COMMON

_NEGF:
  00047A  3e3c100e             move.w   #$100e, d7
  00047E  60e6                 bra.b    _NEG_COMMON

_NEGX:                        ; JT15
  000480  3e3c000e             move.w   #$e, d7
  000484  60e0                 bra.b    _NEG_COMMON

; ----------------------------------------------------------------------
; Consulair Mac C library module STR2DEC (Standard Library.Rel, 26 bytes)
; ----------------------------------------------------------------------

str2dec:                        ; JT4
cstr2dec:
  000486  2f03                 move.l   d3, -(a7)
  000488  2f00                 move.l   d0, -(a7)
  00048A  2f01                 move.l   d1, -(a7)
  00048C  2f02                 move.l   d2, -(a7)
  00048E  2f03                 move.l   d3, -(a7)
  000490  4eba000e             jsr      sub_04A0(pc)
  000494  205f                 movea.l  (a7)+, a0
  000496  4240                 clr.w    d0
  000498  1010                 move.b   (a0), d0
  00049A  3080                 move.w   d0, (a0)
  00049C  4e75                 rts
  00049E  4e75                 rts

sub_04A0:
  0004A0  7201                 moveq    #$1, d1
  0004A2  e299                 ror.l    #$1, d1
  0004A4  6002                 bra.b    loc_04A8
  0004A6  7200                 moveq    #$0, d1

loc_04A8:
  0004A8  4e560000             link.w   a6, #$0
  0004AC  48e73f30             movem.l  d2-d7/a2-a3, -(a7)
  0004B0  4cee0070000c         movem.l  $c(a6), d4-d6
  0004B6  028600ffffff         andi.l   #$ffffff, d6
  0004BC  2046                 movea.l  d6, a0
  0004BE  2245                 movea.l  d5, a1
  0004C0  7c00                 moveq    #$0, d6
  0004C2  1c10                 move.b   (a0), d6
  0004C4  47f06000             lea.l    (a0, d6.w), a3
  0004C8  d0d1                 adda.w   (a1), a0
  0004CA  2c08                 move.l   a0, d6
  0004CC  2244                 movea.l  d4, a1
  0004CE  45e90004             lea.l    $4(a1), a2
  0004D2  2801                 move.l   d1, d4
  0004D4  06040030             addi.b   #$30, d4
  0004D8  7e39                 moveq    #$39, d7
  0004DA  7000                 moveq    #$0, d0
  0004DC  7200                 moveq    #$0, d1
  0004DE  7400                 moveq    #$0, d2
  0004E0  7600                 moveq    #$0, d3
  0004E2  7a00                 moveq    #$0, d5
  0004E4  42a90000             clr.l    $0(a1)
  0004E8  24bc054e3030         move.l   #$54e3030, (a2)
  0004EE  357c31310004         move.w   #$3131, $4(a2)

loc_04F4:
  0004F4  4eba0096             jsr      sub_058C(pc)
  0004F8  0c000020             cmpi.b   #$20, d0
  0004FC  67f6                 beq.b    loc_04F4
  0004FE  0c0000ca             cmpi.b   #$ca, d0
  000502  67f0                 beq.b    loc_04F4
  000504  0c000009             cmpi.b   #$9, d0
  000508  67ea                 beq.b    loc_04F4
  00050A  0c00002b             cmpi.b   #$2b, d0
  00050E  670a                 beq.b    loc_051A
  000510  0c00002d             cmpi.b   #$2d, d0
  000514  6608                 bne.b    loc_051E
  000516  52290000             addq.b   #$1, $0(a1)

loc_051A:
  00051A  4eba0070             jsr      sub_058C(pc)

loc_051E:
  00051E  0c000030             cmpi.b   #$30, d0
  000522  650e                 bcs.b    loc_0532
  000524  621e                 bhi.b    loc_0544
  000526  08c4000f             bset.b   #$f, d4
  00052A  7cff                 moveq    #$ff, d6
  00052C  4eba005e             jsr      sub_058C(pc)
  000530  60ec                 bra.b    loc_051E

loc_0532:
  000532  0c00002e             cmpi.b   #$2e, d0
  000536  6700007a             beq.w    loc_05B2
  00053A  4a44                 tst.w    d4
  00053C  6a0001c0             bpl.w    loc_06FE
  000540  4efa00f0             jmp      loc_0632(pc)

loc_0544:
  000544  0c000039             cmpi.b   #$39, d0
  000548  630a                 bls.b    loc_0554
  00054A  4a44                 tst.w    d4
  00054C  6a000140             bpl.w    loc_068E
  000550  4efa0090             jmp      loc_05E2(pc)

loc_0554:
  000554  7cff                 moveq    #$ff, d6

loc_0556:
  000556  4eba001c             jsr      sub_0574(pc)
  00055A  6506                 bcs.b    loc_0562
  00055C  0c000039             cmpi.b   #$39, d0
  000560  63f4                 bls.b    loc_0556

loc_0562:
  000562  0c00002e             cmpi.b   #$2e, d0
  000566  6600007a             bne.w    loc_05E2
  00056A  4eba0020             jsr      sub_058C(pc)
  00056E  650000c2             bcs.w    loc_0632
  000572  6068                 bra.b    loc_05DC

sub_0574:
  000574  0c020013             cmpi.b   #$13, d2
  000578  6d04                 blt.b    loc_057E
  00057A  6e0c                 bgt.b    loc_0588
  00057C  5201                 addq.b   #$1, d1

loc_057E:
  00057E  528a                 addq.l   #$1, a2
  000580  1480                 move.b   d0, (a2)
  000582  5202                 addq.b   #$1, d2
  000584  4efa0006             jmp      sub_058C(pc)

loc_0588:
  000588  8112                 or.b     d0, (a2)
  00058A  5241                 addq.w   #$1, d1

sub_058C:
  00058C  4a84                 tst.l    d4
  00058E  6a06                 bpl.b    loc_0596
  000590  1018                 move.b   (a0)+, d0
  000592  6710                 beq.b    loc_05A4
  000594  6006                 bra.b    loc_059C

loc_0596:
  000596  b7c8                 cmpa.l   a0, a3
  000598  6d08                 blt.b    loc_05A2
  00059A  1018                 move.b   (a0)+, d0

loc_059C:
  00059C  0c000030             cmpi.b   #$30, d0
  0005A0  4e75                 rts

loc_05A2:
  0005A2  5288                 addq.l   #$1, a0

loc_05A4:
  0005A4  08c40010             bset.b   #$10, d4
  0005A8  4a86                 tst.l    d6
  0005AA  6a000152             bpl.w    loc_06FE
  0005AE  4efa0082             jmp      loc_0632(pc)

loc_05B2:
  0005B2  61d8                 bsr.b    sub_058C
  0005B4  6712                 beq.b    loc_05C8
  0005B6  6500007a             bcs.w    loc_0632
  0005BA  0c000039             cmpi.b   #$39, d0
  0005BE  6312                 bls.b    loc_05D2
  0005C0  4a44                 tst.w    d4
  0005C2  6a00013a             bpl.w    loc_06FE
  0005C6  601a                 bra.b    loc_05E2

loc_05C8:
  0005C8  08c4000f             bset.b   #$f, d4
  0005CC  7cff                 moveq    #$ff, d6
  0005CE  5341                 subq.w   #$1, d1
  0005D0  60e0                 bra.b    loc_05B2

loc_05D2:
  0005D2  7cff                 moveq    #$ff, d6
  0005D4  5341                 subq.w   #$1, d1
  0005D6  619c                 bsr.b    sub_0574
  0005D8  65000058             bcs.w    loc_0632

loc_05DC:
  0005DC  0c000039             cmpi.b   #$39, d0
  0005E0  63f0                 bls.b    loc_05D2

loc_05E2:
  0005E2  2c08                 move.l   a0, d6
  0005E4  5386                 subq.l   #$1, d6
  0005E6  0c000045             cmpi.b   #$45, d0
  0005EA  6708                 beq.b    loc_05F4
  0005EC  0c000065             cmpi.b   #$65, d0
  0005F0  66000040             bne.w    loc_0632

loc_05F4:
  0005F4  6196                 bsr.b    sub_058C
  0005F6  0c00002b             cmpi.b   #$2b, d0
  0005FA  670a                 beq.b    loc_0606
  0005FC  0c00002d             cmpi.b   #$2d, d0
  000600  6606                 bne.b    loc_0608
  000602  08c2001f             bset.b   #$1f, d2

loc_0606:
  000606  6184                 bsr.b    sub_058C

loc_0608:
  000608  0c000030             cmpi.b   #$30, d0
  00060C  651e                 bcs.b    loc_062C
  00060E  0c000039             cmpi.b   #$39, d0
  000612  6218                 bhi.b    loc_062C
  000614  7cff                 moveq    #$ff, d6
  000616  0240000f             andi.w   #$f, d0
  00061A  cafc000a             mulu.w   #$a, d5
  00061E  da40                 add.w    d0, d5
  000620  0c452000             cmpi.w   #$2000, d5
  000624  6504                 bcs.b    loc_062A
  000626  3a3c2000             move.w   #$2000, d5

loc_062A:
  00062A  60da                 bra.b    loc_0606

loc_062C:
  00062C  4a86                 tst.l    d6
  00062E  6a0000ce             bpl.w    loc_06FE

loc_0632:
  000632  5388                 subq.l   #$1, a0

loc_0634:
  000634  4a02                 tst.b    d2
  000636  660e                 bne.b    loc_0646
  000638  4a44                 tst.w    d4
  00063A  6a00002e             bpl.w    loc_066A
  00063E  34bc0130             move.w   #$130, (a2)
  000642  4efa0026             jmp      loc_066A(pc)

loc_0646:
  000646  4a82                 tst.l    d2
  000648  6a02                 bpl.b    loc_064C
  00064A  4445                 neg.w    d5

loc_064C:
  00064C  0c3100302004         cmpi.b   #$30, $4(a1, d2.w)
  000652  660c                 bne.b    loc_0660
  000654  5302                 subq.b   #$1, d2
  000656  0c020013             cmpi.b   #$13, d2
  00065A  6702                 beq.b    loc_065E
  00065C  5245                 addq.w   #$1, d5

loc_065E:
  00065E  60ec                 bra.b    loc_064C

loc_0660:
  000660  13420004             move.b   d2, $4(a1)
  000664  da41                 add.w    d1, d5
  000666  33450002             move.w   d5, $2(a1)

loc_066A:
  00066A  91ee0014             suba.l   $14(a6), a0
  00066E  226e0010             movea.l  $10(a6), a1
  000672  3288                 move.w   a0, (a1)
  000674  206e0004             movea.l  $4(a6), a0
  000678  226e0008             movea.l  $8(a6), a1
  00067C  4844                 swap     d4
  00067E  1284                 move.b   d4, (a1)
  000680  4cee0cfcffe0         movem.l  -$20(a6), d2-d7/a2-a3
  000686  4e5e                 unlk     a6
  000688  defc0014             adda.w   #$14, a7
  00068C  4ed0                 jmp      (a0)

loc_068E:
  00068E  0c00ffb0             cmpi.b   #$b0, d0
  000692  6700007c             beq.w    loc_0710
  000696  5388                 subq.l   #$1, a0
  000698  7649                 moveq    #$49, d3
  00069A  4eba0094             jsr      sub_0730(pc)
  00069E  67000064             beq.w    loc_0704
  0006A2  0c00004e             cmpi.b   #$4e, d0
  0006A6  6656                 bne.b    loc_06FE
  0006A8  7641                 moveq    #$41, d3
  0006AA  4eba0084             jsr      sub_0730(pc)
  0006AE  664e                 bne.b    loc_06FE
  0006B0  764e                 moveq    #$4e, d3
  0006B2  4eba007c             jsr      sub_0730(pc)
  0006B6  66000046             bne.w    loc_06FE
  0006BA  24fc054e3430         move.l   #$54e3430, (a2)+
  0006C0  34bc3030             move.w   #$3030, (a2)
  0006C4  2c08                 move.l   a0, d6
  0006C6  6100fec4             bsr.w    sub_058C
  0006CA  0c000028             cmpi.b   #$28, d0
  0006CE  662e                 bne.b    loc_06FE
  0006D0  7600                 moveq    #$0, d3

loc_06D2:
  0006D2  6100feb8             bsr.w    sub_058C
  0006D6  6512                 bcs.b    loc_06EA
  0006D8  0c000039             cmpi.b   #$39, d0
  0006DC  6220                 bhi.b    loc_06FE
  0006DE  c6fc000a             mulu.w   #$a, d3
  0006E2  0240000f             andi.w   #$f, d0
  0006E6  d640                 add.w    d0, d3
  0006E8  60e8                 bra.b    loc_06D2

loc_06EA:
  0006EA  0c000029             cmpi.b   #$29, d0
  0006EE  660e                 bne.b    loc_06FE
  0006F0  6156                 bsr.b    sub_0748
  0006F2  e058                 ror.w    #$8, d0
  0006F4  e81b                 ror.b    #$4, d3
  0006F6  6150                 bsr.b    sub_0748
  0006F8  e058                 ror.w    #$8, d0
  0006FA  3480                 move.w   d0, (a2)
  0006FC  6016                 bra.b    loc_0714

loc_06FE:
  0006FE  2046                 movea.l  d6, a0
  000700  6000ff32             bra.w    loc_0634

loc_0704:
  000704  764e                 moveq    #$4e, d3
  000706  6128                 bsr.b    sub_0730
  000708  66f4                 bne.b    loc_06FE
  00070A  7646                 moveq    #$46, d3
  00070C  6122                 bsr.b    sub_0730
  00070E  66ee                 bne.b    loc_06FE

loc_0710:
  000710  34bc0149             move.w   #$149, (a2)

loc_0714:
  000714  7cff                 moveq    #$ff, d6
  000716  4a84                 tst.l    d4
  000718  6a08                 bpl.b    loc_0722
  00071A  1010                 move.b   (a0), d0
  00071C  6600ff4c             bne.w    loc_066A
  000720  6006                 bra.b    loc_0728

loc_0722:
  000722  b7c8                 cmpa.l   a0, a3
  000724  6c00ff44             bge.w    loc_066A

loc_0728:
  000728  08c40010             bset.b   #$10, d4
  00072C  6000ff3c             bra.w    loc_066A

sub_0730:
  000730  6100fe5a             bsr.w    sub_058C
  000734  0c000061             cmpi.b   #$61, d0
  000738  650a                 bcs.b    loc_0744
  00073A  0c00007a             cmpi.b   #$7a, d0
  00073E  6204                 bhi.b    loc_0744
  000740  04000020             subi.b   #$20, d0

loc_0744:
  000744  b003                 cmp.b    d3, d0
  000746  4e75                 rts

sub_0748:
  000748  103c000f             move.b   #$f, d0
  00074C  c003                 and.b    d3, d0
  00074E  0c000009             cmpi.b   #$9, d0
  000752  6302                 bls.b    loc_0756
  000754  5e00                 addq.b   #$7, d0

loc_0756:
  000756  06000030             addi.b   #$30, d0
  00075A  4e75                 rts

JT35:
  00075C  3e3c0012             move.w   #$12, d7

loc_0760:
  000760  486f0004             pea.l    $4(a7)
  000764  3f07                 move.w   d7, -(a7)
  000766  a9eb                 _Pack4                                   ; trap $A9EB

loc_0768:
  000768  41ef0004             lea.l    $4(a7), a0
  00076C  226f000e             movea.l  $e(a7), a1

loc_0770:
  000770  2e09                 move.l   a1, d7
  000772  6706                 beq.b    loc_077A
  000774  22d8                 move.l   (a0)+, (a1)+
  000776  22d8                 move.l   (a0)+, (a1)+
  000778  3290                 move.w   (a0), (a1)

loc_077A:
  00077A  4e75                 rts

JT2:
  00077C  3e3c0014             move.w   #$14, d7
  000780  60de                 bra.b    loc_0760
  000782  4e75                 rts

JT11:
  000784  3e3c0016             move.w   #$16, d7
  000788  60d6                 bra.b    loc_0760
  00078A  4e75                 rts
  00078C  3e3c001a             move.w   #$1a, d7
  000790  60ce                 bra.b    loc_0760
  000792  4e75                 rts

JT26:
  000794  3e3c000f             move.w   #$f, d7
  000798  60c6                 bra.b    loc_0760
  00079A  4e75                 rts
  00079C  3e3c1000             move.w   #$1000, d7

loc_07A0:
  0007A0  41ef0004             lea.l    $4(a7), a0
  0007A4  defcfff6             adda.w   #$fff6, a7
  0007A8  2f08                 move.l   a0, -(a7)
  0007AA  486f0004             pea.l    $4(a7)
  0007AE  3f3c0010             move.w   #$10, -(a7)
  0007B2  8f57                 or.w     d7, (a7)
  0007B4  a9eb                 _Pack4                                   ; trap $A9EB
  0007B6  4267                 clr.w    -(a7)
  0007B8  486f0002             pea.l    $2(a7)
  0007BC  486f0004             pea.l    $4(a7)
  0007C0  3f3c001c             move.w   #$1c, -(a7)
  0007C4  8f57                 or.w     d7, (a7)
  0007C6  a9eb                 _Pack4                                   ; trap $A9EB
  0007C8  301f                 move.w   (a7)+, d0
  0007CA  defc000a             adda.w   #$a, a7
  0007CE  6a02                 bpl.b    loc_07D2
  0007D0  4440                 neg.w    d0

loc_07D2:
  0007D2  5340                 subq.w   #$1, d0
  0007D4  4e75                 rts
  0007D6  3e3c0800             move.w   #$800, d7
  0007DA  60c4                 bra.b    loc_07A0
  0007DC  4e75                 rts
  0007DE  3e3c0000             move.w   #$0, d7
  0007E2  60bc                 bra.b    loc_07A0
  0007E4  4e75                 rts
  0007E6  3e3c3000             move.w   #$3000, d7
  0007EA  60b4                 bra.b    loc_07A0
  0007EC  4e75                 rts
  0007EE  4267                 clr.w    -(a7)
  0007F0  486f0006             pea.l    $6(a7)
  0007F4  486f0004             pea.l    $4(a7)
  0007F8  3f3c001c             move.w   #$1c, -(a7)
  0007FC  a9eb                 _Pack4                                   ; trap $A9EB  FOCLASS.ext
  0007FE  4280                 clr.l    d0
  000800  3e1f                 move.w   (a7)+, d7
  000802  6a02                 bpl.b    loc_0806
  000804  7001                 moveq    #$1, d0

loc_0806:
  000806  4e75                 rts

JT30:
  000808  3e3c0011             move.w   #$11, d7
  00080C  45ef0004             lea.l    $4(a7), a2
  000810  41ef000e             lea.l    $e(a7), a0

loc_0814:
  000814  2f08                 move.l   a0, -(a7)
  000816  2f0a                 move.l   a2, -(a7)
  000818  3f07                 move.w   d7, -(a7)
  00081A  a9eb                 _Pack4                                   ; trap $A9EB
  00081C  226f0018             movea.l  $18(a7), a1
  000820  6000ff4e             bra.w    loc_0770
  000824  4e75                 rts
  000826  3e3c1000             move.w   #$1000, d7

loc_082A:
  00082A  41ef0004             lea.l    $4(a7), a0
  00082E  45ef000e             lea.l    $e(a7), a2
  000832  dffcfffffff8         adda.l   #$fffffff8, a7
  000838  2f08                 move.l   a0, -(a7)
  00083A  486f0004             pea.l    $4(a7)
  00083E  3f3c0010             move.w   #$10, -(a7)
  000842  8f57                 or.w     d7, (a7)
  000844  a9eb                 _Pack4                                   ; trap $A9EB
  000846  4857                 pea.l    (a7)
  000848  2f0a                 move.l   a2, -(a7)
  00084A  3f3c0013             move.w   #$13, -(a7)
  00084E  8f57                 or.w     d7, (a7)
  000850  a9eb                 _Pack4                                   ; trap $A9EB
  000852  4857                 pea.l    (a7)
  000854  2f08                 move.l   a0, -(a7)
  000856  3f3c000e             move.w   #$e, -(a7)
  00085A  8f57                 or.w     d7, (a7)
  00085C  a9eb                 _Pack4                                   ; trap $A9EB
  00085E  508f                 addq.l   #$8, a7
  000860  226f0018             movea.l  $18(a7), a1
  000864  6000ff0a             bra.w    loc_0770
  000868  4e75                 rts
  00086A  3e3c0800             move.w   #$800, d7
  00086E  60ba                 bra.b    loc_082A
  000870  4e75                 rts
  000872  41ef0004             lea.l    $4(a7), a0
  000876  45ef000e             lea.l    $e(a7), a2
  00087A  3e3c0013             move.w   #$13, d7
  00087E  6094                 bra.b    loc_0814
  000880  4e75                 rts

JT20:
  000882  41ef0008             lea.l    $8(a7), a0
  000886  226f0012             movea.l  $12(a7), a1
  00088A  486f0006             pea.l    $6(a7)
  00088E  2f08                 move.l   a0, -(a7)
  000890  3f3c2018             move.w   #$2018, -(a7)
  000894  a9eb                 _Pack4                                   ; trap $A9EB  FOSCALB.int
  000896  6000fed8             bra.w    loc_0770
  00089A  4e75                 rts
  00089C  4280                 clr.l    d0
  00089E  486f000e             pea.l    $e(a7)
  0008A2  486f0008             pea.l    $8(a7)
  0008A6  3f3c0008             move.w   #$8, -(a7)
  0008AA  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  0008AC  6e0a                 bgt.b    loc_08B8
  0008AE  6506                 bcs.b    loc_08B6
  0008B0  6702                 beq.b    loc_08B4
  0008B2  5240                 addq.w   #$1, d0

loc_08B4:
  0008B4  5240                 addq.w   #$1, d0

loc_08B6:
  0008B6  5240                 addq.w   #$1, d0

loc_08B8:
  0008B8  4e75                 rts
  0008BA  226f001c             movea.l  $1c(a7), a1
  0008BE  246f0018             movea.l  $18(a7), a2
  0008C2  41ef0004             lea.l    $4(a7), a0
  0008C6  486f000e             pea.l    $e(a7)
  0008CA  2f08                 move.l   a0, -(a7)
  0008CC  3f3c000c             move.w   #$c, -(a7)
  0008D0  a9eb                 _Pack4                                   ; trap $A9EB  FOREM.ext
  0008D2  3480                 move.w   d0, (a2)
  0008D4  6000fe9a             bra.w    loc_0770
  0008D8  4e75                 rts

JT24:
  0008DA  3e3c0000             move.w   #$0, d7

loc_08DE:
  0008DE  486f0004             pea.l    $4(a7)
  0008E2  3f07                 move.w   d7, -(a7)
  0008E4  a9ec                 _Pack5                                   ; trap $A9EC
  0008E6  6000fe80             bra.w    loc_0768
  0008EA  4e75                 rts

JT37:
  0008EC  3e3c0004             move.w   #$4, d7
  0008F0  60ec                 bra.b    loc_08DE
  0008F2  4e75                 rts
  0008F4  3e3c0002             move.w   #$2, d7
  0008F8  60e4                 bra.b    loc_08DE
  0008FA  4e75                 rts
  0008FC  3e3c0006             move.w   #$6, d7
  000900  60dc                 bra.b    loc_08DE
  000902  4e75                 rts

JT21:
  000904  3e3c0008             move.w   #$8, d7
  000908  60d4                 bra.b    loc_08DE
  00090A  4e75                 rts

JT36:
  00090C  3e3c000c             move.w   #$c, d7
  000910  60cc                 bra.b    loc_08DE
  000912  4e75                 rts
  000914  3e3c000a             move.w   #$a, d7
  000918  60c4                 bra.b    loc_08DE
  00091A  4e75                 rts
  00091C  3e3c000e             move.w   #$e, d7
  000920  60bc                 bra.b    loc_08DE
  000922  4e75                 rts

JT40:
  000924  3e3c0018             move.w   #$18, d7
  000928  60b4                 bra.b    loc_08DE
  00092A  4e75                 rts

JT8:
  00092C  3e3c001a             move.w   #$1a, d7
  000930  60ac                 bra.b    loc_08DE
  000932  4e75                 rts

JT32:
  000934  3e3c001c             move.w   #$1c, d7
  000938  60a4                 bra.b    loc_08DE
  00093A  4e75                 rts

JT3:
  00093C  3e3c001e             move.w   #$1e, d7
  000940  609c                 bra.b    loc_08DE
  000942  4e75                 rts

JT38:
  000944  2040                 movea.l  d0, a0
  000946  226f0004             movea.l  $4(a7), a1
  00094A  2f08                 move.l   a0, -(a7)
  00094C  3f3c0020             move.w   #$20, -(a7)
  000950  a9ec                 _Pack5                                   ; trap $A9EC  FORANDX
  000952  6000fe1c             bra.w    loc_0770
  000956  4e75                 rts

JT31:
  000958  3e3c8012             move.w   #$8012, d7
  00095C  226f0018             movea.l  $18(a7), a1
  000960  41ef000e             lea.l    $e(a7), a0

loc_0964:
  000964  2f08                 move.l   a0, -(a7)
  000966  41ef0008             lea.l    $8(a7), a0
  00096A  2f08                 move.l   a0, -(a7)
  00096C  3f07                 move.w   d7, -(a7)
  00096E  a9ec                 _Pack5                                   ; trap $A9EC
  000970  6000fdfe             bra.w    loc_0770
  000974  4e75                 rts

JT7:
  000976  3e3c8010             move.w   #$8010, d7
  00097A  226f0012             movea.l  $12(a7), a1
  00097E  41ef0010             lea.l    $10(a7), a0
  000982  60e0                 bra.b    loc_0964
  000984  4e75                 rts
  000986  3e3cc014             move.w   #$c014, d7

loc_098A:
  00098A  226f0018             movea.l  $18(a7), a1
  00098E  2c09                 move.l   a1, d6
  000990  670e                 beq.b    loc_09A0
  000992  486f0004             pea.l    $4(a7)
  000996  486f0012             pea.l    $12(a7)
  00099A  2f09                 move.l   a1, -(a7)
  00099C  3f07                 move.w   d7, -(a7)
  00099E  a9ec                 _Pack5                                   ; trap $A9EC

loc_09A0:
  0009A0  4e75                 rts
  0009A2  3e3cc016             move.w   #$c016, d7
  0009A6  60e2                 bra.b    loc_098A
  0009A8  4e75                 rts
  0009AA  41fa0016             lea.l    $9c2(pc), a0
  0009AE  11400003             move.b   d0, $3(a0)
  0009B2  6606                 bne.b    loc_09BA
  0009B4  117c00150003         move.b   #$15, $3(a0)

loc_09BA:
  0009BA  226f0004             movea.l  $4(a7), a1
  0009BE  6000fdb0             bra.w    loc_0770
  0009C2  7fff                 dc.w $7FFF
  0009C4  4000                 negx.b   d0
  0009C6  00000000             ori.b    #$0, d0
  0009CA  00004e75             ori.b    #$75, d0

JT13:
  0009CE  41fa0004             lea.l    $9d4(pc), a0
  0009D2  60e6                 bra.b    loc_09BA
  0009D4  7fff                 dc.w $7FFF
  0009D6  00000000             ori.b    #$0, d0
  0009DA  00000000             ori.b    #$0, d0
  0009DE  4e75                 rts

JT33:
  0009E0  41fa0004             lea.l    $9e6(pc), a0
  0009E4  60d4                 bra.b    loc_09BA
  0009E6  4000                 negx.b   d0
  0009E8  c90f                 abcd.b   -(a7), -(a4)
  0009EA  daa2                 add.l    -(a2), d5
  0009EC  2168c2354e75         move.l   -$3dcb(a0), $4e75(a0)

JT17:
  0009F2  2e2f0004             move.l   $4(a7), d7
  0009F6  670a                 beq.b    loc_0A02
  0009F8  2f00                 move.l   d0, -(a7)
  0009FA  2f07                 move.l   d7, -(a7)
  0009FC  3f3c0009             move.w   #$9, -(a7)
  000A00  a9eb                 _Pack4                                   ; trap $A9EB  FOD2B.ext

loc_0A02:
  000A02  4e75                 rts
  000A04  4e56ffd0             link.w   a6, #$ffd0
  000A08  2d4efffc             move.l   a6, -$4(a6)
  000A0C  2038020c             move.l   $20c.w, d0
  000A10  02800000003f         andi.l   #$3f, d0
  000A16  4a80                 tst.l    d0
  000A18  66000008             bne.w    loc_0A22
  000A1C  3f3c0001             move.w   #$1, -(a7)
  000A20  a9c8                 _SysBeep                                 ; trap $A9C8

loc_0A22:
  000A22  4e5e                 unlk     a6
  000A24  4e75                 rts
  000A26  4e56ffc4             link.w   a6, #$ffc4
  000A2A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000A30  2e2efff4             move.l   -$c(a6), d7
  000A34  6700000c             beq.w    loc_0A42
  000A38  3b7cffffedd0         move.w   #$ffff, -$1230(a5)
  000A3E  4efa0006             jmp      loc_0A46(pc)

loc_0A42:
  000A42  426dedd0             clr.w    -$1230(a5)

loc_0A46:
  000A46  2d780282fff0         move.l   $282.w, -$10(a6)
  000A4C  206efff0             movea.l  -$10(a6), a0
  000A50  2d680024ffec         move.l   $24(a0), -$14(a6)
  000A56  206effec             movea.l  -$14(a6), a0
  000A5A  2050                 movea.l  (a0), a0
  000A5C  5c88                 addq.l   #$6, a0
  000A5E  20aefff4             move.l   -$c(a6), (a0)
  000A62  4e5e                 unlk     a6
  000A64  4e75                 rts

main:
  000A66  4e56ffd0             link.w   a6, #$ffd0
  000A6A  2d4efffc             move.l   a6, -$4(a6)
  000A6E  04b8000030000130     subi.l   #$3000, $130.w
  000A76  2b7c00000040febc     move.l   #$40, -$144(a5)

loc_0A7E:
  000A7E  0cad000003e8febc     cmpi.l   #$3e8, -$144(a5)
  000A86  6400000e             bcc.w    loc_0A96
  000A8A  a036                 _MoreMasters                             ; trap $A036
  000A8C  06ad00000040febc     addi.l   #$40, -$144(a5)
  000A94  60e8                 bra.b    loc_0A7E

loc_0A96:
  000A96  4ead0432             jsr      $432(a5)                        ; -> CODE 10 JT130
  000A9A  486d0432             pea.l    $432(a5)
  000A9E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000AA0  42adfec0             clr.l    -$140(a5)
  000AA4  42adeda8             clr.l    -$1258(a5)

loc_0AA8:
  000AA8  4eba0008             jsr      sub_0AB2(pc)
  000AAC  60fa                 bra.b    loc_0AA8
  000AAE  4e5e                 unlk     a6
  000AB0  4e75                 rts

sub_0AB2:
  000AB2  4e56ffd0             link.w   a6, #$ffd0
  000AB6  2d4efffc             move.l   a6, -$4(a6)
  000ABA  2e2deda8             move.l   -$1258(a5), d7
  000ABE  67000008             beq.w    loc_0AC8
  000AC2  206deda8             movea.l  -$1258(a5), a0
  000AC6  a02a                 _HUnlock                                 ; trap $A02A

loc_0AC8:
  000AC8  2e2dfec0             move.l   -$140(a5), d7
  000ACC  67000070             beq.w    loc_0B3E
  000AD0  42adfeee             clr.l    -$112(a5)
  000AD4  42adfee8             clr.l    -$118(a5)
  000AD8  42adfed0             clr.l    -$130(a5)

loc_0ADC:
  000ADC  41edf130             lea.l    -$ed0(a5), a0
  000AE0  302df12e             move.w   -$ed2(a5), d0
  000AE4  c1fc019a             muls.w   #$19a, d0
  000AE8  d1c0                 adda.l   d0, a0
  000AEA  30280180             move.w   $180(a0), d0
  000AEE  48c0                 ext.l    d0
  000AF0  b0adfed0             cmp.l    -$130(a5), d0
  000AF4  6f000032             ble.w    loc_0B28
  000AF8  486dfee8             pea.l    -$118(a5)
  000AFC  201f                 move.l   (a7)+, d0
  000AFE  222dfed0             move.l   -$130(a5), d1
  000B02  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  000B06  2b40fec4             move.l   d0, -$13c(a5)
  000B0A  4a80                 tst.l    d0
  000B0C  67000006             beq.w    loc_0B14
  000B10  4efa0016             jmp      loc_0B28(pc)

loc_0B14:
  000B14  0c6dfff6feec         cmpi.w   #$fff6, -$114(a5)
  000B1A  6f000006             ble.w    loc_0B22
  000B1E  4efa0008             jmp      loc_0B28(pc)

loc_0B22:
  000B22  52adfed0             addq.l   #$1, -$130(a5)
  000B26  60b4                 bra.b    loc_0ADC

loc_0B28:
  000B28  202dfec0             move.l   -$140(a5), d0
  000B2C  222dfee8             move.l   -$118(a5), d1
  000B30  242dfeee             move.l   -$112(a5), d2
  000B34  4ead01d2             jsr      $1d2(a5)                        ; -> CODE 4 JT54
  000B38  486d01d2             pea.l    $1d2(a5)
  000B3C  a9f1                 _UnloadSeg                               ; trap $A9F1

loc_0B3E:
  000B3E  422dedc0             clr.b    -$1240(a5)

loc_0B42:
  000B42  4eba1ae0             jsr      JT1(pc)
  000B46  2b40fec0             move.l   d0, -$140(a5)
  000B4A  2e2dfec0             move.l   -$140(a5), d7
  000B4E  67000006             beq.w    loc_0B56
  000B52  4efa1832             jmp      loc_2386(pc)

loc_0B56:
  000B56  422dfeb6             clr.b    -$14a(a5)

loc_0B5A:
  000B5A  526df12e             addq.w   #$1, -$ed2(a5)
  000B5E  0c6d0004f12e         cmpi.w   #$4, -$ed2(a5)
  000B64  6d000006             blt.w    loc_0B6C
  000B68  426df12e             clr.w    -$ed2(a5)

loc_0B6C:
  000B6C  522dfeb6             addq.b   #$1, -$14a(a5)
  000B70  102dfeb6             move.b   -$14a(a5), d0
  000B74  5300                 subq.b   #$1, d0
  000B76  0c000004             cmpi.b   #$4, d0
  000B7A  63000004             bls.w    loc_0B80
  000B7E  60c2                 bra.b    loc_0B42

loc_0B80:
  000B80  41edf130             lea.l    -$ed0(a5), a0
  000B84  302df12e             move.w   -$ed2(a5), d0
  000B88  c1fc019a             muls.w   #$19a, d0
  000B8C  d1c0                 adda.l   d0, a0
  000B8E  2e10                 move.l   (a0), d7
  000B90  67c8                 beq.b    loc_0B5A
  000B92  42adfed0             clr.l    -$130(a5)
  000B96  486deda8             pea.l    -$1258(a5)
  000B9A  201f                 move.l   (a7)+, d0
  000B9C  222dfed0             move.l   -$130(a5), d1
  000BA0  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  000BA4  2b40fec0             move.l   d0, -$140(a5)
  000BA8  0cad00000015fec0     cmpi.l   #$15, -$140(a5)
  000BB0  672a                 beq.b    loc_0BDC
  000BB2  2e2dfec0             move.l   -$140(a5), d7
  000BB6  660c                 bne.b    loc_0BC4
  000BB8  3e2dedac             move.w   -$1254(a5), d7
  000BBC  6f06                 ble.b    loc_0BC4
  000BBE  103c0001             move.b   #$1, d0
  000BC2  6002                 bra.b    loc_0BC6

loc_0BC4:
  000BC4  4200                 clr.b    d0

loc_0BC6:
  000BC6  4a00                 tst.b    d0
  000BC8  670c                 beq.b    loc_0BD6
  000BCA  2e2dedae             move.l   -$1252(a5), d7
  000BCE  6c06                 bge.b    loc_0BD6
  000BD0  103c0001             move.b   #$1, d0
  000BD4  6002                 bra.b    loc_0BD8

loc_0BD6:
  000BD6  4200                 clr.b    d0

loc_0BD8:
  000BD8  4a00                 tst.b    d0
  000BDA  6706                 beq.b    loc_0BE2

loc_0BDC:
  000BDC  103c0001             move.b   #$1, d0
  000BE0  6002                 bra.b    loc_0BE4

loc_0BE2:
  000BE2  4200                 clr.b    d0

loc_0BE4:
  000BE4  4a00                 tst.b    d0
  000BE6  6700020a             beq.w    loc_0DF2
  000BEA  42adfec0             clr.l    -$140(a5)
  000BEE  41edf130             lea.l    -$ed0(a5), a0
  000BF2  302df12e             move.w   -$ed2(a5), d0
  000BF6  c1fc019a             muls.w   #$19a, d0
  000BFA  d1c0                 adda.l   d0, a0
  000BFC  082800020198         btst.b   #$2, $198(a0)
  000C02  56c0                 sne.b    d0
  000C04  4400                 neg.b    d0
  000C06  4a00                 tst.b    d0
  000C08  66000080             bne.w    loc_0C8A

loc_0C0C:
  000C0C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000C10  4a80                 tst.l    d0
  000C12  66000004             bne.w    loc_0C18
  000C16  60f4                 bra.b    loc_0C0C

loc_0C18:
  000C18  4ead0552             jsr      $552(a5)                        ; -> CODE 15 JT166
  000C1C  41edf130             lea.l    -$ed0(a5), a0
  000C20  302df12e             move.w   -$ed2(a5), d0
  000C24  c1fc019a             muls.w   #$19a, d0
  000C28  d1c0                 adda.l   d0, a0
  000C2A  08e800020198         bset.b   #$2, $198(a0)
  000C30  486d0552             pea.l    $552(a5)
  000C34  a9f1                 _UnloadSeg                               ; trap $A9F1
  000C36  41edf130             lea.l    -$ed0(a5), a0
  000C3A  302df12e             move.w   -$ed2(a5), d0
  000C3E  c1fc019a             muls.w   #$19a, d0
  000C42  d1c0                 adda.l   d0, a0
  000C44  202800b8             move.l   $b8(a0), d0
  000C48  4281                 clr.l    d1
  000C4A  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  000C4E  2b40fec0             move.l   d0, -$140(a5)
  000C52  486d02e2             pea.l    $2e2(a5)
  000C56  a9f1                 _UnloadSeg                               ; trap $A9F1
  000C58  41edf130             lea.l    -$ed0(a5), a0
  000C5C  302df12e             move.w   -$ed2(a5), d0
  000C60  c1fc019a             muls.w   #$19a, d0
  000C64  d1c0                 adda.l   d0, a0
  000C66  206800b8             movea.l  $b8(a0), a0
  000C6A  2050                 movea.l  (a0), a0
  000C6C  42a80010             clr.l    $10(a0)
  000C70  41edf130             lea.l    -$ed0(a5), a0
  000C74  302df12e             move.w   -$ed2(a5), d0
  000C78  c1fc019a             muls.w   #$19a, d0
  000C7C  d1c0                 adda.l   d0, a0
  000C7E  206800b8             movea.l  $b8(a0), a0
  000C82  2050                 movea.l  (a0), a0
  000C84  117c0001000c         move.b   #$1, $c(a0)

loc_0C8A:
  000C8A  41edf130             lea.l    -$ed0(a5), a0
  000C8E  302df12e             move.w   -$ed2(a5), d0
  000C92  c1fc019a             muls.w   #$19a, d0
  000C96  d1c0                 adda.l   d0, a0
  000C98  202800b8             move.l   $b8(a0), d0
  000C9C  4ead054a             jsr      $54a(a5)                        ; -> CODE 15 JT165
  000CA0  4a80                 tst.l    d0
  000CA2  66000006             bne.w    loc_0CAA
  000CA6  4efa16de             jmp      loc_2386(pc)

loc_0CAA:
  000CAA  486d054a             pea.l    $54a(a5)
  000CAE  a9f1                 _UnloadSeg                               ; trap $A9F1
  000CB0  3b7cffffedac         move.w   #$ffff, -$1254(a5)
  000CB6  41edf130             lea.l    -$ed0(a5), a0
  000CBA  302df12e             move.w   -$ed2(a5), d0
  000CBE  c1fc019a             muls.w   #$19a, d0
  000CC2  d1c0                 adda.l   d0, a0
  000CC4  2b6800b8eda8         move.l   $b8(a0), -$1258(a5)
  000CCA  486deda8             pea.l    -$1258(a5)
  000CCE  201f                 move.l   (a7)+, d0
  000CD0  4ead0572             jsr      $572(a5)                        ; -> CODE 16 JT170
  000CD4  2b40fec0             move.l   d0, -$140(a5)
  000CD8  486d0572             pea.l    $572(a5)
  000CDC  a9f1                 _UnloadSeg                               ; trap $A9F1
  000CDE  2e2dfec0             move.l   -$140(a5), d7
  000CE2  67000016             beq.w    loc_0CFA
  000CE6  42adedae             clr.l    -$1252(a5)
  000CEA  486deda8             pea.l    -$1258(a5)
  000CEE  201f                 move.l   (a7)+, d0
  000CF0  4281                 clr.l    d1
  000CF2  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  000CF6  4efa168e             jmp      loc_2386(pc)

loc_0CFA:
  000CFA  41edf130             lea.l    -$ed0(a5), a0
  000CFE  302df12e             move.w   -$ed2(a5), d0
  000D02  c1fc019a             muls.w   #$19a, d0
  000D06  d1c0                 adda.l   d0, a0
  000D08  226deda8             movea.l  -$1258(a5), a1
  000D0C  b3e800b8             cmpa.l   $b8(a0), a1
  000D10  6600000e             bne.w    loc_0D20
  000D14  2b7c00000001fec0     move.l   #$1, -$140(a5)
  000D1C  4efa1668             jmp      loc_2386(pc)

loc_0D20:
  000D20  206deda8             movea.l  -$1258(a5), a0
  000D24  2050                 movea.l  (a0), a0
  000D26  08a800070004         bclr.b   #$7, $4(a0)
  000D2C  206deda8             movea.l  -$1258(a5), a0
  000D30  2050                 movea.l  (a0), a0
  000D32  2b680010edae         move.l   $10(a0), -$1252(a5)
  000D38  206deda8             movea.l  -$1258(a5), a0
  000D3C  2050                 movea.l  (a0), a0
  000D3E  226deda8             movea.l  -$1258(a5), a1
  000D42  2251                 movea.l  (a1), a1
  000D44  1029000d             move.b   $d(a1), d0
  000D48  e508                 lsl.b    #$2, d0
  000D4A  024000ff             andi.w   #$ff, d0
  000D4E  02800000ffff         andi.l   #$ffff, d0
  000D54  d1c0                 adda.l   d0, a0
  000D56  43edf130             lea.l    -$ed0(a5), a1
  000D5A  302df12e             move.w   -$ed2(a5), d0
  000D5E  c1fc019a             muls.w   #$19a, d0
  000D62  d3c0                 adda.l   d0, a1
  000D64  d1fc00000010         adda.l   #$10, a0
  000D6A  23480194             move.l   a0, $194(a1)
  000D6E  41edf130             lea.l    -$ed0(a5), a0
  000D72  302df12e             move.w   -$ed2(a5), d0
  000D76  c1fc019a             muls.w   #$19a, d0
  000D7A  d1c0                 adda.l   d0, a0
  000D7C  20680194             movea.l  $194(a0), a0
  000D80  d1ededae             adda.l   -$1252(a5), a0
  000D84  43edf130             lea.l    -$ed0(a5), a1
  000D88  302df12e             move.w   -$ed2(a5), d0
  000D8C  c1fc019a             muls.w   #$19a, d0
  000D90  d3c0                 adda.l   d0, a1
  000D92  5388                 subq.l   #$1, a0
  000D94  23480190             move.l   a0, $190(a1)
  000D98  41edf130             lea.l    -$ed0(a5), a0
  000D9C  302df12e             move.w   -$ed2(a5), d0
  000DA0  c1fc019a             muls.w   #$19a, d0
  000DA4  d1c0                 adda.l   d0, a0
  000DA6  1b68017fedb2         move.b   $17f(a0), -$124e(a5)
  000DAC  486deda8             pea.l    -$1258(a5)
  000DB0  201f                 move.l   (a7)+, d0
  000DB2  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  000DB6  2b40fec0             move.l   d0, -$140(a5)
  000DBA  41edf130             lea.l    -$ed0(a5), a0
  000DBE  302df12e             move.w   -$ed2(a5), d0
  000DC2  c1fc019a             muls.w   #$19a, d0
  000DC6  d1c0                 adda.l   d0, a0
  000DC8  08a800070198         bclr.b   #$7, $198(a0)
  000DCE  41edf130             lea.l    -$ed0(a5), a0
  000DD2  302df12e             move.w   -$ed2(a5), d0
  000DD6  c1fc019a             muls.w   #$19a, d0
  000DDA  d1c0                 adda.l   d0, a0
  000DDC  216deda80182         move.l   -$1258(a5), $182(a0)
  000DE2  216dedac0186         move.l   -$1254(a5), $186(a0)
  000DE8  216dedb0018a         move.l   -$1250(a5), $18a(a0)
  000DEE  4efa1596             jmp      loc_2386(pc)

loc_0DF2:
  000DF2  2e2dfec0             move.l   -$140(a5), d7
  000DF6  67000006             beq.w    loc_0DFE
  000DFA  4efa158a             jmp      loc_2386(pc)

loc_0DFE:
  000DFE  302dedac             move.w   -$1254(a5), d0
  000E02  4efa0840             jmp      loc_1644(pc)

loc_0E06:
  000E06  1e2dedb3             move.b   -$124d(a5), d7
  000E0A  66000006             bne.w    loc_0E12
  000E0E  4efa1576             jmp      loc_2386(pc)

loc_0E12:
  000E12  486deda8             pea.l    -$1258(a5)
  000E16  201f                 move.l   (a7)+, d0
  000E18  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  000E1C  2b40fec0             move.l   d0, -$140(a5)
  000E20  4efa1564             jmp      loc_2386(pc)

loc_0E24:
  000E24  41edf130             lea.l    -$ed0(a5), a0
  000E28  302df12e             move.w   -$ed2(a5), d0
  000E2C  c1fc019a             muls.w   #$19a, d0
  000E30  d1c0                 adda.l   d0, a0
  000E32  082800020198         btst.b   #$2, $198(a0)
  000E38  56c0                 sne.b    d0
  000E3A  4400                 neg.b    d0
  000E3C  4a00                 tst.b    d0
  000E3E  660000aa             bne.w    loc_0EEA
  000E42  41edf130             lea.l    -$ed0(a5), a0
  000E46  302df12e             move.w   -$ed2(a5), d0
  000E4A  c1fc019a             muls.w   #$19a, d0
  000E4E  d1c0                 adda.l   d0, a0
  000E50  2068016a             movea.l  $16a(a0), a0
  000E54  a029                 _HLock                                   ; trap $A029
  000E56  41edf130             lea.l    -$ed0(a5), a0
  000E5A  322df12e             move.w   -$ed2(a5), d1
  000E5E  c3fc019a             muls.w   #$19a, d1
  000E62  d1c1                 adda.l   d1, a0
  000E64  2068016a             movea.l  $16a(a0), a0
  000E68  2050                 movea.l  (a0), a0
  000E6A  43edf130             lea.l    -$ed0(a5), a1
  000E6E  302df12e             move.w   -$ed2(a5), d0
  000E72  c1fc019a             muls.w   #$19a, d0
  000E76  d3c0                 adda.l   d0, a1
  000E78  2269016a             movea.l  $16a(a1), a1
  000E7C  2251                 movea.l  (a1), a1
  000E7E  45edf130             lea.l    -$ed0(a5), a2
  000E82  302df12e             move.w   -$ed2(a5), d0
  000E86  c1fc019a             muls.w   #$19a, d0
  000E8A  d5c0                 adda.l   d0, a2
  000E8C  246a016a             movea.l  $16a(a2), a2
  000E90  2452                 movea.l  (a2), a2
  000E92  102a000d             move.b   $d(a2), d0
  000E96  e508                 lsl.b    #$2, d0
  000E98  024000ff             andi.w   #$ff, d0
  000E9C  02800000ffff         andi.l   #$ffff, d0
  000EA2  d3c0                 adda.l   d0, a1
  000EA4  d3fc00000010         adda.l   #$10, a1
  000EAA  2009                 move.l   a1, d0
  000EAC  22280010             move.l   $10(a0), d1
  000EB0  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000EB4  486d02a2             pea.l    $2a2(a5)
  000EB8  a9f1                 _UnloadSeg                               ; trap $A9F1
  000EBA  41edf130             lea.l    -$ed0(a5), a0
  000EBE  302df12e             move.w   -$ed2(a5), d0
  000EC2  c1fc019a             muls.w   #$19a, d0
  000EC6  d1c0                 adda.l   d0, a0
  000EC8  2068016a             movea.l  $16a(a0), a0
  000ECC  a02a                 _HUnlock                                 ; trap $A02A
  000ECE  41edf130             lea.l    -$ed0(a5), a0
  000ED2  302df12e             move.w   -$ed2(a5), d0
  000ED6  c1fc019a             muls.w   #$19a, d0
  000EDA  d1c0                 adda.l   d0, a0
  000EDC  08e800020198         bset.b   #$2, $198(a0)
  000EE2  42adfec0             clr.l    -$140(a5)
  000EE6  4efa0030             jmp      loc_0F18(pc)

loc_0EEA:
  000EEA  202deda8             move.l   -$1258(a5), d0
  000EEE  4ead054a             jsr      $54a(a5)                        ; -> CODE 15 JT165
  000EF2  4a80                 tst.l    d0
  000EF4  66000006             bne.w    loc_0EFC
  000EF8  4efa148c             jmp      loc_2386(pc)

loc_0EFC:
  000EFC  486deda8             pea.l    -$1258(a5)
  000F00  201f                 move.l   (a7)+, d0
  000F02  4ead0572             jsr      $572(a5)                        ; -> CODE 16 JT170
  000F06  2b40fec0             move.l   d0, -$140(a5)
  000F0A  486d0572             pea.l    $572(a5)
  000F0E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000F10  2e2dfec0             move.l   -$140(a5), d7
  000F14  6700002c             beq.w    loc_0F42

loc_0F18:
  000F18  202deda8             move.l   -$1258(a5), d0
  000F1C  4281                 clr.l    d1
  000F1E  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  000F22  486d02e2             pea.l    $2e2(a5)
  000F26  a9f1                 _UnloadSeg                               ; trap $A9F1
  000F28  206deda8             movea.l  -$1258(a5), a0
  000F2C  2050                 movea.l  (a0), a0
  000F2E  42a80010             clr.l    $10(a0)
  000F32  206deda8             movea.l  -$1258(a5), a0
  000F36  2050                 movea.l  (a0), a0
  000F38  117c0001000c         move.b   #$1, $c(a0)
  000F3E  4efa1446             jmp      loc_2386(pc)

loc_0F42:
  000F42  206deda8             movea.l  -$1258(a5), a0
  000F46  2050                 movea.l  (a0), a0
  000F48  2e280010             move.l   $10(a0), d7
  000F4C  66000018             bne.w    loc_0F66
  000F50  41edf130             lea.l    -$ed0(a5), a0
  000F54  302df12e             move.w   -$ed2(a5), d0
  000F58  c1fc019a             muls.w   #$19a, d0
  000F5C  d1c0                 adda.l   d0, a0
  000F5E  08a800020198         bclr.b   #$2, $198(a0)
  000F64  60b2                 bra.b    loc_0F18

loc_0F66:
  000F66  486dedb8             pea.l    -$1248(a5)
  000F6A  201f                 move.l   (a7)+, d0
  000F6C  4281                 clr.l    d1
  000F6E  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000F72  2b40fec0             move.l   d0, -$140(a5)
  000F76  2e2dfec0             move.l   -$140(a5), d7
  000F7A  6600002c             bne.w    loc_0FA8
  000F7E  206dedb8             movea.l  -$1248(a5), a0
  000F82  2050                 movea.l  (a0), a0
  000F84  0c680011000e         cmpi.w   #$11, $e(a0)
  000F8A  6600001c             bne.w    loc_0FA8
  000F8E  486dedb8             pea.l    -$1248(a5)
  000F92  201f                 move.l   (a7)+, d0
  000F94  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  000F98  2b40fec0             move.l   d0, -$140(a5)
  000F9C  2e2dfec0             move.l   -$140(a5), d7
  000FA0  67000006             beq.w    loc_0FA8
  000FA4  4efa13e0             jmp      loc_2386(pc)

loc_0FA8:
  000FA8  3b7cfffbedac         move.w   #$fffb, -$1254(a5)
  000FAE  6000fd70             bra.w    loc_0D20

loc_0FB2:
  000FB2  202deda8             move.l   -$1258(a5), d0
  000FB6  4ead054a             jsr      $54a(a5)                        ; -> CODE 15 JT165
  000FBA  4a80                 tst.l    d0
  000FBC  66000006             bne.w    loc_0FC4
  000FC0  4efa13c4             jmp      loc_2386(pc)

loc_0FC4:
  000FC4  486deda8             pea.l    -$1258(a5)
  000FC8  201f                 move.l   (a7)+, d0
  000FCA  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  000FCE  2b40fec0             move.l   d0, -$140(a5)
  000FD2  4efa13b2             jmp      loc_2386(pc)

loc_0FD6:
  000FD6  41edf130             lea.l    -$ed0(a5), a0
  000FDA  302df12e             move.w   -$ed2(a5), d0
  000FDE  c1fc019a             muls.w   #$19a, d0
  000FE2  d1c0                 adda.l   d0, a0
  000FE4  3e28017e             move.w   $17e(a0), d7
  000FE8  6e00000e             bgt.w    loc_0FF8
  000FEC  2b7c00000006fec0     move.l   #$6, -$140(a5)
  000FF4  4efa009c             jmp      loc_1092(pc)

loc_0FF8:
  000FF8  41edf130             lea.l    -$ed0(a5), a0
  000FFC  302df12e             move.w   -$ed2(a5), d0
  001000  c1fc019a             muls.w   #$19a, d0
  001004  d1c0                 adda.l   d0, a0
  001006  0c680002017e         cmpi.w   #$2, $17e(a0)
  00100C  6d00004a             blt.w    loc_1058
  001010  486deda8             pea.l    -$1258(a5)
  001014  201f                 move.l   (a7)+, d0
  001016  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  00101A  2b40fec0             move.l   d0, -$140(a5)
  00101E  2e2dfec0             move.l   -$140(a5), d7
  001022  67000006             beq.w    loc_102A
  001026  4efa135e             jmp      loc_2386(pc)

loc_102A:
  00102A  41edf130             lea.l    -$ed0(a5), a0
  00102E  302df12e             move.w   -$ed2(a5), d0
  001032  c1fc019a             muls.w   #$19a, d0
  001036  d1c0                 adda.l   d0, a0
  001038  08a800070198         bclr.b   #$7, $198(a0)
  00103E  102dedb2             move.b   -$124e(a5), d0
  001042  4880                 ext.w    d0
  001044  48c0                 ext.l    d0
  001046  4ead030a             jsr      $30a(a5)                        ; -> CODE 8 JT93
  00104A  2b40fec0             move.l   d0, -$140(a5)
  00104E  486d030a             pea.l    $30a(a5)
  001052  a9f1                 _UnloadSeg                               ; trap $A9F1
  001054  4efa003c             jmp      loc_1092(pc)

loc_1058:
  001058  2b7c00000001fed0     move.l   #$1, -$130(a5)

loc_1060:
  001060  486deda8             pea.l    -$1258(a5)
  001064  201f                 move.l   (a7)+, d0
  001066  222dfed0             move.l   -$130(a5), d1
  00106A  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  00106E  2b40fec0             move.l   d0, -$140(a5)
  001072  2e2dfec0             move.l   -$140(a5), d7
  001076  67000006             beq.w    loc_107E
  00107A  4efa130a             jmp      loc_2386(pc)

loc_107E:
  00107E  0c6dfff6edac         cmpi.w   #$fff6, -$1254(a5)
  001084  6f000006             ble.w    loc_108C
  001088  4efa060e             jmp      loc_1698(pc)

loc_108C:
  00108C  52adfed0             addq.l   #$1, -$130(a5)
  001090  60ce                 bra.b    loc_1060

loc_1092:
  001092  4efa12f2             jmp      loc_2386(pc)

loc_1096:
  001096  41edf130             lea.l    -$ed0(a5), a0
  00109A  302df12e             move.w   -$ed2(a5), d0
  00109E  c1fc019a             muls.w   #$19a, d0
  0010A2  d1c0                 adda.l   d0, a0
  0010A4  3e28017e             move.w   $17e(a0), d7
  0010A8  6e00000e             bgt.w    loc_10B8
  0010AC  2b7c00000006fec0     move.l   #$6, -$140(a5)
  0010B4  4efa008e             jmp      loc_1144(pc)

loc_10B8:
  0010B8  41edf130             lea.l    -$ed0(a5), a0
  0010BC  302df12e             move.w   -$ed2(a5), d0
  0010C0  c1fc019a             muls.w   #$19a, d0
  0010C4  d1c0                 adda.l   d0, a0
  0010C6  0c680002017e         cmpi.w   #$2, $17e(a0)
  0010CC  6d00003c             blt.w    loc_110A
  0010D0  486deda8             pea.l    -$1258(a5)
  0010D4  201f                 move.l   (a7)+, d0
  0010D6  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  0010DA  2b40fec0             move.l   d0, -$140(a5)
  0010DE  2e2dfec0             move.l   -$140(a5), d7
  0010E2  67000006             beq.w    loc_10EA
  0010E6  4efa129e             jmp      loc_2386(pc)

loc_10EA:
  0010EA  41edf130             lea.l    -$ed0(a5), a0
  0010EE  302df12e             move.w   -$ed2(a5), d0
  0010F2  c1fc019a             muls.w   #$19a, d0
  0010F6  d1c0                 adda.l   d0, a0
  0010F8  08a800070198         bclr.b   #$7, $198(a0)
  0010FE  4ead0322             jsr      $322(a5)                        ; -> CODE 8 JT96
  001102  2b40fec0             move.l   d0, -$140(a5)
  001106  4efa003c             jmp      loc_1144(pc)

loc_110A:
  00110A  2b7c00000001fed0     move.l   #$1, -$130(a5)

loc_1112:
  001112  486deda8             pea.l    -$1258(a5)
  001116  201f                 move.l   (a7)+, d0
  001118  222dfed0             move.l   -$130(a5), d1
  00111C  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001120  2b40fec0             move.l   d0, -$140(a5)
  001124  2e2dfec0             move.l   -$140(a5), d7
  001128  67000006             beq.w    loc_1130
  00112C  4efa1258             jmp      loc_2386(pc)

loc_1130:
  001130  0c6dfff6edac         cmpi.w   #$fff6, -$1254(a5)
  001136  6f000006             ble.w    loc_113E
  00113A  4efa055c             jmp      loc_1698(pc)

loc_113E:
  00113E  52adfed0             addq.l   #$1, -$130(a5)
  001142  60ce                 bra.b    loc_1112

loc_1144:
  001144  4efa1240             jmp      loc_2386(pc)

loc_1148:
  001148  41edf130             lea.l    -$ed0(a5), a0
  00114C  302df12e             move.w   -$ed2(a5), d0
  001150  c1fc019a             muls.w   #$19a, d0
  001154  d1c0                 adda.l   d0, a0
  001156  0c680001017e         cmpi.w   #$1, $17e(a0)
  00115C  6c00000e             bge.w    loc_116C
  001160  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001168  4efa01b4             jmp      loc_131E(pc)

loc_116C:
  00116C  486deda8             pea.l    -$1258(a5)
  001170  201f                 move.l   (a7)+, d0
  001172  4281                 clr.l    d1
  001174  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001178  2b40fec0             move.l   d0, -$140(a5)
  00117C  2e2dfec0             move.l   -$140(a5), d7
  001180  67000006             beq.w    loc_1188
  001184  4efa1200             jmp      loc_2386(pc)

loc_1188:
  001188  1b6dedb2feb6         move.b   -$124e(a5), -$14a(a5)
  00118E  42adfed0             clr.l    -$130(a5)

loc_1192:
  001192  486deda8             pea.l    -$1258(a5)
  001196  201f                 move.l   (a7)+, d0
  001198  222dfed0             move.l   -$130(a5), d1
  00119C  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  0011A0  2b40fec0             move.l   d0, -$140(a5)
  0011A4  2e2dfec0             move.l   -$140(a5), d7
  0011A8  67000006             beq.w    loc_11B0
  0011AC  4efa11d8             jmp      loc_2386(pc)

loc_11B0:
  0011B0  0c6dfff6edac         cmpi.w   #$fff6, -$1254(a5)
  0011B6  6f000006             ble.w    loc_11BE
  0011BA  4efa0008             jmp      loc_11C4(pc)

loc_11BE:
  0011BE  52adfed0             addq.l   #$1, -$130(a5)
  0011C2  60ce                 bra.b    loc_1192

loc_11C4:
  0011C4  206deda8             movea.l  -$1258(a5), a0
  0011C8  a029                 _HLock                                   ; trap $A029
  0011CA  206deda8             movea.l  -$1258(a5), a0
  0011CE  2050                 movea.l  (a0), a0
  0011D0  226deda8             movea.l  -$1258(a5), a1
  0011D4  2251                 movea.l  (a1), a1
  0011D6  1029000d             move.b   $d(a1), d0
  0011DA  e508                 lsl.b    #$2, d0
  0011DC  024000ff             andi.w   #$ff, d0
  0011E0  02800000ffff         andi.l   #$ffff, d0
  0011E6  d1c0                 adda.l   d0, a0
  0011E8  d1ededae             adda.l   -$1252(a5), a0
  0011EC  d1fc00000010         adda.l   #$10, a0
  0011F2  2b48fef4             move.l   a0, -$10c(a5)
  0011F6  0c2d00d2feb6         cmpi.b   #$d2, -$14a(a5)
  0011FC  660000c0             bne.w    loc_12BE
  001200  41edf130             lea.l    -$ed0(a5), a0
  001204  302df12e             move.w   -$ed2(a5), d0
  001208  c1fc019a             muls.w   #$19a, d0
  00120C  d1c0                 adda.l   d0, a0
  00120E  08e800070198         bset.b   #$7, $198(a0)
  001214  53adfef4             subq.l   #$1, -$10c(a5)
  001218  206dfef4             movea.l  -$10c(a5), a0
  00121C  0c10005d             cmpi.b   #$5d, (a0)
  001220  66000006             bne.w    loc_1228
  001224  4efa0472             jmp      loc_1698(pc)

loc_1228:
  001228  206dfef4             movea.l  -$10c(a5), a0
  00122C  0c100026             cmpi.b   #$26, (a0)
  001230  6700000e             beq.w    loc_1240
  001234  2b7c00000006fec0     move.l   #$6, -$140(a5)
  00123C  4efa1148             jmp      loc_2386(pc)

loc_1240:
  001240  422dfeb6             clr.b    -$14a(a5)

loc_1244:
  001244  53adfef4             subq.l   #$1, -$10c(a5)
  001248  206dfef4             movea.l  -$10c(a5), a0
  00124C  0c100026             cmpi.b   #$26, (a0)
  001250  67000008             beq.w    loc_125A
  001254  522dfeb6             addq.b   #$1, -$14a(a5)
  001258  60ea                 bra.b    loc_1244

loc_125A:
  00125A  122dfeb6             move.b   -$14a(a5), d1
  00125E  0281000000ff         andi.l   #$ff, d1
  001264  206dfef4             movea.l  -$10c(a5), a0
  001268  5288                 addq.l   #$1, a0
  00126A  2008                 move.l   a0, d0
  00126C  4ead0712             jsr      $712(a5)                        ; -> CODE 21 JT222
  001270  2b40fec0             move.l   d0, -$140(a5)
  001274  486d0712             pea.l    $712(a5)
  001278  a9f1                 _UnloadSeg                               ; trap $A9F1
  00127A  2e2dfec0             move.l   -$140(a5), d7
  00127E  67000006             beq.w    loc_1286
  001282  4efa1102             jmp      loc_2386(pc)

loc_1286:
  001286  53adfef4             subq.l   #$1, -$10c(a5)
  00128A  102dfeb6             move.b   -$14a(a5), d0
  00128E  5400                 addq.b   #$2, d0
  001290  0280000000ff         andi.l   #$ff, d0
  001296  91adedae             sub.l    d0, -$1252(a5)
  00129A  486deda8             pea.l    -$1258(a5)
  00129E  201f                 move.l   (a7)+, d0
  0012A0  222dfed0             move.l   -$130(a5), d1
  0012A4  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  0012A8  2b40fec0             move.l   d0, -$140(a5)
  0012AC  486deda8             pea.l    -$1258(a5)
  0012B0  201f                 move.l   (a7)+, d0
  0012B2  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  0012B6  2b40fec0             move.l   d0, -$140(a5)
  0012BA  4efa0062             jmp      loc_131E(pc)

loc_12BE:
  0012BE  486deda8             pea.l    -$1258(a5)
  0012C2  201f                 move.l   (a7)+, d0
  0012C4  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  0012C8  2b40fec0             move.l   d0, -$140(a5)
  0012CC  102dfeb6             move.b   -$14a(a5), d0
  0012D0  024000ff             andi.w   #$ff, d0
  0012D4  41edfbb2             lea.l    -$44e(a5), a0
  0012D8  02800000ffff         andi.l   #$ffff, d0
  0012DE  e388                 lsl.l    #$1, d0
  0012E0  d1c0                 adda.l   d0, a0
  0012E2  3010                 move.w   (a0), d0
  0012E4  02800000ffff         andi.l   #$ffff, d0
  0012EA  2b40fecc             move.l   d0, -$134(a5)
  0012EE  41edf130             lea.l    -$ed0(a5), a0
  0012F2  302df12e             move.w   -$ed2(a5), d0
  0012F6  c1fc019a             muls.w   #$19a, d0
  0012FA  d1c0                 adda.l   d0, a0
  0012FC  08a800070198         bclr.b   #$7, $198(a0)
  001302  102dfeb6             move.b   -$14a(a5), d0
  001306  0280000000ff         andi.l   #$ff, d0
  00130C  4ead031a             jsr      $31a(a5)                        ; -> CODE 8 JT95
  001310  2b40fec0             move.l   d0, -$140(a5)
  001314  486d031a             pea.l    $31a(a5)
  001318  a9f1                 _UnloadSeg                               ; trap $A9F1
  00131A  53adfef4             subq.l   #$1, -$10c(a5)

loc_131E:
  00131E  4efa1066             jmp      loc_2386(pc)

loc_1322:
  001322  2b7c00000001fed0     move.l   #$1, -$130(a5)

loc_132A:
  00132A  486deda8             pea.l    -$1258(a5)
  00132E  201f                 move.l   (a7)+, d0
  001330  222dfed0             move.l   -$130(a5), d1
  001334  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001338  2b40fec0             move.l   d0, -$140(a5)
  00133C  2e2dfec0             move.l   -$140(a5), d7
  001340  67000006             beq.w    loc_1348
  001344  4efa1040             jmp      loc_2386(pc)

loc_1348:
  001348  0c6dfff6edac         cmpi.w   #$fff6, -$1254(a5)
  00134E  6f000006             ble.w    loc_1356
  001352  4efa0344             jmp      loc_1698(pc)

loc_1356:
  001356  52adfed0             addq.l   #$1, -$130(a5)
  00135A  60ce                 bra.b    loc_132A
  00135C  4efa033a             jmp      loc_1698(pc)

loc_1360:
  001360  41edf130             lea.l    -$ed0(a5), a0
  001364  302df12e             move.w   -$ed2(a5), d0
  001368  c1fc019a             muls.w   #$19a, d0
  00136C  d1c0                 adda.l   d0, a0
  00136E  0c680001017e         cmpi.w   #$1, $17e(a0)
  001374  6c00000e             bge.w    loc_1384
  001378  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001380  4efa1004             jmp      loc_2386(pc)

loc_1384:
  001384  486deda8             pea.l    -$1258(a5)
  001388  201f                 move.l   (a7)+, d0
  00138A  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  00138E  2b40fec0             move.l   d0, -$140(a5)
  001392  2e2dfec0             move.l   -$140(a5), d7
  001396  67000006             beq.w    loc_139E
  00139A  4efa0fea             jmp      loc_2386(pc)

loc_139E:
  00139E  4ead0332             jsr      $332(a5)                        ; -> CODE 8 JT98
  0013A2  2b40fec0             move.l   d0, -$140(a5)
  0013A6  486d0332             pea.l    $332(a5)
  0013AA  a9f1                 _UnloadSeg                               ; trap $A9F1
  0013AC  41edf130             lea.l    -$ed0(a5), a0
  0013B0  302df12e             move.w   -$ed2(a5), d0
  0013B4  c1fc019a             muls.w   #$19a, d0
  0013B8  d1c0                 adda.l   d0, a0
  0013BA  08a800070198         bclr.b   #$7, $198(a0)
  0013C0  4efa0fc4             jmp      loc_2386(pc)

loc_13C4:
  0013C4  206deda8             movea.l  -$1258(a5), a0
  0013C8  2050                 movea.l  (a0), a0
  0013CA  082800000004         btst.b   #$0, $4(a0)
  0013D0  67000076             beq.w    loc_1448
  0013D4  41edf130             lea.l    -$ed0(a5), a0
  0013D8  302df12e             move.w   -$ed2(a5), d0
  0013DC  c1fc019a             muls.w   #$19a, d0
  0013E0  d1c0                 adda.l   d0, a0
  0013E2  3028017e             move.w   $17e(a0), d0
  0013E6  4efa0056             jmp      loc_143E(pc)

loc_13EA:
  0013EA  2b7c00000006fec0     move.l   #$6, -$140(a5)
  0013F2  4efa0f92             jmp      loc_2386(pc)

loc_13F6:
  0013F6  2b7c00000001fed0     move.l   #$1, -$130(a5)

loc_13FE:
  0013FE  486deda8             pea.l    -$1258(a5)
  001402  201f                 move.l   (a7)+, d0
  001404  222dfed0             move.l   -$130(a5), d1
  001408  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  00140C  2b40fec0             move.l   d0, -$140(a5)
  001410  2e2dfec0             move.l   -$140(a5), d7
  001414  67000006             beq.w    loc_141C
  001418  4efa0f6c             jmp      loc_2386(pc)

loc_141C:
  00141C  0c6dfff6edac         cmpi.w   #$fff6, -$1254(a5)
  001422  6f000006             ble.w    loc_142A
  001426  4efa0270             jmp      loc_1698(pc)

loc_142A:
  00142A  52adfed0             addq.l   #$1, -$130(a5)
  00142E  60ce                 bra.b    loc_13FE

loc_1430:
  001430  3b7c0002edca         move.w   #$2, -$1236(a5)
  001436  4efa004a             jmp      loc_1482(pc)
  00143A  4efa000c             jmp      loc_1448(pc)

loc_143E:
  00143E  4a40                 tst.w    d0
  001440  67a8                 beq.b    loc_13EA
  001442  5340                 subq.w   #$1, d0
  001444  67b0                 beq.b    loc_13F6
  001446  60e8                 bra.b    loc_1430

loc_1448:
  001448  206deda8             movea.l  -$1258(a5), a0
  00144C  2050                 movea.l  (a0), a0
  00144E  082800010004         btst.b   #$1, $4(a0)
  001454  670001c4             beq.w    loc_161A
  001458  41edf130             lea.l    -$ed0(a5), a0
  00145C  302df12e             move.w   -$ed2(a5), d0
  001460  c1fc019a             muls.w   #$19a, d0
  001464  d1c0                 adda.l   d0, a0
  001466  0c680001017e         cmpi.w   #$1, $17e(a0)
  00146C  6c00000e             bge.w    loc_147C
  001470  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001478  4efa0f0c             jmp      loc_2386(pc)

loc_147C:
  00147C  3b7c0001edca         move.w   #$1, -$1236(a5)

loc_1482:
  001482  206deda8             movea.l  -$1258(a5), a0
  001486  2050                 movea.l  (a0), a0
  001488  3e28000e             move.w   $e(a0), d7
  00148C  67000030             beq.w    loc_14BE
  001490  202deda8             move.l   -$1258(a5), d0
  001494  4281                 clr.l    d1
  001496  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  00149A  2b40fec0             move.l   d0, -$140(a5)
  00149E  486d0312             pea.l    $312(a5)
  0014A2  a9f1                 _UnloadSeg                               ; trap $A9F1
  0014A4  2e2dfec0             move.l   -$140(a5), d7
  0014A8  67000006             beq.w    loc_14B0
  0014AC  4efa0ed8             jmp      loc_2386(pc)

loc_14B0:
  0014B0  486deda8             pea.l    -$1258(a5)
  0014B4  201f                 move.l   (a7)+, d0
  0014B6  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  0014BA  4efa0eca             jmp      loc_2386(pc)

loc_14BE:
  0014BE  3b7c0001edac         move.w   #$1, -$1254(a5)
  0014C4  422dedb2             clr.b    -$124e(a5)
  0014C8  2b6deda8fed8         move.l   -$1258(a5), -$128(a5)
  0014CE  206dfed8             movea.l  -$128(a5), a0
  0014D2  2050                 movea.l  (a0), a0
  0014D4  2b68001cfed4         move.l   $1c(a0), -$12c(a5)
  0014DA  206dfed4             movea.l  -$12c(a5), a0
  0014DE  2050                 movea.l  (a0), a0
  0014E0  2b680010edae         move.l   $10(a0), -$1252(a5)
  0014E6  2b6dfed4eda8         move.l   -$12c(a5), -$1258(a5)
  0014EC  486deda8             pea.l    -$1258(a5)
  0014F0  201f                 move.l   (a7)+, d0
  0014F2  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  0014F6  2b40fec0             move.l   d0, -$140(a5)
  0014FA  206dfed4             movea.l  -$12c(a5), a0
  0014FE  2050                 movea.l  (a0), a0
  001500  082800030005         btst.b   #$3, $5(a0)
  001506  6700000e             beq.w    loc_1516
  00150A  2b7c00000020fec0     move.l   #$20, -$140(a5)
  001512  4efa0e72             jmp      loc_2386(pc)

loc_1516:
  001516  206dfed8             movea.l  -$128(a5), a0
  00151A  2050                 movea.l  (a0), a0
  00151C  082800010004         btst.b   #$1, $4(a0)
  001522  56c0                 sne.b    d0
  001524  4400                 neg.b    d0
  001526  4a00                 tst.b    d0
  001528  66000006             bne.w    loc_1530
  00152C  4efa0e58             jmp      loc_2386(pc)

loc_1530:
  001530  486dfee0             pea.l    -$120(a5)
  001534  201f                 move.l   (a7)+, d0
  001536  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  00153A  2b40fec0             move.l   d0, -$140(a5)
  00153E  206dfed8             movea.l  -$128(a5), a0
  001542  2050                 movea.l  (a0), a0
  001544  082800000004         btst.b   #$0, $4(a0)
  00154A  67000016             beq.w    loc_1562
  00154E  2b6dfee0fedc         move.l   -$120(a5), -$124(a5)
  001554  486dfedc             pea.l    -$124(a5)
  001558  201f                 move.l   (a7)+, d0
  00155A  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  00155E  2b40fec0             move.l   d0, -$140(a5)

loc_1562:
  001562  206dfed8             movea.l  -$128(a5), a0
  001566  2050                 movea.l  (a0), a0
  001568  2b680014fee4         move.l   $14(a0), -$11c(a5)
  00156E  206dfee4             movea.l  -$11c(a5), a0
  001572  a029                 _HLock                                   ; trap $A029
  001574  206dfee4             movea.l  -$11c(a5), a0
  001578  2050                 movea.l  (a0), a0
  00157A  226dfee4             movea.l  -$11c(a5), a1
  00157E  2251                 movea.l  (a1), a1
  001580  1029000d             move.b   $d(a1), d0
  001584  e508                 lsl.b    #$2, d0
  001586  024000ff             andi.w   #$ff, d0
  00158A  02800000ffff         andi.l   #$ffff, d0
  001590  d1c0                 adda.l   d0, a0
  001592  d1fc00000010         adda.l   #$10, a0
  001598  2b48fef8             move.l   a0, -$108(a5)
  00159C  202dfee4             move.l   -$11c(a5), d0
  0015A0  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0015A4  2b40fec8             move.l   d0, -$138(a5)

loc_15A8:
  0015A8  53adfec8             subq.l   #$1, -$138(a5)
  0015AC  202dfec8             move.l   -$138(a5), d0
  0015B0  5280                 addq.l   #$1, d0
  0015B2  4a80                 tst.l    d0
  0015B4  67000054             beq.w    loc_160A
  0015B8  206dfef8             movea.l  -$108(a5), a0
  0015BC  2050                 movea.l  (a0), a0
  0015BE  2050                 movea.l  (a0), a0
  0015C0  082800010004         btst.b   #$1, $4(a0)
  0015C6  67000018             beq.w    loc_15E0
  0015CA  206dfef8             movea.l  -$108(a5), a0
  0015CE  202dfee0             move.l   -$120(a5), d0
  0015D2  2210                 move.l   (a0), d1
  0015D4  4ead05ba             jsr      $5ba(a5)                        ; -> CODE 16 JT179
  0015D8  2b40fec0             move.l   d0, -$140(a5)
  0015DC  4efa0026             jmp      loc_1604(pc)

loc_15E0:
  0015E0  206dfef8             movea.l  -$108(a5), a0
  0015E4  2050                 movea.l  (a0), a0
  0015E6  2050                 movea.l  (a0), a0
  0015E8  082800000004         btst.b   #$0, $4(a0)
  0015EE  67000014             beq.w    loc_1604
  0015F2  206dfef8             movea.l  -$108(a5), a0
  0015F6  202dfedc             move.l   -$124(a5), d0
  0015FA  2210                 move.l   (a0), d1
  0015FC  4ead05ba             jsr      $5ba(a5)                        ; -> CODE 16 JT179
  001600  2b40fec0             move.l   d0, -$140(a5)

loc_1604:
  001604  50adfef8             addq.l   #$8, -$108(a5)
  001608  609e                 bra.b    loc_15A8

loc_160A:
  00160A  486d05ba             pea.l    $5ba(a5)
  00160E  a9f1                 _UnloadSeg                               ; trap $A9F1
  001610  206dfee4             movea.l  -$11c(a5), a0
  001614  a02a                 _HUnlock                                 ; trap $A02A
  001616  4efa0d6e             jmp      loc_2386(pc)

loc_161A:
  00161A  426dedca             clr.w    -$1236(a5)
  00161E  6000fe62             bra.w    loc_1482

loc_1622:
  001622  2038016a             move.l   $16a.w, d0
  001626  b0adedae             cmp.l    -$1252(a5), d0
  00162A  65000010             bcs.w    loc_163C
  00162E  486deda8             pea.l    -$1258(a5)
  001632  201f                 move.l   (a7)+, d0
  001634  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001638  2b40fec0             move.l   d0, -$140(a5)

loc_163C:
  00163C  4efa0d48             jmp      loc_2386(pc)
  001640  4efa0056             jmp      loc_1698(pc)

loc_1644:
  001644  0640003c             addi.w   #$3c, d0
  001648  67d8                 beq.b    loc_1622
  00164A  5140                 subq.w   #$8, d0
  00164C  6700fcd4             beq.w    loc_1322
  001650  5340                 subq.w   #$1, d0
  001652  6700fcce             beq.w    loc_1322
  001656  5340                 subq.w   #$1, d0
  001658  6700fcc8             beq.w    loc_1322
  00165C  04400009             subi.w   #$9, d0
  001660  6700fa34             beq.w    loc_1096
  001664  5340                 subq.w   #$1, d0
  001666  6700fcf8             beq.w    loc_1360
  00166A  04400009             subi.w   #$9, d0
  00166E  6700fad8             beq.w    loc_1148
  001672  5340                 subq.w   #$1, d0
  001674  6700f960             beq.w    loc_0FD6
  001678  5f40                 subq.w   #$7, d0
  00167A  6700f78a             beq.w    loc_0E06
  00167E  5340                 subq.w   #$1, d0
  001680  6700f784             beq.w    loc_0E06
  001684  5340                 subq.w   #$1, d0
  001686  6700f92a             beq.w    loc_0FB2
  00168A  0440000f             subi.w   #$f, d0
  00168E  6700f794             beq.w    loc_0E24
  001692  5d40                 subq.w   #$6, d0
  001694  6700fd2e             beq.w    loc_13C4

loc_1698:
  001698  2e2dedae             move.l   -$1252(a5), d7
  00169C  66000006             bne.w    loc_16A4
  0016A0  4efa092a             jmp      loc_1FCC(pc)

loc_16A4:
  0016A4  2e2dedae             move.l   -$1252(a5), d7
  0016A8  6c000006             bge.w    loc_16B0
  0016AC  4efa0cd8             jmp      loc_2386(pc)

loc_16B0:
  0016B0  206deda8             movea.l  -$1258(a5), a0
  0016B4  a029                 _HLock                                   ; trap $A029
  0016B6  206deda8             movea.l  -$1258(a5), a0
  0016BA  2050                 movea.l  (a0), a0
  0016BC  226deda8             movea.l  -$1258(a5), a1
  0016C0  2251                 movea.l  (a1), a1
  0016C2  1029000d             move.b   $d(a1), d0
  0016C6  e508                 lsl.b    #$2, d0
  0016C8  024000ff             andi.w   #$ff, d0
  0016CC  02800000ffff         andi.l   #$ffff, d0
  0016D2  d1c0                 adda.l   d0, a0
  0016D4  d1ededae             adda.l   -$1252(a5), a0
  0016D8  d1fc0000000f         adda.l   #$f, a0
  0016DE  2b48fef4             move.l   a0, -$10c(a5)
  0016E2  206dfef4             movea.l  -$10c(a5), a0
  0016E6  1b50feb6             move.b   (a0), -$14a(a5)
  0016EA  102dfeb6             move.b   -$14a(a5), d0
  0016EE  4efa087e             jmp      loc_1F6E(pc)

loc_16F2:
  0016F2  4efa08d8             jmp      loc_1FCC(pc)

loc_16F6:
  0016F6  53adedae             subq.l   #$1, -$1252(a5)
  0016FA  486deda8             pea.l    -$1258(a5)
  0016FE  201f                 move.l   (a7)+, d0
  001700  222dfed0             move.l   -$130(a5), d1
  001704  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001708  2b40fec0             move.l   d0, -$140(a5)
  00170C  4efa0c78             jmp      loc_2386(pc)

loc_1710:
  001710  53adedae             subq.l   #$1, -$1252(a5)

loc_1714:
  001714  53adfef4             subq.l   #$1, -$10c(a5)
  001718  206dfef4             movea.l  -$10c(a5), a0
  00171C  0c1000c7             cmpi.b   #$c7, (a0)
  001720  67000008             beq.w    loc_172A
  001724  53adedae             subq.l   #$1, -$1252(a5)
  001728  60ea                 bra.b    loc_1714

loc_172A:
  00172A  53adedae             subq.l   #$1, -$1252(a5)
  00172E  486deda8             pea.l    -$1258(a5)
  001732  201f                 move.l   (a7)+, d0
  001734  222dfed0             move.l   -$130(a5), d1
  001738  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  00173C  2b40fec0             move.l   d0, -$140(a5)
  001740  4efa0c44             jmp      loc_2386(pc)

loc_1744:
  001744  59adfef4             subq.l   #$4, -$10c(a5)
  001748  206dfef4             movea.l  -$10c(a5), a0
  00174C  2b50fed4             move.l   (a0), -$12c(a5)
  001750  202dfed4             move.l   -$12c(a5), d0
  001754  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001758  2b40fec0             move.l   d0, -$140(a5)
  00175C  2e2dfec0             move.l   -$140(a5), d7
  001760  67000006             beq.w    loc_1768
  001764  4efa0c20             jmp      loc_2386(pc)

loc_1768:
  001768  5dadedae             subq.l   #$6, -$1252(a5)
  00176C  486deda8             pea.l    -$1258(a5)
  001770  201f                 move.l   (a7)+, d0
  001772  222dfed0             move.l   -$130(a5), d1
  001776  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  00177A  2b40fec0             move.l   d0, -$140(a5)
  00177E  4efa0c06             jmp      loc_2386(pc)

loc_1782:
  001782  42adfec8             clr.l    -$138(a5)

loc_1786:
  001786  53adfef4             subq.l   #$1, -$10c(a5)
  00178A  206dfef4             movea.l  -$10c(a5), a0
  00178E  0c100026             cmpi.b   #$26, (a0)
  001792  67000008             beq.w    loc_179C
  001796  52adfec8             addq.l   #$1, -$138(a5)
  00179A  60ea                 bra.b    loc_1786

loc_179C:
  00179C  202dfec8             move.l   -$138(a5), d0
  0017A0  5480                 addq.l   #$2, d0
  0017A2  91adedae             sub.l    d0, -$1252(a5)
  0017A6  486deda8             pea.l    -$1258(a5)
  0017AA  201f                 move.l   (a7)+, d0
  0017AC  222dfed0             move.l   -$130(a5), d1
  0017B0  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  0017B4  206dfef4             movea.l  -$10c(a5), a0
  0017B8  4280                 clr.l    d0
  0017BA  5288                 addq.l   #$1, a0
  0017BC  2208                 move.l   a0, d1
  0017BE  242dfec8             move.l   -$138(a5), d2
  0017C2  486dfed4             pea.l    -$12c(a5)
  0017C6  261f                 move.l   (a7)+, d3
  0017C8  4284                 clr.l    d4
  0017CA  4285                 clr.l    d5
  0017CC  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0017D0  2b40fec0             move.l   d0, -$140(a5)
  0017D4  2e2dfec0             move.l   -$140(a5), d7
  0017D8  67000006             beq.w    loc_17E0
  0017DC  4efa0ba8             jmp      loc_2386(pc)

loc_17E0:
  0017E0  206dfed4             movea.l  -$12c(a5), a0
  0017E4  2050                 movea.l  (a0), a0
  0017E6  0c280008000c         cmpi.b   #$8, $c(a0)
  0017EC  67000040             beq.w    loc_182E
  0017F0  206dfed4             movea.l  -$12c(a5), a0
  0017F4  2050                 movea.l  (a0), a0
  0017F6  3e28000e             move.w   $e(a0), d7
  0017FA  67000022             beq.w    loc_181E
  0017FE  202dfed4             move.l   -$12c(a5), d0
  001802  4281                 clr.l    d1
  001804  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  001808  2b40fec0             move.l   d0, -$140(a5)
  00180C  486d0312             pea.l    $312(a5)
  001810  a9f1                 _UnloadSeg                               ; trap $A9F1
  001812  2e2dfec0             move.l   -$140(a5), d7
  001816  67000006             beq.w    loc_181E
  00181A  4efa0b6a             jmp      loc_2386(pc)

loc_181E:
  00181E  202dfed4             move.l   -$12c(a5), d0
  001822  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001826  2b40fec0             move.l   d0, -$140(a5)
  00182A  4efa0b5a             jmp      loc_2386(pc)

loc_182E:
  00182E  426dedac             clr.w    -$1254(a5)
  001832  41edf130             lea.l    -$ed0(a5), a0
  001836  302df12e             move.w   -$ed2(a5), d0
  00183A  c1fc019a             muls.w   #$19a, d0
  00183E  d1c0                 adda.l   d0, a0
  001840  1b68017fedb2         move.b   $17f(a0), -$124e(a5)
  001846  206dfed4             movea.l  -$12c(a5), a0
  00184A  2050                 movea.l  (a0), a0
  00184C  20280010             move.l   $10(a0), d0
  001850  5580                 subq.l   #$2, d0
  001852  1b40edb3             move.b   d0, -$124d(a5)
  001856  206dfed4             movea.l  -$12c(a5), a0
  00185A  2050                 movea.l  (a0), a0
  00185C  082800010004         btst.b   #$1, $4(a0)
  001862  56c0                 sne.b    d0
  001864  4400                 neg.b    d0
  001866  4a00                 tst.b    d0
  001868  6600000a             bne.w    loc_1874
  00186C  426dedca             clr.w    -$1236(a5)
  001870  4efa0034             jmp      loc_18A6(pc)

loc_1874:
  001874  0c2d0001edb2         cmpi.b   #$1, -$124e(a5)
  00187A  6c00000e             bge.w    loc_188A
  00187E  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001886  4efa0afe             jmp      loc_2386(pc)

loc_188A:
  00188A  202dfef4             move.l   -$10c(a5), d0
  00188E  4eba0afa             jsr      sub_238A(pc)
  001892  4a80                 tst.l    d0
  001894  6706                 beq.b    loc_189C
  001896  103c0002             move.b   #$2, d0
  00189A  6004                 bra.b    loc_18A0

loc_189C:
  00189C  103c0001             move.b   #$1, d0

loc_18A0:
  0018A0  4880                 ext.w    d0
  0018A2  3b40edca             move.w   d0, -$1236(a5)

loc_18A6:
  0018A6  302dedca             move.w   -$1236(a5), d0
  0018AA  48c0                 ext.l    d0
  0018AC  2b40edae             move.l   d0, -$1252(a5)
  0018B0  0c6d0002edca         cmpi.w   #$2, -$1236(a5)
  0018B6  670c                 beq.b    loc_18C4
  0018B8  206dfed4             movea.l  -$12c(a5), a0
  0018BC  2050                 movea.l  (a0), a0
  0018BE  082800000004         btst.b   #$0, $4(a0)

loc_18C4:
  0018C4  6700000e             beq.w    loc_18D4
  0018C8  2b7c00000006fec0     move.l   #$6, -$140(a5)
  0018D0  4efa0ab4             jmp      loc_2386(pc)

loc_18D4:
  0018D4  0c6d0002edca         cmpi.w   #$2, -$1236(a5)
  0018DA  6612                 bne.b    loc_18EE
  0018DC  206dfed4             movea.l  -$12c(a5), a0
  0018E0  2050                 movea.l  (a0), a0
  0018E2  082800000004         btst.b   #$0, $4(a0)
  0018E8  56c0                 sne.b    d0
  0018EA  4400                 neg.b    d0
  0018EC  4a00                 tst.b    d0

loc_18EE:
  0018EE  6600000e             bne.w    loc_18FE
  0018F2  2b7c00000006fec0     move.l   #$6, -$140(a5)
  0018FA  4efa0a8a             jmp      loc_2386(pc)

loc_18FE:
  0018FE  206deda8             movea.l  -$1258(a5), a0
  001902  a02a                 _HUnlock                                 ; trap $A02A
  001904  2b6dfed4eda8         move.l   -$12c(a5), -$1258(a5)
  00190A  486deda8             pea.l    -$1258(a5)
  00190E  201f                 move.l   (a7)+, d0
  001910  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  001914  2b40fec0             move.l   d0, -$140(a5)
  001918  4efa0a6c             jmp      loc_2386(pc)

loc_191C:
  00191C  53adedae             subq.l   #$1, -$1252(a5)
  001920  486deda8             pea.l    -$1258(a5)
  001924  201f                 move.l   (a7)+, d0
  001926  222dfed0             move.l   -$130(a5), d1
  00192A  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  00192E  2b40fec0             move.l   d0, -$140(a5)
  001932  206deda8             movea.l  -$1258(a5), a0
  001936  a02a                 _HUnlock                                 ; trap $A02A
  001938  42adeda8             clr.l    -$1258(a5)
  00193C  3b7cffceedac         move.w   #$ffce, -$1254(a5)
  001942  41edf130             lea.l    -$ed0(a5), a0
  001946  302df12e             move.w   -$ed2(a5), d0
  00194A  c1fc019a             muls.w   #$19a, d0
  00194E  d1c0                 adda.l   d0, a0
  001950  1b680181edb2         move.b   $181(a0), -$124e(a5)
  001956  41edf130             lea.l    -$ed0(a5), a0
  00195A  302df12e             move.w   -$ed2(a5), d0
  00195E  c1fc019a             muls.w   #$19a, d0
  001962  d1c0                 adda.l   d0, a0
  001964  1b68017fedb3         move.b   $17f(a0), -$124d(a5)
  00196A  41edf130             lea.l    -$ed0(a5), a0
  00196E  302df12e             move.w   -$ed2(a5), d0
  001972  c1fc019a             muls.w   #$19a, d0
  001976  d1c0                 adda.l   d0, a0
  001978  4268017e             clr.w    $17e(a0)
  00197C  486deda8             pea.l    -$1258(a5)
  001980  201f                 move.l   (a7)+, d0
  001982  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  001986  2b40fec0             move.l   d0, -$140(a5)
  00198A  4efa09fa             jmp      loc_2386(pc)

loc_198E:
  00198E  206deda8             movea.l  -$1258(a5), a0
  001992  a02a                 _HUnlock                                 ; trap $A02A
  001994  53adedae             subq.l   #$1, -$1252(a5)
  001998  486deda8             pea.l    -$1258(a5)
  00199C  201f                 move.l   (a7)+, d0
  00199E  222dfed0             move.l   -$130(a5), d1
  0019A2  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  0019A6  2b40fec0             move.l   d0, -$140(a5)
  0019AA  42adeda8             clr.l    -$1258(a5)
  0019AE  3b7cffccedac         move.w   #$ffcc, -$1254(a5)
  0019B4  41edf130             lea.l    -$ed0(a5), a0
  0019B8  302df12e             move.w   -$ed2(a5), d0
  0019BC  c1fc019a             muls.w   #$19a, d0
  0019C0  d1c0                 adda.l   d0, a0
  0019C2  1b680181edb2         move.b   $181(a0), -$124e(a5)
  0019C8  41edf130             lea.l    -$ed0(a5), a0
  0019CC  302df12e             move.w   -$ed2(a5), d0
  0019D0  c1fc019a             muls.w   #$19a, d0
  0019D4  d1c0                 adda.l   d0, a0
  0019D6  1b68017fedb3         move.b   $17f(a0), -$124d(a5)
  0019DC  41edf130             lea.l    -$ed0(a5), a0
  0019E0  302df12e             move.w   -$ed2(a5), d0
  0019E4  c1fc019a             muls.w   #$19a, d0
  0019E8  d1c0                 adda.l   d0, a0
  0019EA  4268017e             clr.w    $17e(a0)
  0019EE  486deda8             pea.l    -$1258(a5)
  0019F2  201f                 move.l   (a7)+, d0
  0019F4  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  0019F8  2b40fec0             move.l   d0, -$140(a5)
  0019FC  4efa0988             jmp      loc_2386(pc)

loc_1A00:
  001A00  206deda8             movea.l  -$1258(a5), a0
  001A04  a02a                 _HUnlock                                 ; trap $A02A
  001A06  53adedae             subq.l   #$1, -$1252(a5)
  001A0A  486deda8             pea.l    -$1258(a5)
  001A0E  201f                 move.l   (a7)+, d0
  001A10  222dfed0             move.l   -$130(a5), d1
  001A14  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001A18  2b40fec0             move.l   d0, -$140(a5)
  001A1C  4eba0a40             jsr      sub_245E(pc)
  001A20  2b40fec0             move.l   d0, -$140(a5)
  001A24  2e2dfec0             move.l   -$140(a5), d7
  001A28  67000006             beq.w    loc_1A30
  001A2C  4efa0958             jmp      loc_2386(pc)

loc_1A30:
  001A30  486deda8             pea.l    -$1258(a5)
  001A34  201f                 move.l   (a7)+, d0
  001A36  4281                 clr.l    d1
  001A38  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001A3C  2b40fec0             move.l   d0, -$140(a5)
  001A40  0c6dffceedac         cmpi.w   #$ffce, -$1254(a5)
  001A46  6700000e             beq.w    loc_1A56
  001A4A  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001A52  4efa0932             jmp      loc_2386(pc)

loc_1A56:
  001A56  486deda8             pea.l    -$1258(a5)
  001A5A  201f                 move.l   (a7)+, d0
  001A5C  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001A60  2b40fec0             move.l   d0, -$140(a5)
  001A64  41edf130             lea.l    -$ed0(a5), a0
  001A68  302df12e             move.w   -$ed2(a5), d0
  001A6C  c1fc019a             muls.w   #$19a, d0
  001A70  d1c0                 adda.l   d0, a0
  001A72  0c680001017e         cmpi.w   #$1, $17e(a0)
  001A78  6f00000e             ble.w    loc_1A88
  001A7C  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001A84  4efa0900             jmp      loc_2386(pc)

loc_1A88:
  001A88  41edf130             lea.l    -$ed0(a5), a0
  001A8C  302df12e             move.w   -$ed2(a5), d0
  001A90  c1fc019a             muls.w   #$19a, d0
  001A94  d1c0                 adda.l   d0, a0
  001A96  0c680001017e         cmpi.w   #$1, $17e(a0)
  001A9C  6700000e             beq.w    loc_1AAC
  001AA0  2b7c0000000afec0     move.l   #$a, -$140(a5)
  001AA8  4efa08dc             jmp      loc_2386(pc)

loc_1AAC:
  001AAC  41edf130             lea.l    -$ed0(a5), a0
  001AB0  302df12e             move.w   -$ed2(a5), d0
  001AB4  c1fc019a             muls.w   #$19a, d0
  001AB8  d1c0                 adda.l   d0, a0
  001ABA  102dedb3             move.b   -$124d(a5), d0
  001ABE  4880                 ext.w    d0
  001AC0  d168017e             add.w    d0, $17e(a0)
  001AC4  4efa08c0             jmp      loc_2386(pc)

loc_1AC8:
  001AC8  206deda8             movea.l  -$1258(a5), a0
  001ACC  a02a                 _HUnlock                                 ; trap $A02A
  001ACE  53adedae             subq.l   #$1, -$1252(a5)
  001AD2  486deda8             pea.l    -$1258(a5)
  001AD6  201f                 move.l   (a7)+, d0
  001AD8  222dfed0             move.l   -$130(a5), d1
  001ADC  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001AE0  2b40fec0             move.l   d0, -$140(a5)
  001AE4  42adeda8             clr.l    -$1258(a5)
  001AE8  3b7cffcdedac         move.w   #$ffcd, -$1254(a5)
  001AEE  41edf130             lea.l    -$ed0(a5), a0
  001AF2  302df12e             move.w   -$ed2(a5), d0
  001AF6  c1fc019a             muls.w   #$19a, d0
  001AFA  d1c0                 adda.l   d0, a0
  001AFC  1b680181edb2         move.b   $181(a0), -$124e(a5)
  001B02  41edf130             lea.l    -$ed0(a5), a0
  001B06  302df12e             move.w   -$ed2(a5), d0
  001B0A  c1fc019a             muls.w   #$19a, d0
  001B0E  d1c0                 adda.l   d0, a0
  001B10  1b68017fedb3         move.b   $17f(a0), -$124d(a5)
  001B16  41edf130             lea.l    -$ed0(a5), a0
  001B1A  302df12e             move.w   -$ed2(a5), d0
  001B1E  c1fc019a             muls.w   #$19a, d0
  001B22  d1c0                 adda.l   d0, a0
  001B24  4268017e             clr.w    $17e(a0)
  001B28  486deda8             pea.l    -$1258(a5)
  001B2C  201f                 move.l   (a7)+, d0
  001B2E  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  001B32  2b40fec0             move.l   d0, -$140(a5)
  001B36  4efa084e             jmp      loc_2386(pc)

loc_1B3A:
  001B3A  53adedae             subq.l   #$1, -$1252(a5)
  001B3E  486deda8             pea.l    -$1258(a5)
  001B42  201f                 move.l   (a7)+, d0
  001B44  222dfed0             move.l   -$130(a5), d1
  001B48  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001B4C  2b40fec0             move.l   d0, -$140(a5)
  001B50  2e2dfec0             move.l   -$140(a5), d7
  001B54  67000006             beq.w    loc_1B5C
  001B58  4efa082c             jmp      loc_2386(pc)

loc_1B5C:
  001B5C  4eba0900             jsr      sub_245E(pc)
  001B60  2b40fec0             move.l   d0, -$140(a5)
  001B64  2e2dfec0             move.l   -$140(a5), d7
  001B68  67000006             beq.w    loc_1B70
  001B6C  4efa0818             jmp      loc_2386(pc)

loc_1B70:
  001B70  486deda8             pea.l    -$1258(a5)
  001B74  201f                 move.l   (a7)+, d0
  001B76  4281                 clr.l    d1
  001B78  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001B7C  2b40fec0             move.l   d0, -$140(a5)
  001B80  0c6dffcdedac         cmpi.w   #$ffcd, -$1254(a5)
  001B86  6700000e             beq.w    loc_1B96
  001B8A  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001B92  4efa07f2             jmp      loc_2386(pc)

loc_1B96:
  001B96  41edf130             lea.l    -$ed0(a5), a0
  001B9A  302df12e             move.w   -$ed2(a5), d0
  001B9E  c1fc019a             muls.w   #$19a, d0
  001BA2  d1c0                 adda.l   d0, a0
  001BA4  0c680001017e         cmpi.w   #$1, $17e(a0)
  001BAA  6f00000e             ble.w    loc_1BBA
  001BAE  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001BB6  4efa07ce             jmp      loc_2386(pc)

loc_1BBA:
  001BBA  41edf130             lea.l    -$ed0(a5), a0
  001BBE  302df12e             move.w   -$ed2(a5), d0
  001BC2  c1fc019a             muls.w   #$19a, d0
  001BC6  d1c0                 adda.l   d0, a0
  001BC8  0c680001017e         cmpi.w   #$1, $17e(a0)
  001BCE  6700000e             beq.w    loc_1BDE
  001BD2  2b7c0000000afec0     move.l   #$a, -$140(a5)
  001BDA  4efa07aa             jmp      loc_2386(pc)

loc_1BDE:
  001BDE  41edf130             lea.l    -$ed0(a5), a0
  001BE2  302df12e             move.w   -$ed2(a5), d0
  001BE6  c1fc019a             muls.w   #$19a, d0
  001BEA  d1c0                 adda.l   d0, a0
  001BEC  102dedb3             move.b   -$124d(a5), d0
  001BF0  4880                 ext.w    d0
  001BF2  d168017e             add.w    d0, $17e(a0)
  001BF6  486deda8             pea.l    -$1258(a5)
  001BFA  201f                 move.l   (a7)+, d0
  001BFC  7201                 moveq    #$1, d1
  001BFE  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001C02  2b40fec0             move.l   d0, -$140(a5)
  001C06  2e2dfec0             move.l   -$140(a5), d7
  001C0A  66000124             bne.w    loc_1D30
  001C0E  0c6dffe1edac         cmpi.w   #$ffe1, -$1254(a5)
  001C14  6606                 bne.b    loc_1C1C
  001C16  0c2d00d2edb2         cmpi.b   #$d2, -$124e(a5)

loc_1C1C:
  001C1C  66000112             bne.w    loc_1D30
  001C20  41edf130             lea.l    -$ed0(a5), a0
  001C24  302df12e             move.w   -$ed2(a5), d0
  001C28  c1fc019a             muls.w   #$19a, d0
  001C2C  d1c0                 adda.l   d0, a0
  001C2E  08e800070198         bset.b   #$7, $198(a0)
  001C34  53adfef4             subq.l   #$1, -$10c(a5)
  001C38  206dfef4             movea.l  -$10c(a5), a0
  001C3C  0c100026             cmpi.b   #$26, (a0)
  001C40  6700000e             beq.w    loc_1C50
  001C44  2b7c00000006fec0     move.l   #$6, -$140(a5)
  001C4C  4efa0738             jmp      loc_2386(pc)

loc_1C50:
  001C50  422dfeb6             clr.b    -$14a(a5)

loc_1C54:
  001C54  53adfef4             subq.l   #$1, -$10c(a5)
  001C58  206dfef4             movea.l  -$10c(a5), a0
  001C5C  0c100026             cmpi.b   #$26, (a0)
  001C60  67000008             beq.w    loc_1C6A
  001C64  522dfeb6             addq.b   #$1, -$14a(a5)
  001C68  60ea                 bra.b    loc_1C54

loc_1C6A:
  001C6A  122dfeb6             move.b   -$14a(a5), d1
  001C6E  0281000000ff         andi.l   #$ff, d1
  001C74  206dfef4             movea.l  -$10c(a5), a0
  001C78  5288                 addq.l   #$1, a0
  001C7A  2008                 move.l   a0, d0
  001C7C  4ead070a             jsr      $70a(a5)                        ; -> CODE 21 JT221
  001C80  2b40fec0             move.l   d0, -$140(a5)
  001C84  486d070a             pea.l    $70a(a5)
  001C88  a9f1                 _UnloadSeg                               ; trap $A9F1
  001C8A  2e2dfec0             move.l   -$140(a5), d7
  001C8E  67000006             beq.w    loc_1C96
  001C92  4efa06f2             jmp      loc_2386(pc)

loc_1C96:
  001C96  53adfef4             subq.l   #$1, -$10c(a5)
  001C9A  42adfed0             clr.l    -$130(a5)

loc_1C9E:
  001C9E  486deda8             pea.l    -$1258(a5)
  001CA2  201f                 move.l   (a7)+, d0
  001CA4  222dfed0             move.l   -$130(a5), d1
  001CA8  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001CAC  2b40fec0             move.l   d0, -$140(a5)
  001CB0  2e2dfec0             move.l   -$140(a5), d7
  001CB4  67000006             beq.w    loc_1CBC
  001CB8  4efa06cc             jmp      loc_2386(pc)

loc_1CBC:
  001CBC  0c6dfff6edac         cmpi.w   #$fff6, -$1254(a5)
  001CC2  6f000006             ble.w    loc_1CCA
  001CC6  4efa0008             jmp      loc_1CD0(pc)

loc_1CCA:
  001CCA  52adfed0             addq.l   #$1, -$130(a5)
  001CCE  60ce                 bra.b    loc_1C9E

loc_1CD0:
  001CD0  206deda8             movea.l  -$1258(a5), a0
  001CD4  a02a                 _HUnlock                                 ; trap $A02A
  001CD6  102dfeb6             move.b   -$14a(a5), d0
  001CDA  5400                 addq.b   #$2, d0
  001CDC  0280000000ff         andi.l   #$ff, d0
  001CE2  91adedae             sub.l    d0, -$1252(a5)
  001CE6  486deda8             pea.l    -$1258(a5)
  001CEA  201f                 move.l   (a7)+, d0
  001CEC  222dfed0             move.l   -$130(a5), d1
  001CF0  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001CF4  2b40fec0             move.l   d0, -$140(a5)
  001CF8  2e2dfec0             move.l   -$140(a5), d7
  001CFC  67000006             beq.w    loc_1D04
  001D00  4efa0684             jmp      loc_2386(pc)

loc_1D04:
  001D04  486deda8             pea.l    -$1258(a5)
  001D08  201f                 move.l   (a7)+, d0
  001D0A  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001D0E  2b40fec0             move.l   d0, -$140(a5)
  001D12  2e2dfec0             move.l   -$140(a5), d7
  001D16  67000006             beq.w    loc_1D1E
  001D1A  4efa066a             jmp      loc_2386(pc)

loc_1D1E:
  001D1E  486deda8             pea.l    -$1258(a5)
  001D22  201f                 move.l   (a7)+, d0
  001D24  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001D28  2b40fec0             move.l   d0, -$140(a5)
  001D2C  4efa0658             jmp      loc_2386(pc)

loc_1D30:
  001D30  3b7cffe2edac         move.w   #$ffe2, -$1254(a5)
  001D36  1b7c005bedb2         move.b   #$5b, -$124e(a5)
  001D3C  1b7cffffedb3         move.b   #$ff, -$124d(a5)
  001D42  486deda8             pea.l    -$1258(a5)
  001D46  201f                 move.l   (a7)+, d0
  001D48  4281                 clr.l    d1
  001D4A  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001D4E  2b40fec0             move.l   d0, -$140(a5)
  001D52  4efa0632             jmp      loc_2386(pc)

loc_1D56:
  001D56  53adedae             subq.l   #$1, -$1252(a5)
  001D5A  486deda8             pea.l    -$1258(a5)
  001D5E  201f                 move.l   (a7)+, d0
  001D60  222dfed0             move.l   -$130(a5), d1
  001D64  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001D68  2b40fec0             move.l   d0, -$140(a5)
  001D6C  0c2d00d4feb6         cmpi.b   #$d4, -$14a(a5)
  001D72  66000026             bne.w    loc_1D9A
  001D76  206deda8             movea.l  -$1258(a5), a0
  001D7A  2050                 movea.l  (a0), a0
  001D7C  0ca8000000010010     cmpi.l   #$1, $10(a0)
  001D84  66000014             bne.w    loc_1D9A
  001D88  4ead0702             jsr      $702(a5)                        ; -> CODE 21 JT220
  001D8C  2b40fec0             move.l   d0, -$140(a5)
  001D90  486d0702             pea.l    $702(a5)
  001D94  a9f1                 _UnloadSeg                               ; trap $A9F1
  001D96  4efa05ee             jmp      loc_2386(pc)

loc_1D9A:
  001D9A  102dfeb6             move.b   -$14a(a5), d0
  001D9E  024000ff             andi.w   #$ff, d0
  001DA2  41edfbb2             lea.l    -$44e(a5), a0
  001DA6  02800000ffff         andi.l   #$ffff, d0
  001DAC  e388                 lsl.l    #$1, d0
  001DAE  d1c0                 adda.l   d0, a0
  001DB0  3010                 move.w   (a0), d0
  001DB2  02800000ffff         andi.l   #$ffff, d0
  001DB8  2b40fecc             move.l   d0, -$134(a5)
  001DBC  202dfecc             move.l   -$134(a5), d0
  001DC0  028000002000         andi.l   #$2000, d0
  001DC6  4a80                 tst.l    d0
  001DC8  6700002c             beq.w    loc_1DF6
  001DCC  206dfef4             movea.l  -$10c(a5), a0
  001DD0  1028ffff             move.b   -$1(a0), d0
  001DD4  024000ff             andi.w   #$ff, d0
  001DD8  41edfbb2             lea.l    -$44e(a5), a0
  001DDC  02800000ffff         andi.l   #$ffff, d0
  001DE2  e388                 lsl.l    #$1, d0
  001DE4  d1c0                 adda.l   d0, a0
  001DE6  3010                 move.w   (a0), d0
  001DE8  02400800             andi.w   #$800, d0
  001DEC  4a40                 tst.w    d0
  001DEE  67000006             beq.w    loc_1DF6
  001DF2  4efa0592             jmp      loc_2386(pc)

loc_1DF6:
  001DF6  202dfecc             move.l   -$134(a5), d0
  001DFA  028000000800         andi.l   #$800, d0
  001E00  4a80                 tst.l    d0
  001E02  670000b4             beq.w    loc_1EB8
  001E06  206dfef4             movea.l  -$10c(a5), a0
  001E0A  1028ffff             move.b   -$1(a0), d0
  001E0E  024000ff             andi.w   #$ff, d0
  001E12  41edfbb2             lea.l    -$44e(a5), a0
  001E16  02800000ffff         andi.l   #$ffff, d0
  001E1C  e388                 lsl.l    #$1, d0
  001E1E  d1c0                 adda.l   d0, a0
  001E20  3010                 move.w   (a0), d0
  001E22  02401000             andi.w   #$1000, d0
  001E26  4a40                 tst.w    d0
  001E28  6722                 beq.b    loc_1E4C
  001E2A  206dfef4             movea.l  -$10c(a5), a0
  001E2E  10280001             move.b   $1(a0), d0
  001E32  024000ff             andi.w   #$ff, d0
  001E36  41edfbb2             lea.l    -$44e(a5), a0
  001E3A  02800000ffff         andi.l   #$ffff, d0
  001E40  e388                 lsl.l    #$1, d0
  001E42  d1c0                 adda.l   d0, a0
  001E44  3010                 move.w   (a0), d0
  001E46  02402000             andi.w   #$2000, d0
  001E4A  4a40                 tst.w    d0

loc_1E4C:
  001E4C  6700006a             beq.w    loc_1EB8
  001E50  53adedae             subq.l   #$1, -$1252(a5)
  001E54  486deda8             pea.l    -$1258(a5)
  001E58  201f                 move.l   (a7)+, d0
  001E5A  222dfed0             move.l   -$130(a5), d1
  001E5E  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001E62  2b40fec0             move.l   d0, -$140(a5)
  001E66  3b7cffd7edac         move.w   #$ffd7, -$1254(a5)
  001E6C  1b6dfeb6edb2         move.b   -$14a(a5), -$124e(a5)
  001E72  1b7cffffedb3         move.b   #$ff, -$124d(a5)
  001E78  206dfef4             movea.l  -$10c(a5), a0
  001E7C  10280001             move.b   $1(a0), d0
  001E80  0280000000ff         andi.l   #$ff, d0
  001E86  2b40edae             move.l   d0, -$1252(a5)
  001E8A  202dedae             move.l   -$1252(a5), d0
  001E8E  e188                 lsl.l    #$8, d0
  001E90  2b40edae             move.l   d0, -$1252(a5)
  001E94  206dfef4             movea.l  -$10c(a5), a0
  001E98  1028ffff             move.b   -$1(a0), d0
  001E9C  0280000000ff         andi.l   #$ff, d0
  001EA2  81adedae             or.l     d0, -$1252(a5)
  001EA6  486deda8             pea.l    -$1258(a5)
  001EAA  201f                 move.l   (a7)+, d0
  001EAC  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  001EB0  2b40fec0             move.l   d0, -$140(a5)
  001EB4  4efa04d0             jmp      loc_2386(pc)

loc_1EB8:
  001EB8  202dfecc             move.l   -$134(a5), d0
  001EBC  028000000400         andi.l   #$400, d0
  001EC2  4a80                 tst.l    d0
  001EC4  67000074             beq.w    loc_1F3A
  001EC8  206dfef4             movea.l  -$10c(a5), a0
  001ECC  1028ffff             move.b   -$1(a0), d0
  001ED0  024000ff             andi.w   #$ff, d0
  001ED4  41edfbb2             lea.l    -$44e(a5), a0
  001ED8  02800000ffff         andi.l   #$ffff, d0
  001EDE  e388                 lsl.l    #$1, d0
  001EE0  d1c0                 adda.l   d0, a0
  001EE2  3010                 move.w   (a0), d0
  001EE4  02401000             andi.w   #$1000, d0
  001EE8  4a40                 tst.w    d0
  001EEA  6700004e             beq.w    loc_1F3A
  001EEE  53adedae             subq.l   #$1, -$1252(a5)
  001EF2  486deda8             pea.l    -$1258(a5)
  001EF6  201f                 move.l   (a7)+, d0
  001EF8  222dfed0             move.l   -$130(a5), d1
  001EFC  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001F00  2b40fec0             move.l   d0, -$140(a5)
  001F04  3b7cffd8edac         move.w   #$ffd8, -$1254(a5)
  001F0A  1b6dfeb6edb2         move.b   -$14a(a5), -$124e(a5)
  001F10  1b7cffffedb3         move.b   #$ff, -$124d(a5)
  001F16  206dfef4             movea.l  -$10c(a5), a0
  001F1A  1028ffff             move.b   -$1(a0), d0
  001F1E  0280000000ff         andi.l   #$ff, d0
  001F24  2b40edae             move.l   d0, -$1252(a5)
  001F28  486deda8             pea.l    -$1258(a5)
  001F2C  201f                 move.l   (a7)+, d0
  001F2E  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  001F32  2b40fec0             move.l   d0, -$140(a5)
  001F36  4efa044e             jmp      loc_2386(pc)

loc_1F3A:
  001F3A  202dfef4             move.l   -$10c(a5), d0
  001F3E  4eba044a             jsr      sub_238A(pc)
  001F42  4a80                 tst.l    d0
  001F44  6704                 beq.b    loc_1F4A
  001F46  70e2                 moveq    #$e2, d0
  001F48  6002                 bra.b    loc_1F4C

loc_1F4A:
  001F4A  70e1                 moveq    #$e1, d0

loc_1F4C:
  001F4C  3b40edac             move.w   d0, -$1254(a5)
  001F50  1b6dfeb6edb2         move.b   -$14a(a5), -$124e(a5)
  001F56  1b7cffffedb3         move.b   #$ff, -$124d(a5)
  001F5C  486deda8             pea.l    -$1258(a5)
  001F60  201f                 move.l   (a7)+, d0
  001F62  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  001F66  2b40fec0             move.l   d0, -$140(a5)
  001F6A  4efa005c             jmp      loc_1FC8(pc)

loc_1F6E:
  001F6E  024000ff             andi.w   #$ff, d0
  001F72  0640ffdb             addi.w   #$ffdb, d0
  001F76  6700f7cc             beq.w    loc_1744
  001F7A  5340                 subq.w   #$1, d0
  001F7C  6700f804             beq.w    loc_1782
  001F80  5540                 subq.w   #$2, d0
  001F82  6700fa7c             beq.w    loc_1A00
  001F86  5340                 subq.w   #$1, d0
  001F88  6700f992             beq.w    loc_191C
  001F8C  04400011             subi.w   #$11, d0
  001F90  6700f760             beq.w    loc_16F2
  001F94  5340                 subq.w   #$1, d0
  001F96  6700f9f6             beq.w    loc_198E
  001F9A  5b40                 subq.w   #$5, d0
  001F9C  6700f758             beq.w    loc_16F6
  001FA0  0440001b             subi.w   #$1b, d0
  001FA4  6700fb94             beq.w    loc_1B3A
  001FA8  5540                 subq.w   #$2, d0
  001FAA  6700fb1c             beq.w    loc_1AC8
  001FAE  04400026             subi.w   #$26, d0
  001FB2  6700fa4c             beq.w    loc_1A00
  001FB6  5340                 subq.w   #$1, d0
  001FB8  6700f962             beq.w    loc_191C
  001FBC  04400043             subi.w   #$43, d0
  001FC0  6700f74e             beq.w    loc_1710
  001FC4  6000fd90             bra.w    loc_1D56

loc_1FC8:
  001FC8  4efa03bc             jmp      loc_2386(pc)

loc_1FCC:
  001FCC  4eba0490             jsr      sub_245E(pc)
  001FD0  2b40fec0             move.l   d0, -$140(a5)
  001FD4  2e2dfec0             move.l   -$140(a5), d7
  001FD8  67000006             beq.w    loc_1FE0
  001FDC  4efa03a8             jmp      loc_2386(pc)

loc_1FE0:
  001FE0  0c6dfff9edac         cmpi.w   #$fff9, -$1254(a5)
  001FE6  6600001a             bne.w    loc_2002
  001FEA  206deda8             movea.l  -$1258(a5), a0
  001FEE  a02a                 _HUnlock                                 ; trap $A02A
  001FF0  486deda8             pea.l    -$1258(a5)
  001FF4  201f                 move.l   (a7)+, d0
  001FF6  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001FFA  2b40fec0             move.l   d0, -$140(a5)
  001FFE  4efa0386             jmp      loc_2386(pc)

loc_2002:
  002002  0c6dfffbedac         cmpi.w   #$fffb, -$1254(a5)
  002008  6600006c             bne.w    loc_2076
  00200C  41edf130             lea.l    -$ed0(a5), a0
  002010  302df12e             move.w   -$ed2(a5), d0
  002014  c1fc019a             muls.w   #$19a, d0
  002018  d1c0                 adda.l   d0, a0
  00201A  0c680001017e         cmpi.w   #$1, $17e(a0)
  002020  6c00000e             bge.w    loc_2030
  002024  2b7c0000000afec0     move.l   #$a, -$140(a5)
  00202C  4efa0358             jmp      loc_2386(pc)

loc_2030:
  002030  206deda8             movea.l  -$1258(a5), a0
  002034  a02a                 _HUnlock                                 ; trap $A02A
  002036  486deda8             pea.l    -$1258(a5)
  00203A  201f                 move.l   (a7)+, d0
  00203C  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  002040  2b40fec0             move.l   d0, -$140(a5)
  002044  2e2dfec0             move.l   -$140(a5), d7
  002048  67000006             beq.w    loc_2050
  00204C  4efa0338             jmp      loc_2386(pc)

loc_2050:
  002050  486deda8             pea.l    -$1258(a5)
  002054  201f                 move.l   (a7)+, d0
  002056  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  00205A  2b40fec0             move.l   d0, -$140(a5)
  00205E  41edf130             lea.l    -$ed0(a5), a0
  002062  302df12e             move.w   -$ed2(a5), d0
  002066  c1fc019a             muls.w   #$19a, d0
  00206A  d1c0                 adda.l   d0, a0
  00206C  08a800070198         bclr.b   #$7, $198(a0)
  002072  4efa0312             jmp      loc_2386(pc)

loc_2076:
  002076  41edf130             lea.l    -$ed0(a5), a0
  00207A  302df12e             move.w   -$ed2(a5), d0
  00207E  c1fc019a             muls.w   #$19a, d0
  002082  d1c0                 adda.l   d0, a0
  002084  082800070198         btst.b   #$7, $198(a0)
  00208A  6700001e             beq.w    loc_20AA
  00208E  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  002092  41edf130             lea.l    -$ed0(a5), a0
  002096  302df12e             move.w   -$ed2(a5), d0
  00209A  c1fc019a             muls.w   #$19a, d0
  00209E  d1c0                 adda.l   d0, a0
  0020A0  08a800070198         bclr.b   #$7, $198(a0)
  0020A6  4efa0034             jmp      loc_20DC(pc)

loc_20AA:
  0020AA  41edf130             lea.l    -$ed0(a5), a0
  0020AE  302df12e             move.w   -$ed2(a5), d0
  0020B2  c1fc019a             muls.w   #$19a, d0
  0020B6  d1c0                 adda.l   d0, a0
  0020B8  3e28017e             move.w   $17e(a0), d7
  0020BC  6700001e             beq.w    loc_20DC
  0020C0  4ead0a5a             jsr      $a5a(a5)                        ; -> CODE 45 JT327
  0020C4  2b40fec0             move.l   d0, -$140(a5)
  0020C8  2e2dfec0             move.l   -$140(a5), d7
  0020CC  67000006             beq.w    loc_20D4
  0020D0  4efa02b4             jmp      loc_2386(pc)

loc_20D4:
  0020D4  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0020D8  2b40fec0             move.l   d0, -$140(a5)

loc_20DC:
  0020DC  0c6dffffedac         cmpi.w   #$ffff, -$1254(a5)
  0020E2  661a                 bne.b    loc_20FE
  0020E4  41edf130             lea.l    -$ed0(a5), a0
  0020E8  302df12e             move.w   -$ed2(a5), d0
  0020EC  c1fc019a             muls.w   #$19a, d0
  0020F0  d1c0                 adda.l   d0, a0
  0020F2  3e28017e             move.w   $17e(a0), d7
  0020F6  6706                 beq.b    loc_20FE
  0020F8  103c0001             move.b   #$1, d0
  0020FC  6002                 bra.b    loc_2100

loc_20FE:
  0020FE  4200                 clr.b    d0

loc_2100:
  002100  4a00                 tst.b    d0
  002102  6700000a             beq.w    loc_210E
  002106  2b7c00000006fec0     move.l   #$6, -$140(a5)

loc_210E:
  00210E  2e2dfec0             move.l   -$140(a5), d7
  002112  67000006             beq.w    loc_211A
  002116  4efa026e             jmp      loc_2386(pc)

loc_211A:
  00211A  302dedac             move.w   -$1254(a5), d0
  00211E  4efa0056             jmp      loc_2176(pc)

loc_2122:
  002122  41edf130             lea.l    -$ed0(a5), a0
  002126  302df12e             move.w   -$ed2(a5), d0
  00212A  c1fc019a             muls.w   #$19a, d0
  00212E  d1c0                 adda.l   d0, a0
  002130  08a800020198         bclr.b   #$2, $198(a0)
  002136  206deda8             movea.l  -$1258(a5), a0
  00213A  a02a                 _HUnlock                                 ; trap $A02A
  00213C  486deda8             pea.l    -$1258(a5)
  002140  201f                 move.l   (a7)+, d0
  002142  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  002146  2b40fec0             move.l   d0, -$140(a5)
  00214A  2e2dfec0             move.l   -$140(a5), d7
  00214E  67000006             beq.w    loc_2156
  002152  4efa0232             jmp      loc_2386(pc)

loc_2156:
  002156  202deda8             move.l   -$1258(a5), d0
  00215A  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00215E  42adeda8             clr.l    -$1258(a5)
  002162  4efa0222             jmp      loc_2386(pc)

loc_2166:
  002166  2b7c00000006fec0     move.l   #$6, -$140(a5)
  00216E  4efa0216             jmp      loc_2386(pc)
  002172  4efa0022             jmp      loc_2196(pc)

loc_2176:
  002176  06400033             addi.w   #$33, d0
  00217A  67ea                 beq.b    loc_2166
  00217C  5340                 subq.w   #$1, d0
  00217E  67e6                 beq.b    loc_2166
  002180  04400009             subi.w   #$9, d0
  002184  67e0                 beq.b    loc_2166
  002186  0440000b             subi.w   #$b, d0
  00218A  67da                 beq.b    loc_2166
  00218C  0440001c             subi.w   #$1c, d0
  002190  6790                 beq.b    loc_2122
  002192  5340                 subq.w   #$1, d0
  002194  678c                 beq.b    loc_2122

loc_2196:
  002196  0c6dfff6edac         cmpi.w   #$fff6, -$1254(a5)
  00219C  6e00000e             bgt.w    loc_21AC
  0021A0  2b7c00000006fec0     move.l   #$6, -$140(a5)
  0021A8  4efa01dc             jmp      loc_2386(pc)

loc_21AC:
  0021AC  206deda8             movea.l  -$1258(a5), a0
  0021B0  a02a                 _HUnlock                                 ; trap $A02A
  0021B2  0c2d0001edb2         cmpi.b   #$1, -$124e(a5)
  0021B8  56c0                 sne.b    d0
  0021BA  4400                 neg.b    d0
  0021BC  4880                 ext.w    d0
  0021BE  02800000ffff         andi.l   #$ffff, d0
  0021C4  2b40febc             move.l   d0, -$144(a5)
  0021C8  2e2dfebc             move.l   -$144(a5), d7
  0021CC  67000006             beq.w    loc_21D4
  0021D0  526dedac             addq.w   #$1, -$1254(a5)

loc_21D4:
  0021D4  3e2dedac             move.w   -$1254(a5), d7
  0021D8  6f12                 ble.b    loc_21EC
  0021DA  102dedb3             move.b   -$124d(a5), d0
  0021DE  4880                 ext.w    d0
  0021E0  b06dedac             cmp.w    -$1254(a5), d0
  0021E4  6d06                 blt.b    loc_21EC
  0021E6  103c0001             move.b   #$1, d0
  0021EA  6002                 bra.b    loc_21EE

loc_21EC:
  0021EC  4200                 clr.b    d0

loc_21EE:
  0021EE  4a00                 tst.b    d0
  0021F0  6700007e             beq.w    loc_2270
  0021F4  222dfed0             move.l   -$130(a5), d1
  0021F8  5281                 addq.l   #$1, d1
  0021FA  486dfee8             pea.l    -$118(a5)
  0021FE  201f                 move.l   (a7)+, d0
  002200  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  002204  2b40fec0             move.l   d0, -$140(a5)
  002208  2b6dfee8fed4         move.l   -$118(a5), -$12c(a5)
  00220E  206dfed4             movea.l  -$12c(a5), a0
  002212  2050                 movea.l  (a0), a0
  002214  302dedac             move.w   -$1254(a5), d0
  002218  48c0                 ext.l    d0
  00221A  e588                 lsl.l    #$2, d0
  00221C  d1c0                 adda.l   d0, a0
  00221E  2b680018fed4         move.l   $18(a0), -$12c(a5)
  002224  206dfed4             movea.l  -$12c(a5), a0
  002228  2050                 movea.l  (a0), a0
  00222A  2b680010edae         move.l   $10(a0), -$1252(a5)
  002230  2b6dfed4eda8         move.l   -$12c(a5), -$1258(a5)
  002236  422dedb2             clr.b    -$124e(a5)
  00223A  486deda8             pea.l    -$1258(a5)
  00223E  201f                 move.l   (a7)+, d0
  002240  222dfed0             move.l   -$130(a5), d1
  002244  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  002248  2b40fec0             move.l   d0, -$140(a5)
  00224C  2e2dfebc             move.l   -$144(a5), d7
  002250  6700001a             beq.w    loc_226C
  002254  206dfed4             movea.l  -$12c(a5), a0
  002258  2050                 movea.l  (a0), a0
  00225A  082800030005         btst.b   #$3, $5(a0)
  002260  6700000a             beq.w    loc_226C
  002264  2b7c00000020fec0     move.l   #$20, -$140(a5)

loc_226C:
  00226C  4efa0118             jmp      loc_2386(pc)

loc_2270:
  002270  486deda8             pea.l    -$1258(a5)
  002274  201f                 move.l   (a7)+, d0
  002276  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  00227A  2b40fec0             move.l   d0, -$140(a5)
  00227E  486deda8             pea.l    -$1258(a5)
  002282  201f                 move.l   (a7)+, d0
  002284  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  002288  2b40fec0             move.l   d0, -$140(a5)
  00228C  206deda8             movea.l  -$1258(a5), a0
  002290  2050                 movea.l  (a0), a0
  002292  2b680014fee4         move.l   $14(a0), -$11c(a5)
  002298  206dfee4             movea.l  -$11c(a5), a0
  00229C  a029                 _HLock                                   ; trap $A029
  00229E  202dfee4             move.l   -$11c(a5), d0
  0022A2  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0022A6  2b40fec8             move.l   d0, -$138(a5)
  0022AA  206dfee4             movea.l  -$11c(a5), a0
  0022AE  2050                 movea.l  (a0), a0
  0022B0  226dfee4             movea.l  -$11c(a5), a1
  0022B4  2251                 movea.l  (a1), a1
  0022B6  1029000d             move.b   $d(a1), d0
  0022BA  e508                 lsl.b    #$2, d0
  0022BC  024000ff             andi.w   #$ff, d0
  0022C0  02800000ffff         andi.l   #$ffff, d0
  0022C6  d1c0                 adda.l   d0, a0
  0022C8  d1fc00000010         adda.l   #$10, a0
  0022CE  2b48fef8             move.l   a0, -$108(a5)

loc_22D2:
  0022D2  53adfec8             subq.l   #$1, -$138(a5)
  0022D6  202dfec8             move.l   -$138(a5), d0
  0022DA  5280                 addq.l   #$1, d0
  0022DC  4a80                 tst.l    d0
  0022DE  670000a0             beq.w    loc_2380
  0022E2  206dfef8             movea.l  -$108(a5), a0
  0022E6  2b50fee0             move.l   (a0), -$120(a5)
  0022EA  206dfee0             movea.l  -$120(a5), a0
  0022EE  2050                 movea.l  (a0), a0
  0022F0  082800020004         btst.b   #$2, $4(a0)
  0022F6  67000046             beq.w    loc_233E
  0022FA  202dfee0             move.l   -$120(a5), d0
  0022FE  4281                 clr.l    d1
  002300  4ead05ba             jsr      $5ba(a5)                        ; -> CODE 16 JT179
  002304  2b40fec0             move.l   d0, -$140(a5)
  002308  486d05ba             pea.l    $5ba(a5)
  00230C  a9f1                 _UnloadSeg                               ; trap $A9F1
  00230E  2e2dfec0             move.l   -$140(a5), d7
  002312  6700000c             beq.w    loc_2320
  002316  206dfee4             movea.l  -$11c(a5), a0
  00231A  a02a                 _HUnlock                                 ; trap $A02A
  00231C  4efa0068             jmp      loc_2386(pc)

loc_2320:
  002320  202dedb8             move.l   -$1248(a5), d0
  002324  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  002328  2b40fec0             move.l   d0, -$140(a5)
  00232C  2e2dfec0             move.l   -$140(a5), d7
  002330  6700000c             beq.w    loc_233E
  002334  206dfee4             movea.l  -$11c(a5), a0
  002338  a02a                 _HUnlock                                 ; trap $A02A
  00233A  4efa004a             jmp      loc_2386(pc)

loc_233E:
  00233E  206dfee0             movea.l  -$120(a5), a0
  002342  2050                 movea.l  (a0), a0
  002344  082800050004         btst.b   #$5, $4(a0)
  00234A  56c0                 sne.b    d0
  00234C  4400                 neg.b    d0
  00234E  4a00                 tst.b    d0
  002350  66000026             bne.w    loc_2378
  002354  206dfef8             movea.l  -$108(a5), a0
  002358  2010                 move.l   (a0), d0
  00235A  4281                 clr.l    d1
  00235C  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  002360  2b40fec0             move.l   d0, -$140(a5)
  002364  486d02e2             pea.l    $2e2(a5)
  002368  a9f1                 _UnloadSeg                               ; trap $A9F1
  00236A  206dfef8             movea.l  -$108(a5), a0
  00236E  2050                 movea.l  (a0), a0
  002370  2050                 movea.l  (a0), a0
  002372  08e800010005         bset.b   #$1, $5(a0)

loc_2378:
  002378  50adfef8             addq.l   #$8, -$108(a5)
  00237C  6000ff54             bra.w    loc_22D2

loc_2380:
  002380  206dfee4             movea.l  -$11c(a5), a0
  002384  a02a                 _HUnlock                                 ; trap $A02A

loc_2386:
  002386  4e5e                 unlk     a6
  002388  4e75                 rts

sub_238A:
  00238A  4e56ffc0             link.w   a6, #$ffc0
  00238E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  002394  206efff4             movea.l  -$c(a6), a0
  002398  0c1000d2             cmpi.b   #$d2, (a0)
  00239C  66000008             bne.w    loc_23A6
  0023A0  4280                 clr.l    d0

loc_23A2:
  0023A2  4e5e                 unlk     a6
  0023A4  4e75                 rts

loc_23A6:
  0023A6  53aefff4             subq.l   #$1, -$c(a6)
  0023AA  206efff4             movea.l  -$c(a6), a0
  0023AE  1c10                 move.b   (a0), d6
  0023B0  0c060025             cmpi.b   #$25, d6
  0023B4  66000006             bne.w    loc_23BC
  0023B8  7001                 moveq    #$1, d0
  0023BA  60e6                 bra.b    loc_23A2

loc_23BC:
  0023BC  0c060029             cmpi.b   #$29, d6
  0023C0  66000006             bne.w    loc_23C8
  0023C4  7002                 moveq    #$2, d0
  0023C6  60da                 bra.b    loc_23A2

loc_23C8:
  0023C8  0c06005d             cmpi.b   #$5d, d6
  0023CC  66000006             bne.w    loc_23D4
  0023D0  7003                 moveq    #$3, d0
  0023D2  60ce                 bra.b    loc_23A2

loc_23D4:
  0023D4  0c060026             cmpi.b   #$26, d6
  0023D8  67000006             beq.w    loc_23E0
  0023DC  4280                 clr.l    d0
  0023DE  60c2                 bra.b    loc_23A2

loc_23E0:
  0023E0  42aefff0             clr.l    -$10(a6)

loc_23E4:
  0023E4  53aefff4             subq.l   #$1, -$c(a6)
  0023E8  206efff4             movea.l  -$c(a6), a0
  0023EC  0c100026             cmpi.b   #$26, (a0)
  0023F0  67000008             beq.w    loc_23FA
  0023F4  52aefff0             addq.l   #$1, -$10(a6)
  0023F8  60ea                 bra.b    loc_23E4

loc_23FA:
  0023FA  2f06                 move.l   d6, -(a7)
  0023FC  206efff4             movea.l  -$c(a6), a0
  002400  4280                 clr.l    d0
  002402  5288                 addq.l   #$1, a0
  002404  2208                 move.l   a0, d1
  002406  242efff0             move.l   -$10(a6), d2
  00240A  486effe8             pea.l    -$18(a6)
  00240E  261f                 move.l   (a7)+, d3
  002410  4284                 clr.l    d4
  002412  4285                 clr.l    d5
  002414  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  002418  2c1f                 move.l   (a7)+, d6
  00241A  2d40ffec             move.l   d0, -$14(a6)
  00241E  2e2effec             move.l   -$14(a6), d7
  002422  67000008             beq.w    loc_242C
  002426  4280                 clr.l    d0
  002428  6000ff78             bra.w    loc_23A2

loc_242C:
  00242C  206effe8             movea.l  -$18(a6), a0
  002430  2050                 movea.l  (a0), a0
  002432  0c280008000c         cmpi.b   #$8, $c(a0)
  002438  67000008             beq.w    loc_2442
  00243C  7004                 moveq    #$4, d0
  00243E  6000ff62             bra.w    loc_23A2

loc_2442:
  002442  206effe8             movea.l  -$18(a6), a0
  002446  2050                 movea.l  (a0), a0
  002448  082800020004         btst.b   #$2, $4(a0)
  00244E  67000008             beq.w    loc_2458
  002452  7005                 moveq    #$5, d0
  002454  6000ff4c             bra.w    loc_23A2

loc_2458:
  002458  4280                 clr.l    d0
  00245A  6000ff46             bra.w    loc_23A2

sub_245E:
  00245E  4e56ffb8             link.w   a6, #$ffb8
  002462  2d4efffc             move.l   a6, -$4(a6)
  002466  42aeffe4             clr.l    -$1c(a6)

loc_246A:
  00246A  486effec             pea.l    -$14(a6)
  00246E  201f                 move.l   (a7)+, d0
  002470  4281                 clr.l    d1
  002472  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  002476  2d40ffe8             move.l   d0, -$18(a6)
  00247A  4a80                 tst.l    d0
  00247C  660000f6             bne.w    loc_2574
  002480  0c6effccfff0         cmpi.w   #$ffcc, -$10(a6)
  002486  67000006             beq.w    loc_248E
  00248A  4efa00e8             jmp      loc_2574(pc)

loc_248E:
  00248E  486effec             pea.l    -$14(a6)
  002492  201f                 move.l   (a7)+, d0
  002494  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  002498  2d40ffe8             move.l   d0, -$18(a6)
  00249C  2e2effe8             move.l   -$18(a6), d7
  0024A0  67000006             beq.w    loc_24A8
  0024A4  4efa00ce             jmp      loc_2574(pc)

loc_24A8:
  0024A8  2e2effe4             move.l   -$1c(a6), d7
  0024AC  6600002e             bne.w    loc_24DC
  0024B0  486effe4             pea.l    -$1c(a6)
  0024B4  201f                 move.l   (a7)+, d0
  0024B6  4281                 clr.l    d1
  0024B8  7406                 moveq    #$6, d2
  0024BA  7601                 moveq    #$1, d3
  0024BC  4284                 clr.l    d4
  0024BE  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0024C2  2d40ffe8             move.l   d0, -$18(a6)
  0024C6  486d0292             pea.l    $292(a5)
  0024CA  a9f1                 _UnloadSeg                               ; trap $A9F1
  0024CC  2e2effe8             move.l   -$18(a6), d7
  0024D0  6700000a             beq.w    loc_24DC
  0024D4  202effe8             move.l   -$18(a6), d0

loc_24D8:
  0024D8  4e5e                 unlk     a6
  0024DA  4e75                 rts

loc_24DC:
  0024DC  41edf130             lea.l    -$ed0(a5), a0
  0024E0  302df12e             move.w   -$ed2(a5), d0
  0024E4  c1fc019a             muls.w   #$19a, d0
  0024E8  d1c0                 adda.l   d0, a0
  0024EA  3028017e             move.w   $17e(a0), d0
  0024EE  4efa002c             jmp      loc_251C(pc)

loc_24F2:
  0024F2  42aeffe0             clr.l    -$20(a6)
  0024F6  4efa002e             jmp      loc_2526(pc)

loc_24FA:
  0024FA  486effe0             pea.l    -$20(a6)
  0024FE  201f                 move.l   (a7)+, d0
  002500  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  002504  2d40ffe8             move.l   d0, -$18(a6)
  002508  4efa001c             jmp      loc_2526(pc)

loc_250C:
  00250C  2d7c00000006ffe8     move.l   #$6, -$18(a6)
  002514  4efa0010             jmp      loc_2526(pc)
  002518  4efa000c             jmp      loc_2526(pc)

loc_251C:
  00251C  4a40                 tst.w    d0
  00251E  67d2                 beq.b    loc_24F2
  002520  5340                 subq.w   #$1, d0
  002522  67d6                 beq.b    loc_24FA
  002524  60e6                 bra.b    loc_250C

loc_2526:
  002526  41edf130             lea.l    -$ed0(a5), a0
  00252A  302df12e             move.w   -$ed2(a5), d0
  00252E  c1fc019a             muls.w   #$19a, d0
  002532  d1c0                 adda.l   d0, a0
  002534  102efff7             move.b   -$9(a6), d0
  002538  4880                 ext.w    d0
  00253A  3140017e             move.w   d0, $17e(a0)
  00253E  2e2effe8             move.l   -$18(a6), d7
  002542  67000006             beq.w    loc_254A
  002546  4efa002c             jmp      loc_2574(pc)

loc_254A:
  00254A  202effe4             move.l   -$1c(a6), d0
  00254E  486effe0             pea.l    -$20(a6)
  002552  221f                 move.l   (a7)+, d1
  002554  7404                 moveq    #$4, d2
  002556  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00255A  2d40ffe8             move.l   d0, -$18(a6)
  00255E  486d0212             pea.l    $212(a5)
  002562  a9f1                 _UnloadSeg                               ; trap $A9F1
  002564  2e2effe8             move.l   -$18(a6), d7
  002568  67000006             beq.w    loc_2570
  00256C  4efa0006             jmp      loc_2574(pc)

loc_2570:
  002570  6000fef8             bra.w    loc_246A

loc_2574:
  002574  0cae00000015ffe8     cmpi.l   #$15, -$18(a6)
  00257C  66000006             bne.w    loc_2584
  002580  42aeffe8             clr.l    -$18(a6)

loc_2584:
  002584  2e2effe4             move.l   -$1c(a6), d7
  002588  67000092             beq.w    loc_261C
  00258C  41edf130             lea.l    -$ed0(a5), a0
  002590  302df12e             move.w   -$ed2(a5), d0
  002594  c1fc019a             muls.w   #$19a, d0
  002598  d1c0                 adda.l   d0, a0
  00259A  3028017e             move.w   $17e(a0), d0
  00259E  4efa002c             jmp      loc_25CC(pc)

loc_25A2:
  0025A2  42aeffe0             clr.l    -$20(a6)
  0025A6  4efa002e             jmp      loc_25D6(pc)

loc_25AA:
  0025AA  486effe0             pea.l    -$20(a6)
  0025AE  201f                 move.l   (a7)+, d0
  0025B0  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  0025B4  2d40ffe8             move.l   d0, -$18(a6)
  0025B8  4efa001c             jmp      loc_25D6(pc)

loc_25BC:
  0025BC  2d7c00000006ffe8     move.l   #$6, -$18(a6)
  0025C4  4efa0010             jmp      loc_25D6(pc)
  0025C8  4efa000c             jmp      loc_25D6(pc)

loc_25CC:
  0025CC  4a40                 tst.w    d0
  0025CE  67d2                 beq.b    loc_25A2
  0025D0  5340                 subq.w   #$1, d0
  0025D2  67d6                 beq.b    loc_25AA
  0025D4  60e6                 bra.b    loc_25BC

loc_25D6:
  0025D6  2e2effe8             move.l   -$18(a6), d7
  0025DA  6700000a             beq.w    loc_25E6
  0025DE  202effe8             move.l   -$18(a6), d0
  0025E2  6000fef4             bra.w    loc_24D8

loc_25E6:
  0025E6  202effe4             move.l   -$1c(a6), d0
  0025EA  486effe0             pea.l    -$20(a6)
  0025EE  221f                 move.l   (a7)+, d1
  0025F0  7404                 moveq    #$4, d2
  0025F2  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  0025F6  2d40ffe8             move.l   d0, -$18(a6)
  0025FA  486d0212             pea.l    $212(a5)
  0025FE  a9f1                 _UnloadSeg                               ; trap $A9F1
  002600  2e2effe8             move.l   -$18(a6), d7
  002604  6700000a             beq.w    loc_2610
  002608  202effe8             move.l   -$18(a6), d0
  00260C  6000feca             bra.w    loc_24D8

loc_2610:
  002610  202effe4             move.l   -$1c(a6), d0
  002614  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  002618  2d40ffe8             move.l   d0, -$18(a6)

loc_261C:
  00261C  202effe8             move.l   -$18(a6), d0
  002620  6000feb6             bra.w    loc_24D8

JT1:
  002624  4e56ffae             link.w   a6, #$ffae
  002628  2d4efffc             move.l   a6, -$4(a6)
  00262C  4ead01da             jsr      $1da(a5)                        ; -> CODE 4 JT55
  002630  42aeffea             clr.l    -$16(a6)
  002634  486effee             pea.l    -$12(a6)
  002638  a874                 _GetPort                                 ; trap $A874
  00263A  302df12e             move.w   -$ed2(a5), d0
  00263E  48c0                 ext.l    d0
  002640  2d40ffe6             move.l   d0, -$1a(a6)
  002644  302df79c             move.w   -$864(a5), d0
  002648  48c0                 ext.l    d0
  00264A  2d40ffe2             move.l   d0, -$1e(a6)
  00264E  a9b4                 _SystemTask                              ; trap $A9B4
  002650  42a7                 clr.l    -(a7)
  002652  a924                 _FrontWindow                             ; trap $A924
  002654  205f                 movea.l  (a7)+, a0
  002656  2d48fff4             move.l   a0, -$c(a6)
  00265A  206efff4             movea.l  -$c(a6), a0
  00265E  3d68006cfff2         move.w   $6c(a0), -$e(a6)
  002664  3e2efff2             move.w   -$e(a6), d7
  002668  6c000022             bge.w    loc_268C
  00266C  1e2dee1e             move.b   -$11e2(a5), d7
  002670  66000016             bne.w    loc_2688
  002674  1b7cffffee1e         move.b   #$ff, -$11e2(a5)
  00267A  2f2dee12             move.l   -$11ee(a5), -(a7)
  00267E  4267                 clr.w    -(a7)
  002680  a93a                 _DisableItem                             ; trap $A93A
  002682  a937                 _DrawMenuBar                             ; trap $A937
  002684  4ead019a             jsr      $19a(a5)                        ; -> CODE 2 JT47

loc_2688:
  002688  4efa00d0             jmp      loc_275A(pc)

loc_268C:
  00268C  302efff2             move.w   -$e(a6), d0
  002690  4efa0054             jmp      loc_26E6(pc)

loc_2694:
  002694  42a7                 clr.l    -(a7)
  002696  2f2efff4             move.l   -$c(a6), -(a7)
  00269A  a917                 _GetWRefCon                              ; trap $A917
  00269C  201f                 move.l   (a7)+, d0
  00269E  41edf130             lea.l    -$ed0(a5), a0
  0026A2  223c0000019a         move.l   #$19a, d1
  0026A8  4ebada86             jsr      LMULS(pc)
  0026AC  d1c1                 adda.l   d1, a0
  0026AE  2f2800a4             move.l   $a4(a0), -(a7)
  0026B2  a9da                 _TEIdle                                  ; trap $A9DA
  0026B4  4efa0054             jmp      loc_270A(pc)

loc_26B8:
  0026B8  42a7                 clr.l    -(a7)
  0026BA  2f2efff4             move.l   -$c(a6), -(a7)
  0026BE  a917                 _GetWRefCon                              ; trap $A917
  0026C0  201f                 move.l   (a7)+, d0
  0026C2  41edf79e             lea.l    -$862(a5), a0
  0026C6  223c000000d2         move.l   #$d2, d1
  0026CC  4ebada62             jsr      LMULS(pc)
  0026D0  d1c1                 adda.l   d1, a0
  0026D2  2f2800b4             move.l   $b4(a0), -(a7)
  0026D6  a9da                 _TEIdle                                  ; trap $A9DA
  0026D8  4efa0030             jmp      loc_270A(pc)

loc_26DC:
  0026DC  a850                 _InitCursor                              ; trap $A850
  0026DE  4efa007a             jmp      loc_275A(pc)
  0026E2  4efa0026             jmp      loc_270A(pc)

loc_26E6:
  0026E6  0640fffe             addi.w   #$fffe, d0
  0026EA  67f0                 beq.b    loc_26DC
  0026EC  0440007e             subi.w   #$7e, d0
  0026F0  67a2                 beq.b    loc_2694
  0026F2  5340                 subq.w   #$1, d0
  0026F4  67e6                 beq.b    loc_26DC
  0026F6  5340                 subq.w   #$1, d0
  0026F8  67e2                 beq.b    loc_26DC
  0026FA  5340                 subq.w   #$1, d0
  0026FC  67de                 beq.b    loc_26DC
  0026FE  5340                 subq.w   #$1, d0
  002700  67b6                 beq.b    loc_26B8
  002702  5340                 subq.w   #$1, d0
  002704  67b2                 beq.b    loc_26B8
  002706  5340                 subq.w   #$1, d0
  002708  67d2                 beq.b    loc_26DC

loc_270A:
  00270A  2f2efff4             move.l   -$c(a6), -(a7)
  00270E  a873                 _SetPort                                 ; trap $A873
  002710  206efff4             movea.l  -$c(a6), a0
  002714  2d680010ffda         move.l   $10(a0), -$26(a6)
  00271A  2d680014ffde         move.l   $14(a0), -$22(a6)
  002720  046e000fffe0         subi.w   #$f, -$20(a6)
  002726  046e000fffde         subi.w   #$f, -$22(a6)
  00272C  486effd6             pea.l    -$2a(a6)
  002730  a972                 _GetMouse                                ; trap $A972
  002732  4227                 clr.b    -(a7)
  002734  2f2effd6             move.l   -$2a(a6), -(a7)
  002738  486effda             pea.l    -$26(a6)
  00273C  a8ad                 _PtInRect                                ; trap $A8AD
  00273E  101f                 move.b   (a7)+, d0
  002740  4a00                 tst.b    d0
  002742  67000014             beq.w    loc_2758
  002746  42a7                 clr.l    -(a7)
  002748  3f3c0001             move.w   #$1, -(a7)
  00274C  a9b9                 _GetCursor                               ; trap $A9B9
  00274E  205f                 movea.l  (a7)+, a0
  002750  2f10                 move.l   (a0), -(a7)
  002752  a851                 _SetCursor                               ; trap $A851
  002754  4efa0004             jmp      loc_275A(pc)

loc_2758:
  002758  a850                 _InitCursor                              ; trap $A850

loc_275A:
  00275A  4227                 clr.b    -(a7)
  00275C  3f3cffff             move.w   #$ffff, -(a7)
  002760  486ded7c             pea.l    -$1284(a5)
  002764  a970                 _GetNextEvent                            ; trap $A970
  002766  101f                 move.b   (a7)+, d0
  002768  4a00                 tst.b    d0
  00276A  6600000c             bne.w    loc_2778
  00276E  3e2ded7c             move.w   -$1284(a5), d7
  002772  67000004             beq.w    loc_2778
  002776  60e2                 bra.b    loc_275A

loc_2778:
  002778  302ded7c             move.w   -$1284(a5), d0
  00277C  4efa00d8             jmp      loc_2856(pc)
  002780  302ded8a             move.w   -$1276(a5), d0
  002784  02400100             andi.w   #$100, d0
  002788  4a40                 tst.w    d0
  00278A  67000006             beq.w    loc_2792
  00278E  4efa00fa             jmp      loc_288A(pc)

loc_2792:
  002792  4eba0b96             jsr      sub_332A(pc)
  002796  2d40ffea             move.l   d0, -$16(a6)
  00279A  4efa00ee             jmp      loc_288A(pc)
  00279E  4eba0104             jsr      sub_28A4(pc)
  0027A2  2d40ffea             move.l   d0, -$16(a6)
  0027A6  4efa00e2             jmp      loc_288A(pc)
  0027AA  302ded8a             move.w   -$1276(a5), d0
  0027AE  02400001             andi.w   #$1, d0
  0027B2  4a40                 tst.w    d0
  0027B4  6700000a             beq.w    loc_27C0
  0027B8  4ead01ca             jsr      $1ca(a5)                        ; -> CODE 4 JT53
  0027BC  4efa0006             jmp      loc_27C4(pc)

loc_27C0:
  0027C0  4ead01e2             jsr      $1e2(a5)                        ; -> CODE 4 JT56

loc_27C4:
  0027C4  486d01ca             pea.l    $1ca(a5)
  0027C8  a9f1                 _UnloadSeg                               ; trap $A9F1
  0027CA  4efa00be             jmp      loc_288A(pc)
  0027CE  4ead01a2             jsr      $1a2(a5)                        ; -> CODE 3 JT48
  0027D2  486d01a2             pea.l    $1a2(a5)
  0027D6  a9f1                 _UnloadSeg                               ; trap $A9F1
  0027D8  4efa00b0             jmp      loc_288A(pc)
  0027DC  4ead01ba             jsr      $1ba(a5)                        ; -> CODE 3 JT51
  0027E0  486d01ba             pea.l    $1ba(a5)
  0027E4  a9f1                 _UnloadSeg                               ; trap $A9F1
  0027E6  4efa00a2             jmp      loc_288A(pc)
  0027EA  2d7c0000000dffea     move.l   #$d, -$16(a6)
  0027F2  4efa0096             jmp      loc_288A(pc)
  0027F6  4ead01aa             jsr      $1aa(a5)                        ; -> CODE 3 JT49
  0027FA  486d01aa             pea.l    $1aa(a5)
  0027FE  a9f1                 _UnloadSeg                               ; trap $A9F1
  002800  4efa0088             jmp      loc_288A(pc)
  002804  202ded7e             move.l   -$1282(a5), d0
  002808  028000000001         andi.l   #$1, d0
  00280E  4a80                 tst.l    d0
  002810  67000022             beq.w    loc_2834
  002814  202ded7e             move.l   -$1282(a5), d0
  002818  028000000002         andi.l   #$2, d0
  00281E  4a80                 tst.l    d0
  002820  6700000a             beq.w    loc_282C
  002824  426dee2a             clr.w    -$11d6(a5)
  002828  4ead04ca             jsr      $4ca(a5)                        ; -> CODE 13 JT149

loc_282C:
  00282C  426dedd0             clr.w    -$1230(a5)
  002830  4efa001c             jmp      loc_284E(pc)

loc_2834:
  002834  202ded7e             move.l   -$1282(a5), d0
  002838  028000000002         andi.l   #$2, d0
  00283E  4a80                 tst.l    d0
  002840  67000006             beq.w    loc_2848
  002844  4ead019a             jsr      $19a(a5)                        ; -> CODE 2 JT47

loc_2848:
  002848  3b7cffffedd0         move.w   #$ffff, -$1230(a5)

loc_284E:
  00284E  4efa003a             jmp      loc_288A(pc)
  002852  4efa0036             jmp      loc_288A(pc)

loc_2856:
  002856  0640ffff             addi.w   #$ffff, d0
  00285A  0c40000e             cmpi.w   #$e, d0
  00285E  6200002a             bhi.w    loc_288A
  002862  e348                 lsl.w    #$1, d0
  002864  303b0006             move.w   $286c(pc, d0.w), d0
  002868  4efb0002             jmp      $286c(pc, d0.w)
  00286C  ff32                 dc.w     $ff32
  00286E  001eff26             ori.b    #$26, (a6)+
  002872  001eff14             ori.b    #$14, (a6)+
  002876  ff62                 dc.w     $ff62
  002878  ff70                 dc.w     $ff70
  00287A  ff3e                 dc.w     $ff3e
  00287C  ff7e                 dc.w     $ff7e
  00287E  001eff8a             ori.b    #$8a, (a6)+
  002882  001e001e             ori.b    #$1e, (a6)+
  002886  001eff98             ori.b    #$98, (a6)+

loc_288A:
  00288A  2f2effee             move.l   -$12(a6), -(a7)
  00288E  a873                 _SetPort                                 ; trap $A873
  002890  3b6effe8f12e         move.w   -$18(a6), -$ed2(a5)
  002896  3b6effe4f79c         move.w   -$1c(a6), -$864(a5)
  00289C  202effea             move.l   -$16(a6), d0
  0028A0  4e5e                 unlk     a6
  0028A2  4e75                 rts

sub_28A4:
  0028A4  4e56ffcc             link.w   a6, #$ffcc
  0028A8  2d4efffc             move.l   a6, -$4(a6)
  0028AC  42aefff4             clr.l    -$c(a6)
  0028B0  4267                 clr.w    -(a7)
  0028B2  2f2ded86             move.l   -$127a(a5), -(a7)
  0028B6  486ded9c             pea.l    -$1264(a5)
  0028BA  a92c                 _FindWindow                              ; trap $A92C
  0028BC  301f                 move.w   (a7)+, d0
  0028BE  4efa0616             jmp      loc_2ED6(pc)
  0028C2  4ead018a             jsr      $18a(a5)                        ; -> CODE 2 JT45
  0028C6  486d018a             pea.l    $18a(a5)
  0028CA  a9f1                 _UnloadSeg                               ; trap $A9F1
  0028CC  42a7                 clr.l    -(a7)
  0028CE  2f2ded86             move.l   -$127a(a5), -(a7)
  0028D2  a93d                 _MenuSelect                              ; trap $A93D
  0028D4  201f                 move.l   (a7)+, d0
  0028D6  2b40ee16             move.l   d0, -$11ea(a5)
  0028DA  4267                 clr.w    -(a7)
  0028DC  2f2dee16             move.l   -$11ea(a5), -(a7)
  0028E0  a86a                 _HiWord                                  ; trap $A86A
  0028E2  301f                 move.w   (a7)+, d0
  0028E4  4a40                 tst.w    d0
  0028E6  67000014             beq.w    loc_28FC
  0028EA  202dee16             move.l   -$11ea(a5), d0
  0028EE  4ead01ea             jsr      $1ea(a5)                        ; -> CODE 4 JT57
  0028F2  2d40fff4             move.l   d0, -$c(a6)
  0028F6  486d01ea             pea.l    $1ea(a5)
  0028FA  a9f1                 _UnloadSeg                               ; trap $A9F1

loc_28FC:
  0028FC  4efa05fe             jmp      loc_2EFC(pc)
  002900  486ded7c             pea.l    -$1284(a5)
  002904  2f2ded9c             move.l   -$1264(a5), -(a7)
  002908  a9b3                 _SystemClick                             ; trap $A9B3
  00290A  4efa05f0             jmp      loc_2EFC(pc)
  00290E  4eba09e0             jsr      sub_32F0(pc)
  002912  4a80                 tst.l    d0
  002914  67000010             beq.w    loc_2926
  002918  4ead01c2             jsr      $1c2(a5)                        ; -> CODE 4 JT52
  00291C  4a80                 tst.l    d0
  00291E  67000006             beq.w    loc_2926
  002922  4efa05d8             jmp      loc_2EFC(pc)

loc_2926:
  002926  2f2ded9c             move.l   -$1264(a5), -(a7)
  00292A  2f2ded86             move.l   -$127a(a5), -(a7)
  00292E  486dedee             pea.l    -$1212(a5)
  002932  a925                 _DragWindow                              ; trap $A925
  002934  4efa05c6             jmp      loc_2EFC(pc)
  002938  2f2ded9c             move.l   -$1264(a5), -(a7)
  00293C  a873                 _SetPort                                 ; trap $A873
  00293E  4eba09b0             jsr      sub_32F0(pc)
  002942  4a80                 tst.l    d0
  002944  67000010             beq.w    loc_2956
  002948  4ead01c2             jsr      $1c2(a5)                        ; -> CODE 4 JT52
  00294C  4a80                 tst.l    d0
  00294E  67000006             beq.w    loc_2956
  002952  4efa05a8             jmp      loc_2EFC(pc)

loc_2956:
  002956  defcfffc             adda.w   #$fffc, a7
  00295A  42a7                 clr.l    -(a7)
  00295C  2f2ded9c             move.l   -$1264(a5), -(a7)
  002960  2f2ded86             move.l   -$127a(a5), -(a7)
  002964  486dedfe             pea.l    -$1202(a5)
  002968  a92b                 _GrowWindow                              ; trap $A92B
  00296A  201f                 move.l   (a7)+, d0
  00296C  2d40ffc8             move.l   d0, -$38(a6)
  002970  2e2effc8             move.l   -$38(a6), d7
  002974  6700000e             beq.w    loc_2984
  002978  202ded9c             move.l   -$1264(a5), d0
  00297C  222effc8             move.l   -$38(a6), d1
  002980  4ead01fa             jsr      $1fa(a5)                        ; -> CODE 4 JT59

loc_2984:
  002984  584f                 addq.w   #$4, a7
  002986  4efa0574             jmp      loc_2EFC(pc)
  00298A  4227                 clr.b    -(a7)
  00298C  2f2ded9c             move.l   -$1264(a5), -(a7)
  002990  2f2ded86             move.l   -$127a(a5), -(a7)
  002994  a91e                 _TrackGoAway                             ; trap $A91E
  002996  101f                 move.b   (a7)+, d0
  002998  4a00                 tst.b    d0
  00299A  67000006             beq.w    loc_29A2
  00299E  4ead02ea             jsr      $2ea(a5)                        ; -> CODE 6 JT89

loc_29A2:
  0029A2  4efa0558             jmp      loc_2EFC(pc)
  0029A6  4227                 clr.b    -(a7)
  0029A8  2f2ded9c             move.l   -$1264(a5), -(a7)
  0029AC  2f2ded86             move.l   -$127a(a5), -(a7)
  0029B0  3f3c0007             move.w   #$7, -(a7)
  0029B4  a83b                 _TrackBox                                ; trap $A83B
  0029B6  101f                 move.b   (a7)+, d0
  0029B8  4a00                 tst.b    d0
  0029BA  6700001a             beq.w    loc_29D6
  0029BE  2f2ded9c             move.l   -$1264(a5), -(a7)
  0029C2  3f3c0007             move.w   #$7, -(a7)
  0029C6  1f3cffff             move.b   #$ff, -(a7)
  0029CA  a83a                 _ZoomWindow                              ; trap $A83A
  0029CC  202ded9c             move.l   -$1264(a5), d0
  0029D0  4281                 clr.l    d1
  0029D2  4ead01fa             jsr      $1fa(a5)                        ; -> CODE 4 JT59

loc_29D6:
  0029D6  4efa0524             jmp      loc_2EFC(pc)
  0029DA  4227                 clr.b    -(a7)
  0029DC  2f2ded9c             move.l   -$1264(a5), -(a7)
  0029E0  2f2ded86             move.l   -$127a(a5), -(a7)
  0029E4  3f3c0008             move.w   #$8, -(a7)
  0029E8  a83b                 _TrackBox                                ; trap $A83B
  0029EA  101f                 move.b   (a7)+, d0
  0029EC  4a00                 tst.b    d0
  0029EE  6700001a             beq.w    loc_2A0A
  0029F2  2f2ded9c             move.l   -$1264(a5), -(a7)
  0029F6  3f3c0008             move.w   #$8, -(a7)
  0029FA  1f3cffff             move.b   #$ff, -(a7)
  0029FE  a83a                 _ZoomWindow                              ; trap $A83A
  002A00  202ded9c             move.l   -$1264(a5), d0
  002A04  4281                 clr.l    d1
  002A06  4ead01fa             jsr      $1fa(a5)                        ; -> CODE 4 JT59

loc_2A0A:
  002A0A  4efa04f0             jmp      loc_2EFC(pc)
  002A0E  206ded9c             movea.l  -$1264(a5), a0
  002A12  b1edfafe             cmpa.l   -$502(a5), a0
  002A16  66000014             bne.w    loc_2A2C
  002A1A  2f2ded9c             move.l   -$1264(a5), -(a7)
  002A1E  2f2ded86             move.l   -$127a(a5), -(a7)
  002A22  486dedee             pea.l    -$1212(a5)
  002A26  a925                 _DragWindow                              ; trap $A925
  002A28  4efa04d2             jmp      loc_2EFC(pc)

loc_2A2C:
  002A2C  42a7                 clr.l    -(a7)
  002A2E  a924                 _FrontWindow                             ; trap $A924
  002A30  205f                 movea.l  (a7)+, a0
  002A32  b1eded9c             cmpa.l   -$1264(a5), a0
  002A36  6700000c             beq.w    loc_2A44
  002A3A  2f2ded9c             move.l   -$1264(a5), -(a7)
  002A3E  a91f                 _SelectWindow                            ; trap $A91F
  002A40  4efa04ba             jmp      loc_2EFC(pc)

loc_2A44:
  002A44  2f2ded9c             move.l   -$1264(a5), -(a7)
  002A48  a873                 _SetPort                                 ; trap $A873
  002A4A  486ded86             pea.l    -$127a(a5)
  002A4E  a871                 _GlobalToLocal                           ; trap $A871
  002A50  4267                 clr.w    -(a7)
  002A52  2f2ded86             move.l   -$127a(a5), -(a7)
  002A56  2f2ded9c             move.l   -$1264(a5), -(a7)
  002A5A  486deda0             pea.l    -$1260(a5)
  002A5E  a96c                 _FindControl                             ; trap $A96C
  002A60  301f                 move.w   (a7)+, d0
  002A62  3b40eda4             move.w   d0, -$125c(a5)
  002A66  206ded9c             movea.l  -$1264(a5), a0
  002A6A  3028006c             move.w   $6c(a0), d0
  002A6E  4efa043c             jmp      loc_2EAC(pc)
  002A72  42a7                 clr.l    -(a7)
  002A74  2f2ded9c             move.l   -$1264(a5), -(a7)
  002A78  a917                 _GetWRefCon                              ; trap $A917
  002A7A  201f                 move.l   (a7)+, d0
  002A7C  3b40f12e             move.w   d0, -$ed2(a5)
  002A80  3e2deda4             move.w   -$125c(a5), d7
  002A84  6700010e             beq.w    loc_2B94
  002A88  41edf130             lea.l    -$ed0(a5), a0
  002A8C  302df12e             move.w   -$ed2(a5), d0
  002A90  c1fc019a             muls.w   #$19a, d0
  002A94  d1c0                 adda.l   d0, a0
  002A96  2b6800a4edbc         move.l   $a4(a0), -$1244(a5)
  002A9C  0c6d0081eda4         cmpi.w   #$81, -$125c(a5)
  002AA2  660000aa             bne.w    loc_2B4E
  002AA6  defcfffc             adda.w   #$fffc, a7
  002AAA  4267                 clr.w    -(a7)
  002AAC  2f2deda0             move.l   -$1260(a5), -(a7)
  002AB0  a960                 _GetControlValue                         ; trap $A960
  002AB2  301f                 move.w   (a7)+, d0
  002AB4  48c0                 ext.l    d0
  002AB6  2d40ffc8             move.l   d0, -$38(a6)
  002ABA  4267                 clr.w    -(a7)
  002ABC  2f2deda0             move.l   -$1260(a5), -(a7)
  002AC0  2f2ded86             move.l   -$127a(a5), -(a7)
  002AC4  42a7                 clr.l    -(a7)
  002AC6  a968                 _TrackControl                            ; trap $A968
  002AC8  301f                 move.w   (a7)+, d0
  002ACA  3b40eda4             move.w   d0, -$125c(a5)
  002ACE  3e2deda4             move.w   -$125c(a5), d7
  002AD2  67000074             beq.w    loc_2B48
  002AD6  41edf130             lea.l    -$ed0(a5), a0
  002ADA  302df12e             move.w   -$ed2(a5), d0
  002ADE  c1fc019a             muls.w   #$19a, d0
  002AE2  d1c0                 adda.l   d0, a0
  002AE4  226deda0             movea.l  -$1260(a5), a1
  002AE8  b3e80136             cmpa.l   $136(a0), a1
  002AEC  66000030             bne.w    loc_2B1E
  002AF0  4267                 clr.w    -(a7)
  002AF2  2f2deda0             move.l   -$1260(a5), -(a7)
  002AF6  a960                 _GetControlValue                         ; trap $A960
  002AF8  301f                 move.w   (a7)+, d0
  002AFA  48c0                 ext.l    d0
  002AFC  222effc8             move.l   -$38(a6), d1
  002B00  9280                 sub.l    d0, d1
  002B02  3f01                 move.w   d1, -(a7)
  002B04  4267                 clr.w    -(a7)
  002B06  41edf130             lea.l    -$ed0(a5), a0
  002B0A  302df12e             move.w   -$ed2(a5), d0
  002B0E  c1fc019a             muls.w   #$19a, d0
  002B12  d1c0                 adda.l   d0, a0
  002B14  2f2800a4             move.l   $a4(a0), -(a7)
  002B18  a9dd                 _TEScroll                                ; trap $A9DD
  002B1A  4efa002c             jmp      loc_2B48(pc)

loc_2B1E:
  002B1E  4267                 clr.w    -(a7)
  002B20  4267                 clr.w    -(a7)
  002B22  2f2deda0             move.l   -$1260(a5), -(a7)
  002B26  a960                 _GetControlValue                         ; trap $A960
  002B28  301f                 move.w   (a7)+, d0
  002B2A  48c0                 ext.l    d0
  002B2C  222effc8             move.l   -$38(a6), d1
  002B30  9280                 sub.l    d0, d1
  002B32  3f01                 move.w   d1, -(a7)
  002B34  41edf130             lea.l    -$ed0(a5), a0
  002B38  302df12e             move.w   -$ed2(a5), d0
  002B3C  c1fc019a             muls.w   #$19a, d0
  002B40  d1c0                 adda.l   d0, a0
  002B42  2f2800a4             move.l   $a4(a0), -(a7)
  002B46  a9dd                 _TEScroll                                ; trap $A9DD

loc_2B48:
  002B48  584f                 addq.w   #$4, a7
  002B4A  4efa0044             jmp      loc_2B90(pc)

loc_2B4E:
  002B4E  41edf130             lea.l    -$ed0(a5), a0
  002B52  302df12e             move.w   -$ed2(a5), d0
  002B56  c1fc019a             muls.w   #$19a, d0
  002B5A  d1c0                 adda.l   d0, a0
  002B5C  226deda0             movea.l  -$1260(a5), a1
  002B60  b3e80136             cmpa.l   $136(a0), a1
  002B64  66000018             bne.w    loc_2B7E
  002B68  4267                 clr.w    -(a7)
  002B6A  2f2deda0             move.l   -$1260(a5), -(a7)
  002B6E  2f2ded86             move.l   -$127a(a5), -(a7)
  002B72  487a04e6             pea.l    $305a(pc)
  002B76  a968                 _TrackControl                            ; trap $A968
  002B78  301f                 move.w   (a7)+, d0
  002B7A  4efa0014             jmp      loc_2B90(pc)

loc_2B7E:
  002B7E  4267                 clr.w    -(a7)
  002B80  2f2deda0             move.l   -$1260(a5), -(a7)
  002B84  2f2ded86             move.l   -$127a(a5), -(a7)
  002B88  487a062e             pea.l    $31b8(pc)
  002B8C  a968                 _TrackControl                            ; trap $A968
  002B8E  301f                 move.w   (a7)+, d0

loc_2B90:
  002B90  4efa002e             jmp      loc_2BC0(pc)

loc_2B94:
  002B94  2f2ded86             move.l   -$127a(a5), -(a7)
  002B98  302ded8a             move.w   -$1276(a5), d0
  002B9C  02400200             andi.w   #$200, d0
  002BA0  4a40                 tst.w    d0
  002BA2  6704                 beq.b    loc_2BA8
  002BA4  70ff                 moveq    #$ff, d0
  002BA6  6002                 bra.b    loc_2BAA

loc_2BA8:
  002BA8  4280                 clr.l    d0

loc_2BAA:
  002BAA  1f00                 move.b   d0, -(a7)
  002BAC  41edf130             lea.l    -$ed0(a5), a0
  002BB0  302df12e             move.w   -$ed2(a5), d0
  002BB4  c1fc019a             muls.w   #$19a, d0
  002BB8  d1c0                 adda.l   d0, a0
  002BBA  2f2800a4             move.l   $a4(a0), -(a7)
  002BBE  a9d4                 _TEClick                                 ; trap $A9D4

loc_2BC0:
  002BC0  4efa030c             jmp      loc_2ECE(pc)
  002BC4  3e2deda4             move.w   -$125c(a5), d7
  002BC8  670000d2             beq.w    loc_2C9C
  002BCC  2b6dee4aedbc         move.l   -$11b6(a5), -$1244(a5)
  002BD2  0c6d0081eda4         cmpi.w   #$81, -$125c(a5)
  002BD8  6600008e             bne.w    loc_2C68
  002BDC  defcfffc             adda.w   #$fffc, a7
  002BE0  4267                 clr.w    -(a7)
  002BE2  2f2deda0             move.l   -$1260(a5), -(a7)
  002BE6  a960                 _GetControlValue                         ; trap $A960
  002BE8  301f                 move.w   (a7)+, d0
  002BEA  48c0                 ext.l    d0
  002BEC  2d40ffc8             move.l   d0, -$38(a6)
  002BF0  4267                 clr.w    -(a7)
  002BF2  2f2deda0             move.l   -$1260(a5), -(a7)
  002BF6  2f2ded86             move.l   -$127a(a5), -(a7)
  002BFA  42a7                 clr.l    -(a7)
  002BFC  a968                 _TrackControl                            ; trap $A968
  002BFE  301f                 move.w   (a7)+, d0
  002C00  3b40eda4             move.w   d0, -$125c(a5)
  002C04  3e2deda4             move.w   -$125c(a5), d7
  002C08  67000058             beq.w    loc_2C62
  002C0C  206deda0             movea.l  -$1260(a5), a0
  002C10  b1edee42             cmpa.l   -$11be(a5), a0
  002C14  66000022             bne.w    loc_2C38
  002C18  4267                 clr.w    -(a7)
  002C1A  2f2deda0             move.l   -$1260(a5), -(a7)
  002C1E  a960                 _GetControlValue                         ; trap $A960
  002C20  301f                 move.w   (a7)+, d0
  002C22  48c0                 ext.l    d0
  002C24  222effc8             move.l   -$38(a6), d1
  002C28  9280                 sub.l    d0, d1
  002C2A  3f01                 move.w   d1, -(a7)
  002C2C  4267                 clr.w    -(a7)
  002C2E  2f2dee4a             move.l   -$11b6(a5), -(a7)
  002C32  a9dd                 _TEScroll                                ; trap $A9DD
  002C34  4efa001e             jmp      loc_2C54(pc)

loc_2C38:
  002C38  4267                 clr.w    -(a7)
  002C3A  4267                 clr.w    -(a7)
  002C3C  2f2deda0             move.l   -$1260(a5), -(a7)
  002C40  a960                 _GetControlValue                         ; trap $A960
  002C42  301f                 move.w   (a7)+, d0
  002C44  48c0                 ext.l    d0
  002C46  222effc8             move.l   -$38(a6), d1
  002C4A  9280                 sub.l    d0, d1
  002C4C  3f01                 move.w   d1, -(a7)
  002C4E  2f2dee4a             move.l   -$11b6(a5), -(a7)
  002C52  a9dd                 _TEScroll                                ; trap $A9DD

loc_2C54:
  002C54  0c6d0002ee2a         cmpi.w   #$2, -$11d6(a5)
  002C5A  66000006             bne.w    loc_2C62
  002C5E  4ead04ca             jsr      $4ca(a5)                        ; -> CODE 13 JT149

loc_2C62:
  002C62  584f                 addq.w   #$4, a7
  002C64  4efa0036             jmp      loc_2C9C(pc)

loc_2C68:
  002C68  206deda0             movea.l  -$1260(a5), a0
  002C6C  b1edee42             cmpa.l   -$11be(a5), a0
  002C70  66000018             bne.w    loc_2C8A
  002C74  4267                 clr.w    -(a7)
  002C76  2f2deda0             move.l   -$1260(a5), -(a7)
  002C7A  2f2ded86             move.l   -$127a(a5), -(a7)
  002C7E  487a03da             pea.l    $305a(pc)
  002C82  a968                 _TrackControl                            ; trap $A968
  002C84  301f                 move.w   (a7)+, d0
  002C86  4efa0014             jmp      loc_2C9C(pc)

loc_2C8A:
  002C8A  4267                 clr.w    -(a7)
  002C8C  2f2deda0             move.l   -$1260(a5), -(a7)
  002C90  2f2ded86             move.l   -$127a(a5), -(a7)
  002C94  487a0522             pea.l    $31b8(pc)
  002C98  a968                 _TrackControl                            ; trap $A968
  002C9A  301f                 move.w   (a7)+, d0

loc_2C9C:
  002C9C  4efa0230             jmp      loc_2ECE(pc)
  002CA0  3e2deda4             move.w   -$125c(a5), d7
  002CA4  67000116             beq.w    loc_2DBC
  002CA8  42a7                 clr.l    -(a7)
  002CAA  2f2ded9c             move.l   -$1264(a5), -(a7)
  002CAE  a917                 _GetWRefCon                              ; trap $A917
  002CB0  201f                 move.l   (a7)+, d0
  002CB2  3b40f79c             move.w   d0, -$864(a5)
  002CB6  41edf79e             lea.l    -$862(a5), a0
  002CBA  302df79c             move.w   -$864(a5), d0
  002CBE  c1fc00d2             muls.w   #$d2, d0
  002CC2  d1c0                 adda.l   d0, a0
  002CC4  2b6800b4edbc         move.l   $b4(a0), -$1244(a5)
  002CCA  0c6d0081eda4         cmpi.w   #$81, -$125c(a5)
  002CD0  660000a4             bne.w    loc_2D76
  002CD4  defcfffc             adda.w   #$fffc, a7
  002CD8  4267                 clr.w    -(a7)
  002CDA  2f2deda0             move.l   -$1260(a5), -(a7)
  002CDE  a960                 _GetControlValue                         ; trap $A960
  002CE0  301f                 move.w   (a7)+, d0
  002CE2  48c0                 ext.l    d0
  002CE4  2d40ffc8             move.l   d0, -$38(a6)
  002CE8  4267                 clr.w    -(a7)
  002CEA  2f2deda0             move.l   -$1260(a5), -(a7)
  002CEE  2f2ded86             move.l   -$127a(a5), -(a7)
  002CF2  42a7                 clr.l    -(a7)
  002CF4  a968                 _TrackControl                            ; trap $A968
  002CF6  301f                 move.w   (a7)+, d0
  002CF8  3b40eda4             move.w   d0, -$125c(a5)
  002CFC  3e2deda4             move.w   -$125c(a5), d7
  002D00  6700006e             beq.w    loc_2D70
  002D04  41edf79e             lea.l    -$862(a5), a0
  002D08  302df79c             move.w   -$864(a5), d0
  002D0C  c1fc00d2             muls.w   #$d2, d0
  002D10  d1c0                 adda.l   d0, a0
  002D12  226deda0             movea.l  -$1260(a5), a1
  002D16  b3e800c8             cmpa.l   $c8(a0), a1
  002D1A  66000022             bne.w    loc_2D3E
  002D1E  4267                 clr.w    -(a7)
  002D20  2f2deda0             move.l   -$1260(a5), -(a7)
  002D24  a960                 _GetControlValue                         ; trap $A960
  002D26  301f                 move.w   (a7)+, d0
  002D28  48c0                 ext.l    d0
  002D2A  222effc8             move.l   -$38(a6), d1
  002D2E  9280                 sub.l    d0, d1
  002D30  3f01                 move.w   d1, -(a7)
  002D32  4267                 clr.w    -(a7)
  002D34  2f2dedbc             move.l   -$1244(a5), -(a7)
  002D38  a9dd                 _TEScroll                                ; trap $A9DD
  002D3A  4efa0034             jmp      loc_2D70(pc)

loc_2D3E:
  002D3E  4267                 clr.w    -(a7)
  002D40  4267                 clr.w    -(a7)
  002D42  2f2deda0             move.l   -$1260(a5), -(a7)
  002D46  a960                 _GetControlValue                         ; trap $A960
  002D48  301f                 move.w   (a7)+, d0
  002D4A  48c0                 ext.l    d0
  002D4C  222effc8             move.l   -$38(a6), d1
  002D50  9280                 sub.l    d0, d1
  002D52  3f01                 move.w   d1, -(a7)
  002D54  2f2dedbc             move.l   -$1244(a5), -(a7)
  002D58  a9dd                 _TEScroll                                ; trap $A9DD
  002D5A  206ded9c             movea.l  -$1264(a5), a0
  002D5E  0c680084006c         cmpi.w   #$84, $6c(a0)
  002D64  6600000a             bne.w    loc_2D70
  002D68  202dedbc             move.l   -$1244(a5), d0
  002D6C  4ead0202             jsr      $202(a5)                        ; -> CODE 4 JT60

loc_2D70:
  002D70  584f                 addq.w   #$4, a7
  002D72  4efa0044             jmp      loc_2DB8(pc)

loc_2D76:
  002D76  41edf79e             lea.l    -$862(a5), a0
  002D7A  302df79c             move.w   -$864(a5), d0
  002D7E  c1fc00d2             muls.w   #$d2, d0
  002D82  d1c0                 adda.l   d0, a0
  002D84  226deda0             movea.l  -$1260(a5), a1
  002D88  b3e800c8             cmpa.l   $c8(a0), a1
  002D8C  66000018             bne.w    loc_2DA6
  002D90  4267                 clr.w    -(a7)
  002D92  2f2deda0             move.l   -$1260(a5), -(a7)
  002D96  2f2ded86             move.l   -$127a(a5), -(a7)
  002D9A  487a02be             pea.l    $305a(pc)
  002D9E  a968                 _TrackControl                            ; trap $A968
  002DA0  301f                 move.w   (a7)+, d0
  002DA2  4efa0014             jmp      loc_2DB8(pc)

loc_2DA6:
  002DA6  4267                 clr.w    -(a7)
  002DA8  2f2deda0             move.l   -$1260(a5), -(a7)
  002DAC  2f2ded86             move.l   -$127a(a5), -(a7)
  002DB0  487a0406             pea.l    $31b8(pc)
  002DB4  a968                 _TrackControl                            ; trap $A968
  002DB6  301f                 move.w   (a7)+, d0

loc_2DB8:
  002DB8  4efa002e             jmp      loc_2DE8(pc)

loc_2DBC:
  002DBC  2f2ded86             move.l   -$127a(a5), -(a7)
  002DC0  302ded8a             move.w   -$1276(a5), d0
  002DC4  02400200             andi.w   #$200, d0
  002DC8  4a40                 tst.w    d0
  002DCA  6704                 beq.b    loc_2DD0
  002DCC  70ff                 moveq    #$ff, d0
  002DCE  6002                 bra.b    loc_2DD2

loc_2DD0:
  002DD0  4280                 clr.l    d0

loc_2DD2:
  002DD2  1f00                 move.b   d0, -(a7)
  002DD4  41edf79e             lea.l    -$862(a5), a0
  002DD8  302df79c             move.w   -$864(a5), d0
  002DDC  c1fc00d2             muls.w   #$d2, d0
  002DE0  d1c0                 adda.l   d0, a0
  002DE2  2f2800b4             move.l   $b4(a0), -(a7)
  002DE6  a9d4                 _TEClick                                 ; trap $A9D4

loc_2DE8:
  002DE8  4efa00e4             jmp      loc_2ECE(pc)
  002DEC  3e2deda4             move.w   -$125c(a5), d7
  002DF0  67000076             beq.w    loc_2E68
  002DF4  2b6dfaf2edbc         move.l   -$50e(a5), -$1244(a5)
  002DFA  0c6d0081eda4         cmpi.w   #$81, -$125c(a5)
  002E00  66000054             bne.w    loc_2E56
  002E04  defcfffc             adda.w   #$fffc, a7
  002E08  4267                 clr.w    -(a7)
  002E0A  2f2deda0             move.l   -$1260(a5), -(a7)
  002E0E  a960                 _GetControlValue                         ; trap $A960
  002E10  301f                 move.w   (a7)+, d0
  002E12  48c0                 ext.l    d0
  002E14  2d40ffc8             move.l   d0, -$38(a6)
  002E18  4267                 clr.w    -(a7)
  002E1A  2f2deda0             move.l   -$1260(a5), -(a7)
  002E1E  2f2ded86             move.l   -$127a(a5), -(a7)
  002E22  42a7                 clr.l    -(a7)
  002E24  a968                 _TrackControl                            ; trap $A968
  002E26  301f                 move.w   (a7)+, d0
  002E28  3b40eda4             move.w   d0, -$125c(a5)
  002E2C  3e2deda4             move.w   -$125c(a5), d7
  002E30  6700001e             beq.w    loc_2E50
  002E34  4267                 clr.w    -(a7)
  002E36  4267                 clr.w    -(a7)
  002E38  2f2deda0             move.l   -$1260(a5), -(a7)
  002E3C  a960                 _GetControlValue                         ; trap $A960
  002E3E  301f                 move.w   (a7)+, d0
  002E40  48c0                 ext.l    d0
  002E42  222effc8             move.l   -$38(a6), d1
  002E46  9280                 sub.l    d0, d1
  002E48  3f01                 move.w   d1, -(a7)
  002E4A  2f2dfaf2             move.l   -$50e(a5), -(a7)
  002E4E  a9dd                 _TEScroll                                ; trap $A9DD

loc_2E50:
  002E50  584f                 addq.w   #$4, a7
  002E52  4efa0014             jmp      loc_2E68(pc)

loc_2E56:
  002E56  4267                 clr.w    -(a7)
  002E58  2f2deda0             move.l   -$1260(a5), -(a7)
  002E5C  2f2ded86             move.l   -$127a(a5), -(a7)
  002E60  487a0356             pea.l    $31b8(pc)
  002E64  a968                 _TrackControl                            ; trap $A968
  002E66  301f                 move.w   (a7)+, d0

loc_2E68:
  002E68  4efa0064             jmp      loc_2ECE(pc)
  002E6C  3e2deda4             move.w   -$125c(a5), d7
  002E70  67000032             beq.w    loc_2EA4
  002E74  0c6d0081eda4         cmpi.w   #$81, -$125c(a5)
  002E7A  66000016             bne.w    loc_2E92
  002E7E  4267                 clr.w    -(a7)
  002E80  2f2deda0             move.l   -$1260(a5), -(a7)
  002E84  2f2ded86             move.l   -$127a(a5), -(a7)
  002E88  42a7                 clr.l    -(a7)
  002E8A  a968                 _TrackControl                            ; trap $A968
  002E8C  301f                 move.w   (a7)+, d0
  002E8E  4efa0014             jmp      loc_2EA4(pc)

loc_2E92:
  002E92  4267                 clr.w    -(a7)
  002E94  2f2deda0             move.l   -$1260(a5), -(a7)
  002E98  2f2ded86             move.l   -$127a(a5), -(a7)
  002E9C  487a043c             pea.l    $32da(pc)
  002EA0  a968                 _TrackControl                            ; trap $A968
  002EA2  301f                 move.w   (a7)+, d0

loc_2EA4:
  002EA4  4efa0028             jmp      loc_2ECE(pc)
  002EA8  4efa0024             jmp      loc_2ECE(pc)

loc_2EAC:
  002EAC  0640ff80             addi.w   #$ff80, d0
  002EB0  0c400005             cmpi.w   #$5, d0
  002EB4  62000018             bhi.w    loc_2ECE
  002EB8  e348                 lsl.w    #$1, d0
  002EBA  303b0006             move.w   $2ec2(pc, d0.w), d0
  002EBE  4efb0002             jmp      $2ec2(pc, d0.w)
  002EC2  fbb0                 dc.w     $fbb0
  002EC4  fd02                 dc.w     $fd02
  002EC6  ffaa                 dc.w     $ffaa
  002EC8  ff2a                 dc.w     $ff2a
  002ECA  fdde                 dc.w     $fdde
  002ECC  fdde                 dc.w     $fdde

loc_2ECE:
  002ECE  4efa002c             jmp      loc_2EFC(pc)
  002ED2  4efa0028             jmp      loc_2EFC(pc)

loc_2ED6:
  002ED6  0640ffff             addi.w   #$ffff, d0
  002EDA  0c400007             cmpi.w   #$7, d0
  002EDE  6200001c             bhi.w    loc_2EFC
  002EE2  e348                 lsl.w    #$1, d0
  002EE4  303b0006             move.w   $2eec(pc, d0.w), d0
  002EE8  4efb0002             jmp      $2eec(pc, d0.w)
  002EEC  f9d6                 dc.w     $f9d6
  002EEE  fa14                 dc.w     $fa14
  002EF0  fb22                 dc.w     $fb22
  002EF2  fa22                 dc.w     $fa22
  002EF4  fa4c                 dc.w     $fa4c
  002EF6  fa9e                 dc.w     $fa9e
  002EF8  faba                 dc.w     $faba
  002EFA  faee                 dc.w     $faee

loc_2EFC:
  002EFC  41eded7c             lea.l    -$1284(a5), a0
  002F00  43eded8c             lea.l    -$1274(a5), a1
  002F04  7010                 moveq    #$10, d0
  002F06  a02e                 _BlockMove                               ; trap $A02E
  002F08  202efff4             move.l   -$c(a6), d0
  002F0C  4e5e                 unlk     a6
  002F0E  4e75                 rts

sub_2F10:
  002F10  4e56ffbc             link.w   a6, #$ffbc
  002F14  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  002F1A  302efff6             move.w   -$a(a6), d0
  002F1E  4efa0052             jmp      loc_2F72(pc)

loc_2F22:
  002F22  2d7c00000007ffec     move.l   #$7, -$14(a6)
  002F2A  2d7cffffffffffe8     move.l   #$ffffffff, -$18(a6)
  002F32  4efa0052             jmp      loc_2F86(pc)

loc_2F36:
  002F36  2d7cfffffff9ffec     move.l   #$fffffff9, -$14(a6)
  002F3E  42aeffe8             clr.l    -$18(a6)
  002F42  4efa0042             jmp      loc_2F86(pc)

loc_2F46:
  002F46  2d7c0000008cffec     move.l   #$8c, -$14(a6)
  002F4E  2d7cffffffffffe8     move.l   #$ffffffff, -$18(a6)
  002F56  4efa002e             jmp      loc_2F86(pc)

loc_2F5A:
  002F5A  2d7cffffff74ffec     move.l   #$ffffff74, -$14(a6)
  002F62  42aeffe8             clr.l    -$18(a6)
  002F66  4efa001e             jmp      loc_2F86(pc)

loc_2F6A:
  002F6A  42aeffec             clr.l    -$14(a6)
  002F6E  4efa0016             jmp      loc_2F86(pc)

loc_2F72:
  002F72  0640ffec             addi.w   #$ffec, d0
  002F76  67aa                 beq.b    loc_2F22
  002F78  5340                 subq.w   #$1, d0
  002F7A  67ba                 beq.b    loc_2F36
  002F7C  5340                 subq.w   #$1, d0
  002F7E  67c6                 beq.b    loc_2F46
  002F80  5340                 subq.w   #$1, d0
  002F82  67d6                 beq.b    loc_2F5A
  002F84  60e4                 bra.b    loc_2F6A

loc_2F86:
  002F86  4267                 clr.w    -(a7)
  002F88  2f2efff0             move.l   -$10(a6), -(a7)
  002F8C  a960                 _GetControlValue                         ; trap $A960
  002F8E  301f                 move.w   (a7)+, d0
  002F90  48c0                 ext.l    d0
  002F92  90aeffec             sub.l    -$14(a6), d0
  002F96  2d40ffe4             move.l   d0, -$1c(a6)
  002F9A  4267                 clr.w    -(a7)
  002F9C  2f2efff0             move.l   -$10(a6), -(a7)
  002FA0  a962                 _GetControlMaximum                       ; trap $A962
  002FA2  301f                 move.w   (a7)+, d0
  002FA4  48c0                 ext.l    d0
  002FA6  b0aeffe4             cmp.l    -$1c(a6), d0
  002FAA  6c000036             bge.w    loc_2FE2
  002FAE  4267                 clr.w    -(a7)
  002FB0  2f2efff0             move.l   -$10(a6), -(a7)
  002FB4  a962                 _GetControlMaximum                       ; trap $A962
  002FB6  301f                 move.w   (a7)+, d0
  002FB8  2f00                 move.l   d0, -(a7)
  002FBA  4267                 clr.w    -(a7)
  002FBC  2f2efff0             move.l   -$10(a6), -(a7)
  002FC0  a960                 _GetControlValue                         ; trap $A960
  002FC2  301f                 move.w   (a7)+, d0
  002FC4  221f                 move.l   (a7)+, d1
  002FC6  9041                 sub.w    d1, d0
  002FC8  48c0                 ext.l    d0
  002FCA  2d40ffec             move.l   d0, -$14(a6)
  002FCE  4267                 clr.w    -(a7)
  002FD0  2f2efff0             move.l   -$10(a6), -(a7)
  002FD4  a962                 _GetControlMaximum                       ; trap $A962
  002FD6  301f                 move.w   (a7)+, d0
  002FD8  48c0                 ext.l    d0
  002FDA  2d40ffe4             move.l   d0, -$1c(a6)
  002FDE  4efa0046             jmp      loc_3026(pc)

loc_2FE2:
  002FE2  4267                 clr.w    -(a7)
  002FE4  2f2efff0             move.l   -$10(a6), -(a7)
  002FE8  a961                 _GetControlMinimum                       ; trap $A961
  002FEA  301f                 move.w   (a7)+, d0
  002FEC  48c0                 ext.l    d0
  002FEE  b0aeffe4             cmp.l    -$1c(a6), d0
  002FF2  6f000032             ble.w    loc_3026
  002FF6  4267                 clr.w    -(a7)
  002FF8  2f2efff0             move.l   -$10(a6), -(a7)
  002FFC  a961                 _GetControlMinimum                       ; trap $A961
  002FFE  301f                 move.w   (a7)+, d0
  003000  2f00                 move.l   d0, -(a7)
  003002  4267                 clr.w    -(a7)
  003004  2f2efff0             move.l   -$10(a6), -(a7)
  003008  a960                 _GetControlValue                         ; trap $A960
  00300A  301f                 move.w   (a7)+, d0
  00300C  221f                 move.l   (a7)+, d1
  00300E  9041                 sub.w    d1, d0
  003010  48c0                 ext.l    d0
  003012  2d40ffec             move.l   d0, -$14(a6)
  003016  4267                 clr.w    -(a7)
  003018  2f2efff0             move.l   -$10(a6), -(a7)
  00301C  a961                 _GetControlMinimum                       ; trap $A961
  00301E  301f                 move.w   (a7)+, d0
  003020  48c0                 ext.l    d0
  003022  2d40ffe4             move.l   d0, -$1c(a6)

loc_3026:
  003026  2e2effec             move.l   -$14(a6), d7
  00302A  66000006             bne.w    loc_3032

loc_302E:
  00302E  4e5e                 unlk     a6
  003030  4e75                 rts

loc_3032:
  003032  3f2effee             move.w   -$12(a6), -(a7)
  003036  4267                 clr.w    -(a7)
  003038  2f2dedbc             move.l   -$1244(a5), -(a7)
  00303C  a9dd                 _TEScroll                                ; trap $A9DD
  00303E  2f2efff0             move.l   -$10(a6), -(a7)
  003042  3f2effe6             move.w   -$1a(a6), -(a7)
  003046  a963                 _SetControlValue                         ; trap $A963
  003048  206ded9c             movea.l  -$1264(a5), a0
  00304C  b1edee36             cmpa.l   -$11ca(a5), a0
  003050  66000006             bne.w    loc_3058
  003054  4ead04ca             jsr      $4ca(a5)                        ; -> CODE 13 JT149

loc_3058:
  003058  60d4                 bra.b    loc_302E
  00305A  205f                 movea.l  (a7)+, a0
  00305C  321f                 move.w   (a7)+, d1
  00305E  201f                 move.l   (a7)+, d0
  003060  2f08                 move.l   a0, -(a7)
  003062  48e71f18             movem.l  d3-d7/a3-a4, -(a7)
  003066  4ebafea8             jsr      sub_2F10(pc)
  00306A  4cdf18f8             movem.l  (a7)+, d3-d7/a3-a4
  00306E  4e75                 rts

sub_3070:
  003070  4e56ffbc             link.w   a6, #$ffbc
  003074  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  00307A  302efff6             move.w   -$a(a6), d0
  00307E  4efa003a             jmp      loc_30BA(pc)

loc_3082:
  003082  2d7c0000000cffec     move.l   #$c, -$14(a6)
  00308A  4efa0042             jmp      loc_30CE(pc)

loc_308E:
  00308E  2d7cfffffff4ffec     move.l   #$fffffff4, -$14(a6)
  003096  4efa0036             jmp      loc_30CE(pc)

loc_309A:
  00309A  2d7c00000078ffec     move.l   #$78, -$14(a6)
  0030A2  4efa002a             jmp      loc_30CE(pc)

loc_30A6:
  0030A6  2d7cffffff88ffec     move.l   #$ffffff88, -$14(a6)
  0030AE  4efa001e             jmp      loc_30CE(pc)

loc_30B2:
  0030B2  42aeffec             clr.l    -$14(a6)
  0030B6  4efa0016             jmp      loc_30CE(pc)

loc_30BA:
  0030BA  0640ffec             addi.w   #$ffec, d0
  0030BE  67c2                 beq.b    loc_3082
  0030C0  5340                 subq.w   #$1, d0
  0030C2  67ca                 beq.b    loc_308E
  0030C4  5340                 subq.w   #$1, d0
  0030C6  67d2                 beq.b    loc_309A
  0030C8  5340                 subq.w   #$1, d0
  0030CA  67da                 beq.b    loc_30A6
  0030CC  60e4                 bra.b    loc_30B2

loc_30CE:
  0030CE  4267                 clr.w    -(a7)
  0030D0  2f2efff0             move.l   -$10(a6), -(a7)
  0030D4  a960                 _GetControlValue                         ; trap $A960
  0030D6  301f                 move.w   (a7)+, d0
  0030D8  48c0                 ext.l    d0
  0030DA  90aeffec             sub.l    -$14(a6), d0
  0030DE  2d40ffe4             move.l   d0, -$1c(a6)
  0030E2  4267                 clr.w    -(a7)
  0030E4  2f2efff0             move.l   -$10(a6), -(a7)
  0030E8  a962                 _GetControlMaximum                       ; trap $A962
  0030EA  301f                 move.w   (a7)+, d0
  0030EC  48c0                 ext.l    d0
  0030EE  b0aeffe4             cmp.l    -$1c(a6), d0
  0030F2  6c000036             bge.w    loc_312A
  0030F6  4267                 clr.w    -(a7)
  0030F8  2f2efff0             move.l   -$10(a6), -(a7)
  0030FC  a962                 _GetControlMaximum                       ; trap $A962
  0030FE  301f                 move.w   (a7)+, d0
  003100  2f00                 move.l   d0, -(a7)
  003102  4267                 clr.w    -(a7)
  003104  2f2efff0             move.l   -$10(a6), -(a7)
  003108  a960                 _GetControlValue                         ; trap $A960
  00310A  301f                 move.w   (a7)+, d0
  00310C  221f                 move.l   (a7)+, d1
  00310E  9041                 sub.w    d1, d0
  003110  48c0                 ext.l    d0
  003112  2d40ffec             move.l   d0, -$14(a6)
  003116  4267                 clr.w    -(a7)
  003118  2f2efff0             move.l   -$10(a6), -(a7)
  00311C  a962                 _GetControlMaximum                       ; trap $A962
  00311E  301f                 move.w   (a7)+, d0
  003120  48c0                 ext.l    d0
  003122  2d40ffe4             move.l   d0, -$1c(a6)
  003126  4efa0046             jmp      loc_316E(pc)

loc_312A:
  00312A  4267                 clr.w    -(a7)
  00312C  2f2efff0             move.l   -$10(a6), -(a7)
  003130  a961                 _GetControlMinimum                       ; trap $A961
  003132  301f                 move.w   (a7)+, d0
  003134  48c0                 ext.l    d0
  003136  b0aeffe4             cmp.l    -$1c(a6), d0
  00313A  6f000032             ble.w    loc_316E
  00313E  4267                 clr.w    -(a7)
  003140  2f2efff0             move.l   -$10(a6), -(a7)
  003144  a961                 _GetControlMinimum                       ; trap $A961
  003146  301f                 move.w   (a7)+, d0
  003148  2f00                 move.l   d0, -(a7)
  00314A  4267                 clr.w    -(a7)
  00314C  2f2efff0             move.l   -$10(a6), -(a7)
  003150  a960                 _GetControlValue                         ; trap $A960
  003152  301f                 move.w   (a7)+, d0
  003154  221f                 move.l   (a7)+, d1
  003156  9041                 sub.w    d1, d0
  003158  48c0                 ext.l    d0
  00315A  2d40ffec             move.l   d0, -$14(a6)
  00315E  4267                 clr.w    -(a7)
  003160  2f2efff0             move.l   -$10(a6), -(a7)
  003164  a961                 _GetControlMinimum                       ; trap $A961
  003166  301f                 move.w   (a7)+, d0
  003168  48c0                 ext.l    d0
  00316A  2d40ffe4             move.l   d0, -$1c(a6)

loc_316E:
  00316E  2e2effec             move.l   -$14(a6), d7
  003172  66000006             bne.w    loc_317A

loc_3176:
  003176  4e5e                 unlk     a6
  003178  4e75                 rts

loc_317A:
  00317A  4267                 clr.w    -(a7)
  00317C  3f2effee             move.w   -$12(a6), -(a7)
  003180  2f2dedbc             move.l   -$1244(a5), -(a7)
  003184  a9dd                 _TEScroll                                ; trap $A9DD
  003186  206ded9c             movea.l  -$1264(a5), a0
  00318A  0c680084006c         cmpi.w   #$84, $6c(a0)
  003190  6600000a             bne.w    loc_319C
  003194  202dedbc             move.l   -$1244(a5), d0
  003198  4ead0202             jsr      $202(a5)                        ; -> CODE 4 JT60

loc_319C:
  00319C  2f2efff0             move.l   -$10(a6), -(a7)
  0031A0  3f2effe6             move.w   -$1a(a6), -(a7)
  0031A4  a963                 _SetControlValue                         ; trap $A963
  0031A6  206ded9c             movea.l  -$1264(a5), a0
  0031AA  b1edee36             cmpa.l   -$11ca(a5), a0
  0031AE  66000006             bne.w    loc_31B6
  0031B2  4ead04ca             jsr      $4ca(a5)                        ; -> CODE 13 JT149

loc_31B6:
  0031B6  60be                 bra.b    loc_3176
  0031B8  205f                 movea.l  (a7)+, a0
  0031BA  321f                 move.w   (a7)+, d1
  0031BC  201f                 move.l   (a7)+, d0
  0031BE  2f08                 move.l   a0, -(a7)
  0031C0  48e71f18             movem.l  d3-d7/a3-a4, -(a7)
  0031C4  4ebafeaa             jsr      sub_3070(pc)
  0031C8  4cdf18f8             movem.l  (a7)+, d3-d7/a3-a4
  0031CC  4e75                 rts

sub_31CE:
  0031CE  4e56ffbc             link.w   a6, #$ffbc
  0031D2  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  0031D8  302efff6             move.w   -$a(a6), d0
  0031DC  4efa003a             jmp      loc_3218(pc)

loc_31E0:
  0031E0  2d7c00000001ffec     move.l   #$1, -$14(a6)
  0031E8  4efa0042             jmp      loc_322C(pc)

loc_31EC:
  0031EC  2d7cffffffffffec     move.l   #$ffffffff, -$14(a6)
  0031F4  4efa0036             jmp      loc_322C(pc)

loc_31F8:
  0031F8  2d7c0000000affec     move.l   #$a, -$14(a6)
  003200  4efa002a             jmp      loc_322C(pc)

loc_3204:
  003204  2d7cfffffff6ffec     move.l   #$fffffff6, -$14(a6)
  00320C  4efa001e             jmp      loc_322C(pc)

loc_3210:
  003210  42aeffec             clr.l    -$14(a6)
  003214  4efa0016             jmp      loc_322C(pc)

loc_3218:
  003218  0640ffec             addi.w   #$ffec, d0
  00321C  67c2                 beq.b    loc_31E0
  00321E  5340                 subq.w   #$1, d0
  003220  67ca                 beq.b    loc_31EC
  003222  5340                 subq.w   #$1, d0
  003224  67d2                 beq.b    loc_31F8
  003226  5340                 subq.w   #$1, d0
  003228  67da                 beq.b    loc_3204
  00322A  60e4                 bra.b    loc_3210

loc_322C:
  00322C  4267                 clr.w    -(a7)
  00322E  2f2efff0             move.l   -$10(a6), -(a7)
  003232  a960                 _GetControlValue                         ; trap $A960
  003234  301f                 move.w   (a7)+, d0
  003236  48c0                 ext.l    d0
  003238  90aeffec             sub.l    -$14(a6), d0
  00323C  2d40ffe4             move.l   d0, -$1c(a6)
  003240  4267                 clr.w    -(a7)
  003242  2f2efff0             move.l   -$10(a6), -(a7)
  003246  a962                 _GetControlMaximum                       ; trap $A962
  003248  301f                 move.w   (a7)+, d0
  00324A  48c0                 ext.l    d0
  00324C  b0aeffe4             cmp.l    -$1c(a6), d0
  003250  6c000036             bge.w    loc_3288
  003254  4267                 clr.w    -(a7)
  003256  2f2efff0             move.l   -$10(a6), -(a7)
  00325A  a962                 _GetControlMaximum                       ; trap $A962
  00325C  301f                 move.w   (a7)+, d0
  00325E  2f00                 move.l   d0, -(a7)
  003260  4267                 clr.w    -(a7)
  003262  2f2efff0             move.l   -$10(a6), -(a7)
  003266  a960                 _GetControlValue                         ; trap $A960
  003268  301f                 move.w   (a7)+, d0
  00326A  221f                 move.l   (a7)+, d1
  00326C  9041                 sub.w    d1, d0
  00326E  48c0                 ext.l    d0
  003270  2d40ffec             move.l   d0, -$14(a6)
  003274  4267                 clr.w    -(a7)
  003276  2f2efff0             move.l   -$10(a6), -(a7)
  00327A  a962                 _GetControlMaximum                       ; trap $A962
  00327C  301f                 move.w   (a7)+, d0
  00327E  48c0                 ext.l    d0
  003280  2d40ffe4             move.l   d0, -$1c(a6)
  003284  4efa0046             jmp      loc_32CC(pc)

loc_3288:
  003288  4267                 clr.w    -(a7)
  00328A  2f2efff0             move.l   -$10(a6), -(a7)
  00328E  a961                 _GetControlMinimum                       ; trap $A961
  003290  301f                 move.w   (a7)+, d0
  003292  48c0                 ext.l    d0
  003294  b0aeffe4             cmp.l    -$1c(a6), d0
  003298  6f000032             ble.w    loc_32CC
  00329C  4267                 clr.w    -(a7)
  00329E  2f2efff0             move.l   -$10(a6), -(a7)
  0032A2  a961                 _GetControlMinimum                       ; trap $A961
  0032A4  301f                 move.w   (a7)+, d0
  0032A6  2f00                 move.l   d0, -(a7)
  0032A8  4267                 clr.w    -(a7)
  0032AA  2f2efff0             move.l   -$10(a6), -(a7)
  0032AE  a960                 _GetControlValue                         ; trap $A960
  0032B0  301f                 move.w   (a7)+, d0
  0032B2  221f                 move.l   (a7)+, d1
  0032B4  9041                 sub.w    d1, d0
  0032B6  48c0                 ext.l    d0
  0032B8  2d40ffec             move.l   d0, -$14(a6)
  0032BC  4267                 clr.w    -(a7)
  0032BE  2f2efff0             move.l   -$10(a6), -(a7)
  0032C2  a961                 _GetControlMinimum                       ; trap $A961
  0032C4  301f                 move.w   (a7)+, d0
  0032C6  48c0                 ext.l    d0
  0032C8  2d40ffe4             move.l   d0, -$1c(a6)

loc_32CC:
  0032CC  2f2efff0             move.l   -$10(a6), -(a7)
  0032D0  3f2effe6             move.w   -$1a(a6), -(a7)
  0032D4  a963                 _SetControlValue                         ; trap $A963
  0032D6  4e5e                 unlk     a6
  0032D8  4e75                 rts
  0032DA  205f                 movea.l  (a7)+, a0
  0032DC  321f                 move.w   (a7)+, d1
  0032DE  201f                 move.l   (a7)+, d0
  0032E0  2f08                 move.l   a0, -(a7)
  0032E2  48e71f18             movem.l  d3-d7/a3-a4, -(a7)
  0032E6  4ebafee6             jsr      sub_31CE(pc)
  0032EA  4cdf18f8             movem.l  (a7)+, d3-d7/a3-a4
  0032EE  4e75                 rts

sub_32F0:
  0032F0  4e56ffd0             link.w   a6, #$ffd0
  0032F4  2d4efffc             move.l   a6, -$4(a6)
  0032F8  202ded82             move.l   -$127e(a5), d0
  0032FC  90aded92             sub.l    -$126e(a5), d0
  003300  b0b802f0             cmp.l    $2f0.w, d0
  003304  53c0                 sls.b    d0
  003306  4400                 neg.b    d0
  003308  4880                 ext.w    d0
  00330A  48c0                 ext.l    d0
  00330C  4e5e                 unlk     a6
  00330E  4e75                 rts

JT28:
  003310  4e56ffd0             link.w   a6, #$ffd0
  003314  2d4efffc             move.l   a6, -$4(a6)
  003318  42a7                 clr.l    -(a7)
  00331A  3f3c0004             move.w   #$4, -(a7)
  00331E  a9b9                 _GetCursor                               ; trap $A9B9
  003320  205f                 movea.l  (a7)+, a0
  003322  2f10                 move.l   (a0), -(a7)
  003324  a851                 _SetCursor                               ; trap $A851
  003326  4e5e                 unlk     a6
  003328  4e75                 rts

sub_332A:
  00332A  4e56ffc2             link.w   a6, #$ffc2
  00332E  2d4efffc             move.l   a6, -$4(a6)
  003332  202ded7e             move.l   -$1282(a5), d0
  003336  0280000000ff         andi.l   #$ff, d0
  00333C  1d40ffea             move.b   d0, -$16(a6)
  003340  42aeffec             clr.l    -$14(a6)
  003344  302ded8a             move.w   -$1276(a5), d0
  003348  02400100             andi.w   #$100, d0
  00334C  4a40                 tst.w    d0
  00334E  6700004a             beq.w    loc_339A
  003352  4ead018a             jsr      $18a(a5)                        ; -> CODE 2 JT45
  003356  486d018a             pea.l    $18a(a5)
  00335A  a9f1                 _UnloadSeg                               ; trap $A9F1
  00335C  42a7                 clr.l    -(a7)
  00335E  102effea             move.b   -$16(a6), d0
  003362  024000ff             andi.w   #$ff, d0
  003366  3f00                 move.w   d0, -(a7)
  003368  a93e                 _MenuKey                                 ; trap $A93E
  00336A  201f                 move.l   (a7)+, d0
  00336C  2b40ee16             move.l   d0, -$11ea(a5)
  003370  4267                 clr.w    -(a7)
  003372  2f2dee16             move.l   -$11ea(a5), -(a7)
  003376  a86a                 _HiWord                                  ; trap $A86A
  003378  301f                 move.w   (a7)+, d0
  00337A  4a40                 tst.w    d0
  00337C  67000014             beq.w    loc_3392
  003380  202dee16             move.l   -$11ea(a5), d0
  003384  4ead01ea             jsr      $1ea(a5)                        ; -> CODE 4 JT57
  003388  2d40ffec             move.l   d0, -$14(a6)
  00338C  486d01ea             pea.l    $1ea(a5)
  003390  a9f1                 _UnloadSeg                               ; trap $A9F1

loc_3392:
  003392  202effec             move.l   -$14(a6), d0

loc_3396:
  003396  4e5e                 unlk     a6
  003398  4e75                 rts

loc_339A:
  00339A  102effea             move.b   -$16(a6), d0
  00339E  024000ff             andi.w   #$ff, d0
  0033A2  41edfdb2             lea.l    -$24e(a5), a0
  0033A6  02800000ffff         andi.l   #$ffff, d0
  0033AC  d1c0                 adda.l   d0, a0
  0033AE  1d50ffea             move.b   (a0), -$16(a6)
  0033B2  42a7                 clr.l    -(a7)
  0033B4  a924                 _FrontWindow                             ; trap $A924
  0033B6  205f                 movea.l  (a7)+, a0
  0033B8  2d48fff4             move.l   a0, -$c(a6)
  0033BC  42a7                 clr.l    -(a7)
  0033BE  2f2efff4             move.l   -$c(a6), -(a7)
  0033C2  a917                 _GetWRefCon                              ; trap $A917
  0033C4  201f                 move.l   (a7)+, d0
  0033C6  2d40fff0             move.l   d0, -$10(a6)
  0033CA  206efff4             movea.l  -$c(a6), a0
  0033CE  3028006c             move.w   $6c(a0), d0
  0033D2  4efa0156             jmp      loc_352A(pc)

loc_33D6:
  0033D6  41edf130             lea.l    -$ed0(a5), a0
  0033DA  202efff0             move.l   -$10(a6), d0
  0033DE  223c0000019a         move.l   #$19a, d1
  0033E4  4ebacd4a             jsr      LMULS(pc)
  0033E8  d1c1                 adda.l   d1, a0
  0033EA  0ca80000000100a8     cmpi.l   #$1, $a8(a0)
  0033F2  661a                 bne.b    loc_340E
  0033F4  41edf130             lea.l    -$ed0(a5), a0
  0033F8  202efff0             move.l   -$10(a6), d0
  0033FC  223c0000019a         move.l   #$19a, d1
  003402  4ebacd2c             jsr      LMULS(pc)
  003406  d1c1                 adda.l   d1, a0
  003408  2e28012a             move.l   $12a(a0), d7
  00340C  6d06                 blt.b    loc_3414

loc_340E:
  00340E  103c0001             move.b   #$1, d0
  003412  6002                 bra.b    loc_3416

loc_3414:
  003414  4200                 clr.b    d0

loc_3416:
  003416  4a00                 tst.b    d0
  003418  6700000c             beq.w    loc_3426
  00341C  3f3c0001             move.w   #$1, -(a7)
  003420  a9c8                 _SysBeep                                 ; trap $A9C8
  003422  6000ff72             bra.w    loc_3396

loc_3426:
  003426  122effea             move.b   -$16(a6), d1
  00342A  0281000000ff         andi.l   #$ff, d1
  003430  41edf130             lea.l    -$ed0(a5), a0
  003434  202efff0             move.l   -$10(a6), d0
  003438  243c0000019a         move.l   #$19a, d2
  00343E  c541                 exg.l    d2, d1
  003440  4ebaccee             jsr      LMULS(pc)
  003444  2001                 move.l   d1, d0
  003446  2202                 move.l   d2, d1
  003448  d1c0                 adda.l   d0, a0
  00344A  202800b0             move.l   $b0(a0), d0
  00344E  4eba00fa             jsr      JT12(pc)
  003452  4efa00ee             jmp      loc_3542(pc)

loc_3456:
  003456  102effea             move.b   -$16(a6), d0
  00345A  024000ff             andi.w   #$ff, d0
  00345E  3f00                 move.w   d0, -(a7)
  003460  41edf79e             lea.l    -$862(a5), a0
  003464  202efff0             move.l   -$10(a6), d0
  003468  223c000000d2         move.l   #$d2, d1
  00346E  4ebaccc0             jsr      LMULS(pc)
  003472  d1c1                 adda.l   d1, a0
  003474  2f2800b4             move.l   $b4(a0), -(a7)
  003478  a9dc                 _TEKey                                   ; trap $A9DC
  00347A  0c2e000dffea         cmpi.b   #$d, -$16(a6)
  003480  6706                 beq.b    loc_3488
  003482  0c2e0008ffea         cmpi.b   #$8, -$16(a6)

loc_3488:
  003488  6600001e             bne.w    loc_34A8
  00348C  41edf79e             lea.l    -$862(a5), a0
  003490  202efff0             move.l   -$10(a6), d0
  003494  223c000000d2         move.l   #$d2, d1
  00349A  4ebacc94             jsr      LMULS(pc)
  00349E  d1c1                 adda.l   d1, a0
  0034A0  202800b4             move.l   $b4(a0), d0
  0034A4  4ead0202             jsr      $202(a5)                        ; -> CODE 4 JT60

loc_34A8:
  0034A8  41edf79e             lea.l    -$862(a5), a0
  0034AC  202efff0             move.l   -$10(a6), d0
  0034B0  223c000000d2         move.l   #$d2, d1
  0034B6  4ebacc78             jsr      LMULS(pc)
  0034BA  d1c1                 adda.l   d1, a0
  0034BC  08e8000700d0         bset.b   #$7, $d0(a0)
  0034C2  6000fed2             bra.w    loc_3396

loc_34C6:
  0034C6  102effea             move.b   -$16(a6), d0
  0034CA  024000ff             andi.w   #$ff, d0
  0034CE  3f00                 move.w   d0, -(a7)
  0034D0  41edf79e             lea.l    -$862(a5), a0
  0034D4  202efff0             move.l   -$10(a6), d0
  0034D8  223c000000d2         move.l   #$d2, d1
  0034DE  4ebacc50             jsr      LMULS(pc)
  0034E2  d1c1                 adda.l   d1, a0
  0034E4  2f2800b4             move.l   $b4(a0), -(a7)
  0034E8  a9dc                 _TEKey                                   ; trap $A9DC
  0034EA  41edf79e             lea.l    -$862(a5), a0
  0034EE  202efff0             move.l   -$10(a6), d0
  0034F2  223c000000d2         move.l   #$d2, d1
  0034F8  4ebacc36             jsr      LMULS(pc)
  0034FC  d1c1                 adda.l   d1, a0
  0034FE  08e8000700d0         bset.b   #$7, $d0(a0)
  003504  6000fe90             bra.w    loc_3396

loc_3508:
  003508  102effea             move.b   -$16(a6), d0
  00350C  0280000000ff         andi.l   #$ff, d0
  003512  4ead0952             jsr      $952(a5)                        ; -> CODE 24 JT294
  003516  486d0952             pea.l    $952(a5)
  00351A  a9f1                 _UnloadSeg                               ; trap $A9F1
  00351C  4efa0024             jmp      loc_3542(pc)

loc_3520:
  003520  3f3c0001             move.w   #$1, -(a7)
  003524  a9c8                 _SysBeep                                 ; trap $A9C8
  003526  4efa001a             jmp      loc_3542(pc)

loc_352A:
  00352A  0640ff80             addi.w   #$ff80, d0
  00352E  6700fea6             beq.w    loc_33D6
  003532  5740                 subq.w   #$3, d0
  003534  67d2                 beq.b    loc_3508
  003536  5340                 subq.w   #$1, d0
  003538  6700ff1c             beq.w    loc_3456
  00353C  5340                 subq.w   #$1, d0
  00353E  6786                 beq.b    loc_34C6
  003540  60de                 bra.b    loc_3520

loc_3542:
  003542  202effec             move.l   -$14(a6), d0
  003546  6000fe4e             bra.w    loc_3396

JT12:
  00354A  4e56ffc4             link.w   a6, #$ffc4
  00354E  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  003554  2840                 movea.l  d0, a4
  003556  48e70018             movem.l  a3-a4, -(a7)
  00355A  206effc0             movea.l  -$40(a6), a0
  00355E  a025                 _GetHandleSize                           ; trap $A025
  003560  4cdf1800             movem.l  (a7)+, a3-a4
  003564  048000000010         subi.l   #$10, d0
  00356A  2d40ffec             move.l   d0, -$14(a6)
  00356E  2054                 movea.l  (a4), a0
  003570  202effec             move.l   -$14(a6), d0
  003574  b0a8000c             cmp.l    $c(a0), d0
  003578  660000d8             bne.w    loc_3652
  00357C  48e70018             movem.l  a3-a4, -(a7)
  003580  206effc0             movea.l  -$40(a6), a0
  003584  a029                 _HLock                                   ; trap $A029
  003586  4cdf1800             movem.l  (a7)+, a3-a4
  00358A  2654                 movea.l  (a4), a3
  00358C  2e2b0008             move.l   $8(a3), d7
  003590  67000086             beq.w    loc_3618
  003594  48e70018             movem.l  a3-a4, -(a7)
  003598  206effbc             movea.l  -$44(a6), a0
  00359C  226effbc             movea.l  -$44(a6), a1
  0035A0  d1e90008             adda.l   $8(a1), a0
  0035A4  d1fc00000010         adda.l   #$10, a0
  0035AA  226effbc             movea.l  -$44(a6), a1
  0035AE  d3fc00000010         adda.l   #$10, a1
  0035B4  246effbc             movea.l  -$44(a6), a2
  0035B8  202effec             move.l   -$14(a6), d0
  0035BC  90aa0008             sub.l    $8(a2), d0
  0035C0  a02e                 _BlockMove                               ; trap $A02E
  0035C2  4cdf1800             movem.l  (a7)+, a3-a4
  0035C6  204b                 movea.l  a3, a0
  0035C8  202b0008             move.l   $8(a3), d0
  0035CC  91a8000c             sub.l    d0, $c(a0)
  0035D0  0cab000000640008     cmpi.l   #$64, $8(a3)
  0035D8  6f000036             ble.w    loc_3610
  0035DC  48e70018             movem.l  a3-a4, -(a7)
  0035E0  206effc0             movea.l  -$40(a6), a0
  0035E4  a02a                 _HUnlock                                 ; trap $A02A
  0035E6  4cdf1800             movem.l  (a7)+, a3-a4
  0035EA  48e70018             movem.l  a3-a4, -(a7)
  0035EE  206effc0             movea.l  -$40(a6), a0
  0035F2  2f08                 move.l   a0, -(a7)
  0035F4  206effc0             movea.l  -$40(a6), a0
  0035F8  a025                 _GetHandleSize                           ; trap $A025
  0035FA  206effbc             movea.l  -$44(a6), a0
  0035FE  90a80008             sub.l    $8(a0), d0
  003602  068000000064         addi.l   #$64, d0
  003608  205f                 movea.l  (a7)+, a0
  00360A  a024                 _SetHandleSize                           ; trap $A024
  00360C  4cdf1800             movem.l  (a7)+, a3-a4

loc_3610:
  003610  42ab0008             clr.l    $8(a3)
  003614  4efa002e             jmp      loc_3644(pc)

loc_3618:
  003618  48e70018             movem.l  a3-a4, -(a7)
  00361C  206effbc             movea.l  -$44(a6), a0
  003620  a02a                 _HUnlock                                 ; trap $A02A
  003622  4cdf1800             movem.l  (a7)+, a3-a4
  003626  48e70018             movem.l  a3-a4, -(a7)
  00362A  206effc0             movea.l  -$40(a6), a0
  00362E  2f08                 move.l   a0, -(a7)
  003630  206effc0             movea.l  -$40(a6), a0
  003634  a025                 _GetHandleSize                           ; trap $A025
  003636  068000000064         addi.l   #$64, d0
  00363C  205f                 movea.l  (a7)+, a0
  00363E  a024                 _SetHandleSize                           ; trap $A024
  003640  4cdf1800             movem.l  (a7)+, a3-a4

loc_3644:
  003644  48e70018             movem.l  a3-a4, -(a7)
  003648  206effc0             movea.l  -$40(a6), a0
  00364C  a02a                 _HUnlock                                 ; trap $A02A
  00364E  4cdf1800             movem.l  (a7)+, a3-a4

loc_3652:
  003652  2654                 movea.l  (a4), a3
  003654  204b                 movea.l  a3, a0
  003656  52a80008             addq.l   #$1, $8(a0)
  00365A  20280008             move.l   $8(a0), d0
  00365E  5380                 subq.l   #$1, d0
  003660  204b                 movea.l  a3, a0
  003662  d1c0                 adda.l   d0, a0
  003664  116efff70010         move.b   -$9(a6), $10(a0)
  00366A  52ab0004             addq.l   #$1, $4(a3)
  00366E  4e5e                 unlk     a6
  003670  4e75                 rts

JT9:
  003672  4e56ffd0             link.w   a6, #$ffd0
  003676  2d4efffc             move.l   a6, -$4(a6)
  00367A  4eba0008             jsr      JT43(pc)
  00367E  a9f4                 _ExitToShell                             ; trap $A9F4
  003680  4e5e                 unlk     a6
  003682  4e75                 rts

JT43:
  003684  4e56ffd0             link.w   a6, #$ffd0
  003688  2d4efffc             move.l   a6, -$4(a6)
  00368C  2038029e             move.l   $29e.w, d0
  003690  5480                 addq.l   #$2, d0
  003692  2040                 movea.l  d0, a0
  003694  10bcffff             move.b   #$ff, (a0)
  003698  4e5e                 unlk     a6
  00369A  4e75                 rts
