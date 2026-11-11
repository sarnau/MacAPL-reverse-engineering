; CODE 38  (2096 bytes; first jump-table entry at A5+$09F0, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT314:
  000000  4e56ffa8             link.w   a6, #$ffa8
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffdc             move.l   d0, -$24(a6)
  000018  2e2effdc             move.l   -$24(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effdc             move.l   -$24(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  486efff0             pea.l    -$10(a6)
  00002C  201f                 move.l   (a7)+, d0
  00002E  7201                 moveq    #$1, d1
  000030  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000034  2d40ffdc             move.l   d0, -$24(a6)
  000038  2e2effdc             move.l   -$24(a6), d7
  00003C  67000008             beq.w    loc_0046
  000040  202effdc             move.l   -$24(a6), d0
  000044  60de                 bra.b    loc_0024

loc_0046:
  000046  202efff4             move.l   -$c(a6), d0
  00004A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00004E  2800                 move.l   d0, d4
  000050  206efff4             movea.l  -$c(a6), a0
  000054  2050                 movea.l  (a0), a0
  000056  1628000d             move.b   $d(a0), d3
  00005A  0283000000ff         andi.l   #$ff, d3
  000060  486effec             pea.l    -$14(a6)
  000064  201f                 move.l   (a7)+, d0
  000066  4281                 clr.l    d1
  000068  7404                 moveq    #$4, d2
  00006A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00006E  2d40ffdc             move.l   d0, -$24(a6)
  000072  2e2effdc             move.l   -$24(a6), d7
  000076  67000008             beq.w    loc_0080
  00007A  202effdc             move.l   -$24(a6), d0
  00007E  60a4                 bra.b    loc_0024

loc_0080:
  000080  42aeffd8             clr.l    -$28(a6)

loc_0084:
  000084  206efff4             movea.l  -$c(a6), a0
  000088  2050                 movea.l  (a0), a0
  00008A  1028000d             move.b   $d(a0), d0
  00008E  0280000000ff         andi.l   #$ff, d0
  000094  b0aeffd8             cmp.l    -$28(a6), d0
  000098  6300002a             bls.w    loc_00C4
  00009C  206efff4             movea.l  -$c(a6), a0
  0000A0  2050                 movea.l  (a0), a0
  0000A2  202effd8             move.l   -$28(a6), d0
  0000A6  e588                 lsl.l    #$2, d0
  0000A8  d1c0                 adda.l   d0, a0
  0000AA  226effec             movea.l  -$14(a6), a1
  0000AE  2251                 movea.l  (a1), a1
  0000B0  202effd8             move.l   -$28(a6), d0
  0000B4  e588                 lsl.l    #$2, d0
  0000B6  d3c0                 adda.l   d0, a1
  0000B8  236800100010         move.l   $10(a0), $10(a1)
  0000BE  52aeffd8             addq.l   #$1, -$28(a6)
  0000C2  60c0                 bra.b    loc_0084

loc_00C4:
  0000C4  206efff4             movea.l  -$c(a6), a0
  0000C8  a029                 _HLock                                   ; trap $A029
  0000CA  206efff0             movea.l  -$10(a6), a0
  0000CE  a029                 _HLock                                   ; trap $A029
  0000D0  206effec             movea.l  -$14(a6), a0
  0000D4  a029                 _HLock                                   ; trap $A029
  0000D6  206efff4             movea.l  -$c(a6), a0
  0000DA  2050                 movea.l  (a0), a0
  0000DC  226efff4             movea.l  -$c(a6), a1
  0000E0  2251                 movea.l  (a1), a1
  0000E2  1029000d             move.b   $d(a1), d0
  0000E6  e508                 lsl.b    #$2, d0
  0000E8  024000ff             andi.w   #$ff, d0
  0000EC  02800000ffff         andi.l   #$ffff, d0
  0000F2  d1c0                 adda.l   d0, a0
  0000F4  d1fc00000010         adda.l   #$10, a0
  0000FA  2d48ffe8             move.l   a0, -$18(a6)
  0000FE  206effec             movea.l  -$14(a6), a0
  000102  2050                 movea.l  (a0), a0
  000104  226effec             movea.l  -$14(a6), a1
  000108  2251                 movea.l  (a1), a1
  00010A  1029000d             move.b   $d(a1), d0
  00010E  e508                 lsl.b    #$2, d0
  000110  024000ff             andi.w   #$ff, d0
  000114  02800000ffff         andi.l   #$ffff, d0
  00011A  d1c0                 adda.l   d0, a0
  00011C  d1fc00000010         adda.l   #$10, a0
  000122  2d48ffe0             move.l   a0, -$20(a6)
  000126  202effec             move.l   -$14(a6), d0
  00012A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00012E  2d40ffd8             move.l   d0, -$28(a6)
  000132  202efff0             move.l   -$10(a6), d0
  000136  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00013A  2d40ffd0             move.l   d0, -$30(a6)
  00013E  206efff4             movea.l  -$c(a6), a0
  000142  2050                 movea.l  (a0), a0
  000144  1028000c             move.b   $c(a0), d0
  000148  4efa067e             jmp      loc_07C8(pc)
  00014C  206efff0             movea.l  -$10(a6), a0
  000150  2050                 movea.l  (a0), a0
  000152  0c280001000c         cmpi.b   #$1, $c(a0)
  000158  6700000e             beq.w    loc_0168
  00015C  2d7c0000000cffdc     move.l   #$c, -$24(a6)
  000164  4efa0688             jmp      loc_07EE(pc)

loc_0168:
  000168  53aeffd8             subq.l   #$1, -$28(a6)
  00016C  202effd8             move.l   -$28(a6), d0
  000170  5280                 addq.l   #$1, d0
  000172  4a80                 tst.l    d0
  000174  67000072             beq.w    loc_01E8
  000178  206efff0             movea.l  -$10(a6), a0
  00017C  2050                 movea.l  (a0), a0
  00017E  226efff0             movea.l  -$10(a6), a1
  000182  2251                 movea.l  (a1), a1
  000184  1029000d             move.b   $d(a1), d0
  000188  e508                 lsl.b    #$2, d0
  00018A  024000ff             andi.w   #$ff, d0
  00018E  02800000ffff         andi.l   #$ffff, d0
  000194  d1c0                 adda.l   d0, a0
  000196  d1fc00000010         adda.l   #$10, a0
  00019C  2d48ffe4             move.l   a0, -$1c(a6)
  0001A0  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  0001A6  206effe0             movea.l  -$20(a6), a0
  0001AA  4210                 clr.b    (a0)

loc_01AC:
  0001AC  53aeffd4             subq.l   #$1, -$2c(a6)
  0001B0  202effd4             move.l   -$2c(a6), d0
  0001B4  5280                 addq.l   #$1, d0
  0001B6  4a80                 tst.l    d0
  0001B8  67000024             beq.w    loc_01DE
  0001BC  206effe8             movea.l  -$18(a6), a0
  0001C0  226effe4             movea.l  -$1c(a6), a1
  0001C4  1010                 move.b   (a0), d0
  0001C6  b011                 cmp.b    (a1), d0
  0001C8  6600000e             bne.w    loc_01D8
  0001CC  206effe0             movea.l  -$20(a6), a0
  0001D0  10bc0001             move.b   #$1, (a0)
  0001D4  4efa0008             jmp      loc_01DE(pc)

loc_01D8:
  0001D8  52aeffe4             addq.l   #$1, -$1c(a6)
  0001DC  60ce                 bra.b    loc_01AC

loc_01DE:
  0001DE  52aeffe0             addq.l   #$1, -$20(a6)
  0001E2  52aeffe8             addq.l   #$1, -$18(a6)
  0001E6  6080                 bra.b    loc_0168

loc_01E8:
  0001E8  4efa0604             jmp      loc_07EE(pc)
  0001EC  206efff0             movea.l  -$10(a6), a0
  0001F0  2050                 movea.l  (a0), a0
  0001F2  1028000c             move.b   $c(a0), d0
  0001F6  4efa01b6             jmp      loc_03AE(pc)

loc_01FA:
  0001FA  53aeffd8             subq.l   #$1, -$28(a6)
  0001FE  202effd8             move.l   -$28(a6), d0
  000202  5280                 addq.l   #$1, d0
  000204  4a80                 tst.l    d0
  000206  67000072             beq.w    loc_027A
  00020A  206efff0             movea.l  -$10(a6), a0
  00020E  2050                 movea.l  (a0), a0
  000210  226efff0             movea.l  -$10(a6), a1
  000214  2251                 movea.l  (a1), a1
  000216  1029000d             move.b   $d(a1), d0
  00021A  e508                 lsl.b    #$2, d0
  00021C  024000ff             andi.w   #$ff, d0
  000220  02800000ffff         andi.l   #$ffff, d0
  000226  d1c0                 adda.l   d0, a0
  000228  d1fc00000010         adda.l   #$10, a0
  00022E  2d48ffe4             move.l   a0, -$1c(a6)
  000232  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  000238  206effe0             movea.l  -$20(a6), a0
  00023C  4210                 clr.b    (a0)

loc_023E:
  00023E  53aeffd4             subq.l   #$1, -$2c(a6)
  000242  202effd4             move.l   -$2c(a6), d0
  000246  5280                 addq.l   #$1, d0
  000248  4a80                 tst.l    d0
  00024A  67000024             beq.w    loc_0270
  00024E  206effe8             movea.l  -$18(a6), a0
  000252  226effe4             movea.l  -$1c(a6), a1
  000256  2010                 move.l   (a0), d0
  000258  b091                 cmp.l    (a1), d0
  00025A  6600000e             bne.w    loc_026A
  00025E  206effe0             movea.l  -$20(a6), a0
  000262  10bc0001             move.b   #$1, (a0)
  000266  4efa0008             jmp      loc_0270(pc)

loc_026A:
  00026A  58aeffe4             addq.l   #$4, -$1c(a6)
  00026E  60ce                 bra.b    loc_023E

loc_0270:
  000270  52aeffe0             addq.l   #$1, -$20(a6)
  000274  58aeffe8             addq.l   #$4, -$18(a6)
  000278  6080                 bra.b    loc_01FA

loc_027A:
  00027A  4efa014c             jmp      loc_03C8(pc)

loc_027E:
  00027E  53aeffd8             subq.l   #$1, -$28(a6)
  000282  202effd8             move.l   -$28(a6), d0
  000286  5280                 addq.l   #$1, d0
  000288  4a80                 tst.l    d0
  00028A  67000078             beq.w    loc_0304
  00028E  206efff0             movea.l  -$10(a6), a0
  000292  2050                 movea.l  (a0), a0
  000294  226efff0             movea.l  -$10(a6), a1
  000298  2251                 movea.l  (a1), a1
  00029A  1029000d             move.b   $d(a1), d0
  00029E  e508                 lsl.b    #$2, d0
  0002A0  024000ff             andi.w   #$ff, d0
  0002A4  02800000ffff         andi.l   #$ffff, d0
  0002AA  d1c0                 adda.l   d0, a0
  0002AC  d1fc00000010         adda.l   #$10, a0
  0002B2  2d48ffe4             move.l   a0, -$1c(a6)
  0002B6  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  0002BC  206effe0             movea.l  -$20(a6), a0
  0002C0  4210                 clr.b    (a0)

loc_02C2:
  0002C2  53aeffd4             subq.l   #$1, -$2c(a6)
  0002C6  202effd4             move.l   -$2c(a6), d0
  0002CA  5280                 addq.l   #$1, d0
  0002CC  4a80                 tst.l    d0
  0002CE  67000028             beq.w    loc_02F8
  0002D2  206effe8             movea.l  -$18(a6), a0
  0002D6  226effe4             movea.l  -$1c(a6), a1
  0002DA  1011                 move.b   (a1), d0
  0002DC  4880                 ext.w    d0
  0002DE  48c0                 ext.l    d0
  0002E0  b090                 cmp.l    (a0), d0
  0002E2  6600000e             bne.w    loc_02F2
  0002E6  206effe0             movea.l  -$20(a6), a0
  0002EA  10bc0001             move.b   #$1, (a0)
  0002EE  4efa0008             jmp      loc_02F8(pc)

loc_02F2:
  0002F2  52aeffe4             addq.l   #$1, -$1c(a6)
  0002F6  60ca                 bra.b    loc_02C2

loc_02F8:
  0002F8  52aeffe0             addq.l   #$1, -$20(a6)
  0002FC  58aeffe8             addq.l   #$4, -$18(a6)
  000300  6000ff7c             bra.w    loc_027E

loc_0304:
  000304  4efa00c2             jmp      loc_03C8(pc)

loc_0308:
  000308  53aeffd8             subq.l   #$1, -$28(a6)
  00030C  202effd8             move.l   -$28(a6), d0
  000310  5280                 addq.l   #$1, d0
  000312  4a80                 tst.l    d0
  000314  67000088             beq.w    loc_039E
  000318  206efff0             movea.l  -$10(a6), a0
  00031C  2050                 movea.l  (a0), a0
  00031E  226efff0             movea.l  -$10(a6), a1
  000322  2251                 movea.l  (a1), a1
  000324  1029000d             move.b   $d(a1), d0
  000328  e508                 lsl.b    #$2, d0
  00032A  024000ff             andi.w   #$ff, d0
  00032E  02800000ffff         andi.l   #$ffff, d0
  000334  d1c0                 adda.l   d0, a0
  000336  d1fc00000010         adda.l   #$10, a0
  00033C  2d48ffe4             move.l   a0, -$1c(a6)
  000340  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  000346  206effe0             movea.l  -$20(a6), a0
  00034A  4210                 clr.b    (a0)

loc_034C:
  00034C  53aeffd4             subq.l   #$1, -$2c(a6)
  000350  202effd4             move.l   -$2c(a6), d0
  000354  5280                 addq.l   #$1, d0
  000356  4a80                 tst.l    d0
  000358  67000038             beq.w    loc_0392
  00035C  206effe8             movea.l  -$18(a6), a0
  000360  226effe4             movea.l  -$1c(a6), a1
  000364  2010                 move.l   (a0), d0
  000366  41eeffa8             lea.l    -$58(a6), a0
  00036A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00036E  2f08                 move.l   a0, -(a7)
  000370  4851                 pea.l    (a1)
  000372  3f3c0008             move.w   #$8, -(a7)
  000376  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000378  6600000e             bne.w    loc_0388
  00037C  206effe0             movea.l  -$20(a6), a0
  000380  10bc0001             move.b   #$1, (a0)
  000384  4efa000c             jmp      loc_0392(pc)

loc_0388:
  000388  06ae0000000affe4     addi.l   #$a, -$1c(a6)
  000390  60ba                 bra.b    loc_034C

loc_0392:
  000392  52aeffe0             addq.l   #$1, -$20(a6)
  000396  58aeffe8             addq.l   #$4, -$18(a6)
  00039A  6000ff6c             bra.w    loc_0308

loc_039E:
  00039E  4efa0028             jmp      loc_03C8(pc)

loc_03A2:
  0003A2  2d7c0000000cffdc     move.l   #$c, -$24(a6)
  0003AA  4efa001c             jmp      loc_03C8(pc)

loc_03AE:
  0003AE  0c000002             cmpi.b   #$2, d0
  0003B2  6700fe46             beq.w    loc_01FA
  0003B6  0c000003             cmpi.b   #$3, d0
  0003BA  6700ff4c             beq.w    loc_0308
  0003BE  0c000004             cmpi.b   #$4, d0
  0003C2  6700feba             beq.w    loc_027E
  0003C6  60da                 bra.b    loc_03A2

loc_03C8:
  0003C8  4efa0424             jmp      loc_07EE(pc)
  0003CC  206efff0             movea.l  -$10(a6), a0
  0003D0  2050                 movea.l  (a0), a0
  0003D2  1028000c             move.b   $c(a0), d0
  0003D6  4efa01b6             jmp      loc_058E(pc)

loc_03DA:
  0003DA  53aeffd8             subq.l   #$1, -$28(a6)
  0003DE  202effd8             move.l   -$28(a6), d0
  0003E2  5280                 addq.l   #$1, d0
  0003E4  4a80                 tst.l    d0
  0003E6  67000078             beq.w    loc_0460
  0003EA  206efff0             movea.l  -$10(a6), a0
  0003EE  2050                 movea.l  (a0), a0
  0003F0  226efff0             movea.l  -$10(a6), a1
  0003F4  2251                 movea.l  (a1), a1
  0003F6  1029000d             move.b   $d(a1), d0
  0003FA  e508                 lsl.b    #$2, d0
  0003FC  024000ff             andi.w   #$ff, d0
  000400  02800000ffff         andi.l   #$ffff, d0
  000406  d1c0                 adda.l   d0, a0
  000408  d1fc00000010         adda.l   #$10, a0
  00040E  2d48ffe4             move.l   a0, -$1c(a6)
  000412  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  000418  206effe0             movea.l  -$20(a6), a0
  00041C  4210                 clr.b    (a0)

loc_041E:
  00041E  53aeffd4             subq.l   #$1, -$2c(a6)
  000422  202effd4             move.l   -$2c(a6), d0
  000426  5280                 addq.l   #$1, d0
  000428  4a80                 tst.l    d0
  00042A  67000028             beq.w    loc_0454
  00042E  206effe8             movea.l  -$18(a6), a0
  000432  226effe4             movea.l  -$1c(a6), a1
  000436  1010                 move.b   (a0), d0
  000438  4880                 ext.w    d0
  00043A  48c0                 ext.l    d0
  00043C  b091                 cmp.l    (a1), d0
  00043E  6600000e             bne.w    loc_044E
  000442  206effe0             movea.l  -$20(a6), a0
  000446  10bc0001             move.b   #$1, (a0)
  00044A  4efa0008             jmp      loc_0454(pc)

loc_044E:
  00044E  58aeffe4             addq.l   #$4, -$1c(a6)
  000452  60ca                 bra.b    loc_041E

loc_0454:
  000454  52aeffe0             addq.l   #$1, -$20(a6)
  000458  52aeffe8             addq.l   #$1, -$18(a6)
  00045C  6000ff7c             bra.w    loc_03DA

loc_0460:
  000460  4efa0146             jmp      loc_05A8(pc)

loc_0464:
  000464  53aeffd8             subq.l   #$1, -$28(a6)
  000468  202effd8             move.l   -$28(a6), d0
  00046C  5280                 addq.l   #$1, d0
  00046E  4a80                 tst.l    d0
  000470  67000072             beq.w    loc_04E4
  000474  206efff0             movea.l  -$10(a6), a0
  000478  2050                 movea.l  (a0), a0
  00047A  226efff0             movea.l  -$10(a6), a1
  00047E  2251                 movea.l  (a1), a1
  000480  1029000d             move.b   $d(a1), d0
  000484  e508                 lsl.b    #$2, d0
  000486  024000ff             andi.w   #$ff, d0
  00048A  02800000ffff         andi.l   #$ffff, d0
  000490  d1c0                 adda.l   d0, a0
  000492  d1fc00000010         adda.l   #$10, a0
  000498  2d48ffe4             move.l   a0, -$1c(a6)
  00049C  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  0004A2  206effe0             movea.l  -$20(a6), a0
  0004A6  4210                 clr.b    (a0)

loc_04A8:
  0004A8  53aeffd4             subq.l   #$1, -$2c(a6)
  0004AC  202effd4             move.l   -$2c(a6), d0
  0004B0  5280                 addq.l   #$1, d0
  0004B2  4a80                 tst.l    d0
  0004B4  67000024             beq.w    loc_04DA
  0004B8  206effe8             movea.l  -$18(a6), a0
  0004BC  226effe4             movea.l  -$1c(a6), a1
  0004C0  1010                 move.b   (a0), d0
  0004C2  b011                 cmp.b    (a1), d0
  0004C4  6600000e             bne.w    loc_04D4
  0004C8  206effe0             movea.l  -$20(a6), a0
  0004CC  10bc0001             move.b   #$1, (a0)
  0004D0  4efa0008             jmp      loc_04DA(pc)

loc_04D4:
  0004D4  52aeffe4             addq.l   #$1, -$1c(a6)
  0004D8  60ce                 bra.b    loc_04A8

loc_04DA:
  0004DA  52aeffe0             addq.l   #$1, -$20(a6)
  0004DE  52aeffe8             addq.l   #$1, -$18(a6)
  0004E2  6080                 bra.b    loc_0464

loc_04E4:
  0004E4  4efa00c2             jmp      loc_05A8(pc)

loc_04E8:
  0004E8  53aeffd8             subq.l   #$1, -$28(a6)
  0004EC  202effd8             move.l   -$28(a6), d0
  0004F0  5280                 addq.l   #$1, d0
  0004F2  4a80                 tst.l    d0
  0004F4  67000088             beq.w    loc_057E
  0004F8  206efff0             movea.l  -$10(a6), a0
  0004FC  2050                 movea.l  (a0), a0
  0004FE  226efff0             movea.l  -$10(a6), a1
  000502  2251                 movea.l  (a1), a1
  000504  1029000d             move.b   $d(a1), d0
  000508  e508                 lsl.b    #$2, d0
  00050A  024000ff             andi.w   #$ff, d0
  00050E  02800000ffff         andi.l   #$ffff, d0
  000514  d1c0                 adda.l   d0, a0
  000516  d1fc00000010         adda.l   #$10, a0
  00051C  2d48ffe4             move.l   a0, -$1c(a6)
  000520  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  000526  206effe0             movea.l  -$20(a6), a0
  00052A  4210                 clr.b    (a0)

loc_052C:
  00052C  53aeffd4             subq.l   #$1, -$2c(a6)
  000530  202effd4             move.l   -$2c(a6), d0
  000534  5280                 addq.l   #$1, d0
  000536  4a80                 tst.l    d0
  000538  67000038             beq.w    loc_0572
  00053C  206effe8             movea.l  -$18(a6), a0
  000540  226effe4             movea.l  -$1c(a6), a1
  000544  1010                 move.b   (a0), d0
  000546  41eeffa8             lea.l    -$58(a6), a0
  00054A  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  00054E  2f08                 move.l   a0, -(a7)
  000550  4851                 pea.l    (a1)
  000552  3f3c0008             move.w   #$8, -(a7)
  000556  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000558  6600000e             bne.w    loc_0568
  00055C  206effe0             movea.l  -$20(a6), a0
  000560  10bc0001             move.b   #$1, (a0)
  000564  4efa000c             jmp      loc_0572(pc)

loc_0568:
  000568  06ae0000000affe4     addi.l   #$a, -$1c(a6)
  000570  60ba                 bra.b    loc_052C

loc_0572:
  000572  52aeffe0             addq.l   #$1, -$20(a6)
  000576  52aeffe8             addq.l   #$1, -$18(a6)
  00057A  6000ff6c             bra.w    loc_04E8

loc_057E:
  00057E  4efa0028             jmp      loc_05A8(pc)

loc_0582:
  000582  2d7c0000000cffdc     move.l   #$c, -$24(a6)
  00058A  4efa001c             jmp      loc_05A8(pc)

loc_058E:
  00058E  0c000002             cmpi.b   #$2, d0
  000592  6700fe46             beq.w    loc_03DA
  000596  0c000003             cmpi.b   #$3, d0
  00059A  6700ff4c             beq.w    loc_04E8
  00059E  0c000004             cmpi.b   #$4, d0
  0005A2  6700fec0             beq.w    loc_0464
  0005A6  60da                 bra.b    loc_0582

loc_05A8:
  0005A8  4efa0244             jmp      loc_07EE(pc)
  0005AC  206efff0             movea.l  -$10(a6), a0
  0005B0  2050                 movea.l  (a0), a0
  0005B2  1028000c             move.b   $c(a0), d0
  0005B6  4efa01da             jmp      loc_0792(pc)

loc_05BA:
  0005BA  53aeffd8             subq.l   #$1, -$28(a6)
  0005BE  202effd8             move.l   -$28(a6), d0
  0005C2  5280                 addq.l   #$1, d0
  0005C4  4a80                 tst.l    d0
  0005C6  6700008a             beq.w    loc_0652
  0005CA  206efff0             movea.l  -$10(a6), a0
  0005CE  2050                 movea.l  (a0), a0
  0005D0  226efff0             movea.l  -$10(a6), a1
  0005D4  2251                 movea.l  (a1), a1
  0005D6  1029000d             move.b   $d(a1), d0
  0005DA  e508                 lsl.b    #$2, d0
  0005DC  024000ff             andi.w   #$ff, d0
  0005E0  02800000ffff         andi.l   #$ffff, d0
  0005E6  d1c0                 adda.l   d0, a0
  0005E8  d1fc00000010         adda.l   #$10, a0
  0005EE  2d48ffe4             move.l   a0, -$1c(a6)
  0005F2  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  0005F8  206effe0             movea.l  -$20(a6), a0
  0005FC  4210                 clr.b    (a0)

loc_05FE:
  0005FE  53aeffd4             subq.l   #$1, -$2c(a6)
  000602  202effd4             move.l   -$2c(a6), d0
  000606  5280                 addq.l   #$1, d0
  000608  4a80                 tst.l    d0
  00060A  67000036             beq.w    loc_0642
  00060E  206effe8             movea.l  -$18(a6), a0
  000612  226effe4             movea.l  -$1c(a6), a1
  000616  2011                 move.l   (a1), d0
  000618  2248                 movea.l  a0, a1
  00061A  41eeffa8             lea.l    -$58(a6), a0
  00061E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000622  2f08                 move.l   a0, -(a7)
  000624  4851                 pea.l    (a1)
  000626  3f3c0008             move.w   #$8, -(a7)
  00062A  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  00062C  6600000e             bne.w    loc_063C
  000630  206effe0             movea.l  -$20(a6), a0
  000634  10bc0001             move.b   #$1, (a0)
  000638  4efa0008             jmp      loc_0642(pc)

loc_063C:
  00063C  58aeffe4             addq.l   #$4, -$1c(a6)
  000640  60bc                 bra.b    loc_05FE

loc_0642:
  000642  52aeffe0             addq.l   #$1, -$20(a6)
  000646  06ae0000000affe8     addi.l   #$a, -$18(a6)
  00064E  6000ff6a             bra.w    loc_05BA

loc_0652:
  000652  4efa0158             jmp      loc_07AC(pc)

loc_0656:
  000656  53aeffd8             subq.l   #$1, -$28(a6)
  00065A  202effd8             move.l   -$28(a6), d0
  00065E  5280                 addq.l   #$1, d0
  000660  4a80                 tst.l    d0
  000662  6700008a             beq.w    loc_06EE
  000666  206efff0             movea.l  -$10(a6), a0
  00066A  2050                 movea.l  (a0), a0
  00066C  226efff0             movea.l  -$10(a6), a1
  000670  2251                 movea.l  (a1), a1
  000672  1029000d             move.b   $d(a1), d0
  000676  e508                 lsl.b    #$2, d0
  000678  024000ff             andi.w   #$ff, d0
  00067C  02800000ffff         andi.l   #$ffff, d0
  000682  d1c0                 adda.l   d0, a0
  000684  d1fc00000010         adda.l   #$10, a0
  00068A  2d48ffe4             move.l   a0, -$1c(a6)
  00068E  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  000694  206effe0             movea.l  -$20(a6), a0
  000698  4210                 clr.b    (a0)

loc_069A:
  00069A  53aeffd4             subq.l   #$1, -$2c(a6)
  00069E  202effd4             move.l   -$2c(a6), d0
  0006A2  5280                 addq.l   #$1, d0
  0006A4  4a80                 tst.l    d0
  0006A6  67000036             beq.w    loc_06DE
  0006AA  206effe8             movea.l  -$18(a6), a0
  0006AE  226effe4             movea.l  -$1c(a6), a1
  0006B2  1011                 move.b   (a1), d0
  0006B4  2248                 movea.l  a0, a1
  0006B6  41eeffa8             lea.l    -$58(a6), a0
  0006BA  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  0006BE  2f08                 move.l   a0, -(a7)
  0006C0  4851                 pea.l    (a1)
  0006C2  3f3c0008             move.w   #$8, -(a7)
  0006C6  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  0006C8  6600000e             bne.w    loc_06D8
  0006CC  206effe0             movea.l  -$20(a6), a0
  0006D0  10bc0001             move.b   #$1, (a0)
  0006D4  4efa0008             jmp      loc_06DE(pc)

loc_06D8:
  0006D8  52aeffe4             addq.l   #$1, -$1c(a6)
  0006DC  60bc                 bra.b    loc_069A

loc_06DE:
  0006DE  52aeffe0             addq.l   #$1, -$20(a6)
  0006E2  06ae0000000affe8     addi.l   #$a, -$18(a6)
  0006EA  6000ff6a             bra.w    loc_0656

loc_06EE:
  0006EE  4efa00bc             jmp      loc_07AC(pc)

loc_06F2:
  0006F2  53aeffd8             subq.l   #$1, -$28(a6)
  0006F6  202effd8             move.l   -$28(a6), d0
  0006FA  5280                 addq.l   #$1, d0
  0006FC  4a80                 tst.l    d0
  0006FE  67000082             beq.w    loc_0782
  000702  206efff0             movea.l  -$10(a6), a0
  000706  2050                 movea.l  (a0), a0
  000708  226efff0             movea.l  -$10(a6), a1
  00070C  2251                 movea.l  (a1), a1
  00070E  1029000d             move.b   $d(a1), d0
  000712  e508                 lsl.b    #$2, d0
  000714  024000ff             andi.w   #$ff, d0
  000718  02800000ffff         andi.l   #$ffff, d0
  00071E  d1c0                 adda.l   d0, a0
  000720  d1fc00000010         adda.l   #$10, a0
  000726  2d48ffe4             move.l   a0, -$1c(a6)
  00072A  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  000730  206effe0             movea.l  -$20(a6), a0
  000734  4210                 clr.b    (a0)

loc_0736:
  000736  53aeffd4             subq.l   #$1, -$2c(a6)
  00073A  202effd4             move.l   -$2c(a6), d0
  00073E  5280                 addq.l   #$1, d0
  000740  4a80                 tst.l    d0
  000742  6700002e             beq.w    loc_0772
  000746  206effe8             movea.l  -$18(a6), a0
  00074A  226effe4             movea.l  -$1c(a6), a1
  00074E  4851                 pea.l    (a1)
  000750  4850                 pea.l    (a0)
  000752  3f3c0008             move.w   #$8, -(a7)
  000756  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000758  6600000e             bne.w    loc_0768
  00075C  206effe0             movea.l  -$20(a6), a0
  000760  10bc0001             move.b   #$1, (a0)
  000764  4efa000c             jmp      loc_0772(pc)

loc_0768:
  000768  06ae0000000affe4     addi.l   #$a, -$1c(a6)
  000770  60c4                 bra.b    loc_0736

loc_0772:
  000772  52aeffe0             addq.l   #$1, -$20(a6)
  000776  06ae0000000affe8     addi.l   #$a, -$18(a6)
  00077E  6000ff72             bra.w    loc_06F2

loc_0782:
  000782  4efa0028             jmp      loc_07AC(pc)

loc_0786:
  000786  2d7c0000000cffdc     move.l   #$c, -$24(a6)
  00078E  4efa001c             jmp      loc_07AC(pc)

loc_0792:
  000792  0c000002             cmpi.b   #$2, d0
  000796  6700fe22             beq.w    loc_05BA
  00079A  0c000003             cmpi.b   #$3, d0
  00079E  6700ff52             beq.w    loc_06F2
  0007A2  0c000004             cmpi.b   #$4, d0
  0007A6  6700feae             beq.w    loc_0656
  0007AA  60da                 bra.b    loc_0786

loc_07AC:
  0007AC  4efa0040             jmp      loc_07EE(pc)
  0007B0  2d7c00000011ffdc     move.l   #$11, -$24(a6)
  0007B8  4efa0034             jmp      loc_07EE(pc)

loc_07BC:
  0007BC  2d7c0000000cffdc     move.l   #$c, -$24(a6)
  0007C4  4efa0028             jmp      loc_07EE(pc)

loc_07C8:
  0007C8  024000ff             andi.w   #$ff, d0
  0007CC  0640ffff             addi.w   #$ffff, d0
  0007D0  0c400005             cmpi.w   #$5, d0
  0007D4  62e6                 bhi.b    loc_07BC
  0007D6  e348                 lsl.w    #$1, d0
  0007D8  303b0006             move.w   $7e0(pc, d0.w), d0
  0007DC  4efb0002             jmp      $7e0(pc, d0.w)
  0007E0  f96c                 dc.w     $f96c
  0007E2  fa0c                 dc.w     $fa0c
  0007E4  fdcc                 dc.w     $fdcc
  0007E6  fbec                 dc.w     $fbec
  0007E8  ffdc                 dc.w     $ffdc
  0007EA  ffd0                 dc.w     $ffd0
  0007EC  60ce                 bra.b    loc_07BC

loc_07EE:
  0007EE  206efff4             movea.l  -$c(a6), a0
  0007F2  a02a                 _HUnlock                                 ; trap $A02A
  0007F4  206efff0             movea.l  -$10(a6), a0
  0007F8  a02a                 _HUnlock                                 ; trap $A02A
  0007FA  206effec             movea.l  -$14(a6), a0
  0007FE  a02a                 _HUnlock                                 ; trap $A02A
  000800  2e2effdc             move.l   -$24(a6), d7
  000804  6600001a             bne.w    loc_0820
  000808  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00080C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000810  202effec             move.l   -$14(a6), d0
  000814  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000818  2d40ffdc             move.l   d0, -$24(a6)
  00081C  4efa000a             jmp      loc_0828(pc)

loc_0820:
  000820  202effec             move.l   -$14(a6), d0
  000824  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0828:
  000828  202effdc             move.l   -$24(a6), d0
  00082C  6000f7f6             bra.w    loc_0024
