; CODE 20  (15296 bytes; first jump-table entry at A5+$06D0, 6 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT217:
  000000  4e56ff86             link.w   a6, #$ff86
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  41edf130             lea.l    -$ed0(a5), a0
  00000E  302df12e             move.w   -$ed2(a5), d0
  000012  c1fc019a             muls.w   #$19a, d0
  000016  d1c0                 adda.l   d0, a0
  000018  2d680142ffc2         move.l   $142(a0), -$3e(a6)
  00001E  2d680146ffc6         move.l   $146(a0), -$3a(a6)
  000024  3d68014affca         move.w   $14a(a0), -$36(a6)
  00002A  2d7a3b8aff86         move.l   $3bb6(pc), -$7a(a6)
  000030  2d7a3b88ff8a         move.l   $3bba(pc), -$76(a6)
  000036  3d7a3b86ff8e         move.w   $3bbe(pc), -$72(a6)
  00003C  486effc2             pea.l    -$3e(a6)
  000040  486eff86             pea.l    -$7a(a6)
  000044  3f3c0002             move.w   #$2, -(a7)
  000048  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  00004A  2d6eff86ffb8         move.l   -$7a(a6), -$48(a6)
  000050  2d6eff8affbc         move.l   -$76(a6), -$44(a6)
  000056  3d6eff8effc0         move.w   -$72(a6), -$40(a6)
  00005C  2d7a3b58ff86         move.l   $3bb6(pc), -$7a(a6)
  000062  2d7a3b56ff8a         move.l   $3bba(pc), -$76(a6)
  000068  3d7a3b54ff8e         move.w   $3bbe(pc), -$72(a6)
  00006E  486effc2             pea.l    -$3e(a6)
  000072  486eff86             pea.l    -$7a(a6)
  000076  4267                 clr.w    -(a7)
  000078  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  00007A  2d6eff86ffae         move.l   -$7a(a6), -$52(a6)
  000080  2d6eff8affb2         move.l   -$76(a6), -$4e(a6)
  000086  3d6eff8effb6         move.w   -$72(a6), -$4a(a6)
  00008C  206efff4             movea.l  -$c(a6), a0
  000090  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000096  206efff4             movea.l  -$c(a6), a0
  00009A  2010                 move.l   (a0), d0
  00009C  4efa0ada             jmp      loc_0B78(pc)

loc_00A0:
  0000A0  206efff4             movea.l  -$c(a6), a0
  0000A4  2d680004ffe8         move.l   $4(a0), -$18(a6)
  0000AA  206efff4             movea.l  -$c(a6), a0
  0000AE  2d680008ffdc         move.l   $8(a0), -$24(a6)
  0000B4  206efff4             movea.l  -$c(a6), a0
  0000B8  20280010             move.l   $10(a0), d0
  0000BC  4efa0a8a             jmp      loc_0B48(pc)

loc_00C0:
  0000C0  206efff4             movea.l  -$c(a6), a0
  0000C4  226efff4             movea.l  -$c(a6), a1
  0000C8  20290018             move.l   $18(a1), d0
  0000CC  e588                 lsl.l    #$2, d0
  0000CE  20680014             movea.l  $14(a0), a0
  0000D2  d1c0                 adda.l   d0, a0
  0000D4  2d48fff0             move.l   a0, -$10(a6)
  0000D8  206efff4             movea.l  -$c(a6), a0
  0000DC  20280020             move.l   $20(a0), d0
  0000E0  4efa0294             jmp      loc_0376(pc)

loc_00E4:
  0000E4  206efff4             movea.l  -$c(a6), a0
  0000E8  226efff4             movea.l  -$c(a6), a1
  0000EC  20290028             move.l   $28(a1), d0
  0000F0  e588                 lsl.l    #$2, d0
  0000F2  20680024             movea.l  $24(a0), a0
  0000F6  d1c0                 adda.l   d0, a0
  0000F8  2d48ffec             move.l   a0, -$14(a6)

loc_00FC:
  0000FC  53aeffd8             subq.l   #$1, -$28(a6)
  000100  202effd8             move.l   -$28(a6), d0
  000104  5280                 addq.l   #$1, d0
  000106  4a80                 tst.l    d0
  000108  6700008e             beq.w    loc_0198
  00010C  206efff0             movea.l  -$10(a6), a0
  000110  0c9000000001         cmpi.l   #$1, (a0)
  000116  6706                 beq.b    loc_011E
  000118  206efff0             movea.l  -$10(a6), a0
  00011C  2e10                 move.l   (a0), d7

loc_011E:
  00011E  67000008             beq.w    loc_0128
  000122  700c                 moveq    #$c, d0

loc_0124:
  000124  4e5e                 unlk     a6
  000126  4e75                 rts

loc_0128:
  000128  206effec             movea.l  -$14(a6), a0
  00012C  0c9000000001         cmpi.l   #$1, (a0)
  000132  6706                 beq.b    loc_013A
  000134  206effec             movea.l  -$14(a6), a0
  000138  2e10                 move.l   (a0), d7

loc_013A:
  00013A  67000006             beq.w    loc_0142
  00013E  700c                 moveq    #$c, d0
  000140  60e2                 bra.b    loc_0124

loc_0142:
  000142  206efff0             movea.l  -$10(a6), a0
  000146  2e10                 move.l   (a0), d7
  000148  6706                 beq.b    loc_0150
  00014A  206effec             movea.l  -$14(a6), a0
  00014E  2e10                 move.l   (a0), d7

loc_0150:
  000150  56c0                 sne.b    d0
  000152  4400                 neg.b    d0
  000154  4880                 ext.w    d0
  000156  48c0                 ext.l    d0
  000158  2d40ffcc             move.l   d0, -$34(a6)
  00015C  202effe8             move.l   -$18(a6), d0
  000160  222effdc             move.l   -$24(a6), d1
  000164  242effcc             move.l   -$34(a6), d2
  000168  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00016C  206efff4             movea.l  -$c(a6), a0
  000170  2028000c             move.l   $c(a0), d0
  000174  d1aeffdc             add.l    d0, -$24(a6)
  000178  206efff4             movea.l  -$c(a6), a0
  00017C  2028001c             move.l   $1c(a0), d0
  000180  e588                 lsl.l    #$2, d0
  000182  d1aefff0             add.l    d0, -$10(a6)
  000186  206efff4             movea.l  -$c(a6), a0
  00018A  2028002c             move.l   $2c(a0), d0
  00018E  e588                 lsl.l    #$2, d0
  000190  d1aeffec             add.l    d0, -$14(a6)
  000194  6000ff66             bra.w    loc_00FC

loc_0198:
  000198  4efa01fe             jmp      loc_0398(pc)

loc_019C:
  00019C  206efff4             movea.l  -$c(a6), a0
  0001A0  226efff4             movea.l  -$c(a6), a1
  0001A4  700a                 moveq    #$a, d0
  0001A6  22290028             move.l   $28(a1), d1
  0001AA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001AE  20680024             movea.l  $24(a0), a0
  0001B2  d1c1                 adda.l   d1, a0
  0001B4  2d48ffec             move.l   a0, -$14(a6)

loc_01B8:
  0001B8  53aeffd8             subq.l   #$1, -$28(a6)
  0001BC  202effd8             move.l   -$28(a6), d0
  0001C0  5280                 addq.l   #$1, d0
  0001C2  4a80                 tst.l    d0
  0001C4  67000102             beq.w    loc_02C8
  0001C8  206efff0             movea.l  -$10(a6), a0
  0001CC  0c9000000001         cmpi.l   #$1, (a0)
  0001D2  6706                 beq.b    loc_01DA
  0001D4  206efff0             movea.l  -$10(a6), a0
  0001D8  2e10                 move.l   (a0), d7

loc_01DA:
  0001DA  67000008             beq.w    loc_01E4
  0001DE  700c                 moveq    #$c, d0
  0001E0  6000ff42             bra.w    loc_0124

loc_01E4:
  0001E4  206effec             movea.l  -$14(a6), a0
  0001E8  486effc2             pea.l    -$3e(a6)
  0001EC  4850                 pea.l    (a0)
  0001EE  3f3c000a             move.w   #$a, -(a7)
  0001F2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0001F4  6426                 bcc.b    loc_021C
  0001F6  206effec             movea.l  -$14(a6), a0
  0001FA  2248                 movea.l  a0, a1
  0001FC  41eeffc2             lea.l    -$3e(a6), a0
  000200  2449                 movea.l  a1, a2
  000202  43eeff86             lea.l    -$7a(a6), a1
  000206  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00020A  2f09                 move.l   a1, -(a7)
  00020C  4852                 pea.l    (a2)
  00020E  3f3c000a             move.w   #$a, -(a7)
  000212  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000214  6f06                 ble.b    loc_021C
  000216  103c0001             move.b   #$1, d0
  00021A  6002                 bra.b    loc_021E

loc_021C:
  00021C  4200                 clr.b    d0

loc_021E:
  00021E  4a00                 tst.b    d0
  000220  6700000a             beq.w    loc_022C
  000224  42aeffd0             clr.l    -$30(a6)
  000228  4efa0046             jmp      loc_0270(pc)

loc_022C:
  00022C  206effec             movea.l  -$14(a6), a0
  000230  486effae             pea.l    -$52(a6)
  000234  4850                 pea.l    (a0)
  000236  3f3c000a             move.w   #$a, -(a7)
  00023A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00023C  6418                 bcc.b    loc_0256
  00023E  206effec             movea.l  -$14(a6), a0
  000242  486effb8             pea.l    -$48(a6)
  000246  4850                 pea.l    (a0)
  000248  3f3c000a             move.w   #$a, -(a7)
  00024C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00024E  6f06                 ble.b    loc_0256
  000250  103c0001             move.b   #$1, d0
  000254  6002                 bra.b    loc_0258

loc_0256:
  000256  4200                 clr.b    d0

loc_0258:
  000258  4a00                 tst.b    d0
  00025A  6700000e             beq.w    loc_026A
  00025E  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  000266  4efa0008             jmp      loc_0270(pc)

loc_026A:
  00026A  700c                 moveq    #$c, d0
  00026C  6000feb6             bra.w    loc_0124

loc_0270:
  000270  206efff0             movea.l  -$10(a6), a0
  000274  2e10                 move.l   (a0), d7
  000276  6704                 beq.b    loc_027C
  000278  2e2effd0             move.l   -$30(a6), d7

loc_027C:
  00027C  56c0                 sne.b    d0
  00027E  4400                 neg.b    d0
  000280  4880                 ext.w    d0
  000282  48c0                 ext.l    d0
  000284  2d40ffcc             move.l   d0, -$34(a6)
  000288  202effe8             move.l   -$18(a6), d0
  00028C  222effdc             move.l   -$24(a6), d1
  000290  242effcc             move.l   -$34(a6), d2
  000294  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000298  206efff4             movea.l  -$c(a6), a0
  00029C  2028000c             move.l   $c(a0), d0
  0002A0  d1aeffdc             add.l    d0, -$24(a6)
  0002A4  206efff4             movea.l  -$c(a6), a0
  0002A8  2028001c             move.l   $1c(a0), d0
  0002AC  e588                 lsl.l    #$2, d0
  0002AE  d1aefff0             add.l    d0, -$10(a6)
  0002B2  206efff4             movea.l  -$c(a6), a0
  0002B6  700a                 moveq    #$a, d0
  0002B8  2228002c             move.l   $2c(a0), d1
  0002BC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002C0  d3aeffec             add.l    d1, -$14(a6)
  0002C4  6000fef2             bra.w    loc_01B8

loc_02C8:
  0002C8  4efa00ce             jmp      loc_0398(pc)

loc_02CC:
  0002CC  206efff4             movea.l  -$c(a6), a0
  0002D0  2d680024ffec         move.l   $24(a0), -$14(a6)
  0002D6  206efff4             movea.l  -$c(a6), a0
  0002DA  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_02E0:
  0002E0  53aeffd8             subq.l   #$1, -$28(a6)
  0002E4  202effd8             move.l   -$28(a6), d0
  0002E8  5280                 addq.l   #$1, d0
  0002EA  4a80                 tst.l    d0
  0002EC  6700007a             beq.w    loc_0368
  0002F0  206efff0             movea.l  -$10(a6), a0
  0002F4  0c9000000001         cmpi.l   #$1, (a0)
  0002FA  6706                 beq.b    loc_0302
  0002FC  206efff0             movea.l  -$10(a6), a0
  000300  2e10                 move.l   (a0), d7

loc_0302:
  000302  67000008             beq.w    loc_030C
  000306  700c                 moveq    #$c, d0
  000308  6000fe1a             bra.w    loc_0124

loc_030C:
  00030C  206efff0             movea.l  -$10(a6), a0
  000310  2e10                 move.l   (a0), d7
  000312  670e                 beq.b    loc_0322
  000314  202effec             move.l   -$14(a6), d0
  000318  222effe0             move.l   -$20(a6), d1
  00031C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000320  4a80                 tst.l    d0

loc_0322:
  000322  56c0                 sne.b    d0
  000324  4400                 neg.b    d0
  000326  4880                 ext.w    d0
  000328  48c0                 ext.l    d0
  00032A  2d40ffcc             move.l   d0, -$34(a6)
  00032E  202effe8             move.l   -$18(a6), d0
  000332  222effdc             move.l   -$24(a6), d1
  000336  242effcc             move.l   -$34(a6), d2
  00033A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00033E  206efff4             movea.l  -$c(a6), a0
  000342  2028000c             move.l   $c(a0), d0
  000346  d1aeffdc             add.l    d0, -$24(a6)
  00034A  206efff4             movea.l  -$c(a6), a0
  00034E  2028001c             move.l   $1c(a0), d0
  000352  e588                 lsl.l    #$2, d0
  000354  d1aefff0             add.l    d0, -$10(a6)
  000358  206efff4             movea.l  -$c(a6), a0
  00035C  2028002c             move.l   $2c(a0), d0
  000360  d1aeffe0             add.l    d0, -$20(a6)
  000364  6000ff7a             bra.w    loc_02E0

loc_0368:
  000368  4efa002e             jmp      loc_0398(pc)

loc_036C:
  00036C  700c                 moveq    #$c, d0
  00036E  6000fdb4             bra.w    loc_0124
  000372  4efa0024             jmp      loc_0398(pc)

loc_0376:
  000376  0680fffffffe         addi.l   #$fffffffe, d0
  00037C  6700fd66             beq.w    loc_00E4
  000380  5380                 subq.l   #$1, d0
  000382  6700fe18             beq.w    loc_019C
  000386  04800000000a         subi.l   #$a, d0
  00038C  6700ff3e             beq.w    loc_02CC
  000390  5380                 subq.l   #$1, d0
  000392  6700ff38             beq.w    loc_02CC
  000396  60d4                 bra.b    loc_036C

loc_0398:
  000398  4efa07d0             jmp      loc_0B6A(pc)

loc_039C:
  00039C  206efff4             movea.l  -$c(a6), a0
  0003A0  226efff4             movea.l  -$c(a6), a1
  0003A4  700a                 moveq    #$a, d0
  0003A6  22290018             move.l   $18(a1), d1
  0003AA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003AE  20680014             movea.l  $14(a0), a0
  0003B2  d1c1                 adda.l   d1, a0
  0003B4  2d48fff0             move.l   a0, -$10(a6)
  0003B8  206efff4             movea.l  -$c(a6), a0
  0003BC  20280020             move.l   $20(a0), d0
  0003C0  4efa03ec             jmp      loc_07AE(pc)

loc_03C4:
  0003C4  206efff4             movea.l  -$c(a6), a0
  0003C8  226efff4             movea.l  -$c(a6), a1
  0003CC  20290028             move.l   $28(a1), d0
  0003D0  e588                 lsl.l    #$2, d0
  0003D2  20680024             movea.l  $24(a0), a0
  0003D6  d1c0                 adda.l   d0, a0
  0003D8  2d48ffec             move.l   a0, -$14(a6)

loc_03DC:
  0003DC  53aeffd8             subq.l   #$1, -$28(a6)
  0003E0  202effd8             move.l   -$28(a6), d0
  0003E4  5280                 addq.l   #$1, d0
  0003E6  4a80                 tst.l    d0
  0003E8  67000102             beq.w    loc_04EC
  0003EC  206efff0             movea.l  -$10(a6), a0
  0003F0  486effc2             pea.l    -$3e(a6)
  0003F4  4850                 pea.l    (a0)
  0003F6  3f3c000a             move.w   #$a, -(a7)
  0003FA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003FC  6426                 bcc.b    loc_0424
  0003FE  206efff0             movea.l  -$10(a6), a0
  000402  2248                 movea.l  a0, a1
  000404  41eeffc2             lea.l    -$3e(a6), a0
  000408  2449                 movea.l  a1, a2
  00040A  43eeff86             lea.l    -$7a(a6), a1
  00040E  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  000412  2f09                 move.l   a1, -(a7)
  000414  4852                 pea.l    (a2)
  000416  3f3c000a             move.w   #$a, -(a7)
  00041A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00041C  6f06                 ble.b    loc_0424
  00041E  103c0001             move.b   #$1, d0
  000422  6002                 bra.b    loc_0426

loc_0424:
  000424  4200                 clr.b    d0

loc_0426:
  000426  4a00                 tst.b    d0
  000428  6700000a             beq.w    loc_0434
  00042C  42aeffd4             clr.l    -$2c(a6)
  000430  4efa0046             jmp      loc_0478(pc)

loc_0434:
  000434  206efff0             movea.l  -$10(a6), a0
  000438  486effae             pea.l    -$52(a6)
  00043C  4850                 pea.l    (a0)
  00043E  3f3c000a             move.w   #$a, -(a7)
  000442  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000444  6418                 bcc.b    loc_045E
  000446  206efff0             movea.l  -$10(a6), a0
  00044A  486effb8             pea.l    -$48(a6)
  00044E  4850                 pea.l    (a0)
  000450  3f3c000a             move.w   #$a, -(a7)
  000454  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000456  6f06                 ble.b    loc_045E
  000458  103c0001             move.b   #$1, d0
  00045C  6002                 bra.b    loc_0460

loc_045E:
  00045E  4200                 clr.b    d0

loc_0460:
  000460  4a00                 tst.b    d0
  000462  6700000e             beq.w    loc_0472
  000466  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  00046E  4efa0008             jmp      loc_0478(pc)

loc_0472:
  000472  700c                 moveq    #$c, d0
  000474  6000fcae             bra.w    loc_0124

loc_0478:
  000478  206effec             movea.l  -$14(a6), a0
  00047C  0c9000000001         cmpi.l   #$1, (a0)
  000482  6706                 beq.b    loc_048A
  000484  206effec             movea.l  -$14(a6), a0
  000488  2e10                 move.l   (a0), d7

loc_048A:
  00048A  67000008             beq.w    loc_0494
  00048E  700c                 moveq    #$c, d0
  000490  6000fc92             bra.w    loc_0124

loc_0494:
  000494  2e2effd4             move.l   -$2c(a6), d7
  000498  6706                 beq.b    loc_04A0
  00049A  206effec             movea.l  -$14(a6), a0
  00049E  2e10                 move.l   (a0), d7

loc_04A0:
  0004A0  56c0                 sne.b    d0
  0004A2  4400                 neg.b    d0
  0004A4  4880                 ext.w    d0
  0004A6  48c0                 ext.l    d0
  0004A8  2d40ffcc             move.l   d0, -$34(a6)
  0004AC  202effe8             move.l   -$18(a6), d0
  0004B0  222effdc             move.l   -$24(a6), d1
  0004B4  242effcc             move.l   -$34(a6), d2
  0004B8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0004BC  206efff4             movea.l  -$c(a6), a0
  0004C0  2028000c             move.l   $c(a0), d0
  0004C4  d1aeffdc             add.l    d0, -$24(a6)
  0004C8  206efff4             movea.l  -$c(a6), a0
  0004CC  700a                 moveq    #$a, d0
  0004CE  2228001c             move.l   $1c(a0), d1
  0004D2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004D6  d3aefff0             add.l    d1, -$10(a6)
  0004DA  206efff4             movea.l  -$c(a6), a0
  0004DE  2028002c             move.l   $2c(a0), d0
  0004E2  e588                 lsl.l    #$2, d0
  0004E4  d1aeffec             add.l    d0, -$14(a6)
  0004E8  6000fef2             bra.w    loc_03DC

loc_04EC:
  0004EC  4efa02e2             jmp      loc_07D0(pc)

loc_04F0:
  0004F0  206efff4             movea.l  -$c(a6), a0
  0004F4  226efff4             movea.l  -$c(a6), a1
  0004F8  700a                 moveq    #$a, d0
  0004FA  22290028             move.l   $28(a1), d1
  0004FE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000502  20680024             movea.l  $24(a0), a0
  000506  d1c1                 adda.l   d1, a0
  000508  2d48ffec             move.l   a0, -$14(a6)

loc_050C:
  00050C  53aeffd8             subq.l   #$1, -$28(a6)
  000510  202effd8             move.l   -$28(a6), d0
  000514  5280                 addq.l   #$1, d0
  000516  4a80                 tst.l    d0
  000518  67000174             beq.w    loc_068E
  00051C  206efff0             movea.l  -$10(a6), a0
  000520  486effc2             pea.l    -$3e(a6)
  000524  4850                 pea.l    (a0)
  000526  3f3c000a             move.w   #$a, -(a7)
  00052A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00052C  6426                 bcc.b    loc_0554
  00052E  206efff0             movea.l  -$10(a6), a0
  000532  2248                 movea.l  a0, a1
  000534  41eeffc2             lea.l    -$3e(a6), a0
  000538  2449                 movea.l  a1, a2
  00053A  43eeff86             lea.l    -$7a(a6), a1
  00053E  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  000542  2f09                 move.l   a1, -(a7)
  000544  4852                 pea.l    (a2)
  000546  3f3c000a             move.w   #$a, -(a7)
  00054A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00054C  6f06                 ble.b    loc_0554
  00054E  103c0001             move.b   #$1, d0
  000552  6002                 bra.b    loc_0556

loc_0554:
  000554  4200                 clr.b    d0

loc_0556:
  000556  4a00                 tst.b    d0
  000558  6700000a             beq.w    loc_0564
  00055C  42aeffd4             clr.l    -$2c(a6)
  000560  4efa0046             jmp      loc_05A8(pc)

loc_0564:
  000564  206efff0             movea.l  -$10(a6), a0
  000568  486effae             pea.l    -$52(a6)
  00056C  4850                 pea.l    (a0)
  00056E  3f3c000a             move.w   #$a, -(a7)
  000572  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000574  6418                 bcc.b    loc_058E
  000576  206efff0             movea.l  -$10(a6), a0
  00057A  486effb8             pea.l    -$48(a6)
  00057E  4850                 pea.l    (a0)
  000580  3f3c000a             move.w   #$a, -(a7)
  000584  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000586  6f06                 ble.b    loc_058E
  000588  103c0001             move.b   #$1, d0
  00058C  6002                 bra.b    loc_0590

loc_058E:
  00058E  4200                 clr.b    d0

loc_0590:
  000590  4a00                 tst.b    d0
  000592  6700000e             beq.w    loc_05A2
  000596  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  00059E  4efa0008             jmp      loc_05A8(pc)

loc_05A2:
  0005A2  700c                 moveq    #$c, d0
  0005A4  6000fb7e             bra.w    loc_0124

loc_05A8:
  0005A8  206effec             movea.l  -$14(a6), a0
  0005AC  486effc2             pea.l    -$3e(a6)
  0005B0  4850                 pea.l    (a0)
  0005B2  3f3c000a             move.w   #$a, -(a7)
  0005B6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0005B8  6426                 bcc.b    loc_05E0
  0005BA  206effec             movea.l  -$14(a6), a0
  0005BE  2248                 movea.l  a0, a1
  0005C0  41eeffc2             lea.l    -$3e(a6), a0
  0005C4  2449                 movea.l  a1, a2
  0005C6  43eeff86             lea.l    -$7a(a6), a1
  0005CA  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0005CE  2f09                 move.l   a1, -(a7)
  0005D0  4852                 pea.l    (a2)
  0005D2  3f3c000a             move.w   #$a, -(a7)
  0005D6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0005D8  6f06                 ble.b    loc_05E0
  0005DA  103c0001             move.b   #$1, d0
  0005DE  6002                 bra.b    loc_05E2

loc_05E0:
  0005E0  4200                 clr.b    d0

loc_05E2:
  0005E2  4a00                 tst.b    d0
  0005E4  6700000a             beq.w    loc_05F0
  0005E8  42aeffd0             clr.l    -$30(a6)
  0005EC  4efa0046             jmp      loc_0634(pc)

loc_05F0:
  0005F0  206effec             movea.l  -$14(a6), a0
  0005F4  486effae             pea.l    -$52(a6)
  0005F8  4850                 pea.l    (a0)
  0005FA  3f3c000a             move.w   #$a, -(a7)
  0005FE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000600  6418                 bcc.b    loc_061A
  000602  206effec             movea.l  -$14(a6), a0
  000606  486effb8             pea.l    -$48(a6)
  00060A  4850                 pea.l    (a0)
  00060C  3f3c000a             move.w   #$a, -(a7)
  000610  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000612  6f06                 ble.b    loc_061A
  000614  103c0001             move.b   #$1, d0
  000618  6002                 bra.b    loc_061C

loc_061A:
  00061A  4200                 clr.b    d0

loc_061C:
  00061C  4a00                 tst.b    d0
  00061E  6700000e             beq.w    loc_062E
  000622  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  00062A  4efa0008             jmp      loc_0634(pc)

loc_062E:
  00062E  700c                 moveq    #$c, d0
  000630  6000faf2             bra.w    loc_0124

loc_0634:
  000634  2e2effd4             move.l   -$2c(a6), d7
  000638  6704                 beq.b    loc_063E
  00063A  2e2effd0             move.l   -$30(a6), d7

loc_063E:
  00063E  56c0                 sne.b    d0
  000640  4400                 neg.b    d0
  000642  4880                 ext.w    d0
  000644  48c0                 ext.l    d0
  000646  2d40ffcc             move.l   d0, -$34(a6)
  00064A  202effe8             move.l   -$18(a6), d0
  00064E  222effdc             move.l   -$24(a6), d1
  000652  242effcc             move.l   -$34(a6), d2
  000656  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00065A  206efff4             movea.l  -$c(a6), a0
  00065E  2028000c             move.l   $c(a0), d0
  000662  d1aeffdc             add.l    d0, -$24(a6)
  000666  206efff4             movea.l  -$c(a6), a0
  00066A  700a                 moveq    #$a, d0
  00066C  2228001c             move.l   $1c(a0), d1
  000670  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000674  d3aefff0             add.l    d1, -$10(a6)
  000678  206efff4             movea.l  -$c(a6), a0
  00067C  700a                 moveq    #$a, d0
  00067E  2228002c             move.l   $2c(a0), d1
  000682  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000686  d3aeffec             add.l    d1, -$14(a6)
  00068A  6000fe80             bra.w    loc_050C

loc_068E:
  00068E  4efa0140             jmp      loc_07D0(pc)

loc_0692:
  000692  206efff4             movea.l  -$c(a6), a0
  000696  2d680024ffec         move.l   $24(a0), -$14(a6)
  00069C  206efff4             movea.l  -$c(a6), a0
  0006A0  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_06A6:
  0006A6  53aeffd8             subq.l   #$1, -$28(a6)
  0006AA  202effd8             move.l   -$28(a6), d0
  0006AE  5280                 addq.l   #$1, d0
  0006B0  4a80                 tst.l    d0
  0006B2  670000ec             beq.w    loc_07A0
  0006B6  206efff0             movea.l  -$10(a6), a0
  0006BA  486effc2             pea.l    -$3e(a6)
  0006BE  4850                 pea.l    (a0)
  0006C0  3f3c000a             move.w   #$a, -(a7)
  0006C4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0006C6  6426                 bcc.b    loc_06EE
  0006C8  206efff0             movea.l  -$10(a6), a0
  0006CC  2248                 movea.l  a0, a1
  0006CE  41eeffc2             lea.l    -$3e(a6), a0
  0006D2  2449                 movea.l  a1, a2
  0006D4  43eeff86             lea.l    -$7a(a6), a1
  0006D8  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0006DC  2f09                 move.l   a1, -(a7)
  0006DE  4852                 pea.l    (a2)
  0006E0  3f3c000a             move.w   #$a, -(a7)
  0006E4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0006E6  6f06                 ble.b    loc_06EE
  0006E8  103c0001             move.b   #$1, d0
  0006EC  6002                 bra.b    loc_06F0

loc_06EE:
  0006EE  4200                 clr.b    d0

loc_06F0:
  0006F0  4a00                 tst.b    d0
  0006F2  6700000a             beq.w    loc_06FE
  0006F6  42aeffd4             clr.l    -$2c(a6)
  0006FA  4efa0046             jmp      loc_0742(pc)

loc_06FE:
  0006FE  206efff0             movea.l  -$10(a6), a0
  000702  486effae             pea.l    -$52(a6)
  000706  4850                 pea.l    (a0)
  000708  3f3c000a             move.w   #$a, -(a7)
  00070C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00070E  6418                 bcc.b    loc_0728
  000710  206efff0             movea.l  -$10(a6), a0
  000714  486effb8             pea.l    -$48(a6)
  000718  4850                 pea.l    (a0)
  00071A  3f3c000a             move.w   #$a, -(a7)
  00071E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000720  6f06                 ble.b    loc_0728
  000722  103c0001             move.b   #$1, d0
  000726  6002                 bra.b    loc_072A

loc_0728:
  000728  4200                 clr.b    d0

loc_072A:
  00072A  4a00                 tst.b    d0
  00072C  6700000e             beq.w    loc_073C
  000730  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  000738  4efa0008             jmp      loc_0742(pc)

loc_073C:
  00073C  700c                 moveq    #$c, d0
  00073E  6000f9e4             bra.w    loc_0124

loc_0742:
  000742  2e2effd4             move.l   -$2c(a6), d7
  000746  670e                 beq.b    loc_0756
  000748  202effec             move.l   -$14(a6), d0
  00074C  222effe0             move.l   -$20(a6), d1
  000750  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000754  4a80                 tst.l    d0

loc_0756:
  000756  56c0                 sne.b    d0
  000758  4400                 neg.b    d0
  00075A  4880                 ext.w    d0
  00075C  48c0                 ext.l    d0
  00075E  2d40ffcc             move.l   d0, -$34(a6)
  000762  202effe8             move.l   -$18(a6), d0
  000766  222effdc             move.l   -$24(a6), d1
  00076A  242effcc             move.l   -$34(a6), d2
  00076E  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000772  206efff4             movea.l  -$c(a6), a0
  000776  2028000c             move.l   $c(a0), d0
  00077A  d1aeffdc             add.l    d0, -$24(a6)
  00077E  206efff4             movea.l  -$c(a6), a0
  000782  700a                 moveq    #$a, d0
  000784  2228001c             move.l   $1c(a0), d1
  000788  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00078C  d3aefff0             add.l    d1, -$10(a6)
  000790  206efff4             movea.l  -$c(a6), a0
  000794  2028002c             move.l   $2c(a0), d0
  000798  d1aeffe0             add.l    d0, -$20(a6)
  00079C  6000ff08             bra.w    loc_06A6

loc_07A0:
  0007A0  4efa002e             jmp      loc_07D0(pc)

loc_07A4:
  0007A4  700c                 moveq    #$c, d0
  0007A6  6000f97c             bra.w    loc_0124
  0007AA  4efa0024             jmp      loc_07D0(pc)

loc_07AE:
  0007AE  0680fffffffe         addi.l   #$fffffffe, d0
  0007B4  6700fc0e             beq.w    loc_03C4
  0007B8  5380                 subq.l   #$1, d0
  0007BA  6700fd34             beq.w    loc_04F0
  0007BE  04800000000a         subi.l   #$a, d0
  0007C4  6700fecc             beq.w    loc_0692
  0007C8  5380                 subq.l   #$1, d0
  0007CA  6700fec6             beq.w    loc_0692
  0007CE  60d4                 bra.b    loc_07A4

loc_07D0:
  0007D0  4efa0398             jmp      loc_0B6A(pc)

loc_07D4:
  0007D4  206efff4             movea.l  -$c(a6), a0
  0007D8  2d680014fff0         move.l   $14(a0), -$10(a6)
  0007DE  206efff4             movea.l  -$c(a6), a0
  0007E2  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0007E8  206efff4             movea.l  -$c(a6), a0
  0007EC  20280020             move.l   $20(a0), d0
  0007F0  4efa0326             jmp      loc_0B18(pc)

loc_07F4:
  0007F4  206efff4             movea.l  -$c(a6), a0
  0007F8  226efff4             movea.l  -$c(a6), a1
  0007FC  20290028             move.l   $28(a1), d0
  000800  e588                 lsl.l    #$2, d0
  000802  20680024             movea.l  $24(a0), a0
  000806  d1c0                 adda.l   d0, a0
  000808  2d48ffec             move.l   a0, -$14(a6)

loc_080C:
  00080C  53aeffd8             subq.l   #$1, -$28(a6)
  000810  202effd8             move.l   -$28(a6), d0
  000814  5280                 addq.l   #$1, d0
  000816  4a80                 tst.l    d0
  000818  6700007a             beq.w    loc_0894
  00081C  206effec             movea.l  -$14(a6), a0
  000820  0c9000000001         cmpi.l   #$1, (a0)
  000826  6706                 beq.b    loc_082E
  000828  206effec             movea.l  -$14(a6), a0
  00082C  2e10                 move.l   (a0), d7

loc_082E:
  00082E  67000008             beq.w    loc_0838
  000832  700c                 moveq    #$c, d0
  000834  6000f8ee             bra.w    loc_0124

loc_0838:
  000838  202efff0             move.l   -$10(a6), d0
  00083C  222effe4             move.l   -$1c(a6), d1
  000840  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000844  4a80                 tst.l    d0
  000846  6706                 beq.b    loc_084E
  000848  206effec             movea.l  -$14(a6), a0
  00084C  2e10                 move.l   (a0), d7

loc_084E:
  00084E  56c0                 sne.b    d0
  000850  4400                 neg.b    d0
  000852  4880                 ext.w    d0
  000854  48c0                 ext.l    d0
  000856  2d40ffcc             move.l   d0, -$34(a6)
  00085A  202effe8             move.l   -$18(a6), d0
  00085E  222effdc             move.l   -$24(a6), d1
  000862  242effcc             move.l   -$34(a6), d2
  000866  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00086A  206efff4             movea.l  -$c(a6), a0
  00086E  2028000c             move.l   $c(a0), d0
  000872  d1aeffdc             add.l    d0, -$24(a6)
  000876  206efff4             movea.l  -$c(a6), a0
  00087A  2028001c             move.l   $1c(a0), d0
  00087E  d1aeffe4             add.l    d0, -$1c(a6)
  000882  206efff4             movea.l  -$c(a6), a0
  000886  2028002c             move.l   $2c(a0), d0
  00088A  e588                 lsl.l    #$2, d0
  00088C  d1aeffec             add.l    d0, -$14(a6)
  000890  6000ff7a             bra.w    loc_080C

loc_0894:
  000894  4efa02a4             jmp      loc_0B3A(pc)

loc_0898:
  000898  206efff4             movea.l  -$c(a6), a0
  00089C  226efff4             movea.l  -$c(a6), a1
  0008A0  700a                 moveq    #$a, d0
  0008A2  22290028             move.l   $28(a1), d1
  0008A6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0008AA  20680024             movea.l  $24(a0), a0
  0008AE  d1c1                 adda.l   d1, a0
  0008B0  2d48ffec             move.l   a0, -$14(a6)

loc_08B4:
  0008B4  53aeffd8             subq.l   #$1, -$28(a6)
  0008B8  202effd8             move.l   -$28(a6), d0
  0008BC  5280                 addq.l   #$1, d0
  0008BE  4a80                 tst.l    d0
  0008C0  670000ec             beq.w    loc_09AE
  0008C4  206effec             movea.l  -$14(a6), a0
  0008C8  486effc2             pea.l    -$3e(a6)
  0008CC  4850                 pea.l    (a0)
  0008CE  3f3c000a             move.w   #$a, -(a7)
  0008D2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0008D4  6426                 bcc.b    loc_08FC
  0008D6  206effec             movea.l  -$14(a6), a0
  0008DA  2248                 movea.l  a0, a1
  0008DC  41eeffc2             lea.l    -$3e(a6), a0
  0008E0  2449                 movea.l  a1, a2
  0008E2  43eeff86             lea.l    -$7a(a6), a1
  0008E6  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0008EA  2f09                 move.l   a1, -(a7)
  0008EC  4852                 pea.l    (a2)
  0008EE  3f3c000a             move.w   #$a, -(a7)
  0008F2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0008F4  6f06                 ble.b    loc_08FC
  0008F6  103c0001             move.b   #$1, d0
  0008FA  6002                 bra.b    loc_08FE

loc_08FC:
  0008FC  4200                 clr.b    d0

loc_08FE:
  0008FE  4a00                 tst.b    d0
  000900  6700000a             beq.w    loc_090C
  000904  42aeffd0             clr.l    -$30(a6)
  000908  4efa0046             jmp      loc_0950(pc)

loc_090C:
  00090C  206effec             movea.l  -$14(a6), a0
  000910  486effae             pea.l    -$52(a6)
  000914  4850                 pea.l    (a0)
  000916  3f3c000a             move.w   #$a, -(a7)
  00091A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00091C  6418                 bcc.b    loc_0936
  00091E  206effec             movea.l  -$14(a6), a0
  000922  486effb8             pea.l    -$48(a6)
  000926  4850                 pea.l    (a0)
  000928  3f3c000a             move.w   #$a, -(a7)
  00092C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00092E  6f06                 ble.b    loc_0936
  000930  103c0001             move.b   #$1, d0
  000934  6002                 bra.b    loc_0938

loc_0936:
  000936  4200                 clr.b    d0

loc_0938:
  000938  4a00                 tst.b    d0
  00093A  6700000e             beq.w    loc_094A
  00093E  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  000946  4efa0008             jmp      loc_0950(pc)

loc_094A:
  00094A  700c                 moveq    #$c, d0
  00094C  6000f7d6             bra.w    loc_0124

loc_0950:
  000950  202efff0             move.l   -$10(a6), d0
  000954  222effe4             move.l   -$1c(a6), d1
  000958  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00095C  4a80                 tst.l    d0
  00095E  6704                 beq.b    loc_0964
  000960  2e2effd0             move.l   -$30(a6), d7

loc_0964:
  000964  56c0                 sne.b    d0
  000966  4400                 neg.b    d0
  000968  4880                 ext.w    d0
  00096A  48c0                 ext.l    d0
  00096C  2d40ffcc             move.l   d0, -$34(a6)
  000970  202effe8             move.l   -$18(a6), d0
  000974  222effdc             move.l   -$24(a6), d1
  000978  242effcc             move.l   -$34(a6), d2
  00097C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000980  206efff4             movea.l  -$c(a6), a0
  000984  2028000c             move.l   $c(a0), d0
  000988  d1aeffdc             add.l    d0, -$24(a6)
  00098C  206efff4             movea.l  -$c(a6), a0
  000990  2028001c             move.l   $1c(a0), d0
  000994  d1aeffe4             add.l    d0, -$1c(a6)
  000998  206efff4             movea.l  -$c(a6), a0
  00099C  700a                 moveq    #$a, d0
  00099E  2228002c             move.l   $2c(a0), d1
  0009A2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0009A6  d3aeffec             add.l    d1, -$14(a6)
  0009AA  6000ff08             bra.w    loc_08B4

loc_09AE:
  0009AE  4efa018a             jmp      loc_0B3A(pc)

loc_09B2:
  0009B2  206efff4             movea.l  -$c(a6), a0
  0009B6  2d680024ffec         move.l   $24(a0), -$14(a6)
  0009BC  206efff4             movea.l  -$c(a6), a0
  0009C0  2d680028ffe0         move.l   $28(a0), -$20(a6)
  0009C6  206efff0             movea.l  -$10(a6), a0
  0009CA  226efff0             movea.l  -$10(a6), a1
  0009CE  3028000a             move.w   $a(a0), d0
  0009D2  c1e9000c             muls.w   $c(a1), d0
  0009D6  b0aeffd8             cmp.l    -$28(a6), d0
  0009DA  660000ba             bne.w    loc_0A96
  0009DE  2e2effe4             move.l   -$1c(a6), d7
  0009E2  6604                 bne.b    loc_09E8
  0009E4  2e2effe0             move.l   -$20(a6), d7

loc_09E8:
  0009E8  6604                 bne.b    loc_09EE
  0009EA  2e2effdc             move.l   -$24(a6), d7

loc_09EE:
  0009EE  660c                 bne.b    loc_09FC
  0009F0  206efff4             movea.l  -$c(a6), a0
  0009F4  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_09FC:
  0009FC  660c                 bne.b    loc_0A0A
  0009FE  206efff4             movea.l  -$c(a6), a0
  000A02  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_0A0A:
  000A0A  660c                 bne.b    loc_0A18
  000A0C  206efff4             movea.l  -$c(a6), a0
  000A10  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_0A18:
  000A18  6600007c             bne.w    loc_0A96
  000A1C  206efff0             movea.l  -$10(a6), a0
  000A20  30280004             move.w   $4(a0), d0
  000A24  48c0                 ext.l    d0
  000A26  2d40ffcc             move.l   d0, -$34(a6)
  000A2A  202effcc             move.l   -$34(a6), d0
  000A2E  e280                 asr.l    #$1, d0
  000A30  2d40ffcc             move.l   d0, -$34(a6)
  000A34  206efff0             movea.l  -$10(a6), a0
  000A38  3028000a             move.w   $a(a0), d0
  000A3C  48c0                 ext.l    d0
  000A3E  222effcc             move.l   -$34(a6), d1
  000A42  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000A46  2d41ffcc             move.l   d1, -$34(a6)
  000A4A  06ae0000000efff0     addi.l   #$e, -$10(a6)
  000A52  06ae0000000effec     addi.l   #$e, -$14(a6)
  000A5A  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_0A62:
  000A62  53aeffcc             subq.l   #$1, -$34(a6)
  000A66  202effcc             move.l   -$34(a6), d0
  000A6A  5280                 addq.l   #$1, d0
  000A6C  4a80                 tst.l    d0
  000A6E  67000022             beq.w    loc_0A92
  000A72  206efff0             movea.l  -$10(a6), a0
  000A76  226effec             movea.l  -$14(a6), a1
  000A7A  3010                 move.w   (a0), d0
  000A7C  c051                 and.w    (a1), d0
  000A7E  206effe8             movea.l  -$18(a6), a0
  000A82  3080                 move.w   d0, (a0)
  000A84  54aefff0             addq.l   #$2, -$10(a6)
  000A88  54aeffec             addq.l   #$2, -$14(a6)
  000A8C  54aeffe8             addq.l   #$2, -$18(a6)
  000A90  60d0                 bra.b    loc_0A62

loc_0A92:
  000A92  4efa00a6             jmp      loc_0B3A(pc)

loc_0A96:
  000A96  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_0A9A:
  000A9A  53aeffd8             subq.l   #$1, -$28(a6)
  000A9E  202effd8             move.l   -$28(a6), d0
  000AA2  5280                 addq.l   #$1, d0
  000AA4  4a80                 tst.l    d0
  000AA6  67000062             beq.w    loc_0B0A
  000AAA  202efff0             move.l   -$10(a6), d0
  000AAE  222effe4             move.l   -$1c(a6), d1
  000AB2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000AB6  4a80                 tst.l    d0
  000AB8  670e                 beq.b    loc_0AC8
  000ABA  202effec             move.l   -$14(a6), d0
  000ABE  222effe0             move.l   -$20(a6), d1
  000AC2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000AC6  4a80                 tst.l    d0

loc_0AC8:
  000AC8  56c0                 sne.b    d0
  000ACA  4400                 neg.b    d0
  000ACC  4880                 ext.w    d0
  000ACE  48c0                 ext.l    d0
  000AD0  2d40ffcc             move.l   d0, -$34(a6)
  000AD4  202effe8             move.l   -$18(a6), d0
  000AD8  222effdc             move.l   -$24(a6), d1
  000ADC  242effcc             move.l   -$34(a6), d2
  000AE0  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000AE4  206efff4             movea.l  -$c(a6), a0
  000AE8  2028000c             move.l   $c(a0), d0
  000AEC  d1aeffdc             add.l    d0, -$24(a6)
  000AF0  206efff4             movea.l  -$c(a6), a0
  000AF4  2028001c             move.l   $1c(a0), d0
  000AF8  d1aeffe4             add.l    d0, -$1c(a6)
  000AFC  206efff4             movea.l  -$c(a6), a0
  000B00  2028002c             move.l   $2c(a0), d0
  000B04  d1aeffe0             add.l    d0, -$20(a6)
  000B08  6090                 bra.b    loc_0A9A

loc_0B0A:
  000B0A  4efa002e             jmp      loc_0B3A(pc)

loc_0B0E:
  000B0E  700c                 moveq    #$c, d0
  000B10  6000f612             bra.w    loc_0124
  000B14  4efa0024             jmp      loc_0B3A(pc)

loc_0B18:
  000B18  0680fffffffe         addi.l   #$fffffffe, d0
  000B1E  6700fcd4             beq.w    loc_07F4
  000B22  5380                 subq.l   #$1, d0
  000B24  6700fd72             beq.w    loc_0898
  000B28  04800000000a         subi.l   #$a, d0
  000B2E  6700fe82             beq.w    loc_09B2
  000B32  5380                 subq.l   #$1, d0
  000B34  6700fe7c             beq.w    loc_09B2
  000B38  60d4                 bra.b    loc_0B0E

loc_0B3A:
  000B3A  4efa002e             jmp      loc_0B6A(pc)

loc_0B3E:
  000B3E  700c                 moveq    #$c, d0
  000B40  6000f5e2             bra.w    loc_0124
  000B44  4efa0024             jmp      loc_0B6A(pc)

loc_0B48:
  000B48  0680fffffffe         addi.l   #$fffffffe, d0
  000B4E  6700f570             beq.w    loc_00C0
  000B52  5380                 subq.l   #$1, d0
  000B54  6700f846             beq.w    loc_039C
  000B58  04800000000a         subi.l   #$a, d0
  000B5E  6700fc74             beq.w    loc_07D4
  000B62  5380                 subq.l   #$1, d0
  000B64  6700fc6e             beq.w    loc_07D4
  000B68  60d4                 bra.b    loc_0B3E

loc_0B6A:
  000B6A  4efa001e             jmp      loc_0B8A(pc)

loc_0B6E:
  000B6E  700c                 moveq    #$c, d0
  000B70  6000f5b2             bra.w    loc_0124
  000B74  4efa0014             jmp      loc_0B8A(pc)

loc_0B78:
  000B78  0680fffffff3         addi.l   #$fffffff3, d0
  000B7E  6700f520             beq.w    loc_00A0
  000B82  5380                 subq.l   #$1, d0
  000B84  6700f51a             beq.w    loc_00A0
  000B88  60e4                 bra.b    loc_0B6E

loc_0B8A:
  000B8A  4280                 clr.l    d0
  000B8C  6000f596             bra.w    loc_0124

JT216:
  000B90  4e56ffa2             link.w   a6, #$ffa2
  000B94  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000B9A  41edf130             lea.l    -$ed0(a5), a0
  000B9E  302df12e             move.w   -$ed2(a5), d0
  000BA2  c1fc019a             muls.w   #$19a, d0
  000BA6  d1c0                 adda.l   d0, a0
  000BA8  2d680142ffca         move.l   $142(a0), -$36(a6)
  000BAE  2d680146ffce         move.l   $146(a0), -$32(a6)
  000BB4  3d68014affd2         move.w   $14a(a0), -$2e(a6)
  000BBA  206efff4             movea.l  -$c(a6), a0
  000BBE  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000BC4  206efff4             movea.l  -$c(a6), a0
  000BC8  2010                 move.l   (a0), d0
  000BCA  4efa07ca             jmp      loc_1396(pc)

loc_0BCE:
  000BCE  206efff4             movea.l  -$c(a6), a0
  000BD2  2d680004ffe8         move.l   $4(a0), -$18(a6)
  000BD8  206efff4             movea.l  -$c(a6), a0
  000BDC  2d680008ffdc         move.l   $8(a0), -$24(a6)
  000BE2  206efff4             movea.l  -$c(a6), a0
  000BE6  20280010             move.l   $10(a0), d0
  000BEA  4efa0774             jmp      loc_1360(pc)

loc_0BEE:
  000BEE  206efff4             movea.l  -$c(a6), a0
  000BF2  226efff4             movea.l  -$c(a6), a1
  000BF6  20680014             movea.l  $14(a0), a0
  000BFA  d1e90018             adda.l   $18(a1), a0
  000BFE  2d48fff0             move.l   a0, -$10(a6)
  000C02  206efff4             movea.l  -$c(a6), a0
  000C06  0ca8000000010020     cmpi.l   #$1, $20(a0)
  000C0E  67000008             beq.w    loc_0C18
  000C12  700c                 moveq    #$c, d0

loc_0C14:
  000C14  4e5e                 unlk     a6
  000C16  4e75                 rts

loc_0C18:
  000C18  206efff4             movea.l  -$c(a6), a0
  000C1C  226efff4             movea.l  -$c(a6), a1
  000C20  20680024             movea.l  $24(a0), a0
  000C24  d1e90028             adda.l   $28(a1), a0
  000C28  2d48ffec             move.l   a0, -$14(a6)
  000C2C  206efff0             movea.l  -$10(a6), a0
  000C30  226effec             movea.l  -$14(a6), a1
  000C34  1410                 move.b   (a0), d2
  000C36  b411                 cmp.b    (a1), d2
  000C38  57c0                 seq.b    d0
  000C3A  4400                 neg.b    d0
  000C3C  4880                 ext.w    d0
  000C3E  48c0                 ext.l    d0
  000C40  2200                 move.l   d0, d1
  000C42  202effe8             move.l   -$18(a6), d0
  000C46  2401                 move.l   d1, d2
  000C48  222effdc             move.l   -$24(a6), d1
  000C4C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000C50  4efa0736             jmp      loc_1388(pc)

loc_0C54:
  000C54  206efff4             movea.l  -$c(a6), a0
  000C58  226efff4             movea.l  -$c(a6), a1
  000C5C  20290018             move.l   $18(a1), d0
  000C60  e588                 lsl.l    #$2, d0
  000C62  20680014             movea.l  $14(a0), a0
  000C66  d1c0                 adda.l   d0, a0
  000C68  2d48fff0             move.l   a0, -$10(a6)
  000C6C  206efff4             movea.l  -$c(a6), a0
  000C70  20280020             move.l   $20(a0), d0
  000C74  4efa01b4             jmp      loc_0E2A(pc)

loc_0C78:
  000C78  206efff4             movea.l  -$c(a6), a0
  000C7C  226efff4             movea.l  -$c(a6), a1
  000C80  20290028             move.l   $28(a1), d0
  000C84  e588                 lsl.l    #$2, d0
  000C86  20680024             movea.l  $24(a0), a0
  000C8A  d1c0                 adda.l   d0, a0
  000C8C  2d48ffec             move.l   a0, -$14(a6)

loc_0C90:
  000C90  53aeffd8             subq.l   #$1, -$28(a6)
  000C94  202effd8             move.l   -$28(a6), d0
  000C98  5280                 addq.l   #$1, d0
  000C9A  4a80                 tst.l    d0
  000C9C  67000050             beq.w    loc_0CEE
  000CA0  206efff0             movea.l  -$10(a6), a0
  000CA4  226effec             movea.l  -$14(a6), a1
  000CA8  2410                 move.l   (a0), d2
  000CAA  b491                 cmp.l    (a1), d2
  000CAC  5fc0                 sle.b    d0
  000CAE  4400                 neg.b    d0
  000CB0  4880                 ext.w    d0
  000CB2  48c0                 ext.l    d0
  000CB4  2200                 move.l   d0, d1
  000CB6  202effe8             move.l   -$18(a6), d0
  000CBA  2401                 move.l   d1, d2
  000CBC  222effdc             move.l   -$24(a6), d1
  000CC0  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000CC4  206efff4             movea.l  -$c(a6), a0
  000CC8  2028000c             move.l   $c(a0), d0
  000CCC  d1aeffdc             add.l    d0, -$24(a6)
  000CD0  206efff4             movea.l  -$c(a6), a0
  000CD4  2028001c             move.l   $1c(a0), d0
  000CD8  e588                 lsl.l    #$2, d0
  000CDA  d1aefff0             add.l    d0, -$10(a6)
  000CDE  206efff4             movea.l  -$c(a6), a0
  000CE2  2028002c             move.l   $2c(a0), d0
  000CE6  e588                 lsl.l    #$2, d0
  000CE8  d1aeffec             add.l    d0, -$14(a6)
  000CEC  60a2                 bra.b    loc_0C90

loc_0CEE:
  000CEE  4efa015c             jmp      loc_0E4C(pc)

loc_0CF2:
  000CF2  206efff4             movea.l  -$c(a6), a0
  000CF6  226efff4             movea.l  -$c(a6), a1
  000CFA  700a                 moveq    #$a, d0
  000CFC  22290028             move.l   $28(a1), d1
  000D00  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000D04  20680024             movea.l  $24(a0), a0
  000D08  d1c1                 adda.l   d1, a0
  000D0A  2d48ffec             move.l   a0, -$14(a6)

loc_0D0E:
  000D0E  53aeffd8             subq.l   #$1, -$28(a6)
  000D12  202effd8             move.l   -$28(a6), d0
  000D16  5280                 addq.l   #$1, d0
  000D18  4a80                 tst.l    d0
  000D1A  67000088             beq.w    loc_0DA4
  000D1E  206efff0             movea.l  -$10(a6), a0
  000D22  226effec             movea.l  -$14(a6), a1
  000D26  2d51ffa2             move.l   (a1), -$5e(a6)
  000D2A  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  000D30  3d690008ffaa         move.w   $8(a1), -$56(a6)
  000D36  486effca             pea.l    -$36(a6)
  000D3A  486effa2             pea.l    -$5e(a6)
  000D3E  4267                 clr.w    -(a7)
  000D40  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000D42  2010                 move.l   (a0), d0
  000D44  41eeffac             lea.l    -$54(a6), a0
  000D48  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000D4C  2f08                 move.l   a0, -(a7)
  000D4E  486effa2             pea.l    -$5e(a6)
  000D52  3f3c000a             move.w   #$a, -(a7)
  000D56  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000D58  5cc0                 sge.b    d0
  000D5A  4400                 neg.b    d0
  000D5C  4880                 ext.w    d0
  000D5E  48c0                 ext.l    d0
  000D60  2d40ffd4             move.l   d0, -$2c(a6)
  000D64  202effe8             move.l   -$18(a6), d0
  000D68  222effdc             move.l   -$24(a6), d1
  000D6C  242effd4             move.l   -$2c(a6), d2
  000D70  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000D74  206efff4             movea.l  -$c(a6), a0
  000D78  2028000c             move.l   $c(a0), d0
  000D7C  d1aeffdc             add.l    d0, -$24(a6)
  000D80  206efff4             movea.l  -$c(a6), a0
  000D84  2028001c             move.l   $1c(a0), d0
  000D88  e588                 lsl.l    #$2, d0
  000D8A  d1aefff0             add.l    d0, -$10(a6)
  000D8E  206efff4             movea.l  -$c(a6), a0
  000D92  700a                 moveq    #$a, d0
  000D94  2228002c             move.l   $2c(a0), d1
  000D98  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000D9C  d3aeffec             add.l    d1, -$14(a6)
  000DA0  6000ff6c             bra.w    loc_0D0E

loc_0DA4:
  000DA4  4efa00a6             jmp      loc_0E4C(pc)

loc_0DA8:
  000DA8  206efff4             movea.l  -$c(a6), a0
  000DAC  2d680024ffec         move.l   $24(a0), -$14(a6)
  000DB2  206efff4             movea.l  -$c(a6), a0
  000DB6  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0DBC:
  000DBC  53aeffd8             subq.l   #$1, -$28(a6)
  000DC0  202effd8             move.l   -$28(a6), d0
  000DC4  5280                 addq.l   #$1, d0
  000DC6  4a80                 tst.l    d0
  000DC8  67000052             beq.w    loc_0E1C
  000DCC  202effec             move.l   -$14(a6), d0
  000DD0  222effe0             move.l   -$20(a6), d1
  000DD4  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000DD8  206efff0             movea.l  -$10(a6), a0
  000DDC  b090                 cmp.l    (a0), d0
  000DDE  5cc0                 sge.b    d0
  000DE0  4400                 neg.b    d0
  000DE2  4880                 ext.w    d0
  000DE4  48c0                 ext.l    d0
  000DE6  2400                 move.l   d0, d2
  000DE8  202effe8             move.l   -$18(a6), d0
  000DEC  222effdc             move.l   -$24(a6), d1
  000DF0  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000DF4  206efff4             movea.l  -$c(a6), a0
  000DF8  2028000c             move.l   $c(a0), d0
  000DFC  d1aeffdc             add.l    d0, -$24(a6)
  000E00  206efff4             movea.l  -$c(a6), a0
  000E04  2028001c             move.l   $1c(a0), d0
  000E08  e588                 lsl.l    #$2, d0
  000E0A  d1aefff0             add.l    d0, -$10(a6)
  000E0E  206efff4             movea.l  -$c(a6), a0
  000E12  2028002c             move.l   $2c(a0), d0
  000E16  d1aeffe0             add.l    d0, -$20(a6)
  000E1A  60a0                 bra.b    loc_0DBC

loc_0E1C:
  000E1C  4efa002e             jmp      loc_0E4C(pc)

loc_0E20:
  000E20  700c                 moveq    #$c, d0
  000E22  6000fdf0             bra.w    loc_0C14
  000E26  4efa0024             jmp      loc_0E4C(pc)

loc_0E2A:
  000E2A  0680fffffffe         addi.l   #$fffffffe, d0
  000E30  6700fe46             beq.w    loc_0C78
  000E34  5380                 subq.l   #$1, d0
  000E36  6700feba             beq.w    loc_0CF2
  000E3A  04800000000a         subi.l   #$a, d0
  000E40  6700ff66             beq.w    loc_0DA8
  000E44  5380                 subq.l   #$1, d0
  000E46  6700ff60             beq.w    loc_0DA8
  000E4A  60d4                 bra.b    loc_0E20

loc_0E4C:
  000E4C  4efa053a             jmp      loc_1388(pc)

loc_0E50:
  000E50  206efff4             movea.l  -$c(a6), a0
  000E54  226efff4             movea.l  -$c(a6), a1
  000E58  700a                 moveq    #$a, d0
  000E5A  22290018             move.l   $18(a1), d1
  000E5E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000E62  20680014             movea.l  $14(a0), a0
  000E66  d1c1                 adda.l   d1, a0
  000E68  2d48fff0             move.l   a0, -$10(a6)
  000E6C  206efff4             movea.l  -$c(a6), a0
  000E70  20280020             move.l   $20(a0), d0
  000E74  4efa01fc             jmp      loc_1072(pc)

loc_0E78:
  000E78  206efff4             movea.l  -$c(a6), a0
  000E7C  226efff4             movea.l  -$c(a6), a1
  000E80  20290028             move.l   $28(a1), d0
  000E84  e588                 lsl.l    #$2, d0
  000E86  20680024             movea.l  $24(a0), a0
  000E8A  d1c0                 adda.l   d0, a0
  000E8C  2d48ffec             move.l   a0, -$14(a6)

loc_0E90:
  000E90  53aeffd8             subq.l   #$1, -$28(a6)
  000E94  202effd8             move.l   -$28(a6), d0
  000E98  5280                 addq.l   #$1, d0
  000E9A  4a80                 tst.l    d0
  000E9C  67000088             beq.w    loc_0F26
  000EA0  206efff0             movea.l  -$10(a6), a0
  000EA4  2d50ffa2             move.l   (a0), -$5e(a6)
  000EA8  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  000EAE  3d680008ffaa         move.w   $8(a0), -$56(a6)
  000EB4  486effca             pea.l    -$36(a6)
  000EB8  486effa2             pea.l    -$5e(a6)
  000EBC  4267                 clr.w    -(a7)
  000EBE  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000EC0  206effec             movea.l  -$14(a6), a0
  000EC4  2010                 move.l   (a0), d0
  000EC6  41eeffac             lea.l    -$54(a6), a0
  000ECA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000ECE  2f08                 move.l   a0, -(a7)
  000ED0  486effa2             pea.l    -$5e(a6)
  000ED4  3f3c000a             move.w   #$a, -(a7)
  000ED8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000EDA  53c0                 sls.b    d0
  000EDC  4400                 neg.b    d0
  000EDE  4880                 ext.w    d0
  000EE0  48c0                 ext.l    d0
  000EE2  2d40ffd4             move.l   d0, -$2c(a6)
  000EE6  202effe8             move.l   -$18(a6), d0
  000EEA  222effdc             move.l   -$24(a6), d1
  000EEE  242effd4             move.l   -$2c(a6), d2
  000EF2  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000EF6  206efff4             movea.l  -$c(a6), a0
  000EFA  2028000c             move.l   $c(a0), d0
  000EFE  d1aeffdc             add.l    d0, -$24(a6)
  000F02  206efff4             movea.l  -$c(a6), a0
  000F06  700a                 moveq    #$a, d0
  000F08  2228001c             move.l   $1c(a0), d1
  000F0C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F10  d3aefff0             add.l    d1, -$10(a6)
  000F14  206efff4             movea.l  -$c(a6), a0
  000F18  2028002c             move.l   $2c(a0), d0
  000F1C  e588                 lsl.l    #$2, d0
  000F1E  d1aeffec             add.l    d0, -$14(a6)
  000F22  6000ff6c             bra.w    loc_0E90

loc_0F26:
  000F26  4efa016c             jmp      loc_1094(pc)

loc_0F2A:
  000F2A  206efff4             movea.l  -$c(a6), a0
  000F2E  226efff4             movea.l  -$c(a6), a1
  000F32  700a                 moveq    #$a, d0
  000F34  22290028             move.l   $28(a1), d1
  000F38  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F3C  20680024             movea.l  $24(a0), a0
  000F40  d1c1                 adda.l   d1, a0
  000F42  2d48ffec             move.l   a0, -$14(a6)

loc_0F46:
  000F46  53aeffd8             subq.l   #$1, -$28(a6)
  000F4A  202effd8             move.l   -$28(a6), d0
  000F4E  5280                 addq.l   #$1, d0
  000F50  4a80                 tst.l    d0
  000F52  67000082             beq.w    loc_0FD6
  000F56  206efff0             movea.l  -$10(a6), a0
  000F5A  226effec             movea.l  -$14(a6), a1
  000F5E  2d51ffa2             move.l   (a1), -$5e(a6)
  000F62  2d690004ffa6         move.l   $4(a1), -$5a(a6)
  000F68  3d690008ffaa         move.w   $8(a1), -$56(a6)
  000F6E  486effca             pea.l    -$36(a6)
  000F72  486effa2             pea.l    -$5e(a6)
  000F76  4267                 clr.w    -(a7)
  000F78  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000F7A  486effa2             pea.l    -$5e(a6)
  000F7E  4850                 pea.l    (a0)
  000F80  3f3c000a             move.w   #$a, -(a7)
  000F84  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000F86  53c0                 sls.b    d0
  000F88  4400                 neg.b    d0
  000F8A  4880                 ext.w    d0
  000F8C  48c0                 ext.l    d0
  000F8E  2d40ffd4             move.l   d0, -$2c(a6)
  000F92  202effe8             move.l   -$18(a6), d0
  000F96  222effdc             move.l   -$24(a6), d1
  000F9A  242effd4             move.l   -$2c(a6), d2
  000F9E  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000FA2  206efff4             movea.l  -$c(a6), a0
  000FA6  2028000c             move.l   $c(a0), d0
  000FAA  d1aeffdc             add.l    d0, -$24(a6)
  000FAE  206efff4             movea.l  -$c(a6), a0
  000FB2  700a                 moveq    #$a, d0
  000FB4  2228001c             move.l   $1c(a0), d1
  000FB8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000FBC  d3aefff0             add.l    d1, -$10(a6)
  000FC0  206efff4             movea.l  -$c(a6), a0
  000FC4  700a                 moveq    #$a, d0
  000FC6  2228002c             move.l   $2c(a0), d1
  000FCA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000FCE  d3aeffec             add.l    d1, -$14(a6)
  000FD2  6000ff72             bra.w    loc_0F46

loc_0FD6:
  000FD6  4efa00bc             jmp      loc_1094(pc)

loc_0FDA:
  000FDA  206efff4             movea.l  -$c(a6), a0
  000FDE  2d680024ffec         move.l   $24(a0), -$14(a6)
  000FE4  206efff4             movea.l  -$c(a6), a0
  000FE8  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0FEE:
  000FEE  53aeffd8             subq.l   #$1, -$28(a6)
  000FF2  202effd8             move.l   -$28(a6), d0
  000FF6  5280                 addq.l   #$1, d0
  000FF8  4a80                 tst.l    d0
  000FFA  67000068             beq.w    loc_1064
  000FFE  202effec             move.l   -$14(a6), d0
  001002  222effe0             move.l   -$20(a6), d1
  001006  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00100A  206efff0             movea.l  -$10(a6), a0
  00100E  2248                 movea.l  a0, a1
  001010  41eeffa2             lea.l    -$5e(a6), a0
  001014  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001018  2f08                 move.l   a0, -(a7)
  00101A  4851                 pea.l    (a1)
  00101C  3f3c000a             move.w   #$a, -(a7)
  001020  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001022  53c0                 sls.b    d0
  001024  4400                 neg.b    d0
  001026  4880                 ext.w    d0
  001028  48c0                 ext.l    d0
  00102A  2400                 move.l   d0, d2
  00102C  202effe8             move.l   -$18(a6), d0
  001030  222effdc             move.l   -$24(a6), d1
  001034  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001038  206efff4             movea.l  -$c(a6), a0
  00103C  2028000c             move.l   $c(a0), d0
  001040  d1aeffdc             add.l    d0, -$24(a6)
  001044  206efff4             movea.l  -$c(a6), a0
  001048  700a                 moveq    #$a, d0
  00104A  2228001c             move.l   $1c(a0), d1
  00104E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001052  d3aefff0             add.l    d1, -$10(a6)
  001056  206efff4             movea.l  -$c(a6), a0
  00105A  2028002c             move.l   $2c(a0), d0
  00105E  d1aeffe0             add.l    d0, -$20(a6)
  001062  608a                 bra.b    loc_0FEE

loc_1064:
  001064  4efa002e             jmp      loc_1094(pc)

loc_1068:
  001068  700c                 moveq    #$c, d0
  00106A  6000fba8             bra.w    loc_0C14
  00106E  4efa0024             jmp      loc_1094(pc)

loc_1072:
  001072  0680fffffffe         addi.l   #$fffffffe, d0
  001078  6700fdfe             beq.w    loc_0E78
  00107C  5380                 subq.l   #$1, d0
  00107E  6700feaa             beq.w    loc_0F2A
  001082  04800000000a         subi.l   #$a, d0
  001088  6700ff50             beq.w    loc_0FDA
  00108C  5380                 subq.l   #$1, d0
  00108E  6700ff4a             beq.w    loc_0FDA
  001092  60d4                 bra.b    loc_1068

loc_1094:
  001094  4efa02f2             jmp      loc_1388(pc)

loc_1098:
  001098  206efff4             movea.l  -$c(a6), a0
  00109C  2d680014fff0         move.l   $14(a0), -$10(a6)
  0010A2  206efff4             movea.l  -$c(a6), a0
  0010A6  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0010AC  206efff4             movea.l  -$c(a6), a0
  0010B0  20280020             move.l   $20(a0), d0
  0010B4  4efa027a             jmp      loc_1330(pc)

loc_10B8:
  0010B8  206efff4             movea.l  -$c(a6), a0
  0010BC  226efff4             movea.l  -$c(a6), a1
  0010C0  20290028             move.l   $28(a1), d0
  0010C4  e588                 lsl.l    #$2, d0
  0010C6  20680024             movea.l  $24(a0), a0
  0010CA  d1c0                 adda.l   d0, a0
  0010CC  2d48ffec             move.l   a0, -$14(a6)

loc_10D0:
  0010D0  53aeffd8             subq.l   #$1, -$28(a6)
  0010D4  202effd8             move.l   -$28(a6), d0
  0010D8  5280                 addq.l   #$1, d0
  0010DA  4a80                 tst.l    d0
  0010DC  67000052             beq.w    loc_1130
  0010E0  202efff0             move.l   -$10(a6), d0
  0010E4  222effe4             move.l   -$1c(a6), d1
  0010E8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0010EC  206effec             movea.l  -$14(a6), a0
  0010F0  b090                 cmp.l    (a0), d0
  0010F2  5fc0                 sle.b    d0
  0010F4  4400                 neg.b    d0
  0010F6  4880                 ext.w    d0
  0010F8  48c0                 ext.l    d0
  0010FA  2400                 move.l   d0, d2
  0010FC  202effe8             move.l   -$18(a6), d0
  001100  222effdc             move.l   -$24(a6), d1
  001104  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001108  206efff4             movea.l  -$c(a6), a0
  00110C  2028000c             move.l   $c(a0), d0
  001110  d1aeffdc             add.l    d0, -$24(a6)
  001114  206efff4             movea.l  -$c(a6), a0
  001118  2028001c             move.l   $1c(a0), d0
  00111C  d1aeffe4             add.l    d0, -$1c(a6)
  001120  206efff4             movea.l  -$c(a6), a0
  001124  2028002c             move.l   $2c(a0), d0
  001128  e588                 lsl.l    #$2, d0
  00112A  d1aeffec             add.l    d0, -$14(a6)
  00112E  60a0                 bra.b    loc_10D0

loc_1130:
  001130  4efa0220             jmp      loc_1352(pc)

loc_1134:
  001134  206efff4             movea.l  -$c(a6), a0
  001138  226efff4             movea.l  -$c(a6), a1
  00113C  700a                 moveq    #$a, d0
  00113E  22290028             move.l   $28(a1), d1
  001142  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001146  20680024             movea.l  $24(a0), a0
  00114A  d1c1                 adda.l   d1, a0
  00114C  2d48ffec             move.l   a0, -$14(a6)

loc_1150:
  001150  53aeffd8             subq.l   #$1, -$28(a6)
  001154  202effd8             move.l   -$28(a6), d0
  001158  5280                 addq.l   #$1, d0
  00115A  4a80                 tst.l    d0
  00115C  67000068             beq.w    loc_11C6
  001160  202efff0             move.l   -$10(a6), d0
  001164  222effe4             move.l   -$1c(a6), d1
  001168  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00116C  206effec             movea.l  -$14(a6), a0
  001170  2248                 movea.l  a0, a1
  001172  41eeffa2             lea.l    -$5e(a6), a0
  001176  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00117A  2f08                 move.l   a0, -(a7)
  00117C  4851                 pea.l    (a1)
  00117E  3f3c000a             move.w   #$a, -(a7)
  001182  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001184  5cc0                 sge.b    d0
  001186  4400                 neg.b    d0
  001188  4880                 ext.w    d0
  00118A  48c0                 ext.l    d0
  00118C  2400                 move.l   d0, d2
  00118E  202effe8             move.l   -$18(a6), d0
  001192  222effdc             move.l   -$24(a6), d1
  001196  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00119A  206efff4             movea.l  -$c(a6), a0
  00119E  2028000c             move.l   $c(a0), d0
  0011A2  d1aeffdc             add.l    d0, -$24(a6)
  0011A6  206efff4             movea.l  -$c(a6), a0
  0011AA  2028001c             move.l   $1c(a0), d0
  0011AE  d1aeffe4             add.l    d0, -$1c(a6)
  0011B2  206efff4             movea.l  -$c(a6), a0
  0011B6  700a                 moveq    #$a, d0
  0011B8  2228002c             move.l   $2c(a0), d1
  0011BC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0011C0  d3aeffec             add.l    d1, -$14(a6)
  0011C4  608a                 bra.b    loc_1150

loc_11C6:
  0011C6  4efa018a             jmp      loc_1352(pc)

loc_11CA:
  0011CA  206efff4             movea.l  -$c(a6), a0
  0011CE  2d680024ffec         move.l   $24(a0), -$14(a6)
  0011D4  206efff4             movea.l  -$c(a6), a0
  0011D8  2d680028ffe0         move.l   $28(a0), -$20(a6)
  0011DE  206efff0             movea.l  -$10(a6), a0
  0011E2  226efff0             movea.l  -$10(a6), a1
  0011E6  3028000a             move.w   $a(a0), d0
  0011EA  c1e9000c             muls.w   $c(a1), d0
  0011EE  b0aeffd8             cmp.l    -$28(a6), d0
  0011F2  660000c0             bne.w    loc_12B4
  0011F6  2e2effe4             move.l   -$1c(a6), d7
  0011FA  6604                 bne.b    loc_1200
  0011FC  2e2effe0             move.l   -$20(a6), d7

loc_1200:
  001200  6604                 bne.b    loc_1206
  001202  2e2effdc             move.l   -$24(a6), d7

loc_1206:
  001206  660c                 bne.b    loc_1214
  001208  206efff4             movea.l  -$c(a6), a0
  00120C  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_1214:
  001214  660c                 bne.b    loc_1222
  001216  206efff4             movea.l  -$c(a6), a0
  00121A  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_1222:
  001222  660c                 bne.b    loc_1230
  001224  206efff4             movea.l  -$c(a6), a0
  001228  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_1230:
  001230  66000082             bne.w    loc_12B4
  001234  206efff0             movea.l  -$10(a6), a0
  001238  30280004             move.w   $4(a0), d0
  00123C  48c0                 ext.l    d0
  00123E  2d40ffd4             move.l   d0, -$2c(a6)
  001242  202effd4             move.l   -$2c(a6), d0
  001246  e280                 asr.l    #$1, d0
  001248  2d40ffd4             move.l   d0, -$2c(a6)
  00124C  206efff0             movea.l  -$10(a6), a0
  001250  3028000a             move.w   $a(a0), d0
  001254  48c0                 ext.l    d0
  001256  222effd4             move.l   -$2c(a6), d1
  00125A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00125E  2d41ffd4             move.l   d1, -$2c(a6)
  001262  06ae0000000efff0     addi.l   #$e, -$10(a6)
  00126A  06ae0000000effec     addi.l   #$e, -$14(a6)
  001272  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_127A:
  00127A  53aeffd4             subq.l   #$1, -$2c(a6)
  00127E  202effd4             move.l   -$2c(a6), d0
  001282  5280                 addq.l   #$1, d0
  001284  4a80                 tst.l    d0
  001286  67000028             beq.w    loc_12B0
  00128A  206efff0             movea.l  -$10(a6), a0
  00128E  226effec             movea.l  -$14(a6), a1
  001292  3011                 move.w   (a1), d0
  001294  4640                 not.w    d0
  001296  3210                 move.w   (a0), d1
  001298  c240                 and.w    d0, d1
  00129A  4641                 not.w    d1
  00129C  206effe8             movea.l  -$18(a6), a0
  0012A0  3081                 move.w   d1, (a0)
  0012A2  54aefff0             addq.l   #$2, -$10(a6)
  0012A6  54aeffec             addq.l   #$2, -$14(a6)
  0012AA  54aeffe8             addq.l   #$2, -$18(a6)
  0012AE  60ca                 bra.b    loc_127A

loc_12B0:
  0012B0  4efa00a0             jmp      loc_1352(pc)

loc_12B4:
  0012B4  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_12B8:
  0012B8  53aeffd8             subq.l   #$1, -$28(a6)
  0012BC  202effd8             move.l   -$28(a6), d0
  0012C0  5280                 addq.l   #$1, d0
  0012C2  4a80                 tst.l    d0
  0012C4  6700005c             beq.w    loc_1322
  0012C8  202effec             move.l   -$14(a6), d0
  0012CC  222effe0             move.l   -$20(a6), d1
  0012D0  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0012D4  2f00                 move.l   d0, -(a7)
  0012D6  202efff0             move.l   -$10(a6), d0
  0012DA  222effe4             move.l   -$1c(a6), d1
  0012DE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0012E2  221f                 move.l   (a7)+, d1
  0012E4  b280                 cmp.l    d0, d1
  0012E6  5cc0                 sge.b    d0
  0012E8  4400                 neg.b    d0
  0012EA  4880                 ext.w    d0
  0012EC  48c0                 ext.l    d0
  0012EE  2400                 move.l   d0, d2
  0012F0  202effe8             move.l   -$18(a6), d0
  0012F4  222effdc             move.l   -$24(a6), d1
  0012F8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0012FC  206efff4             movea.l  -$c(a6), a0
  001300  2028000c             move.l   $c(a0), d0
  001304  d1aeffdc             add.l    d0, -$24(a6)
  001308  206efff4             movea.l  -$c(a6), a0
  00130C  2028001c             move.l   $1c(a0), d0
  001310  d1aeffe4             add.l    d0, -$1c(a6)
  001314  206efff4             movea.l  -$c(a6), a0
  001318  2028002c             move.l   $2c(a0), d0
  00131C  d1aeffe0             add.l    d0, -$20(a6)
  001320  6096                 bra.b    loc_12B8

loc_1322:
  001322  4efa002e             jmp      loc_1352(pc)

loc_1326:
  001326  700c                 moveq    #$c, d0
  001328  6000f8ea             bra.w    loc_0C14
  00132C  4efa0024             jmp      loc_1352(pc)

loc_1330:
  001330  0680fffffffe         addi.l   #$fffffffe, d0
  001336  6700fd80             beq.w    loc_10B8
  00133A  5380                 subq.l   #$1, d0
  00133C  6700fdf6             beq.w    loc_1134
  001340  04800000000a         subi.l   #$a, d0
  001346  6700fe82             beq.w    loc_11CA
  00134A  5380                 subq.l   #$1, d0
  00134C  6700fe7c             beq.w    loc_11CA
  001350  60d4                 bra.b    loc_1326

loc_1352:
  001352  4efa0034             jmp      loc_1388(pc)

loc_1356:
  001356  700c                 moveq    #$c, d0
  001358  6000f8ba             bra.w    loc_0C14
  00135C  4efa002a             jmp      loc_1388(pc)

loc_1360:
  001360  0680ffffffff         addi.l   #$ffffffff, d0
  001366  6700f886             beq.w    loc_0BEE
  00136A  5380                 subq.l   #$1, d0
  00136C  6700f8e6             beq.w    loc_0C54
  001370  5380                 subq.l   #$1, d0
  001372  6700fadc             beq.w    loc_0E50
  001376  04800000000a         subi.l   #$a, d0
  00137C  6700fd1a             beq.w    loc_1098
  001380  5380                 subq.l   #$1, d0
  001382  6700fd14             beq.w    loc_1098
  001386  60ce                 bra.b    loc_1356

loc_1388:
  001388  4efa001e             jmp      loc_13A8(pc)

loc_138C:
  00138C  700c                 moveq    #$c, d0
  00138E  6000f884             bra.w    loc_0C14
  001392  4efa0014             jmp      loc_13A8(pc)

loc_1396:
  001396  0680fffffff3         addi.l   #$fffffff3, d0
  00139C  6700f830             beq.w    loc_0BCE
  0013A0  5380                 subq.l   #$1, d0
  0013A2  6700f82a             beq.w    loc_0BCE
  0013A6  60e4                 bra.b    loc_138C

loc_13A8:
  0013A8  4280                 clr.l    d0
  0013AA  6000f868             bra.w    loc_0C14

JT214:
  0013AE  4e56ff86             link.w   a6, #$ff86
  0013B2  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0013B8  41edf130             lea.l    -$ed0(a5), a0
  0013BC  302df12e             move.w   -$ed2(a5), d0
  0013C0  c1fc019a             muls.w   #$19a, d0
  0013C4  d1c0                 adda.l   d0, a0
  0013C6  2d680142ffc2         move.l   $142(a0), -$3e(a6)
  0013CC  2d680146ffc6         move.l   $146(a0), -$3a(a6)
  0013D2  3d68014affca         move.w   $14a(a0), -$36(a6)
  0013D8  2d7a27dcff86         move.l   $3bb6(pc), -$7a(a6)
  0013DE  2d7a27daff8a         move.l   $3bba(pc), -$76(a6)
  0013E4  3d7a27d8ff8e         move.w   $3bbe(pc), -$72(a6)
  0013EA  486effc2             pea.l    -$3e(a6)
  0013EE  486eff86             pea.l    -$7a(a6)
  0013F2  3f3c0002             move.w   #$2, -(a7)
  0013F6  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0013F8  2d6eff86ffb8         move.l   -$7a(a6), -$48(a6)
  0013FE  2d6eff8affbc         move.l   -$76(a6), -$44(a6)
  001404  3d6eff8effc0         move.w   -$72(a6), -$40(a6)
  00140A  2d7a27aaff86         move.l   $3bb6(pc), -$7a(a6)
  001410  2d7a27a8ff8a         move.l   $3bba(pc), -$76(a6)
  001416  3d7a27a6ff8e         move.w   $3bbe(pc), -$72(a6)
  00141C  486effc2             pea.l    -$3e(a6)
  001420  486eff86             pea.l    -$7a(a6)
  001424  4267                 clr.w    -(a7)
  001426  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  001428  2d6eff86ffae         move.l   -$7a(a6), -$52(a6)
  00142E  2d6eff8affb2         move.l   -$76(a6), -$4e(a6)
  001434  3d6eff8effb6         move.w   -$72(a6), -$4a(a6)
  00143A  206efff4             movea.l  -$c(a6), a0
  00143E  2d680030ffd8         move.l   $30(a0), -$28(a6)
  001444  206efff4             movea.l  -$c(a6), a0
  001448  2010                 move.l   (a0), d0
  00144A  4efa0b24             jmp      loc_1F70(pc)

loc_144E:
  00144E  206efff4             movea.l  -$c(a6), a0
  001452  2d680004ffe8         move.l   $4(a0), -$18(a6)
  001458  206efff4             movea.l  -$c(a6), a0
  00145C  2d680008ffdc         move.l   $8(a0), -$24(a6)
  001462  206efff4             movea.l  -$c(a6), a0
  001466  20280010             move.l   $10(a0), d0
  00146A  4efa0ad4             jmp      loc_1F40(pc)

loc_146E:
  00146E  206efff4             movea.l  -$c(a6), a0
  001472  226efff4             movea.l  -$c(a6), a1
  001476  20290018             move.l   $18(a1), d0
  00147A  e588                 lsl.l    #$2, d0
  00147C  20680014             movea.l  $14(a0), a0
  001480  d1c0                 adda.l   d0, a0
  001482  2d48fff0             move.l   a0, -$10(a6)
  001486  206efff4             movea.l  -$c(a6), a0
  00148A  20280020             move.l   $20(a0), d0
  00148E  4efa02ac             jmp      loc_173C(pc)

loc_1492:
  001492  206efff4             movea.l  -$c(a6), a0
  001496  226efff4             movea.l  -$c(a6), a1
  00149A  20290028             move.l   $28(a1), d0
  00149E  e588                 lsl.l    #$2, d0
  0014A0  20680024             movea.l  $24(a0), a0
  0014A4  d1c0                 adda.l   d0, a0
  0014A6  2d48ffec             move.l   a0, -$14(a6)

loc_14AA:
  0014AA  53aeffd8             subq.l   #$1, -$28(a6)
  0014AE  202effd8             move.l   -$28(a6), d0
  0014B2  5280                 addq.l   #$1, d0
  0014B4  4a80                 tst.l    d0
  0014B6  67000096             beq.w    loc_154E
  0014BA  206efff0             movea.l  -$10(a6), a0
  0014BE  0c9000000001         cmpi.l   #$1, (a0)
  0014C4  6706                 beq.b    loc_14CC
  0014C6  206efff0             movea.l  -$10(a6), a0
  0014CA  2e10                 move.l   (a0), d7

loc_14CC:
  0014CC  67000008             beq.w    loc_14D6
  0014D0  700c                 moveq    #$c, d0

loc_14D2:
  0014D2  4e5e                 unlk     a6
  0014D4  4e75                 rts

loc_14D6:
  0014D6  206effec             movea.l  -$14(a6), a0
  0014DA  0c9000000001         cmpi.l   #$1, (a0)
  0014E0  6706                 beq.b    loc_14E8
  0014E2  206effec             movea.l  -$14(a6), a0
  0014E6  2e10                 move.l   (a0), d7

loc_14E8:
  0014E8  67000006             beq.w    loc_14F0
  0014EC  700c                 moveq    #$c, d0
  0014EE  60e2                 bra.b    loc_14D2

loc_14F0:
  0014F0  206efff0             movea.l  -$10(a6), a0
  0014F4  2e10                 move.l   (a0), d7
  0014F6  6706                 beq.b    loc_14FE
  0014F8  206effec             movea.l  -$14(a6), a0
  0014FC  2e10                 move.l   (a0), d7

loc_14FE:
  0014FE  56c0                 sne.b    d0
  001500  4400                 neg.b    d0
  001502  4880                 ext.w    d0
  001504  48c0                 ext.l    d0
  001506  2d40ffcc             move.l   d0, -$34(a6)
  00150A  2e2effcc             move.l   -$34(a6), d7
  00150E  57c2                 seq.b    d2
  001510  4402                 neg.b    d2
  001512  4882                 ext.w    d2
  001514  48c2                 ext.l    d2
  001516  202effe8             move.l   -$18(a6), d0
  00151A  222effdc             move.l   -$24(a6), d1
  00151E  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001522  206efff4             movea.l  -$c(a6), a0
  001526  2028000c             move.l   $c(a0), d0
  00152A  d1aeffdc             add.l    d0, -$24(a6)
  00152E  206efff4             movea.l  -$c(a6), a0
  001532  2028001c             move.l   $1c(a0), d0
  001536  e588                 lsl.l    #$2, d0
  001538  d1aefff0             add.l    d0, -$10(a6)
  00153C  206efff4             movea.l  -$c(a6), a0
  001540  2028002c             move.l   $2c(a0), d0
  001544  e588                 lsl.l    #$2, d0
  001546  d1aeffec             add.l    d0, -$14(a6)
  00154A  6000ff5e             bra.w    loc_14AA

loc_154E:
  00154E  4efa020e             jmp      loc_175E(pc)

loc_1552:
  001552  206efff4             movea.l  -$c(a6), a0
  001556  226efff4             movea.l  -$c(a6), a1
  00155A  700a                 moveq    #$a, d0
  00155C  22290028             move.l   $28(a1), d1
  001560  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001564  20680024             movea.l  $24(a0), a0
  001568  d1c1                 adda.l   d1, a0
  00156A  2d48ffec             move.l   a0, -$14(a6)

loc_156E:
  00156E  53aeffd8             subq.l   #$1, -$28(a6)
  001572  202effd8             move.l   -$28(a6), d0
  001576  5280                 addq.l   #$1, d0
  001578  4a80                 tst.l    d0
  00157A  6700010a             beq.w    loc_1686
  00157E  206efff0             movea.l  -$10(a6), a0
  001582  0c9000000001         cmpi.l   #$1, (a0)
  001588  6706                 beq.b    loc_1590
  00158A  206efff0             movea.l  -$10(a6), a0
  00158E  2e10                 move.l   (a0), d7

loc_1590:
  001590  67000008             beq.w    loc_159A
  001594  700c                 moveq    #$c, d0
  001596  6000ff3a             bra.w    loc_14D2

loc_159A:
  00159A  206effec             movea.l  -$14(a6), a0
  00159E  486effc2             pea.l    -$3e(a6)
  0015A2  4850                 pea.l    (a0)
  0015A4  3f3c000a             move.w   #$a, -(a7)
  0015A8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0015AA  6426                 bcc.b    loc_15D2
  0015AC  206effec             movea.l  -$14(a6), a0
  0015B0  2248                 movea.l  a0, a1
  0015B2  41eeffc2             lea.l    -$3e(a6), a0
  0015B6  2449                 movea.l  a1, a2
  0015B8  43eeff86             lea.l    -$7a(a6), a1
  0015BC  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0015C0  2f09                 move.l   a1, -(a7)
  0015C2  4852                 pea.l    (a2)
  0015C4  3f3c000a             move.w   #$a, -(a7)
  0015C8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0015CA  6f06                 ble.b    loc_15D2
  0015CC  103c0001             move.b   #$1, d0
  0015D0  6002                 bra.b    loc_15D4

loc_15D2:
  0015D2  4200                 clr.b    d0

loc_15D4:
  0015D4  4a00                 tst.b    d0
  0015D6  6700000a             beq.w    loc_15E2
  0015DA  42aeffd0             clr.l    -$30(a6)
  0015DE  4efa0046             jmp      loc_1626(pc)

loc_15E2:
  0015E2  206effec             movea.l  -$14(a6), a0
  0015E6  486effae             pea.l    -$52(a6)
  0015EA  4850                 pea.l    (a0)
  0015EC  3f3c000a             move.w   #$a, -(a7)
  0015F0  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0015F2  6418                 bcc.b    loc_160C
  0015F4  206effec             movea.l  -$14(a6), a0
  0015F8  486effb8             pea.l    -$48(a6)
  0015FC  4850                 pea.l    (a0)
  0015FE  3f3c000a             move.w   #$a, -(a7)
  001602  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001604  6f06                 ble.b    loc_160C
  001606  103c0001             move.b   #$1, d0
  00160A  6002                 bra.b    loc_160E

loc_160C:
  00160C  4200                 clr.b    d0

loc_160E:
  00160E  4a00                 tst.b    d0
  001610  6700000e             beq.w    loc_1620
  001614  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  00161C  4efa0008             jmp      loc_1626(pc)

loc_1620:
  001620  700c                 moveq    #$c, d0
  001622  6000feae             bra.w    loc_14D2

loc_1626:
  001626  206efff0             movea.l  -$10(a6), a0
  00162A  2e10                 move.l   (a0), d7
  00162C  6704                 beq.b    loc_1632
  00162E  2e2effd0             move.l   -$30(a6), d7

loc_1632:
  001632  56c0                 sne.b    d0
  001634  4400                 neg.b    d0
  001636  4880                 ext.w    d0
  001638  48c0                 ext.l    d0
  00163A  2d40ffcc             move.l   d0, -$34(a6)
  00163E  2e2effcc             move.l   -$34(a6), d7
  001642  57c2                 seq.b    d2
  001644  4402                 neg.b    d2
  001646  4882                 ext.w    d2
  001648  48c2                 ext.l    d2
  00164A  202effe8             move.l   -$18(a6), d0
  00164E  222effdc             move.l   -$24(a6), d1
  001652  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001656  206efff4             movea.l  -$c(a6), a0
  00165A  2028000c             move.l   $c(a0), d0
  00165E  d1aeffdc             add.l    d0, -$24(a6)
  001662  206efff4             movea.l  -$c(a6), a0
  001666  2028001c             move.l   $1c(a0), d0
  00166A  e588                 lsl.l    #$2, d0
  00166C  d1aefff0             add.l    d0, -$10(a6)
  001670  206efff4             movea.l  -$c(a6), a0
  001674  700a                 moveq    #$a, d0
  001676  2228002c             move.l   $2c(a0), d1
  00167A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00167E  d3aeffec             add.l    d1, -$14(a6)
  001682  6000feea             bra.w    loc_156E

loc_1686:
  001686  4efa00d6             jmp      loc_175E(pc)

loc_168A:
  00168A  206efff4             movea.l  -$c(a6), a0
  00168E  2d680024ffec         move.l   $24(a0), -$14(a6)
  001694  206efff4             movea.l  -$c(a6), a0
  001698  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_169E:
  00169E  53aeffd8             subq.l   #$1, -$28(a6)
  0016A2  202effd8             move.l   -$28(a6), d0
  0016A6  5280                 addq.l   #$1, d0
  0016A8  4a80                 tst.l    d0
  0016AA  67000082             beq.w    loc_172E
  0016AE  206efff0             movea.l  -$10(a6), a0
  0016B2  0c9000000001         cmpi.l   #$1, (a0)
  0016B8  6706                 beq.b    loc_16C0
  0016BA  206efff0             movea.l  -$10(a6), a0
  0016BE  2e10                 move.l   (a0), d7

loc_16C0:
  0016C0  67000008             beq.w    loc_16CA
  0016C4  700c                 moveq    #$c, d0
  0016C6  6000fe0a             bra.w    loc_14D2

loc_16CA:
  0016CA  206efff0             movea.l  -$10(a6), a0
  0016CE  2e10                 move.l   (a0), d7
  0016D0  670e                 beq.b    loc_16E0
  0016D2  202effec             move.l   -$14(a6), d0
  0016D6  222effe0             move.l   -$20(a6), d1
  0016DA  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0016DE  4a80                 tst.l    d0

loc_16E0:
  0016E0  56c0                 sne.b    d0
  0016E2  4400                 neg.b    d0
  0016E4  4880                 ext.w    d0
  0016E6  48c0                 ext.l    d0
  0016E8  2d40ffcc             move.l   d0, -$34(a6)
  0016EC  2e2effcc             move.l   -$34(a6), d7
  0016F0  57c2                 seq.b    d2
  0016F2  4402                 neg.b    d2
  0016F4  4882                 ext.w    d2
  0016F6  48c2                 ext.l    d2
  0016F8  202effe8             move.l   -$18(a6), d0
  0016FC  222effdc             move.l   -$24(a6), d1
  001700  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001704  206efff4             movea.l  -$c(a6), a0
  001708  2028000c             move.l   $c(a0), d0
  00170C  d1aeffdc             add.l    d0, -$24(a6)
  001710  206efff4             movea.l  -$c(a6), a0
  001714  2028001c             move.l   $1c(a0), d0
  001718  e588                 lsl.l    #$2, d0
  00171A  d1aefff0             add.l    d0, -$10(a6)
  00171E  206efff4             movea.l  -$c(a6), a0
  001722  2028002c             move.l   $2c(a0), d0
  001726  d1aeffe0             add.l    d0, -$20(a6)
  00172A  6000ff72             bra.w    loc_169E

loc_172E:
  00172E  4efa002e             jmp      loc_175E(pc)

loc_1732:
  001732  700c                 moveq    #$c, d0
  001734  6000fd9c             bra.w    loc_14D2
  001738  4efa0024             jmp      loc_175E(pc)

loc_173C:
  00173C  0680fffffffe         addi.l   #$fffffffe, d0
  001742  6700fd4e             beq.w    loc_1492
  001746  5380                 subq.l   #$1, d0
  001748  6700fe08             beq.w    loc_1552
  00174C  04800000000a         subi.l   #$a, d0
  001752  6700ff36             beq.w    loc_168A
  001756  5380                 subq.l   #$1, d0
  001758  6700ff30             beq.w    loc_168A
  00175C  60d4                 bra.b    loc_1732

loc_175E:
  00175E  4efa0802             jmp      loc_1F62(pc)

loc_1762:
  001762  206efff4             movea.l  -$c(a6), a0
  001766  226efff4             movea.l  -$c(a6), a1
  00176A  700a                 moveq    #$a, d0
  00176C  22290018             move.l   $18(a1), d1
  001770  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001774  20680014             movea.l  $14(a0), a0
  001778  d1c1                 adda.l   d1, a0
  00177A  2d48fff0             move.l   a0, -$10(a6)
  00177E  206efff4             movea.l  -$c(a6), a0
  001782  20280020             move.l   $20(a0), d0
  001786  4efa0404             jmp      loc_1B8C(pc)

loc_178A:
  00178A  206efff4             movea.l  -$c(a6), a0
  00178E  226efff4             movea.l  -$c(a6), a1
  001792  20290028             move.l   $28(a1), d0
  001796  e588                 lsl.l    #$2, d0
  001798  20680024             movea.l  $24(a0), a0
  00179C  d1c0                 adda.l   d0, a0
  00179E  2d48ffec             move.l   a0, -$14(a6)

loc_17A2:
  0017A2  53aeffd8             subq.l   #$1, -$28(a6)
  0017A6  202effd8             move.l   -$28(a6), d0
  0017AA  5280                 addq.l   #$1, d0
  0017AC  4a80                 tst.l    d0
  0017AE  6700010a             beq.w    loc_18BA
  0017B2  206efff0             movea.l  -$10(a6), a0
  0017B6  486effc2             pea.l    -$3e(a6)
  0017BA  4850                 pea.l    (a0)
  0017BC  3f3c000a             move.w   #$a, -(a7)
  0017C0  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0017C2  6426                 bcc.b    loc_17EA
  0017C4  206efff0             movea.l  -$10(a6), a0
  0017C8  2248                 movea.l  a0, a1
  0017CA  41eeffc2             lea.l    -$3e(a6), a0
  0017CE  2449                 movea.l  a1, a2
  0017D0  43eeff86             lea.l    -$7a(a6), a1
  0017D4  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0017D8  2f09                 move.l   a1, -(a7)
  0017DA  4852                 pea.l    (a2)
  0017DC  3f3c000a             move.w   #$a, -(a7)
  0017E0  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0017E2  6f06                 ble.b    loc_17EA
  0017E4  103c0001             move.b   #$1, d0
  0017E8  6002                 bra.b    loc_17EC

loc_17EA:
  0017EA  4200                 clr.b    d0

loc_17EC:
  0017EC  4a00                 tst.b    d0
  0017EE  6700000a             beq.w    loc_17FA
  0017F2  42aeffd4             clr.l    -$2c(a6)
  0017F6  4efa0046             jmp      loc_183E(pc)

loc_17FA:
  0017FA  206efff0             movea.l  -$10(a6), a0
  0017FE  486effae             pea.l    -$52(a6)
  001802  4850                 pea.l    (a0)
  001804  3f3c000a             move.w   #$a, -(a7)
  001808  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00180A  6418                 bcc.b    loc_1824
  00180C  206efff0             movea.l  -$10(a6), a0
  001810  486effb8             pea.l    -$48(a6)
  001814  4850                 pea.l    (a0)
  001816  3f3c000a             move.w   #$a, -(a7)
  00181A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00181C  6f06                 ble.b    loc_1824
  00181E  103c0001             move.b   #$1, d0
  001822  6002                 bra.b    loc_1826

loc_1824:
  001824  4200                 clr.b    d0

loc_1826:
  001826  4a00                 tst.b    d0
  001828  6700000e             beq.w    loc_1838
  00182C  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  001834  4efa0008             jmp      loc_183E(pc)

loc_1838:
  001838  700c                 moveq    #$c, d0
  00183A  6000fc96             bra.w    loc_14D2

loc_183E:
  00183E  206effec             movea.l  -$14(a6), a0
  001842  0c9000000001         cmpi.l   #$1, (a0)
  001848  6706                 beq.b    loc_1850
  00184A  206effec             movea.l  -$14(a6), a0
  00184E  2e10                 move.l   (a0), d7

loc_1850:
  001850  67000008             beq.w    loc_185A
  001854  700c                 moveq    #$c, d0
  001856  6000fc7a             bra.w    loc_14D2

loc_185A:
  00185A  2e2effd4             move.l   -$2c(a6), d7
  00185E  6706                 beq.b    loc_1866
  001860  206effec             movea.l  -$14(a6), a0
  001864  2e10                 move.l   (a0), d7

loc_1866:
  001866  56c0                 sne.b    d0
  001868  4400                 neg.b    d0
  00186A  4880                 ext.w    d0
  00186C  48c0                 ext.l    d0
  00186E  2d40ffcc             move.l   d0, -$34(a6)
  001872  2e2effcc             move.l   -$34(a6), d7
  001876  57c2                 seq.b    d2
  001878  4402                 neg.b    d2
  00187A  4882                 ext.w    d2
  00187C  48c2                 ext.l    d2
  00187E  202effe8             move.l   -$18(a6), d0
  001882  222effdc             move.l   -$24(a6), d1
  001886  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00188A  206efff4             movea.l  -$c(a6), a0
  00188E  2028000c             move.l   $c(a0), d0
  001892  d1aeffdc             add.l    d0, -$24(a6)
  001896  206efff4             movea.l  -$c(a6), a0
  00189A  700a                 moveq    #$a, d0
  00189C  2228001c             move.l   $1c(a0), d1
  0018A0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0018A4  d3aefff0             add.l    d1, -$10(a6)
  0018A8  206efff4             movea.l  -$c(a6), a0
  0018AC  2028002c             move.l   $2c(a0), d0
  0018B0  e588                 lsl.l    #$2, d0
  0018B2  d1aeffec             add.l    d0, -$14(a6)
  0018B6  6000feea             bra.w    loc_17A2

loc_18BA:
  0018BA  4efa02f2             jmp      loc_1BAE(pc)

loc_18BE:
  0018BE  206efff4             movea.l  -$c(a6), a0
  0018C2  226efff4             movea.l  -$c(a6), a1
  0018C6  700a                 moveq    #$a, d0
  0018C8  22290028             move.l   $28(a1), d1
  0018CC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0018D0  20680024             movea.l  $24(a0), a0
  0018D4  d1c1                 adda.l   d1, a0
  0018D6  2d48ffec             move.l   a0, -$14(a6)

loc_18DA:
  0018DA  53aeffd8             subq.l   #$1, -$28(a6)
  0018DE  202effd8             move.l   -$28(a6), d0
  0018E2  5280                 addq.l   #$1, d0
  0018E4  4a80                 tst.l    d0
  0018E6  6700017c             beq.w    loc_1A64
  0018EA  206efff0             movea.l  -$10(a6), a0
  0018EE  486effc2             pea.l    -$3e(a6)
  0018F2  4850                 pea.l    (a0)
  0018F4  3f3c000a             move.w   #$a, -(a7)
  0018F8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0018FA  6426                 bcc.b    loc_1922
  0018FC  206efff0             movea.l  -$10(a6), a0
  001900  2248                 movea.l  a0, a1
  001902  41eeffc2             lea.l    -$3e(a6), a0
  001906  2449                 movea.l  a1, a2
  001908  43eeff86             lea.l    -$7a(a6), a1
  00190C  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  001910  2f09                 move.l   a1, -(a7)
  001912  4852                 pea.l    (a2)
  001914  3f3c000a             move.w   #$a, -(a7)
  001918  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00191A  6f06                 ble.b    loc_1922
  00191C  103c0001             move.b   #$1, d0
  001920  6002                 bra.b    loc_1924

loc_1922:
  001922  4200                 clr.b    d0

loc_1924:
  001924  4a00                 tst.b    d0
  001926  6700000a             beq.w    loc_1932
  00192A  42aeffd4             clr.l    -$2c(a6)
  00192E  4efa0046             jmp      loc_1976(pc)

loc_1932:
  001932  206efff0             movea.l  -$10(a6), a0
  001936  486effae             pea.l    -$52(a6)
  00193A  4850                 pea.l    (a0)
  00193C  3f3c000a             move.w   #$a, -(a7)
  001940  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001942  6418                 bcc.b    loc_195C
  001944  206efff0             movea.l  -$10(a6), a0
  001948  486effb8             pea.l    -$48(a6)
  00194C  4850                 pea.l    (a0)
  00194E  3f3c000a             move.w   #$a, -(a7)
  001952  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001954  6f06                 ble.b    loc_195C
  001956  103c0001             move.b   #$1, d0
  00195A  6002                 bra.b    loc_195E

loc_195C:
  00195C  4200                 clr.b    d0

loc_195E:
  00195E  4a00                 tst.b    d0
  001960  6700000e             beq.w    loc_1970
  001964  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  00196C  4efa0008             jmp      loc_1976(pc)

loc_1970:
  001970  700c                 moveq    #$c, d0
  001972  6000fb5e             bra.w    loc_14D2

loc_1976:
  001976  206effec             movea.l  -$14(a6), a0
  00197A  486effc2             pea.l    -$3e(a6)
  00197E  4850                 pea.l    (a0)
  001980  3f3c000a             move.w   #$a, -(a7)
  001984  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001986  6426                 bcc.b    loc_19AE
  001988  206effec             movea.l  -$14(a6), a0
  00198C  2248                 movea.l  a0, a1
  00198E  41eeffc2             lea.l    -$3e(a6), a0
  001992  2449                 movea.l  a1, a2
  001994  43eeff86             lea.l    -$7a(a6), a1
  001998  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00199C  2f09                 move.l   a1, -(a7)
  00199E  4852                 pea.l    (a2)
  0019A0  3f3c000a             move.w   #$a, -(a7)
  0019A4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0019A6  6f06                 ble.b    loc_19AE
  0019A8  103c0001             move.b   #$1, d0
  0019AC  6002                 bra.b    loc_19B0

loc_19AE:
  0019AE  4200                 clr.b    d0

loc_19B0:
  0019B0  4a00                 tst.b    d0
  0019B2  6700000a             beq.w    loc_19BE
  0019B6  42aeffd0             clr.l    -$30(a6)
  0019BA  4efa0046             jmp      loc_1A02(pc)

loc_19BE:
  0019BE  206effec             movea.l  -$14(a6), a0
  0019C2  486effae             pea.l    -$52(a6)
  0019C6  4850                 pea.l    (a0)
  0019C8  3f3c000a             move.w   #$a, -(a7)
  0019CC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0019CE  6418                 bcc.b    loc_19E8
  0019D0  206effec             movea.l  -$14(a6), a0
  0019D4  486effb8             pea.l    -$48(a6)
  0019D8  4850                 pea.l    (a0)
  0019DA  3f3c000a             move.w   #$a, -(a7)
  0019DE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0019E0  6f06                 ble.b    loc_19E8
  0019E2  103c0001             move.b   #$1, d0
  0019E6  6002                 bra.b    loc_19EA

loc_19E8:
  0019E8  4200                 clr.b    d0

loc_19EA:
  0019EA  4a00                 tst.b    d0
  0019EC  6700000e             beq.w    loc_19FC
  0019F0  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  0019F8  4efa0008             jmp      loc_1A02(pc)

loc_19FC:
  0019FC  700c                 moveq    #$c, d0
  0019FE  6000fad2             bra.w    loc_14D2

loc_1A02:
  001A02  2e2effd4             move.l   -$2c(a6), d7
  001A06  6704                 beq.b    loc_1A0C
  001A08  2e2effd0             move.l   -$30(a6), d7

loc_1A0C:
  001A0C  56c0                 sne.b    d0
  001A0E  4400                 neg.b    d0
  001A10  4880                 ext.w    d0
  001A12  48c0                 ext.l    d0
  001A14  2d40ffcc             move.l   d0, -$34(a6)
  001A18  2e2effcc             move.l   -$34(a6), d7
  001A1C  57c2                 seq.b    d2
  001A1E  4402                 neg.b    d2
  001A20  4882                 ext.w    d2
  001A22  48c2                 ext.l    d2
  001A24  202effe8             move.l   -$18(a6), d0
  001A28  222effdc             move.l   -$24(a6), d1
  001A2C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001A30  206efff4             movea.l  -$c(a6), a0
  001A34  2028000c             move.l   $c(a0), d0
  001A38  d1aeffdc             add.l    d0, -$24(a6)
  001A3C  206efff4             movea.l  -$c(a6), a0
  001A40  700a                 moveq    #$a, d0
  001A42  2228001c             move.l   $1c(a0), d1
  001A46  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001A4A  d3aefff0             add.l    d1, -$10(a6)
  001A4E  206efff4             movea.l  -$c(a6), a0
  001A52  700a                 moveq    #$a, d0
  001A54  2228002c             move.l   $2c(a0), d1
  001A58  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001A5C  d3aeffec             add.l    d1, -$14(a6)
  001A60  6000fe78             bra.w    loc_18DA

loc_1A64:
  001A64  4efa0148             jmp      loc_1BAE(pc)

loc_1A68:
  001A68  206efff4             movea.l  -$c(a6), a0
  001A6C  2d680024ffec         move.l   $24(a0), -$14(a6)
  001A72  206efff4             movea.l  -$c(a6), a0
  001A76  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_1A7C:
  001A7C  53aeffd8             subq.l   #$1, -$28(a6)
  001A80  202effd8             move.l   -$28(a6), d0
  001A84  5280                 addq.l   #$1, d0
  001A86  4a80                 tst.l    d0
  001A88  670000f4             beq.w    loc_1B7E
  001A8C  206efff0             movea.l  -$10(a6), a0
  001A90  486effc2             pea.l    -$3e(a6)
  001A94  4850                 pea.l    (a0)
  001A96  3f3c000a             move.w   #$a, -(a7)
  001A9A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001A9C  6426                 bcc.b    loc_1AC4
  001A9E  206efff0             movea.l  -$10(a6), a0
  001AA2  2248                 movea.l  a0, a1
  001AA4  41eeffc2             lea.l    -$3e(a6), a0
  001AA8  2449                 movea.l  a1, a2
  001AAA  43eeff86             lea.l    -$7a(a6), a1
  001AAE  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  001AB2  2f09                 move.l   a1, -(a7)
  001AB4  4852                 pea.l    (a2)
  001AB6  3f3c000a             move.w   #$a, -(a7)
  001ABA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001ABC  6f06                 ble.b    loc_1AC4
  001ABE  103c0001             move.b   #$1, d0
  001AC2  6002                 bra.b    loc_1AC6

loc_1AC4:
  001AC4  4200                 clr.b    d0

loc_1AC6:
  001AC6  4a00                 tst.b    d0
  001AC8  6700000a             beq.w    loc_1AD4
  001ACC  42aeffd4             clr.l    -$2c(a6)
  001AD0  4efa0046             jmp      loc_1B18(pc)

loc_1AD4:
  001AD4  206efff0             movea.l  -$10(a6), a0
  001AD8  486effae             pea.l    -$52(a6)
  001ADC  4850                 pea.l    (a0)
  001ADE  3f3c000a             move.w   #$a, -(a7)
  001AE2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001AE4  6418                 bcc.b    loc_1AFE
  001AE6  206efff0             movea.l  -$10(a6), a0
  001AEA  486effb8             pea.l    -$48(a6)
  001AEE  4850                 pea.l    (a0)
  001AF0  3f3c000a             move.w   #$a, -(a7)
  001AF4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001AF6  6f06                 ble.b    loc_1AFE
  001AF8  103c0001             move.b   #$1, d0
  001AFC  6002                 bra.b    loc_1B00

loc_1AFE:
  001AFE  4200                 clr.b    d0

loc_1B00:
  001B00  4a00                 tst.b    d0
  001B02  6700000e             beq.w    loc_1B12
  001B06  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  001B0E  4efa0008             jmp      loc_1B18(pc)

loc_1B12:
  001B12  700c                 moveq    #$c, d0
  001B14  6000f9bc             bra.w    loc_14D2

loc_1B18:
  001B18  2e2effd4             move.l   -$2c(a6), d7
  001B1C  670e                 beq.b    loc_1B2C
  001B1E  202effec             move.l   -$14(a6), d0
  001B22  222effe0             move.l   -$20(a6), d1
  001B26  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001B2A  4a80                 tst.l    d0

loc_1B2C:
  001B2C  56c0                 sne.b    d0
  001B2E  4400                 neg.b    d0
  001B30  4880                 ext.w    d0
  001B32  48c0                 ext.l    d0
  001B34  2d40ffcc             move.l   d0, -$34(a6)
  001B38  2e2effcc             move.l   -$34(a6), d7
  001B3C  57c2                 seq.b    d2
  001B3E  4402                 neg.b    d2
  001B40  4882                 ext.w    d2
  001B42  48c2                 ext.l    d2
  001B44  202effe8             move.l   -$18(a6), d0
  001B48  222effdc             move.l   -$24(a6), d1
  001B4C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001B50  206efff4             movea.l  -$c(a6), a0
  001B54  2028000c             move.l   $c(a0), d0
  001B58  d1aeffdc             add.l    d0, -$24(a6)
  001B5C  206efff4             movea.l  -$c(a6), a0
  001B60  700a                 moveq    #$a, d0
  001B62  2228001c             move.l   $1c(a0), d1
  001B66  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001B6A  d3aefff0             add.l    d1, -$10(a6)
  001B6E  206efff4             movea.l  -$c(a6), a0
  001B72  2028002c             move.l   $2c(a0), d0
  001B76  d1aeffe0             add.l    d0, -$20(a6)
  001B7A  6000ff00             bra.w    loc_1A7C

loc_1B7E:
  001B7E  4efa002e             jmp      loc_1BAE(pc)

loc_1B82:
  001B82  700c                 moveq    #$c, d0
  001B84  6000f94c             bra.w    loc_14D2
  001B88  4efa0024             jmp      loc_1BAE(pc)

loc_1B8C:
  001B8C  0680fffffffe         addi.l   #$fffffffe, d0
  001B92  6700fbf6             beq.w    loc_178A
  001B96  5380                 subq.l   #$1, d0
  001B98  6700fd24             beq.w    loc_18BE
  001B9C  04800000000a         subi.l   #$a, d0
  001BA2  6700fec4             beq.w    loc_1A68
  001BA6  5380                 subq.l   #$1, d0
  001BA8  6700febe             beq.w    loc_1A68
  001BAC  60d4                 bra.b    loc_1B82

loc_1BAE:
  001BAE  4efa03b2             jmp      loc_1F62(pc)

loc_1BB2:
  001BB2  206efff4             movea.l  -$c(a6), a0
  001BB6  2d680014fff0         move.l   $14(a0), -$10(a6)
  001BBC  206efff4             movea.l  -$c(a6), a0
  001BC0  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  001BC6  206efff4             movea.l  -$c(a6), a0
  001BCA  20280020             move.l   $20(a0), d0
  001BCE  4efa0340             jmp      loc_1F10(pc)

loc_1BD2:
  001BD2  206efff4             movea.l  -$c(a6), a0
  001BD6  226efff4             movea.l  -$c(a6), a1
  001BDA  20290028             move.l   $28(a1), d0
  001BDE  e588                 lsl.l    #$2, d0
  001BE0  20680024             movea.l  $24(a0), a0
  001BE4  d1c0                 adda.l   d0, a0
  001BE6  2d48ffec             move.l   a0, -$14(a6)

loc_1BEA:
  001BEA  53aeffd8             subq.l   #$1, -$28(a6)
  001BEE  202effd8             move.l   -$28(a6), d0
  001BF2  5280                 addq.l   #$1, d0
  001BF4  4a80                 tst.l    d0
  001BF6  67000082             beq.w    loc_1C7A
  001BFA  206effec             movea.l  -$14(a6), a0
  001BFE  0c9000000001         cmpi.l   #$1, (a0)
  001C04  6706                 beq.b    loc_1C0C
  001C06  206effec             movea.l  -$14(a6), a0
  001C0A  2e10                 move.l   (a0), d7

loc_1C0C:
  001C0C  67000008             beq.w    loc_1C16
  001C10  700c                 moveq    #$c, d0
  001C12  6000f8be             bra.w    loc_14D2

loc_1C16:
  001C16  202efff0             move.l   -$10(a6), d0
  001C1A  222effe4             move.l   -$1c(a6), d1
  001C1E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001C22  4a80                 tst.l    d0
  001C24  6706                 beq.b    loc_1C2C
  001C26  206effec             movea.l  -$14(a6), a0
  001C2A  2e10                 move.l   (a0), d7

loc_1C2C:
  001C2C  56c0                 sne.b    d0
  001C2E  4400                 neg.b    d0
  001C30  4880                 ext.w    d0
  001C32  48c0                 ext.l    d0
  001C34  2d40ffcc             move.l   d0, -$34(a6)
  001C38  2e2effcc             move.l   -$34(a6), d7
  001C3C  57c2                 seq.b    d2
  001C3E  4402                 neg.b    d2
  001C40  4882                 ext.w    d2
  001C42  48c2                 ext.l    d2
  001C44  202effe8             move.l   -$18(a6), d0
  001C48  222effdc             move.l   -$24(a6), d1
  001C4C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001C50  206efff4             movea.l  -$c(a6), a0
  001C54  2028000c             move.l   $c(a0), d0
  001C58  d1aeffdc             add.l    d0, -$24(a6)
  001C5C  206efff4             movea.l  -$c(a6), a0
  001C60  2028001c             move.l   $1c(a0), d0
  001C64  d1aeffe4             add.l    d0, -$1c(a6)
  001C68  206efff4             movea.l  -$c(a6), a0
  001C6C  2028002c             move.l   $2c(a0), d0
  001C70  e588                 lsl.l    #$2, d0
  001C72  d1aeffec             add.l    d0, -$14(a6)
  001C76  6000ff72             bra.w    loc_1BEA

loc_1C7A:
  001C7A  4efa02b6             jmp      loc_1F32(pc)

loc_1C7E:
  001C7E  206efff4             movea.l  -$c(a6), a0
  001C82  226efff4             movea.l  -$c(a6), a1
  001C86  700a                 moveq    #$a, d0
  001C88  22290028             move.l   $28(a1), d1
  001C8C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001C90  20680024             movea.l  $24(a0), a0
  001C94  d1c1                 adda.l   d1, a0
  001C96  2d48ffec             move.l   a0, -$14(a6)

loc_1C9A:
  001C9A  53aeffd8             subq.l   #$1, -$28(a6)
  001C9E  202effd8             move.l   -$28(a6), d0
  001CA2  5280                 addq.l   #$1, d0
  001CA4  4a80                 tst.l    d0
  001CA6  670000f4             beq.w    loc_1D9C
  001CAA  206effec             movea.l  -$14(a6), a0
  001CAE  486effc2             pea.l    -$3e(a6)
  001CB2  4850                 pea.l    (a0)
  001CB4  3f3c000a             move.w   #$a, -(a7)
  001CB8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001CBA  6426                 bcc.b    loc_1CE2
  001CBC  206effec             movea.l  -$14(a6), a0
  001CC0  2248                 movea.l  a0, a1
  001CC2  41eeffc2             lea.l    -$3e(a6), a0
  001CC6  2449                 movea.l  a1, a2
  001CC8  43eeff86             lea.l    -$7a(a6), a1
  001CCC  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  001CD0  2f09                 move.l   a1, -(a7)
  001CD2  4852                 pea.l    (a2)
  001CD4  3f3c000a             move.w   #$a, -(a7)
  001CD8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001CDA  6f06                 ble.b    loc_1CE2
  001CDC  103c0001             move.b   #$1, d0
  001CE0  6002                 bra.b    loc_1CE4

loc_1CE2:
  001CE2  4200                 clr.b    d0

loc_1CE4:
  001CE4  4a00                 tst.b    d0
  001CE6  6700000a             beq.w    loc_1CF2
  001CEA  42aeffd0             clr.l    -$30(a6)
  001CEE  4efa0046             jmp      loc_1D36(pc)

loc_1CF2:
  001CF2  206effec             movea.l  -$14(a6), a0
  001CF6  486effae             pea.l    -$52(a6)
  001CFA  4850                 pea.l    (a0)
  001CFC  3f3c000a             move.w   #$a, -(a7)
  001D00  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001D02  6418                 bcc.b    loc_1D1C
  001D04  206effec             movea.l  -$14(a6), a0
  001D08  486effb8             pea.l    -$48(a6)
  001D0C  4850                 pea.l    (a0)
  001D0E  3f3c000a             move.w   #$a, -(a7)
  001D12  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001D14  6f06                 ble.b    loc_1D1C
  001D16  103c0001             move.b   #$1, d0
  001D1A  6002                 bra.b    loc_1D1E

loc_1D1C:
  001D1C  4200                 clr.b    d0

loc_1D1E:
  001D1E  4a00                 tst.b    d0
  001D20  6700000e             beq.w    loc_1D30
  001D24  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  001D2C  4efa0008             jmp      loc_1D36(pc)

loc_1D30:
  001D30  700c                 moveq    #$c, d0
  001D32  6000f79e             bra.w    loc_14D2

loc_1D36:
  001D36  202efff0             move.l   -$10(a6), d0
  001D3A  222effe4             move.l   -$1c(a6), d1
  001D3E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001D42  4a80                 tst.l    d0
  001D44  6704                 beq.b    loc_1D4A
  001D46  2e2effd0             move.l   -$30(a6), d7

loc_1D4A:
  001D4A  56c0                 sne.b    d0
  001D4C  4400                 neg.b    d0
  001D4E  4880                 ext.w    d0
  001D50  48c0                 ext.l    d0
  001D52  2d40ffcc             move.l   d0, -$34(a6)
  001D56  2e2effcc             move.l   -$34(a6), d7
  001D5A  57c2                 seq.b    d2
  001D5C  4402                 neg.b    d2
  001D5E  4882                 ext.w    d2
  001D60  48c2                 ext.l    d2
  001D62  202effe8             move.l   -$18(a6), d0
  001D66  222effdc             move.l   -$24(a6), d1
  001D6A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001D6E  206efff4             movea.l  -$c(a6), a0
  001D72  2028000c             move.l   $c(a0), d0
  001D76  d1aeffdc             add.l    d0, -$24(a6)
  001D7A  206efff4             movea.l  -$c(a6), a0
  001D7E  2028001c             move.l   $1c(a0), d0
  001D82  d1aeffe4             add.l    d0, -$1c(a6)
  001D86  206efff4             movea.l  -$c(a6), a0
  001D8A  700a                 moveq    #$a, d0
  001D8C  2228002c             move.l   $2c(a0), d1
  001D90  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001D94  d3aeffec             add.l    d1, -$14(a6)
  001D98  6000ff00             bra.w    loc_1C9A

loc_1D9C:
  001D9C  4efa0194             jmp      loc_1F32(pc)

loc_1DA0:
  001DA0  206efff4             movea.l  -$c(a6), a0
  001DA4  2d680024ffec         move.l   $24(a0), -$14(a6)
  001DAA  206efff4             movea.l  -$c(a6), a0
  001DAE  2d680028ffe0         move.l   $28(a0), -$20(a6)
  001DB4  206efff0             movea.l  -$10(a6), a0
  001DB8  226efff0             movea.l  -$10(a6), a1
  001DBC  3028000a             move.w   $a(a0), d0
  001DC0  c1e9000c             muls.w   $c(a1), d0
  001DC4  b0aeffd8             cmp.l    -$28(a6), d0
  001DC8  660000bc             bne.w    loc_1E86
  001DCC  2e2effe4             move.l   -$1c(a6), d7
  001DD0  6604                 bne.b    loc_1DD6
  001DD2  2e2effe0             move.l   -$20(a6), d7

loc_1DD6:
  001DD6  6604                 bne.b    loc_1DDC
  001DD8  2e2effdc             move.l   -$24(a6), d7

loc_1DDC:
  001DDC  660c                 bne.b    loc_1DEA
  001DDE  206efff4             movea.l  -$c(a6), a0
  001DE2  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_1DEA:
  001DEA  660c                 bne.b    loc_1DF8
  001DEC  206efff4             movea.l  -$c(a6), a0
  001DF0  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_1DF8:
  001DF8  660c                 bne.b    loc_1E06
  001DFA  206efff4             movea.l  -$c(a6), a0
  001DFE  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_1E06:
  001E06  6600007e             bne.w    loc_1E86
  001E0A  206efff0             movea.l  -$10(a6), a0
  001E0E  30280004             move.w   $4(a0), d0
  001E12  48c0                 ext.l    d0
  001E14  2d40ffcc             move.l   d0, -$34(a6)
  001E18  202effcc             move.l   -$34(a6), d0
  001E1C  e280                 asr.l    #$1, d0
  001E1E  2d40ffcc             move.l   d0, -$34(a6)
  001E22  206efff0             movea.l  -$10(a6), a0
  001E26  3028000a             move.w   $a(a0), d0
  001E2A  48c0                 ext.l    d0
  001E2C  222effcc             move.l   -$34(a6), d1
  001E30  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001E34  2d41ffcc             move.l   d1, -$34(a6)
  001E38  06ae0000000efff0     addi.l   #$e, -$10(a6)
  001E40  06ae0000000effec     addi.l   #$e, -$14(a6)
  001E48  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_1E50:
  001E50  53aeffcc             subq.l   #$1, -$34(a6)
  001E54  202effcc             move.l   -$34(a6), d0
  001E58  5280                 addq.l   #$1, d0
  001E5A  4a80                 tst.l    d0
  001E5C  67000024             beq.w    loc_1E82
  001E60  206efff0             movea.l  -$10(a6), a0
  001E64  226effec             movea.l  -$14(a6), a1
  001E68  3010                 move.w   (a0), d0
  001E6A  c051                 and.w    (a1), d0
  001E6C  4640                 not.w    d0
  001E6E  206effe8             movea.l  -$18(a6), a0
  001E72  3080                 move.w   d0, (a0)
  001E74  54aefff0             addq.l   #$2, -$10(a6)
  001E78  54aeffec             addq.l   #$2, -$14(a6)
  001E7C  54aeffe8             addq.l   #$2, -$18(a6)
  001E80  60ce                 bra.b    loc_1E50

loc_1E82:
  001E82  4efa00ae             jmp      loc_1F32(pc)

loc_1E86:
  001E86  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_1E8A:
  001E8A  53aeffd8             subq.l   #$1, -$28(a6)
  001E8E  202effd8             move.l   -$28(a6), d0
  001E92  5280                 addq.l   #$1, d0
  001E94  4a80                 tst.l    d0
  001E96  6700006a             beq.w    loc_1F02
  001E9A  202efff0             move.l   -$10(a6), d0
  001E9E  222effe4             move.l   -$1c(a6), d1
  001EA2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001EA6  4a80                 tst.l    d0
  001EA8  670e                 beq.b    loc_1EB8
  001EAA  202effec             move.l   -$14(a6), d0
  001EAE  222effe0             move.l   -$20(a6), d1
  001EB2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001EB6  4a80                 tst.l    d0

loc_1EB8:
  001EB8  56c0                 sne.b    d0
  001EBA  4400                 neg.b    d0
  001EBC  4880                 ext.w    d0
  001EBE  48c0                 ext.l    d0
  001EC0  2d40ffcc             move.l   d0, -$34(a6)
  001EC4  2e2effcc             move.l   -$34(a6), d7
  001EC8  57c2                 seq.b    d2
  001ECA  4402                 neg.b    d2
  001ECC  4882                 ext.w    d2
  001ECE  48c2                 ext.l    d2
  001ED0  202effe8             move.l   -$18(a6), d0
  001ED4  222effdc             move.l   -$24(a6), d1
  001ED8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001EDC  206efff4             movea.l  -$c(a6), a0
  001EE0  2028000c             move.l   $c(a0), d0
  001EE4  d1aeffdc             add.l    d0, -$24(a6)
  001EE8  206efff4             movea.l  -$c(a6), a0
  001EEC  2028001c             move.l   $1c(a0), d0
  001EF0  d1aeffe4             add.l    d0, -$1c(a6)
  001EF4  206efff4             movea.l  -$c(a6), a0
  001EF8  2028002c             move.l   $2c(a0), d0
  001EFC  d1aeffe0             add.l    d0, -$20(a6)
  001F00  6088                 bra.b    loc_1E8A

loc_1F02:
  001F02  4efa002e             jmp      loc_1F32(pc)

loc_1F06:
  001F06  700c                 moveq    #$c, d0
  001F08  6000f5c8             bra.w    loc_14D2
  001F0C  4efa0024             jmp      loc_1F32(pc)

loc_1F10:
  001F10  0680fffffffe         addi.l   #$fffffffe, d0
  001F16  6700fcba             beq.w    loc_1BD2
  001F1A  5380                 subq.l   #$1, d0
  001F1C  6700fd60             beq.w    loc_1C7E
  001F20  04800000000a         subi.l   #$a, d0
  001F26  6700fe78             beq.w    loc_1DA0
  001F2A  5380                 subq.l   #$1, d0
  001F2C  6700fe72             beq.w    loc_1DA0
  001F30  60d4                 bra.b    loc_1F06

loc_1F32:
  001F32  4efa002e             jmp      loc_1F62(pc)

loc_1F36:
  001F36  700c                 moveq    #$c, d0
  001F38  6000f598             bra.w    loc_14D2
  001F3C  4efa0024             jmp      loc_1F62(pc)

loc_1F40:
  001F40  0680fffffffe         addi.l   #$fffffffe, d0
  001F46  6700f526             beq.w    loc_146E
  001F4A  5380                 subq.l   #$1, d0
  001F4C  6700f814             beq.w    loc_1762
  001F50  04800000000a         subi.l   #$a, d0
  001F56  6700fc5a             beq.w    loc_1BB2
  001F5A  5380                 subq.l   #$1, d0
  001F5C  6700fc54             beq.w    loc_1BB2
  001F60  60d4                 bra.b    loc_1F36

loc_1F62:
  001F62  4efa001e             jmp      loc_1F82(pc)

loc_1F66:
  001F66  700c                 moveq    #$c, d0
  001F68  6000f568             bra.w    loc_14D2
  001F6C  4efa0014             jmp      loc_1F82(pc)

loc_1F70:
  001F70  0680fffffff3         addi.l   #$fffffff3, d0
  001F76  6700f4d6             beq.w    loc_144E
  001F7A  5380                 subq.l   #$1, d0
  001F7C  6700f4d0             beq.w    loc_144E
  001F80  60e4                 bra.b    loc_1F66

loc_1F82:
  001F82  4280                 clr.l    d0
  001F84  6000f54c             bra.w    loc_14D2

JT218:
  001F88  4e56ff86             link.w   a6, #$ff86
  001F8C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001F92  41edf130             lea.l    -$ed0(a5), a0
  001F96  302df12e             move.w   -$ed2(a5), d0
  001F9A  c1fc019a             muls.w   #$19a, d0
  001F9E  d1c0                 adda.l   d0, a0
  001FA0  2d680142ffc2         move.l   $142(a0), -$3e(a6)
  001FA6  2d680146ffc6         move.l   $146(a0), -$3a(a6)
  001FAC  3d68014affca         move.w   $14a(a0), -$36(a6)
  001FB2  2d7a1c02ff86         move.l   $3bb6(pc), -$7a(a6)
  001FB8  2d7a1c00ff8a         move.l   $3bba(pc), -$76(a6)
  001FBE  3d7a1bfeff8e         move.w   $3bbe(pc), -$72(a6)
  001FC4  486effc2             pea.l    -$3e(a6)
  001FC8  486eff86             pea.l    -$7a(a6)
  001FCC  3f3c0002             move.w   #$2, -(a7)
  001FD0  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  001FD2  2d6eff86ffb8         move.l   -$7a(a6), -$48(a6)
  001FD8  2d6eff8affbc         move.l   -$76(a6), -$44(a6)
  001FDE  3d6eff8effc0         move.w   -$72(a6), -$40(a6)
  001FE4  2d7a1bd0ff86         move.l   $3bb6(pc), -$7a(a6)
  001FEA  2d7a1bceff8a         move.l   $3bba(pc), -$76(a6)
  001FF0  3d7a1bccff8e         move.w   $3bbe(pc), -$72(a6)
  001FF6  486effc2             pea.l    -$3e(a6)
  001FFA  486eff86             pea.l    -$7a(a6)
  001FFE  4267                 clr.w    -(a7)
  002000  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002002  2d6eff86ffae         move.l   -$7a(a6), -$52(a6)
  002008  2d6eff8affb2         move.l   -$76(a6), -$4e(a6)
  00200E  3d6eff8effb6         move.w   -$72(a6), -$4a(a6)
  002014  206efff4             movea.l  -$c(a6), a0
  002018  2d680030ffd8         move.l   $30(a0), -$28(a6)
  00201E  206efff4             movea.l  -$c(a6), a0
  002022  2010                 move.l   (a0), d0
  002024  4efa0b24             jmp      loc_2B4A(pc)

loc_2028:
  002028  206efff4             movea.l  -$c(a6), a0
  00202C  2d680004ffe8         move.l   $4(a0), -$18(a6)
  002032  206efff4             movea.l  -$c(a6), a0
  002036  2d680008ffdc         move.l   $8(a0), -$24(a6)
  00203C  206efff4             movea.l  -$c(a6), a0
  002040  20280010             move.l   $10(a0), d0
  002044  4efa0ad4             jmp      loc_2B1A(pc)

loc_2048:
  002048  206efff4             movea.l  -$c(a6), a0
  00204C  226efff4             movea.l  -$c(a6), a1
  002050  20290018             move.l   $18(a1), d0
  002054  e588                 lsl.l    #$2, d0
  002056  20680014             movea.l  $14(a0), a0
  00205A  d1c0                 adda.l   d0, a0
  00205C  2d48fff0             move.l   a0, -$10(a6)
  002060  206efff4             movea.l  -$c(a6), a0
  002064  20280020             move.l   $20(a0), d0
  002068  4efa02ac             jmp      loc_2316(pc)

loc_206C:
  00206C  206efff4             movea.l  -$c(a6), a0
  002070  226efff4             movea.l  -$c(a6), a1
  002074  20290028             move.l   $28(a1), d0
  002078  e588                 lsl.l    #$2, d0
  00207A  20680024             movea.l  $24(a0), a0
  00207E  d1c0                 adda.l   d0, a0
  002080  2d48ffec             move.l   a0, -$14(a6)

loc_2084:
  002084  53aeffd8             subq.l   #$1, -$28(a6)
  002088  202effd8             move.l   -$28(a6), d0
  00208C  5280                 addq.l   #$1, d0
  00208E  4a80                 tst.l    d0
  002090  67000096             beq.w    loc_2128
  002094  206efff0             movea.l  -$10(a6), a0
  002098  0c9000000001         cmpi.l   #$1, (a0)
  00209E  6706                 beq.b    loc_20A6
  0020A0  206efff0             movea.l  -$10(a6), a0
  0020A4  2e10                 move.l   (a0), d7

loc_20A6:
  0020A6  67000008             beq.w    loc_20B0
  0020AA  700c                 moveq    #$c, d0

loc_20AC:
  0020AC  4e5e                 unlk     a6
  0020AE  4e75                 rts

loc_20B0:
  0020B0  206effec             movea.l  -$14(a6), a0
  0020B4  0c9000000001         cmpi.l   #$1, (a0)
  0020BA  6706                 beq.b    loc_20C2
  0020BC  206effec             movea.l  -$14(a6), a0
  0020C0  2e10                 move.l   (a0), d7

loc_20C2:
  0020C2  67000006             beq.w    loc_20CA
  0020C6  700c                 moveq    #$c, d0
  0020C8  60e2                 bra.b    loc_20AC

loc_20CA:
  0020CA  206efff0             movea.l  -$10(a6), a0
  0020CE  2e10                 move.l   (a0), d7
  0020D0  6606                 bne.b    loc_20D8
  0020D2  206effec             movea.l  -$14(a6), a0
  0020D6  2e10                 move.l   (a0), d7

loc_20D8:
  0020D8  56c0                 sne.b    d0
  0020DA  4400                 neg.b    d0
  0020DC  4880                 ext.w    d0
  0020DE  48c0                 ext.l    d0
  0020E0  2d40ffcc             move.l   d0, -$34(a6)
  0020E4  2e2effcc             move.l   -$34(a6), d7
  0020E8  57c2                 seq.b    d2
  0020EA  4402                 neg.b    d2
  0020EC  4882                 ext.w    d2
  0020EE  48c2                 ext.l    d2
  0020F0  202effe8             move.l   -$18(a6), d0
  0020F4  222effdc             move.l   -$24(a6), d1
  0020F8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0020FC  206efff4             movea.l  -$c(a6), a0
  002100  2028000c             move.l   $c(a0), d0
  002104  d1aeffdc             add.l    d0, -$24(a6)
  002108  206efff4             movea.l  -$c(a6), a0
  00210C  2028001c             move.l   $1c(a0), d0
  002110  e588                 lsl.l    #$2, d0
  002112  d1aefff0             add.l    d0, -$10(a6)
  002116  206efff4             movea.l  -$c(a6), a0
  00211A  2028002c             move.l   $2c(a0), d0
  00211E  e588                 lsl.l    #$2, d0
  002120  d1aeffec             add.l    d0, -$14(a6)
  002124  6000ff5e             bra.w    loc_2084

loc_2128:
  002128  4efa020e             jmp      loc_2338(pc)

loc_212C:
  00212C  206efff4             movea.l  -$c(a6), a0
  002130  226efff4             movea.l  -$c(a6), a1
  002134  700a                 moveq    #$a, d0
  002136  22290028             move.l   $28(a1), d1
  00213A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00213E  20680024             movea.l  $24(a0), a0
  002142  d1c1                 adda.l   d1, a0
  002144  2d48ffec             move.l   a0, -$14(a6)

loc_2148:
  002148  53aeffd8             subq.l   #$1, -$28(a6)
  00214C  202effd8             move.l   -$28(a6), d0
  002150  5280                 addq.l   #$1, d0
  002152  4a80                 tst.l    d0
  002154  6700010a             beq.w    loc_2260
  002158  206efff0             movea.l  -$10(a6), a0
  00215C  0c9000000001         cmpi.l   #$1, (a0)
  002162  6706                 beq.b    loc_216A
  002164  206efff0             movea.l  -$10(a6), a0
  002168  2e10                 move.l   (a0), d7

loc_216A:
  00216A  67000008             beq.w    loc_2174
  00216E  700c                 moveq    #$c, d0
  002170  6000ff3a             bra.w    loc_20AC

loc_2174:
  002174  206effec             movea.l  -$14(a6), a0
  002178  486effc2             pea.l    -$3e(a6)
  00217C  4850                 pea.l    (a0)
  00217E  3f3c000a             move.w   #$a, -(a7)
  002182  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002184  6426                 bcc.b    loc_21AC
  002186  206effec             movea.l  -$14(a6), a0
  00218A  2248                 movea.l  a0, a1
  00218C  41eeffc2             lea.l    -$3e(a6), a0
  002190  2449                 movea.l  a1, a2
  002192  43eeff86             lea.l    -$7a(a6), a1
  002196  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00219A  2f09                 move.l   a1, -(a7)
  00219C  4852                 pea.l    (a2)
  00219E  3f3c000a             move.w   #$a, -(a7)
  0021A2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0021A4  6f06                 ble.b    loc_21AC
  0021A6  103c0001             move.b   #$1, d0
  0021AA  6002                 bra.b    loc_21AE

loc_21AC:
  0021AC  4200                 clr.b    d0

loc_21AE:
  0021AE  4a00                 tst.b    d0
  0021B0  6700000a             beq.w    loc_21BC
  0021B4  42aeffd0             clr.l    -$30(a6)
  0021B8  4efa0046             jmp      loc_2200(pc)

loc_21BC:
  0021BC  206effec             movea.l  -$14(a6), a0
  0021C0  486effae             pea.l    -$52(a6)
  0021C4  4850                 pea.l    (a0)
  0021C6  3f3c000a             move.w   #$a, -(a7)
  0021CA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0021CC  6418                 bcc.b    loc_21E6
  0021CE  206effec             movea.l  -$14(a6), a0
  0021D2  486effb8             pea.l    -$48(a6)
  0021D6  4850                 pea.l    (a0)
  0021D8  3f3c000a             move.w   #$a, -(a7)
  0021DC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0021DE  6f06                 ble.b    loc_21E6
  0021E0  103c0001             move.b   #$1, d0
  0021E4  6002                 bra.b    loc_21E8

loc_21E6:
  0021E6  4200                 clr.b    d0

loc_21E8:
  0021E8  4a00                 tst.b    d0
  0021EA  6700000e             beq.w    loc_21FA
  0021EE  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  0021F6  4efa0008             jmp      loc_2200(pc)

loc_21FA:
  0021FA  700c                 moveq    #$c, d0
  0021FC  6000feae             bra.w    loc_20AC

loc_2200:
  002200  206efff0             movea.l  -$10(a6), a0
  002204  2e10                 move.l   (a0), d7
  002206  6604                 bne.b    loc_220C
  002208  2e2effd0             move.l   -$30(a6), d7

loc_220C:
  00220C  56c0                 sne.b    d0
  00220E  4400                 neg.b    d0
  002210  4880                 ext.w    d0
  002212  48c0                 ext.l    d0
  002214  2d40ffcc             move.l   d0, -$34(a6)
  002218  2e2effcc             move.l   -$34(a6), d7
  00221C  57c2                 seq.b    d2
  00221E  4402                 neg.b    d2
  002220  4882                 ext.w    d2
  002222  48c2                 ext.l    d2
  002224  202effe8             move.l   -$18(a6), d0
  002228  222effdc             move.l   -$24(a6), d1
  00222C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002230  206efff4             movea.l  -$c(a6), a0
  002234  2028000c             move.l   $c(a0), d0
  002238  d1aeffdc             add.l    d0, -$24(a6)
  00223C  206efff4             movea.l  -$c(a6), a0
  002240  2028001c             move.l   $1c(a0), d0
  002244  e588                 lsl.l    #$2, d0
  002246  d1aefff0             add.l    d0, -$10(a6)
  00224A  206efff4             movea.l  -$c(a6), a0
  00224E  700a                 moveq    #$a, d0
  002250  2228002c             move.l   $2c(a0), d1
  002254  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002258  d3aeffec             add.l    d1, -$14(a6)
  00225C  6000feea             bra.w    loc_2148

loc_2260:
  002260  4efa00d6             jmp      loc_2338(pc)

loc_2264:
  002264  206efff4             movea.l  -$c(a6), a0
  002268  2d680024ffec         move.l   $24(a0), -$14(a6)
  00226E  206efff4             movea.l  -$c(a6), a0
  002272  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_2278:
  002278  53aeffd8             subq.l   #$1, -$28(a6)
  00227C  202effd8             move.l   -$28(a6), d0
  002280  5280                 addq.l   #$1, d0
  002282  4a80                 tst.l    d0
  002284  67000082             beq.w    loc_2308
  002288  206efff0             movea.l  -$10(a6), a0
  00228C  0c9000000001         cmpi.l   #$1, (a0)
  002292  6706                 beq.b    loc_229A
  002294  206efff0             movea.l  -$10(a6), a0
  002298  2e10                 move.l   (a0), d7

loc_229A:
  00229A  67000008             beq.w    loc_22A4
  00229E  700c                 moveq    #$c, d0
  0022A0  6000fe0a             bra.w    loc_20AC

loc_22A4:
  0022A4  206efff0             movea.l  -$10(a6), a0
  0022A8  2e10                 move.l   (a0), d7
  0022AA  660e                 bne.b    loc_22BA
  0022AC  202effec             move.l   -$14(a6), d0
  0022B0  222effe0             move.l   -$20(a6), d1
  0022B4  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0022B8  4a80                 tst.l    d0

loc_22BA:
  0022BA  56c0                 sne.b    d0
  0022BC  4400                 neg.b    d0
  0022BE  4880                 ext.w    d0
  0022C0  48c0                 ext.l    d0
  0022C2  2d40ffcc             move.l   d0, -$34(a6)
  0022C6  2e2effcc             move.l   -$34(a6), d7
  0022CA  57c2                 seq.b    d2
  0022CC  4402                 neg.b    d2
  0022CE  4882                 ext.w    d2
  0022D0  48c2                 ext.l    d2
  0022D2  202effe8             move.l   -$18(a6), d0
  0022D6  222effdc             move.l   -$24(a6), d1
  0022DA  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0022DE  206efff4             movea.l  -$c(a6), a0
  0022E2  2028000c             move.l   $c(a0), d0
  0022E6  d1aeffdc             add.l    d0, -$24(a6)
  0022EA  206efff4             movea.l  -$c(a6), a0
  0022EE  2028001c             move.l   $1c(a0), d0
  0022F2  e588                 lsl.l    #$2, d0
  0022F4  d1aefff0             add.l    d0, -$10(a6)
  0022F8  206efff4             movea.l  -$c(a6), a0
  0022FC  2028002c             move.l   $2c(a0), d0
  002300  d1aeffe0             add.l    d0, -$20(a6)
  002304  6000ff72             bra.w    loc_2278

loc_2308:
  002308  4efa002e             jmp      loc_2338(pc)

loc_230C:
  00230C  700c                 moveq    #$c, d0
  00230E  6000fd9c             bra.w    loc_20AC
  002312  4efa0024             jmp      loc_2338(pc)

loc_2316:
  002316  0680fffffffe         addi.l   #$fffffffe, d0
  00231C  6700fd4e             beq.w    loc_206C
  002320  5380                 subq.l   #$1, d0
  002322  6700fe08             beq.w    loc_212C
  002326  04800000000a         subi.l   #$a, d0
  00232C  6700ff36             beq.w    loc_2264
  002330  5380                 subq.l   #$1, d0
  002332  6700ff30             beq.w    loc_2264
  002336  60d4                 bra.b    loc_230C

loc_2338:
  002338  4efa0802             jmp      loc_2B3C(pc)

loc_233C:
  00233C  206efff4             movea.l  -$c(a6), a0
  002340  226efff4             movea.l  -$c(a6), a1
  002344  700a                 moveq    #$a, d0
  002346  22290018             move.l   $18(a1), d1
  00234A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00234E  20680014             movea.l  $14(a0), a0
  002352  d1c1                 adda.l   d1, a0
  002354  2d48fff0             move.l   a0, -$10(a6)
  002358  206efff4             movea.l  -$c(a6), a0
  00235C  20280020             move.l   $20(a0), d0
  002360  4efa0404             jmp      loc_2766(pc)

loc_2364:
  002364  206efff4             movea.l  -$c(a6), a0
  002368  226efff4             movea.l  -$c(a6), a1
  00236C  20290028             move.l   $28(a1), d0
  002370  e588                 lsl.l    #$2, d0
  002372  20680024             movea.l  $24(a0), a0
  002376  d1c0                 adda.l   d0, a0
  002378  2d48ffec             move.l   a0, -$14(a6)

loc_237C:
  00237C  53aeffd8             subq.l   #$1, -$28(a6)
  002380  202effd8             move.l   -$28(a6), d0
  002384  5280                 addq.l   #$1, d0
  002386  4a80                 tst.l    d0
  002388  6700010a             beq.w    loc_2494
  00238C  206efff0             movea.l  -$10(a6), a0
  002390  486effc2             pea.l    -$3e(a6)
  002394  4850                 pea.l    (a0)
  002396  3f3c000a             move.w   #$a, -(a7)
  00239A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00239C  6426                 bcc.b    loc_23C4
  00239E  206efff0             movea.l  -$10(a6), a0
  0023A2  2248                 movea.l  a0, a1
  0023A4  41eeffc2             lea.l    -$3e(a6), a0
  0023A8  2449                 movea.l  a1, a2
  0023AA  43eeff86             lea.l    -$7a(a6), a1
  0023AE  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0023B2  2f09                 move.l   a1, -(a7)
  0023B4  4852                 pea.l    (a2)
  0023B6  3f3c000a             move.w   #$a, -(a7)
  0023BA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0023BC  6f06                 ble.b    loc_23C4
  0023BE  103c0001             move.b   #$1, d0
  0023C2  6002                 bra.b    loc_23C6

loc_23C4:
  0023C4  4200                 clr.b    d0

loc_23C6:
  0023C6  4a00                 tst.b    d0
  0023C8  6700000a             beq.w    loc_23D4
  0023CC  42aeffd4             clr.l    -$2c(a6)
  0023D0  4efa0046             jmp      loc_2418(pc)

loc_23D4:
  0023D4  206efff0             movea.l  -$10(a6), a0
  0023D8  486effae             pea.l    -$52(a6)
  0023DC  4850                 pea.l    (a0)
  0023DE  3f3c000a             move.w   #$a, -(a7)
  0023E2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0023E4  6418                 bcc.b    loc_23FE
  0023E6  206efff0             movea.l  -$10(a6), a0
  0023EA  486effb8             pea.l    -$48(a6)
  0023EE  4850                 pea.l    (a0)
  0023F0  3f3c000a             move.w   #$a, -(a7)
  0023F4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0023F6  6f06                 ble.b    loc_23FE
  0023F8  103c0001             move.b   #$1, d0
  0023FC  6002                 bra.b    loc_2400

loc_23FE:
  0023FE  4200                 clr.b    d0

loc_2400:
  002400  4a00                 tst.b    d0
  002402  6700000e             beq.w    loc_2412
  002406  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  00240E  4efa0008             jmp      loc_2418(pc)

loc_2412:
  002412  700c                 moveq    #$c, d0
  002414  6000fc96             bra.w    loc_20AC

loc_2418:
  002418  206effec             movea.l  -$14(a6), a0
  00241C  0c9000000001         cmpi.l   #$1, (a0)
  002422  6706                 beq.b    loc_242A
  002424  206effec             movea.l  -$14(a6), a0
  002428  2e10                 move.l   (a0), d7

loc_242A:
  00242A  67000008             beq.w    loc_2434
  00242E  700c                 moveq    #$c, d0
  002430  6000fc7a             bra.w    loc_20AC

loc_2434:
  002434  2e2effd4             move.l   -$2c(a6), d7
  002438  6606                 bne.b    loc_2440
  00243A  206effec             movea.l  -$14(a6), a0
  00243E  2e10                 move.l   (a0), d7

loc_2440:
  002440  56c0                 sne.b    d0
  002442  4400                 neg.b    d0
  002444  4880                 ext.w    d0
  002446  48c0                 ext.l    d0
  002448  2d40ffcc             move.l   d0, -$34(a6)
  00244C  2e2effcc             move.l   -$34(a6), d7
  002450  57c2                 seq.b    d2
  002452  4402                 neg.b    d2
  002454  4882                 ext.w    d2
  002456  48c2                 ext.l    d2
  002458  202effe8             move.l   -$18(a6), d0
  00245C  222effdc             move.l   -$24(a6), d1
  002460  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002464  206efff4             movea.l  -$c(a6), a0
  002468  2028000c             move.l   $c(a0), d0
  00246C  d1aeffdc             add.l    d0, -$24(a6)
  002470  206efff4             movea.l  -$c(a6), a0
  002474  700a                 moveq    #$a, d0
  002476  2228001c             move.l   $1c(a0), d1
  00247A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00247E  d3aefff0             add.l    d1, -$10(a6)
  002482  206efff4             movea.l  -$c(a6), a0
  002486  2028002c             move.l   $2c(a0), d0
  00248A  e588                 lsl.l    #$2, d0
  00248C  d1aeffec             add.l    d0, -$14(a6)
  002490  6000feea             bra.w    loc_237C

loc_2494:
  002494  4efa02f2             jmp      loc_2788(pc)

loc_2498:
  002498  206efff4             movea.l  -$c(a6), a0
  00249C  226efff4             movea.l  -$c(a6), a1
  0024A0  700a                 moveq    #$a, d0
  0024A2  22290028             move.l   $28(a1), d1
  0024A6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0024AA  20680024             movea.l  $24(a0), a0
  0024AE  d1c1                 adda.l   d1, a0
  0024B0  2d48ffec             move.l   a0, -$14(a6)

loc_24B4:
  0024B4  53aeffd8             subq.l   #$1, -$28(a6)
  0024B8  202effd8             move.l   -$28(a6), d0
  0024BC  5280                 addq.l   #$1, d0
  0024BE  4a80                 tst.l    d0
  0024C0  6700017c             beq.w    loc_263E
  0024C4  206efff0             movea.l  -$10(a6), a0
  0024C8  486effc2             pea.l    -$3e(a6)
  0024CC  4850                 pea.l    (a0)
  0024CE  3f3c000a             move.w   #$a, -(a7)
  0024D2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0024D4  6426                 bcc.b    loc_24FC
  0024D6  206efff0             movea.l  -$10(a6), a0
  0024DA  2248                 movea.l  a0, a1
  0024DC  41eeffc2             lea.l    -$3e(a6), a0
  0024E0  2449                 movea.l  a1, a2
  0024E2  43eeff86             lea.l    -$7a(a6), a1
  0024E6  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0024EA  2f09                 move.l   a1, -(a7)
  0024EC  4852                 pea.l    (a2)
  0024EE  3f3c000a             move.w   #$a, -(a7)
  0024F2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0024F4  6f06                 ble.b    loc_24FC
  0024F6  103c0001             move.b   #$1, d0
  0024FA  6002                 bra.b    loc_24FE

loc_24FC:
  0024FC  4200                 clr.b    d0

loc_24FE:
  0024FE  4a00                 tst.b    d0
  002500  6700000a             beq.w    loc_250C
  002504  42aeffd4             clr.l    -$2c(a6)
  002508  4efa0046             jmp      loc_2550(pc)

loc_250C:
  00250C  206efff0             movea.l  -$10(a6), a0
  002510  486effae             pea.l    -$52(a6)
  002514  4850                 pea.l    (a0)
  002516  3f3c000a             move.w   #$a, -(a7)
  00251A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00251C  6418                 bcc.b    loc_2536
  00251E  206efff0             movea.l  -$10(a6), a0
  002522  486effb8             pea.l    -$48(a6)
  002526  4850                 pea.l    (a0)
  002528  3f3c000a             move.w   #$a, -(a7)
  00252C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00252E  6f06                 ble.b    loc_2536
  002530  103c0001             move.b   #$1, d0
  002534  6002                 bra.b    loc_2538

loc_2536:
  002536  4200                 clr.b    d0

loc_2538:
  002538  4a00                 tst.b    d0
  00253A  6700000e             beq.w    loc_254A
  00253E  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  002546  4efa0008             jmp      loc_2550(pc)

loc_254A:
  00254A  700c                 moveq    #$c, d0
  00254C  6000fb5e             bra.w    loc_20AC

loc_2550:
  002550  206effec             movea.l  -$14(a6), a0
  002554  486effc2             pea.l    -$3e(a6)
  002558  4850                 pea.l    (a0)
  00255A  3f3c000a             move.w   #$a, -(a7)
  00255E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002560  6426                 bcc.b    loc_2588
  002562  206effec             movea.l  -$14(a6), a0
  002566  2248                 movea.l  a0, a1
  002568  41eeffc2             lea.l    -$3e(a6), a0
  00256C  2449                 movea.l  a1, a2
  00256E  43eeff86             lea.l    -$7a(a6), a1
  002572  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  002576  2f09                 move.l   a1, -(a7)
  002578  4852                 pea.l    (a2)
  00257A  3f3c000a             move.w   #$a, -(a7)
  00257E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002580  6f06                 ble.b    loc_2588
  002582  103c0001             move.b   #$1, d0
  002586  6002                 bra.b    loc_258A

loc_2588:
  002588  4200                 clr.b    d0

loc_258A:
  00258A  4a00                 tst.b    d0
  00258C  6700000a             beq.w    loc_2598
  002590  42aeffd0             clr.l    -$30(a6)
  002594  4efa0046             jmp      loc_25DC(pc)

loc_2598:
  002598  206effec             movea.l  -$14(a6), a0
  00259C  486effae             pea.l    -$52(a6)
  0025A0  4850                 pea.l    (a0)
  0025A2  3f3c000a             move.w   #$a, -(a7)
  0025A6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0025A8  6418                 bcc.b    loc_25C2
  0025AA  206effec             movea.l  -$14(a6), a0
  0025AE  486effb8             pea.l    -$48(a6)
  0025B2  4850                 pea.l    (a0)
  0025B4  3f3c000a             move.w   #$a, -(a7)
  0025B8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0025BA  6f06                 ble.b    loc_25C2
  0025BC  103c0001             move.b   #$1, d0
  0025C0  6002                 bra.b    loc_25C4

loc_25C2:
  0025C2  4200                 clr.b    d0

loc_25C4:
  0025C4  4a00                 tst.b    d0
  0025C6  6700000e             beq.w    loc_25D6
  0025CA  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  0025D2  4efa0008             jmp      loc_25DC(pc)

loc_25D6:
  0025D6  700c                 moveq    #$c, d0
  0025D8  6000fad2             bra.w    loc_20AC

loc_25DC:
  0025DC  2e2effd4             move.l   -$2c(a6), d7
  0025E0  6604                 bne.b    loc_25E6
  0025E2  2e2effd0             move.l   -$30(a6), d7

loc_25E6:
  0025E6  56c0                 sne.b    d0
  0025E8  4400                 neg.b    d0
  0025EA  4880                 ext.w    d0
  0025EC  48c0                 ext.l    d0
  0025EE  2d40ffcc             move.l   d0, -$34(a6)
  0025F2  2e2effcc             move.l   -$34(a6), d7
  0025F6  57c2                 seq.b    d2
  0025F8  4402                 neg.b    d2
  0025FA  4882                 ext.w    d2
  0025FC  48c2                 ext.l    d2
  0025FE  202effe8             move.l   -$18(a6), d0
  002602  222effdc             move.l   -$24(a6), d1
  002606  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00260A  206efff4             movea.l  -$c(a6), a0
  00260E  2028000c             move.l   $c(a0), d0
  002612  d1aeffdc             add.l    d0, -$24(a6)
  002616  206efff4             movea.l  -$c(a6), a0
  00261A  700a                 moveq    #$a, d0
  00261C  2228001c             move.l   $1c(a0), d1
  002620  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002624  d3aefff0             add.l    d1, -$10(a6)
  002628  206efff4             movea.l  -$c(a6), a0
  00262C  700a                 moveq    #$a, d0
  00262E  2228002c             move.l   $2c(a0), d1
  002632  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002636  d3aeffec             add.l    d1, -$14(a6)
  00263A  6000fe78             bra.w    loc_24B4

loc_263E:
  00263E  4efa0148             jmp      loc_2788(pc)

loc_2642:
  002642  206efff4             movea.l  -$c(a6), a0
  002646  2d680024ffec         move.l   $24(a0), -$14(a6)
  00264C  206efff4             movea.l  -$c(a6), a0
  002650  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_2656:
  002656  53aeffd8             subq.l   #$1, -$28(a6)
  00265A  202effd8             move.l   -$28(a6), d0
  00265E  5280                 addq.l   #$1, d0
  002660  4a80                 tst.l    d0
  002662  670000f4             beq.w    loc_2758
  002666  206efff0             movea.l  -$10(a6), a0
  00266A  486effc2             pea.l    -$3e(a6)
  00266E  4850                 pea.l    (a0)
  002670  3f3c000a             move.w   #$a, -(a7)
  002674  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002676  6426                 bcc.b    loc_269E
  002678  206efff0             movea.l  -$10(a6), a0
  00267C  2248                 movea.l  a0, a1
  00267E  41eeffc2             lea.l    -$3e(a6), a0
  002682  2449                 movea.l  a1, a2
  002684  43eeff86             lea.l    -$7a(a6), a1
  002688  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00268C  2f09                 move.l   a1, -(a7)
  00268E  4852                 pea.l    (a2)
  002690  3f3c000a             move.w   #$a, -(a7)
  002694  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002696  6f06                 ble.b    loc_269E
  002698  103c0001             move.b   #$1, d0
  00269C  6002                 bra.b    loc_26A0

loc_269E:
  00269E  4200                 clr.b    d0

loc_26A0:
  0026A0  4a00                 tst.b    d0
  0026A2  6700000a             beq.w    loc_26AE
  0026A6  42aeffd4             clr.l    -$2c(a6)
  0026AA  4efa0046             jmp      loc_26F2(pc)

loc_26AE:
  0026AE  206efff0             movea.l  -$10(a6), a0
  0026B2  486effae             pea.l    -$52(a6)
  0026B6  4850                 pea.l    (a0)
  0026B8  3f3c000a             move.w   #$a, -(a7)
  0026BC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0026BE  6418                 bcc.b    loc_26D8
  0026C0  206efff0             movea.l  -$10(a6), a0
  0026C4  486effb8             pea.l    -$48(a6)
  0026C8  4850                 pea.l    (a0)
  0026CA  3f3c000a             move.w   #$a, -(a7)
  0026CE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0026D0  6f06                 ble.b    loc_26D8
  0026D2  103c0001             move.b   #$1, d0
  0026D6  6002                 bra.b    loc_26DA

loc_26D8:
  0026D8  4200                 clr.b    d0

loc_26DA:
  0026DA  4a00                 tst.b    d0
  0026DC  6700000e             beq.w    loc_26EC
  0026E0  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  0026E8  4efa0008             jmp      loc_26F2(pc)

loc_26EC:
  0026EC  700c                 moveq    #$c, d0
  0026EE  6000f9bc             bra.w    loc_20AC

loc_26F2:
  0026F2  2e2effd4             move.l   -$2c(a6), d7
  0026F6  660e                 bne.b    loc_2706
  0026F8  202effec             move.l   -$14(a6), d0
  0026FC  222effe0             move.l   -$20(a6), d1
  002700  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002704  4a80                 tst.l    d0

loc_2706:
  002706  56c0                 sne.b    d0
  002708  4400                 neg.b    d0
  00270A  4880                 ext.w    d0
  00270C  48c0                 ext.l    d0
  00270E  2d40ffcc             move.l   d0, -$34(a6)
  002712  2e2effcc             move.l   -$34(a6), d7
  002716  57c2                 seq.b    d2
  002718  4402                 neg.b    d2
  00271A  4882                 ext.w    d2
  00271C  48c2                 ext.l    d2
  00271E  202effe8             move.l   -$18(a6), d0
  002722  222effdc             move.l   -$24(a6), d1
  002726  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00272A  206efff4             movea.l  -$c(a6), a0
  00272E  2028000c             move.l   $c(a0), d0
  002732  d1aeffdc             add.l    d0, -$24(a6)
  002736  206efff4             movea.l  -$c(a6), a0
  00273A  700a                 moveq    #$a, d0
  00273C  2228001c             move.l   $1c(a0), d1
  002740  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002744  d3aefff0             add.l    d1, -$10(a6)
  002748  206efff4             movea.l  -$c(a6), a0
  00274C  2028002c             move.l   $2c(a0), d0
  002750  d1aeffe0             add.l    d0, -$20(a6)
  002754  6000ff00             bra.w    loc_2656

loc_2758:
  002758  4efa002e             jmp      loc_2788(pc)

loc_275C:
  00275C  700c                 moveq    #$c, d0
  00275E  6000f94c             bra.w    loc_20AC
  002762  4efa0024             jmp      loc_2788(pc)

loc_2766:
  002766  0680fffffffe         addi.l   #$fffffffe, d0
  00276C  6700fbf6             beq.w    loc_2364
  002770  5380                 subq.l   #$1, d0
  002772  6700fd24             beq.w    loc_2498
  002776  04800000000a         subi.l   #$a, d0
  00277C  6700fec4             beq.w    loc_2642
  002780  5380                 subq.l   #$1, d0
  002782  6700febe             beq.w    loc_2642
  002786  60d4                 bra.b    loc_275C

loc_2788:
  002788  4efa03b2             jmp      loc_2B3C(pc)

loc_278C:
  00278C  206efff4             movea.l  -$c(a6), a0
  002790  2d680014fff0         move.l   $14(a0), -$10(a6)
  002796  206efff4             movea.l  -$c(a6), a0
  00279A  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0027A0  206efff4             movea.l  -$c(a6), a0
  0027A4  20280020             move.l   $20(a0), d0
  0027A8  4efa0340             jmp      loc_2AEA(pc)

loc_27AC:
  0027AC  206efff4             movea.l  -$c(a6), a0
  0027B0  226efff4             movea.l  -$c(a6), a1
  0027B4  20290028             move.l   $28(a1), d0
  0027B8  e588                 lsl.l    #$2, d0
  0027BA  20680024             movea.l  $24(a0), a0
  0027BE  d1c0                 adda.l   d0, a0
  0027C0  2d48ffec             move.l   a0, -$14(a6)

loc_27C4:
  0027C4  53aeffd8             subq.l   #$1, -$28(a6)
  0027C8  202effd8             move.l   -$28(a6), d0
  0027CC  5280                 addq.l   #$1, d0
  0027CE  4a80                 tst.l    d0
  0027D0  67000082             beq.w    loc_2854
  0027D4  206effec             movea.l  -$14(a6), a0
  0027D8  0c9000000001         cmpi.l   #$1, (a0)
  0027DE  6706                 beq.b    loc_27E6
  0027E0  206effec             movea.l  -$14(a6), a0
  0027E4  2e10                 move.l   (a0), d7

loc_27E6:
  0027E6  67000008             beq.w    loc_27F0
  0027EA  700c                 moveq    #$c, d0
  0027EC  6000f8be             bra.w    loc_20AC

loc_27F0:
  0027F0  202efff0             move.l   -$10(a6), d0
  0027F4  222effe4             move.l   -$1c(a6), d1
  0027F8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0027FC  4a80                 tst.l    d0
  0027FE  6606                 bne.b    loc_2806
  002800  206effec             movea.l  -$14(a6), a0
  002804  2e10                 move.l   (a0), d7

loc_2806:
  002806  56c0                 sne.b    d0
  002808  4400                 neg.b    d0
  00280A  4880                 ext.w    d0
  00280C  48c0                 ext.l    d0
  00280E  2d40ffcc             move.l   d0, -$34(a6)
  002812  2e2effcc             move.l   -$34(a6), d7
  002816  57c2                 seq.b    d2
  002818  4402                 neg.b    d2
  00281A  4882                 ext.w    d2
  00281C  48c2                 ext.l    d2
  00281E  202effe8             move.l   -$18(a6), d0
  002822  222effdc             move.l   -$24(a6), d1
  002826  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00282A  206efff4             movea.l  -$c(a6), a0
  00282E  2028000c             move.l   $c(a0), d0
  002832  d1aeffdc             add.l    d0, -$24(a6)
  002836  206efff4             movea.l  -$c(a6), a0
  00283A  2028001c             move.l   $1c(a0), d0
  00283E  d1aeffe4             add.l    d0, -$1c(a6)
  002842  206efff4             movea.l  -$c(a6), a0
  002846  2028002c             move.l   $2c(a0), d0
  00284A  e588                 lsl.l    #$2, d0
  00284C  d1aeffec             add.l    d0, -$14(a6)
  002850  6000ff72             bra.w    loc_27C4

loc_2854:
  002854  4efa02b6             jmp      loc_2B0C(pc)

loc_2858:
  002858  206efff4             movea.l  -$c(a6), a0
  00285C  226efff4             movea.l  -$c(a6), a1
  002860  700a                 moveq    #$a, d0
  002862  22290028             move.l   $28(a1), d1
  002866  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00286A  20680024             movea.l  $24(a0), a0
  00286E  d1c1                 adda.l   d1, a0
  002870  2d48ffec             move.l   a0, -$14(a6)

loc_2874:
  002874  53aeffd8             subq.l   #$1, -$28(a6)
  002878  202effd8             move.l   -$28(a6), d0
  00287C  5280                 addq.l   #$1, d0
  00287E  4a80                 tst.l    d0
  002880  670000f4             beq.w    loc_2976
  002884  206effec             movea.l  -$14(a6), a0
  002888  486effc2             pea.l    -$3e(a6)
  00288C  4850                 pea.l    (a0)
  00288E  3f3c000a             move.w   #$a, -(a7)
  002892  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002894  6426                 bcc.b    loc_28BC
  002896  206effec             movea.l  -$14(a6), a0
  00289A  2248                 movea.l  a0, a1
  00289C  41eeffc2             lea.l    -$3e(a6), a0
  0028A0  2449                 movea.l  a1, a2
  0028A2  43eeff86             lea.l    -$7a(a6), a1
  0028A6  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0028AA  2f09                 move.l   a1, -(a7)
  0028AC  4852                 pea.l    (a2)
  0028AE  3f3c000a             move.w   #$a, -(a7)
  0028B2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0028B4  6f06                 ble.b    loc_28BC
  0028B6  103c0001             move.b   #$1, d0
  0028BA  6002                 bra.b    loc_28BE

loc_28BC:
  0028BC  4200                 clr.b    d0

loc_28BE:
  0028BE  4a00                 tst.b    d0
  0028C0  6700000a             beq.w    loc_28CC
  0028C4  42aeffd0             clr.l    -$30(a6)
  0028C8  4efa0046             jmp      loc_2910(pc)

loc_28CC:
  0028CC  206effec             movea.l  -$14(a6), a0
  0028D0  486effae             pea.l    -$52(a6)
  0028D4  4850                 pea.l    (a0)
  0028D6  3f3c000a             move.w   #$a, -(a7)
  0028DA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0028DC  6418                 bcc.b    loc_28F6
  0028DE  206effec             movea.l  -$14(a6), a0
  0028E2  486effb8             pea.l    -$48(a6)
  0028E6  4850                 pea.l    (a0)
  0028E8  3f3c000a             move.w   #$a, -(a7)
  0028EC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0028EE  6f06                 ble.b    loc_28F6
  0028F0  103c0001             move.b   #$1, d0
  0028F4  6002                 bra.b    loc_28F8

loc_28F6:
  0028F6  4200                 clr.b    d0

loc_28F8:
  0028F8  4a00                 tst.b    d0
  0028FA  6700000e             beq.w    loc_290A
  0028FE  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  002906  4efa0008             jmp      loc_2910(pc)

loc_290A:
  00290A  700c                 moveq    #$c, d0
  00290C  6000f79e             bra.w    loc_20AC

loc_2910:
  002910  202efff0             move.l   -$10(a6), d0
  002914  222effe4             move.l   -$1c(a6), d1
  002918  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00291C  4a80                 tst.l    d0
  00291E  6604                 bne.b    loc_2924
  002920  2e2effd0             move.l   -$30(a6), d7

loc_2924:
  002924  56c0                 sne.b    d0
  002926  4400                 neg.b    d0
  002928  4880                 ext.w    d0
  00292A  48c0                 ext.l    d0
  00292C  2d40ffcc             move.l   d0, -$34(a6)
  002930  2e2effcc             move.l   -$34(a6), d7
  002934  57c2                 seq.b    d2
  002936  4402                 neg.b    d2
  002938  4882                 ext.w    d2
  00293A  48c2                 ext.l    d2
  00293C  202effe8             move.l   -$18(a6), d0
  002940  222effdc             move.l   -$24(a6), d1
  002944  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002948  206efff4             movea.l  -$c(a6), a0
  00294C  2028000c             move.l   $c(a0), d0
  002950  d1aeffdc             add.l    d0, -$24(a6)
  002954  206efff4             movea.l  -$c(a6), a0
  002958  2028001c             move.l   $1c(a0), d0
  00295C  d1aeffe4             add.l    d0, -$1c(a6)
  002960  206efff4             movea.l  -$c(a6), a0
  002964  700a                 moveq    #$a, d0
  002966  2228002c             move.l   $2c(a0), d1
  00296A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00296E  d3aeffec             add.l    d1, -$14(a6)
  002972  6000ff00             bra.w    loc_2874

loc_2976:
  002976  4efa0194             jmp      loc_2B0C(pc)

loc_297A:
  00297A  206efff4             movea.l  -$c(a6), a0
  00297E  2d680024ffec         move.l   $24(a0), -$14(a6)
  002984  206efff4             movea.l  -$c(a6), a0
  002988  2d680028ffe0         move.l   $28(a0), -$20(a6)
  00298E  206efff0             movea.l  -$10(a6), a0
  002992  226efff0             movea.l  -$10(a6), a1
  002996  3028000a             move.w   $a(a0), d0
  00299A  c1e9000c             muls.w   $c(a1), d0
  00299E  b0aeffd8             cmp.l    -$28(a6), d0
  0029A2  660000bc             bne.w    loc_2A60
  0029A6  2e2effe4             move.l   -$1c(a6), d7
  0029AA  6604                 bne.b    loc_29B0
  0029AC  2e2effe0             move.l   -$20(a6), d7

loc_29B0:
  0029B0  6604                 bne.b    loc_29B6
  0029B2  2e2effdc             move.l   -$24(a6), d7

loc_29B6:
  0029B6  660c                 bne.b    loc_29C4
  0029B8  206efff4             movea.l  -$c(a6), a0
  0029BC  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_29C4:
  0029C4  660c                 bne.b    loc_29D2
  0029C6  206efff4             movea.l  -$c(a6), a0
  0029CA  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_29D2:
  0029D2  660c                 bne.b    loc_29E0
  0029D4  206efff4             movea.l  -$c(a6), a0
  0029D8  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_29E0:
  0029E0  6600007e             bne.w    loc_2A60
  0029E4  206efff0             movea.l  -$10(a6), a0
  0029E8  30280004             move.w   $4(a0), d0
  0029EC  48c0                 ext.l    d0
  0029EE  2d40ffcc             move.l   d0, -$34(a6)
  0029F2  202effcc             move.l   -$34(a6), d0
  0029F6  e280                 asr.l    #$1, d0
  0029F8  2d40ffcc             move.l   d0, -$34(a6)
  0029FC  206efff0             movea.l  -$10(a6), a0
  002A00  3028000a             move.w   $a(a0), d0
  002A04  48c0                 ext.l    d0
  002A06  222effcc             move.l   -$34(a6), d1
  002A0A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002A0E  2d41ffcc             move.l   d1, -$34(a6)
  002A12  06ae0000000efff0     addi.l   #$e, -$10(a6)
  002A1A  06ae0000000effec     addi.l   #$e, -$14(a6)
  002A22  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_2A2A:
  002A2A  53aeffcc             subq.l   #$1, -$34(a6)
  002A2E  202effcc             move.l   -$34(a6), d0
  002A32  5280                 addq.l   #$1, d0
  002A34  4a80                 tst.l    d0
  002A36  67000024             beq.w    loc_2A5C
  002A3A  206efff0             movea.l  -$10(a6), a0
  002A3E  226effec             movea.l  -$14(a6), a1
  002A42  3010                 move.w   (a0), d0
  002A44  8051                 or.w     (a1), d0
  002A46  4640                 not.w    d0
  002A48  206effe8             movea.l  -$18(a6), a0
  002A4C  3080                 move.w   d0, (a0)
  002A4E  54aefff0             addq.l   #$2, -$10(a6)
  002A52  54aeffec             addq.l   #$2, -$14(a6)
  002A56  54aeffe8             addq.l   #$2, -$18(a6)
  002A5A  60ce                 bra.b    loc_2A2A

loc_2A5C:
  002A5C  4efa00ae             jmp      loc_2B0C(pc)

loc_2A60:
  002A60  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_2A64:
  002A64  53aeffd8             subq.l   #$1, -$28(a6)
  002A68  202effd8             move.l   -$28(a6), d0
  002A6C  5280                 addq.l   #$1, d0
  002A6E  4a80                 tst.l    d0
  002A70  6700006a             beq.w    loc_2ADC
  002A74  202efff0             move.l   -$10(a6), d0
  002A78  222effe4             move.l   -$1c(a6), d1
  002A7C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002A80  4a80                 tst.l    d0
  002A82  660e                 bne.b    loc_2A92
  002A84  202effec             move.l   -$14(a6), d0
  002A88  222effe0             move.l   -$20(a6), d1
  002A8C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002A90  4a80                 tst.l    d0

loc_2A92:
  002A92  56c0                 sne.b    d0
  002A94  4400                 neg.b    d0
  002A96  4880                 ext.w    d0
  002A98  48c0                 ext.l    d0
  002A9A  2d40ffcc             move.l   d0, -$34(a6)
  002A9E  2e2effcc             move.l   -$34(a6), d7
  002AA2  57c2                 seq.b    d2
  002AA4  4402                 neg.b    d2
  002AA6  4882                 ext.w    d2
  002AA8  48c2                 ext.l    d2
  002AAA  202effe8             move.l   -$18(a6), d0
  002AAE  222effdc             move.l   -$24(a6), d1
  002AB2  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002AB6  206efff4             movea.l  -$c(a6), a0
  002ABA  2028000c             move.l   $c(a0), d0
  002ABE  d1aeffdc             add.l    d0, -$24(a6)
  002AC2  206efff4             movea.l  -$c(a6), a0
  002AC6  2028001c             move.l   $1c(a0), d0
  002ACA  d1aeffe4             add.l    d0, -$1c(a6)
  002ACE  206efff4             movea.l  -$c(a6), a0
  002AD2  2028002c             move.l   $2c(a0), d0
  002AD6  d1aeffe0             add.l    d0, -$20(a6)
  002ADA  6088                 bra.b    loc_2A64

loc_2ADC:
  002ADC  4efa002e             jmp      loc_2B0C(pc)

loc_2AE0:
  002AE0  700c                 moveq    #$c, d0
  002AE2  6000f5c8             bra.w    loc_20AC
  002AE6  4efa0024             jmp      loc_2B0C(pc)

loc_2AEA:
  002AEA  0680fffffffe         addi.l   #$fffffffe, d0
  002AF0  6700fcba             beq.w    loc_27AC
  002AF4  5380                 subq.l   #$1, d0
  002AF6  6700fd60             beq.w    loc_2858
  002AFA  04800000000a         subi.l   #$a, d0
  002B00  6700fe78             beq.w    loc_297A
  002B04  5380                 subq.l   #$1, d0
  002B06  6700fe72             beq.w    loc_297A
  002B0A  60d4                 bra.b    loc_2AE0

loc_2B0C:
  002B0C  4efa002e             jmp      loc_2B3C(pc)

loc_2B10:
  002B10  700c                 moveq    #$c, d0
  002B12  6000f598             bra.w    loc_20AC
  002B16  4efa0024             jmp      loc_2B3C(pc)

loc_2B1A:
  002B1A  0680fffffffe         addi.l   #$fffffffe, d0
  002B20  6700f526             beq.w    loc_2048
  002B24  5380                 subq.l   #$1, d0
  002B26  6700f814             beq.w    loc_233C
  002B2A  04800000000a         subi.l   #$a, d0
  002B30  6700fc5a             beq.w    loc_278C
  002B34  5380                 subq.l   #$1, d0
  002B36  6700fc54             beq.w    loc_278C
  002B3A  60d4                 bra.b    loc_2B10

loc_2B3C:
  002B3C  4efa001e             jmp      loc_2B5C(pc)

loc_2B40:
  002B40  700c                 moveq    #$c, d0
  002B42  6000f568             bra.w    loc_20AC
  002B46  4efa0014             jmp      loc_2B5C(pc)

loc_2B4A:
  002B4A  0680fffffff3         addi.l   #$fffffff3, d0
  002B50  6700f4d6             beq.w    loc_2028
  002B54  5380                 subq.l   #$1, d0
  002B56  6700f4d0             beq.w    loc_2028
  002B5A  60e4                 bra.b    loc_2B40

loc_2B5C:
  002B5C  4280                 clr.l    d0
  002B5E  6000f54c             bra.w    loc_20AC

JT219:
  002B62  4e56ff86             link.w   a6, #$ff86
  002B66  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  002B6C  41edf130             lea.l    -$ed0(a5), a0
  002B70  302df12e             move.w   -$ed2(a5), d0
  002B74  c1fc019a             muls.w   #$19a, d0
  002B78  d1c0                 adda.l   d0, a0
  002B7A  2d680142ffc2         move.l   $142(a0), -$3e(a6)
  002B80  2d680146ffc6         move.l   $146(a0), -$3a(a6)
  002B86  3d68014affca         move.w   $14a(a0), -$36(a6)
  002B8C  2d7a1028ff86         move.l   $3bb6(pc), -$7a(a6)
  002B92  2d7a1026ff8a         move.l   $3bba(pc), -$76(a6)
  002B98  3d7a1024ff8e         move.w   $3bbe(pc), -$72(a6)
  002B9E  486effc2             pea.l    -$3e(a6)
  002BA2  486eff86             pea.l    -$7a(a6)
  002BA6  3f3c0002             move.w   #$2, -(a7)
  002BAA  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  002BAC  2d6eff86ffb8         move.l   -$7a(a6), -$48(a6)
  002BB2  2d6eff8affbc         move.l   -$76(a6), -$44(a6)
  002BB8  3d6eff8effc0         move.w   -$72(a6), -$40(a6)
  002BBE  2d7a0ff6ff86         move.l   $3bb6(pc), -$7a(a6)
  002BC4  2d7a0ff4ff8a         move.l   $3bba(pc), -$76(a6)
  002BCA  3d7a0ff2ff8e         move.w   $3bbe(pc), -$72(a6)
  002BD0  486effc2             pea.l    -$3e(a6)
  002BD4  486eff86             pea.l    -$7a(a6)
  002BD8  4267                 clr.w    -(a7)
  002BDA  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002BDC  2d6eff86ffae         move.l   -$7a(a6), -$52(a6)
  002BE2  2d6eff8affb2         move.l   -$76(a6), -$4e(a6)
  002BE8  3d6eff8effb6         move.w   -$72(a6), -$4a(a6)
  002BEE  206efff4             movea.l  -$c(a6), a0
  002BF2  2d680030ffd8         move.l   $30(a0), -$28(a6)
  002BF8  206efff4             movea.l  -$c(a6), a0
  002BFC  2010                 move.l   (a0), d0
  002BFE  4efa0ada             jmp      loc_36DA(pc)

loc_2C02:
  002C02  206efff4             movea.l  -$c(a6), a0
  002C06  2d680004ffe8         move.l   $4(a0), -$18(a6)
  002C0C  206efff4             movea.l  -$c(a6), a0
  002C10  2d680008ffdc         move.l   $8(a0), -$24(a6)
  002C16  206efff4             movea.l  -$c(a6), a0
  002C1A  20280010             move.l   $10(a0), d0
  002C1E  4efa0a8a             jmp      loc_36AA(pc)

loc_2C22:
  002C22  206efff4             movea.l  -$c(a6), a0
  002C26  226efff4             movea.l  -$c(a6), a1
  002C2A  20290018             move.l   $18(a1), d0
  002C2E  e588                 lsl.l    #$2, d0
  002C30  20680014             movea.l  $14(a0), a0
  002C34  d1c0                 adda.l   d0, a0
  002C36  2d48fff0             move.l   a0, -$10(a6)
  002C3A  206efff4             movea.l  -$c(a6), a0
  002C3E  20280020             move.l   $20(a0), d0
  002C42  4efa0294             jmp      loc_2ED8(pc)

loc_2C46:
  002C46  206efff4             movea.l  -$c(a6), a0
  002C4A  226efff4             movea.l  -$c(a6), a1
  002C4E  20290028             move.l   $28(a1), d0
  002C52  e588                 lsl.l    #$2, d0
  002C54  20680024             movea.l  $24(a0), a0
  002C58  d1c0                 adda.l   d0, a0
  002C5A  2d48ffec             move.l   a0, -$14(a6)

loc_2C5E:
  002C5E  53aeffd8             subq.l   #$1, -$28(a6)
  002C62  202effd8             move.l   -$28(a6), d0
  002C66  5280                 addq.l   #$1, d0
  002C68  4a80                 tst.l    d0
  002C6A  6700008e             beq.w    loc_2CFA
  002C6E  206efff0             movea.l  -$10(a6), a0
  002C72  0c9000000001         cmpi.l   #$1, (a0)
  002C78  6706                 beq.b    loc_2C80
  002C7A  206efff0             movea.l  -$10(a6), a0
  002C7E  2e10                 move.l   (a0), d7

loc_2C80:
  002C80  67000008             beq.w    loc_2C8A
  002C84  700c                 moveq    #$c, d0

loc_2C86:
  002C86  4e5e                 unlk     a6
  002C88  4e75                 rts

loc_2C8A:
  002C8A  206effec             movea.l  -$14(a6), a0
  002C8E  0c9000000001         cmpi.l   #$1, (a0)
  002C94  6706                 beq.b    loc_2C9C
  002C96  206effec             movea.l  -$14(a6), a0
  002C9A  2e10                 move.l   (a0), d7

loc_2C9C:
  002C9C  67000006             beq.w    loc_2CA4
  002CA0  700c                 moveq    #$c, d0
  002CA2  60e2                 bra.b    loc_2C86

loc_2CA4:
  002CA4  206efff0             movea.l  -$10(a6), a0
  002CA8  2e10                 move.l   (a0), d7
  002CAA  6606                 bne.b    loc_2CB2
  002CAC  206effec             movea.l  -$14(a6), a0
  002CB0  2e10                 move.l   (a0), d7

loc_2CB2:
  002CB2  56c0                 sne.b    d0
  002CB4  4400                 neg.b    d0
  002CB6  4880                 ext.w    d0
  002CB8  48c0                 ext.l    d0
  002CBA  2d40ffcc             move.l   d0, -$34(a6)
  002CBE  202effe8             move.l   -$18(a6), d0
  002CC2  222effdc             move.l   -$24(a6), d1
  002CC6  242effcc             move.l   -$34(a6), d2
  002CCA  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002CCE  206efff4             movea.l  -$c(a6), a0
  002CD2  2028000c             move.l   $c(a0), d0
  002CD6  d1aeffdc             add.l    d0, -$24(a6)
  002CDA  206efff4             movea.l  -$c(a6), a0
  002CDE  2028001c             move.l   $1c(a0), d0
  002CE2  e588                 lsl.l    #$2, d0
  002CE4  d1aefff0             add.l    d0, -$10(a6)
  002CE8  206efff4             movea.l  -$c(a6), a0
  002CEC  2028002c             move.l   $2c(a0), d0
  002CF0  e588                 lsl.l    #$2, d0
  002CF2  d1aeffec             add.l    d0, -$14(a6)
  002CF6  6000ff66             bra.w    loc_2C5E

loc_2CFA:
  002CFA  4efa01fe             jmp      loc_2EFA(pc)

loc_2CFE:
  002CFE  206efff4             movea.l  -$c(a6), a0
  002D02  226efff4             movea.l  -$c(a6), a1
  002D06  700a                 moveq    #$a, d0
  002D08  22290028             move.l   $28(a1), d1
  002D0C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002D10  20680024             movea.l  $24(a0), a0
  002D14  d1c1                 adda.l   d1, a0
  002D16  2d48ffec             move.l   a0, -$14(a6)

loc_2D1A:
  002D1A  53aeffd8             subq.l   #$1, -$28(a6)
  002D1E  202effd8             move.l   -$28(a6), d0
  002D22  5280                 addq.l   #$1, d0
  002D24  4a80                 tst.l    d0
  002D26  67000102             beq.w    loc_2E2A
  002D2A  206efff0             movea.l  -$10(a6), a0
  002D2E  0c9000000001         cmpi.l   #$1, (a0)
  002D34  6706                 beq.b    loc_2D3C
  002D36  206efff0             movea.l  -$10(a6), a0
  002D3A  2e10                 move.l   (a0), d7

loc_2D3C:
  002D3C  67000008             beq.w    loc_2D46
  002D40  700c                 moveq    #$c, d0
  002D42  6000ff42             bra.w    loc_2C86

loc_2D46:
  002D46  206effec             movea.l  -$14(a6), a0
  002D4A  486effc2             pea.l    -$3e(a6)
  002D4E  4850                 pea.l    (a0)
  002D50  3f3c000a             move.w   #$a, -(a7)
  002D54  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002D56  6426                 bcc.b    loc_2D7E
  002D58  206effec             movea.l  -$14(a6), a0
  002D5C  2248                 movea.l  a0, a1
  002D5E  41eeffc2             lea.l    -$3e(a6), a0
  002D62  2449                 movea.l  a1, a2
  002D64  43eeff86             lea.l    -$7a(a6), a1
  002D68  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  002D6C  2f09                 move.l   a1, -(a7)
  002D6E  4852                 pea.l    (a2)
  002D70  3f3c000a             move.w   #$a, -(a7)
  002D74  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002D76  6f06                 ble.b    loc_2D7E
  002D78  103c0001             move.b   #$1, d0
  002D7C  6002                 bra.b    loc_2D80

loc_2D7E:
  002D7E  4200                 clr.b    d0

loc_2D80:
  002D80  4a00                 tst.b    d0
  002D82  6700000a             beq.w    loc_2D8E
  002D86  42aeffd0             clr.l    -$30(a6)
  002D8A  4efa0046             jmp      loc_2DD2(pc)

loc_2D8E:
  002D8E  206effec             movea.l  -$14(a6), a0
  002D92  486effae             pea.l    -$52(a6)
  002D96  4850                 pea.l    (a0)
  002D98  3f3c000a             move.w   #$a, -(a7)
  002D9C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002D9E  6418                 bcc.b    loc_2DB8
  002DA0  206effec             movea.l  -$14(a6), a0
  002DA4  486effb8             pea.l    -$48(a6)
  002DA8  4850                 pea.l    (a0)
  002DAA  3f3c000a             move.w   #$a, -(a7)
  002DAE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002DB0  6f06                 ble.b    loc_2DB8
  002DB2  103c0001             move.b   #$1, d0
  002DB6  6002                 bra.b    loc_2DBA

loc_2DB8:
  002DB8  4200                 clr.b    d0

loc_2DBA:
  002DBA  4a00                 tst.b    d0
  002DBC  6700000e             beq.w    loc_2DCC
  002DC0  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  002DC8  4efa0008             jmp      loc_2DD2(pc)

loc_2DCC:
  002DCC  700c                 moveq    #$c, d0
  002DCE  6000feb6             bra.w    loc_2C86

loc_2DD2:
  002DD2  206efff0             movea.l  -$10(a6), a0
  002DD6  2e10                 move.l   (a0), d7
  002DD8  6604                 bne.b    loc_2DDE
  002DDA  2e2effd0             move.l   -$30(a6), d7

loc_2DDE:
  002DDE  56c0                 sne.b    d0
  002DE0  4400                 neg.b    d0
  002DE2  4880                 ext.w    d0
  002DE4  48c0                 ext.l    d0
  002DE6  2d40ffcc             move.l   d0, -$34(a6)
  002DEA  202effe8             move.l   -$18(a6), d0
  002DEE  222effdc             move.l   -$24(a6), d1
  002DF2  242effcc             move.l   -$34(a6), d2
  002DF6  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002DFA  206efff4             movea.l  -$c(a6), a0
  002DFE  2028000c             move.l   $c(a0), d0
  002E02  d1aeffdc             add.l    d0, -$24(a6)
  002E06  206efff4             movea.l  -$c(a6), a0
  002E0A  2028001c             move.l   $1c(a0), d0
  002E0E  e588                 lsl.l    #$2, d0
  002E10  d1aefff0             add.l    d0, -$10(a6)
  002E14  206efff4             movea.l  -$c(a6), a0
  002E18  700a                 moveq    #$a, d0
  002E1A  2228002c             move.l   $2c(a0), d1
  002E1E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002E22  d3aeffec             add.l    d1, -$14(a6)
  002E26  6000fef2             bra.w    loc_2D1A

loc_2E2A:
  002E2A  4efa00ce             jmp      loc_2EFA(pc)

loc_2E2E:
  002E2E  206efff4             movea.l  -$c(a6), a0
  002E32  2d680024ffec         move.l   $24(a0), -$14(a6)
  002E38  206efff4             movea.l  -$c(a6), a0
  002E3C  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_2E42:
  002E42  53aeffd8             subq.l   #$1, -$28(a6)
  002E46  202effd8             move.l   -$28(a6), d0
  002E4A  5280                 addq.l   #$1, d0
  002E4C  4a80                 tst.l    d0
  002E4E  6700007a             beq.w    loc_2ECA
  002E52  206efff0             movea.l  -$10(a6), a0
  002E56  0c9000000001         cmpi.l   #$1, (a0)
  002E5C  6706                 beq.b    loc_2E64
  002E5E  206efff0             movea.l  -$10(a6), a0
  002E62  2e10                 move.l   (a0), d7

loc_2E64:
  002E64  67000008             beq.w    loc_2E6E
  002E68  700c                 moveq    #$c, d0
  002E6A  6000fe1a             bra.w    loc_2C86

loc_2E6E:
  002E6E  206efff0             movea.l  -$10(a6), a0
  002E72  2e10                 move.l   (a0), d7
  002E74  660e                 bne.b    loc_2E84
  002E76  202effec             move.l   -$14(a6), d0
  002E7A  222effe0             move.l   -$20(a6), d1
  002E7E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002E82  4a80                 tst.l    d0

loc_2E84:
  002E84  56c0                 sne.b    d0
  002E86  4400                 neg.b    d0
  002E88  4880                 ext.w    d0
  002E8A  48c0                 ext.l    d0
  002E8C  2d40ffcc             move.l   d0, -$34(a6)
  002E90  202effe8             move.l   -$18(a6), d0
  002E94  222effdc             move.l   -$24(a6), d1
  002E98  242effcc             move.l   -$34(a6), d2
  002E9C  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002EA0  206efff4             movea.l  -$c(a6), a0
  002EA4  2028000c             move.l   $c(a0), d0
  002EA8  d1aeffdc             add.l    d0, -$24(a6)
  002EAC  206efff4             movea.l  -$c(a6), a0
  002EB0  2028001c             move.l   $1c(a0), d0
  002EB4  e588                 lsl.l    #$2, d0
  002EB6  d1aefff0             add.l    d0, -$10(a6)
  002EBA  206efff4             movea.l  -$c(a6), a0
  002EBE  2028002c             move.l   $2c(a0), d0
  002EC2  d1aeffe0             add.l    d0, -$20(a6)
  002EC6  6000ff7a             bra.w    loc_2E42

loc_2ECA:
  002ECA  4efa002e             jmp      loc_2EFA(pc)

loc_2ECE:
  002ECE  700c                 moveq    #$c, d0
  002ED0  6000fdb4             bra.w    loc_2C86
  002ED4  4efa0024             jmp      loc_2EFA(pc)

loc_2ED8:
  002ED8  0680fffffffe         addi.l   #$fffffffe, d0
  002EDE  6700fd66             beq.w    loc_2C46
  002EE2  5380                 subq.l   #$1, d0
  002EE4  6700fe18             beq.w    loc_2CFE
  002EE8  04800000000a         subi.l   #$a, d0
  002EEE  6700ff3e             beq.w    loc_2E2E
  002EF2  5380                 subq.l   #$1, d0
  002EF4  6700ff38             beq.w    loc_2E2E
  002EF8  60d4                 bra.b    loc_2ECE

loc_2EFA:
  002EFA  4efa07d0             jmp      loc_36CC(pc)

loc_2EFE:
  002EFE  206efff4             movea.l  -$c(a6), a0
  002F02  226efff4             movea.l  -$c(a6), a1
  002F06  700a                 moveq    #$a, d0
  002F08  22290018             move.l   $18(a1), d1
  002F0C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002F10  20680014             movea.l  $14(a0), a0
  002F14  d1c1                 adda.l   d1, a0
  002F16  2d48fff0             move.l   a0, -$10(a6)
  002F1A  206efff4             movea.l  -$c(a6), a0
  002F1E  20280020             move.l   $20(a0), d0
  002F22  4efa03ec             jmp      loc_3310(pc)

loc_2F26:
  002F26  206efff4             movea.l  -$c(a6), a0
  002F2A  226efff4             movea.l  -$c(a6), a1
  002F2E  20290028             move.l   $28(a1), d0
  002F32  e588                 lsl.l    #$2, d0
  002F34  20680024             movea.l  $24(a0), a0
  002F38  d1c0                 adda.l   d0, a0
  002F3A  2d48ffec             move.l   a0, -$14(a6)

loc_2F3E:
  002F3E  53aeffd8             subq.l   #$1, -$28(a6)
  002F42  202effd8             move.l   -$28(a6), d0
  002F46  5280                 addq.l   #$1, d0
  002F48  4a80                 tst.l    d0
  002F4A  67000102             beq.w    loc_304E
  002F4E  206efff0             movea.l  -$10(a6), a0
  002F52  486effc2             pea.l    -$3e(a6)
  002F56  4850                 pea.l    (a0)
  002F58  3f3c000a             move.w   #$a, -(a7)
  002F5C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002F5E  6426                 bcc.b    loc_2F86
  002F60  206efff0             movea.l  -$10(a6), a0
  002F64  2248                 movea.l  a0, a1
  002F66  41eeffc2             lea.l    -$3e(a6), a0
  002F6A  2449                 movea.l  a1, a2
  002F6C  43eeff86             lea.l    -$7a(a6), a1
  002F70  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  002F74  2f09                 move.l   a1, -(a7)
  002F76  4852                 pea.l    (a2)
  002F78  3f3c000a             move.w   #$a, -(a7)
  002F7C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002F7E  6f06                 ble.b    loc_2F86
  002F80  103c0001             move.b   #$1, d0
  002F84  6002                 bra.b    loc_2F88

loc_2F86:
  002F86  4200                 clr.b    d0

loc_2F88:
  002F88  4a00                 tst.b    d0
  002F8A  6700000a             beq.w    loc_2F96
  002F8E  42aeffd4             clr.l    -$2c(a6)
  002F92  4efa0046             jmp      loc_2FDA(pc)

loc_2F96:
  002F96  206efff0             movea.l  -$10(a6), a0
  002F9A  486effae             pea.l    -$52(a6)
  002F9E  4850                 pea.l    (a0)
  002FA0  3f3c000a             move.w   #$a, -(a7)
  002FA4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002FA6  6418                 bcc.b    loc_2FC0
  002FA8  206efff0             movea.l  -$10(a6), a0
  002FAC  486effb8             pea.l    -$48(a6)
  002FB0  4850                 pea.l    (a0)
  002FB2  3f3c000a             move.w   #$a, -(a7)
  002FB6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002FB8  6f06                 ble.b    loc_2FC0
  002FBA  103c0001             move.b   #$1, d0
  002FBE  6002                 bra.b    loc_2FC2

loc_2FC0:
  002FC0  4200                 clr.b    d0

loc_2FC2:
  002FC2  4a00                 tst.b    d0
  002FC4  6700000e             beq.w    loc_2FD4
  002FC8  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  002FD0  4efa0008             jmp      loc_2FDA(pc)

loc_2FD4:
  002FD4  700c                 moveq    #$c, d0
  002FD6  6000fcae             bra.w    loc_2C86

loc_2FDA:
  002FDA  206effec             movea.l  -$14(a6), a0
  002FDE  0c9000000001         cmpi.l   #$1, (a0)
  002FE4  6706                 beq.b    loc_2FEC
  002FE6  206effec             movea.l  -$14(a6), a0
  002FEA  2e10                 move.l   (a0), d7

loc_2FEC:
  002FEC  67000008             beq.w    loc_2FF6
  002FF0  700c                 moveq    #$c, d0
  002FF2  6000fc92             bra.w    loc_2C86

loc_2FF6:
  002FF6  2e2effd4             move.l   -$2c(a6), d7
  002FFA  6606                 bne.b    loc_3002
  002FFC  206effec             movea.l  -$14(a6), a0
  003000  2e10                 move.l   (a0), d7

loc_3002:
  003002  56c0                 sne.b    d0
  003004  4400                 neg.b    d0
  003006  4880                 ext.w    d0
  003008  48c0                 ext.l    d0
  00300A  2d40ffcc             move.l   d0, -$34(a6)
  00300E  202effe8             move.l   -$18(a6), d0
  003012  222effdc             move.l   -$24(a6), d1
  003016  242effcc             move.l   -$34(a6), d2
  00301A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  00301E  206efff4             movea.l  -$c(a6), a0
  003022  2028000c             move.l   $c(a0), d0
  003026  d1aeffdc             add.l    d0, -$24(a6)
  00302A  206efff4             movea.l  -$c(a6), a0
  00302E  700a                 moveq    #$a, d0
  003030  2228001c             move.l   $1c(a0), d1
  003034  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003038  d3aefff0             add.l    d1, -$10(a6)
  00303C  206efff4             movea.l  -$c(a6), a0
  003040  2028002c             move.l   $2c(a0), d0
  003044  e588                 lsl.l    #$2, d0
  003046  d1aeffec             add.l    d0, -$14(a6)
  00304A  6000fef2             bra.w    loc_2F3E

loc_304E:
  00304E  4efa02e2             jmp      loc_3332(pc)

loc_3052:
  003052  206efff4             movea.l  -$c(a6), a0
  003056  226efff4             movea.l  -$c(a6), a1
  00305A  700a                 moveq    #$a, d0
  00305C  22290028             move.l   $28(a1), d1
  003060  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003064  20680024             movea.l  $24(a0), a0
  003068  d1c1                 adda.l   d1, a0
  00306A  2d48ffec             move.l   a0, -$14(a6)

loc_306E:
  00306E  53aeffd8             subq.l   #$1, -$28(a6)
  003072  202effd8             move.l   -$28(a6), d0
  003076  5280                 addq.l   #$1, d0
  003078  4a80                 tst.l    d0
  00307A  67000174             beq.w    loc_31F0
  00307E  206efff0             movea.l  -$10(a6), a0
  003082  486effc2             pea.l    -$3e(a6)
  003086  4850                 pea.l    (a0)
  003088  3f3c000a             move.w   #$a, -(a7)
  00308C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00308E  6426                 bcc.b    loc_30B6
  003090  206efff0             movea.l  -$10(a6), a0
  003094  2248                 movea.l  a0, a1
  003096  41eeffc2             lea.l    -$3e(a6), a0
  00309A  2449                 movea.l  a1, a2
  00309C  43eeff86             lea.l    -$7a(a6), a1
  0030A0  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0030A4  2f09                 move.l   a1, -(a7)
  0030A6  4852                 pea.l    (a2)
  0030A8  3f3c000a             move.w   #$a, -(a7)
  0030AC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0030AE  6f06                 ble.b    loc_30B6
  0030B0  103c0001             move.b   #$1, d0
  0030B4  6002                 bra.b    loc_30B8

loc_30B6:
  0030B6  4200                 clr.b    d0

loc_30B8:
  0030B8  4a00                 tst.b    d0
  0030BA  6700000a             beq.w    loc_30C6
  0030BE  42aeffd4             clr.l    -$2c(a6)
  0030C2  4efa0046             jmp      loc_310A(pc)

loc_30C6:
  0030C6  206efff0             movea.l  -$10(a6), a0
  0030CA  486effae             pea.l    -$52(a6)
  0030CE  4850                 pea.l    (a0)
  0030D0  3f3c000a             move.w   #$a, -(a7)
  0030D4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0030D6  6418                 bcc.b    loc_30F0
  0030D8  206efff0             movea.l  -$10(a6), a0
  0030DC  486effb8             pea.l    -$48(a6)
  0030E0  4850                 pea.l    (a0)
  0030E2  3f3c000a             move.w   #$a, -(a7)
  0030E6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0030E8  6f06                 ble.b    loc_30F0
  0030EA  103c0001             move.b   #$1, d0
  0030EE  6002                 bra.b    loc_30F2

loc_30F0:
  0030F0  4200                 clr.b    d0

loc_30F2:
  0030F2  4a00                 tst.b    d0
  0030F4  6700000e             beq.w    loc_3104
  0030F8  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  003100  4efa0008             jmp      loc_310A(pc)

loc_3104:
  003104  700c                 moveq    #$c, d0
  003106  6000fb7e             bra.w    loc_2C86

loc_310A:
  00310A  206effec             movea.l  -$14(a6), a0
  00310E  486effc2             pea.l    -$3e(a6)
  003112  4850                 pea.l    (a0)
  003114  3f3c000a             move.w   #$a, -(a7)
  003118  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00311A  6426                 bcc.b    loc_3142
  00311C  206effec             movea.l  -$14(a6), a0
  003120  2248                 movea.l  a0, a1
  003122  41eeffc2             lea.l    -$3e(a6), a0
  003126  2449                 movea.l  a1, a2
  003128  43eeff86             lea.l    -$7a(a6), a1
  00312C  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  003130  2f09                 move.l   a1, -(a7)
  003132  4852                 pea.l    (a2)
  003134  3f3c000a             move.w   #$a, -(a7)
  003138  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00313A  6f06                 ble.b    loc_3142
  00313C  103c0001             move.b   #$1, d0
  003140  6002                 bra.b    loc_3144

loc_3142:
  003142  4200                 clr.b    d0

loc_3144:
  003144  4a00                 tst.b    d0
  003146  6700000a             beq.w    loc_3152
  00314A  42aeffd0             clr.l    -$30(a6)
  00314E  4efa0046             jmp      loc_3196(pc)

loc_3152:
  003152  206effec             movea.l  -$14(a6), a0
  003156  486effae             pea.l    -$52(a6)
  00315A  4850                 pea.l    (a0)
  00315C  3f3c000a             move.w   #$a, -(a7)
  003160  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003162  6418                 bcc.b    loc_317C
  003164  206effec             movea.l  -$14(a6), a0
  003168  486effb8             pea.l    -$48(a6)
  00316C  4850                 pea.l    (a0)
  00316E  3f3c000a             move.w   #$a, -(a7)
  003172  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003174  6f06                 ble.b    loc_317C
  003176  103c0001             move.b   #$1, d0
  00317A  6002                 bra.b    loc_317E

loc_317C:
  00317C  4200                 clr.b    d0

loc_317E:
  00317E  4a00                 tst.b    d0
  003180  6700000e             beq.w    loc_3190
  003184  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  00318C  4efa0008             jmp      loc_3196(pc)

loc_3190:
  003190  700c                 moveq    #$c, d0
  003192  6000faf2             bra.w    loc_2C86

loc_3196:
  003196  2e2effd4             move.l   -$2c(a6), d7
  00319A  6604                 bne.b    loc_31A0
  00319C  2e2effd0             move.l   -$30(a6), d7

loc_31A0:
  0031A0  56c0                 sne.b    d0
  0031A2  4400                 neg.b    d0
  0031A4  4880                 ext.w    d0
  0031A6  48c0                 ext.l    d0
  0031A8  2d40ffcc             move.l   d0, -$34(a6)
  0031AC  202effe8             move.l   -$18(a6), d0
  0031B0  222effdc             move.l   -$24(a6), d1
  0031B4  242effcc             move.l   -$34(a6), d2
  0031B8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0031BC  206efff4             movea.l  -$c(a6), a0
  0031C0  2028000c             move.l   $c(a0), d0
  0031C4  d1aeffdc             add.l    d0, -$24(a6)
  0031C8  206efff4             movea.l  -$c(a6), a0
  0031CC  700a                 moveq    #$a, d0
  0031CE  2228001c             move.l   $1c(a0), d1
  0031D2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0031D6  d3aefff0             add.l    d1, -$10(a6)
  0031DA  206efff4             movea.l  -$c(a6), a0
  0031DE  700a                 moveq    #$a, d0
  0031E0  2228002c             move.l   $2c(a0), d1
  0031E4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0031E8  d3aeffec             add.l    d1, -$14(a6)
  0031EC  6000fe80             bra.w    loc_306E

loc_31F0:
  0031F0  4efa0140             jmp      loc_3332(pc)

loc_31F4:
  0031F4  206efff4             movea.l  -$c(a6), a0
  0031F8  2d680024ffec         move.l   $24(a0), -$14(a6)
  0031FE  206efff4             movea.l  -$c(a6), a0
  003202  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_3208:
  003208  53aeffd8             subq.l   #$1, -$28(a6)
  00320C  202effd8             move.l   -$28(a6), d0
  003210  5280                 addq.l   #$1, d0
  003212  4a80                 tst.l    d0
  003214  670000ec             beq.w    loc_3302
  003218  206efff0             movea.l  -$10(a6), a0
  00321C  486effc2             pea.l    -$3e(a6)
  003220  4850                 pea.l    (a0)
  003222  3f3c000a             move.w   #$a, -(a7)
  003226  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003228  6426                 bcc.b    loc_3250
  00322A  206efff0             movea.l  -$10(a6), a0
  00322E  2248                 movea.l  a0, a1
  003230  41eeffc2             lea.l    -$3e(a6), a0
  003234  2449                 movea.l  a1, a2
  003236  43eeff86             lea.l    -$7a(a6), a1
  00323A  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00323E  2f09                 move.l   a1, -(a7)
  003240  4852                 pea.l    (a2)
  003242  3f3c000a             move.w   #$a, -(a7)
  003246  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003248  6f06                 ble.b    loc_3250
  00324A  103c0001             move.b   #$1, d0
  00324E  6002                 bra.b    loc_3252

loc_3250:
  003250  4200                 clr.b    d0

loc_3252:
  003252  4a00                 tst.b    d0
  003254  6700000a             beq.w    loc_3260
  003258  42aeffd4             clr.l    -$2c(a6)
  00325C  4efa0046             jmp      loc_32A4(pc)

loc_3260:
  003260  206efff0             movea.l  -$10(a6), a0
  003264  486effae             pea.l    -$52(a6)
  003268  4850                 pea.l    (a0)
  00326A  3f3c000a             move.w   #$a, -(a7)
  00326E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003270  6418                 bcc.b    loc_328A
  003272  206efff0             movea.l  -$10(a6), a0
  003276  486effb8             pea.l    -$48(a6)
  00327A  4850                 pea.l    (a0)
  00327C  3f3c000a             move.w   #$a, -(a7)
  003280  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003282  6f06                 ble.b    loc_328A
  003284  103c0001             move.b   #$1, d0
  003288  6002                 bra.b    loc_328C

loc_328A:
  00328A  4200                 clr.b    d0

loc_328C:
  00328C  4a00                 tst.b    d0
  00328E  6700000e             beq.w    loc_329E
  003292  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  00329A  4efa0008             jmp      loc_32A4(pc)

loc_329E:
  00329E  700c                 moveq    #$c, d0
  0032A0  6000f9e4             bra.w    loc_2C86

loc_32A4:
  0032A4  2e2effd4             move.l   -$2c(a6), d7
  0032A8  660e                 bne.b    loc_32B8
  0032AA  202effec             move.l   -$14(a6), d0
  0032AE  222effe0             move.l   -$20(a6), d1
  0032B2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0032B6  4a80                 tst.l    d0

loc_32B8:
  0032B8  56c0                 sne.b    d0
  0032BA  4400                 neg.b    d0
  0032BC  4880                 ext.w    d0
  0032BE  48c0                 ext.l    d0
  0032C0  2d40ffcc             move.l   d0, -$34(a6)
  0032C4  202effe8             move.l   -$18(a6), d0
  0032C8  222effdc             move.l   -$24(a6), d1
  0032CC  242effcc             move.l   -$34(a6), d2
  0032D0  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0032D4  206efff4             movea.l  -$c(a6), a0
  0032D8  2028000c             move.l   $c(a0), d0
  0032DC  d1aeffdc             add.l    d0, -$24(a6)
  0032E0  206efff4             movea.l  -$c(a6), a0
  0032E4  700a                 moveq    #$a, d0
  0032E6  2228001c             move.l   $1c(a0), d1
  0032EA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0032EE  d3aefff0             add.l    d1, -$10(a6)
  0032F2  206efff4             movea.l  -$c(a6), a0
  0032F6  2028002c             move.l   $2c(a0), d0
  0032FA  d1aeffe0             add.l    d0, -$20(a6)
  0032FE  6000ff08             bra.w    loc_3208

loc_3302:
  003302  4efa002e             jmp      loc_3332(pc)

loc_3306:
  003306  700c                 moveq    #$c, d0
  003308  6000f97c             bra.w    loc_2C86
  00330C  4efa0024             jmp      loc_3332(pc)

loc_3310:
  003310  0680fffffffe         addi.l   #$fffffffe, d0
  003316  6700fc0e             beq.w    loc_2F26
  00331A  5380                 subq.l   #$1, d0
  00331C  6700fd34             beq.w    loc_3052
  003320  04800000000a         subi.l   #$a, d0
  003326  6700fecc             beq.w    loc_31F4
  00332A  5380                 subq.l   #$1, d0
  00332C  6700fec6             beq.w    loc_31F4
  003330  60d4                 bra.b    loc_3306

loc_3332:
  003332  4efa0398             jmp      loc_36CC(pc)

loc_3336:
  003336  206efff4             movea.l  -$c(a6), a0
  00333A  2d680014fff0         move.l   $14(a0), -$10(a6)
  003340  206efff4             movea.l  -$c(a6), a0
  003344  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00334A  206efff4             movea.l  -$c(a6), a0
  00334E  20280020             move.l   $20(a0), d0
  003352  4efa0326             jmp      loc_367A(pc)

loc_3356:
  003356  206efff4             movea.l  -$c(a6), a0
  00335A  226efff4             movea.l  -$c(a6), a1
  00335E  20290028             move.l   $28(a1), d0
  003362  e588                 lsl.l    #$2, d0
  003364  20680024             movea.l  $24(a0), a0
  003368  d1c0                 adda.l   d0, a0
  00336A  2d48ffec             move.l   a0, -$14(a6)

loc_336E:
  00336E  53aeffd8             subq.l   #$1, -$28(a6)
  003372  202effd8             move.l   -$28(a6), d0
  003376  5280                 addq.l   #$1, d0
  003378  4a80                 tst.l    d0
  00337A  6700007a             beq.w    loc_33F6
  00337E  206effec             movea.l  -$14(a6), a0
  003382  0c9000000001         cmpi.l   #$1, (a0)
  003388  6706                 beq.b    loc_3390
  00338A  206effec             movea.l  -$14(a6), a0
  00338E  2e10                 move.l   (a0), d7

loc_3390:
  003390  67000008             beq.w    loc_339A
  003394  700c                 moveq    #$c, d0
  003396  6000f8ee             bra.w    loc_2C86

loc_339A:
  00339A  202efff0             move.l   -$10(a6), d0
  00339E  222effe4             move.l   -$1c(a6), d1
  0033A2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0033A6  4a80                 tst.l    d0
  0033A8  6606                 bne.b    loc_33B0
  0033AA  206effec             movea.l  -$14(a6), a0
  0033AE  2e10                 move.l   (a0), d7

loc_33B0:
  0033B0  56c0                 sne.b    d0
  0033B2  4400                 neg.b    d0
  0033B4  4880                 ext.w    d0
  0033B6  48c0                 ext.l    d0
  0033B8  2d40ffcc             move.l   d0, -$34(a6)
  0033BC  202effe8             move.l   -$18(a6), d0
  0033C0  222effdc             move.l   -$24(a6), d1
  0033C4  242effcc             move.l   -$34(a6), d2
  0033C8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0033CC  206efff4             movea.l  -$c(a6), a0
  0033D0  2028000c             move.l   $c(a0), d0
  0033D4  d1aeffdc             add.l    d0, -$24(a6)
  0033D8  206efff4             movea.l  -$c(a6), a0
  0033DC  2028001c             move.l   $1c(a0), d0
  0033E0  d1aeffe4             add.l    d0, -$1c(a6)
  0033E4  206efff4             movea.l  -$c(a6), a0
  0033E8  2028002c             move.l   $2c(a0), d0
  0033EC  e588                 lsl.l    #$2, d0
  0033EE  d1aeffec             add.l    d0, -$14(a6)
  0033F2  6000ff7a             bra.w    loc_336E

loc_33F6:
  0033F6  4efa02a4             jmp      loc_369C(pc)

loc_33FA:
  0033FA  206efff4             movea.l  -$c(a6), a0
  0033FE  226efff4             movea.l  -$c(a6), a1
  003402  700a                 moveq    #$a, d0
  003404  22290028             move.l   $28(a1), d1
  003408  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00340C  20680024             movea.l  $24(a0), a0
  003410  d1c1                 adda.l   d1, a0
  003412  2d48ffec             move.l   a0, -$14(a6)

loc_3416:
  003416  53aeffd8             subq.l   #$1, -$28(a6)
  00341A  202effd8             move.l   -$28(a6), d0
  00341E  5280                 addq.l   #$1, d0
  003420  4a80                 tst.l    d0
  003422  670000ec             beq.w    loc_3510
  003426  206effec             movea.l  -$14(a6), a0
  00342A  486effc2             pea.l    -$3e(a6)
  00342E  4850                 pea.l    (a0)
  003430  3f3c000a             move.w   #$a, -(a7)
  003434  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003436  6426                 bcc.b    loc_345E
  003438  206effec             movea.l  -$14(a6), a0
  00343C  2248                 movea.l  a0, a1
  00343E  41eeffc2             lea.l    -$3e(a6), a0
  003442  2449                 movea.l  a1, a2
  003444  43eeff86             lea.l    -$7a(a6), a1
  003448  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00344C  2f09                 move.l   a1, -(a7)
  00344E  4852                 pea.l    (a2)
  003450  3f3c000a             move.w   #$a, -(a7)
  003454  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003456  6f06                 ble.b    loc_345E
  003458  103c0001             move.b   #$1, d0
  00345C  6002                 bra.b    loc_3460

loc_345E:
  00345E  4200                 clr.b    d0

loc_3460:
  003460  4a00                 tst.b    d0
  003462  6700000a             beq.w    loc_346E
  003466  42aeffd0             clr.l    -$30(a6)
  00346A  4efa0046             jmp      loc_34B2(pc)

loc_346E:
  00346E  206effec             movea.l  -$14(a6), a0
  003472  486effae             pea.l    -$52(a6)
  003476  4850                 pea.l    (a0)
  003478  3f3c000a             move.w   #$a, -(a7)
  00347C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00347E  6418                 bcc.b    loc_3498
  003480  206effec             movea.l  -$14(a6), a0
  003484  486effb8             pea.l    -$48(a6)
  003488  4850                 pea.l    (a0)
  00348A  3f3c000a             move.w   #$a, -(a7)
  00348E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003490  6f06                 ble.b    loc_3498
  003492  103c0001             move.b   #$1, d0
  003496  6002                 bra.b    loc_349A

loc_3498:
  003498  4200                 clr.b    d0

loc_349A:
  00349A  4a00                 tst.b    d0
  00349C  6700000e             beq.w    loc_34AC
  0034A0  2d7c00000001ffd0     move.l   #$1, -$30(a6)
  0034A8  4efa0008             jmp      loc_34B2(pc)

loc_34AC:
  0034AC  700c                 moveq    #$c, d0
  0034AE  6000f7d6             bra.w    loc_2C86

loc_34B2:
  0034B2  202efff0             move.l   -$10(a6), d0
  0034B6  222effe4             move.l   -$1c(a6), d1
  0034BA  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0034BE  4a80                 tst.l    d0
  0034C0  6604                 bne.b    loc_34C6
  0034C2  2e2effd0             move.l   -$30(a6), d7

loc_34C6:
  0034C6  56c0                 sne.b    d0
  0034C8  4400                 neg.b    d0
  0034CA  4880                 ext.w    d0
  0034CC  48c0                 ext.l    d0
  0034CE  2d40ffcc             move.l   d0, -$34(a6)
  0034D2  202effe8             move.l   -$18(a6), d0
  0034D6  222effdc             move.l   -$24(a6), d1
  0034DA  242effcc             move.l   -$34(a6), d2
  0034DE  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0034E2  206efff4             movea.l  -$c(a6), a0
  0034E6  2028000c             move.l   $c(a0), d0
  0034EA  d1aeffdc             add.l    d0, -$24(a6)
  0034EE  206efff4             movea.l  -$c(a6), a0
  0034F2  2028001c             move.l   $1c(a0), d0
  0034F6  d1aeffe4             add.l    d0, -$1c(a6)
  0034FA  206efff4             movea.l  -$c(a6), a0
  0034FE  700a                 moveq    #$a, d0
  003500  2228002c             move.l   $2c(a0), d1
  003504  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003508  d3aeffec             add.l    d1, -$14(a6)
  00350C  6000ff08             bra.w    loc_3416

loc_3510:
  003510  4efa018a             jmp      loc_369C(pc)

loc_3514:
  003514  206efff4             movea.l  -$c(a6), a0
  003518  2d680024ffec         move.l   $24(a0), -$14(a6)
  00351E  206efff4             movea.l  -$c(a6), a0
  003522  2d680028ffe0         move.l   $28(a0), -$20(a6)
  003528  206efff0             movea.l  -$10(a6), a0
  00352C  226efff0             movea.l  -$10(a6), a1
  003530  3028000a             move.w   $a(a0), d0
  003534  c1e9000c             muls.w   $c(a1), d0
  003538  b0aeffd8             cmp.l    -$28(a6), d0
  00353C  660000ba             bne.w    loc_35F8
  003540  2e2effe4             move.l   -$1c(a6), d7
  003544  6604                 bne.b    loc_354A
  003546  2e2effe0             move.l   -$20(a6), d7

loc_354A:
  00354A  6604                 bne.b    loc_3550
  00354C  2e2effdc             move.l   -$24(a6), d7

loc_3550:
  003550  660c                 bne.b    loc_355E
  003552  206efff4             movea.l  -$c(a6), a0
  003556  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_355E:
  00355E  660c                 bne.b    loc_356C
  003560  206efff4             movea.l  -$c(a6), a0
  003564  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_356C:
  00356C  660c                 bne.b    loc_357A
  00356E  206efff4             movea.l  -$c(a6), a0
  003572  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_357A:
  00357A  6600007c             bne.w    loc_35F8
  00357E  206efff0             movea.l  -$10(a6), a0
  003582  30280004             move.w   $4(a0), d0
  003586  48c0                 ext.l    d0
  003588  2d40ffcc             move.l   d0, -$34(a6)
  00358C  202effcc             move.l   -$34(a6), d0
  003590  e280                 asr.l    #$1, d0
  003592  2d40ffcc             move.l   d0, -$34(a6)
  003596  206efff0             movea.l  -$10(a6), a0
  00359A  3028000a             move.w   $a(a0), d0
  00359E  48c0                 ext.l    d0
  0035A0  222effcc             move.l   -$34(a6), d1
  0035A4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0035A8  2d41ffcc             move.l   d1, -$34(a6)
  0035AC  06ae0000000efff0     addi.l   #$e, -$10(a6)
  0035B4  06ae0000000effec     addi.l   #$e, -$14(a6)
  0035BC  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_35C4:
  0035C4  53aeffcc             subq.l   #$1, -$34(a6)
  0035C8  202effcc             move.l   -$34(a6), d0
  0035CC  5280                 addq.l   #$1, d0
  0035CE  4a80                 tst.l    d0
  0035D0  67000022             beq.w    loc_35F4
  0035D4  206efff0             movea.l  -$10(a6), a0
  0035D8  226effec             movea.l  -$14(a6), a1
  0035DC  3010                 move.w   (a0), d0
  0035DE  8051                 or.w     (a1), d0
  0035E0  206effe8             movea.l  -$18(a6), a0
  0035E4  3080                 move.w   d0, (a0)
  0035E6  54aefff0             addq.l   #$2, -$10(a6)
  0035EA  54aeffec             addq.l   #$2, -$14(a6)
  0035EE  54aeffe8             addq.l   #$2, -$18(a6)
  0035F2  60d0                 bra.b    loc_35C4

loc_35F4:
  0035F4  4efa00a6             jmp      loc_369C(pc)

loc_35F8:
  0035F8  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_35FC:
  0035FC  53aeffd8             subq.l   #$1, -$28(a6)
  003600  202effd8             move.l   -$28(a6), d0
  003604  5280                 addq.l   #$1, d0
  003606  4a80                 tst.l    d0
  003608  67000062             beq.w    loc_366C
  00360C  202efff0             move.l   -$10(a6), d0
  003610  222effe4             move.l   -$1c(a6), d1
  003614  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003618  4a80                 tst.l    d0
  00361A  660e                 bne.b    loc_362A
  00361C  202effec             move.l   -$14(a6), d0
  003620  222effe0             move.l   -$20(a6), d1
  003624  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003628  4a80                 tst.l    d0

loc_362A:
  00362A  56c0                 sne.b    d0
  00362C  4400                 neg.b    d0
  00362E  4880                 ext.w    d0
  003630  48c0                 ext.l    d0
  003632  2d40ffcc             move.l   d0, -$34(a6)
  003636  202effe8             move.l   -$18(a6), d0
  00363A  222effdc             move.l   -$24(a6), d1
  00363E  242effcc             move.l   -$34(a6), d2
  003642  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  003646  206efff4             movea.l  -$c(a6), a0
  00364A  2028000c             move.l   $c(a0), d0
  00364E  d1aeffdc             add.l    d0, -$24(a6)
  003652  206efff4             movea.l  -$c(a6), a0
  003656  2028001c             move.l   $1c(a0), d0
  00365A  d1aeffe4             add.l    d0, -$1c(a6)
  00365E  206efff4             movea.l  -$c(a6), a0
  003662  2028002c             move.l   $2c(a0), d0
  003666  d1aeffe0             add.l    d0, -$20(a6)
  00366A  6090                 bra.b    loc_35FC

loc_366C:
  00366C  4efa002e             jmp      loc_369C(pc)

loc_3670:
  003670  700c                 moveq    #$c, d0
  003672  6000f612             bra.w    loc_2C86
  003676  4efa0024             jmp      loc_369C(pc)

loc_367A:
  00367A  0680fffffffe         addi.l   #$fffffffe, d0
  003680  6700fcd4             beq.w    loc_3356
  003684  5380                 subq.l   #$1, d0
  003686  6700fd72             beq.w    loc_33FA
  00368A  04800000000a         subi.l   #$a, d0
  003690  6700fe82             beq.w    loc_3514
  003694  5380                 subq.l   #$1, d0
  003696  6700fe7c             beq.w    loc_3514
  00369A  60d4                 bra.b    loc_3670

loc_369C:
  00369C  4efa002e             jmp      loc_36CC(pc)

loc_36A0:
  0036A0  700c                 moveq    #$c, d0
  0036A2  6000f5e2             bra.w    loc_2C86
  0036A6  4efa0024             jmp      loc_36CC(pc)

loc_36AA:
  0036AA  0680fffffffe         addi.l   #$fffffffe, d0
  0036B0  6700f570             beq.w    loc_2C22
  0036B4  5380                 subq.l   #$1, d0
  0036B6  6700f846             beq.w    loc_2EFE
  0036BA  04800000000a         subi.l   #$a, d0
  0036C0  6700fc74             beq.w    loc_3336
  0036C4  5380                 subq.l   #$1, d0
  0036C6  6700fc6e             beq.w    loc_3336
  0036CA  60d4                 bra.b    loc_36A0

loc_36CC:
  0036CC  4efa001e             jmp      loc_36EC(pc)

loc_36D0:
  0036D0  700c                 moveq    #$c, d0
  0036D2  6000f5b2             bra.w    loc_2C86
  0036D6  4efa0014             jmp      loc_36EC(pc)

loc_36DA:
  0036DA  0680fffffff3         addi.l   #$fffffff3, d0
  0036E0  6700f520             beq.w    loc_2C02
  0036E4  5380                 subq.l   #$1, d0
  0036E6  6700f51a             beq.w    loc_2C02
  0036EA  60e4                 bra.b    loc_36D0

loc_36EC:
  0036EC  4280                 clr.l    d0
  0036EE  6000f596             bra.w    loc_2C86

JT215:
  0036F2  4e56ff98             link.w   a6, #$ff98
  0036F6  2d4efffc             move.l   a6, -$4(a6)
  0036FA  486efff4             pea.l    -$c(a6)
  0036FE  201f                 move.l   (a7)+, d0
  003700  4281                 clr.l    d1
  003702  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  003706  2d40ffec             move.l   d0, -$14(a6)
  00370A  2e2effec             move.l   -$14(a6), d7
  00370E  6700000a             beq.w    loc_371A
  003712  202effec             move.l   -$14(a6), d0

loc_3716:
  003716  4e5e                 unlk     a6
  003718  4e75                 rts

loc_371A:
  00371A  206efff4             movea.l  -$c(a6), a0
  00371E  a029                 _HLock                                   ; trap $A029
  003720  202efff4             move.l   -$c(a6), d0
  003724  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  003728  2d40ffe8             move.l   d0, -$18(a6)
  00372C  206efff4             movea.l  -$c(a6), a0
  003730  2050                 movea.l  (a0), a0
  003732  1028000d             move.b   $d(a0), d0
  003736  0280000000ff         andi.l   #$ff, d0
  00373C  2d40ffe4             move.l   d0, -$1c(a6)
  003740  2e2effe4             move.l   -$1c(a6), d7
  003744  6600000e             bne.w    loc_3754
  003748  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  003750  4efa0018             jmp      loc_376A(pc)

loc_3754:
  003754  206efff4             movea.l  -$c(a6), a0
  003758  2050                 movea.l  (a0), a0
  00375A  202effe4             move.l   -$1c(a6), d0
  00375E  5380                 subq.l   #$1, d0
  003760  e588                 lsl.l    #$2, d0
  003762  d1c0                 adda.l   d0, a0
  003764  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_376A:
  00376A  206efff4             movea.l  -$c(a6), a0
  00376E  2050                 movea.l  (a0), a0
  003770  1028000c             move.b   $c(a0), d0
  003774  4efa001a             jmp      loc_3790(pc)

loc_3778:
  003778  2d7c0000000effe0     move.l   #$e, -$20(a6)
  003780  4efa001c             jmp      loc_379E(pc)

loc_3784:
  003784  2d7c0000000dffe0     move.l   #$d, -$20(a6)
  00378C  4efa0010             jmp      loc_379E(pc)

loc_3790:
  003790  0c00000c             cmpi.b   #$c, d0
  003794  67e2                 beq.b    loc_3778
  003796  0c00000e             cmpi.b   #$e, d0
  00379A  67dc                 beq.b    loc_3778
  00379C  60e6                 bra.b    loc_3784

loc_379E:
  00379E  486efff0             pea.l    -$10(a6)
  0037A2  201f                 move.l   (a7)+, d0
  0037A4  4281                 clr.l    d1
  0037A6  242effe0             move.l   -$20(a6), d2
  0037AA  262effe4             move.l   -$1c(a6), d3
  0037AE  282effe8             move.l   -$18(a6), d4
  0037B2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0037B6  2d40ffec             move.l   d0, -$14(a6)
  0037BA  2e2effec             move.l   -$14(a6), d7
  0037BE  67000010             beq.w    loc_37D0
  0037C2  206efff4             movea.l  -$c(a6), a0
  0037C6  a02a                 _HUnlock                                 ; trap $A02A
  0037C8  202effec             move.l   -$14(a6), d0
  0037CC  6000ff48             bra.w    loc_3716

loc_37D0:
  0037D0  42aeffe0             clr.l    -$20(a6)

loc_37D4:
  0037D4  202effe0             move.l   -$20(a6), d0
  0037D8  b0aeffe4             cmp.l    -$1c(a6), d0
  0037DC  6c00002a             bge.w    loc_3808
  0037E0  206efff4             movea.l  -$c(a6), a0
  0037E4  2050                 movea.l  (a0), a0
  0037E6  202effe0             move.l   -$20(a6), d0
  0037EA  e588                 lsl.l    #$2, d0
  0037EC  d1c0                 adda.l   d0, a0
  0037EE  226efff0             movea.l  -$10(a6), a1
  0037F2  2251                 movea.l  (a1), a1
  0037F4  202effe0             move.l   -$20(a6), d0
  0037F8  e588                 lsl.l    #$2, d0
  0037FA  d3c0                 adda.l   d0, a1
  0037FC  236800100010         move.l   $10(a0), $10(a1)
  003802  52aeffe0             addq.l   #$1, -$20(a6)
  003806  60cc                 bra.b    loc_37D4

loc_3808:
  003808  206efff0             movea.l  -$10(a6), a0
  00380C  a029                 _HLock                                   ; trap $A029
  00380E  206efff0             movea.l  -$10(a6), a0
  003812  2050                 movea.l  (a0), a0
  003814  226efff0             movea.l  -$10(a6), a1
  003818  2251                 movea.l  (a1), a1
  00381A  1029000d             move.b   $d(a1), d0
  00381E  e508                 lsl.b    #$2, d0
  003820  024000ff             andi.w   #$ff, d0
  003824  02800000ffff         andi.l   #$ffff, d0
  00382A  d1c0                 adda.l   d0, a0
  00382C  d1fc00000010         adda.l   #$10, a0
  003832  2d48ffd4             move.l   a0, -$2c(a6)
  003836  42aeffe0             clr.l    -$20(a6)
  00383A  206efff4             movea.l  -$c(a6), a0
  00383E  2050                 movea.l  (a0), a0
  003840  226efff4             movea.l  -$c(a6), a1
  003844  2251                 movea.l  (a1), a1
  003846  1029000d             move.b   $d(a1), d0
  00384A  e508                 lsl.b    #$2, d0
  00384C  024000ff             andi.w   #$ff, d0
  003850  02800000ffff         andi.l   #$ffff, d0
  003856  d1c0                 adda.l   d0, a0
  003858  d1fc00000010         adda.l   #$10, a0
  00385E  2d48ffd8             move.l   a0, -$28(a6)
  003862  206efff4             movea.l  -$c(a6), a0
  003866  2050                 movea.l  (a0), a0
  003868  1028000c             move.b   $c(a0), d0
  00386C  4efa02ec             jmp      loc_3B5A(pc)

loc_3870:
  003870  53aeffe8             subq.l   #$1, -$18(a6)
  003874  202effe8             move.l   -$18(a6), d0
  003878  5280                 addq.l   #$1, d0
  00387A  4a80                 tst.l    d0
  00387C  6700004c             beq.w    loc_38CA
  003880  206effd8             movea.l  -$28(a6), a0
  003884  2e10                 move.l   (a0), d7
  003886  66000014             bne.w    loc_389C
  00388A  202effd4             move.l   -$2c(a6), d0
  00388E  222effe0             move.l   -$20(a6), d1
  003892  7401                 moveq    #$1, d2
  003894  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  003898  4efa0026             jmp      loc_38C0(pc)

loc_389C:
  00389C  206effd8             movea.l  -$28(a6), a0
  0038A0  0c9000000001         cmpi.l   #$1, (a0)
  0038A6  66000014             bne.w    loc_38BC
  0038AA  202effd4             move.l   -$2c(a6), d0
  0038AE  222effe0             move.l   -$20(a6), d1
  0038B2  4282                 clr.l    d2
  0038B4  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0038B8  4efa0006             jmp      loc_38C0(pc)

loc_38BC:
  0038BC  4efa0284             jmp      loc_3B42(pc)

loc_38C0:
  0038C0  52aeffe0             addq.l   #$1, -$20(a6)
  0038C4  58aeffd8             addq.l   #$4, -$28(a6)
  0038C8  60a6                 bra.b    loc_3870

loc_38CA:
  0038CA  4efa02ba             jmp      loc_3B86(pc)

loc_38CE:
  0038CE  41edf130             lea.l    -$ed0(a5), a0
  0038D2  302df12e             move.w   -$ed2(a5), d0
  0038D6  c1fc019a             muls.w   #$19a, d0
  0038DA  d1c0                 adda.l   d0, a0
  0038DC  2d680142ffca         move.l   $142(a0), -$36(a6)
  0038E2  2d680146ffce         move.l   $146(a0), -$32(a6)
  0038E8  3d68014affd2         move.w   $14a(a0), -$2e(a6)

loc_38EE:
  0038EE  53aeffe8             subq.l   #$1, -$18(a6)
  0038F2  202effe8             move.l   -$18(a6), d0
  0038F6  5280                 addq.l   #$1, d0
  0038F8  4a80                 tst.l    d0
  0038FA  670000f2             beq.w    loc_39EE
  0038FE  206effd8             movea.l  -$28(a6), a0
  003902  2d50ffc0             move.l   (a0), -$40(a6)
  003906  2d680004ffc4         move.l   $4(a0), -$3c(a6)
  00390C  3d680008ffc8         move.w   $8(a0), -$38(a6)
  003912  486effca             pea.l    -$36(a6)
  003916  486effc0             pea.l    -$40(a6)
  00391A  3f3c000a             move.w   #$a, -(a7)
  00391E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003920  6420                 bcc.b    loc_3942
  003922  41eeffca             lea.l    -$36(a6), a0
  003926  43eeff98             lea.l    -$68(a6), a1
  00392A  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00392E  2f09                 move.l   a1, -(a7)
  003930  486effc0             pea.l    -$40(a6)
  003934  3f3c000a             move.w   #$a, -(a7)
  003938  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00393A  6f06                 ble.b    loc_3942
  00393C  103c0001             move.b   #$1, d0
  003940  6002                 bra.b    loc_3944

loc_3942:
  003942  4200                 clr.b    d0

loc_3944:
  003944  4a00                 tst.b    d0
  003946  67000014             beq.w    loc_395C
  00394A  202effd4             move.l   -$2c(a6), d0
  00394E  222effe0             move.l   -$20(a6), d1
  003952  7401                 moveq    #$1, d2
  003954  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  003958  4efa0084             jmp      loc_39DE(pc)

loc_395C:
  00395C  2d7a0258ff98         move.l   $3bb6(pc), -$68(a6)
  003962  2d7a0256ff9c         move.l   $3bba(pc), -$64(a6)
  003968  3d7a0254ffa0         move.w   $3bbe(pc), -$60(a6)
  00396E  486effca             pea.l    -$36(a6)
  003972  486eff98             pea.l    -$68(a6)
  003976  3f3c0002             move.w   #$2, -(a7)
  00397A  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  00397C  486eff98             pea.l    -$68(a6)
  003980  486effc0             pea.l    -$40(a6)
  003984  3f3c000a             move.w   #$a, -(a7)
  003988  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00398A  6f34                 ble.b    loc_39C0
  00398C  2d7a0228ff98         move.l   $3bb6(pc), -$68(a6)
  003992  2d7a0226ff9c         move.l   $3bba(pc), -$64(a6)
  003998  3d7a0224ffa0         move.w   $3bbe(pc), -$60(a6)
  00399E  486effca             pea.l    -$36(a6)
  0039A2  486eff98             pea.l    -$68(a6)
  0039A6  4267                 clr.w    -(a7)
  0039A8  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0039AA  486eff98             pea.l    -$68(a6)
  0039AE  486effc0             pea.l    -$40(a6)
  0039B2  3f3c000a             move.w   #$a, -(a7)
  0039B6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0039B8  6406                 bcc.b    loc_39C0
  0039BA  103c0001             move.b   #$1, d0
  0039BE  6002                 bra.b    loc_39C2

loc_39C0:
  0039C0  4200                 clr.b    d0

loc_39C2:
  0039C2  4a00                 tst.b    d0
  0039C4  67000014             beq.w    loc_39DA
  0039C8  202effd4             move.l   -$2c(a6), d0
  0039CC  222effe0             move.l   -$20(a6), d1
  0039D0  4282                 clr.l    d2
  0039D2  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0039D6  4efa0006             jmp      loc_39DE(pc)

loc_39DA:
  0039DA  4efa0166             jmp      loc_3B42(pc)

loc_39DE:
  0039DE  52aeffe0             addq.l   #$1, -$20(a6)
  0039E2  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0039EA  6000ff02             bra.w    loc_38EE

loc_39EE:
  0039EE  4efa0196             jmp      loc_3B86(pc)

loc_39F2:
  0039F2  53aeffe8             subq.l   #$1, -$18(a6)
  0039F6  202effe8             move.l   -$18(a6), d0
  0039FA  5280                 addq.l   #$1, d0
  0039FC  4a80                 tst.l    d0
  0039FE  67000036             beq.w    loc_3A36
  003A02  206effd8             movea.l  -$28(a6), a0
  003A06  1e10                 move.b   (a0), d7
  003A08  66000014             bne.w    loc_3A1E
  003A0C  202effd4             move.l   -$2c(a6), d0
  003A10  222effe0             move.l   -$20(a6), d1
  003A14  7401                 moveq    #$1, d2
  003A16  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  003A1A  4efa0010             jmp      loc_3A2C(pc)

loc_3A1E:
  003A1E  202effd4             move.l   -$2c(a6), d0
  003A22  222effe0             move.l   -$20(a6), d1
  003A26  4282                 clr.l    d2
  003A28  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85

loc_3A2C:
  003A2C  52aeffe0             addq.l   #$1, -$20(a6)
  003A30  52aeffd8             addq.l   #$1, -$28(a6)
  003A34  60bc                 bra.b    loc_39F2

loc_3A36:
  003A36  4efa014e             jmp      loc_3B86(pc)

loc_3A3A:
  003A3A  486efff4             pea.l    -$c(a6)
  003A3E  201f                 move.l   (a7)+, d0
  003A40  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  003A44  2d40ffec             move.l   d0, -$14(a6)
  003A48  2e2effec             move.l   -$14(a6), d7
  003A4C  67000006             beq.w    loc_3A54
  003A50  4efa00f8             jmp      loc_3B4A(pc)

loc_3A54:
  003A54  206efff4             movea.l  -$c(a6), a0
  003A58  a029                 _HLock                                   ; trap $A029
  003A5A  206efff4             movea.l  -$c(a6), a0
  003A5E  2050                 movea.l  (a0), a0
  003A60  226efff4             movea.l  -$c(a6), a1
  003A64  2251                 movea.l  (a1), a1
  003A66  1029000d             move.b   $d(a1), d0
  003A6A  e508                 lsl.b    #$2, d0
  003A6C  024000ff             andi.w   #$ff, d0
  003A70  02800000ffff         andi.l   #$ffff, d0
  003A76  d1c0                 adda.l   d0, a0
  003A78  d1fc00000010         adda.l   #$10, a0
  003A7E  2d48ffd8             move.l   a0, -$28(a6)
  003A82  206effd8             movea.l  -$28(a6), a0
  003A86  226effd8             movea.l  -$28(a6), a1
  003A8A  30280004             move.w   $4(a0), d0
  003A8E  c1e9000a             muls.w   $a(a1), d0
  003A92  2d40ffe8             move.l   d0, -$18(a6)
  003A96  202effe8             move.l   -$18(a6), d0
  003A9A  e480                 asr.l    #$2, d0
  003A9C  2d40ffe8             move.l   d0, -$18(a6)
  003AA0  06ae0000000effd8     addi.l   #$e, -$28(a6)
  003AA8  06ae0000000effd4     addi.l   #$e, -$2c(a6)

loc_3AB0:
  003AB0  53aeffe8             subq.l   #$1, -$18(a6)
  003AB4  202effe8             move.l   -$18(a6), d0
  003AB8  5280                 addq.l   #$1, d0
  003ABA  4a80                 tst.l    d0
  003ABC  6700001a             beq.w    loc_3AD8
  003AC0  206effd8             movea.l  -$28(a6), a0
  003AC4  2010                 move.l   (a0), d0
  003AC6  4680                 not.l    d0
  003AC8  206effd4             movea.l  -$2c(a6), a0
  003ACC  2080                 move.l   d0, (a0)
  003ACE  58aeffd8             addq.l   #$4, -$28(a6)
  003AD2  58aeffd4             addq.l   #$4, -$2c(a6)
  003AD6  60d8                 bra.b    loc_3AB0

loc_3AD8:
  003AD8  202efff4             move.l   -$c(a6), d0
  003ADC  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  003AE0  42aefff4             clr.l    -$c(a6)
  003AE4  4efa00a0             jmp      loc_3B86(pc)

loc_3AE8:
  003AE8  206effd8             movea.l  -$28(a6), a0
  003AEC  226effd8             movea.l  -$28(a6), a1
  003AF0  30280004             move.w   $4(a0), d0
  003AF4  c1e9000a             muls.w   $a(a1), d0
  003AF8  2d40ffe8             move.l   d0, -$18(a6)
  003AFC  202effe8             move.l   -$18(a6), d0
  003B00  e480                 asr.l    #$2, d0
  003B02  2d40ffe8             move.l   d0, -$18(a6)
  003B06  06ae0000000effd8     addi.l   #$e, -$28(a6)
  003B0E  06ae0000000effd4     addi.l   #$e, -$2c(a6)

loc_3B16:
  003B16  53aeffe8             subq.l   #$1, -$18(a6)
  003B1A  202effe8             move.l   -$18(a6), d0
  003B1E  5280                 addq.l   #$1, d0
  003B20  4a80                 tst.l    d0
  003B22  6700001a             beq.w    loc_3B3E
  003B26  206effd8             movea.l  -$28(a6), a0
  003B2A  2010                 move.l   (a0), d0
  003B2C  4680                 not.l    d0
  003B2E  206effd4             movea.l  -$2c(a6), a0
  003B32  2080                 move.l   d0, (a0)
  003B34  58aeffd8             addq.l   #$4, -$28(a6)
  003B38  58aeffd4             addq.l   #$4, -$2c(a6)
  003B3C  60d8                 bra.b    loc_3B16

loc_3B3E:
  003B3E  4efa0046             jmp      loc_3B86(pc)

loc_3B42:
  003B42  202efff0             move.l   -$10(a6), d0
  003B46  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_3B4A:
  003B4A  206efff4             movea.l  -$c(a6), a0
  003B4E  a02a                 _HUnlock                                 ; trap $A02A
  003B50  700c                 moveq    #$c, d0
  003B52  6000fbc2             bra.w    loc_3716
  003B56  4efa002e             jmp      loc_3B86(pc)

loc_3B5A:
  003B5A  024000ff             andi.w   #$ff, d0
  003B5E  0640fffe             addi.w   #$fffe, d0
  003B62  6700fd0c             beq.w    loc_3870
  003B66  5340                 subq.w   #$1, d0
  003B68  6700fd64             beq.w    loc_38CE
  003B6C  5340                 subq.w   #$1, d0
  003B6E  6700fe82             beq.w    loc_39F2
  003B72  5140                 subq.w   #$8, d0
  003B74  6700fec4             beq.w    loc_3A3A
  003B78  5340                 subq.w   #$1, d0
  003B7A  6700ff6c             beq.w    loc_3AE8
  003B7E  5340                 subq.w   #$1, d0
  003B80  6700ff66             beq.w    loc_3AE8
  003B84  60bc                 bra.b    loc_3B42

loc_3B86:
  003B86  2e2efff4             move.l   -$c(a6), d7
  003B8A  67000008             beq.w    loc_3B94
  003B8E  206efff4             movea.l  -$c(a6), a0
  003B92  a02a                 _HUnlock                                 ; trap $A02A

loc_3B94:
  003B94  206efff0             movea.l  -$10(a6), a0
  003B98  a02a                 _HUnlock                                 ; trap $A02A
  003B9A  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  003B9E  2d40ffec             move.l   d0, -$14(a6)
  003BA2  202efff0             move.l   -$10(a6), d0
  003BA6  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  003BAA  2d40ffec             move.l   d0, -$14(a6)
  003BAE  202effec             move.l   -$14(a6), d0
  003BB2  6000fb62             bra.w    loc_3716
  003BB6  3fff                 dc.w $3FFF
  003BB8  8000                 or.b     d0, d0
  003BBA  00000000             ori.b    #$0, d0
  003BBE  0000                 ori.b    #$aa, d0
