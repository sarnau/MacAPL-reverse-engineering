; CODE 34  (2082 bytes; first jump-table entry at A5+$09C8, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT309:
  000000  4e56ffa2             link.w   a6, #$ffa2
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  41edf130             lea.l    -$ed0(a5), a0
  00000E  302df12e             move.w   -$ed2(a5), d0
  000012  c1fc019a             muls.w   #$19a, d0
  000016  d1c0                 adda.l   d0, a0
  000018  2d680142ffca         move.l   $142(a0), -$36(a6)
  00001E  2d680146ffce         move.l   $146(a0), -$32(a6)
  000024  3d68014affd2         move.w   $14a(a0), -$2e(a6)
  00002A  206efff4             movea.l  -$c(a6), a0
  00002E  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000034  206efff4             movea.l  -$c(a6), a0
  000038  2010                 move.l   (a0), d0
  00003A  4efa07ce             jmp      loc_080A(pc)

loc_003E:
  00003E  206efff4             movea.l  -$c(a6), a0
  000042  2d680004ffe8         move.l   $4(a0), -$18(a6)
  000048  206efff4             movea.l  -$c(a6), a0
  00004C  2d680008ffdc         move.l   $8(a0), -$24(a6)
  000052  206efff4             movea.l  -$c(a6), a0
  000056  20280010             move.l   $10(a0), d0
  00005A  4efa0778             jmp      loc_07D4(pc)

loc_005E:
  00005E  206efff4             movea.l  -$c(a6), a0
  000062  226efff4             movea.l  -$c(a6), a1
  000066  20680014             movea.l  $14(a0), a0
  00006A  d1e90018             adda.l   $18(a1), a0
  00006E  2d48fff0             move.l   a0, -$10(a6)
  000072  206efff4             movea.l  -$c(a6), a0
  000076  0ca8000000010020     cmpi.l   #$1, $20(a0)
  00007E  67000008             beq.w    loc_0088
  000082  700c                 moveq    #$c, d0

loc_0084:
  000084  4e5e                 unlk     a6
  000086  4e75                 rts

loc_0088:
  000088  206efff4             movea.l  -$c(a6), a0
  00008C  226efff4             movea.l  -$c(a6), a1
  000090  20680024             movea.l  $24(a0), a0
  000094  d1e90028             adda.l   $28(a1), a0
  000098  2d48ffec             move.l   a0, -$14(a6)
  00009C  206efff0             movea.l  -$10(a6), a0
  0000A0  226effec             movea.l  -$14(a6), a1
  0000A4  1410                 move.b   (a0), d2
  0000A6  b411                 cmp.b    (a1), d2
  0000A8  57c0                 seq.b    d0
  0000AA  4400                 neg.b    d0
  0000AC  4880                 ext.w    d0
  0000AE  48c0                 ext.l    d0
  0000B0  2200                 move.l   d0, d1
  0000B2  202effe8             move.l   -$18(a6), d0
  0000B6  2401                 move.l   d1, d2
  0000B8  222effdc             move.l   -$24(a6), d1
  0000BC  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0000C0  4efa073a             jmp      loc_07FC(pc)

loc_00C4:
  0000C4  206efff4             movea.l  -$c(a6), a0
  0000C8  226efff4             movea.l  -$c(a6), a1
  0000CC  20290018             move.l   $18(a1), d0
  0000D0  e588                 lsl.l    #$2, d0
  0000D2  20680014             movea.l  $14(a0), a0
  0000D6  d1c0                 adda.l   d0, a0
  0000D8  2d48fff0             move.l   a0, -$10(a6)
  0000DC  206efff4             movea.l  -$c(a6), a0
  0000E0  20280020             move.l   $20(a0), d0
  0000E4  4efa01b6             jmp      loc_029C(pc)

loc_00E8:
  0000E8  206efff4             movea.l  -$c(a6), a0
  0000EC  226efff4             movea.l  -$c(a6), a1
  0000F0  20290028             move.l   $28(a1), d0
  0000F4  e588                 lsl.l    #$2, d0
  0000F6  20680024             movea.l  $24(a0), a0
  0000FA  d1c0                 adda.l   d0, a0
  0000FC  2d48ffec             move.l   a0, -$14(a6)

loc_0100:
  000100  53aeffd8             subq.l   #$1, -$28(a6)
  000104  202effd8             move.l   -$28(a6), d0
  000108  5280                 addq.l   #$1, d0
  00010A  4a80                 tst.l    d0
  00010C  67000050             beq.w    loc_015E
  000110  206efff0             movea.l  -$10(a6), a0
  000114  226effec             movea.l  -$14(a6), a1
  000118  2410                 move.l   (a0), d2
  00011A  b491                 cmp.l    (a1), d2
  00011C  5cc0                 sge.b    d0
  00011E  4400                 neg.b    d0
  000120  4880                 ext.w    d0
  000122  48c0                 ext.l    d0
  000124  2200                 move.l   d0, d1
  000126  202effe8             move.l   -$18(a6), d0
  00012A  2401                 move.l   d1, d2
  00012C  222effdc             move.l   -$24(a6), d1
  000130  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000134  206efff4             movea.l  -$c(a6), a0
  000138  2028000c             move.l   $c(a0), d0
  00013C  d1aeffdc             add.l    d0, -$24(a6)
  000140  206efff4             movea.l  -$c(a6), a0
  000144  2028001c             move.l   $1c(a0), d0
  000148  e588                 lsl.l    #$2, d0
  00014A  d1aefff0             add.l    d0, -$10(a6)
  00014E  206efff4             movea.l  -$c(a6), a0
  000152  2028002c             move.l   $2c(a0), d0
  000156  e588                 lsl.l    #$2, d0
  000158  d1aeffec             add.l    d0, -$14(a6)
  00015C  60a2                 bra.b    loc_0100

loc_015E:
  00015E  4efa015e             jmp      loc_02BE(pc)

loc_0162:
  000162  206efff4             movea.l  -$c(a6), a0
  000166  226efff4             movea.l  -$c(a6), a1
  00016A  700a                 moveq    #$a, d0
  00016C  22290028             move.l   $28(a1), d1
  000170  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000174  20680024             movea.l  $24(a0), a0
  000178  d1c1                 adda.l   d1, a0
  00017A  2d48ffec             move.l   a0, -$14(a6)

loc_017E:
  00017E  53aeffd8             subq.l   #$1, -$28(a6)
  000182  202effd8             move.l   -$28(a6), d0
  000186  5280                 addq.l   #$1, d0
  000188  4a80                 tst.l    d0
  00018A  6700008a             beq.w    loc_0216
  00018E  206efff0             movea.l  -$10(a6), a0
  000192  226effec             movea.l  -$14(a6), a1
  000196  2d51ffa2             move.l   (a1), -$5e(a6)
  00019A  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  0001A0  3d690008ffaa         move.w   $8(a1), -$56(a6)
  0001A6  486effca             pea.l    -$36(a6)
  0001AA  486effa2             pea.l    -$5e(a6)
  0001AE  3f3c0002             move.w   #$2, -(a7)
  0001B2  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0001B4  2010                 move.l   (a0), d0
  0001B6  41eeffac             lea.l    -$54(a6), a0
  0001BA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0001BE  2f08                 move.l   a0, -(a7)
  0001C0  486effa2             pea.l    -$5e(a6)
  0001C4  3f3c000a             move.w   #$a, -(a7)
  0001C8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0001CA  53c0                 sls.b    d0
  0001CC  4400                 neg.b    d0
  0001CE  4880                 ext.w    d0
  0001D0  48c0                 ext.l    d0
  0001D2  2d40ffd4             move.l   d0, -$2c(a6)
  0001D6  202effe8             move.l   -$18(a6), d0
  0001DA  222effdc             move.l   -$24(a6), d1
  0001DE  242effd4             move.l   -$2c(a6), d2
  0001E2  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0001E6  206efff4             movea.l  -$c(a6), a0
  0001EA  2028000c             move.l   $c(a0), d0
  0001EE  d1aeffdc             add.l    d0, -$24(a6)
  0001F2  206efff4             movea.l  -$c(a6), a0
  0001F6  2028001c             move.l   $1c(a0), d0
  0001FA  e588                 lsl.l    #$2, d0
  0001FC  d1aefff0             add.l    d0, -$10(a6)
  000200  206efff4             movea.l  -$c(a6), a0
  000204  700a                 moveq    #$a, d0
  000206  2228002c             move.l   $2c(a0), d1
  00020A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00020E  d3aeffec             add.l    d1, -$14(a6)
  000212  6000ff6a             bra.w    loc_017E

loc_0216:
  000216  4efa00a6             jmp      loc_02BE(pc)

loc_021A:
  00021A  206efff4             movea.l  -$c(a6), a0
  00021E  2d680024ffec         move.l   $24(a0), -$14(a6)
  000224  206efff4             movea.l  -$c(a6), a0
  000228  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_022E:
  00022E  53aeffd8             subq.l   #$1, -$28(a6)
  000232  202effd8             move.l   -$28(a6), d0
  000236  5280                 addq.l   #$1, d0
  000238  4a80                 tst.l    d0
  00023A  67000052             beq.w    loc_028E
  00023E  202effec             move.l   -$14(a6), d0
  000242  222effe0             move.l   -$20(a6), d1
  000246  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00024A  206efff0             movea.l  -$10(a6), a0
  00024E  b090                 cmp.l    (a0), d0
  000250  5fc0                 sle.b    d0
  000252  4400                 neg.b    d0
  000254  4880                 ext.w    d0
  000256  48c0                 ext.l    d0
  000258  2400                 move.l   d0, d2
  00025A  202effe8             move.l   -$18(a6), d0
  00025E  222effdc             move.l   -$24(a6), d1
  000262  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000266  206efff4             movea.l  -$c(a6), a0
  00026A  2028000c             move.l   $c(a0), d0
  00026E  d1aeffdc             add.l    d0, -$24(a6)
  000272  206efff4             movea.l  -$c(a6), a0
  000276  2028001c             move.l   $1c(a0), d0
  00027A  e588                 lsl.l    #$2, d0
  00027C  d1aefff0             add.l    d0, -$10(a6)
  000280  206efff4             movea.l  -$c(a6), a0
  000284  2028002c             move.l   $2c(a0), d0
  000288  d1aeffe0             add.l    d0, -$20(a6)
  00028C  60a0                 bra.b    loc_022E

loc_028E:
  00028E  4efa002e             jmp      loc_02BE(pc)

loc_0292:
  000292  700c                 moveq    #$c, d0
  000294  6000fdee             bra.w    loc_0084
  000298  4efa0024             jmp      loc_02BE(pc)

loc_029C:
  00029C  0680fffffffe         addi.l   #$fffffffe, d0
  0002A2  6700fe44             beq.w    loc_00E8
  0002A6  5380                 subq.l   #$1, d0
  0002A8  6700feb8             beq.w    loc_0162
  0002AC  04800000000a         subi.l   #$a, d0
  0002B2  6700ff66             beq.w    loc_021A
  0002B6  5380                 subq.l   #$1, d0
  0002B8  6700ff60             beq.w    loc_021A
  0002BC  60d4                 bra.b    loc_0292

loc_02BE:
  0002BE  4efa053c             jmp      loc_07FC(pc)

loc_02C2:
  0002C2  206efff4             movea.l  -$c(a6), a0
  0002C6  226efff4             movea.l  -$c(a6), a1
  0002CA  700a                 moveq    #$a, d0
  0002CC  22290018             move.l   $18(a1), d1
  0002D0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002D4  20680014             movea.l  $14(a0), a0
  0002D8  d1c1                 adda.l   d1, a0
  0002DA  2d48fff0             move.l   a0, -$10(a6)
  0002DE  206efff4             movea.l  -$c(a6), a0
  0002E2  20280020             move.l   $20(a0), d0
  0002E6  4efa0200             jmp      loc_04E8(pc)

loc_02EA:
  0002EA  206efff4             movea.l  -$c(a6), a0
  0002EE  226efff4             movea.l  -$c(a6), a1
  0002F2  20290028             move.l   $28(a1), d0
  0002F6  e588                 lsl.l    #$2, d0
  0002F8  20680024             movea.l  $24(a0), a0
  0002FC  d1c0                 adda.l   d0, a0
  0002FE  2d48ffec             move.l   a0, -$14(a6)

loc_0302:
  000302  53aeffd8             subq.l   #$1, -$28(a6)
  000306  202effd8             move.l   -$28(a6), d0
  00030A  5280                 addq.l   #$1, d0
  00030C  4a80                 tst.l    d0
  00030E  6700008a             beq.w    loc_039A
  000312  206efff0             movea.l  -$10(a6), a0
  000316  2d50ffa2             move.l   (a0), -$5e(a6)
  00031A  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  000320  3d680008ffaa         move.w   $8(a0), -$56(a6)
  000326  486effca             pea.l    -$36(a6)
  00032A  486effa2             pea.l    -$5e(a6)
  00032E  3f3c0002             move.w   #$2, -(a7)
  000332  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000334  206effec             movea.l  -$14(a6), a0
  000338  2010                 move.l   (a0), d0
  00033A  41eeffac             lea.l    -$54(a6), a0
  00033E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000342  2f08                 move.l   a0, -(a7)
  000344  486effa2             pea.l    -$5e(a6)
  000348  3f3c000a             move.w   #$a, -(a7)
  00034C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00034E  5cc0                 sge.b    d0
  000350  4400                 neg.b    d0
  000352  4880                 ext.w    d0
  000354  48c0                 ext.l    d0
  000356  2d40ffd4             move.l   d0, -$2c(a6)
  00035A  202effe8             move.l   -$18(a6), d0
  00035E  222effdc             move.l   -$24(a6), d1
  000362  242effd4             move.l   -$2c(a6), d2
  000366  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00036A  206efff4             movea.l  -$c(a6), a0
  00036E  2028000c             move.l   $c(a0), d0
  000372  d1aeffdc             add.l    d0, -$24(a6)
  000376  206efff4             movea.l  -$c(a6), a0
  00037A  700a                 moveq    #$a, d0
  00037C  2228001c             move.l   $1c(a0), d1
  000380  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000384  d3aefff0             add.l    d1, -$10(a6)
  000388  206efff4             movea.l  -$c(a6), a0
  00038C  2028002c             move.l   $2c(a0), d0
  000390  e588                 lsl.l    #$2, d0
  000392  d1aeffec             add.l    d0, -$14(a6)
  000396  6000ff6a             bra.w    loc_0302

loc_039A:
  00039A  4efa016e             jmp      loc_050A(pc)

loc_039E:
  00039E  206efff4             movea.l  -$c(a6), a0
  0003A2  226efff4             movea.l  -$c(a6), a1
  0003A6  700a                 moveq    #$a, d0
  0003A8  22290028             move.l   $28(a1), d1
  0003AC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003B0  20680024             movea.l  $24(a0), a0
  0003B4  d1c1                 adda.l   d1, a0
  0003B6  2d48ffec             move.l   a0, -$14(a6)

loc_03BA:
  0003BA  53aeffd8             subq.l   #$1, -$28(a6)
  0003BE  202effd8             move.l   -$28(a6), d0
  0003C2  5280                 addq.l   #$1, d0
  0003C4  4a80                 tst.l    d0
  0003C6  67000084             beq.w    loc_044C
  0003CA  206efff0             movea.l  -$10(a6), a0
  0003CE  226effec             movea.l  -$14(a6), a1
  0003D2  2d51ffa2             move.l   (a1), -$5e(a6)
  0003D6  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  0003DC  3d690008ffaa         move.w   $8(a1), -$56(a6)
  0003E2  486effca             pea.l    -$36(a6)
  0003E6  486effa2             pea.l    -$5e(a6)
  0003EA  3f3c0002             move.w   #$2, -(a7)
  0003EE  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0003F0  486effa2             pea.l    -$5e(a6)
  0003F4  4850                 pea.l    (a0)
  0003F6  3f3c000a             move.w   #$a, -(a7)
  0003FA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003FC  5cc0                 sge.b    d0
  0003FE  4400                 neg.b    d0
  000400  4880                 ext.w    d0
  000402  48c0                 ext.l    d0
  000404  2d40ffd4             move.l   d0, -$2c(a6)
  000408  202effe8             move.l   -$18(a6), d0
  00040C  222effdc             move.l   -$24(a6), d1
  000410  242effd4             move.l   -$2c(a6), d2
  000414  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000418  206efff4             movea.l  -$c(a6), a0
  00041C  2028000c             move.l   $c(a0), d0
  000420  d1aeffdc             add.l    d0, -$24(a6)
  000424  206efff4             movea.l  -$c(a6), a0
  000428  700a                 moveq    #$a, d0
  00042A  2228001c             move.l   $1c(a0), d1
  00042E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000432  d3aefff0             add.l    d1, -$10(a6)
  000436  206efff4             movea.l  -$c(a6), a0
  00043A  700a                 moveq    #$a, d0
  00043C  2228002c             move.l   $2c(a0), d1
  000440  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000444  d3aeffec             add.l    d1, -$14(a6)
  000448  6000ff70             bra.w    loc_03BA

loc_044C:
  00044C  4efa00bc             jmp      loc_050A(pc)

loc_0450:
  000450  206efff4             movea.l  -$c(a6), a0
  000454  2d680024ffec         move.l   $24(a0), -$14(a6)
  00045A  206efff4             movea.l  -$c(a6), a0
  00045E  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0464:
  000464  53aeffd8             subq.l   #$1, -$28(a6)
  000468  202effd8             move.l   -$28(a6), d0
  00046C  5280                 addq.l   #$1, d0
  00046E  4a80                 tst.l    d0
  000470  67000068             beq.w    loc_04DA
  000474  202effec             move.l   -$14(a6), d0
  000478  222effe0             move.l   -$20(a6), d1
  00047C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000480  206efff0             movea.l  -$10(a6), a0
  000484  2248                 movea.l  a0, a1
  000486  41eeffa2             lea.l    -$5e(a6), a0
  00048A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00048E  2f08                 move.l   a0, -(a7)
  000490  4851                 pea.l    (a1)
  000492  3f3c000a             move.w   #$a, -(a7)
  000496  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000498  5cc0                 sge.b    d0
  00049A  4400                 neg.b    d0
  00049C  4880                 ext.w    d0
  00049E  48c0                 ext.l    d0
  0004A0  2400                 move.l   d0, d2
  0004A2  202effe8             move.l   -$18(a6), d0
  0004A6  222effdc             move.l   -$24(a6), d1
  0004AA  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0004AE  206efff4             movea.l  -$c(a6), a0
  0004B2  2028000c             move.l   $c(a0), d0
  0004B6  d1aeffdc             add.l    d0, -$24(a6)
  0004BA  206efff4             movea.l  -$c(a6), a0
  0004BE  700a                 moveq    #$a, d0
  0004C0  2228001c             move.l   $1c(a0), d1
  0004C4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004C8  d3aefff0             add.l    d1, -$10(a6)
  0004CC  206efff4             movea.l  -$c(a6), a0
  0004D0  2028002c             move.l   $2c(a0), d0
  0004D4  d1aeffe0             add.l    d0, -$20(a6)
  0004D8  608a                 bra.b    loc_0464

loc_04DA:
  0004DA  4efa002e             jmp      loc_050A(pc)

loc_04DE:
  0004DE  700c                 moveq    #$c, d0
  0004E0  6000fba2             bra.w    loc_0084
  0004E4  4efa0024             jmp      loc_050A(pc)

loc_04E8:
  0004E8  0680fffffffe         addi.l   #$fffffffe, d0
  0004EE  6700fdfa             beq.w    loc_02EA
  0004F2  5380                 subq.l   #$1, d0
  0004F4  6700fea8             beq.w    loc_039E
  0004F8  04800000000a         subi.l   #$a, d0
  0004FE  6700ff50             beq.w    loc_0450
  000502  5380                 subq.l   #$1, d0
  000504  6700ff4a             beq.w    loc_0450
  000508  60d4                 bra.b    loc_04DE

loc_050A:
  00050A  4efa02f0             jmp      loc_07FC(pc)

loc_050E:
  00050E  206efff4             movea.l  -$c(a6), a0
  000512  2d680014fff0         move.l   $14(a0), -$10(a6)
  000518  206efff4             movea.l  -$c(a6), a0
  00051C  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000522  206efff4             movea.l  -$c(a6), a0
  000526  20280020             move.l   $20(a0), d0
  00052A  4efa0278             jmp      loc_07A4(pc)

loc_052E:
  00052E  206efff4             movea.l  -$c(a6), a0
  000532  226efff4             movea.l  -$c(a6), a1
  000536  20290028             move.l   $28(a1), d0
  00053A  e588                 lsl.l    #$2, d0
  00053C  20680024             movea.l  $24(a0), a0
  000540  d1c0                 adda.l   d0, a0
  000542  2d48ffec             move.l   a0, -$14(a6)

loc_0546:
  000546  53aeffd8             subq.l   #$1, -$28(a6)
  00054A  202effd8             move.l   -$28(a6), d0
  00054E  5280                 addq.l   #$1, d0
  000550  4a80                 tst.l    d0
  000552  67000052             beq.w    loc_05A6
  000556  202efff0             move.l   -$10(a6), d0
  00055A  222effe4             move.l   -$1c(a6), d1
  00055E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000562  206effec             movea.l  -$14(a6), a0
  000566  b090                 cmp.l    (a0), d0
  000568  5cc0                 sge.b    d0
  00056A  4400                 neg.b    d0
  00056C  4880                 ext.w    d0
  00056E  48c0                 ext.l    d0
  000570  2400                 move.l   d0, d2
  000572  202effe8             move.l   -$18(a6), d0
  000576  222effdc             move.l   -$24(a6), d1
  00057A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00057E  206efff4             movea.l  -$c(a6), a0
  000582  2028000c             move.l   $c(a0), d0
  000586  d1aeffdc             add.l    d0, -$24(a6)
  00058A  206efff4             movea.l  -$c(a6), a0
  00058E  2028001c             move.l   $1c(a0), d0
  000592  d1aeffe4             add.l    d0, -$1c(a6)
  000596  206efff4             movea.l  -$c(a6), a0
  00059A  2028002c             move.l   $2c(a0), d0
  00059E  e588                 lsl.l    #$2, d0
  0005A0  d1aeffec             add.l    d0, -$14(a6)
  0005A4  60a0                 bra.b    loc_0546

loc_05A6:
  0005A6  4efa021e             jmp      loc_07C6(pc)

loc_05AA:
  0005AA  206efff4             movea.l  -$c(a6), a0
  0005AE  226efff4             movea.l  -$c(a6), a1
  0005B2  700a                 moveq    #$a, d0
  0005B4  22290028             move.l   $28(a1), d1
  0005B8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005BC  20680024             movea.l  $24(a0), a0
  0005C0  d1c1                 adda.l   d1, a0
  0005C2  2d48ffec             move.l   a0, -$14(a6)

loc_05C6:
  0005C6  53aeffd8             subq.l   #$1, -$28(a6)
  0005CA  202effd8             move.l   -$28(a6), d0
  0005CE  5280                 addq.l   #$1, d0
  0005D0  4a80                 tst.l    d0
  0005D2  67000068             beq.w    loc_063C
  0005D6  202efff0             move.l   -$10(a6), d0
  0005DA  222effe4             move.l   -$1c(a6), d1
  0005DE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0005E2  206effec             movea.l  -$14(a6), a0
  0005E6  2248                 movea.l  a0, a1
  0005E8  41eeffa2             lea.l    -$5e(a6), a0
  0005EC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0005F0  2f08                 move.l   a0, -(a7)
  0005F2  4851                 pea.l    (a1)
  0005F4  3f3c000a             move.w   #$a, -(a7)
  0005F8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0005FA  53c0                 sls.b    d0
  0005FC  4400                 neg.b    d0
  0005FE  4880                 ext.w    d0
  000600  48c0                 ext.l    d0
  000602  2400                 move.l   d0, d2
  000604  202effe8             move.l   -$18(a6), d0
  000608  222effdc             move.l   -$24(a6), d1
  00060C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000610  206efff4             movea.l  -$c(a6), a0
  000614  2028000c             move.l   $c(a0), d0
  000618  d1aeffdc             add.l    d0, -$24(a6)
  00061C  206efff4             movea.l  -$c(a6), a0
  000620  2028001c             move.l   $1c(a0), d0
  000624  d1aeffe4             add.l    d0, -$1c(a6)
  000628  206efff4             movea.l  -$c(a6), a0
  00062C  700a                 moveq    #$a, d0
  00062E  2228002c             move.l   $2c(a0), d1
  000632  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000636  d3aeffec             add.l    d1, -$14(a6)
  00063A  608a                 bra.b    loc_05C6

loc_063C:
  00063C  4efa0188             jmp      loc_07C6(pc)

loc_0640:
  000640  206efff4             movea.l  -$c(a6), a0
  000644  2d680024ffec         move.l   $24(a0), -$14(a6)
  00064A  206efff4             movea.l  -$c(a6), a0
  00064E  2d680028ffe0         move.l   $28(a0), -$20(a6)
  000654  206efff0             movea.l  -$10(a6), a0
  000658  226efff0             movea.l  -$10(a6), a1
  00065C  3028000a             move.w   $a(a0), d0
  000660  c1e9000c             muls.w   $c(a1), d0
  000664  b0aeffd8             cmp.l    -$28(a6), d0
  000668  660000be             bne.w    loc_0728
  00066C  2e2effe4             move.l   -$1c(a6), d7
  000670  6604                 bne.b    loc_0676
  000672  2e2effe0             move.l   -$20(a6), d7

loc_0676:
  000676  6604                 bne.b    loc_067C
  000678  2e2effdc             move.l   -$24(a6), d7

loc_067C:
  00067C  660c                 bne.b    loc_068A
  00067E  206efff4             movea.l  -$c(a6), a0
  000682  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_068A:
  00068A  660c                 bne.b    loc_0698
  00068C  206efff4             movea.l  -$c(a6), a0
  000690  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_0698:
  000698  660c                 bne.b    loc_06A6
  00069A  206efff4             movea.l  -$c(a6), a0
  00069E  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_06A6:
  0006A6  66000080             bne.w    loc_0728
  0006AA  206efff0             movea.l  -$10(a6), a0
  0006AE  30280004             move.w   $4(a0), d0
  0006B2  48c0                 ext.l    d0
  0006B4  2d40ffd4             move.l   d0, -$2c(a6)
  0006B8  202effd4             move.l   -$2c(a6), d0
  0006BC  e280                 asr.l    #$1, d0
  0006BE  2d40ffd4             move.l   d0, -$2c(a6)
  0006C2  206efff0             movea.l  -$10(a6), a0
  0006C6  3028000a             move.w   $a(a0), d0
  0006CA  48c0                 ext.l    d0
  0006CC  222effd4             move.l   -$2c(a6), d1
  0006D0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006D4  2d41ffd4             move.l   d1, -$2c(a6)
  0006D8  06ae0000000efff0     addi.l   #$e, -$10(a6)
  0006E0  06ae0000000effec     addi.l   #$e, -$14(a6)
  0006E8  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_06F0:
  0006F0  53aeffd4             subq.l   #$1, -$2c(a6)
  0006F4  202effd4             move.l   -$2c(a6), d0
  0006F8  5280                 addq.l   #$1, d0
  0006FA  4a80                 tst.l    d0
  0006FC  67000026             beq.w    loc_0724
  000700  206efff0             movea.l  -$10(a6), a0
  000704  3010                 move.w   (a0), d0
  000706  4640                 not.w    d0
  000708  206effec             movea.l  -$14(a6), a0
  00070C  c050                 and.w    (a0), d0
  00070E  4640                 not.w    d0
  000710  206effe8             movea.l  -$18(a6), a0
  000714  3080                 move.w   d0, (a0)
  000716  54aefff0             addq.l   #$2, -$10(a6)
  00071A  54aeffec             addq.l   #$2, -$14(a6)
  00071E  54aeffe8             addq.l   #$2, -$18(a6)
  000722  60cc                 bra.b    loc_06F0

loc_0724:
  000724  4efa00a0             jmp      loc_07C6(pc)

loc_0728:
  000728  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_072C:
  00072C  53aeffd8             subq.l   #$1, -$28(a6)
  000730  202effd8             move.l   -$28(a6), d0
  000734  5280                 addq.l   #$1, d0
  000736  4a80                 tst.l    d0
  000738  6700005c             beq.w    loc_0796
  00073C  202effec             move.l   -$14(a6), d0
  000740  222effe0             move.l   -$20(a6), d1
  000744  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000748  2f00                 move.l   d0, -(a7)
  00074A  202efff0             move.l   -$10(a6), d0
  00074E  222effe4             move.l   -$1c(a6), d1
  000752  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000756  221f                 move.l   (a7)+, d1
  000758  b280                 cmp.l    d0, d1
  00075A  5fc0                 sle.b    d0
  00075C  4400                 neg.b    d0
  00075E  4880                 ext.w    d0
  000760  48c0                 ext.l    d0
  000762  2400                 move.l   d0, d2
  000764  202effe8             move.l   -$18(a6), d0
  000768  222effdc             move.l   -$24(a6), d1
  00076C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000770  206efff4             movea.l  -$c(a6), a0
  000774  2028000c             move.l   $c(a0), d0
  000778  d1aeffdc             add.l    d0, -$24(a6)
  00077C  206efff4             movea.l  -$c(a6), a0
  000780  2028001c             move.l   $1c(a0), d0
  000784  d1aeffe4             add.l    d0, -$1c(a6)
  000788  206efff4             movea.l  -$c(a6), a0
  00078C  2028002c             move.l   $2c(a0), d0
  000790  d1aeffe0             add.l    d0, -$20(a6)
  000794  6096                 bra.b    loc_072C

loc_0796:
  000796  4efa002e             jmp      loc_07C6(pc)

loc_079A:
  00079A  700c                 moveq    #$c, d0
  00079C  6000f8e6             bra.w    loc_0084
  0007A0  4efa0024             jmp      loc_07C6(pc)

loc_07A4:
  0007A4  0680fffffffe         addi.l   #$fffffffe, d0
  0007AA  6700fd82             beq.w    loc_052E
  0007AE  5380                 subq.l   #$1, d0
  0007B0  6700fdf8             beq.w    loc_05AA
  0007B4  04800000000a         subi.l   #$a, d0
  0007BA  6700fe84             beq.w    loc_0640
  0007BE  5380                 subq.l   #$1, d0
  0007C0  6700fe7e             beq.w    loc_0640
  0007C4  60d4                 bra.b    loc_079A

loc_07C6:
  0007C6  4efa0034             jmp      loc_07FC(pc)

loc_07CA:
  0007CA  700c                 moveq    #$c, d0
  0007CC  6000f8b6             bra.w    loc_0084
  0007D0  4efa002a             jmp      loc_07FC(pc)

loc_07D4:
  0007D4  0680ffffffff         addi.l   #$ffffffff, d0
  0007DA  6700f882             beq.w    loc_005E
  0007DE  5380                 subq.l   #$1, d0
  0007E0  6700f8e2             beq.w    loc_00C4
  0007E4  5380                 subq.l   #$1, d0
  0007E6  6700fada             beq.w    loc_02C2
  0007EA  04800000000a         subi.l   #$a, d0
  0007F0  6700fd1c             beq.w    loc_050E
  0007F4  5380                 subq.l   #$1, d0
  0007F6  6700fd16             beq.w    loc_050E
  0007FA  60ce                 bra.b    loc_07CA

loc_07FC:
  0007FC  4efa001e             jmp      loc_081C(pc)

loc_0800:
  000800  700c                 moveq    #$c, d0
  000802  6000f880             bra.w    loc_0084
  000806  4efa0014             jmp      loc_081C(pc)

loc_080A:
  00080A  0680fffffff3         addi.l   #$fffffff3, d0
  000810  6700f82c             beq.w    loc_003E
  000814  5380                 subq.l   #$1, d0
  000816  6700f826             beq.w    loc_003E
  00081A  60e4                 bra.b    loc_0800

loc_081C:
  00081C  4280                 clr.l    d0
  00081E  6000f864             bra.w    loc_0084
