; CODE 44  (3700 bytes; first jump-table entry at A5+$0A38, 4 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT326:
  000000  4e56ff7a             link.w   a6, #$ff7a
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  3d7c003cfff6         move.w   #$3c, -$a(a6)
  00000E  3d7c0050fff4         move.w   #$50, -$c(a6)
  000014  2d7c41504c77ffa2     move.l   #$41504c77, -$5e(a6)
  00001C  486efff4             pea.l    -$c(a6)
  000020  201f                 move.l   (a7)+, d0
  000022  4281                 clr.l    d1
  000024  4282                 clr.l    d2
  000026  7601                 moveq    #$1, d3
  000028  486effa2             pea.l    -$5e(a6)
  00002C  281f                 move.l   (a7)+, d4
  00002E  4285                 clr.l    d5
  000030  486effaa             pea.l    -$56(a6)
  000034  2c1f                 move.l   (a7)+, d6
  000036  4ead0342             jsr      $342(a5)                        ; -> CODE 9 SFGetFile (JT100)
  00003A  1e2effaa             move.b   -$56(a6), d7
  00003E  66000008             bne.w    loc_0048
  000042  4280                 clr.l    d0

loc_0044:
  000044  4e5e                 unlk     a6
  000046  4e75                 rts

loc_0048:
  000048  486effaa             pea.l    -$56(a6)
  00004C  201f                 move.l   (a7)+, d0
  00004E  72ff                 moveq    #$ff, d1
  000050  4eba0432             jsr      JT325(pc)
  000054  2d40ffa6             move.l   d0, -$5a(a6)
  000058  202effa6             move.l   -$5a(a6), d0
  00005C  60e6                 bra.b    loc_0044

sub_005E:
  00005E  4e56ffbe             link.w   a6, #$ffbe
  000062  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  000068  2e2efff0             move.l   -$10(a6), d7
  00006C  67000010             beq.w    loc_007E
  000070  206effec             movea.l  -$14(a6), a0
  000074  216efff00020         move.l   -$10(a6), $20(a0)
  00007A  4efa000e             jmp      loc_008A(pc)

loc_007E:
  00007E  206effec             movea.l  -$14(a6), a0
  000082  43eeffe8             lea.l    -$18(a6), a1
  000086  21490020             move.l   a1, $20(a0)

loc_008A:
  00008A  206effec             movea.l  -$14(a6), a0
  00008E  217c000000040024     move.l   #$4, $24(a0)
  000096  202effec             move.l   -$14(a6), d0
  00009A  4281                 clr.l    d1
  00009C  243c0000a002         move.l   #$a002, d2
  0000A2  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0000A6  3d40ffe6             move.w   d0, -$1a(a6)
  0000AA  3e2effe6             move.w   -$1a(a6), d7
  0000AE  6700000c             beq.w    loc_00BC
  0000B2  302effe6             move.w   -$1a(a6), d0
  0000B6  48c0                 ext.l    d0

loc_00B8:
  0000B8  4e5e                 unlk     a6
  0000BA  4e75                 rts

loc_00BC:
  0000BC  206effec             movea.l  -$14(a6), a0
  0000C0  43eeffe8             lea.l    -$18(a6), a1
  0000C4  21490020             move.l   a1, $20(a0)
  0000C8  206effec             movea.l  -$14(a6), a0
  0000CC  217c000000040024     move.l   #$4, $24(a0)
  0000D4  202effec             move.l   -$14(a6), d0
  0000D8  4281                 clr.l    d1
  0000DA  243c0000a002         move.l   #$a002, d2
  0000E0  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0000E4  3d40ffe6             move.w   d0, -$1a(a6)
  0000E8  3e2effe6             move.w   -$1a(a6), d7
  0000EC  6700000a             beq.w    loc_00F8
  0000F0  302effe6             move.w   -$1a(a6), d0
  0000F4  48c0                 ext.l    d0
  0000F6  60c0                 bra.b    loc_00B8

loc_00F8:
  0000F8  202effe8             move.l   -$18(a6), d0
  0000FC  a122                 _NewHandle                               ; trap $A122
  0000FE  226efff4             movea.l  -$c(a6), a1
  000102  2288                 move.l   a0, (a1)
  000104  206efff4             movea.l  -$c(a6), a0
  000108  2e10                 move.l   (a0), d7
  00010A  66000006             bne.w    loc_0112
  00010E  7003                 moveq    #$3, d0
  000110  60a6                 bra.b    loc_00B8

loc_0112:
  000112  206efff4             movea.l  -$c(a6), a0
  000116  2050                 movea.l  (a0), a0
  000118  a029                 _HLock                                   ; trap $A029
  00011A  206efff4             movea.l  -$c(a6), a0
  00011E  2050                 movea.l  (a0), a0
  000120  226effec             movea.l  -$14(a6), a1
  000124  23500020             move.l   (a0), $20(a1)
  000128  206effec             movea.l  -$14(a6), a0
  00012C  216effe80024         move.l   -$18(a6), $24(a0)
  000132  202effec             move.l   -$14(a6), d0
  000136  4281                 clr.l    d1
  000138  243c0000a002         move.l   #$a002, d2
  00013E  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000142  3d40ffe6             move.w   d0, -$1a(a6)
  000146  206efff4             movea.l  -$c(a6), a0
  00014A  2050                 movea.l  (a0), a0
  00014C  a02a                 _HUnlock                                 ; trap $A02A
  00014E  302effe6             move.w   -$1a(a6), d0
  000152  48c0                 ext.l    d0
  000154  6000ff62             bra.w    loc_00B8

sub_0158:
  000158  4e56ffb2             link.w   a6, #$ffb2
  00015C  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  000162  202efff0             move.l   -$10(a6), d0
  000166  4281                 clr.l    d1
  000168  242efff4             move.l   -$c(a6), d2
  00016C  4ebafef0             jsr      sub_005E(pc)
  000170  3d40ffee             move.w   d0, -$12(a6)
  000174  206efff4             movea.l  -$c(a6), a0
  000178  2050                 movea.l  (a0), a0
  00017A  a029                 _HLock                                   ; trap $A029
  00017C  206efff4             movea.l  -$c(a6), a0
  000180  2050                 movea.l  (a0), a0
  000182  2d50ffea             move.l   (a0), -$16(a6)
  000186  206effea             movea.l  -$16(a6), a0
  00018A  2e280008             move.l   $8(a0), d7
  00018E  6700004e             beq.w    loc_01DE
  000192  202efff0             move.l   -$10(a6), d0
  000196  486effde             pea.l    -$22(a6)
  00019A  221f                 move.l   (a7)+, d1
  00019C  486effda             pea.l    -$26(a6)
  0001A0  241f                 move.l   (a7)+, d2
  0001A2  4ebafeba             jsr      sub_005E(pc)
  0001A6  3d40ffee             move.w   d0, -$12(a6)
  0001AA  3e2effee             move.w   -$12(a6), d7
  0001AE  67000006             beq.w    loc_01B6
  0001B2  4efa02be             jmp      loc_0472(pc)

loc_01B6:
  0001B6  206effea             movea.l  -$16(a6), a0
  0001BA  226effde             movea.l  -$22(a6), a1
  0001BE  b3e80008             cmpa.l   $8(a0), a1
  0001C2  67000010             beq.w    loc_01D4
  0001C6  206efff4             movea.l  -$c(a6), a0
  0001CA  2050                 movea.l  (a0), a0
  0001CC  a02a                 _HUnlock                                 ; trap $A02A
  0001CE  7018                 moveq    #$18, d0

loc_01D0:
  0001D0  4e5e                 unlk     a6
  0001D2  4e75                 rts

loc_01D4:
  0001D4  206effea             movea.l  -$16(a6), a0
  0001D8  216effda0008         move.l   -$26(a6), $8(a0)

loc_01DE:
  0001DE  206effea             movea.l  -$16(a6), a0
  0001E2  1028000c             move.b   $c(a0), d0
  0001E6  4efa0268             jmp      loc_0450(pc)

loc_01EA:
  0001EA  206effea             movea.l  -$16(a6), a0
  0001EE  d1fc00000014         adda.l   #$14, a0
  0001F4  202efff0             move.l   -$10(a6), d0
  0001F8  2208                 move.l   a0, d1
  0001FA  4ebaff5c             jsr      sub_0158(pc)
  0001FE  3d40ffee             move.w   d0, -$12(a6)
  000202  3e2effee             move.w   -$12(a6), d7
  000206  67000006             beq.w    loc_020E
  00020A  4efa0266             jmp      loc_0472(pc)

loc_020E:
  00020E  206effea             movea.l  -$16(a6), a0
  000212  d1fc00000018         adda.l   #$18, a0
  000218  202efff0             move.l   -$10(a6), d0
  00021C  2208                 move.l   a0, d1
  00021E  4ebaff38             jsr      sub_0158(pc)
  000222  3d40ffee             move.w   d0, -$12(a6)
  000226  3e2effee             move.w   -$12(a6), d7
  00022A  67000006             beq.w    loc_0232
  00022E  4efa0242             jmp      loc_0472(pc)

loc_0232:
  000232  206effea             movea.l  -$16(a6), a0
  000236  d1fc0000001c         adda.l   #$1c, a0
  00023C  202efff0             move.l   -$10(a6), d0
  000240  2208                 move.l   a0, d1
  000242  4ebaff14             jsr      sub_0158(pc)
  000246  3d40ffee             move.w   d0, -$12(a6)
  00024A  4efa0226             jmp      loc_0472(pc)

loc_024E:
  00024E  206effea             movea.l  -$16(a6), a0
  000252  3e28000e             move.w   $e(a0), d7
  000256  67000006             beq.w    loc_025E
  00025A  4efa0216             jmp      loc_0472(pc)

loc_025E:
  00025E  206effea             movea.l  -$16(a6), a0
  000262  d1fc00000014         adda.l   #$14, a0
  000268  202efff0             move.l   -$10(a6), d0
  00026C  2208                 move.l   a0, d1
  00026E  4ebafee8             jsr      sub_0158(pc)
  000272  3d40ffee             move.w   d0, -$12(a6)
  000276  3e2effee             move.w   -$12(a6), d7
  00027A  67000006             beq.w    loc_0282
  00027E  4efa01f2             jmp      loc_0472(pc)

loc_0282:
  000282  206effea             movea.l  -$16(a6), a0
  000286  20680014             movea.l  $14(a0), a0
  00028A  2050                 movea.l  (a0), a0
  00028C  08a800070004         bclr.b   #$7, $4(a0)
  000292  206efff4             movea.l  -$c(a6), a0
  000296  2010                 move.l   (a0), d0
  000298  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00029C  5580                 subq.l   #$2, d0
  00029E  2d40ffe2             move.l   d0, -$1e(a6)
  0002A2  2e2effe2             move.l   -$1e(a6), d7
  0002A6  66000006             bne.w    loc_02AE
  0002AA  4efa01c6             jmp      loc_0472(pc)

loc_02AE:
  0002AE  202effea             move.l   -$16(a6), d0
  0002B2  486effea             pea.l    -$16(a6)
  0002B6  221f                 move.l   (a7)+, d1
  0002B8  7401                 moveq    #$1, d2
  0002BA  4ead0252             jsr      $252(a5)                        ; -> CODE 5 JT70
  0002BE  202efff0             move.l   -$10(a6), d0
  0002C2  486effde             pea.l    -$22(a6)
  0002C6  221f                 move.l   (a7)+, d1
  0002C8  242effea             move.l   -$16(a6), d2
  0002CC  4ebafd90             jsr      sub_005E(pc)
  0002D0  3d40ffee             move.w   d0, -$12(a6)
  0002D4  3e2effee             move.w   -$12(a6), d7
  0002D8  67000006             beq.w    loc_02E0
  0002DC  4efa0194             jmp      loc_0472(pc)

loc_02E0:
  0002E0  53aeffe2             subq.l   #$1, -$1e(a6)
  0002E4  202effe2             move.l   -$1e(a6), d0
  0002E8  5280                 addq.l   #$1, d0
  0002EA  4a80                 tst.l    d0
  0002EC  67000032             beq.w    loc_0320
  0002F0  58aeffea             addq.l   #$4, -$16(a6)
  0002F4  202efff0             move.l   -$10(a6), d0
  0002F8  222effea             move.l   -$16(a6), d1
  0002FC  4ebafe5a             jsr      sub_0158(pc)
  000300  3d40ffee             move.w   d0, -$12(a6)
  000304  3e2effee             move.w   -$12(a6), d7
  000308  67000006             beq.w    loc_0310
  00030C  4efa0164             jmp      loc_0472(pc)

loc_0310:
  000310  206effea             movea.l  -$16(a6), a0
  000314  2050                 movea.l  (a0), a0
  000316  2050                 movea.l  (a0), a0
  000318  08a800070004         bclr.b   #$7, $4(a0)
  00031E  60c0                 bra.b    loc_02E0

loc_0320:
  000320  4efa0150             jmp      loc_0472(pc)

loc_0324:
  000324  206efff4             movea.l  -$c(a6), a0
  000328  2010                 move.l   (a0), d0
  00032A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00032E  2d40ffe2             move.l   d0, -$1e(a6)
  000332  206effea             movea.l  -$16(a6), a0
  000336  226effea             movea.l  -$16(a6), a1
  00033A  1029000d             move.b   $d(a1), d0
  00033E  e508                 lsl.b    #$2, d0
  000340  024000ff             andi.w   #$ff, d0
  000344  02800000ffff         andi.l   #$ffff, d0
  00034A  d1c0                 adda.l   d0, a0
  00034C  d1fc00000010         adda.l   #$10, a0
  000352  2d48ffea             move.l   a0, -$16(a6)

loc_0356:
  000356  53aeffe2             subq.l   #$1, -$1e(a6)
  00035A  202effe2             move.l   -$1e(a6), d0
  00035E  5280                 addq.l   #$1, d0
  000360  4a80                 tst.l    d0
  000362  67000024             beq.w    loc_0388
  000366  202efff0             move.l   -$10(a6), d0
  00036A  222effea             move.l   -$16(a6), d1
  00036E  4ebafde8             jsr      sub_0158(pc)
  000372  3d40ffee             move.w   d0, -$12(a6)
  000376  3e2effee             move.w   -$12(a6), d7
  00037A  67000006             beq.w    loc_0382
  00037E  4efa00f2             jmp      loc_0472(pc)

loc_0382:
  000382  50aeffea             addq.l   #$8, -$16(a6)
  000386  60ce                 bra.b    loc_0356

loc_0388:
  000388  4efa00e8             jmp      loc_0472(pc)

loc_038C:
  00038C  206efff4             movea.l  -$c(a6), a0
  000390  2010                 move.l   (a0), d0
  000392  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000396  2d40ffe2             move.l   d0, -$1e(a6)
  00039A  206effea             movea.l  -$16(a6), a0
  00039E  226effea             movea.l  -$16(a6), a1
  0003A2  1029000d             move.b   $d(a1), d0
  0003A6  e508                 lsl.b    #$2, d0
  0003A8  024000ff             andi.w   #$ff, d0
  0003AC  02800000ffff         andi.l   #$ffff, d0
  0003B2  d1c0                 adda.l   d0, a0
  0003B4  d1fc00000010         adda.l   #$10, a0
  0003BA  2d48ffe6             move.l   a0, -$1a(a6)

loc_03BE:
  0003BE  53aeffe2             subq.l   #$1, -$1e(a6)
  0003C2  202effe2             move.l   -$1e(a6), d0
  0003C6  5280                 addq.l   #$1, d0
  0003C8  4a80                 tst.l    d0
  0003CA  6700003c             beq.w    loc_0408
  0003CE  206effe6             movea.l  -$1a(a6), a0
  0003D2  0c100025             cmpi.b   #$25, (a0)
  0003D6  67000008             beq.w    loc_03E0
  0003DA  52aeffe6             addq.l   #$1, -$1a(a6)
  0003DE  60de                 bra.b    loc_03BE

loc_03E0:
  0003E0  52aeffe6             addq.l   #$1, -$1a(a6)
  0003E4  202efff0             move.l   -$10(a6), d0
  0003E8  222effe6             move.l   -$1a(a6), d1
  0003EC  4ebafd6a             jsr      sub_0158(pc)
  0003F0  206effe6             movea.l  -$1a(a6), a0
  0003F4  2050                 movea.l  (a0), a0
  0003F6  2050                 movea.l  (a0), a0
  0003F8  08a800070004         bclr.b   #$7, $4(a0)
  0003FE  5aaeffe6             addq.l   #$5, -$1a(a6)
  000402  5baeffe2             subq.l   #$5, -$1e(a6)
  000406  60b6                 bra.b    loc_03BE

loc_0408:
  000408  4efa0068             jmp      loc_0472(pc)

loc_040C:
  00040C  206effea             movea.l  -$16(a6), a0
  000410  226effea             movea.l  -$16(a6), a1
  000414  1429000d             move.b   $d(a1), d2
  000418  e50a                 lsl.b    #$2, d2
  00041A  024200ff             andi.w   #$ff, d2
  00041E  02820000ffff         andi.l   #$ffff, d2
  000424  d1c2                 adda.l   d2, a0
  000426  202efff0             move.l   -$10(a6), d0
  00042A  4281                 clr.l    d1
  00042C  d1fc00000010         adda.l   #$10, a0
  000432  2408                 move.l   a0, d2
  000434  4ebafc28             jsr      sub_005E(pc)
  000438  3d40ffee             move.w   d0, -$12(a6)
  00043C  3e2effee             move.w   -$12(a6), d7
  000440  67000006             beq.w    loc_0448
  000444  4efa002c             jmp      loc_0472(pc)

loc_0448:
  000448  4efa0028             jmp      loc_0472(pc)
  00044C  4efa0024             jmp      loc_0472(pc)

loc_0450:
  000450  024000ff             andi.w   #$ff, d0
  000454  0640fffb             addi.w   #$fffb, d0
  000458  6700ff32             beq.w    loc_038C
  00045C  5540                 subq.w   #$2, d0
  00045E  6700fec4             beq.w    loc_0324
  000462  5340                 subq.w   #$1, d0
  000464  6700fde8             beq.w    loc_024E
  000468  5340                 subq.w   #$1, d0
  00046A  6700fd7e             beq.w    loc_01EA
  00046E  5740                 subq.w   #$3, d0
  000470  679a                 beq.b    loc_040C

loc_0472:
  000472  206efff4             movea.l  -$c(a6), a0
  000476  2050                 movea.l  (a0), a0
  000478  a02a                 _HUnlock                                 ; trap $A02A
  00047A  302effee             move.w   -$12(a6), d0
  00047E  48c0                 ext.l    d0
  000480  6000fd4e             bra.w    loc_01D0

JT325:
  000484  4e56fe34             link.w   a6, #$fe34
  000488  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  00048E  426df12e             clr.w    -$ed2(a5)

loc_0492:
  000492  0c6d0004f12e         cmpi.w   #$4, -$ed2(a5)
  000498  66000008             bne.w    loc_04A2
  00049C  7013                 moveq    #$13, d0

loc_049E:
  00049E  4e5e                 unlk     a6
  0004A0  4e75                 rts

loc_04A2:
  0004A2  41edf130             lea.l    -$ed0(a5), a0
  0004A6  302df12e             move.w   -$ed2(a5), d0
  0004AA  c1fc019a             muls.w   #$19a, d0
  0004AE  d1c0                 adda.l   d0, a0
  0004B0  2e10                 move.l   (a0), d7
  0004B2  66000006             bne.w    loc_04BA
  0004B6  4efa0008             jmp      loc_04C0(pc)

loc_04BA:
  0004BA  526df12e             addq.w   #$1, -$ed2(a5)
  0004BE  60d2                 bra.b    loc_0492

loc_04C0:
  0004C0  2f0c                 move.l   a4, -(a7)
  0004C2  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0004C6  285f                 movea.l  (a7)+, a4
  0004C8  206efff0             movea.l  -$10(a6), a0
  0004CC  d1fc0000000a         adda.l   #$a, a0
  0004D2  2d48ff8c             move.l   a0, -$74(a6)
  0004D6  206efff0             movea.l  -$10(a6), a0
  0004DA  3d680006ff90         move.w   $6(a0), -$70(a6)
  0004E0  206efff0             movea.l  -$10(a6), a0
  0004E4  1d680009ff94         move.b   $9(a0), -$6c(a6)
  0004EA  426eff96             clr.w    -$6a(a6)
  0004EE  2f0c                 move.l   a4, -(a7)
  0004F0  486eff7a             pea.l    -$86(a6)
  0004F4  201f                 move.l   (a7)+, d0
  0004F6  4281                 clr.l    d1
  0004F8  243c0000a00c         move.l   #$a00c, d2
  0004FE  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000502  285f                 movea.l  (a7)+, a4
  000504  3d40ffca             move.w   d0, -$36(a6)

loc_0508:
  000508  3e2effca             move.w   -$36(a6), d7
  00050C  67000036             beq.w    loc_0544
  000510  0c6effddffca         cmpi.w   #$ffdd, -$36(a6)
  000516  6706                 beq.b    loc_051E
  000518  0c6effd5ffca         cmpi.w   #$ffd5, -$36(a6)

loc_051E:
  00051E  6600000c             bne.w    loc_052C
  000522  3d7c0002ffca         move.w   #$2, -$36(a6)
  000528  4efa0010             jmp      loc_053A(pc)

loc_052C:
  00052C  3e2effca             move.w   -$36(a6), d7
  000530  6c000008             bge.w    loc_053A
  000534  3d7c001effca         move.w   #$1e, -$36(a6)

loc_053A:
  00053A  302effca             move.w   -$36(a6), d0
  00053E  48c0                 ext.l    d0
  000540  6000ff5c             bra.w    loc_049E

loc_0544:
  000544  2d6effc6fe5c         move.l   -$3a(a6), -$1a4(a6)
  00054A  1d7c0001ff95         move.b   #$1, -$6b(a6)
  000550  42aeff96             clr.l    -$6a(a6)
  000554  2f0c                 move.l   a4, -(a7)
  000556  486eff7a             pea.l    -$86(a6)
  00055A  201f                 move.l   (a7)+, d0
  00055C  4281                 clr.l    d1
  00055E  243c0000a000         move.l   #$a000, d2
  000564  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000568  285f                 movea.l  (a7)+, a4
  00056A  3d40ffca             move.w   d0, -$36(a6)
  00056E  3e2effca             move.w   -$36(a6), d7
  000572  67000004             beq.w    loc_0578
  000576  6090                 bra.b    loc_0508

loc_0578:
  000578  3d7c0001ffa6         move.w   #$1, -$5a(a6)
  00057E  42aeffa8             clr.l    -$58(a6)
  000582  2f0c                 move.l   a4, -(a7)
  000584  486eff7a             pea.l    -$86(a6)
  000588  201f                 move.l   (a7)+, d0
  00058A  4281                 clr.l    d1
  00058C  243c0000a044         move.l   #$a044, d2
  000592  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000596  285f                 movea.l  (a7)+, a4
  000598  3d40ffca             move.w   d0, -$36(a6)
  00059C  3e2effca             move.w   -$36(a6), d7
  0005A0  67000006             beq.w    loc_05A8
  0005A4  6000ff62             bra.w    loc_0508

loc_05A8:
  0005A8  2f0c                 move.l   a4, -(a7)
  0005AA  42a7                 clr.l    -(a7)
  0005AC  3f3c014b             move.w   #$14b, -(a7)
  0005B0  a9ba                 _GetString                               ; trap $A9BA
  0005B2  205f                 movea.l  (a7)+, a0
  0005B4  285f                 movea.l  (a7)+, a4
  0005B6  2d48ffec             move.l   a0, -$14(a6)
  0005BA  2f0c                 move.l   a4, -(a7)
  0005BC  206effec             movea.l  -$14(a6), a0
  0005C0  a029                 _HLock                                   ; trap $A029
  0005C2  285f                 movea.l  (a7)+, a4
  0005C4  2f0c                 move.l   a4, -(a7)
  0005C6  206effec             movea.l  -$14(a6), a0
  0005CA  43edf130             lea.l    -$ed0(a5), a1
  0005CE  302df12e             move.w   -$ed2(a5), d0
  0005D2  c1fc019a             muls.w   #$19a, d0
  0005D6  d3c0                 adda.l   d0, a1
  0005D8  2009                 move.l   a1, d0
  0005DA  2210                 move.l   (a0), d1
  0005DC  4ead0272             jsr      $272(a5)                        ; -> CODE 5 JT74
  0005E0  285f                 movea.l  (a7)+, a4
  0005E2  3d40ffca             move.w   d0, -$36(a6)
  0005E6  2f0c                 move.l   a4, -(a7)
  0005E8  206effec             movea.l  -$14(a6), a0
  0005EC  a02a                 _HUnlock                                 ; trap $A02A
  0005EE  285f                 movea.l  (a7)+, a4
  0005F0  2f0c                 move.l   a4, -(a7)
  0005F2  2f2effec             move.l   -$14(a6), -(a7)
  0005F6  a9a3                 _ReleaseResource                         ; trap $A9A3
  0005F8  285f                 movea.l  (a7)+, a4
  0005FA  41eeff60             lea.l    -$a0(a6), a0
  0005FE  2d48ff9a             move.l   a0, -$66(a6)
  000602  2d7c0000001aff9e     move.l   #$1a, -$62(a6)
  00060A  2f0c                 move.l   a4, -(a7)
  00060C  486eff7a             pea.l    -$86(a6)
  000610  201f                 move.l   (a7)+, d0
  000612  4281                 clr.l    d1
  000614  243c0000a002         move.l   #$a002, d2
  00061A  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  00061E  285f                 movea.l  (a7)+, a4
  000620  3d40ffca             move.w   d0, -$36(a6)
  000624  3e2effca             move.w   -$36(a6), d7
  000628  67000006             beq.w    loc_0630
  00062C  6000feda             bra.w    loc_0508

loc_0630:
  000630  0c6e0006ff60         cmpi.w   #$6, -$a0(a6)
  000636  67000008             beq.w    loc_0640
  00063A  7018                 moveq    #$18, d0
  00063C  6000fe60             bra.w    loc_049E

loc_0640:
  000640  2f0c                 move.l   a4, -(a7)
  000642  41edf130             lea.l    -$ed0(a5), a0
  000646  322df12e             move.w   -$ed2(a5), d1
  00064A  c3fc019a             muls.w   #$19a, d1
  00064E  d1c1                 adda.l   d1, a0
  000650  486eff7a             pea.l    -$86(a6)
  000654  201f                 move.l   (a7)+, d0
  000656  2208                 move.l   a0, d1
  000658  4ebafafe             jsr      sub_0158(pc)
  00065C  285f                 movea.l  (a7)+, a4
  00065E  3d40ffca             move.w   d0, -$36(a6)
  000662  3e2effca             move.w   -$36(a6), d7
  000666  67000006             beq.w    loc_066E
  00066A  6000fe9c             bra.w    loc_0508

loc_066E:
  00066E  2f0c                 move.l   a4, -(a7)
  000670  486eff7a             pea.l    -$86(a6)
  000674  201f                 move.l   (a7)+, d0
  000676  4281                 clr.l    d1
  000678  243c0000a001         move.l   #$a001, d2
  00067E  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000682  285f                 movea.l  (a7)+, a4
  000684  3d40ffca             move.w   d0, -$36(a6)
  000688  3e2effca             move.w   -$36(a6), d7
  00068C  67000006             beq.w    loc_0694
  000690  6000fe76             bra.w    loc_0508

loc_0694:
  000694  2f0c                 move.l   a4, -(a7)
  000696  41edf130             lea.l    -$ed0(a5), a0
  00069A  302df12e             move.w   -$ed2(a5), d0
  00069E  c1fc019a             muls.w   #$19a, d0
  0006A2  d1c0                 adda.l   d0, a0
  0006A4  2f280004             move.l   $4(a0), -(a7)
  0006A8  206efff0             movea.l  -$10(a6), a0
  0006AC  d1fc0000000a         adda.l   #$a, a0
  0006B2  2f08                 move.l   a0, -(a7)
  0006B4  a91a                 _SetWTitle                               ; trap $A91A
  0006B6  285f                 movea.l  (a7)+, a4
  0006B8  41edf130             lea.l    -$ed0(a5), a0
  0006BC  302df12e             move.w   -$ed2(a5), d0
  0006C0  c1fc019a             muls.w   #$19a, d0
  0006C4  d1c0                 adda.l   d0, a0
  0006C6  226efff0             movea.l  -$10(a6), a1
  0006CA  c149                 exg.l    a0, a1
  0006CC  d3fc000000d4         adda.l   #$d4, a1
  0006D2  704a                 moveq    #$4a, d0
  0006D4  a02e                 _BlockMove                               ; trap $A02E
  0006D6  41edf130             lea.l    -$ed0(a5), a0
  0006DA  302df12e             move.w   -$ed2(a5), d0
  0006DE  c1fc019a             muls.w   #$19a, d0
  0006E2  d1c0                 adda.l   d0, a0
  0006E4  08a800060198         bclr.b   #$6, $198(a0)
  0006EA  41edf130             lea.l    -$ed0(a5), a0
  0006EE  302df12e             move.w   -$ed2(a5), d0
  0006F2  c1fc019a             muls.w   #$19a, d0
  0006F6  d1c0                 adda.l   d0, a0
  0006F8  08a800040198         bclr.b   #$4, $198(a0)
  0006FE  41edf130             lea.l    -$ed0(a5), a0
  000702  302df12e             move.w   -$ed2(a5), d0
  000706  c1fc019a             muls.w   #$19a, d0
  00070A  d1c0                 adda.l   d0, a0
  00070C  08a800020198         bclr.b   #$2, $198(a0)
  000712  41edf130             lea.l    -$ed0(a5), a0
  000716  302df12e             move.w   -$ed2(a5), d0
  00071A  c1fc019a             muls.w   #$19a, d0
  00071E  d1c0                 adda.l   d0, a0
  000720  08a800050198         bclr.b   #$5, $198(a0)
  000726  41edf130             lea.l    -$ed0(a5), a0
  00072A  302df12e             move.w   -$ed2(a5), d0
  00072E  c1fc019a             muls.w   #$19a, d0
  000732  d1c0                 adda.l   d0, a0
  000734  217c0000000100ac     move.l   #$1, $ac(a0)
  00073C  41edf130             lea.l    -$ed0(a5), a0
  000740  302df12e             move.w   -$ed2(a5), d0
  000744  c1fc019a             muls.w   #$19a, d0
  000748  d1c0                 adda.l   d0, a0
  00074A  217c0000000100a8     move.l   #$1, $a8(a0)
  000752  2f0c                 move.l   a4, -(a7)
  000754  41edf130             lea.l    -$ed0(a5), a0
  000758  302df12e             move.w   -$ed2(a5), d0
  00075C  c1fc019a             muls.w   #$19a, d0
  000760  d1c0                 adda.l   d0, a0
  000762  2f280004             move.l   $4(a0), -(a7)
  000766  a91f                 _SelectWindow                            ; trap $A91F
  000768  285f                 movea.l  (a7)+, a4
  00076A  2f0c                 move.l   a4, -(a7)
  00076C  41edf130             lea.l    -$ed0(a5), a0
  000770  302df12e             move.w   -$ed2(a5), d0
  000774  c1fc019a             muls.w   #$19a, d0
  000778  d1c0                 adda.l   d0, a0
  00077A  2f280004             move.l   $4(a0), -(a7)
  00077E  a915                 _ShowWindow                              ; trap $A915
  000780  285f                 movea.l  (a7)+, a4
  000782  2f0c                 move.l   a4, -(a7)
  000784  4280                 clr.l    d0
  000786  41fa06ca             lea.l    $e52(pc), a0
  00078A  2208                 move.l   a0, d1
  00078C  7403                 moveq    #$3, d2
  00078E  486effcc             pea.l    -$34(a6)
  000792  261f                 move.l   (a7)+, d3
  000794  4284                 clr.l    d4
  000796  4285                 clr.l    d5
  000798  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  00079C  285f                 movea.l  (a7)+, a4
  00079E  3d40ffca             move.w   d0, -$36(a6)
  0007A2  3e2effca             move.w   -$36(a6), d7
  0007A6  6700000c             beq.w    loc_07B4
  0007AA  302effca             move.w   -$36(a6), d0
  0007AE  48c0                 ext.l    d0
  0007B0  6000fcec             bra.w    loc_049E

loc_07B4:
  0007B4  206effcc             movea.l  -$34(a6), a0
  0007B8  2050                 movea.l  (a0), a0
  0007BA  43edf130             lea.l    -$ed0(a5), a1
  0007BE  302df12e             move.w   -$ed2(a5), d0
  0007C2  c1fc019a             muls.w   #$19a, d0
  0007C6  d3c0                 adda.l   d0, a1
  0007C8  236800100150         move.l   $10(a0), $150(a1)
  0007CE  2f0c                 move.l   a4, -(a7)
  0007D0  4280                 clr.l    d0
  0007D2  41fa0682             lea.l    $e56(pc), a0
  0007D6  2208                 move.l   a0, d1
  0007D8  7403                 moveq    #$3, d2
  0007DA  486effcc             pea.l    -$34(a6)
  0007DE  261f                 move.l   (a7)+, d3
  0007E0  4284                 clr.l    d4
  0007E2  4285                 clr.l    d5
  0007E4  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0007E8  285f                 movea.l  (a7)+, a4
  0007EA  3d40ffca             move.w   d0, -$36(a6)
  0007EE  3e2effca             move.w   -$36(a6), d7
  0007F2  6700000c             beq.w    loc_0800
  0007F6  302effca             move.w   -$36(a6), d0
  0007FA  48c0                 ext.l    d0
  0007FC  6000fca0             bra.w    loc_049E

loc_0800:
  000800  206effcc             movea.l  -$34(a6), a0
  000804  2050                 movea.l  (a0), a0
  000806  43edf130             lea.l    -$ed0(a5), a1
  00080A  302df12e             move.w   -$ed2(a5), d0
  00080E  c1fc019a             muls.w   #$19a, d0
  000812  d3c0                 adda.l   d0, a1
  000814  20280010             move.l   $10(a0), d0
  000818  d3fc00000154         adda.l   #$154, a1
  00081E  2049                 movea.l  a1, a0
  000820  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000824  2f0c                 move.l   a4, -(a7)
  000826  4280                 clr.l    d0
  000828  41fa0630             lea.l    $e5a(pc), a0
  00082C  2208                 move.l   a0, d1
  00082E  7403                 moveq    #$3, d2
  000830  486effcc             pea.l    -$34(a6)
  000834  261f                 move.l   (a7)+, d3
  000836  4284                 clr.l    d4
  000838  4285                 clr.l    d5
  00083A  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  00083E  285f                 movea.l  (a7)+, a4
  000840  3d40ffca             move.w   d0, -$36(a6)
  000844  3e2effca             move.w   -$36(a6), d7
  000848  6700000c             beq.w    loc_0856
  00084C  302effca             move.w   -$36(a6), d0
  000850  48c0                 ext.l    d0
  000852  6000fc4a             bra.w    loc_049E

loc_0856:
  000856  206effcc             movea.l  -$34(a6), a0
  00085A  2050                 movea.l  (a0), a0
  00085C  43edf130             lea.l    -$ed0(a5), a1
  000860  302df12e             move.w   -$ed2(a5), d0
  000864  c1fc019a             muls.w   #$19a, d0
  000868  d3c0                 adda.l   d0, a1
  00086A  23680010013e         move.l   $10(a0), $13e(a1)
  000870  2f0c                 move.l   a4, -(a7)
  000872  4280                 clr.l    d0
  000874  41fa05e8             lea.l    $e5e(pc), a0
  000878  2208                 move.l   a0, d1
  00087A  7403                 moveq    #$3, d2
  00087C  486effcc             pea.l    -$34(a6)
  000880  261f                 move.l   (a7)+, d3
  000882  4284                 clr.l    d4
  000884  4285                 clr.l    d5
  000886  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  00088A  285f                 movea.l  (a7)+, a4
  00088C  3d40ffca             move.w   d0, -$36(a6)
  000890  3e2effca             move.w   -$36(a6), d7
  000894  6700000c             beq.w    loc_08A2
  000898  302effca             move.w   -$36(a6), d0
  00089C  48c0                 ext.l    d0
  00089E  6000fbfe             bra.w    loc_049E

loc_08A2:
  0008A2  206effcc             movea.l  -$34(a6), a0
  0008A6  2050                 movea.l  (a0), a0
  0008A8  43edf130             lea.l    -$ed0(a5), a1
  0008AC  302df12e             move.w   -$ed2(a5), d0
  0008B0  c1fc019a             muls.w   #$19a, d0
  0008B4  d3c0                 adda.l   d0, a1
  0008B6  236800100142         move.l   $10(a0), $142(a1)
  0008BC  236800140146         move.l   $14(a0), $146(a1)
  0008C2  33680018014a         move.w   $18(a0), $14a(a1)
  0008C8  2f0c                 move.l   a4, -(a7)
  0008CA  4280                 clr.l    d0
  0008CC  41fa0594             lea.l    $e62(pc), a0
  0008D0  2208                 move.l   a0, d1
  0008D2  7403                 moveq    #$3, d2
  0008D4  486effcc             pea.l    -$34(a6)
  0008D8  261f                 move.l   (a7)+, d3
  0008DA  4284                 clr.l    d4
  0008DC  4285                 clr.l    d5
  0008DE  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0008E2  285f                 movea.l  (a7)+, a4
  0008E4  3d40ffca             move.w   d0, -$36(a6)
  0008E8  3e2effca             move.w   -$36(a6), d7
  0008EC  6700000c             beq.w    loc_08FA
  0008F0  302effca             move.w   -$36(a6), d0
  0008F4  48c0                 ext.l    d0
  0008F6  6000fba6             bra.w    loc_049E

loc_08FA:
  0008FA  206effcc             movea.l  -$34(a6), a0
  0008FE  2050                 movea.l  (a0), a0
  000900  43edf130             lea.l    -$ed0(a5), a1
  000904  302df12e             move.w   -$ed2(a5), d0
  000908  c1fc019a             muls.w   #$19a, d0
  00090C  d3c0                 adda.l   d0, a1
  00090E  23680010014c         move.l   $10(a0), $14c(a1)
  000914  2f0c                 move.l   a4, -(a7)
  000916  4280                 clr.l    d0
  000918  41fa054c             lea.l    $e66(pc), a0
  00091C  2208                 move.l   a0, d1
  00091E  7403                 moveq    #$3, d2
  000920  486effcc             pea.l    -$34(a6)
  000924  261f                 move.l   (a7)+, d3
  000926  4284                 clr.l    d4
  000928  4285                 clr.l    d5
  00092A  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  00092E  285f                 movea.l  (a7)+, a4
  000930  3d40ffca             move.w   d0, -$36(a6)
  000934  3e2effca             move.w   -$36(a6), d7
  000938  6700000c             beq.w    loc_0946
  00093C  302effca             move.w   -$36(a6), d0
  000940  48c0                 ext.l    d0
  000942  6000fb5a             bra.w    loc_049E

loc_0946:
  000946  41edf130             lea.l    -$ed0(a5), a0
  00094A  302df12e             move.w   -$ed2(a5), d0
  00094E  c1fc019a             muls.w   #$19a, d0
  000952  d1c0                 adda.l   d0, a0
  000954  216effcc016a         move.l   -$34(a6), $16a(a0)
  00095A  2f0c                 move.l   a4, -(a7)
  00095C  4280                 clr.l    d0
  00095E  41fa050a             lea.l    $e6a(pc), a0
  000962  2208                 move.l   a0, d1
  000964  7405                 moveq    #$5, d2
  000966  486effcc             pea.l    -$34(a6)
  00096A  261f                 move.l   (a7)+, d3
  00096C  4284                 clr.l    d4
  00096E  4285                 clr.l    d5
  000970  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000974  285f                 movea.l  (a7)+, a4
  000976  3d40ffca             move.w   d0, -$36(a6)
  00097A  3e2effca             move.w   -$36(a6), d7
  00097E  6700000c             beq.w    loc_098C
  000982  302effca             move.w   -$36(a6), d0
  000986  48c0                 ext.l    d0
  000988  6000fb14             bra.w    loc_049E

loc_098C:
  00098C  206effcc             movea.l  -$34(a6), a0
  000990  2050                 movea.l  (a0), a0
  000992  43edf130             lea.l    -$ed0(a5), a1
  000996  302df12e             move.w   -$ed2(a5), d0
  00099A  c1fc019a             muls.w   #$19a, d0
  00099E  d3c0                 adda.l   d0, a1
  0009A0  33680016016e         move.w   $16(a0), $16e(a1)
  0009A6  206effcc             movea.l  -$34(a6), a0
  0009AA  2050                 movea.l  (a0), a0
  0009AC  43edf130             lea.l    -$ed0(a5), a1
  0009B0  302df12e             move.w   -$ed2(a5), d0
  0009B4  c1fc019a             muls.w   #$19a, d0
  0009B8  d3c0                 adda.l   d0, a1
  0009BA  3368001a0170         move.w   $1a(a0), $170(a1)
  0009C0  206effcc             movea.l  -$34(a6), a0
  0009C4  2050                 movea.l  (a0), a0
  0009C6  43edf130             lea.l    -$ed0(a5), a1
  0009CA  302df12e             move.w   -$ed2(a5), d0
  0009CE  c1fc019a             muls.w   #$19a, d0
  0009D2  d3c0                 adda.l   d0, a1
  0009D4  3368001e0172         move.w   $1e(a0), $172(a1)
  0009DA  206effcc             movea.l  -$34(a6), a0
  0009DE  2050                 movea.l  (a0), a0
  0009E0  43edf130             lea.l    -$ed0(a5), a1
  0009E4  302df12e             move.w   -$ed2(a5), d0
  0009E8  c1fc019a             muls.w   #$19a, d0
  0009EC  d3c0                 adda.l   d0, a1
  0009EE  336800220174         move.w   $22(a0), $174(a1)
  0009F4  206effcc             movea.l  -$34(a6), a0
  0009F8  2050                 movea.l  (a0), a0
  0009FA  43edf130             lea.l    -$ed0(a5), a1
  0009FE  302df12e             move.w   -$ed2(a5), d0
  000A02  c1fc019a             muls.w   #$19a, d0
  000A06  d3c0                 adda.l   d0, a1
  000A08  336800260176         move.w   $26(a0), $176(a1)
  000A0E  206effcc             movea.l  -$34(a6), a0
  000A12  2050                 movea.l  (a0), a0
  000A14  43edf130             lea.l    -$ed0(a5), a1
  000A18  302df12e             move.w   -$ed2(a5), d0
  000A1C  c1fc019a             muls.w   #$19a, d0
  000A20  d3c0                 adda.l   d0, a1
  000A22  3368002a0178         move.w   $2a(a0), $178(a1)
  000A28  2f0c                 move.l   a4, -(a7)
  000A2A  42a7                 clr.l    -(a7)
  000A2C  3f3c014c             move.w   #$14c, -(a7)
  000A30  a9ba                 _GetString                               ; trap $A9BA
  000A32  205f                 movea.l  (a7)+, a0
  000A34  285f                 movea.l  (a7)+, a4
  000A36  2d48ffec             move.l   a0, -$14(a6)
  000A3A  2f0c                 move.l   a4, -(a7)
  000A3C  206effec             movea.l  -$14(a6), a0
  000A40  a029                 _HLock                                   ; trap $A029
  000A42  285f                 movea.l  (a7)+, a4
  000A44  2f0c                 move.l   a4, -(a7)
  000A46  206effec             movea.l  -$14(a6), a0
  000A4A  2050                 movea.l  (a0), a0
  000A4C  5288                 addq.l   #$1, a0
  000A4E  2f08                 move.l   a0, -(a7)
  000A50  206effec             movea.l  -$14(a6), a0
  000A54  2050                 movea.l  (a0), a0
  000A56  1010                 move.b   (a0), d0
  000A58  4880                 ext.w    d0
  000A5A  48c0                 ext.l    d0
  000A5C  2f00                 move.l   d0, -(a7)
  000A5E  41edf130             lea.l    -$ed0(a5), a0
  000A62  302df12e             move.w   -$ed2(a5), d0
  000A66  c1fc019a             muls.w   #$19a, d0
  000A6A  d1c0                 adda.l   d0, a0
  000A6C  2f2800a4             move.l   $a4(a0), -(a7)
  000A70  a9de                 _TEInsert                                ; trap $A9DE
  000A72  285f                 movea.l  (a7)+, a4
  000A74  2f0c                 move.l   a4, -(a7)
  000A76  206effec             movea.l  -$14(a6), a0
  000A7A  a02a                 _HUnlock                                 ; trap $A02A
  000A7C  285f                 movea.l  (a7)+, a4
  000A7E  2f0c                 move.l   a4, -(a7)
  000A80  2f2effec             move.l   -$14(a6), -(a7)
  000A84  a9a3                 _ReleaseResource                         ; trap $A9A3
  000A86  285f                 movea.l  (a7)+, a4
  000A88  2f0c                 move.l   a4, -(a7)
  000A8A  7020                 moveq    #$20, d0
  000A8C  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000A90  285f                 movea.l  (a7)+, a4
  000A92  2f0c                 move.l   a4, -(a7)
  000A94  202efe5c             move.l   -$1a4(a6), d0
  000A98  486efe60             pea.l    -$1a0(a6)
  000A9C  221f                 move.l   (a7)+, d1
  000A9E  4ead043a             jsr      $43a(a5)                        ; -> CODE 11 JT131
  000AA2  285f                 movea.l  (a7)+, a4
  000AA4  2f0c                 move.l   a4, -(a7)
  000AA6  122efe60             move.b   -$1a0(a6), d1
  000AAA  4881                 ext.w    d1
  000AAC  48c1                 ext.l    d1
  000AAE  486efe61             pea.l    -$19f(a6)
  000AB2  201f                 move.l   (a7)+, d0
  000AB4  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000AB8  285f                 movea.l  (a7)+, a4
  000ABA  2f0c                 move.l   a4, -(a7)
  000ABC  700d                 moveq    #$d, d0
  000ABE  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000AC2  285f                 movea.l  (a7)+, a4
  000AC4  2e2efff4             move.l   -$c(a6), d7
  000AC8  66000008             bne.w    loc_0AD2
  000ACC  4280                 clr.l    d0
  000ACE  6000f9ce             bra.w    loc_049E

loc_0AD2:
  000AD2  2f0c                 move.l   a4, -(a7)
  000AD4  4280                 clr.l    d0
  000AD6  41fa0398             lea.l    $e70(pc), a0
  000ADA  2208                 move.l   a0, d1
  000ADC  7403                 moveq    #$3, d2
  000ADE  486effcc             pea.l    -$34(a6)
  000AE2  261f                 move.l   (a7)+, d3
  000AE4  4284                 clr.l    d4
  000AE6  4285                 clr.l    d5
  000AE8  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000AEC  285f                 movea.l  (a7)+, a4
  000AEE  3d40ffca             move.w   d0, -$36(a6)
  000AF2  3e2effca             move.w   -$36(a6), d7
  000AF6  6700000c             beq.w    loc_0B04
  000AFA  302effca             move.w   -$36(a6), d0
  000AFE  48c0                 ext.l    d0
  000B00  6000f99c             bra.w    loc_049E

loc_0B04:
  000B04  2f0c                 move.l   a4, -(a7)
  000B06  202effcc             move.l   -$34(a6), d0
  000B0A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000B0E  285f                 movea.l  (a7)+, a4
  000B10  4a80                 tst.l    d0
  000B12  66000008             bne.w    loc_0B1C
  000B16  4280                 clr.l    d0
  000B18  6000f984             bra.w    loc_049E

loc_0B1C:
  000B1C  2f0c                 move.l   a4, -(a7)
  000B1E  486effcc             pea.l    -$34(a6)
  000B22  201f                 move.l   (a7)+, d0
  000B24  4ead0572             jsr      $572(a5)                        ; -> CODE 16 JT170
  000B28  285f                 movea.l  (a7)+, a4
  000B2A  3d40ffca             move.w   d0, -$36(a6)
  000B2E  3e2effca             move.w   -$36(a6), d7
  000B32  6700000c             beq.w    loc_0B40
  000B36  302effca             move.w   -$36(a6), d0
  000B3A  48c0                 ext.l    d0
  000B3C  6000f960             bra.w    loc_049E

loc_0B40:
  000B40  3b7cfffeedac         move.w   #$fffe, -$1254(a5)
  000B46  2b6effcceda8         move.l   -$34(a6), -$1258(a5)
  000B4C  206effcc             movea.l  -$34(a6), a0
  000B50  2050                 movea.l  (a0), a0
  000B52  08a800070004         bclr.b   #$7, $4(a0)
  000B58  2f0c                 move.l   a4, -(a7)
  000B5A  206effcc             movea.l  -$34(a6), a0
  000B5E  a029                 _HLock                                   ; trap $A029
  000B60  285f                 movea.l  (a7)+, a4
  000B62  206effcc             movea.l  -$34(a6), a0
  000B66  2050                 movea.l  (a0), a0
  000B68  2b680010edae         move.l   $10(a0), -$1252(a5)
  000B6E  206effcc             movea.l  -$34(a6), a0
  000B72  2050                 movea.l  (a0), a0
  000B74  226effcc             movea.l  -$34(a6), a1
  000B78  2251                 movea.l  (a1), a1
  000B7A  1029000d             move.b   $d(a1), d0
  000B7E  e508                 lsl.b    #$2, d0
  000B80  024000ff             andi.w   #$ff, d0
  000B84  02800000ffff         andi.l   #$ffff, d0
  000B8A  d1c0                 adda.l   d0, a0
  000B8C  43edf130             lea.l    -$ed0(a5), a1
  000B90  302df12e             move.w   -$ed2(a5), d0
  000B94  c1fc019a             muls.w   #$19a, d0
  000B98  d3c0                 adda.l   d0, a1
  000B9A  d1fc00000010         adda.l   #$10, a0
  000BA0  23480194             move.l   a0, $194(a1)
  000BA4  41edf130             lea.l    -$ed0(a5), a0
  000BA8  302df12e             move.w   -$ed2(a5), d0
  000BAC  c1fc019a             muls.w   #$19a, d0
  000BB0  d1c0                 adda.l   d0, a0
  000BB2  20680194             movea.l  $194(a0), a0
  000BB6  d1ededae             adda.l   -$1252(a5), a0
  000BBA  43edf130             lea.l    -$ed0(a5), a1
  000BBE  302df12e             move.w   -$ed2(a5), d0
  000BC2  c1fc019a             muls.w   #$19a, d0
  000BC6  d3c0                 adda.l   d0, a1
  000BC8  5388                 subq.l   #$1, a0
  000BCA  23480190             move.l   a0, $190(a1)
  000BCE  422dedb2             clr.b    -$124e(a5)
  000BD2  2f0c                 move.l   a4, -(a7)
  000BD4  486deda8             pea.l    -$1258(a5)
  000BD8  201f                 move.l   (a7)+, d0
  000BDA  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  000BDE  285f                 movea.l  (a7)+, a4
  000BE0  3d40ffca             move.w   d0, -$36(a6)
  000BE4  41edf130             lea.l    -$ed0(a5), a0
  000BE8  302df12e             move.w   -$ed2(a5), d0
  000BEC  c1fc019a             muls.w   #$19a, d0
  000BF0  d1c0                 adda.l   d0, a0
  000BF2  08a800070198         bclr.b   #$7, $198(a0)
  000BF8  41edf130             lea.l    -$ed0(a5), a0
  000BFC  302df12e             move.w   -$ed2(a5), d0
  000C00  c1fc019a             muls.w   #$19a, d0
  000C04  d1c0                 adda.l   d0, a0
  000C06  216deda80182         move.l   -$1258(a5), $182(a0)
  000C0C  216dedac0186         move.l   -$1254(a5), $186(a0)
  000C12  216dedb0018a         move.l   -$1250(a5), $18a(a0)
  000C18  41edf130             lea.l    -$ed0(a5), a0
  000C1C  302df12e             move.w   -$ed2(a5), d0
  000C20  c1fc019a             muls.w   #$19a, d0
  000C24  d1c0                 adda.l   d0, a0
  000C26  08e800020198         bset.b   #$2, $198(a0)
  000C2C  4280                 clr.l    d0
  000C2E  6000f86e             bra.w    loc_049E

JT324:
  000C32  4e56ffcc             link.w   a6, #$ffcc
  000C36  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000C3C  70ff                 moveq    #$ff, d0
  000C3E  4eba001a             jsr      sub_0C5A(pc)
  000C42  4e5e                 unlk     a6
  000C44  4e75                 rts

JT323:
  000C46  4e56ffcc             link.w   a6, #$ffcc
  000C4A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000C50  4280                 clr.l    d0
  000C52  4eba0006             jsr      sub_0C5A(pc)
  000C56  4e5e                 unlk     a6
  000C58  4e75                 rts

sub_0C5A:
  000C5A  4e56ff6a             link.w   a6, #$ff6a
  000C5E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000C64  302df12e             move.w   -$ed2(a5), d0
  000C68  48c0                 ext.l    d0
  000C6A  2d40ff9a             move.l   d0, -$66(a6)
  000C6E  486eff92             pea.l    -$6e(a6)
  000C72  201f                 move.l   (a7)+, d0
  000C74  4281                 clr.l    d1
  000C76  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000C7A  2d40ffa2             move.l   d0, -$5e(a6)
  000C7E  2e2effa2             move.l   -$5e(a6), d7
  000C82  6700000a             beq.w    loc_0C8E
  000C86  202effa2             move.l   -$5e(a6), d0

loc_0C8A:
  000C8A  4e5e                 unlk     a6
  000C8C  4e75                 rts

loc_0C8E:
  000C8E  202eff92             move.l   -$6e(a6), d0
  000C92  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000C96  4a80                 tst.l    d0
  000C98  660000be             bne.w    loc_0D58
  000C9C  3d7c003cffa8         move.w   #$3c, -$58(a6)
  000CA2  3d7c0050ffa6         move.w   #$50, -$5a(a6)
  000CA8  2d7c41504c77ff9e     move.l   #$41504c77, -$62(a6)
  000CB0  486effa6             pea.l    -$5a(a6)
  000CB4  201f                 move.l   (a7)+, d0
  000CB6  4281                 clr.l    d1
  000CB8  4282                 clr.l    d2
  000CBA  7601                 moveq    #$1, d3
  000CBC  486eff9e             pea.l    -$62(a6)
  000CC0  281f                 move.l   (a7)+, d4
  000CC2  4285                 clr.l    d5
  000CC4  486effaa             pea.l    -$56(a6)
  000CC8  2c1f                 move.l   (a7)+, d6
  000CCA  4ead0342             jsr      $342(a5)                        ; -> CODE 9 SFGetFile (JT100)
  000CCE  1e2effaa             move.b   -$56(a6), d7
  000CD2  67000014             beq.w    loc_0CE8
  000CD6  486effaa             pea.l    -$56(a6)
  000CDA  201f                 move.l   (a7)+, d0
  000CDC  222efff4             move.l   -$c(a6), d1
  000CE0  4ebaf7a2             jsr      JT325(pc)
  000CE4  2d40ffa2             move.l   d0, -$5e(a6)

loc_0CE8:
  000CE8  3b6eff9cf12e         move.w   -$64(a6), -$ed2(a5)
  000CEE  2e2effa2             move.l   -$5e(a6), d7
  000CF2  67000008             beq.w    loc_0CFC
  000CF6  202effa2             move.l   -$5e(a6), d0
  000CFA  608e                 bra.b    loc_0C8A

loc_0CFC:
  000CFC  486eff96             pea.l    -$6a(a6)
  000D00  201f                 move.l   (a7)+, d0
  000D02  4281                 clr.l    d1
  000D04  7402                 moveq    #$2, d2
  000D06  4283                 clr.l    d3
  000D08  7801                 moveq    #$1, d4
  000D0A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000D0E  2d40ffa2             move.l   d0, -$5e(a6)
  000D12  2e2effa2             move.l   -$5e(a6), d7
  000D16  6700000a             beq.w    loc_0D22
  000D1A  202effa2             move.l   -$5e(a6), d0
  000D1E  6000ff6a             bra.w    loc_0C8A

loc_0D22:
  000D22  1e2effaa             move.b   -$56(a6), d7
  000D26  6700000e             beq.w    loc_0D36
  000D2A  2d7c00000001ffa2     move.l   #$1, -$5e(a6)
  000D32  4efa0006             jmp      loc_0D3A(pc)

loc_0D36:
  000D36  42aeffa2             clr.l    -$5e(a6)

loc_0D3A:
  000D3A  206eff96             movea.l  -$6a(a6), a0
  000D3E  2050                 movea.l  (a0), a0
  000D40  216effa20010         move.l   -$5e(a6), $10(a0)
  000D46  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000D4A  202eff96             move.l   -$6a(a6), d0
  000D4E  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000D52  4280                 clr.l    d0
  000D54  6000ff34             bra.w    loc_0C8A

loc_0D58:
  000D58  206eff92             movea.l  -$6e(a6), a0
  000D5C  2050                 movea.l  (a0), a0
  000D5E  0c280001000c         cmpi.b   #$1, $c(a0)
  000D64  67000008             beq.w    loc_0D6E
  000D68  700c                 moveq    #$c, d0
  000D6A  6000ff1e             bra.w    loc_0C8A

loc_0D6E:
  000D6E  206eff92             movea.l  -$6e(a6), a0
  000D72  2050                 movea.l  (a0), a0
  000D74  0c280001000d         cmpi.b   #$1, $d(a0)
  000D7A  67000008             beq.w    loc_0D84
  000D7E  7008                 moveq    #$8, d0
  000D80  6000ff08             bra.w    loc_0C8A

loc_0D84:
  000D84  206eff92             movea.l  -$6e(a6), a0
  000D88  2050                 movea.l  (a0), a0
  000D8A  703f                 moveq    #$3f, d0
  000D8C  b0a80010             cmp.l    $10(a0), d0
  000D90  64000008             bcc.w    loc_0D9A
  000D94  7009                 moveq    #$9, d0
  000D96  6000fef2             bra.w    loc_0C8A

loc_0D9A:
  000D9A  486eff96             pea.l    -$6a(a6)
  000D9E  201f                 move.l   (a7)+, d0
  000DA0  4281                 clr.l    d1
  000DA2  7402                 moveq    #$2, d2
  000DA4  4283                 clr.l    d3
  000DA6  7801                 moveq    #$1, d4
  000DA8  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000DAC  2d40ffa2             move.l   d0, -$5e(a6)
  000DB0  2e2effa2             move.l   -$5e(a6), d7
  000DB4  6700000a             beq.w    loc_0DC0
  000DB8  202effa2             move.l   -$5e(a6), d0
  000DBC  6000fecc             bra.w    loc_0C8A

loc_0DC0:
  000DC0  426effb0             clr.w    -$50(a6)
  000DC4  206eff92             movea.l  -$6e(a6), a0
  000DC8  2050                 movea.l  (a0), a0
  000DCA  1d680013ffb4         move.b   $13(a0), -$4c(a6)
  000DD0  206eff92             movea.l  -$6e(a6), a0
  000DD4  2050                 movea.l  (a0), a0
  000DD6  226eff92             movea.l  -$6e(a6), a1
  000DDA  2251                 movea.l  (a1), a1
  000DDC  1029000d             move.b   $d(a1), d0
  000DE0  e508                 lsl.b    #$2, d0
  000DE2  024000ff             andi.w   #$ff, d0
  000DE6  02800000ffff         andi.l   #$ffff, d0
  000DEC  d1c0                 adda.l   d0, a0
  000DEE  d1fc00000010         adda.l   #$10, a0
  000DF4  43eeffb5             lea.l    -$4b(a6), a1
  000DF8  102effb4             move.b   -$4c(a6), d0
  000DFC  4880                 ext.w    d0
  000DFE  48c0                 ext.l    d0
  000E00  a02e                 _BlockMove                               ; trap $A02E
  000E02  486effaa             pea.l    -$56(a6)
  000E06  201f                 move.l   (a7)+, d0
  000E08  222efff4             move.l   -$c(a6), d1
  000E0C  4ebaf676             jsr      JT325(pc)
  000E10  2d40ffa2             move.l   d0, -$5e(a6)
  000E14  3b6eff9cf12e         move.w   -$64(a6), -$ed2(a5)
  000E1A  2e2effa2             move.l   -$5e(a6), d7
  000E1E  67000012             beq.w    loc_0E32
  000E22  202eff96             move.l   -$6a(a6), d0
  000E26  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000E2A  202effa2             move.l   -$5e(a6), d0
  000E2E  6000fe5a             bra.w    loc_0C8A

loc_0E32:
  000E32  206eff96             movea.l  -$6a(a6), a0
  000E36  2050                 movea.l  (a0), a0
  000E38  217c000000010010     move.l   #$1, $10(a0)
  000E40  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000E44  202eff96             move.l   -$6a(a6), d0
  000E48  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000E4C  4280                 clr.l    d0
  000E4E  6000fe3a             bra.w    loc_0C8A
  000E52  c250                 and.w    (a0), d1
  000E54  5700                 subq.b   #$3, d0
  000E56  c252                 and.w    (a2), d1
  000E58  4c00                 dc.w $4C00
  000E5A  c249                 dc.w $C249
  000E5C  4f00                 dc.w     $4f00
  000E5E  c243                 and.w    d3, d1
  000E60  5400                 addq.b   #$2, d0
  000E62  c250                 and.w    (a0), d1
  000E64  5000                 addq.b   #$8, d0
  000E66  c253                 and.w    (a3), d1
  000E68  4600                 not.b    d0
  000E6A  c250                 and.w    (a0), d1
  000E6C  4943                 dc.w $4943
  000E6E  5400                 addq.b   #$2, d0
  000E70  c24c                 dc.w $C24C
  000E72  5800                 addq.b   #$4, d0
