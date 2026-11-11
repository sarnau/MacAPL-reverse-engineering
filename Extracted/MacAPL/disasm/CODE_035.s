; CODE 35  (2080 bytes; first jump-table entry at A5+$09D0, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT310:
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
  00003A  4efa07cc             jmp      loc_0808(pc)

loc_003E:
  00003E  206efff4             movea.l  -$c(a6), a0
  000042  2d680004ffe8         move.l   $4(a0), -$18(a6)
  000048  206efff4             movea.l  -$c(a6), a0
  00004C  2d680008ffdc         move.l   $8(a0), -$24(a6)
  000052  206efff4             movea.l  -$c(a6), a0
  000056  20280010             move.l   $10(a0), d0
  00005A  4efa0776             jmp      loc_07D2(pc)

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
  0000C0  4efa0738             jmp      loc_07FA(pc)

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
  00011C  5ec0                 sgt.b    d0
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
  0001CA  55c0                 scs.b    d0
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
  000250  5dc0                 slt.b    d0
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
  0002BE  4efa053a             jmp      loc_07FA(pc)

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
  0002E6  4efa01fe             jmp      loc_04E6(pc)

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
  00034E  5ec0                 sgt.b    d0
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
  00039A  4efa016c             jmp      loc_0508(pc)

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
  0003C6  67000082             beq.w    loc_044A
  0003CA  206efff0             movea.l  -$10(a6), a0
  0003CE  226effec             movea.l  -$14(a6), a1
  0003D2  2d51ffa2             move.l   (a1), -$5e(a6)
  0003D6  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  0003DC  3d690008ffaa         move.w   $8(a1), -$56(a6)
  0003E2  486effca             pea.l    -$36(a6)
  0003E6  486effa2             pea.l    -$5e(a6)
  0003EA  4267                 clr.w    -(a7)
  0003EC  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0003EE  486effa2             pea.l    -$5e(a6)
  0003F2  4850                 pea.l    (a0)
  0003F4  3f3c000a             move.w   #$a, -(a7)
  0003F8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003FA  5ec0                 sgt.b    d0
  0003FC  4400                 neg.b    d0
  0003FE  4880                 ext.w    d0
  000400  48c0                 ext.l    d0
  000402  2d40ffd4             move.l   d0, -$2c(a6)
  000406  202effe8             move.l   -$18(a6), d0
  00040A  222effdc             move.l   -$24(a6), d1
  00040E  242effd4             move.l   -$2c(a6), d2
  000412  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000416  206efff4             movea.l  -$c(a6), a0
  00041A  2028000c             move.l   $c(a0), d0
  00041E  d1aeffdc             add.l    d0, -$24(a6)
  000422  206efff4             movea.l  -$c(a6), a0
  000426  700a                 moveq    #$a, d0
  000428  2228001c             move.l   $1c(a0), d1
  00042C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000430  d3aefff0             add.l    d1, -$10(a6)
  000434  206efff4             movea.l  -$c(a6), a0
  000438  700a                 moveq    #$a, d0
  00043A  2228002c             move.l   $2c(a0), d1
  00043E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000442  d3aeffec             add.l    d1, -$14(a6)
  000446  6000ff72             bra.w    loc_03BA

loc_044A:
  00044A  4efa00bc             jmp      loc_0508(pc)

loc_044E:
  00044E  206efff4             movea.l  -$c(a6), a0
  000452  2d680024ffec         move.l   $24(a0), -$14(a6)
  000458  206efff4             movea.l  -$c(a6), a0
  00045C  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0462:
  000462  53aeffd8             subq.l   #$1, -$28(a6)
  000466  202effd8             move.l   -$28(a6), d0
  00046A  5280                 addq.l   #$1, d0
  00046C  4a80                 tst.l    d0
  00046E  67000068             beq.w    loc_04D8
  000472  202effec             move.l   -$14(a6), d0
  000476  222effe0             move.l   -$20(a6), d1
  00047A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00047E  206efff0             movea.l  -$10(a6), a0
  000482  2248                 movea.l  a0, a1
  000484  41eeffa2             lea.l    -$5e(a6), a0
  000488  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00048C  2f08                 move.l   a0, -(a7)
  00048E  4851                 pea.l    (a1)
  000490  3f3c000a             move.w   #$a, -(a7)
  000494  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000496  5ec0                 sgt.b    d0
  000498  4400                 neg.b    d0
  00049A  4880                 ext.w    d0
  00049C  48c0                 ext.l    d0
  00049E  2400                 move.l   d0, d2
  0004A0  202effe8             move.l   -$18(a6), d0
  0004A4  222effdc             move.l   -$24(a6), d1
  0004A8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0004AC  206efff4             movea.l  -$c(a6), a0
  0004B0  2028000c             move.l   $c(a0), d0
  0004B4  d1aeffdc             add.l    d0, -$24(a6)
  0004B8  206efff4             movea.l  -$c(a6), a0
  0004BC  700a                 moveq    #$a, d0
  0004BE  2228001c             move.l   $1c(a0), d1
  0004C2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004C6  d3aefff0             add.l    d1, -$10(a6)
  0004CA  206efff4             movea.l  -$c(a6), a0
  0004CE  2028002c             move.l   $2c(a0), d0
  0004D2  d1aeffe0             add.l    d0, -$20(a6)
  0004D6  608a                 bra.b    loc_0462

loc_04D8:
  0004D8  4efa002e             jmp      loc_0508(pc)

loc_04DC:
  0004DC  700c                 moveq    #$c, d0
  0004DE  6000fba4             bra.w    loc_0084
  0004E2  4efa0024             jmp      loc_0508(pc)

loc_04E6:
  0004E6  0680fffffffe         addi.l   #$fffffffe, d0
  0004EC  6700fdfc             beq.w    loc_02EA
  0004F0  5380                 subq.l   #$1, d0
  0004F2  6700feaa             beq.w    loc_039E
  0004F6  04800000000a         subi.l   #$a, d0
  0004FC  6700ff50             beq.w    loc_044E
  000500  5380                 subq.l   #$1, d0
  000502  6700ff4a             beq.w    loc_044E
  000506  60d4                 bra.b    loc_04DC

loc_0508:
  000508  4efa02f0             jmp      loc_07FA(pc)

loc_050C:
  00050C  206efff4             movea.l  -$c(a6), a0
  000510  2d680014fff0         move.l   $14(a0), -$10(a6)
  000516  206efff4             movea.l  -$c(a6), a0
  00051A  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000520  206efff4             movea.l  -$c(a6), a0
  000524  20280020             move.l   $20(a0), d0
  000528  4efa0278             jmp      loc_07A2(pc)

loc_052C:
  00052C  206efff4             movea.l  -$c(a6), a0
  000530  226efff4             movea.l  -$c(a6), a1
  000534  20290028             move.l   $28(a1), d0
  000538  e588                 lsl.l    #$2, d0
  00053A  20680024             movea.l  $24(a0), a0
  00053E  d1c0                 adda.l   d0, a0
  000540  2d48ffec             move.l   a0, -$14(a6)

loc_0544:
  000544  53aeffd8             subq.l   #$1, -$28(a6)
  000548  202effd8             move.l   -$28(a6), d0
  00054C  5280                 addq.l   #$1, d0
  00054E  4a80                 tst.l    d0
  000550  67000052             beq.w    loc_05A4
  000554  202efff0             move.l   -$10(a6), d0
  000558  222effe4             move.l   -$1c(a6), d1
  00055C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000560  206effec             movea.l  -$14(a6), a0
  000564  b090                 cmp.l    (a0), d0
  000566  5ec0                 sgt.b    d0
  000568  4400                 neg.b    d0
  00056A  4880                 ext.w    d0
  00056C  48c0                 ext.l    d0
  00056E  2400                 move.l   d0, d2
  000570  202effe8             move.l   -$18(a6), d0
  000574  222effdc             move.l   -$24(a6), d1
  000578  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00057C  206efff4             movea.l  -$c(a6), a0
  000580  2028000c             move.l   $c(a0), d0
  000584  d1aeffdc             add.l    d0, -$24(a6)
  000588  206efff4             movea.l  -$c(a6), a0
  00058C  2028001c             move.l   $1c(a0), d0
  000590  d1aeffe4             add.l    d0, -$1c(a6)
  000594  206efff4             movea.l  -$c(a6), a0
  000598  2028002c             move.l   $2c(a0), d0
  00059C  e588                 lsl.l    #$2, d0
  00059E  d1aeffec             add.l    d0, -$14(a6)
  0005A2  60a0                 bra.b    loc_0544

loc_05A4:
  0005A4  4efa021e             jmp      loc_07C4(pc)

loc_05A8:
  0005A8  206efff4             movea.l  -$c(a6), a0
  0005AC  226efff4             movea.l  -$c(a6), a1
  0005B0  700a                 moveq    #$a, d0
  0005B2  22290028             move.l   $28(a1), d1
  0005B6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005BA  20680024             movea.l  $24(a0), a0
  0005BE  d1c1                 adda.l   d1, a0
  0005C0  2d48ffec             move.l   a0, -$14(a6)

loc_05C4:
  0005C4  53aeffd8             subq.l   #$1, -$28(a6)
  0005C8  202effd8             move.l   -$28(a6), d0
  0005CC  5280                 addq.l   #$1, d0
  0005CE  4a80                 tst.l    d0
  0005D0  67000068             beq.w    loc_063A
  0005D4  202efff0             move.l   -$10(a6), d0
  0005D8  222effe4             move.l   -$1c(a6), d1
  0005DC  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0005E0  206effec             movea.l  -$14(a6), a0
  0005E4  2248                 movea.l  a0, a1
  0005E6  41eeffa2             lea.l    -$5e(a6), a0
  0005EA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0005EE  2f08                 move.l   a0, -(a7)
  0005F0  4851                 pea.l    (a1)
  0005F2  3f3c000a             move.w   #$a, -(a7)
  0005F6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0005F8  55c0                 scs.b    d0
  0005FA  4400                 neg.b    d0
  0005FC  4880                 ext.w    d0
  0005FE  48c0                 ext.l    d0
  000600  2400                 move.l   d0, d2
  000602  202effe8             move.l   -$18(a6), d0
  000606  222effdc             move.l   -$24(a6), d1
  00060A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00060E  206efff4             movea.l  -$c(a6), a0
  000612  2028000c             move.l   $c(a0), d0
  000616  d1aeffdc             add.l    d0, -$24(a6)
  00061A  206efff4             movea.l  -$c(a6), a0
  00061E  2028001c             move.l   $1c(a0), d0
  000622  d1aeffe4             add.l    d0, -$1c(a6)
  000626  206efff4             movea.l  -$c(a6), a0
  00062A  700a                 moveq    #$a, d0
  00062C  2228002c             move.l   $2c(a0), d1
  000630  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000634  d3aeffec             add.l    d1, -$14(a6)
  000638  608a                 bra.b    loc_05C4

loc_063A:
  00063A  4efa0188             jmp      loc_07C4(pc)

loc_063E:
  00063E  206efff4             movea.l  -$c(a6), a0
  000642  2d680024ffec         move.l   $24(a0), -$14(a6)
  000648  206efff4             movea.l  -$c(a6), a0
  00064C  2d680028ffe0         move.l   $28(a0), -$20(a6)
  000652  206efff0             movea.l  -$10(a6), a0
  000656  226efff0             movea.l  -$10(a6), a1
  00065A  3028000a             move.w   $a(a0), d0
  00065E  c1e9000c             muls.w   $c(a1), d0
  000662  b0aeffd8             cmp.l    -$28(a6), d0
  000666  660000be             bne.w    loc_0726
  00066A  2e2effe4             move.l   -$1c(a6), d7
  00066E  6604                 bne.b    loc_0674
  000670  2e2effe0             move.l   -$20(a6), d7

loc_0674:
  000674  6604                 bne.b    loc_067A
  000676  2e2effdc             move.l   -$24(a6), d7

loc_067A:
  00067A  660c                 bne.b    loc_0688
  00067C  206efff4             movea.l  -$c(a6), a0
  000680  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_0688:
  000688  660c                 bne.b    loc_0696
  00068A  206efff4             movea.l  -$c(a6), a0
  00068E  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_0696:
  000696  660c                 bne.b    loc_06A4
  000698  206efff4             movea.l  -$c(a6), a0
  00069C  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_06A4:
  0006A4  66000080             bne.w    loc_0726
  0006A8  206efff0             movea.l  -$10(a6), a0
  0006AC  30280004             move.w   $4(a0), d0
  0006B0  48c0                 ext.l    d0
  0006B2  2d40ffd4             move.l   d0, -$2c(a6)
  0006B6  202effd4             move.l   -$2c(a6), d0
  0006BA  e280                 asr.l    #$1, d0
  0006BC  2d40ffd4             move.l   d0, -$2c(a6)
  0006C0  206efff0             movea.l  -$10(a6), a0
  0006C4  3028000a             move.w   $a(a0), d0
  0006C8  48c0                 ext.l    d0
  0006CA  222effd4             move.l   -$2c(a6), d1
  0006CE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006D2  2d41ffd4             move.l   d1, -$2c(a6)
  0006D6  06ae0000000efff0     addi.l   #$e, -$10(a6)
  0006DE  06ae0000000effec     addi.l   #$e, -$14(a6)
  0006E6  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_06EE:
  0006EE  53aeffd4             subq.l   #$1, -$2c(a6)
  0006F2  202effd4             move.l   -$2c(a6), d0
  0006F6  5280                 addq.l   #$1, d0
  0006F8  4a80                 tst.l    d0
  0006FA  67000026             beq.w    loc_0722
  0006FE  206efff0             movea.l  -$10(a6), a0
  000702  226effec             movea.l  -$14(a6), a1
  000706  3011                 move.w   (a1), d0
  000708  4640                 not.w    d0
  00070A  3210                 move.w   (a0), d1
  00070C  c240                 and.w    d0, d1
  00070E  206effe8             movea.l  -$18(a6), a0
  000712  3081                 move.w   d1, (a0)
  000714  54aefff0             addq.l   #$2, -$10(a6)
  000718  54aeffec             addq.l   #$2, -$14(a6)
  00071C  54aeffe8             addq.l   #$2, -$18(a6)
  000720  60cc                 bra.b    loc_06EE

loc_0722:
  000722  4efa00a0             jmp      loc_07C4(pc)

loc_0726:
  000726  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_072A:
  00072A  53aeffd8             subq.l   #$1, -$28(a6)
  00072E  202effd8             move.l   -$28(a6), d0
  000732  5280                 addq.l   #$1, d0
  000734  4a80                 tst.l    d0
  000736  6700005c             beq.w    loc_0794
  00073A  202effec             move.l   -$14(a6), d0
  00073E  222effe0             move.l   -$20(a6), d1
  000742  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000746  2f00                 move.l   d0, -(a7)
  000748  202efff0             move.l   -$10(a6), d0
  00074C  222effe4             move.l   -$1c(a6), d1
  000750  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000754  221f                 move.l   (a7)+, d1
  000756  b280                 cmp.l    d0, d1
  000758  5dc0                 slt.b    d0
  00075A  4400                 neg.b    d0
  00075C  4880                 ext.w    d0
  00075E  48c0                 ext.l    d0
  000760  2400                 move.l   d0, d2
  000762  202effe8             move.l   -$18(a6), d0
  000766  222effdc             move.l   -$24(a6), d1
  00076A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00076E  206efff4             movea.l  -$c(a6), a0
  000772  2028000c             move.l   $c(a0), d0
  000776  d1aeffdc             add.l    d0, -$24(a6)
  00077A  206efff4             movea.l  -$c(a6), a0
  00077E  2028001c             move.l   $1c(a0), d0
  000782  d1aeffe4             add.l    d0, -$1c(a6)
  000786  206efff4             movea.l  -$c(a6), a0
  00078A  2028002c             move.l   $2c(a0), d0
  00078E  d1aeffe0             add.l    d0, -$20(a6)
  000792  6096                 bra.b    loc_072A

loc_0794:
  000794  4efa002e             jmp      loc_07C4(pc)

loc_0798:
  000798  700c                 moveq    #$c, d0
  00079A  6000f8e8             bra.w    loc_0084
  00079E  4efa0024             jmp      loc_07C4(pc)

loc_07A2:
  0007A2  0680fffffffe         addi.l   #$fffffffe, d0
  0007A8  6700fd82             beq.w    loc_052C
  0007AC  5380                 subq.l   #$1, d0
  0007AE  6700fdf8             beq.w    loc_05A8
  0007B2  04800000000a         subi.l   #$a, d0
  0007B8  6700fe84             beq.w    loc_063E
  0007BC  5380                 subq.l   #$1, d0
  0007BE  6700fe7e             beq.w    loc_063E
  0007C2  60d4                 bra.b    loc_0798

loc_07C4:
  0007C4  4efa0034             jmp      loc_07FA(pc)

loc_07C8:
  0007C8  700c                 moveq    #$c, d0
  0007CA  6000f8b8             bra.w    loc_0084
  0007CE  4efa002a             jmp      loc_07FA(pc)

loc_07D2:
  0007D2  0680ffffffff         addi.l   #$ffffffff, d0
  0007D8  6700f884             beq.w    loc_005E
  0007DC  5380                 subq.l   #$1, d0
  0007DE  6700f8e4             beq.w    loc_00C4
  0007E2  5380                 subq.l   #$1, d0
  0007E4  6700fadc             beq.w    loc_02C2
  0007E8  04800000000a         subi.l   #$a, d0
  0007EE  6700fd1c             beq.w    loc_050C
  0007F2  5380                 subq.l   #$1, d0
  0007F4  6700fd16             beq.w    loc_050C
  0007F8  60ce                 bra.b    loc_07C8

loc_07FA:
  0007FA  4efa001e             jmp      loc_081A(pc)

loc_07FE:
  0007FE  700c                 moveq    #$c, d0
  000800  6000f882             bra.w    loc_0084
  000804  4efa0014             jmp      loc_081A(pc)

loc_0808:
  000808  0680fffffff3         addi.l   #$fffffff3, d0
  00080E  6700f82e             beq.w    loc_003E
  000812  5380                 subq.l   #$1, d0
  000814  6700f828             beq.w    loc_003E
  000818  60e4                 bra.b    loc_07FE

loc_081A:
  00081A  4280                 clr.l    d0
  00081C  6000f866             bra.w    loc_0084
