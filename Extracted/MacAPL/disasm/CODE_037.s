; CODE 37  (1728 bytes; first jump-table entry at A5+$09E0, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT312:
  000000  4e56ffa4             link.w   a6, #$ffa4
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffe4             move.l   d0, -$1c(a6)
  000018  2e2effe4             move.l   -$1c(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effe4             move.l   -$1c(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  206efff4             movea.l  -$c(a6), a0
  00002C  2050                 movea.l  (a0), a0
  00002E  0c280001000d         cmpi.b   #$1, $d(a0)
  000034  67000006             beq.w    loc_003C
  000038  7008                 moveq    #$8, d0
  00003A  60e8                 bra.b    loc_0024

loc_003C:
  00003C  206efff4             movea.l  -$c(a6), a0
  000040  2050                 movea.l  (a0), a0
  000042  1028000c             move.b   $c(a0), d0
  000046  0280000000ff         andi.l   #$ff, d0
  00004C  2d40ffd8             move.l   d0, -$28(a6)
  000050  202efff4             move.l   -$c(a6), d0
  000054  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000058  2d40ffdc             move.l   d0, -$24(a6)
  00005C  486efff0             pea.l    -$10(a6)
  000060  201f                 move.l   (a7)+, d0
  000062  4281                 clr.l    d1
  000064  7402                 moveq    #$2, d2
  000066  7601                 moveq    #$1, d3
  000068  282effdc             move.l   -$24(a6), d4
  00006C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000070  2d40ffe4             move.l   d0, -$1c(a6)
  000074  2e2effe4             move.l   -$1c(a6), d7
  000078  67000008             beq.w    loc_0082
  00007C  202effe4             move.l   -$1c(a6), d0
  000080  60a2                 bra.b    loc_0024

loc_0082:
  000082  206efff0             movea.l  -$10(a6), a0
  000086  2050                 movea.l  (a0), a0
  000088  216effdc0010         move.l   -$24(a6), $10(a0)
  00008E  206efff0             movea.l  -$10(a6), a0
  000092  a029                 _HLock                                   ; trap $A029
  000094  206efff4             movea.l  -$c(a6), a0
  000098  a029                 _HLock                                   ; trap $A029
  00009A  206efff4             movea.l  -$c(a6), a0
  00009E  2050                 movea.l  (a0), a0
  0000A0  226efff4             movea.l  -$c(a6), a1
  0000A4  2251                 movea.l  (a1), a1
  0000A6  1029000d             move.b   $d(a1), d0
  0000AA  e508                 lsl.b    #$2, d0
  0000AC  024000ff             andi.w   #$ff, d0
  0000B0  02800000ffff         andi.l   #$ffff, d0
  0000B6  d1c0                 adda.l   d0, a0
  0000B8  d1fc00000010         adda.l   #$10, a0
  0000BE  2d48ffec             move.l   a0, -$14(a6)
  0000C2  206efff0             movea.l  -$10(a6), a0
  0000C6  2050                 movea.l  (a0), a0
  0000C8  226efff0             movea.l  -$10(a6), a1
  0000CC  2251                 movea.l  (a1), a1
  0000CE  1029000d             move.b   $d(a1), d0
  0000D2  e508                 lsl.b    #$2, d0
  0000D4  024000ff             andi.w   #$ff, d0
  0000D8  02800000ffff         andi.l   #$ffff, d0
  0000DE  d1c0                 adda.l   d0, a0
  0000E0  d1fc00000010         adda.l   #$10, a0
  0000E6  2d48ffe8             move.l   a0, -$18(a6)
  0000EA  42aeffe0             clr.l    -$20(a6)

loc_00EE:
  0000EE  202effe0             move.l   -$20(a6), d0
  0000F2  b0aeffdc             cmp.l    -$24(a6), d0
  0000F6  6c000016             bge.w    loc_010E
  0000FA  58aeffe8             addq.l   #$4, -$18(a6)
  0000FE  206effe8             movea.l  -$18(a6), a0
  000102  216effe0fffc         move.l   -$20(a6), -$4(a0)
  000108  52aeffe0             addq.l   #$1, -$20(a6)
  00010C  60e0                 bra.b    loc_00EE

loc_010E:
  00010E  53aeffdc             subq.l   #$1, -$24(a6)
  000112  206efff0             movea.l  -$10(a6), a0
  000116  2050                 movea.l  (a0), a0
  000118  226efff0             movea.l  -$10(a6), a1
  00011C  2251                 movea.l  (a1), a1
  00011E  1029000d             move.b   $d(a1), d0
  000122  e508                 lsl.b    #$2, d0
  000124  024000ff             andi.w   #$ff, d0
  000128  02800000ffff         andi.l   #$ffff, d0
  00012E  d1c0                 adda.l   d0, a0
  000130  d1fc00000010         adda.l   #$10, a0
  000136  2d48ffe8             move.l   a0, -$18(a6)

loc_013A:
  00013A  42aeffe0             clr.l    -$20(a6)
  00013E  42aeffd0             clr.l    -$30(a6)

loc_0142:
  000142  202effd0             move.l   -$30(a6), d0
  000146  b0aeffdc             cmp.l    -$24(a6), d0
  00014A  6c000184             bge.w    loc_02D0
  00014E  42aeffcc             clr.l    -$34(a6)
  000152  202effd8             move.l   -$28(a6), d0
  000156  4efa010a             jmp      loc_0262(pc)

loc_015A:
  00015A  206effe8             movea.l  -$18(a6), a0
  00015E  202effd0             move.l   -$30(a6), d0
  000162  e588                 lsl.l    #$2, d0
  000164  d1c0                 adda.l   d0, a0
  000166  226effec             movea.l  -$14(a6), a1
  00016A  2010                 move.l   (a0), d0
  00016C  e588                 lsl.l    #$2, d0
  00016E  d3c0                 adda.l   d0, a1
  000170  202effd0             move.l   -$30(a6), d0
  000174  5280                 addq.l   #$1, d0
  000176  206effe8             movea.l  -$18(a6), a0
  00017A  e588                 lsl.l    #$2, d0
  00017C  d1c0                 adda.l   d0, a0
  00017E  246effec             movea.l  -$14(a6), a2
  000182  2010                 move.l   (a0), d0
  000184  e588                 lsl.l    #$2, d0
  000186  d5c0                 adda.l   d0, a2
  000188  2011                 move.l   (a1), d0
  00018A  b092                 cmp.l    (a2), d0
  00018C  6c000006             bge.w    loc_0194
  000190  52aeffcc             addq.l   #$1, -$34(a6)

loc_0194:
  000194  4efa00e8             jmp      loc_027E(pc)

loc_0198:
  000198  206effe8             movea.l  -$18(a6), a0
  00019C  202effd0             move.l   -$30(a6), d0
  0001A0  e588                 lsl.l    #$2, d0
  0001A2  d1c0                 adda.l   d0, a0
  0001A4  226effec             movea.l  -$14(a6), a1
  0001A8  d3d0                 adda.l   (a0), a1
  0001AA  202effd0             move.l   -$30(a6), d0
  0001AE  5280                 addq.l   #$1, d0
  0001B0  206effe8             movea.l  -$18(a6), a0
  0001B4  e588                 lsl.l    #$2, d0
  0001B6  d1c0                 adda.l   d0, a0
  0001B8  246effec             movea.l  -$14(a6), a2
  0001BC  d5d0                 adda.l   (a0), a2
  0001BE  1011                 move.b   (a1), d0
  0001C0  b012                 cmp.b    (a2), d0
  0001C2  6c000006             bge.w    loc_01CA
  0001C6  52aeffcc             addq.l   #$1, -$34(a6)

loc_01CA:
  0001CA  4efa00b2             jmp      loc_027E(pc)

loc_01CE:
  0001CE  206effe8             movea.l  -$18(a6), a0
  0001D2  202effd0             move.l   -$30(a6), d0
  0001D6  e588                 lsl.l    #$2, d0
  0001D8  d1c0                 adda.l   d0, a0
  0001DA  226effec             movea.l  -$14(a6), a1
  0001DE  2010                 move.l   (a0), d0
  0001E0  720a                 moveq    #$a, d1
  0001E2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001E6  d3c1                 adda.l   d1, a1
  0001E8  202effd0             move.l   -$30(a6), d0
  0001EC  5280                 addq.l   #$1, d0
  0001EE  206effe8             movea.l  -$18(a6), a0
  0001F2  e588                 lsl.l    #$2, d0
  0001F4  d1c0                 adda.l   d0, a0
  0001F6  246effec             movea.l  -$14(a6), a2
  0001FA  2010                 move.l   (a0), d0
  0001FC  720a                 moveq    #$a, d1
  0001FE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000202  d5c1                 adda.l   d1, a2
  000204  4852                 pea.l    (a2)
  000206  4851                 pea.l    (a1)
  000208  3f3c000a             move.w   #$a, -(a7)
  00020C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00020E  64000006             bcc.w    loc_0216
  000212  52aeffcc             addq.l   #$1, -$34(a6)

loc_0216:
  000216  4efa0066             jmp      loc_027E(pc)

loc_021A:
  00021A  206effe8             movea.l  -$18(a6), a0
  00021E  202effd0             move.l   -$30(a6), d0
  000222  e588                 lsl.l    #$2, d0
  000224  d1c0                 adda.l   d0, a0
  000226  226effec             movea.l  -$14(a6), a1
  00022A  d3d0                 adda.l   (a0), a1
  00022C  202effd0             move.l   -$30(a6), d0
  000230  5280                 addq.l   #$1, d0
  000232  206effe8             movea.l  -$18(a6), a0
  000236  e588                 lsl.l    #$2, d0
  000238  d1c0                 adda.l   d0, a0
  00023A  246effec             movea.l  -$14(a6), a2
  00023E  d5d0                 adda.l   (a0), a2
  000240  1011                 move.b   (a1), d0
  000242  b012                 cmp.b    (a2), d0
  000244  64000006             bcc.w    loc_024C
  000248  52aeffcc             addq.l   #$1, -$34(a6)

loc_024C:
  00024C  4efa0030             jmp      loc_027E(pc)

loc_0250:
  000250  202efff0             move.l   -$10(a6), d0
  000254  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000258  700c                 moveq    #$c, d0
  00025A  6000fdc8             bra.w    loc_0024
  00025E  4efa001e             jmp      loc_027E(pc)

loc_0262:
  000262  0680ffffffff         addi.l   #$ffffffff, d0
  000268  67b0                 beq.b    loc_021A
  00026A  5380                 subq.l   #$1, d0
  00026C  6700feec             beq.w    loc_015A
  000270  5380                 subq.l   #$1, d0
  000272  6700ff5a             beq.w    loc_01CE
  000276  5380                 subq.l   #$1, d0
  000278  6700ff1e             beq.w    loc_0198
  00027C  60d2                 bra.b    loc_0250

loc_027E:
  00027E  2e2effcc             move.l   -$34(a6), d7
  000282  67000044             beq.w    loc_02C8
  000286  52aeffe0             addq.l   #$1, -$20(a6)
  00028A  206effe8             movea.l  -$18(a6), a0
  00028E  202effd0             move.l   -$30(a6), d0
  000292  e588                 lsl.l    #$2, d0
  000294  d1c0                 adda.l   d0, a0
  000296  2d50ffd4             move.l   (a0), -$2c(a6)
  00029A  202effd0             move.l   -$30(a6), d0
  00029E  5280                 addq.l   #$1, d0
  0002A0  206effe8             movea.l  -$18(a6), a0
  0002A4  e588                 lsl.l    #$2, d0
  0002A6  d1c0                 adda.l   d0, a0
  0002A8  226effe8             movea.l  -$18(a6), a1
  0002AC  202effd0             move.l   -$30(a6), d0
  0002B0  e588                 lsl.l    #$2, d0
  0002B2  d3c0                 adda.l   d0, a1
  0002B4  2290                 move.l   (a0), (a1)
  0002B6  202effd0             move.l   -$30(a6), d0
  0002BA  5280                 addq.l   #$1, d0
  0002BC  206effe8             movea.l  -$18(a6), a0
  0002C0  e588                 lsl.l    #$2, d0
  0002C2  d1c0                 adda.l   d0, a0
  0002C4  20aeffd4             move.l   -$2c(a6), (a0)

loc_02C8:
  0002C8  52aeffd0             addq.l   #$1, -$30(a6)
  0002CC  6000fe74             bra.w    loc_0142

loc_02D0:
  0002D0  2e2effe0             move.l   -$20(a6), d7
  0002D4  6600fe64             bne.w    loc_013A
  0002D8  41edf130             lea.l    -$ed0(a5), a0
  0002DC  302df12e             move.w   -$ed2(a5), d0
  0002E0  c1fc019a             muls.w   #$19a, d0
  0002E4  d1c0                 adda.l   d0, a0
  0002E6  2e28013e             move.l   $13e(a0), d7
  0002EA  67000050             beq.w    loc_033C
  0002EE  52aeffdc             addq.l   #$1, -$24(a6)
  0002F2  206efff0             movea.l  -$10(a6), a0
  0002F6  2050                 movea.l  (a0), a0
  0002F8  226efff0             movea.l  -$10(a6), a1
  0002FC  2251                 movea.l  (a1), a1
  0002FE  1029000d             move.b   $d(a1), d0
  000302  e508                 lsl.b    #$2, d0
  000304  024000ff             andi.w   #$ff, d0
  000308  02800000ffff         andi.l   #$ffff, d0
  00030E  d1c0                 adda.l   d0, a0
  000310  d1fc00000010         adda.l   #$10, a0
  000316  2d48ffe8             move.l   a0, -$18(a6)
  00031A  42aeffe0             clr.l    -$20(a6)

loc_031E:
  00031E  202effe0             move.l   -$20(a6), d0
  000322  b0aeffdc             cmp.l    -$24(a6), d0
  000326  6c000014             bge.w    loc_033C
  00032A  58aeffe8             addq.l   #$4, -$18(a6)
  00032E  206effe8             movea.l  -$18(a6), a0
  000332  52a8fffc             addq.l   #$1, -$4(a0)
  000336  52aeffe0             addq.l   #$1, -$20(a6)
  00033A  60e2                 bra.b    loc_031E

loc_033C:
  00033C  206efff4             movea.l  -$c(a6), a0
  000340  a02a                 _HUnlock                                 ; trap $A02A
  000342  206efff0             movea.l  -$10(a6), a0
  000346  a02a                 _HUnlock                                 ; trap $A02A
  000348  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00034C  202efff0             move.l   -$10(a6), d0
  000350  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000354  2d40ffe4             move.l   d0, -$1c(a6)
  000358  202effe4             move.l   -$1c(a6), d0
  00035C  6000fcc6             bra.w    loc_0024

JT313:
  000360  4e56ffa4             link.w   a6, #$ffa4
  000364  2d4efffc             move.l   a6, -$4(a6)
  000368  486efff4             pea.l    -$c(a6)
  00036C  201f                 move.l   (a7)+, d0
  00036E  4281                 clr.l    d1
  000370  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000374  2d40ffe4             move.l   d0, -$1c(a6)
  000378  2e2effe4             move.l   -$1c(a6), d7
  00037C  6700000a             beq.w    loc_0388
  000380  202effe4             move.l   -$1c(a6), d0

loc_0384:
  000384  4e5e                 unlk     a6
  000386  4e75                 rts

loc_0388:
  000388  206efff4             movea.l  -$c(a6), a0
  00038C  2050                 movea.l  (a0), a0
  00038E  0c280001000d         cmpi.b   #$1, $d(a0)
  000394  67000006             beq.w    loc_039C
  000398  7008                 moveq    #$8, d0
  00039A  60e8                 bra.b    loc_0384

loc_039C:
  00039C  206efff4             movea.l  -$c(a6), a0
  0003A0  2050                 movea.l  (a0), a0
  0003A2  1028000c             move.b   $c(a0), d0
  0003A6  0280000000ff         andi.l   #$ff, d0
  0003AC  2d40ffd8             move.l   d0, -$28(a6)
  0003B0  202efff4             move.l   -$c(a6), d0
  0003B4  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0003B8  2d40ffdc             move.l   d0, -$24(a6)
  0003BC  486efff0             pea.l    -$10(a6)
  0003C0  201f                 move.l   (a7)+, d0
  0003C2  4281                 clr.l    d1
  0003C4  7402                 moveq    #$2, d2
  0003C6  7601                 moveq    #$1, d3
  0003C8  282effdc             move.l   -$24(a6), d4
  0003CC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0003D0  2d40ffe4             move.l   d0, -$1c(a6)
  0003D4  2e2effe4             move.l   -$1c(a6), d7
  0003D8  67000008             beq.w    loc_03E2
  0003DC  202effe4             move.l   -$1c(a6), d0
  0003E0  60a2                 bra.b    loc_0384

loc_03E2:
  0003E2  206efff0             movea.l  -$10(a6), a0
  0003E6  2050                 movea.l  (a0), a0
  0003E8  216effdc0010         move.l   -$24(a6), $10(a0)
  0003EE  206efff0             movea.l  -$10(a6), a0
  0003F2  a029                 _HLock                                   ; trap $A029
  0003F4  206efff4             movea.l  -$c(a6), a0
  0003F8  a029                 _HLock                                   ; trap $A029
  0003FA  206efff4             movea.l  -$c(a6), a0
  0003FE  2050                 movea.l  (a0), a0
  000400  226efff4             movea.l  -$c(a6), a1
  000404  2251                 movea.l  (a1), a1
  000406  1029000d             move.b   $d(a1), d0
  00040A  e508                 lsl.b    #$2, d0
  00040C  024000ff             andi.w   #$ff, d0
  000410  02800000ffff         andi.l   #$ffff, d0
  000416  d1c0                 adda.l   d0, a0
  000418  d1fc00000010         adda.l   #$10, a0
  00041E  2d48ffec             move.l   a0, -$14(a6)
  000422  206efff0             movea.l  -$10(a6), a0
  000426  2050                 movea.l  (a0), a0
  000428  226efff0             movea.l  -$10(a6), a1
  00042C  2251                 movea.l  (a1), a1
  00042E  1029000d             move.b   $d(a1), d0
  000432  e508                 lsl.b    #$2, d0
  000434  024000ff             andi.w   #$ff, d0
  000438  02800000ffff         andi.l   #$ffff, d0
  00043E  d1c0                 adda.l   d0, a0
  000440  d1fc00000010         adda.l   #$10, a0
  000446  2d48ffe8             move.l   a0, -$18(a6)
  00044A  42aeffe0             clr.l    -$20(a6)

loc_044E:
  00044E  202effe0             move.l   -$20(a6), d0
  000452  b0aeffdc             cmp.l    -$24(a6), d0
  000456  6c000016             bge.w    loc_046E
  00045A  58aeffe8             addq.l   #$4, -$18(a6)
  00045E  206effe8             movea.l  -$18(a6), a0
  000462  216effe0fffc         move.l   -$20(a6), -$4(a0)
  000468  52aeffe0             addq.l   #$1, -$20(a6)
  00046C  60e0                 bra.b    loc_044E

loc_046E:
  00046E  53aeffdc             subq.l   #$1, -$24(a6)
  000472  206efff0             movea.l  -$10(a6), a0
  000476  2050                 movea.l  (a0), a0
  000478  226efff0             movea.l  -$10(a6), a1
  00047C  2251                 movea.l  (a1), a1
  00047E  1029000d             move.b   $d(a1), d0
  000482  e508                 lsl.b    #$2, d0
  000484  024000ff             andi.w   #$ff, d0
  000488  02800000ffff         andi.l   #$ffff, d0
  00048E  d1c0                 adda.l   d0, a0
  000490  d1fc00000010         adda.l   #$10, a0
  000496  2d48ffe8             move.l   a0, -$18(a6)

loc_049A:
  00049A  42aeffe0             clr.l    -$20(a6)
  00049E  42aeffd0             clr.l    -$30(a6)

loc_04A2:
  0004A2  202effd0             move.l   -$30(a6), d0
  0004A6  b0aeffdc             cmp.l    -$24(a6), d0
  0004AA  6c000184             bge.w    loc_0630
  0004AE  42aeffcc             clr.l    -$34(a6)
  0004B2  202effd8             move.l   -$28(a6), d0
  0004B6  4efa010a             jmp      loc_05C2(pc)

loc_04BA:
  0004BA  206effe8             movea.l  -$18(a6), a0
  0004BE  202effd0             move.l   -$30(a6), d0
  0004C2  e588                 lsl.l    #$2, d0
  0004C4  d1c0                 adda.l   d0, a0
  0004C6  226effec             movea.l  -$14(a6), a1
  0004CA  2010                 move.l   (a0), d0
  0004CC  e588                 lsl.l    #$2, d0
  0004CE  d3c0                 adda.l   d0, a1
  0004D0  202effd0             move.l   -$30(a6), d0
  0004D4  5280                 addq.l   #$1, d0
  0004D6  206effe8             movea.l  -$18(a6), a0
  0004DA  e588                 lsl.l    #$2, d0
  0004DC  d1c0                 adda.l   d0, a0
  0004DE  246effec             movea.l  -$14(a6), a2
  0004E2  2010                 move.l   (a0), d0
  0004E4  e588                 lsl.l    #$2, d0
  0004E6  d5c0                 adda.l   d0, a2
  0004E8  2011                 move.l   (a1), d0
  0004EA  b092                 cmp.l    (a2), d0
  0004EC  6f000006             ble.w    loc_04F4
  0004F0  52aeffcc             addq.l   #$1, -$34(a6)

loc_04F4:
  0004F4  4efa00e8             jmp      loc_05DE(pc)

loc_04F8:
  0004F8  206effe8             movea.l  -$18(a6), a0
  0004FC  202effd0             move.l   -$30(a6), d0
  000500  e588                 lsl.l    #$2, d0
  000502  d1c0                 adda.l   d0, a0
  000504  226effec             movea.l  -$14(a6), a1
  000508  d3d0                 adda.l   (a0), a1
  00050A  202effd0             move.l   -$30(a6), d0
  00050E  5280                 addq.l   #$1, d0
  000510  206effe8             movea.l  -$18(a6), a0
  000514  e588                 lsl.l    #$2, d0
  000516  d1c0                 adda.l   d0, a0
  000518  246effec             movea.l  -$14(a6), a2
  00051C  d5d0                 adda.l   (a0), a2
  00051E  1011                 move.b   (a1), d0
  000520  b012                 cmp.b    (a2), d0
  000522  6f000006             ble.w    loc_052A
  000526  52aeffcc             addq.l   #$1, -$34(a6)

loc_052A:
  00052A  4efa00b2             jmp      loc_05DE(pc)

loc_052E:
  00052E  206effe8             movea.l  -$18(a6), a0
  000532  202effd0             move.l   -$30(a6), d0
  000536  e588                 lsl.l    #$2, d0
  000538  d1c0                 adda.l   d0, a0
  00053A  226effec             movea.l  -$14(a6), a1
  00053E  2010                 move.l   (a0), d0
  000540  720a                 moveq    #$a, d1
  000542  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000546  d3c1                 adda.l   d1, a1
  000548  202effd0             move.l   -$30(a6), d0
  00054C  5280                 addq.l   #$1, d0
  00054E  206effe8             movea.l  -$18(a6), a0
  000552  e588                 lsl.l    #$2, d0
  000554  d1c0                 adda.l   d0, a0
  000556  246effec             movea.l  -$14(a6), a2
  00055A  2010                 move.l   (a0), d0
  00055C  720a                 moveq    #$a, d1
  00055E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000562  d5c1                 adda.l   d1, a2
  000564  4852                 pea.l    (a2)
  000566  4851                 pea.l    (a1)
  000568  3f3c000a             move.w   #$a, -(a7)
  00056C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00056E  6f000006             ble.w    loc_0576
  000572  52aeffcc             addq.l   #$1, -$34(a6)

loc_0576:
  000576  4efa0066             jmp      loc_05DE(pc)

loc_057A:
  00057A  206effe8             movea.l  -$18(a6), a0
  00057E  202effd0             move.l   -$30(a6), d0
  000582  e588                 lsl.l    #$2, d0
  000584  d1c0                 adda.l   d0, a0
  000586  226effec             movea.l  -$14(a6), a1
  00058A  d3d0                 adda.l   (a0), a1
  00058C  202effd0             move.l   -$30(a6), d0
  000590  5280                 addq.l   #$1, d0
  000592  206effe8             movea.l  -$18(a6), a0
  000596  e588                 lsl.l    #$2, d0
  000598  d1c0                 adda.l   d0, a0
  00059A  246effec             movea.l  -$14(a6), a2
  00059E  d5d0                 adda.l   (a0), a2
  0005A0  1011                 move.b   (a1), d0
  0005A2  b012                 cmp.b    (a2), d0
  0005A4  63000006             bls.w    loc_05AC
  0005A8  52aeffcc             addq.l   #$1, -$34(a6)

loc_05AC:
  0005AC  4efa0030             jmp      loc_05DE(pc)

loc_05B0:
  0005B0  202efff0             move.l   -$10(a6), d0
  0005B4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0005B8  700c                 moveq    #$c, d0
  0005BA  6000fdc8             bra.w    loc_0384
  0005BE  4efa001e             jmp      loc_05DE(pc)

loc_05C2:
  0005C2  0680ffffffff         addi.l   #$ffffffff, d0
  0005C8  67b0                 beq.b    loc_057A
  0005CA  5380                 subq.l   #$1, d0
  0005CC  6700feec             beq.w    loc_04BA
  0005D0  5380                 subq.l   #$1, d0
  0005D2  6700ff5a             beq.w    loc_052E
  0005D6  5380                 subq.l   #$1, d0
  0005D8  6700ff1e             beq.w    loc_04F8
  0005DC  60d2                 bra.b    loc_05B0

loc_05DE:
  0005DE  2e2effcc             move.l   -$34(a6), d7
  0005E2  67000044             beq.w    loc_0628
  0005E6  52aeffe0             addq.l   #$1, -$20(a6)
  0005EA  206effe8             movea.l  -$18(a6), a0
  0005EE  202effd0             move.l   -$30(a6), d0
  0005F2  e588                 lsl.l    #$2, d0
  0005F4  d1c0                 adda.l   d0, a0
  0005F6  2d50ffd4             move.l   (a0), -$2c(a6)
  0005FA  202effd0             move.l   -$30(a6), d0
  0005FE  5280                 addq.l   #$1, d0
  000600  206effe8             movea.l  -$18(a6), a0
  000604  e588                 lsl.l    #$2, d0
  000606  d1c0                 adda.l   d0, a0
  000608  226effe8             movea.l  -$18(a6), a1
  00060C  202effd0             move.l   -$30(a6), d0
  000610  e588                 lsl.l    #$2, d0
  000612  d3c0                 adda.l   d0, a1
  000614  2290                 move.l   (a0), (a1)
  000616  202effd0             move.l   -$30(a6), d0
  00061A  5280                 addq.l   #$1, d0
  00061C  206effe8             movea.l  -$18(a6), a0
  000620  e588                 lsl.l    #$2, d0
  000622  d1c0                 adda.l   d0, a0
  000624  20aeffd4             move.l   -$2c(a6), (a0)

loc_0628:
  000628  52aeffd0             addq.l   #$1, -$30(a6)
  00062C  6000fe74             bra.w    loc_04A2

loc_0630:
  000630  2e2effe0             move.l   -$20(a6), d7
  000634  6600fe64             bne.w    loc_049A
  000638  41edf130             lea.l    -$ed0(a5), a0
  00063C  302df12e             move.w   -$ed2(a5), d0
  000640  c1fc019a             muls.w   #$19a, d0
  000644  d1c0                 adda.l   d0, a0
  000646  2e28013e             move.l   $13e(a0), d7
  00064A  67000050             beq.w    loc_069C
  00064E  52aeffdc             addq.l   #$1, -$24(a6)
  000652  206efff0             movea.l  -$10(a6), a0
  000656  2050                 movea.l  (a0), a0
  000658  226efff0             movea.l  -$10(a6), a1
  00065C  2251                 movea.l  (a1), a1
  00065E  1029000d             move.b   $d(a1), d0
  000662  e508                 lsl.b    #$2, d0
  000664  024000ff             andi.w   #$ff, d0
  000668  02800000ffff         andi.l   #$ffff, d0
  00066E  d1c0                 adda.l   d0, a0
  000670  d1fc00000010         adda.l   #$10, a0
  000676  2d48ffe8             move.l   a0, -$18(a6)
  00067A  42aeffe0             clr.l    -$20(a6)

loc_067E:
  00067E  202effe0             move.l   -$20(a6), d0
  000682  b0aeffdc             cmp.l    -$24(a6), d0
  000686  6c000014             bge.w    loc_069C
  00068A  58aeffe8             addq.l   #$4, -$18(a6)
  00068E  206effe8             movea.l  -$18(a6), a0
  000692  52a8fffc             addq.l   #$1, -$4(a0)
  000696  52aeffe0             addq.l   #$1, -$20(a6)
  00069A  60e2                 bra.b    loc_067E

loc_069C:
  00069C  206efff4             movea.l  -$c(a6), a0
  0006A0  a02a                 _HUnlock                                 ; trap $A02A
  0006A2  206efff0             movea.l  -$10(a6), a0
  0006A6  a02a                 _HUnlock                                 ; trap $A02A
  0006A8  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0006AC  202efff0             move.l   -$10(a6), d0
  0006B0  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0006B4  2d40ffe4             move.l   d0, -$1c(a6)
  0006B8  202effe4             move.l   -$1c(a6), d0
  0006BC  6000fcc6             bra.w    loc_0384
