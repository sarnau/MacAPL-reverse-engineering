; CODE 33  (4698 bytes; first jump-table entry at A5+$09B8, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT307:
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
  00003A  4efa08ce             jmp      loc_090A(pc)

loc_003E:
  00003E  206efff4             movea.l  -$c(a6), a0
  000042  2d680004ffe8         move.l   $4(a0), -$18(a6)
  000048  206efff4             movea.l  -$c(a6), a0
  00004C  2d680008ffdc         move.l   $8(a0), -$24(a6)
  000052  206efff4             movea.l  -$c(a6), a0
  000056  20280010             move.l   $10(a0), d0
  00005A  4efa0878             jmp      loc_08D4(pc)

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

loc_009C:
  00009C  53aeffd8             subq.l   #$1, -$28(a6)
  0000A0  202effd8             move.l   -$28(a6), d0
  0000A4  5280                 addq.l   #$1, d0
  0000A6  4a80                 tst.l    d0
  0000A8  6700004c             beq.w    loc_00F6
  0000AC  206efff0             movea.l  -$10(a6), a0
  0000B0  226effec             movea.l  -$14(a6), a1
  0000B4  1410                 move.b   (a0), d2
  0000B6  b411                 cmp.b    (a1), d2
  0000B8  57c0                 seq.b    d0
  0000BA  4400                 neg.b    d0
  0000BC  4880                 ext.w    d0
  0000BE  48c0                 ext.l    d0
  0000C0  2200                 move.l   d0, d1
  0000C2  202effe8             move.l   -$18(a6), d0
  0000C6  2401                 move.l   d1, d2
  0000C8  222effdc             move.l   -$24(a6), d1
  0000CC  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0000D0  206efff4             movea.l  -$c(a6), a0
  0000D4  2028000c             move.l   $c(a0), d0
  0000D8  d1aeffdc             add.l    d0, -$24(a6)
  0000DC  206efff4             movea.l  -$c(a6), a0
  0000E0  2028001c             move.l   $1c(a0), d0
  0000E4  d1aefff0             add.l    d0, -$10(a6)
  0000E8  206efff4             movea.l  -$c(a6), a0
  0000EC  2028002c             move.l   $2c(a0), d0
  0000F0  d1aeffec             add.l    d0, -$14(a6)
  0000F4  60a6                 bra.b    loc_009C

loc_00F6:
  0000F6  4efa0804             jmp      loc_08FC(pc)

loc_00FA:
  0000FA  206efff4             movea.l  -$c(a6), a0
  0000FE  226efff4             movea.l  -$c(a6), a1
  000102  20290018             move.l   $18(a1), d0
  000106  e588                 lsl.l    #$2, d0
  000108  20680014             movea.l  $14(a0), a0
  00010C  d1c0                 adda.l   d0, a0
  00010E  2d48fff0             move.l   a0, -$10(a6)
  000112  206efff4             movea.l  -$c(a6), a0
  000116  20280020             move.l   $20(a0), d0
  00011A  4efa0208             jmp      loc_0324(pc)

loc_011E:
  00011E  206efff4             movea.l  -$c(a6), a0
  000122  226efff4             movea.l  -$c(a6), a1
  000126  20290028             move.l   $28(a1), d0
  00012A  e588                 lsl.l    #$2, d0
  00012C  20680024             movea.l  $24(a0), a0
  000130  d1c0                 adda.l   d0, a0
  000132  2d48ffec             move.l   a0, -$14(a6)

loc_0136:
  000136  53aeffd8             subq.l   #$1, -$28(a6)
  00013A  202effd8             move.l   -$28(a6), d0
  00013E  5280                 addq.l   #$1, d0
  000140  4a80                 tst.l    d0
  000142  67000050             beq.w    loc_0194
  000146  206efff0             movea.l  -$10(a6), a0
  00014A  226effec             movea.l  -$14(a6), a1
  00014E  2410                 move.l   (a0), d2
  000150  b491                 cmp.l    (a1), d2
  000152  57c0                 seq.b    d0
  000154  4400                 neg.b    d0
  000156  4880                 ext.w    d0
  000158  48c0                 ext.l    d0
  00015A  2200                 move.l   d0, d1
  00015C  202effe8             move.l   -$18(a6), d0
  000160  2401                 move.l   d1, d2
  000162  222effdc             move.l   -$24(a6), d1
  000166  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00016A  206efff4             movea.l  -$c(a6), a0
  00016E  2028000c             move.l   $c(a0), d0
  000172  d1aeffdc             add.l    d0, -$24(a6)
  000176  206efff4             movea.l  -$c(a6), a0
  00017A  2028001c             move.l   $1c(a0), d0
  00017E  e588                 lsl.l    #$2, d0
  000180  d1aefff0             add.l    d0, -$10(a6)
  000184  206efff4             movea.l  -$c(a6), a0
  000188  2028002c             move.l   $2c(a0), d0
  00018C  e588                 lsl.l    #$2, d0
  00018E  d1aeffec             add.l    d0, -$14(a6)
  000192  60a2                 bra.b    loc_0136

loc_0194:
  000194  4efa01b0             jmp      loc_0346(pc)

loc_0198:
  000198  206efff4             movea.l  -$c(a6), a0
  00019C  226efff4             movea.l  -$c(a6), a1
  0001A0  700a                 moveq    #$a, d0
  0001A2  22290028             move.l   $28(a1), d1
  0001A6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001AA  20680024             movea.l  $24(a0), a0
  0001AE  d1c1                 adda.l   d1, a0
  0001B0  2d48ffec             move.l   a0, -$14(a6)

loc_01B4:
  0001B4  53aeffd8             subq.l   #$1, -$28(a6)
  0001B8  202effd8             move.l   -$28(a6), d0
  0001BC  5280                 addq.l   #$1, d0
  0001BE  4a80                 tst.l    d0
  0001C0  670000dc             beq.w    loc_029E
  0001C4  206efff0             movea.l  -$10(a6), a0
  0001C8  226effec             movea.l  -$14(a6), a1
  0001CC  2d51ffa2             move.l   (a1), -$5e(a6)
  0001D0  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  0001D6  3d690008ffaa         move.w   $8(a1), -$56(a6)
  0001DC  486effca             pea.l    -$36(a6)
  0001E0  486effa2             pea.l    -$5e(a6)
  0001E4  4267                 clr.w    -(a7)
  0001E6  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0001E8  2010                 move.l   (a0), d0
  0001EA  41eeffac             lea.l    -$54(a6), a0
  0001EE  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0001F2  2f08                 move.l   a0, -(a7)
  0001F4  486effa2             pea.l    -$5e(a6)
  0001F8  3f3c000a             move.w   #$a, -(a7)
  0001FC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0001FE  5ec0                 sgt.b    d0
  000200  4400                 neg.b    d0
  000202  4880                 ext.w    d0
  000204  48c0                 ext.l    d0
  000206  2d40ffd4             move.l   d0, -$2c(a6)
  00020A  2e2effd4             move.l   -$2c(a6), d7
  00020E  6744                 beq.b    loc_0254
  000210  206efff0             movea.l  -$10(a6), a0
  000214  226effec             movea.l  -$14(a6), a1
  000218  2d51ffa2             move.l   (a1), -$5e(a6)
  00021C  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  000222  3d690008ffaa         move.w   $8(a1), -$56(a6)
  000228  486effca             pea.l    -$36(a6)
  00022C  486effa2             pea.l    -$5e(a6)
  000230  3f3c0002             move.w   #$2, -(a7)
  000234  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000236  2010                 move.l   (a0), d0
  000238  41eeffac             lea.l    -$54(a6), a0
  00023C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000240  2f08                 move.l   a0, -(a7)
  000242  486effa2             pea.l    -$5e(a6)
  000246  3f3c000a             move.w   #$a, -(a7)
  00024A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00024C  6406                 bcc.b    loc_0254
  00024E  103c0001             move.b   #$1, d0
  000252  6002                 bra.b    loc_0256

loc_0254:
  000254  4200                 clr.b    d0

loc_0256:
  000256  4880                 ext.w    d0
  000258  48c0                 ext.l    d0
  00025A  2d40ffd4             move.l   d0, -$2c(a6)
  00025E  202effe8             move.l   -$18(a6), d0
  000262  222effdc             move.l   -$24(a6), d1
  000266  242effd4             move.l   -$2c(a6), d2
  00026A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00026E  206efff4             movea.l  -$c(a6), a0
  000272  2028000c             move.l   $c(a0), d0
  000276  d1aeffdc             add.l    d0, -$24(a6)
  00027A  206efff4             movea.l  -$c(a6), a0
  00027E  2028001c             move.l   $1c(a0), d0
  000282  e588                 lsl.l    #$2, d0
  000284  d1aefff0             add.l    d0, -$10(a6)
  000288  206efff4             movea.l  -$c(a6), a0
  00028C  700a                 moveq    #$a, d0
  00028E  2228002c             move.l   $2c(a0), d1
  000292  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000296  d3aeffec             add.l    d1, -$14(a6)
  00029A  6000ff18             bra.w    loc_01B4

loc_029E:
  00029E  4efa00a6             jmp      loc_0346(pc)

loc_02A2:
  0002A2  206efff4             movea.l  -$c(a6), a0
  0002A6  2d680024ffec         move.l   $24(a0), -$14(a6)
  0002AC  206efff4             movea.l  -$c(a6), a0
  0002B0  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_02B6:
  0002B6  53aeffd8             subq.l   #$1, -$28(a6)
  0002BA  202effd8             move.l   -$28(a6), d0
  0002BE  5280                 addq.l   #$1, d0
  0002C0  4a80                 tst.l    d0
  0002C2  67000052             beq.w    loc_0316
  0002C6  202effec             move.l   -$14(a6), d0
  0002CA  222effe0             move.l   -$20(a6), d1
  0002CE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0002D2  206efff0             movea.l  -$10(a6), a0
  0002D6  b090                 cmp.l    (a0), d0
  0002D8  57c0                 seq.b    d0
  0002DA  4400                 neg.b    d0
  0002DC  4880                 ext.w    d0
  0002DE  48c0                 ext.l    d0
  0002E0  2400                 move.l   d0, d2
  0002E2  202effe8             move.l   -$18(a6), d0
  0002E6  222effdc             move.l   -$24(a6), d1
  0002EA  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0002EE  206efff4             movea.l  -$c(a6), a0
  0002F2  2028000c             move.l   $c(a0), d0
  0002F6  d1aeffdc             add.l    d0, -$24(a6)
  0002FA  206efff4             movea.l  -$c(a6), a0
  0002FE  2028001c             move.l   $1c(a0), d0
  000302  e588                 lsl.l    #$2, d0
  000304  d1aefff0             add.l    d0, -$10(a6)
  000308  206efff4             movea.l  -$c(a6), a0
  00030C  2028002c             move.l   $2c(a0), d0
  000310  d1aeffe0             add.l    d0, -$20(a6)
  000314  60a0                 bra.b    loc_02B6

loc_0316:
  000316  4efa002e             jmp      loc_0346(pc)

loc_031A:
  00031A  700c                 moveq    #$c, d0
  00031C  6000fd66             bra.w    loc_0084
  000320  4efa0024             jmp      loc_0346(pc)

loc_0324:
  000324  0680fffffffe         addi.l   #$fffffffe, d0
  00032A  6700fdf2             beq.w    loc_011E
  00032E  5380                 subq.l   #$1, d0
  000330  6700fe66             beq.w    loc_0198
  000334  04800000000a         subi.l   #$a, d0
  00033A  6700ff66             beq.w    loc_02A2
  00033E  5380                 subq.l   #$1, d0
  000340  6700ff60             beq.w    loc_02A2
  000344  60d4                 bra.b    loc_031A

loc_0346:
  000346  4efa05b4             jmp      loc_08FC(pc)

loc_034A:
  00034A  206efff4             movea.l  -$c(a6), a0
  00034E  226efff4             movea.l  -$c(a6), a1
  000352  700a                 moveq    #$a, d0
  000354  22290018             move.l   $18(a1), d1
  000358  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00035C  20680014             movea.l  $14(a0), a0
  000360  d1c1                 adda.l   d1, a0
  000362  2d48fff0             move.l   a0, -$10(a6)
  000366  206efff4             movea.l  -$c(a6), a0
  00036A  20280020             move.l   $20(a0), d0
  00036E  4efa0278             jmp      loc_05E8(pc)

loc_0372:
  000372  206efff4             movea.l  -$c(a6), a0
  000376  226efff4             movea.l  -$c(a6), a1
  00037A  20290028             move.l   $28(a1), d0
  00037E  e588                 lsl.l    #$2, d0
  000380  20680024             movea.l  $24(a0), a0
  000384  d1c0                 adda.l   d0, a0
  000386  2d48ffec             move.l   a0, -$14(a6)

loc_038A:
  00038A  53aeffd8             subq.l   #$1, -$28(a6)
  00038E  202effd8             move.l   -$28(a6), d0
  000392  5280                 addq.l   #$1, d0
  000394  4a80                 tst.l    d0
  000396  670000dc             beq.w    loc_0474
  00039A  206efff0             movea.l  -$10(a6), a0
  00039E  2d50ffa2             move.l   (a0), -$5e(a6)
  0003A2  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  0003A8  3d680008ffaa         move.w   $8(a0), -$56(a6)
  0003AE  486effca             pea.l    -$36(a6)
  0003B2  486effa2             pea.l    -$5e(a6)
  0003B6  4267                 clr.w    -(a7)
  0003B8  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0003BA  206effec             movea.l  -$14(a6), a0
  0003BE  2010                 move.l   (a0), d0
  0003C0  41eeffac             lea.l    -$54(a6), a0
  0003C4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0003C8  2f08                 move.l   a0, -(a7)
  0003CA  486effa2             pea.l    -$5e(a6)
  0003CE  3f3c000a             move.w   #$a, -(a7)
  0003D2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003D4  55c0                 scs.b    d0
  0003D6  4400                 neg.b    d0
  0003D8  4880                 ext.w    d0
  0003DA  48c0                 ext.l    d0
  0003DC  2d40ffd4             move.l   d0, -$2c(a6)
  0003E0  2e2effd4             move.l   -$2c(a6), d7
  0003E4  6744                 beq.b    loc_042A
  0003E6  206efff0             movea.l  -$10(a6), a0
  0003EA  2d50ffa2             move.l   (a0), -$5e(a6)
  0003EE  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  0003F4  3d680008ffaa         move.w   $8(a0), -$56(a6)
  0003FA  486effca             pea.l    -$36(a6)
  0003FE  486effa2             pea.l    -$5e(a6)
  000402  3f3c0002             move.w   #$2, -(a7)
  000406  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000408  206effec             movea.l  -$14(a6), a0
  00040C  2010                 move.l   (a0), d0
  00040E  41eeffac             lea.l    -$54(a6), a0
  000412  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000416  2f08                 move.l   a0, -(a7)
  000418  486effa2             pea.l    -$5e(a6)
  00041C  3f3c000a             move.w   #$a, -(a7)
  000420  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000422  6f06                 ble.b    loc_042A
  000424  103c0001             move.b   #$1, d0
  000428  6002                 bra.b    loc_042C

loc_042A:
  00042A  4200                 clr.b    d0

loc_042C:
  00042C  4880                 ext.w    d0
  00042E  48c0                 ext.l    d0
  000430  2d40ffd4             move.l   d0, -$2c(a6)
  000434  202effe8             move.l   -$18(a6), d0
  000438  222effdc             move.l   -$24(a6), d1
  00043C  242effd4             move.l   -$2c(a6), d2
  000440  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000444  206efff4             movea.l  -$c(a6), a0
  000448  2028000c             move.l   $c(a0), d0
  00044C  d1aeffdc             add.l    d0, -$24(a6)
  000450  206efff4             movea.l  -$c(a6), a0
  000454  700a                 moveq    #$a, d0
  000456  2228001c             move.l   $1c(a0), d1
  00045A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00045E  d3aefff0             add.l    d1, -$10(a6)
  000462  206efff4             movea.l  -$c(a6), a0
  000466  2028002c             move.l   $2c(a0), d0
  00046A  e588                 lsl.l    #$2, d0
  00046C  d1aeffec             add.l    d0, -$14(a6)
  000470  6000ff18             bra.w    loc_038A

loc_0474:
  000474  4efa0194             jmp      loc_060A(pc)

loc_0478:
  000478  206efff4             movea.l  -$c(a6), a0
  00047C  226efff4             movea.l  -$c(a6), a1
  000480  700a                 moveq    #$a, d0
  000482  22290028             move.l   $28(a1), d1
  000486  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00048A  20680024             movea.l  $24(a0), a0
  00048E  d1c1                 adda.l   d1, a0
  000490  2d48ffec             move.l   a0, -$14(a6)

loc_0494:
  000494  53aeffd8             subq.l   #$1, -$28(a6)
  000498  202effd8             move.l   -$28(a6), d0
  00049C  5280                 addq.l   #$1, d0
  00049E  4a80                 tst.l    d0
  0004A0  670000aa             beq.w    loc_054C
  0004A4  defcffd8             adda.w   #$ffd8, a7
  0004A8  486effa2             pea.l    -$5e(a6)
  0004AC  defcfff6             adda.w   #$fff6, a7
  0004B0  206efff0             movea.l  -$10(a6), a0
  0004B4  226effec             movea.l  -$14(a6), a1
  0004B8  2d50ff7a             move.l   (a0), -$86(a6)
  0004BC  2d680004ff7e         move.l   $4(a0), -$82(a6)
  0004C2  3d680008ff82         move.w   $8(a0), -$7e(a6)
  0004C8  4851                 pea.l    (a1)
  0004CA  486eff7a             pea.l    -$86(a6)
  0004CE  3f3c0002             move.w   #$2, -(a7)
  0004D2  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0004D4  2d6eff7aff6c         move.l   -$86(a6), -$94(a6)
  0004DA  2d6eff7eff70         move.l   -$82(a6), -$90(a6)
  0004E0  3d6eff82ff74         move.w   -$7e(a6), -$8c(a6)
  0004E6  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  0004EA  defc0036             adda.w   #$36, a7
  0004EE  486effca             pea.l    -$36(a6)
  0004F2  486effa2             pea.l    -$5e(a6)
  0004F6  3f3c000a             move.w   #$a, -(a7)
  0004FA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0004FC  55c0                 scs.b    d0
  0004FE  4400                 neg.b    d0
  000500  4880                 ext.w    d0
  000502  48c0                 ext.l    d0
  000504  2d40ffd4             move.l   d0, -$2c(a6)
  000508  202effe8             move.l   -$18(a6), d0
  00050C  222effdc             move.l   -$24(a6), d1
  000510  242effd4             move.l   -$2c(a6), d2
  000514  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000518  206efff4             movea.l  -$c(a6), a0
  00051C  2028000c             move.l   $c(a0), d0
  000520  d1aeffdc             add.l    d0, -$24(a6)
  000524  206efff4             movea.l  -$c(a6), a0
  000528  700a                 moveq    #$a, d0
  00052A  2228001c             move.l   $1c(a0), d1
  00052E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000532  d3aefff0             add.l    d1, -$10(a6)
  000536  206efff4             movea.l  -$c(a6), a0
  00053A  700a                 moveq    #$a, d0
  00053C  2228002c             move.l   $2c(a0), d1
  000540  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000544  d3aeffec             add.l    d1, -$14(a6)
  000548  6000ff4a             bra.w    loc_0494

loc_054C:
  00054C  4efa00bc             jmp      loc_060A(pc)

loc_0550:
  000550  206efff4             movea.l  -$c(a6), a0
  000554  2d680024ffec         move.l   $24(a0), -$14(a6)
  00055A  206efff4             movea.l  -$c(a6), a0
  00055E  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0564:
  000564  53aeffd8             subq.l   #$1, -$28(a6)
  000568  202effd8             move.l   -$28(a6), d0
  00056C  5280                 addq.l   #$1, d0
  00056E  4a80                 tst.l    d0
  000570  67000068             beq.w    loc_05DA
  000574  202effec             move.l   -$14(a6), d0
  000578  222effe0             move.l   -$20(a6), d1
  00057C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000580  206efff0             movea.l  -$10(a6), a0
  000584  2248                 movea.l  a0, a1
  000586  41eeffa2             lea.l    -$5e(a6), a0
  00058A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00058E  2f08                 move.l   a0, -(a7)
  000590  4851                 pea.l    (a1)
  000592  3f3c0008             move.w   #$8, -(a7)
  000596  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000598  57c0                 seq.b    d0
  00059A  4400                 neg.b    d0
  00059C  4880                 ext.w    d0
  00059E  48c0                 ext.l    d0
  0005A0  2400                 move.l   d0, d2
  0005A2  202effe8             move.l   -$18(a6), d0
  0005A6  222effdc             move.l   -$24(a6), d1
  0005AA  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0005AE  206efff4             movea.l  -$c(a6), a0
  0005B2  2028000c             move.l   $c(a0), d0
  0005B6  d1aeffdc             add.l    d0, -$24(a6)
  0005BA  206efff4             movea.l  -$c(a6), a0
  0005BE  700a                 moveq    #$a, d0
  0005C0  2228001c             move.l   $1c(a0), d1
  0005C4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005C8  d3aefff0             add.l    d1, -$10(a6)
  0005CC  206efff4             movea.l  -$c(a6), a0
  0005D0  2028002c             move.l   $2c(a0), d0
  0005D4  d1aeffe0             add.l    d0, -$20(a6)
  0005D8  608a                 bra.b    loc_0564

loc_05DA:
  0005DA  4efa002e             jmp      loc_060A(pc)

loc_05DE:
  0005DE  700c                 moveq    #$c, d0
  0005E0  6000faa2             bra.w    loc_0084
  0005E4  4efa0024             jmp      loc_060A(pc)

loc_05E8:
  0005E8  0680fffffffe         addi.l   #$fffffffe, d0
  0005EE  6700fd82             beq.w    loc_0372
  0005F2  5380                 subq.l   #$1, d0
  0005F4  6700fe82             beq.w    loc_0478
  0005F8  04800000000a         subi.l   #$a, d0
  0005FE  6700ff50             beq.w    loc_0550
  000602  5380                 subq.l   #$1, d0
  000604  6700ff4a             beq.w    loc_0550
  000608  60d4                 bra.b    loc_05DE

loc_060A:
  00060A  4efa02f0             jmp      loc_08FC(pc)

loc_060E:
  00060E  206efff4             movea.l  -$c(a6), a0
  000612  2d680014fff0         move.l   $14(a0), -$10(a6)
  000618  206efff4             movea.l  -$c(a6), a0
  00061C  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000622  206efff4             movea.l  -$c(a6), a0
  000626  20280020             move.l   $20(a0), d0
  00062A  4efa0278             jmp      loc_08A4(pc)

loc_062E:
  00062E  206efff4             movea.l  -$c(a6), a0
  000632  226efff4             movea.l  -$c(a6), a1
  000636  20290028             move.l   $28(a1), d0
  00063A  e588                 lsl.l    #$2, d0
  00063C  20680024             movea.l  $24(a0), a0
  000640  d1c0                 adda.l   d0, a0
  000642  2d48ffec             move.l   a0, -$14(a6)

loc_0646:
  000646  53aeffd8             subq.l   #$1, -$28(a6)
  00064A  202effd8             move.l   -$28(a6), d0
  00064E  5280                 addq.l   #$1, d0
  000650  4a80                 tst.l    d0
  000652  67000052             beq.w    loc_06A6
  000656  202efff0             move.l   -$10(a6), d0
  00065A  222effe4             move.l   -$1c(a6), d1
  00065E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000662  206effec             movea.l  -$14(a6), a0
  000666  b090                 cmp.l    (a0), d0
  000668  57c0                 seq.b    d0
  00066A  4400                 neg.b    d0
  00066C  4880                 ext.w    d0
  00066E  48c0                 ext.l    d0
  000670  2400                 move.l   d0, d2
  000672  202effe8             move.l   -$18(a6), d0
  000676  222effdc             move.l   -$24(a6), d1
  00067A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00067E  206efff4             movea.l  -$c(a6), a0
  000682  2028000c             move.l   $c(a0), d0
  000686  d1aeffdc             add.l    d0, -$24(a6)
  00068A  206efff4             movea.l  -$c(a6), a0
  00068E  2028001c             move.l   $1c(a0), d0
  000692  d1aeffe4             add.l    d0, -$1c(a6)
  000696  206efff4             movea.l  -$c(a6), a0
  00069A  2028002c             move.l   $2c(a0), d0
  00069E  e588                 lsl.l    #$2, d0
  0006A0  d1aeffec             add.l    d0, -$14(a6)
  0006A4  60a0                 bra.b    loc_0646

loc_06A6:
  0006A6  4efa021e             jmp      loc_08C6(pc)

loc_06AA:
  0006AA  206efff4             movea.l  -$c(a6), a0
  0006AE  226efff4             movea.l  -$c(a6), a1
  0006B2  700a                 moveq    #$a, d0
  0006B4  22290028             move.l   $28(a1), d1
  0006B8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006BC  20680024             movea.l  $24(a0), a0
  0006C0  d1c1                 adda.l   d1, a0
  0006C2  2d48ffec             move.l   a0, -$14(a6)

loc_06C6:
  0006C6  53aeffd8             subq.l   #$1, -$28(a6)
  0006CA  202effd8             move.l   -$28(a6), d0
  0006CE  5280                 addq.l   #$1, d0
  0006D0  4a80                 tst.l    d0
  0006D2  67000068             beq.w    loc_073C
  0006D6  202efff0             move.l   -$10(a6), d0
  0006DA  222effe4             move.l   -$1c(a6), d1
  0006DE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0006E2  206effec             movea.l  -$14(a6), a0
  0006E6  2248                 movea.l  a0, a1
  0006E8  41eeffa2             lea.l    -$5e(a6), a0
  0006EC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0006F0  2f08                 move.l   a0, -(a7)
  0006F2  4851                 pea.l    (a1)
  0006F4  3f3c0008             move.w   #$8, -(a7)
  0006F8  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  0006FA  57c0                 seq.b    d0
  0006FC  4400                 neg.b    d0
  0006FE  4880                 ext.w    d0
  000700  48c0                 ext.l    d0
  000702  2400                 move.l   d0, d2
  000704  202effe8             move.l   -$18(a6), d0
  000708  222effdc             move.l   -$24(a6), d1
  00070C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000710  206efff4             movea.l  -$c(a6), a0
  000714  2028000c             move.l   $c(a0), d0
  000718  d1aeffdc             add.l    d0, -$24(a6)
  00071C  206efff4             movea.l  -$c(a6), a0
  000720  2028001c             move.l   $1c(a0), d0
  000724  d1aeffe4             add.l    d0, -$1c(a6)
  000728  206efff4             movea.l  -$c(a6), a0
  00072C  700a                 moveq    #$a, d0
  00072E  2228002c             move.l   $2c(a0), d1
  000732  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000736  d3aeffec             add.l    d1, -$14(a6)
  00073A  608a                 bra.b    loc_06C6

loc_073C:
  00073C  4efa0188             jmp      loc_08C6(pc)

loc_0740:
  000740  206efff4             movea.l  -$c(a6), a0
  000744  2d680024ffec         move.l   $24(a0), -$14(a6)
  00074A  206efff4             movea.l  -$c(a6), a0
  00074E  2d680028ffe0         move.l   $28(a0), -$20(a6)
  000754  206efff0             movea.l  -$10(a6), a0
  000758  226efff0             movea.l  -$10(a6), a1
  00075C  3028000a             move.w   $a(a0), d0
  000760  c1e9000c             muls.w   $c(a1), d0
  000764  b0aeffd8             cmp.l    -$28(a6), d0
  000768  660000be             bne.w    loc_0828
  00076C  2e2effe4             move.l   -$1c(a6), d7
  000770  6604                 bne.b    loc_0776
  000772  2e2effe0             move.l   -$20(a6), d7

loc_0776:
  000776  6604                 bne.b    loc_077C
  000778  2e2effdc             move.l   -$24(a6), d7

loc_077C:
  00077C  660c                 bne.b    loc_078A
  00077E  206efff4             movea.l  -$c(a6), a0
  000782  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_078A:
  00078A  660c                 bne.b    loc_0798
  00078C  206efff4             movea.l  -$c(a6), a0
  000790  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_0798:
  000798  660c                 bne.b    loc_07A6
  00079A  206efff4             movea.l  -$c(a6), a0
  00079E  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_07A6:
  0007A6  66000080             bne.w    loc_0828
  0007AA  206efff0             movea.l  -$10(a6), a0
  0007AE  30280004             move.w   $4(a0), d0
  0007B2  48c0                 ext.l    d0
  0007B4  2d40ffd4             move.l   d0, -$2c(a6)
  0007B8  202effd4             move.l   -$2c(a6), d0
  0007BC  e280                 asr.l    #$1, d0
  0007BE  2d40ffd4             move.l   d0, -$2c(a6)
  0007C2  206efff0             movea.l  -$10(a6), a0
  0007C6  3028000a             move.w   $a(a0), d0
  0007CA  48c0                 ext.l    d0
  0007CC  222effd4             move.l   -$2c(a6), d1
  0007D0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0007D4  2d41ffd4             move.l   d1, -$2c(a6)
  0007D8  06ae0000000efff0     addi.l   #$e, -$10(a6)
  0007E0  06ae0000000effec     addi.l   #$e, -$14(a6)
  0007E8  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_07F0:
  0007F0  53aeffd4             subq.l   #$1, -$2c(a6)
  0007F4  202effd4             move.l   -$2c(a6), d0
  0007F8  5280                 addq.l   #$1, d0
  0007FA  4a80                 tst.l    d0
  0007FC  67000026             beq.w    loc_0824
  000800  206efff0             movea.l  -$10(a6), a0
  000804  226effec             movea.l  -$14(a6), a1
  000808  3011                 move.w   (a1), d0
  00080A  3210                 move.w   (a0), d1
  00080C  b141                 eor.w    d0, d1
  00080E  4641                 not.w    d1
  000810  206effe8             movea.l  -$18(a6), a0
  000814  3081                 move.w   d1, (a0)
  000816  54aefff0             addq.l   #$2, -$10(a6)
  00081A  54aeffec             addq.l   #$2, -$14(a6)
  00081E  54aeffe8             addq.l   #$2, -$18(a6)
  000822  60cc                 bra.b    loc_07F0

loc_0824:
  000824  4efa00a0             jmp      loc_08C6(pc)

loc_0828:
  000828  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_082C:
  00082C  53aeffd8             subq.l   #$1, -$28(a6)
  000830  202effd8             move.l   -$28(a6), d0
  000834  5280                 addq.l   #$1, d0
  000836  4a80                 tst.l    d0
  000838  6700005c             beq.w    loc_0896
  00083C  202effec             move.l   -$14(a6), d0
  000840  222effe0             move.l   -$20(a6), d1
  000844  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000848  2f00                 move.l   d0, -(a7)
  00084A  202efff0             move.l   -$10(a6), d0
  00084E  222effe4             move.l   -$1c(a6), d1
  000852  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000856  221f                 move.l   (a7)+, d1
  000858  b280                 cmp.l    d0, d1
  00085A  57c0                 seq.b    d0
  00085C  4400                 neg.b    d0
  00085E  4880                 ext.w    d0
  000860  48c0                 ext.l    d0
  000862  2400                 move.l   d0, d2
  000864  202effe8             move.l   -$18(a6), d0
  000868  222effdc             move.l   -$24(a6), d1
  00086C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000870  206efff4             movea.l  -$c(a6), a0
  000874  2028000c             move.l   $c(a0), d0
  000878  d1aeffdc             add.l    d0, -$24(a6)
  00087C  206efff4             movea.l  -$c(a6), a0
  000880  2028001c             move.l   $1c(a0), d0
  000884  d1aeffe4             add.l    d0, -$1c(a6)
  000888  206efff4             movea.l  -$c(a6), a0
  00088C  2028002c             move.l   $2c(a0), d0
  000890  d1aeffe0             add.l    d0, -$20(a6)
  000894  6096                 bra.b    loc_082C

loc_0896:
  000896  4efa002e             jmp      loc_08C6(pc)

loc_089A:
  00089A  700c                 moveq    #$c, d0
  00089C  6000f7e6             bra.w    loc_0084
  0008A0  4efa0024             jmp      loc_08C6(pc)

loc_08A4:
  0008A4  0680fffffffe         addi.l   #$fffffffe, d0
  0008AA  6700fd82             beq.w    loc_062E
  0008AE  5380                 subq.l   #$1, d0
  0008B0  6700fdf8             beq.w    loc_06AA
  0008B4  04800000000a         subi.l   #$a, d0
  0008BA  6700fe84             beq.w    loc_0740
  0008BE  5380                 subq.l   #$1, d0
  0008C0  6700fe7e             beq.w    loc_0740
  0008C4  60d4                 bra.b    loc_089A

loc_08C6:
  0008C6  4efa0034             jmp      loc_08FC(pc)

loc_08CA:
  0008CA  700c                 moveq    #$c, d0
  0008CC  6000f7b6             bra.w    loc_0084
  0008D0  4efa002a             jmp      loc_08FC(pc)

loc_08D4:
  0008D4  0680ffffffff         addi.l   #$ffffffff, d0
  0008DA  6700f782             beq.w    loc_005E
  0008DE  5380                 subq.l   #$1, d0
  0008E0  6700f818             beq.w    loc_00FA
  0008E4  5380                 subq.l   #$1, d0
  0008E6  6700fa62             beq.w    loc_034A
  0008EA  04800000000a         subi.l   #$a, d0
  0008F0  6700fd1c             beq.w    loc_060E
  0008F4  5380                 subq.l   #$1, d0
  0008F6  6700fd16             beq.w    loc_060E
  0008FA  60ce                 bra.b    loc_08CA

loc_08FC:
  0008FC  4efa001e             jmp      loc_091C(pc)

loc_0900:
  000900  700c                 moveq    #$c, d0
  000902  6000f780             bra.w    loc_0084
  000906  4efa0014             jmp      loc_091C(pc)

loc_090A:
  00090A  0680fffffff3         addi.l   #$fffffff3, d0
  000910  6700f72c             beq.w    loc_003E
  000914  5380                 subq.l   #$1, d0
  000916  6700f726             beq.w    loc_003E
  00091A  60e4                 bra.b    loc_0900

loc_091C:
  00091C  4280                 clr.l    d0
  00091E  6000f764             bra.w    loc_0084

JT308:
  000922  4e56ffa2             link.w   a6, #$ffa2
  000926  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00092C  41edf130             lea.l    -$ed0(a5), a0
  000930  302df12e             move.w   -$ed2(a5), d0
  000934  c1fc019a             muls.w   #$19a, d0
  000938  d1c0                 adda.l   d0, a0
  00093A  2d680142ffca         move.l   $142(a0), -$36(a6)
  000940  2d680146ffce         move.l   $146(a0), -$32(a6)
  000946  3d68014affd2         move.w   $14a(a0), -$2e(a6)
  00094C  206efff4             movea.l  -$c(a6), a0
  000950  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000956  206efff4             movea.l  -$c(a6), a0
  00095A  2010                 move.l   (a0), d0
  00095C  4efa08e4             jmp      loc_1242(pc)

loc_0960:
  000960  206efff4             movea.l  -$c(a6), a0
  000964  2d680004ffe8         move.l   $4(a0), -$18(a6)
  00096A  206efff4             movea.l  -$c(a6), a0
  00096E  2d680008ffdc         move.l   $8(a0), -$24(a6)
  000974  206efff4             movea.l  -$c(a6), a0
  000978  20280010             move.l   $10(a0), d0
  00097C  4efa088e             jmp      loc_120C(pc)

loc_0980:
  000980  206efff4             movea.l  -$c(a6), a0
  000984  226efff4             movea.l  -$c(a6), a1
  000988  20680014             movea.l  $14(a0), a0
  00098C  d1e90018             adda.l   $18(a1), a0
  000990  2d48fff0             move.l   a0, -$10(a6)
  000994  206efff4             movea.l  -$c(a6), a0
  000998  0ca8000000010020     cmpi.l   #$1, $20(a0)
  0009A0  67000008             beq.w    loc_09AA
  0009A4  700c                 moveq    #$c, d0

loc_09A6:
  0009A6  4e5e                 unlk     a6
  0009A8  4e75                 rts

loc_09AA:
  0009AA  206efff4             movea.l  -$c(a6), a0
  0009AE  226efff4             movea.l  -$c(a6), a1
  0009B2  20680024             movea.l  $24(a0), a0
  0009B6  d1e90028             adda.l   $28(a1), a0
  0009BA  2d48ffec             move.l   a0, -$14(a6)

loc_09BE:
  0009BE  53aeffd8             subq.l   #$1, -$28(a6)
  0009C2  202effd8             move.l   -$28(a6), d0
  0009C6  5280                 addq.l   #$1, d0
  0009C8  4a80                 tst.l    d0
  0009CA  6700004c             beq.w    loc_0A18
  0009CE  206efff0             movea.l  -$10(a6), a0
  0009D2  226effec             movea.l  -$14(a6), a1
  0009D6  1410                 move.b   (a0), d2
  0009D8  b411                 cmp.b    (a1), d2
  0009DA  57c0                 seq.b    d0
  0009DC  4400                 neg.b    d0
  0009DE  4880                 ext.w    d0
  0009E0  48c0                 ext.l    d0
  0009E2  2200                 move.l   d0, d1
  0009E4  202effe8             move.l   -$18(a6), d0
  0009E8  2401                 move.l   d1, d2
  0009EA  222effdc             move.l   -$24(a6), d1
  0009EE  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0009F2  206efff4             movea.l  -$c(a6), a0
  0009F6  2028000c             move.l   $c(a0), d0
  0009FA  d1aeffdc             add.l    d0, -$24(a6)
  0009FE  206efff4             movea.l  -$c(a6), a0
  000A02  2028001c             move.l   $1c(a0), d0
  000A06  d1aefff0             add.l    d0, -$10(a6)
  000A0A  206efff4             movea.l  -$c(a6), a0
  000A0E  2028002c             move.l   $2c(a0), d0
  000A12  d1aeffec             add.l    d0, -$14(a6)
  000A16  60a6                 bra.b    loc_09BE

loc_0A18:
  000A18  4efa081a             jmp      loc_1234(pc)

loc_0A1C:
  000A1C  206efff4             movea.l  -$c(a6), a0
  000A20  226efff4             movea.l  -$c(a6), a1
  000A24  20290018             move.l   $18(a1), d0
  000A28  e588                 lsl.l    #$2, d0
  000A2A  20680014             movea.l  $14(a0), a0
  000A2E  d1c0                 adda.l   d0, a0
  000A30  2d48fff0             move.l   a0, -$10(a6)
  000A34  206efff4             movea.l  -$c(a6), a0
  000A38  20280020             move.l   $20(a0), d0
  000A3C  4efa0210             jmp      loc_0C4E(pc)

loc_0A40:
  000A40  206efff4             movea.l  -$c(a6), a0
  000A44  226efff4             movea.l  -$c(a6), a1
  000A48  20290028             move.l   $28(a1), d0
  000A4C  e588                 lsl.l    #$2, d0
  000A4E  20680024             movea.l  $24(a0), a0
  000A52  d1c0                 adda.l   d0, a0
  000A54  2d48ffec             move.l   a0, -$14(a6)

loc_0A58:
  000A58  53aeffd8             subq.l   #$1, -$28(a6)
  000A5C  202effd8             move.l   -$28(a6), d0
  000A60  5280                 addq.l   #$1, d0
  000A62  4a80                 tst.l    d0
  000A64  67000050             beq.w    loc_0AB6
  000A68  206efff0             movea.l  -$10(a6), a0
  000A6C  226effec             movea.l  -$14(a6), a1
  000A70  2410                 move.l   (a0), d2
  000A72  b491                 cmp.l    (a1), d2
  000A74  56c0                 sne.b    d0
  000A76  4400                 neg.b    d0
  000A78  4880                 ext.w    d0
  000A7A  48c0                 ext.l    d0
  000A7C  2200                 move.l   d0, d1
  000A7E  202effe8             move.l   -$18(a6), d0
  000A82  2401                 move.l   d1, d2
  000A84  222effdc             move.l   -$24(a6), d1
  000A88  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000A8C  206efff4             movea.l  -$c(a6), a0
  000A90  2028000c             move.l   $c(a0), d0
  000A94  d1aeffdc             add.l    d0, -$24(a6)
  000A98  206efff4             movea.l  -$c(a6), a0
  000A9C  2028001c             move.l   $1c(a0), d0
  000AA0  e588                 lsl.l    #$2, d0
  000AA2  d1aefff0             add.l    d0, -$10(a6)
  000AA6  206efff4             movea.l  -$c(a6), a0
  000AAA  2028002c             move.l   $2c(a0), d0
  000AAE  e588                 lsl.l    #$2, d0
  000AB0  d1aeffec             add.l    d0, -$14(a6)
  000AB4  60a2                 bra.b    loc_0A58

loc_0AB6:
  000AB6  4efa01b8             jmp      loc_0C70(pc)

loc_0ABA:
  000ABA  206efff4             movea.l  -$c(a6), a0
  000ABE  226efff4             movea.l  -$c(a6), a1
  000AC2  700a                 moveq    #$a, d0
  000AC4  22290028             move.l   $28(a1), d1
  000AC8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000ACC  20680024             movea.l  $24(a0), a0
  000AD0  d1c1                 adda.l   d1, a0
  000AD2  2d48ffec             move.l   a0, -$14(a6)

loc_0AD6:
  000AD6  53aeffd8             subq.l   #$1, -$28(a6)
  000ADA  202effd8             move.l   -$28(a6), d0
  000ADE  5280                 addq.l   #$1, d0
  000AE0  4a80                 tst.l    d0
  000AE2  670000e4             beq.w    loc_0BC8
  000AE6  206efff0             movea.l  -$10(a6), a0
  000AEA  226effec             movea.l  -$14(a6), a1
  000AEE  2d51ffa2             move.l   (a1), -$5e(a6)
  000AF2  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  000AF8  3d690008ffaa         move.w   $8(a1), -$56(a6)
  000AFE  486effca             pea.l    -$36(a6)
  000B02  486effa2             pea.l    -$5e(a6)
  000B06  4267                 clr.w    -(a7)
  000B08  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000B0A  2010                 move.l   (a0), d0
  000B0C  41eeffac             lea.l    -$54(a6), a0
  000B10  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000B14  2f08                 move.l   a0, -(a7)
  000B16  486effa2             pea.l    -$5e(a6)
  000B1A  3f3c000a             move.w   #$a, -(a7)
  000B1E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000B20  5ec0                 sgt.b    d0
  000B22  4400                 neg.b    d0
  000B24  4880                 ext.w    d0
  000B26  48c0                 ext.l    d0
  000B28  2d40ffd4             move.l   d0, -$2c(a6)
  000B2C  2e2effd4             move.l   -$2c(a6), d7
  000B30  6744                 beq.b    loc_0B76
  000B32  206efff0             movea.l  -$10(a6), a0
  000B36  226effec             movea.l  -$14(a6), a1
  000B3A  2d51ffa2             move.l   (a1), -$5e(a6)
  000B3E  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  000B44  3d690008ffaa         move.w   $8(a1), -$56(a6)
  000B4A  486effca             pea.l    -$36(a6)
  000B4E  486effa2             pea.l    -$5e(a6)
  000B52  3f3c0002             move.w   #$2, -(a7)
  000B56  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000B58  2010                 move.l   (a0), d0
  000B5A  41eeffac             lea.l    -$54(a6), a0
  000B5E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000B62  2f08                 move.l   a0, -(a7)
  000B64  486effa2             pea.l    -$5e(a6)
  000B68  3f3c000a             move.w   #$a, -(a7)
  000B6C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000B6E  6406                 bcc.b    loc_0B76
  000B70  103c0001             move.b   #$1, d0
  000B74  6002                 bra.b    loc_0B78

loc_0B76:
  000B76  4200                 clr.b    d0

loc_0B78:
  000B78  4880                 ext.w    d0
  000B7A  48c0                 ext.l    d0
  000B7C  2d40ffd4             move.l   d0, -$2c(a6)
  000B80  2e2effd4             move.l   -$2c(a6), d7
  000B84  57c2                 seq.b    d2
  000B86  4402                 neg.b    d2
  000B88  4882                 ext.w    d2
  000B8A  48c2                 ext.l    d2
  000B8C  202effe8             move.l   -$18(a6), d0
  000B90  222effdc             move.l   -$24(a6), d1
  000B94  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000B98  206efff4             movea.l  -$c(a6), a0
  000B9C  2028000c             move.l   $c(a0), d0
  000BA0  d1aeffdc             add.l    d0, -$24(a6)
  000BA4  206efff4             movea.l  -$c(a6), a0
  000BA8  2028001c             move.l   $1c(a0), d0
  000BAC  e588                 lsl.l    #$2, d0
  000BAE  d1aefff0             add.l    d0, -$10(a6)
  000BB2  206efff4             movea.l  -$c(a6), a0
  000BB6  700a                 moveq    #$a, d0
  000BB8  2228002c             move.l   $2c(a0), d1
  000BBC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000BC0  d3aeffec             add.l    d1, -$14(a6)
  000BC4  6000ff10             bra.w    loc_0AD6

loc_0BC8:
  000BC8  4efa00a6             jmp      loc_0C70(pc)

loc_0BCC:
  000BCC  206efff4             movea.l  -$c(a6), a0
  000BD0  2d680024ffec         move.l   $24(a0), -$14(a6)
  000BD6  206efff4             movea.l  -$c(a6), a0
  000BDA  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0BE0:
  000BE0  53aeffd8             subq.l   #$1, -$28(a6)
  000BE4  202effd8             move.l   -$28(a6), d0
  000BE8  5280                 addq.l   #$1, d0
  000BEA  4a80                 tst.l    d0
  000BEC  67000052             beq.w    loc_0C40
  000BF0  202effec             move.l   -$14(a6), d0
  000BF4  222effe0             move.l   -$20(a6), d1
  000BF8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000BFC  206efff0             movea.l  -$10(a6), a0
  000C00  b090                 cmp.l    (a0), d0
  000C02  56c0                 sne.b    d0
  000C04  4400                 neg.b    d0
  000C06  4880                 ext.w    d0
  000C08  48c0                 ext.l    d0
  000C0A  2400                 move.l   d0, d2
  000C0C  202effe8             move.l   -$18(a6), d0
  000C10  222effdc             move.l   -$24(a6), d1
  000C14  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000C18  206efff4             movea.l  -$c(a6), a0
  000C1C  2028000c             move.l   $c(a0), d0
  000C20  d1aeffdc             add.l    d0, -$24(a6)
  000C24  206efff4             movea.l  -$c(a6), a0
  000C28  2028001c             move.l   $1c(a0), d0
  000C2C  e588                 lsl.l    #$2, d0
  000C2E  d1aefff0             add.l    d0, -$10(a6)
  000C32  206efff4             movea.l  -$c(a6), a0
  000C36  2028002c             move.l   $2c(a0), d0
  000C3A  d1aeffe0             add.l    d0, -$20(a6)
  000C3E  60a0                 bra.b    loc_0BE0

loc_0C40:
  000C40  4efa002e             jmp      loc_0C70(pc)

loc_0C44:
  000C44  700c                 moveq    #$c, d0
  000C46  6000fd5e             bra.w    loc_09A6
  000C4A  4efa0024             jmp      loc_0C70(pc)

loc_0C4E:
  000C4E  0680fffffffe         addi.l   #$fffffffe, d0
  000C54  6700fdea             beq.w    loc_0A40
  000C58  5380                 subq.l   #$1, d0
  000C5A  6700fe5e             beq.w    loc_0ABA
  000C5E  04800000000a         subi.l   #$a, d0
  000C64  6700ff66             beq.w    loc_0BCC
  000C68  5380                 subq.l   #$1, d0
  000C6A  6700ff60             beq.w    loc_0BCC
  000C6E  60d4                 bra.b    loc_0C44

loc_0C70:
  000C70  4efa05c2             jmp      loc_1234(pc)

loc_0C74:
  000C74  206efff4             movea.l  -$c(a6), a0
  000C78  226efff4             movea.l  -$c(a6), a1
  000C7C  700a                 moveq    #$a, d0
  000C7E  22290018             move.l   $18(a1), d1
  000C82  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000C86  20680014             movea.l  $14(a0), a0
  000C8A  d1c1                 adda.l   d1, a0
  000C8C  2d48fff0             move.l   a0, -$10(a6)
  000C90  206efff4             movea.l  -$c(a6), a0
  000C94  20280020             move.l   $20(a0), d0
  000C98  4efa0288             jmp      loc_0F22(pc)

loc_0C9C:
  000C9C  206efff4             movea.l  -$c(a6), a0
  000CA0  226efff4             movea.l  -$c(a6), a1
  000CA4  20290028             move.l   $28(a1), d0
  000CA8  e588                 lsl.l    #$2, d0
  000CAA  20680024             movea.l  $24(a0), a0
  000CAE  d1c0                 adda.l   d0, a0
  000CB0  2d48ffec             move.l   a0, -$14(a6)

loc_0CB4:
  000CB4  53aeffd8             subq.l   #$1, -$28(a6)
  000CB8  202effd8             move.l   -$28(a6), d0
  000CBC  5280                 addq.l   #$1, d0
  000CBE  4a80                 tst.l    d0
  000CC0  670000e4             beq.w    loc_0DA6
  000CC4  206efff0             movea.l  -$10(a6), a0
  000CC8  2d50ffa2             move.l   (a0), -$5e(a6)
  000CCC  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  000CD2  3d680008ffaa         move.w   $8(a0), -$56(a6)
  000CD8  486effca             pea.l    -$36(a6)
  000CDC  486effa2             pea.l    -$5e(a6)
  000CE0  4267                 clr.w    -(a7)
  000CE2  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000CE4  206effec             movea.l  -$14(a6), a0
  000CE8  2010                 move.l   (a0), d0
  000CEA  41eeffac             lea.l    -$54(a6), a0
  000CEE  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000CF2  2f08                 move.l   a0, -(a7)
  000CF4  486effa2             pea.l    -$5e(a6)
  000CF8  3f3c000a             move.w   #$a, -(a7)
  000CFC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000CFE  55c0                 scs.b    d0
  000D00  4400                 neg.b    d0
  000D02  4880                 ext.w    d0
  000D04  48c0                 ext.l    d0
  000D06  2d40ffd4             move.l   d0, -$2c(a6)
  000D0A  2e2effd4             move.l   -$2c(a6), d7
  000D0E  6744                 beq.b    loc_0D54
  000D10  206efff0             movea.l  -$10(a6), a0
  000D14  2d50ffa2             move.l   (a0), -$5e(a6)
  000D18  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  000D1E  3d680008ffaa         move.w   $8(a0), -$56(a6)
  000D24  486effca             pea.l    -$36(a6)
  000D28  486effa2             pea.l    -$5e(a6)
  000D2C  3f3c0002             move.w   #$2, -(a7)
  000D30  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000D32  206effec             movea.l  -$14(a6), a0
  000D36  2010                 move.l   (a0), d0
  000D38  41eeffac             lea.l    -$54(a6), a0
  000D3C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000D40  2f08                 move.l   a0, -(a7)
  000D42  486effa2             pea.l    -$5e(a6)
  000D46  3f3c000a             move.w   #$a, -(a7)
  000D4A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000D4C  6f06                 ble.b    loc_0D54
  000D4E  103c0001             move.b   #$1, d0
  000D52  6002                 bra.b    loc_0D56

loc_0D54:
  000D54  4200                 clr.b    d0

loc_0D56:
  000D56  4880                 ext.w    d0
  000D58  48c0                 ext.l    d0
  000D5A  2d40ffd4             move.l   d0, -$2c(a6)
  000D5E  2e2effd4             move.l   -$2c(a6), d7
  000D62  57c2                 seq.b    d2
  000D64  4402                 neg.b    d2
  000D66  4882                 ext.w    d2
  000D68  48c2                 ext.l    d2
  000D6A  202effe8             move.l   -$18(a6), d0
  000D6E  222effdc             move.l   -$24(a6), d1
  000D72  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000D76  206efff4             movea.l  -$c(a6), a0
  000D7A  2028000c             move.l   $c(a0), d0
  000D7E  d1aeffdc             add.l    d0, -$24(a6)
  000D82  206efff4             movea.l  -$c(a6), a0
  000D86  700a                 moveq    #$a, d0
  000D88  2228001c             move.l   $1c(a0), d1
  000D8C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000D90  d3aefff0             add.l    d1, -$10(a6)
  000D94  206efff4             movea.l  -$c(a6), a0
  000D98  2028002c             move.l   $2c(a0), d0
  000D9C  e588                 lsl.l    #$2, d0
  000D9E  d1aeffec             add.l    d0, -$14(a6)
  000DA2  6000ff10             bra.w    loc_0CB4

loc_0DA6:
  000DA6  4efa019c             jmp      loc_0F44(pc)

loc_0DAA:
  000DAA  206efff4             movea.l  -$c(a6), a0
  000DAE  226efff4             movea.l  -$c(a6), a1
  000DB2  700a                 moveq    #$a, d0
  000DB4  22290028             move.l   $28(a1), d1
  000DB8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000DBC  20680024             movea.l  $24(a0), a0
  000DC0  d1c1                 adda.l   d1, a0
  000DC2  2d48ffec             move.l   a0, -$14(a6)

loc_0DC6:
  000DC6  53aeffd8             subq.l   #$1, -$28(a6)
  000DCA  202effd8             move.l   -$28(a6), d0
  000DCE  5280                 addq.l   #$1, d0
  000DD0  4a80                 tst.l    d0
  000DD2  670000b2             beq.w    loc_0E86
  000DD6  defcffd8             adda.w   #$ffd8, a7
  000DDA  486effa2             pea.l    -$5e(a6)
  000DDE  defcfff6             adda.w   #$fff6, a7
  000DE2  206efff0             movea.l  -$10(a6), a0
  000DE6  226effec             movea.l  -$14(a6), a1
  000DEA  2d50ff7a             move.l   (a0), -$86(a6)
  000DEE  2d680004ff7e         move.l   $4(a0), -$82(a6)
  000DF4  3d680008ff82         move.w   $8(a0), -$7e(a6)
  000DFA  4851                 pea.l    (a1)
  000DFC  486eff7a             pea.l    -$86(a6)
  000E00  3f3c0002             move.w   #$2, -(a7)
  000E04  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000E06  2d6eff7aff6c         move.l   -$86(a6), -$94(a6)
  000E0C  2d6eff7eff70         move.l   -$82(a6), -$90(a6)
  000E12  3d6eff82ff74         move.w   -$7e(a6), -$8c(a6)
  000E18  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  000E1C  defc0036             adda.w   #$36, a7
  000E20  486effca             pea.l    -$36(a6)
  000E24  486effa2             pea.l    -$5e(a6)
  000E28  3f3c000a             move.w   #$a, -(a7)
  000E2C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000E2E  55c0                 scs.b    d0
  000E30  4400                 neg.b    d0
  000E32  4880                 ext.w    d0
  000E34  48c0                 ext.l    d0
  000E36  2d40ffd4             move.l   d0, -$2c(a6)
  000E3A  2e2effd4             move.l   -$2c(a6), d7
  000E3E  57c2                 seq.b    d2
  000E40  4402                 neg.b    d2
  000E42  4882                 ext.w    d2
  000E44  48c2                 ext.l    d2
  000E46  202effe8             move.l   -$18(a6), d0
  000E4A  222effdc             move.l   -$24(a6), d1
  000E4E  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000E52  206efff4             movea.l  -$c(a6), a0
  000E56  2028000c             move.l   $c(a0), d0
  000E5A  d1aeffdc             add.l    d0, -$24(a6)
  000E5E  206efff4             movea.l  -$c(a6), a0
  000E62  700a                 moveq    #$a, d0
  000E64  2228001c             move.l   $1c(a0), d1
  000E68  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000E6C  d3aefff0             add.l    d1, -$10(a6)
  000E70  206efff4             movea.l  -$c(a6), a0
  000E74  700a                 moveq    #$a, d0
  000E76  2228002c             move.l   $2c(a0), d1
  000E7A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000E7E  d3aeffec             add.l    d1, -$14(a6)
  000E82  6000ff42             bra.w    loc_0DC6

loc_0E86:
  000E86  4efa00bc             jmp      loc_0F44(pc)

loc_0E8A:
  000E8A  206efff4             movea.l  -$c(a6), a0
  000E8E  2d680024ffec         move.l   $24(a0), -$14(a6)
  000E94  206efff4             movea.l  -$c(a6), a0
  000E98  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0E9E:
  000E9E  53aeffd8             subq.l   #$1, -$28(a6)
  000EA2  202effd8             move.l   -$28(a6), d0
  000EA6  5280                 addq.l   #$1, d0
  000EA8  4a80                 tst.l    d0
  000EAA  67000068             beq.w    loc_0F14
  000EAE  202effec             move.l   -$14(a6), d0
  000EB2  222effe0             move.l   -$20(a6), d1
  000EB6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000EBA  206efff0             movea.l  -$10(a6), a0
  000EBE  2248                 movea.l  a0, a1
  000EC0  41eeffa2             lea.l    -$5e(a6), a0
  000EC4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000EC8  2f08                 move.l   a0, -(a7)
  000ECA  4851                 pea.l    (a1)
  000ECC  3f3c0008             move.w   #$8, -(a7)
  000ED0  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000ED2  56c0                 sne.b    d0
  000ED4  4400                 neg.b    d0
  000ED6  4880                 ext.w    d0
  000ED8  48c0                 ext.l    d0
  000EDA  2400                 move.l   d0, d2
  000EDC  202effe8             move.l   -$18(a6), d0
  000EE0  222effdc             move.l   -$24(a6), d1
  000EE4  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000EE8  206efff4             movea.l  -$c(a6), a0
  000EEC  2028000c             move.l   $c(a0), d0
  000EF0  d1aeffdc             add.l    d0, -$24(a6)
  000EF4  206efff4             movea.l  -$c(a6), a0
  000EF8  700a                 moveq    #$a, d0
  000EFA  2228001c             move.l   $1c(a0), d1
  000EFE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F02  d3aefff0             add.l    d1, -$10(a6)
  000F06  206efff4             movea.l  -$c(a6), a0
  000F0A  2028002c             move.l   $2c(a0), d0
  000F0E  d1aeffe0             add.l    d0, -$20(a6)
  000F12  608a                 bra.b    loc_0E9E

loc_0F14:
  000F14  4efa002e             jmp      loc_0F44(pc)

loc_0F18:
  000F18  700c                 moveq    #$c, d0
  000F1A  6000fa8a             bra.w    loc_09A6
  000F1E  4efa0024             jmp      loc_0F44(pc)

loc_0F22:
  000F22  0680fffffffe         addi.l   #$fffffffe, d0
  000F28  6700fd72             beq.w    loc_0C9C
  000F2C  5380                 subq.l   #$1, d0
  000F2E  6700fe7a             beq.w    loc_0DAA
  000F32  04800000000a         subi.l   #$a, d0
  000F38  6700ff50             beq.w    loc_0E8A
  000F3C  5380                 subq.l   #$1, d0
  000F3E  6700ff4a             beq.w    loc_0E8A
  000F42  60d4                 bra.b    loc_0F18

loc_0F44:
  000F44  4efa02ee             jmp      loc_1234(pc)

loc_0F48:
  000F48  206efff4             movea.l  -$c(a6), a0
  000F4C  2d680014fff0         move.l   $14(a0), -$10(a6)
  000F52  206efff4             movea.l  -$c(a6), a0
  000F56  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000F5C  206efff4             movea.l  -$c(a6), a0
  000F60  20280020             move.l   $20(a0), d0
  000F64  4efa0276             jmp      loc_11DC(pc)

loc_0F68:
  000F68  206efff4             movea.l  -$c(a6), a0
  000F6C  226efff4             movea.l  -$c(a6), a1
  000F70  20290028             move.l   $28(a1), d0
  000F74  e588                 lsl.l    #$2, d0
  000F76  20680024             movea.l  $24(a0), a0
  000F7A  d1c0                 adda.l   d0, a0
  000F7C  2d48ffec             move.l   a0, -$14(a6)

loc_0F80:
  000F80  53aeffd8             subq.l   #$1, -$28(a6)
  000F84  202effd8             move.l   -$28(a6), d0
  000F88  5280                 addq.l   #$1, d0
  000F8A  4a80                 tst.l    d0
  000F8C  67000052             beq.w    loc_0FE0
  000F90  202efff0             move.l   -$10(a6), d0
  000F94  222effe4             move.l   -$1c(a6), d1
  000F98  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000F9C  206effec             movea.l  -$14(a6), a0
  000FA0  b090                 cmp.l    (a0), d0
  000FA2  56c0                 sne.b    d0
  000FA4  4400                 neg.b    d0
  000FA6  4880                 ext.w    d0
  000FA8  48c0                 ext.l    d0
  000FAA  2400                 move.l   d0, d2
  000FAC  202effe8             move.l   -$18(a6), d0
  000FB0  222effdc             move.l   -$24(a6), d1
  000FB4  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000FB8  206efff4             movea.l  -$c(a6), a0
  000FBC  2028000c             move.l   $c(a0), d0
  000FC0  d1aeffdc             add.l    d0, -$24(a6)
  000FC4  206efff4             movea.l  -$c(a6), a0
  000FC8  2028001c             move.l   $1c(a0), d0
  000FCC  d1aeffe4             add.l    d0, -$1c(a6)
  000FD0  206efff4             movea.l  -$c(a6), a0
  000FD4  2028002c             move.l   $2c(a0), d0
  000FD8  e588                 lsl.l    #$2, d0
  000FDA  d1aeffec             add.l    d0, -$14(a6)
  000FDE  60a0                 bra.b    loc_0F80

loc_0FE0:
  000FE0  4efa021c             jmp      loc_11FE(pc)

loc_0FE4:
  000FE4  206efff4             movea.l  -$c(a6), a0
  000FE8  226efff4             movea.l  -$c(a6), a1
  000FEC  700a                 moveq    #$a, d0
  000FEE  22290028             move.l   $28(a1), d1
  000FF2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000FF6  20680024             movea.l  $24(a0), a0
  000FFA  d1c1                 adda.l   d1, a0
  000FFC  2d48ffec             move.l   a0, -$14(a6)

loc_1000:
  001000  53aeffd8             subq.l   #$1, -$28(a6)
  001004  202effd8             move.l   -$28(a6), d0
  001008  5280                 addq.l   #$1, d0
  00100A  4a80                 tst.l    d0
  00100C  67000068             beq.w    loc_1076
  001010  202efff0             move.l   -$10(a6), d0
  001014  222effe4             move.l   -$1c(a6), d1
  001018  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00101C  206effec             movea.l  -$14(a6), a0
  001020  2248                 movea.l  a0, a1
  001022  41eeffa2             lea.l    -$5e(a6), a0
  001026  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00102A  2f08                 move.l   a0, -(a7)
  00102C  4851                 pea.l    (a1)
  00102E  3f3c0008             move.w   #$8, -(a7)
  001032  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  001034  56c0                 sne.b    d0
  001036  4400                 neg.b    d0
  001038  4880                 ext.w    d0
  00103A  48c0                 ext.l    d0
  00103C  2400                 move.l   d0, d2
  00103E  202effe8             move.l   -$18(a6), d0
  001042  222effdc             move.l   -$24(a6), d1
  001046  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00104A  206efff4             movea.l  -$c(a6), a0
  00104E  2028000c             move.l   $c(a0), d0
  001052  d1aeffdc             add.l    d0, -$24(a6)
  001056  206efff4             movea.l  -$c(a6), a0
  00105A  2028001c             move.l   $1c(a0), d0
  00105E  d1aeffe4             add.l    d0, -$1c(a6)
  001062  206efff4             movea.l  -$c(a6), a0
  001066  700a                 moveq    #$a, d0
  001068  2228002c             move.l   $2c(a0), d1
  00106C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001070  d3aeffec             add.l    d1, -$14(a6)
  001074  608a                 bra.b    loc_1000

loc_1076:
  001076  4efa0186             jmp      loc_11FE(pc)

loc_107A:
  00107A  206efff4             movea.l  -$c(a6), a0
  00107E  2d680024ffec         move.l   $24(a0), -$14(a6)
  001084  206efff4             movea.l  -$c(a6), a0
  001088  2d680028ffe0         move.l   $28(a0), -$20(a6)
  00108E  206efff0             movea.l  -$10(a6), a0
  001092  226efff0             movea.l  -$10(a6), a1
  001096  3028000a             move.w   $a(a0), d0
  00109A  c1e9000c             muls.w   $c(a1), d0
  00109E  b0aeffd8             cmp.l    -$28(a6), d0
  0010A2  660000bc             bne.w    loc_1160
  0010A6  2e2effe4             move.l   -$1c(a6), d7
  0010AA  6604                 bne.b    loc_10B0
  0010AC  2e2effe0             move.l   -$20(a6), d7

loc_10B0:
  0010B0  6604                 bne.b    loc_10B6
  0010B2  2e2effdc             move.l   -$24(a6), d7

loc_10B6:
  0010B6  660c                 bne.b    loc_10C4
  0010B8  206efff4             movea.l  -$c(a6), a0
  0010BC  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_10C4:
  0010C4  660c                 bne.b    loc_10D2
  0010C6  206efff4             movea.l  -$c(a6), a0
  0010CA  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_10D2:
  0010D2  660c                 bne.b    loc_10E0
  0010D4  206efff4             movea.l  -$c(a6), a0
  0010D8  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_10E0:
  0010E0  6600007e             bne.w    loc_1160
  0010E4  206efff0             movea.l  -$10(a6), a0
  0010E8  30280004             move.w   $4(a0), d0
  0010EC  48c0                 ext.l    d0
  0010EE  2d40ffd4             move.l   d0, -$2c(a6)
  0010F2  202effd4             move.l   -$2c(a6), d0
  0010F6  e280                 asr.l    #$1, d0
  0010F8  2d40ffd4             move.l   d0, -$2c(a6)
  0010FC  206efff0             movea.l  -$10(a6), a0
  001100  3028000a             move.w   $a(a0), d0
  001104  48c0                 ext.l    d0
  001106  222effd4             move.l   -$2c(a6), d1
  00110A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00110E  2d41ffd4             move.l   d1, -$2c(a6)
  001112  06ae0000000efff0     addi.l   #$e, -$10(a6)
  00111A  06ae0000000effec     addi.l   #$e, -$14(a6)
  001122  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_112A:
  00112A  53aeffd4             subq.l   #$1, -$2c(a6)
  00112E  202effd4             move.l   -$2c(a6), d0
  001132  5280                 addq.l   #$1, d0
  001134  4a80                 tst.l    d0
  001136  67000024             beq.w    loc_115C
  00113A  206efff0             movea.l  -$10(a6), a0
  00113E  226effec             movea.l  -$14(a6), a1
  001142  3011                 move.w   (a1), d0
  001144  3210                 move.w   (a0), d1
  001146  b141                 eor.w    d0, d1
  001148  206effe8             movea.l  -$18(a6), a0
  00114C  3081                 move.w   d1, (a0)
  00114E  54aefff0             addq.l   #$2, -$10(a6)
  001152  54aeffec             addq.l   #$2, -$14(a6)
  001156  54aeffe8             addq.l   #$2, -$18(a6)
  00115A  60ce                 bra.b    loc_112A

loc_115C:
  00115C  4efa00a0             jmp      loc_11FE(pc)

loc_1160:
  001160  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_1164:
  001164  53aeffd8             subq.l   #$1, -$28(a6)
  001168  202effd8             move.l   -$28(a6), d0
  00116C  5280                 addq.l   #$1, d0
  00116E  4a80                 tst.l    d0
  001170  6700005c             beq.w    loc_11CE
  001174  202effec             move.l   -$14(a6), d0
  001178  222effe0             move.l   -$20(a6), d1
  00117C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001180  2f00                 move.l   d0, -(a7)
  001182  202efff0             move.l   -$10(a6), d0
  001186  222effe4             move.l   -$1c(a6), d1
  00118A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00118E  221f                 move.l   (a7)+, d1
  001190  b280                 cmp.l    d0, d1
  001192  56c0                 sne.b    d0
  001194  4400                 neg.b    d0
  001196  4880                 ext.w    d0
  001198  48c0                 ext.l    d0
  00119A  2400                 move.l   d0, d2
  00119C  202effe8             move.l   -$18(a6), d0
  0011A0  222effdc             move.l   -$24(a6), d1
  0011A4  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0011A8  206efff4             movea.l  -$c(a6), a0
  0011AC  2028000c             move.l   $c(a0), d0
  0011B0  d1aeffdc             add.l    d0, -$24(a6)
  0011B4  206efff4             movea.l  -$c(a6), a0
  0011B8  2028001c             move.l   $1c(a0), d0
  0011BC  d1aeffe4             add.l    d0, -$1c(a6)
  0011C0  206efff4             movea.l  -$c(a6), a0
  0011C4  2028002c             move.l   $2c(a0), d0
  0011C8  d1aeffe0             add.l    d0, -$20(a6)
  0011CC  6096                 bra.b    loc_1164

loc_11CE:
  0011CE  4efa002e             jmp      loc_11FE(pc)

loc_11D2:
  0011D2  700c                 moveq    #$c, d0
  0011D4  6000f7d0             bra.w    loc_09A6
  0011D8  4efa0024             jmp      loc_11FE(pc)

loc_11DC:
  0011DC  0680fffffffe         addi.l   #$fffffffe, d0
  0011E2  6700fd84             beq.w    loc_0F68
  0011E6  5380                 subq.l   #$1, d0
  0011E8  6700fdfa             beq.w    loc_0FE4
  0011EC  04800000000a         subi.l   #$a, d0
  0011F2  6700fe86             beq.w    loc_107A
  0011F6  5380                 subq.l   #$1, d0
  0011F8  6700fe80             beq.w    loc_107A
  0011FC  60d4                 bra.b    loc_11D2

loc_11FE:
  0011FE  4efa0034             jmp      loc_1234(pc)

loc_1202:
  001202  700c                 moveq    #$c, d0
  001204  6000f7a0             bra.w    loc_09A6
  001208  4efa002a             jmp      loc_1234(pc)

loc_120C:
  00120C  0680ffffffff         addi.l   #$ffffffff, d0
  001212  6700f76c             beq.w    loc_0980
  001216  5380                 subq.l   #$1, d0
  001218  6700f802             beq.w    loc_0A1C
  00121C  5380                 subq.l   #$1, d0
  00121E  6700fa54             beq.w    loc_0C74
  001222  04800000000a         subi.l   #$a, d0
  001228  6700fd1e             beq.w    loc_0F48
  00122C  5380                 subq.l   #$1, d0
  00122E  6700fd18             beq.w    loc_0F48
  001232  60ce                 bra.b    loc_1202

loc_1234:
  001234  4efa001e             jmp      loc_1254(pc)

loc_1238:
  001238  700c                 moveq    #$c, d0
  00123A  6000f76a             bra.w    loc_09A6
  00123E  4efa0014             jmp      loc_1254(pc)

loc_1242:
  001242  0680fffffff3         addi.l   #$fffffff3, d0
  001248  6700f716             beq.w    loc_0960
  00124C  5380                 subq.l   #$1, d0
  00124E  6700f710             beq.w    loc_0960
  001252  60e4                 bra.b    loc_1238

loc_1254:
  001254  4280                 clr.l    d0
  001256  6000f74e             bra.w    loc_09A6
