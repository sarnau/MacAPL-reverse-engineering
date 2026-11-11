; CODE 41  (2108 bytes; first jump-table entry at A5+$0A18, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT319:
  000000  4e56ffa4             link.w   a6, #$ffa4
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffe8             move.l   d0, -$18(a6)
  000018  2e2effe8             move.l   -$18(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effe8             move.l   -$18(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  486efff0             pea.l    -$10(a6)
  00002C  201f                 move.l   (a7)+, d0
  00002E  7201                 moveq    #$1, d1
  000030  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000034  2d40ffe8             move.l   d0, -$18(a6)
  000038  2e2effe8             move.l   -$18(a6), d7
  00003C  67000008             beq.w    loc_0046
  000040  202effe8             move.l   -$18(a6), d0
  000044  60de                 bra.b    loc_0024

loc_0046:
  000046  206efff4             movea.l  -$c(a6), a0
  00004A  2050                 movea.l  (a0), a0
  00004C  0c280001000d         cmpi.b   #$1, $d(a0)
  000052  63000006             bls.w    loc_005A
  000056  7008                 moveq    #$8, d0
  000058  60ca                 bra.b    loc_0024

loc_005A:
  00005A  42aeffec             clr.l    -$14(a6)
  00005E  202efff0             move.l   -$10(a6), d0
  000062  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000066  2d40ffdc             move.l   d0, -$24(a6)
  00006A  206efff0             movea.l  -$10(a6), a0
  00006E  2050                 movea.l  (a0), a0
  000070  1028000d             move.b   $d(a0), d0
  000074  0280000000ff         andi.l   #$ff, d0
  00007A  2d40ffd8             move.l   d0, -$28(a6)
  00007E  486effec             pea.l    -$14(a6)
  000082  201f                 move.l   (a7)+, d0
  000084  4281                 clr.l    d1
  000086  7402                 moveq    #$2, d2
  000088  262effd8             move.l   -$28(a6), d3
  00008C  282effdc             move.l   -$24(a6), d4
  000090  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000094  2d40ffe8             move.l   d0, -$18(a6)
  000098  2e2effe8             move.l   -$18(a6), d7
  00009C  67000006             beq.w    loc_00A4
  0000A0  4efa075c             jmp      loc_07FE(pc)

loc_00A4:
  0000A4  42aeffe4             clr.l    -$1c(a6)

loc_00A8:
  0000A8  202effe4             move.l   -$1c(a6), d0
  0000AC  b0aeffd8             cmp.l    -$28(a6), d0
  0000B0  6c00002a             bge.w    loc_00DC
  0000B4  206efff0             movea.l  -$10(a6), a0
  0000B8  2050                 movea.l  (a0), a0
  0000BA  202effe4             move.l   -$1c(a6), d0
  0000BE  e588                 lsl.l    #$2, d0
  0000C0  d1c0                 adda.l   d0, a0
  0000C2  226effec             movea.l  -$14(a6), a1
  0000C6  2251                 movea.l  (a1), a1
  0000C8  202effe4             move.l   -$1c(a6), d0
  0000CC  e588                 lsl.l    #$2, d0
  0000CE  d3c0                 adda.l   d0, a1
  0000D0  236800100010         move.l   $10(a0), $10(a1)
  0000D6  52aeffe4             addq.l   #$1, -$1c(a6)
  0000DA  60cc                 bra.b    loc_00A8

loc_00DC:
  0000DC  206efff4             movea.l  -$c(a6), a0
  0000E0  a029                 _HLock                                   ; trap $A029
  0000E2  206efff0             movea.l  -$10(a6), a0
  0000E6  a029                 _HLock                                   ; trap $A029
  0000E8  206effec             movea.l  -$14(a6), a0
  0000EC  a029                 _HLock                                   ; trap $A029
  0000EE  206effec             movea.l  -$14(a6), a0
  0000F2  2050                 movea.l  (a0), a0
  0000F4  226effec             movea.l  -$14(a6), a1
  0000F8  2251                 movea.l  (a1), a1
  0000FA  1029000d             move.b   $d(a1), d0
  0000FE  e508                 lsl.b    #$2, d0
  000100  024000ff             andi.w   #$ff, d0
  000104  02800000ffff         andi.l   #$ffff, d0
  00010A  d1c0                 adda.l   d0, a0
  00010C  d1fc00000010         adda.l   #$10, a0
  000112  2d48ffd4             move.l   a0, -$2c(a6)
  000116  206efff0             movea.l  -$10(a6), a0
  00011A  2050                 movea.l  (a0), a0
  00011C  226efff0             movea.l  -$10(a6), a1
  000120  2251                 movea.l  (a1), a1
  000122  1029000d             move.b   $d(a1), d0
  000126  e508                 lsl.b    #$2, d0
  000128  024000ff             andi.w   #$ff, d0
  00012C  02800000ffff         andi.l   #$ffff, d0
  000132  d1c0                 adda.l   d0, a0
  000134  d1fc00000010         adda.l   #$10, a0
  00013A  2d48ffd0             move.l   a0, -$30(a6)
  00013E  202efff4             move.l   -$c(a6), d0
  000142  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000146  2d40ffe0             move.l   d0, -$20(a6)
  00014A  41edf130             lea.l    -$ed0(a5), a0
  00014E  302df12e             move.w   -$ed2(a5), d0
  000152  c1fc019a             muls.w   #$19a, d0
  000156  d1c0                 adda.l   d0, a0
  000158  2d68013effd8         move.l   $13e(a0), -$28(a6)
  00015E  206efff0             movea.l  -$10(a6), a0
  000162  2050                 movea.l  (a0), a0
  000164  1028000c             move.b   $c(a0), d0
  000168  4efa0672             jmp      loc_07DC(pc)

loc_016C:
  00016C  206efff4             movea.l  -$c(a6), a0
  000170  2050                 movea.l  (a0), a0
  000172  0c280001000c         cmpi.b   #$1, $c(a0)
  000178  6700000e             beq.w    loc_0188
  00017C  2d7c0000000cffe8     move.l   #$c, -$18(a6)
  000184  4efa0678             jmp      loc_07FE(pc)

loc_0188:
  000188  53aeffdc             subq.l   #$1, -$24(a6)
  00018C  202effdc             move.l   -$24(a6), d0
  000190  5280                 addq.l   #$1, d0
  000192  4a80                 tst.l    d0
  000194  67000072             beq.w    loc_0208
  000198  206efff4             movea.l  -$c(a6), a0
  00019C  2050                 movea.l  (a0), a0
  00019E  226efff4             movea.l  -$c(a6), a1
  0001A2  2251                 movea.l  (a1), a1
  0001A4  1029000d             move.b   $d(a1), d0
  0001A8  e508                 lsl.b    #$2, d0
  0001AA  024000ff             andi.w   #$ff, d0
  0001AE  02800000ffff         andi.l   #$ffff, d0
  0001B4  d1c0                 adda.l   d0, a0
  0001B6  d1fc00000010         adda.l   #$10, a0
  0001BC  2d48ffcc             move.l   a0, -$34(a6)
  0001C0  42aeffe4             clr.l    -$1c(a6)

loc_01C4:
  0001C4  202effe4             move.l   -$1c(a6), d0
  0001C8  b0aeffe0             cmp.l    -$20(a6), d0
  0001CC  6c000020             bge.w    loc_01EE
  0001D0  206effcc             movea.l  -$34(a6), a0
  0001D4  226effd0             movea.l  -$30(a6), a1
  0001D8  1010                 move.b   (a0), d0
  0001DA  b011                 cmp.b    (a1), d0
  0001DC  66000006             bne.w    loc_01E4
  0001E0  4efa000c             jmp      loc_01EE(pc)

loc_01E4:
  0001E4  52aeffcc             addq.l   #$1, -$34(a6)
  0001E8  52aeffe4             addq.l   #$1, -$1c(a6)
  0001EC  60d6                 bra.b    loc_01C4

loc_01EE:
  0001EE  202effe4             move.l   -$1c(a6), d0
  0001F2  d0aeffd8             add.l    -$28(a6), d0
  0001F6  58aeffd4             addq.l   #$4, -$2c(a6)
  0001FA  206effd4             movea.l  -$2c(a6), a0
  0001FE  2140fffc             move.l   d0, -$4(a0)
  000202  52aeffd0             addq.l   #$1, -$30(a6)
  000206  6080                 bra.b    loc_0188

loc_0208:
  000208  4efa05f4             jmp      loc_07FE(pc)

loc_020C:
  00020C  206efff4             movea.l  -$c(a6), a0
  000210  2050                 movea.l  (a0), a0
  000212  1028000c             move.b   $c(a0), d0
  000216  4efa01b8             jmp      loc_03D0(pc)

loc_021A:
  00021A  53aeffdc             subq.l   #$1, -$24(a6)
  00021E  202effdc             move.l   -$24(a6), d0
  000222  5280                 addq.l   #$1, d0
  000224  4a80                 tst.l    d0
  000226  67000072             beq.w    loc_029A
  00022A  206efff4             movea.l  -$c(a6), a0
  00022E  2050                 movea.l  (a0), a0
  000230  226efff4             movea.l  -$c(a6), a1
  000234  2251                 movea.l  (a1), a1
  000236  1029000d             move.b   $d(a1), d0
  00023A  e508                 lsl.b    #$2, d0
  00023C  024000ff             andi.w   #$ff, d0
  000240  02800000ffff         andi.l   #$ffff, d0
  000246  d1c0                 adda.l   d0, a0
  000248  d1fc00000010         adda.l   #$10, a0
  00024E  2d48ffcc             move.l   a0, -$34(a6)
  000252  42aeffe4             clr.l    -$1c(a6)

loc_0256:
  000256  202effe4             move.l   -$1c(a6), d0
  00025A  b0aeffe0             cmp.l    -$20(a6), d0
  00025E  6c000020             bge.w    loc_0280
  000262  206effcc             movea.l  -$34(a6), a0
  000266  226effd0             movea.l  -$30(a6), a1
  00026A  2010                 move.l   (a0), d0
  00026C  b091                 cmp.l    (a1), d0
  00026E  66000006             bne.w    loc_0276
  000272  4efa000c             jmp      loc_0280(pc)

loc_0276:
  000276  58aeffcc             addq.l   #$4, -$34(a6)
  00027A  52aeffe4             addq.l   #$1, -$1c(a6)
  00027E  60d6                 bra.b    loc_0256

loc_0280:
  000280  202effe4             move.l   -$1c(a6), d0
  000284  d0aeffd8             add.l    -$28(a6), d0
  000288  58aeffd4             addq.l   #$4, -$2c(a6)
  00028C  206effd4             movea.l  -$2c(a6), a0
  000290  2140fffc             move.l   d0, -$4(a0)
  000294  58aeffd0             addq.l   #$4, -$30(a6)
  000298  6080                 bra.b    loc_021A

loc_029A:
  00029A  4efa014e             jmp      loc_03EA(pc)

loc_029E:
  00029E  53aeffdc             subq.l   #$1, -$24(a6)
  0002A2  202effdc             move.l   -$24(a6), d0
  0002A6  5280                 addq.l   #$1, d0
  0002A8  4a80                 tst.l    d0
  0002AA  67000078             beq.w    loc_0324
  0002AE  206efff4             movea.l  -$c(a6), a0
  0002B2  2050                 movea.l  (a0), a0
  0002B4  226efff4             movea.l  -$c(a6), a1
  0002B8  2251                 movea.l  (a1), a1
  0002BA  1029000d             move.b   $d(a1), d0
  0002BE  e508                 lsl.b    #$2, d0
  0002C0  024000ff             andi.w   #$ff, d0
  0002C4  02800000ffff         andi.l   #$ffff, d0
  0002CA  d1c0                 adda.l   d0, a0
  0002CC  d1fc00000010         adda.l   #$10, a0
  0002D2  2d48ffcc             move.l   a0, -$34(a6)
  0002D6  42aeffe4             clr.l    -$1c(a6)

loc_02DA:
  0002DA  202effe4             move.l   -$1c(a6), d0
  0002DE  b0aeffe0             cmp.l    -$20(a6), d0
  0002E2  6c000024             bge.w    loc_0308
  0002E6  206effcc             movea.l  -$34(a6), a0
  0002EA  226effd0             movea.l  -$30(a6), a1
  0002EE  1010                 move.b   (a0), d0
  0002F0  4880                 ext.w    d0
  0002F2  48c0                 ext.l    d0
  0002F4  b091                 cmp.l    (a1), d0
  0002F6  66000006             bne.w    loc_02FE
  0002FA  4efa000c             jmp      loc_0308(pc)

loc_02FE:
  0002FE  52aeffcc             addq.l   #$1, -$34(a6)
  000302  52aeffe4             addq.l   #$1, -$1c(a6)
  000306  60d2                 bra.b    loc_02DA

loc_0308:
  000308  202effe4             move.l   -$1c(a6), d0
  00030C  d0aeffd8             add.l    -$28(a6), d0
  000310  58aeffd4             addq.l   #$4, -$2c(a6)
  000314  206effd4             movea.l  -$2c(a6), a0
  000318  2140fffc             move.l   d0, -$4(a0)
  00031C  58aeffd0             addq.l   #$4, -$30(a6)
  000320  6000ff7c             bra.w    loc_029E

loc_0324:
  000324  4efa00c4             jmp      loc_03EA(pc)

loc_0328:
  000328  53aeffdc             subq.l   #$1, -$24(a6)
  00032C  202effdc             move.l   -$24(a6), d0
  000330  5280                 addq.l   #$1, d0
  000332  4a80                 tst.l    d0
  000334  6700008a             beq.w    loc_03C0
  000338  206efff4             movea.l  -$c(a6), a0
  00033C  2050                 movea.l  (a0), a0
  00033E  226efff4             movea.l  -$c(a6), a1
  000342  2251                 movea.l  (a1), a1
  000344  1029000d             move.b   $d(a1), d0
  000348  e508                 lsl.b    #$2, d0
  00034A  024000ff             andi.w   #$ff, d0
  00034E  02800000ffff         andi.l   #$ffff, d0
  000354  d1c0                 adda.l   d0, a0
  000356  d1fc00000010         adda.l   #$10, a0
  00035C  2d48ffcc             move.l   a0, -$34(a6)
  000360  42aeffe4             clr.l    -$1c(a6)

loc_0364:
  000364  202effe4             move.l   -$1c(a6), d0
  000368  b0aeffe0             cmp.l    -$20(a6), d0
  00036C  6c000036             bge.w    loc_03A4
  000370  206effcc             movea.l  -$34(a6), a0
  000374  226effd0             movea.l  -$30(a6), a1
  000378  2011                 move.l   (a1), d0
  00037A  2248                 movea.l  a0, a1
  00037C  41eeffa4             lea.l    -$5c(a6), a0
  000380  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000384  2f08                 move.l   a0, -(a7)
  000386  4851                 pea.l    (a1)
  000388  3f3c0008             move.w   #$8, -(a7)
  00038C  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  00038E  66000006             bne.w    loc_0396
  000392  4efa0010             jmp      loc_03A4(pc)

loc_0396:
  000396  06ae0000000affcc     addi.l   #$a, -$34(a6)
  00039E  52aeffe4             addq.l   #$1, -$1c(a6)
  0003A2  60c0                 bra.b    loc_0364

loc_03A4:
  0003A4  202effe4             move.l   -$1c(a6), d0
  0003A8  d0aeffd8             add.l    -$28(a6), d0
  0003AC  58aeffd4             addq.l   #$4, -$2c(a6)
  0003B0  206effd4             movea.l  -$2c(a6), a0
  0003B4  2140fffc             move.l   d0, -$4(a0)
  0003B8  58aeffd0             addq.l   #$4, -$30(a6)
  0003BC  6000ff6a             bra.w    loc_0328

loc_03C0:
  0003C0  4efa0028             jmp      loc_03EA(pc)

loc_03C4:
  0003C4  2d7c0000000cffe8     move.l   #$c, -$18(a6)
  0003CC  4efa001c             jmp      loc_03EA(pc)

loc_03D0:
  0003D0  0c000002             cmpi.b   #$2, d0
  0003D4  6700fe44             beq.w    loc_021A
  0003D8  0c000003             cmpi.b   #$3, d0
  0003DC  6700ff4a             beq.w    loc_0328
  0003E0  0c000004             cmpi.b   #$4, d0
  0003E4  6700feb8             beq.w    loc_029E
  0003E8  60da                 bra.b    loc_03C4

loc_03EA:
  0003EA  4efa0412             jmp      loc_07FE(pc)

loc_03EE:
  0003EE  206efff4             movea.l  -$c(a6), a0
  0003F2  2050                 movea.l  (a0), a0
  0003F4  1028000c             move.b   $c(a0), d0
  0003F8  4efa01b8             jmp      loc_05B2(pc)

loc_03FC:
  0003FC  53aeffdc             subq.l   #$1, -$24(a6)
  000400  202effdc             move.l   -$24(a6), d0
  000404  5280                 addq.l   #$1, d0
  000406  4a80                 tst.l    d0
  000408  67000078             beq.w    loc_0482
  00040C  206efff4             movea.l  -$c(a6), a0
  000410  2050                 movea.l  (a0), a0
  000412  226efff4             movea.l  -$c(a6), a1
  000416  2251                 movea.l  (a1), a1
  000418  1029000d             move.b   $d(a1), d0
  00041C  e508                 lsl.b    #$2, d0
  00041E  024000ff             andi.w   #$ff, d0
  000422  02800000ffff         andi.l   #$ffff, d0
  000428  d1c0                 adda.l   d0, a0
  00042A  d1fc00000010         adda.l   #$10, a0
  000430  2d48ffcc             move.l   a0, -$34(a6)
  000434  42aeffe4             clr.l    -$1c(a6)

loc_0438:
  000438  202effe4             move.l   -$1c(a6), d0
  00043C  b0aeffe0             cmp.l    -$20(a6), d0
  000440  6c000024             bge.w    loc_0466
  000444  206effcc             movea.l  -$34(a6), a0
  000448  226effd0             movea.l  -$30(a6), a1
  00044C  1011                 move.b   (a1), d0
  00044E  4880                 ext.w    d0
  000450  48c0                 ext.l    d0
  000452  b090                 cmp.l    (a0), d0
  000454  66000006             bne.w    loc_045C
  000458  4efa000c             jmp      loc_0466(pc)

loc_045C:
  00045C  58aeffcc             addq.l   #$4, -$34(a6)
  000460  52aeffe4             addq.l   #$1, -$1c(a6)
  000464  60d2                 bra.b    loc_0438

loc_0466:
  000466  202effe4             move.l   -$1c(a6), d0
  00046A  d0aeffd8             add.l    -$28(a6), d0
  00046E  58aeffd4             addq.l   #$4, -$2c(a6)
  000472  206effd4             movea.l  -$2c(a6), a0
  000476  2140fffc             move.l   d0, -$4(a0)
  00047A  52aeffd0             addq.l   #$1, -$30(a6)
  00047E  6000ff7c             bra.w    loc_03FC

loc_0482:
  000482  4efa0148             jmp      loc_05CC(pc)

loc_0486:
  000486  53aeffdc             subq.l   #$1, -$24(a6)
  00048A  202effdc             move.l   -$24(a6), d0
  00048E  5280                 addq.l   #$1, d0
  000490  4a80                 tst.l    d0
  000492  67000072             beq.w    loc_0506
  000496  206efff4             movea.l  -$c(a6), a0
  00049A  2050                 movea.l  (a0), a0
  00049C  226efff4             movea.l  -$c(a6), a1
  0004A0  2251                 movea.l  (a1), a1
  0004A2  1029000d             move.b   $d(a1), d0
  0004A6  e508                 lsl.b    #$2, d0
  0004A8  024000ff             andi.w   #$ff, d0
  0004AC  02800000ffff         andi.l   #$ffff, d0
  0004B2  d1c0                 adda.l   d0, a0
  0004B4  d1fc00000010         adda.l   #$10, a0
  0004BA  2d48ffcc             move.l   a0, -$34(a6)
  0004BE  42aeffe4             clr.l    -$1c(a6)

loc_04C2:
  0004C2  202effe4             move.l   -$1c(a6), d0
  0004C6  b0aeffe0             cmp.l    -$20(a6), d0
  0004CA  6c000020             bge.w    loc_04EC
  0004CE  206effcc             movea.l  -$34(a6), a0
  0004D2  226effd0             movea.l  -$30(a6), a1
  0004D6  1010                 move.b   (a0), d0
  0004D8  b011                 cmp.b    (a1), d0
  0004DA  66000006             bne.w    loc_04E2
  0004DE  4efa000c             jmp      loc_04EC(pc)

loc_04E2:
  0004E2  52aeffcc             addq.l   #$1, -$34(a6)
  0004E6  52aeffe4             addq.l   #$1, -$1c(a6)
  0004EA  60d6                 bra.b    loc_04C2

loc_04EC:
  0004EC  202effe4             move.l   -$1c(a6), d0
  0004F0  d0aeffd8             add.l    -$28(a6), d0
  0004F4  58aeffd4             addq.l   #$4, -$2c(a6)
  0004F8  206effd4             movea.l  -$2c(a6), a0
  0004FC  2140fffc             move.l   d0, -$4(a0)
  000500  52aeffd0             addq.l   #$1, -$30(a6)
  000504  6080                 bra.b    loc_0486

loc_0506:
  000506  4efa00c4             jmp      loc_05CC(pc)

loc_050A:
  00050A  53aeffdc             subq.l   #$1, -$24(a6)
  00050E  202effdc             move.l   -$24(a6), d0
  000512  5280                 addq.l   #$1, d0
  000514  4a80                 tst.l    d0
  000516  6700008a             beq.w    loc_05A2
  00051A  206efff4             movea.l  -$c(a6), a0
  00051E  2050                 movea.l  (a0), a0
  000520  226efff4             movea.l  -$c(a6), a1
  000524  2251                 movea.l  (a1), a1
  000526  1029000d             move.b   $d(a1), d0
  00052A  e508                 lsl.b    #$2, d0
  00052C  024000ff             andi.w   #$ff, d0
  000530  02800000ffff         andi.l   #$ffff, d0
  000536  d1c0                 adda.l   d0, a0
  000538  d1fc00000010         adda.l   #$10, a0
  00053E  2d48ffcc             move.l   a0, -$34(a6)
  000542  42aeffe4             clr.l    -$1c(a6)

loc_0546:
  000546  202effe4             move.l   -$1c(a6), d0
  00054A  b0aeffe0             cmp.l    -$20(a6), d0
  00054E  6c000036             bge.w    loc_0586
  000552  206effcc             movea.l  -$34(a6), a0
  000556  226effd0             movea.l  -$30(a6), a1
  00055A  1011                 move.b   (a1), d0
  00055C  2248                 movea.l  a0, a1
  00055E  41eeffa4             lea.l    -$5c(a6), a0
  000562  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  000566  2f08                 move.l   a0, -(a7)
  000568  4851                 pea.l    (a1)
  00056A  3f3c0008             move.w   #$8, -(a7)
  00056E  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000570  66000006             bne.w    loc_0578
  000574  4efa0010             jmp      loc_0586(pc)

loc_0578:
  000578  06ae0000000affcc     addi.l   #$a, -$34(a6)
  000580  52aeffe4             addq.l   #$1, -$1c(a6)
  000584  60c0                 bra.b    loc_0546

loc_0586:
  000586  202effe4             move.l   -$1c(a6), d0
  00058A  d0aeffd8             add.l    -$28(a6), d0
  00058E  58aeffd4             addq.l   #$4, -$2c(a6)
  000592  206effd4             movea.l  -$2c(a6), a0
  000596  2140fffc             move.l   d0, -$4(a0)
  00059A  52aeffd0             addq.l   #$1, -$30(a6)
  00059E  6000ff6a             bra.w    loc_050A

loc_05A2:
  0005A2  4efa0028             jmp      loc_05CC(pc)

loc_05A6:
  0005A6  2d7c0000000cffe8     move.l   #$c, -$18(a6)
  0005AE  4efa001c             jmp      loc_05CC(pc)

loc_05B2:
  0005B2  0c000002             cmpi.b   #$2, d0
  0005B6  6700fe44             beq.w    loc_03FC
  0005BA  0c000003             cmpi.b   #$3, d0
  0005BE  6700ff4a             beq.w    loc_050A
  0005C2  0c000004             cmpi.b   #$4, d0
  0005C6  6700febe             beq.w    loc_0486
  0005CA  60da                 bra.b    loc_05A6

loc_05CC:
  0005CC  4efa0230             jmp      loc_07FE(pc)

loc_05D0:
  0005D0  206efff4             movea.l  -$c(a6), a0
  0005D4  2050                 movea.l  (a0), a0
  0005D6  1028000c             move.b   $c(a0), d0
  0005DA  4efa01d6             jmp      loc_07B2(pc)

loc_05DE:
  0005DE  53aeffdc             subq.l   #$1, -$24(a6)
  0005E2  202effdc             move.l   -$24(a6), d0
  0005E6  5280                 addq.l   #$1, d0
  0005E8  4a80                 tst.l    d0
  0005EA  67000088             beq.w    loc_0674
  0005EE  206efff4             movea.l  -$c(a6), a0
  0005F2  2050                 movea.l  (a0), a0
  0005F4  226efff4             movea.l  -$c(a6), a1
  0005F8  2251                 movea.l  (a1), a1
  0005FA  1029000d             move.b   $d(a1), d0
  0005FE  e508                 lsl.b    #$2, d0
  000600  024000ff             andi.w   #$ff, d0
  000604  02800000ffff         andi.l   #$ffff, d0
  00060A  d1c0                 adda.l   d0, a0
  00060C  d1fc00000010         adda.l   #$10, a0
  000612  2d48ffcc             move.l   a0, -$34(a6)
  000616  42aeffe4             clr.l    -$1c(a6)

loc_061A:
  00061A  202effe4             move.l   -$1c(a6), d0
  00061E  b0aeffe0             cmp.l    -$20(a6), d0
  000622  6c000030             bge.w    loc_0654
  000626  206effcc             movea.l  -$34(a6), a0
  00062A  226effd0             movea.l  -$30(a6), a1
  00062E  2010                 move.l   (a0), d0
  000630  41eeffa4             lea.l    -$5c(a6), a0
  000634  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000638  2f08                 move.l   a0, -(a7)
  00063A  4851                 pea.l    (a1)
  00063C  3f3c0008             move.w   #$8, -(a7)
  000640  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000642  66000006             bne.w    loc_064A
  000646  4efa000c             jmp      loc_0654(pc)

loc_064A:
  00064A  58aeffcc             addq.l   #$4, -$34(a6)
  00064E  52aeffe4             addq.l   #$1, -$1c(a6)
  000652  60c6                 bra.b    loc_061A

loc_0654:
  000654  202effe4             move.l   -$1c(a6), d0
  000658  d0aeffd8             add.l    -$28(a6), d0
  00065C  58aeffd4             addq.l   #$4, -$2c(a6)
  000660  206effd4             movea.l  -$2c(a6), a0
  000664  2140fffc             move.l   d0, -$4(a0)
  000668  06ae0000000affd0     addi.l   #$a, -$30(a6)
  000670  6000ff6c             bra.w    loc_05DE

loc_0674:
  000674  4efa0156             jmp      loc_07CC(pc)

loc_0678:
  000678  53aeffdc             subq.l   #$1, -$24(a6)
  00067C  202effdc             move.l   -$24(a6), d0
  000680  5280                 addq.l   #$1, d0
  000682  4a80                 tst.l    d0
  000684  67000088             beq.w    loc_070E
  000688  206efff4             movea.l  -$c(a6), a0
  00068C  2050                 movea.l  (a0), a0
  00068E  226efff4             movea.l  -$c(a6), a1
  000692  2251                 movea.l  (a1), a1
  000694  1029000d             move.b   $d(a1), d0
  000698  e508                 lsl.b    #$2, d0
  00069A  024000ff             andi.w   #$ff, d0
  00069E  02800000ffff         andi.l   #$ffff, d0
  0006A4  d1c0                 adda.l   d0, a0
  0006A6  d1fc00000010         adda.l   #$10, a0
  0006AC  2d48ffcc             move.l   a0, -$34(a6)
  0006B0  42aeffe4             clr.l    -$1c(a6)

loc_06B4:
  0006B4  202effe4             move.l   -$1c(a6), d0
  0006B8  b0aeffe0             cmp.l    -$20(a6), d0
  0006BC  6c000030             bge.w    loc_06EE
  0006C0  206effcc             movea.l  -$34(a6), a0
  0006C4  226effd0             movea.l  -$30(a6), a1
  0006C8  1010                 move.b   (a0), d0
  0006CA  41eeffa4             lea.l    -$5c(a6), a0
  0006CE  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  0006D2  2f08                 move.l   a0, -(a7)
  0006D4  4851                 pea.l    (a1)
  0006D6  3f3c0008             move.w   #$8, -(a7)
  0006DA  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  0006DC  66000006             bne.w    loc_06E4
  0006E0  4efa000c             jmp      loc_06EE(pc)

loc_06E4:
  0006E4  52aeffcc             addq.l   #$1, -$34(a6)
  0006E8  52aeffe4             addq.l   #$1, -$1c(a6)
  0006EC  60c6                 bra.b    loc_06B4

loc_06EE:
  0006EE  202effe4             move.l   -$1c(a6), d0
  0006F2  d0aeffd8             add.l    -$28(a6), d0
  0006F6  58aeffd4             addq.l   #$4, -$2c(a6)
  0006FA  206effd4             movea.l  -$2c(a6), a0
  0006FE  2140fffc             move.l   d0, -$4(a0)
  000702  06ae0000000affd0     addi.l   #$a, -$30(a6)
  00070A  6000ff6c             bra.w    loc_0678

loc_070E:
  00070E  4efa00bc             jmp      loc_07CC(pc)

loc_0712:
  000712  53aeffdc             subq.l   #$1, -$24(a6)
  000716  202effdc             move.l   -$24(a6), d0
  00071A  5280                 addq.l   #$1, d0
  00071C  4a80                 tst.l    d0
  00071E  67000082             beq.w    loc_07A2
  000722  206efff4             movea.l  -$c(a6), a0
  000726  2050                 movea.l  (a0), a0
  000728  226efff4             movea.l  -$c(a6), a1
  00072C  2251                 movea.l  (a1), a1
  00072E  1029000d             move.b   $d(a1), d0
  000732  e508                 lsl.b    #$2, d0
  000734  024000ff             andi.w   #$ff, d0
  000738  02800000ffff         andi.l   #$ffff, d0
  00073E  d1c0                 adda.l   d0, a0
  000740  d1fc00000010         adda.l   #$10, a0
  000746  2d48ffcc             move.l   a0, -$34(a6)
  00074A  42aeffe4             clr.l    -$1c(a6)

loc_074E:
  00074E  202effe4             move.l   -$1c(a6), d0
  000752  b0aeffe0             cmp.l    -$20(a6), d0
  000756  6c00002a             bge.w    loc_0782
  00075A  206effcc             movea.l  -$34(a6), a0
  00075E  226effd0             movea.l  -$30(a6), a1
  000762  4851                 pea.l    (a1)
  000764  4850                 pea.l    (a0)
  000766  3f3c0008             move.w   #$8, -(a7)
  00076A  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  00076C  66000006             bne.w    loc_0774
  000770  4efa0010             jmp      loc_0782(pc)

loc_0774:
  000774  06ae0000000affcc     addi.l   #$a, -$34(a6)
  00077C  52aeffe4             addq.l   #$1, -$1c(a6)
  000780  60cc                 bra.b    loc_074E

loc_0782:
  000782  202effe4             move.l   -$1c(a6), d0
  000786  d0aeffd8             add.l    -$28(a6), d0
  00078A  58aeffd4             addq.l   #$4, -$2c(a6)
  00078E  206effd4             movea.l  -$2c(a6), a0
  000792  2140fffc             move.l   d0, -$4(a0)
  000796  06ae0000000affd0     addi.l   #$a, -$30(a6)
  00079E  6000ff72             bra.w    loc_0712

loc_07A2:
  0007A2  4efa0028             jmp      loc_07CC(pc)

loc_07A6:
  0007A6  2d7c0000000cffe8     move.l   #$c, -$18(a6)
  0007AE  4efa001c             jmp      loc_07CC(pc)

loc_07B2:
  0007B2  0c000002             cmpi.b   #$2, d0
  0007B6  6700fe26             beq.w    loc_05DE
  0007BA  0c000003             cmpi.b   #$3, d0
  0007BE  6700ff52             beq.w    loc_0712
  0007C2  0c000004             cmpi.b   #$4, d0
  0007C6  6700feb0             beq.w    loc_0678
  0007CA  60da                 bra.b    loc_07A6

loc_07CC:
  0007CC  4efa0030             jmp      loc_07FE(pc)

loc_07D0:
  0007D0  2d7c0000000cffe8     move.l   #$c, -$18(a6)
  0007D8  4efa0024             jmp      loc_07FE(pc)

loc_07DC:
  0007DC  0c000001             cmpi.b   #$1, d0
  0007E0  6700f98a             beq.w    loc_016C
  0007E4  0c000002             cmpi.b   #$2, d0
  0007E8  6700fa22             beq.w    loc_020C
  0007EC  0c000003             cmpi.b   #$3, d0
  0007F0  6700fdde             beq.w    loc_05D0
  0007F4  0c000004             cmpi.b   #$4, d0
  0007F8  6700fbf4             beq.w    loc_03EE
  0007FC  60d2                 bra.b    loc_07D0

loc_07FE:
  0007FE  206efff4             movea.l  -$c(a6), a0
  000802  a02a                 _HUnlock                                 ; trap $A02A
  000804  206efff0             movea.l  -$10(a6), a0
  000808  a02a                 _HUnlock                                 ; trap $A02A
  00080A  2e2effec             move.l   -$14(a6), d7
  00080E  67000024             beq.w    loc_0834
  000812  206effec             movea.l  -$14(a6), a0
  000816  a02a                 _HUnlock                                 ; trap $A02A
  000818  2e2effe8             move.l   -$18(a6), d7
  00081C  66000016             bne.w    loc_0834
  000820  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000824  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000828  202effec             move.l   -$14(a6), d0
  00082C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000830  2d40ffe8             move.l   d0, -$18(a6)

loc_0834:
  000834  202effe8             move.l   -$18(a6), d0
  000838  6000f7ea             bra.w    loc_0024
