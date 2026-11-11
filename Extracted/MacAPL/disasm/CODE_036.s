; CODE 36  (2074 bytes; first jump-table entry at A5+$09D8, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT311:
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
  00003A  4efa07c6             jmp      loc_0802(pc)

loc_003E:
  00003E  206efff4             movea.l  -$c(a6), a0
  000042  2d680004ffe8         move.l   $4(a0), -$18(a6)
  000048  206efff4             movea.l  -$c(a6), a0
  00004C  2d680008ffdc         move.l   $8(a0), -$24(a6)
  000052  206efff4             movea.l  -$c(a6), a0
  000056  20280010             move.l   $10(a0), d0
  00005A  4efa0770             jmp      loc_07CC(pc)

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
  0000A8  55c0                 scs.b    d0
  0000AA  4400                 neg.b    d0
  0000AC  4880                 ext.w    d0
  0000AE  48c0                 ext.l    d0
  0000B0  2200                 move.l   d0, d1
  0000B2  202effe8             move.l   -$18(a6), d0
  0000B6  2401                 move.l   d1, d2
  0000B8  222effdc             move.l   -$24(a6), d1
  0000BC  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0000C0  4efa0732             jmp      loc_07F4(pc)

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
  0000E4  4efa01b4             jmp      loc_029A(pc)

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
  00011C  5dc0                 slt.b    d0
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
  00015E  4efa015c             jmp      loc_02BC(pc)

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
  00018A  67000088             beq.w    loc_0214
  00018E  206efff0             movea.l  -$10(a6), a0
  000192  226effec             movea.l  -$14(a6), a1
  000196  2d51ffa2             move.l   (a1), -$5e(a6)
  00019A  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  0001A0  3d690008ffaa         move.w   $8(a1), -$56(a6)
  0001A6  486effca             pea.l    -$36(a6)
  0001AA  486effa2             pea.l    -$5e(a6)
  0001AE  4267                 clr.w    -(a7)
  0001B0  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0001B2  2010                 move.l   (a0), d0
  0001B4  41eeffac             lea.l    -$54(a6), a0
  0001B8  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0001BC  2f08                 move.l   a0, -(a7)
  0001BE  486effa2             pea.l    -$5e(a6)
  0001C2  3f3c000a             move.w   #$a, -(a7)
  0001C6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0001C8  5ec0                 sgt.b    d0
  0001CA  4400                 neg.b    d0
  0001CC  4880                 ext.w    d0
  0001CE  48c0                 ext.l    d0
  0001D0  2d40ffd4             move.l   d0, -$2c(a6)
  0001D4  202effe8             move.l   -$18(a6), d0
  0001D8  222effdc             move.l   -$24(a6), d1
  0001DC  242effd4             move.l   -$2c(a6), d2
  0001E0  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0001E4  206efff4             movea.l  -$c(a6), a0
  0001E8  2028000c             move.l   $c(a0), d0
  0001EC  d1aeffdc             add.l    d0, -$24(a6)
  0001F0  206efff4             movea.l  -$c(a6), a0
  0001F4  2028001c             move.l   $1c(a0), d0
  0001F8  e588                 lsl.l    #$2, d0
  0001FA  d1aefff0             add.l    d0, -$10(a6)
  0001FE  206efff4             movea.l  -$c(a6), a0
  000202  700a                 moveq    #$a, d0
  000204  2228002c             move.l   $2c(a0), d1
  000208  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00020C  d3aeffec             add.l    d1, -$14(a6)
  000210  6000ff6c             bra.w    loc_017E

loc_0214:
  000214  4efa00a6             jmp      loc_02BC(pc)

loc_0218:
  000218  206efff4             movea.l  -$c(a6), a0
  00021C  2d680024ffec         move.l   $24(a0), -$14(a6)
  000222  206efff4             movea.l  -$c(a6), a0
  000226  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_022C:
  00022C  53aeffd8             subq.l   #$1, -$28(a6)
  000230  202effd8             move.l   -$28(a6), d0
  000234  5280                 addq.l   #$1, d0
  000236  4a80                 tst.l    d0
  000238  67000052             beq.w    loc_028C
  00023C  202effec             move.l   -$14(a6), d0
  000240  222effe0             move.l   -$20(a6), d1
  000244  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000248  206efff0             movea.l  -$10(a6), a0
  00024C  b090                 cmp.l    (a0), d0
  00024E  5ec0                 sgt.b    d0
  000250  4400                 neg.b    d0
  000252  4880                 ext.w    d0
  000254  48c0                 ext.l    d0
  000256  2400                 move.l   d0, d2
  000258  202effe8             move.l   -$18(a6), d0
  00025C  222effdc             move.l   -$24(a6), d1
  000260  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000264  206efff4             movea.l  -$c(a6), a0
  000268  2028000c             move.l   $c(a0), d0
  00026C  d1aeffdc             add.l    d0, -$24(a6)
  000270  206efff4             movea.l  -$c(a6), a0
  000274  2028001c             move.l   $1c(a0), d0
  000278  e588                 lsl.l    #$2, d0
  00027A  d1aefff0             add.l    d0, -$10(a6)
  00027E  206efff4             movea.l  -$c(a6), a0
  000282  2028002c             move.l   $2c(a0), d0
  000286  d1aeffe0             add.l    d0, -$20(a6)
  00028A  60a0                 bra.b    loc_022C

loc_028C:
  00028C  4efa002e             jmp      loc_02BC(pc)

loc_0290:
  000290  700c                 moveq    #$c, d0
  000292  6000fdf0             bra.w    loc_0084
  000296  4efa0024             jmp      loc_02BC(pc)

loc_029A:
  00029A  0680fffffffe         addi.l   #$fffffffe, d0
  0002A0  6700fe46             beq.w    loc_00E8
  0002A4  5380                 subq.l   #$1, d0
  0002A6  6700feba             beq.w    loc_0162
  0002AA  04800000000a         subi.l   #$a, d0
  0002B0  6700ff66             beq.w    loc_0218
  0002B4  5380                 subq.l   #$1, d0
  0002B6  6700ff60             beq.w    loc_0218
  0002BA  60d4                 bra.b    loc_0290

loc_02BC:
  0002BC  4efa0536             jmp      loc_07F4(pc)

loc_02C0:
  0002C0  206efff4             movea.l  -$c(a6), a0
  0002C4  226efff4             movea.l  -$c(a6), a1
  0002C8  700a                 moveq    #$a, d0
  0002CA  22290018             move.l   $18(a1), d1
  0002CE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002D2  20680014             movea.l  $14(a0), a0
  0002D6  d1c1                 adda.l   d1, a0
  0002D8  2d48fff0             move.l   a0, -$10(a6)
  0002DC  206efff4             movea.l  -$c(a6), a0
  0002E0  20280020             move.l   $20(a0), d0
  0002E4  4efa01fc             jmp      loc_04E2(pc)

loc_02E8:
  0002E8  206efff4             movea.l  -$c(a6), a0
  0002EC  226efff4             movea.l  -$c(a6), a1
  0002F0  20290028             move.l   $28(a1), d0
  0002F4  e588                 lsl.l    #$2, d0
  0002F6  20680024             movea.l  $24(a0), a0
  0002FA  d1c0                 adda.l   d0, a0
  0002FC  2d48ffec             move.l   a0, -$14(a6)

loc_0300:
  000300  53aeffd8             subq.l   #$1, -$28(a6)
  000304  202effd8             move.l   -$28(a6), d0
  000308  5280                 addq.l   #$1, d0
  00030A  4a80                 tst.l    d0
  00030C  67000088             beq.w    loc_0396
  000310  206efff0             movea.l  -$10(a6), a0
  000314  2d50ffa2             move.l   (a0), -$5e(a6)
  000318  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  00031E  3d680008ffaa         move.w   $8(a0), -$56(a6)
  000324  486effca             pea.l    -$36(a6)
  000328  486effa2             pea.l    -$5e(a6)
  00032C  4267                 clr.w    -(a7)
  00032E  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000330  206effec             movea.l  -$14(a6), a0
  000334  2010                 move.l   (a0), d0
  000336  41eeffac             lea.l    -$54(a6), a0
  00033A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00033E  2f08                 move.l   a0, -(a7)
  000340  486effa2             pea.l    -$5e(a6)
  000344  3f3c000a             move.w   #$a, -(a7)
  000348  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00034A  55c0                 scs.b    d0
  00034C  4400                 neg.b    d0
  00034E  4880                 ext.w    d0
  000350  48c0                 ext.l    d0
  000352  2d40ffd4             move.l   d0, -$2c(a6)
  000356  202effe8             move.l   -$18(a6), d0
  00035A  222effdc             move.l   -$24(a6), d1
  00035E  242effd4             move.l   -$2c(a6), d2
  000362  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000366  206efff4             movea.l  -$c(a6), a0
  00036A  2028000c             move.l   $c(a0), d0
  00036E  d1aeffdc             add.l    d0, -$24(a6)
  000372  206efff4             movea.l  -$c(a6), a0
  000376  700a                 moveq    #$a, d0
  000378  2228001c             move.l   $1c(a0), d1
  00037C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000380  d3aefff0             add.l    d1, -$10(a6)
  000384  206efff4             movea.l  -$c(a6), a0
  000388  2028002c             move.l   $2c(a0), d0
  00038C  e588                 lsl.l    #$2, d0
  00038E  d1aeffec             add.l    d0, -$14(a6)
  000392  6000ff6c             bra.w    loc_0300

loc_0396:
  000396  4efa016c             jmp      loc_0504(pc)

loc_039A:
  00039A  206efff4             movea.l  -$c(a6), a0
  00039E  226efff4             movea.l  -$c(a6), a1
  0003A2  700a                 moveq    #$a, d0
  0003A4  22290028             move.l   $28(a1), d1
  0003A8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003AC  20680024             movea.l  $24(a0), a0
  0003B0  d1c1                 adda.l   d1, a0
  0003B2  2d48ffec             move.l   a0, -$14(a6)

loc_03B6:
  0003B6  53aeffd8             subq.l   #$1, -$28(a6)
  0003BA  202effd8             move.l   -$28(a6), d0
  0003BE  5280                 addq.l   #$1, d0
  0003C0  4a80                 tst.l    d0
  0003C2  67000082             beq.w    loc_0446
  0003C6  206efff0             movea.l  -$10(a6), a0
  0003CA  226effec             movea.l  -$14(a6), a1
  0003CE  2d51ffa2             move.l   (a1), -$5e(a6)
  0003D2  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  0003D8  3d690008ffaa         move.w   $8(a1), -$56(a6)
  0003DE  486effca             pea.l    -$36(a6)
  0003E2  486effa2             pea.l    -$5e(a6)
  0003E6  4267                 clr.w    -(a7)
  0003E8  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0003EA  486effa2             pea.l    -$5e(a6)
  0003EE  4850                 pea.l    (a0)
  0003F0  3f3c000a             move.w   #$a, -(a7)
  0003F4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003F6  55c0                 scs.b    d0
  0003F8  4400                 neg.b    d0
  0003FA  4880                 ext.w    d0
  0003FC  48c0                 ext.l    d0
  0003FE  2d40ffd4             move.l   d0, -$2c(a6)
  000402  202effe8             move.l   -$18(a6), d0
  000406  222effdc             move.l   -$24(a6), d1
  00040A  242effd4             move.l   -$2c(a6), d2
  00040E  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000412  206efff4             movea.l  -$c(a6), a0
  000416  2028000c             move.l   $c(a0), d0
  00041A  d1aeffdc             add.l    d0, -$24(a6)
  00041E  206efff4             movea.l  -$c(a6), a0
  000422  700a                 moveq    #$a, d0
  000424  2228001c             move.l   $1c(a0), d1
  000428  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00042C  d3aefff0             add.l    d1, -$10(a6)
  000430  206efff4             movea.l  -$c(a6), a0
  000434  700a                 moveq    #$a, d0
  000436  2228002c             move.l   $2c(a0), d1
  00043A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00043E  d3aeffec             add.l    d1, -$14(a6)
  000442  6000ff72             bra.w    loc_03B6

loc_0446:
  000446  4efa00bc             jmp      loc_0504(pc)

loc_044A:
  00044A  206efff4             movea.l  -$c(a6), a0
  00044E  2d680024ffec         move.l   $24(a0), -$14(a6)
  000454  206efff4             movea.l  -$c(a6), a0
  000458  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_045E:
  00045E  53aeffd8             subq.l   #$1, -$28(a6)
  000462  202effd8             move.l   -$28(a6), d0
  000466  5280                 addq.l   #$1, d0
  000468  4a80                 tst.l    d0
  00046A  67000068             beq.w    loc_04D4
  00046E  202effec             move.l   -$14(a6), d0
  000472  222effe0             move.l   -$20(a6), d1
  000476  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00047A  206efff0             movea.l  -$10(a6), a0
  00047E  2248                 movea.l  a0, a1
  000480  41eeffa2             lea.l    -$5e(a6), a0
  000484  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000488  2f08                 move.l   a0, -(a7)
  00048A  4851                 pea.l    (a1)
  00048C  3f3c000a             move.w   #$a, -(a7)
  000490  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000492  55c0                 scs.b    d0
  000494  4400                 neg.b    d0
  000496  4880                 ext.w    d0
  000498  48c0                 ext.l    d0
  00049A  2400                 move.l   d0, d2
  00049C  202effe8             move.l   -$18(a6), d0
  0004A0  222effdc             move.l   -$24(a6), d1
  0004A4  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0004A8  206efff4             movea.l  -$c(a6), a0
  0004AC  2028000c             move.l   $c(a0), d0
  0004B0  d1aeffdc             add.l    d0, -$24(a6)
  0004B4  206efff4             movea.l  -$c(a6), a0
  0004B8  700a                 moveq    #$a, d0
  0004BA  2228001c             move.l   $1c(a0), d1
  0004BE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004C2  d3aefff0             add.l    d1, -$10(a6)
  0004C6  206efff4             movea.l  -$c(a6), a0
  0004CA  2028002c             move.l   $2c(a0), d0
  0004CE  d1aeffe0             add.l    d0, -$20(a6)
  0004D2  608a                 bra.b    loc_045E

loc_04D4:
  0004D4  4efa002e             jmp      loc_0504(pc)

loc_04D8:
  0004D8  700c                 moveq    #$c, d0
  0004DA  6000fba8             bra.w    loc_0084
  0004DE  4efa0024             jmp      loc_0504(pc)

loc_04E2:
  0004E2  0680fffffffe         addi.l   #$fffffffe, d0
  0004E8  6700fdfe             beq.w    loc_02E8
  0004EC  5380                 subq.l   #$1, d0
  0004EE  6700feaa             beq.w    loc_039A
  0004F2  04800000000a         subi.l   #$a, d0
  0004F8  6700ff50             beq.w    loc_044A
  0004FC  5380                 subq.l   #$1, d0
  0004FE  6700ff4a             beq.w    loc_044A
  000502  60d4                 bra.b    loc_04D8

loc_0504:
  000504  4efa02ee             jmp      loc_07F4(pc)

loc_0508:
  000508  206efff4             movea.l  -$c(a6), a0
  00050C  2d680014fff0         move.l   $14(a0), -$10(a6)
  000512  206efff4             movea.l  -$c(a6), a0
  000516  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00051C  206efff4             movea.l  -$c(a6), a0
  000520  20280020             move.l   $20(a0), d0
  000524  4efa0276             jmp      loc_079C(pc)

loc_0528:
  000528  206efff4             movea.l  -$c(a6), a0
  00052C  226efff4             movea.l  -$c(a6), a1
  000530  20290028             move.l   $28(a1), d0
  000534  e588                 lsl.l    #$2, d0
  000536  20680024             movea.l  $24(a0), a0
  00053A  d1c0                 adda.l   d0, a0
  00053C  2d48ffec             move.l   a0, -$14(a6)

loc_0540:
  000540  53aeffd8             subq.l   #$1, -$28(a6)
  000544  202effd8             move.l   -$28(a6), d0
  000548  5280                 addq.l   #$1, d0
  00054A  4a80                 tst.l    d0
  00054C  67000052             beq.w    loc_05A0
  000550  202efff0             move.l   -$10(a6), d0
  000554  222effe4             move.l   -$1c(a6), d1
  000558  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00055C  206effec             movea.l  -$14(a6), a0
  000560  b090                 cmp.l    (a0), d0
  000562  5dc0                 slt.b    d0
  000564  4400                 neg.b    d0
  000566  4880                 ext.w    d0
  000568  48c0                 ext.l    d0
  00056A  2400                 move.l   d0, d2
  00056C  202effe8             move.l   -$18(a6), d0
  000570  222effdc             move.l   -$24(a6), d1
  000574  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000578  206efff4             movea.l  -$c(a6), a0
  00057C  2028000c             move.l   $c(a0), d0
  000580  d1aeffdc             add.l    d0, -$24(a6)
  000584  206efff4             movea.l  -$c(a6), a0
  000588  2028001c             move.l   $1c(a0), d0
  00058C  d1aeffe4             add.l    d0, -$1c(a6)
  000590  206efff4             movea.l  -$c(a6), a0
  000594  2028002c             move.l   $2c(a0), d0
  000598  e588                 lsl.l    #$2, d0
  00059A  d1aeffec             add.l    d0, -$14(a6)
  00059E  60a0                 bra.b    loc_0540

loc_05A0:
  0005A0  4efa021c             jmp      loc_07BE(pc)

loc_05A4:
  0005A4  206efff4             movea.l  -$c(a6), a0
  0005A8  226efff4             movea.l  -$c(a6), a1
  0005AC  700a                 moveq    #$a, d0
  0005AE  22290028             move.l   $28(a1), d1
  0005B2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005B6  20680024             movea.l  $24(a0), a0
  0005BA  d1c1                 adda.l   d1, a0
  0005BC  2d48ffec             move.l   a0, -$14(a6)

loc_05C0:
  0005C0  53aeffd8             subq.l   #$1, -$28(a6)
  0005C4  202effd8             move.l   -$28(a6), d0
  0005C8  5280                 addq.l   #$1, d0
  0005CA  4a80                 tst.l    d0
  0005CC  67000068             beq.w    loc_0636
  0005D0  202efff0             move.l   -$10(a6), d0
  0005D4  222effe4             move.l   -$1c(a6), d1
  0005D8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0005DC  206effec             movea.l  -$14(a6), a0
  0005E0  2248                 movea.l  a0, a1
  0005E2  41eeffa2             lea.l    -$5e(a6), a0
  0005E6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0005EA  2f08                 move.l   a0, -(a7)
  0005EC  4851                 pea.l    (a1)
  0005EE  3f3c000a             move.w   #$a, -(a7)
  0005F2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0005F4  5ec0                 sgt.b    d0
  0005F6  4400                 neg.b    d0
  0005F8  4880                 ext.w    d0
  0005FA  48c0                 ext.l    d0
  0005FC  2400                 move.l   d0, d2
  0005FE  202effe8             move.l   -$18(a6), d0
  000602  222effdc             move.l   -$24(a6), d1
  000606  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00060A  206efff4             movea.l  -$c(a6), a0
  00060E  2028000c             move.l   $c(a0), d0
  000612  d1aeffdc             add.l    d0, -$24(a6)
  000616  206efff4             movea.l  -$c(a6), a0
  00061A  2028001c             move.l   $1c(a0), d0
  00061E  d1aeffe4             add.l    d0, -$1c(a6)
  000622  206efff4             movea.l  -$c(a6), a0
  000626  700a                 moveq    #$a, d0
  000628  2228002c             move.l   $2c(a0), d1
  00062C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000630  d3aeffec             add.l    d1, -$14(a6)
  000634  608a                 bra.b    loc_05C0

loc_0636:
  000636  4efa0186             jmp      loc_07BE(pc)

loc_063A:
  00063A  206efff4             movea.l  -$c(a6), a0
  00063E  2d680024ffec         move.l   $24(a0), -$14(a6)
  000644  206efff4             movea.l  -$c(a6), a0
  000648  2d680028ffe0         move.l   $28(a0), -$20(a6)
  00064E  206efff0             movea.l  -$10(a6), a0
  000652  226efff0             movea.l  -$10(a6), a1
  000656  3028000a             move.w   $a(a0), d0
  00065A  c1e9000c             muls.w   $c(a1), d0
  00065E  b0aeffd8             cmp.l    -$28(a6), d0
  000662  660000bc             bne.w    loc_0720
  000666  2e2effe4             move.l   -$1c(a6), d7
  00066A  6604                 bne.b    loc_0670
  00066C  2e2effe0             move.l   -$20(a6), d7

loc_0670:
  000670  6604                 bne.b    loc_0676
  000672  2e2effdc             move.l   -$24(a6), d7

loc_0676:
  000676  660c                 bne.b    loc_0684
  000678  206efff4             movea.l  -$c(a6), a0
  00067C  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_0684:
  000684  660c                 bne.b    loc_0692
  000686  206efff4             movea.l  -$c(a6), a0
  00068A  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_0692:
  000692  660c                 bne.b    loc_06A0
  000694  206efff4             movea.l  -$c(a6), a0
  000698  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_06A0:
  0006A0  6600007e             bne.w    loc_0720
  0006A4  206efff0             movea.l  -$10(a6), a0
  0006A8  30280004             move.w   $4(a0), d0
  0006AC  48c0                 ext.l    d0
  0006AE  2d40ffd4             move.l   d0, -$2c(a6)
  0006B2  202effd4             move.l   -$2c(a6), d0
  0006B6  e280                 asr.l    #$1, d0
  0006B8  2d40ffd4             move.l   d0, -$2c(a6)
  0006BC  206efff0             movea.l  -$10(a6), a0
  0006C0  3028000a             move.w   $a(a0), d0
  0006C4  48c0                 ext.l    d0
  0006C6  222effd4             move.l   -$2c(a6), d1
  0006CA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006CE  2d41ffd4             move.l   d1, -$2c(a6)
  0006D2  06ae0000000efff0     addi.l   #$e, -$10(a6)
  0006DA  06ae0000000effec     addi.l   #$e, -$14(a6)
  0006E2  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_06EA:
  0006EA  53aeffd4             subq.l   #$1, -$2c(a6)
  0006EE  202effd4             move.l   -$2c(a6), d0
  0006F2  5280                 addq.l   #$1, d0
  0006F4  4a80                 tst.l    d0
  0006F6  67000024             beq.w    loc_071C
  0006FA  206efff0             movea.l  -$10(a6), a0
  0006FE  3010                 move.w   (a0), d0
  000700  4640                 not.w    d0
  000702  206effec             movea.l  -$14(a6), a0
  000706  c050                 and.w    (a0), d0
  000708  206effe8             movea.l  -$18(a6), a0
  00070C  3080                 move.w   d0, (a0)
  00070E  54aefff0             addq.l   #$2, -$10(a6)
  000712  54aeffec             addq.l   #$2, -$14(a6)
  000716  54aeffe8             addq.l   #$2, -$18(a6)
  00071A  60ce                 bra.b    loc_06EA

loc_071C:
  00071C  4efa00a0             jmp      loc_07BE(pc)

loc_0720:
  000720  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_0724:
  000724  53aeffd8             subq.l   #$1, -$28(a6)
  000728  202effd8             move.l   -$28(a6), d0
  00072C  5280                 addq.l   #$1, d0
  00072E  4a80                 tst.l    d0
  000730  6700005c             beq.w    loc_078E
  000734  202effec             move.l   -$14(a6), d0
  000738  222effe0             move.l   -$20(a6), d1
  00073C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000740  2f00                 move.l   d0, -(a7)
  000742  202efff0             move.l   -$10(a6), d0
  000746  222effe4             move.l   -$1c(a6), d1
  00074A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00074E  221f                 move.l   (a7)+, d1
  000750  b280                 cmp.l    d0, d1
  000752  5ec0                 sgt.b    d0
  000754  4400                 neg.b    d0
  000756  4880                 ext.w    d0
  000758  48c0                 ext.l    d0
  00075A  2400                 move.l   d0, d2
  00075C  202effe8             move.l   -$18(a6), d0
  000760  222effdc             move.l   -$24(a6), d1
  000764  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000768  206efff4             movea.l  -$c(a6), a0
  00076C  2028000c             move.l   $c(a0), d0
  000770  d1aeffdc             add.l    d0, -$24(a6)
  000774  206efff4             movea.l  -$c(a6), a0
  000778  2028001c             move.l   $1c(a0), d0
  00077C  d1aeffe4             add.l    d0, -$1c(a6)
  000780  206efff4             movea.l  -$c(a6), a0
  000784  2028002c             move.l   $2c(a0), d0
  000788  d1aeffe0             add.l    d0, -$20(a6)
  00078C  6096                 bra.b    loc_0724

loc_078E:
  00078E  4efa002e             jmp      loc_07BE(pc)

loc_0792:
  000792  700c                 moveq    #$c, d0
  000794  6000f8ee             bra.w    loc_0084
  000798  4efa0024             jmp      loc_07BE(pc)

loc_079C:
  00079C  0680fffffffe         addi.l   #$fffffffe, d0
  0007A2  6700fd84             beq.w    loc_0528
  0007A6  5380                 subq.l   #$1, d0
  0007A8  6700fdfa             beq.w    loc_05A4
  0007AC  04800000000a         subi.l   #$a, d0
  0007B2  6700fe86             beq.w    loc_063A
  0007B6  5380                 subq.l   #$1, d0
  0007B8  6700fe80             beq.w    loc_063A
  0007BC  60d4                 bra.b    loc_0792

loc_07BE:
  0007BE  4efa0034             jmp      loc_07F4(pc)

loc_07C2:
  0007C2  700c                 moveq    #$c, d0
  0007C4  6000f8be             bra.w    loc_0084
  0007C8  4efa002a             jmp      loc_07F4(pc)

loc_07CC:
  0007CC  0680ffffffff         addi.l   #$ffffffff, d0
  0007D2  6700f88a             beq.w    loc_005E
  0007D6  5380                 subq.l   #$1, d0
  0007D8  6700f8ea             beq.w    loc_00C4
  0007DC  5380                 subq.l   #$1, d0
  0007DE  6700fae0             beq.w    loc_02C0
  0007E2  04800000000a         subi.l   #$a, d0
  0007E8  6700fd1e             beq.w    loc_0508
  0007EC  5380                 subq.l   #$1, d0
  0007EE  6700fd18             beq.w    loc_0508
  0007F2  60ce                 bra.b    loc_07C2

loc_07F4:
  0007F4  4efa001e             jmp      loc_0814(pc)

loc_07F8:
  0007F8  700c                 moveq    #$c, d0
  0007FA  6000f888             bra.w    loc_0084
  0007FE  4efa0014             jmp      loc_0814(pc)

loc_0802:
  000802  0680fffffff3         addi.l   #$fffffff3, d0
  000808  6700f834             beq.w    loc_003E
  00080C  5380                 subq.l   #$1, d0
  00080E  6700f82e             beq.w    loc_003E
  000812  60e4                 bra.b    loc_07F8

loc_0814:
  000814  4280                 clr.l    d0
  000816  6000f86c             bra.w    loc_0084
