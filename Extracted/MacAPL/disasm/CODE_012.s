; CODE 12  (442 bytes; first jump-table entry at A5+$0460, 11 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT137:
  000000  206f000c             movea.l  $c(a7), a0
  000004  2050                 movea.l  (a0), a0
  000006  7003                 moveq    #$3, d0
  000008  c0280044             and.b    $44(a0), d0
  00000C  72fc                 moveq    #$fc, d1
  00000E  c3380946             and.b    d1, $946.w
  000012  81380946             or.b     d0, $946.w
  000016  223c000c0000         move.l   #$c0000, d1
  00001C  6016                 bra.b    loc_0034

JT145:
  00001E  223c00048004         move.l   #$48004, d1
  000024  600e                 bra.b    loc_0034

JT136:
  000026  223c00080008         move.l   #$80008, d1
  00002C  6006                 bra.b    loc_0034

JT141:
  00002E  223c0004000c         move.l   #$4000c, d1

loc_0034:
  000034  7003                 moveq    #$3, d0
  000036  c0380946             and.b    $946.w, d0
  00003A  605e                 bra.b    loc_009A
  00003C  223c00008000         move.l   #$8000, d1
  000042  7006                 moveq    #$6, d0
  000044  6054                 bra.b    loc_009A
  000046  223c000c8000         move.l   #$c8000, d1
  00004C  7007                 moveq    #$7, d0
  00004E  604a                 bra.b    loc_009A

JT146:
  000050  223c00048000         move.l   #$48000, d1
  000056  6036                 bra.b    loc_008E

JT143:
  000058  223c00048004         move.l   #$48004, d1
  00005E  602e                 bra.b    loc_008E

JT140:
  000060  223c00048008         move.l   #$48008, d1
  000066  6026                 bra.b    loc_008E
  000068  223c0004000c         move.l   #$4000c, d1
  00006E  601e                 bra.b    loc_008E
  000070  223c00040010         move.l   #$40010, d1
  000076  6016                 bra.b    loc_008E
  000078  223c00088014         move.l   #$88014, d1
  00007E  600e                 bra.b    loc_008E

JT138:
  000080  223c00048018         move.l   #$48018, d1
  000086  6006                 bra.b    loc_008E
  000088  223c0008801c         move.l   #$8801c, d1

loc_008E:
  00008E  7004                 moveq    #$4, d0
  000090  6008                 bra.b    loc_009A

JT139:
  000092  223c00148000         move.l   #$148000, d1
  000098  7005                 moveq    #$5, d0

loc_009A:
  00009A  41fa0050             lea.l    $ec(pc), a0
  00009E  48d01810             movem.l  d4/a3-a4, (a0)
  0000A2  2801                 move.l   d1, d4
  0000A4  265f                 movea.l  (a7)+, a3
  0000A6  598f                 subq.l   #$4, a7
  0000A8  2f3c50444546         move.l   #$50444546, -(a7)
  0000AE  3f00                 move.w   d0, -(a7)
  0000B0  a9a0                 _GetResource                             ; trap $A9A0
  0000B2  201f                 move.l   (a7)+, d0
  0000B4  672a                 beq.b    loc_00E0
  0000B6  2840                 movea.l  d0, a4
  0000B8  08d40007             bset.b   #$7, (a4)
  0000BC  2054                 movea.l  (a4), a0
  0000BE  7000                 moveq    #$0, d0
  0000C0  1004                 move.b   d4, d0
  0000C2  d1c0                 adda.l   d0, a0
  0000C4  2f08                 move.l   a0, -(a7)
  0000C6  4217                 clr.b    (a7)
  0000C8  205f                 movea.l  (a7)+, a0
  0000CA  4e90                 jsr      (a0)
  0000CC  4a44                 tst.w    d4
  0000CE  6a04                 bpl.b    loc_00D4
  0000D0  08940007             bclr.b   #$7, (a4)

loc_00D4:
  0000D4  224b                 movea.l  a3, a1
  0000D6  41fa0014             lea.l    $ec(pc), a0
  0000DA  4cd01810             movem.l  (a0), d4/a3-a4
  0000DE  4ed1                 jmp      (a1)

loc_00E0:
  0000E0  31fcff400944         move.w   #$ff40, $944.w
  0000E6  4844                 swap     d4
  0000E8  dec4                 adda.w   d4, a7
  0000EA  60e8                 bra.b    loc_00D4
  0000EC  00000000             ori.b    #$0, d0
  0000F0  00000000             ori.b    #$0, d0
  0000F4  00000000             ori.b    #$0, d0

sub_00F8:
  0000F8  7018                 moveq    #$18, d0

loc_00FA:
  0000FA  4267                 clr.w    -(a7)
  0000FC  51c8fffc             dbra     d0, loc_00FA
  000100  41fa0014             lea.l    $116(pc), a0
  000104  2f480012             move.l   a0, $12(a7)
  000108  204f                 movea.l  a7, a0
  00010A  a000                 _PBOpenSync                              ; trap $A000

loc_010C:
  00010C  defc0032             adda.w   #$32, a7
  000110  31c00944             move.w   d0, $944.w
  000114  4e75                 rts
  000116  062e5072696e         addi.b   #$72, $696e(a6)
  00011C  7420                 moveq    #$20, d2
  00011E  9efc0032             suba.w   #$32, a7
  000122  204f                 movea.l  a7, a0
  000124  317cfffd0018         move.w   #$fffd, $18(a0)
  00012A  a001                 _PBCloseSync                             ; trap $A001
  00012C  60de                 bra.b    loc_010C
  00012E  205f                 movea.l  (a7)+, a0
  000130  225f                 movea.l  (a7)+, a1
  000132  201f                 move.l   (a7)+, d0
  000134  221f                 move.l   (a7)+, d1
  000136  341f                 move.w   (a7)+, d2
  000138  2f08                 move.l   a0, -(a7)
  00013A  9efc0032             suba.w   #$32, a7
  00013E  3f42001a             move.w   d2, $1a(a7)
  000142  2f41001c             move.l   d1, $1c(a7)
  000146  2f400020             move.l   d0, $20(a7)
  00014A  2f490024             move.l   a1, $24(a7)
  00014E  3f7cfffd0018         move.w   #$fffd, $18(a7)
  000154  204f                 movea.l  a7, a0
  000156  a004                 _PBControlSync                           ; trap $A004
  000158  60b2                 bra.b    loc_010C

JT144:
  00015A  619c                 bsr.b    sub_00F8
  00015C  6636                 bne.b    loc_0194
  00015E  7200                 moveq    #$0, d1
  000160  6002                 bra.b    loc_0164

JT142:
  000162  7201                 moveq    #$1, d1

loc_0164:
  000164  594f                 subq.w   #$4, a7
  000166  2f3c53545220         move.l   #$53545220, -(a7)
  00016C  3f3ce000             move.w   #$e000, -(a7)
  000170  a9a0                 _GetResource                             ; trap $A9A0
  000172  201f                 move.l   (a7)+, d0
  000174  672c                 beq.b    loc_01A2
  000176  2240                 movea.l  d0, a1
  000178  554f                 subq.w   #$2, a7
  00017A  08d10007             bset.b   #$7, (a1)
  00017E  2f11                 move.l   (a1), -(a7)
  000180  a997                 _OpenResFile                             ; trap $A997
  000182  301f                 move.w   (a7)+, d0
  000184  08910007             bclr.b   #$7, (a1)
  000188  610c                 bsr.b    sub_0196
  00018A  4a41                 tst.w    d1
  00018C  6706                 beq.b    loc_0194
  00018E  3f00                 move.w   d0, -(a7)
  000190  a99a                 _CloseResFile                            ; trap $A99A
  000192  6102                 bsr.b    sub_0196

loc_0194:
  000194  4e75                 rts

sub_0196:
  000196  31f80a600944         move.w   $a60.w, $944.w
  00019C  6702                 beq.b    loc_01A0
  00019E  584f                 addq.w   #$4, a7

loc_01A0:
  0001A0  4e75                 rts

loc_01A2:
  0001A2  31fcff400944         move.w   #$ff40, $944.w
  0001A8  4e75                 rts
  0001AA  3f7809440004         move.w   $944.w, $4(a7)
  0001B0  4e75                 rts
  0001B2  205f                 movea.l  (a7)+, a0
  0001B4  31df0944             move.w   (a7)+, $944.w
  0001B8  4ed0                 jmp      (a0)
