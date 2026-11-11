; CODE 19  (7598 bytes; first jump-table entry at A5+$0670, 12 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT211:
  000000  4e56ffb0             link.w   a6, #$ffb0
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffec             move.l   d0, -$14(a6)
  000018  2e2effec             move.l   -$14(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effec             move.l   -$14(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  206efff4             movea.l  -$c(a6), a0
  00002C  a029                 _HLock                                   ; trap $A029
  00002E  202efff4             move.l   -$c(a6), d0
  000032  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000036  2d40ffe8             move.l   d0, -$18(a6)
  00003A  206efff4             movea.l  -$c(a6), a0
  00003E  2050                 movea.l  (a0), a0
  000040  226efff4             movea.l  -$c(a6), a1
  000044  2251                 movea.l  (a1), a1
  000046  1029000d             move.b   $d(a1), d0
  00004A  e508                 lsl.b    #$2, d0
  00004C  024000ff             andi.w   #$ff, d0
  000050  02800000ffff         andi.l   #$ffff, d0
  000056  d1c0                 adda.l   d0, a0
  000058  d1fc00000010         adda.l   #$10, a0
  00005E  2d48ffdc             move.l   a0, -$24(a6)
  000062  206efff4             movea.l  -$c(a6), a0
  000066  2050                 movea.l  (a0), a0
  000068  1028000d             move.b   $d(a0), d0
  00006C  0280000000ff         andi.l   #$ff, d0
  000072  2d40ffe0             move.l   d0, -$20(a6)
  000076  206efff4             movea.l  -$c(a6), a0
  00007A  2050                 movea.l  (a0), a0
  00007C  1028000c             move.b   $c(a0), d0
  000080  4efa0150             jmp      loc_01D2(pc)

loc_0084:
  000084  486efff0             pea.l    -$10(a6)
  000088  201f                 move.l   (a7)+, d0
  00008A  4281                 clr.l    d1
  00008C  7402                 moveq    #$2, d2
  00008E  262effe0             move.l   -$20(a6), d3
  000092  282effe8             move.l   -$18(a6), d4
  000096  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00009A  2d40ffec             move.l   d0, -$14(a6)
  00009E  2e2effec             move.l   -$14(a6), d7
  0000A2  6700000a             beq.w    loc_00AE
  0000A6  202effec             move.l   -$14(a6), d0
  0000AA  6000ff78             bra.w    loc_0024

loc_00AE:
  0000AE  206efff0             movea.l  -$10(a6), a0
  0000B2  2050                 movea.l  (a0), a0
  0000B4  226efff0             movea.l  -$10(a6), a1
  0000B8  2251                 movea.l  (a1), a1
  0000BA  1029000d             move.b   $d(a1), d0
  0000BE  e508                 lsl.b    #$2, d0
  0000C0  024000ff             andi.w   #$ff, d0
  0000C4  02800000ffff         andi.l   #$ffff, d0
  0000CA  d1c0                 adda.l   d0, a0
  0000CC  d1fc00000010         adda.l   #$10, a0
  0000D2  2d48ffd8             move.l   a0, -$28(a6)

loc_00D6:
  0000D6  53aeffe8             subq.l   #$1, -$18(a6)
  0000DA  202effe8             move.l   -$18(a6), d0
  0000DE  5280                 addq.l   #$1, d0
  0000E0  4a80                 tst.l    d0
  0000E2  6700002c             beq.w    loc_0110
  0000E6  206effdc             movea.l  -$24(a6), a0
  0000EA  2d50ffe4             move.l   (a0), -$1c(a6)
  0000EE  2e2effe4             move.l   -$1c(a6), d7
  0000F2  6d06                 blt.b    loc_00FA
  0000F4  202effe4             move.l   -$1c(a6), d0
  0000F8  6006                 bra.b    loc_0100

loc_00FA:
  0000FA  202effe4             move.l   -$1c(a6), d0
  0000FE  4480                 neg.l    d0

loc_0100:
  000100  206effd8             movea.l  -$28(a6), a0
  000104  2080                 move.l   d0, (a0)
  000106  58aeffd8             addq.l   #$4, -$28(a6)
  00010A  58aeffdc             addq.l   #$4, -$24(a6)
  00010E  60c6                 bra.b    loc_00D6

loc_0110:
  000110  4efa00e4             jmp      loc_01F6(pc)

loc_0114:
  000114  486efff0             pea.l    -$10(a6)
  000118  201f                 move.l   (a7)+, d0
  00011A  4281                 clr.l    d1
  00011C  7403                 moveq    #$3, d2
  00011E  262effe0             move.l   -$20(a6), d3
  000122  282effe8             move.l   -$18(a6), d4
  000126  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00012A  2d40ffec             move.l   d0, -$14(a6)
  00012E  2e2effec             move.l   -$14(a6), d7
  000132  6700000a             beq.w    loc_013E
  000136  202effec             move.l   -$14(a6), d0
  00013A  6000fee8             bra.w    loc_0024

loc_013E:
  00013E  206efff0             movea.l  -$10(a6), a0
  000142  2050                 movea.l  (a0), a0
  000144  226efff0             movea.l  -$10(a6), a1
  000148  2251                 movea.l  (a1), a1
  00014A  1029000d             move.b   $d(a1), d0
  00014E  e508                 lsl.b    #$2, d0
  000150  024000ff             andi.w   #$ff, d0
  000154  02800000ffff         andi.l   #$ffff, d0
  00015A  d1c0                 adda.l   d0, a0
  00015C  d1fc00000010         adda.l   #$10, a0
  000162  2d48ffd8             move.l   a0, -$28(a6)

loc_0166:
  000166  53aeffe8             subq.l   #$1, -$18(a6)
  00016A  202effe8             move.l   -$18(a6), d0
  00016E  5280                 addq.l   #$1, d0
  000170  4a80                 tst.l    d0
  000172  6700003e             beq.w    loc_01B2
  000176  206effd8             movea.l  -$28(a6), a0
  00017A  2f08                 move.l   a0, -(a7)
  00017C  4850                 pea.l    (a0)
  00017E  defcfff6             adda.w   #$fff6, a7
  000182  206effdc             movea.l  -$24(a6), a0
  000186  2d50ff9e             move.l   (a0), -$62(a6)
  00018A  2d680004ffa2         move.l   $4(a0), -$5e(a6)
  000190  3d680008ffa6         move.w   $8(a0), -$5a(a6)
  000196  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  00019A  defc000e             adda.w   #$e, a7
  00019E  584f                 addq.w   #$4, a7
  0001A0  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0001A8  06ae0000000affdc     addi.l   #$a, -$24(a6)
  0001B0  60b4                 bra.b    loc_0166

loc_01B2:
  0001B2  4efa0042             jmp      loc_01F6(pc)

loc_01B6:
  0001B6  206efff4             movea.l  -$c(a6), a0
  0001BA  a02a                 _HUnlock                                 ; trap $A02A
  0001BC  4280                 clr.l    d0
  0001BE  6000fe64             bra.w    loc_0024

loc_01C2:
  0001C2  206efff4             movea.l  -$c(a6), a0
  0001C6  a02a                 _HUnlock                                 ; trap $A02A
  0001C8  700c                 moveq    #$c, d0
  0001CA  6000fe58             bra.w    loc_0024
  0001CE  4efa0026             jmp      loc_01F6(pc)

loc_01D2:
  0001D2  024000ff             andi.w   #$ff, d0
  0001D6  0640fffe             addi.w   #$fffe, d0
  0001DA  6700fea8             beq.w    loc_0084
  0001DE  5340                 subq.w   #$1, d0
  0001E0  6700ff32             beq.w    loc_0114
  0001E4  5340                 subq.w   #$1, d0
  0001E6  67ce                 beq.b    loc_01B6
  0001E8  5140                 subq.w   #$8, d0
  0001EA  67ca                 beq.b    loc_01B6
  0001EC  5340                 subq.w   #$1, d0
  0001EE  67c6                 beq.b    loc_01B6
  0001F0  5340                 subq.w   #$1, d0
  0001F2  67c2                 beq.b    loc_01B6
  0001F4  60cc                 bra.b    loc_01C2

loc_01F6:
  0001F6  42aeffe8             clr.l    -$18(a6)

loc_01FA:
  0001FA  202effe8             move.l   -$18(a6), d0
  0001FE  b0aeffe0             cmp.l    -$20(a6), d0
  000202  6c00002a             bge.w    loc_022E
  000206  206efff4             movea.l  -$c(a6), a0
  00020A  2050                 movea.l  (a0), a0
  00020C  202effe8             move.l   -$18(a6), d0
  000210  e588                 lsl.l    #$2, d0
  000212  d1c0                 adda.l   d0, a0
  000214  226efff0             movea.l  -$10(a6), a1
  000218  2251                 movea.l  (a1), a1
  00021A  202effe8             move.l   -$18(a6), d0
  00021E  e588                 lsl.l    #$2, d0
  000220  d3c0                 adda.l   d0, a1
  000222  236800100010         move.l   $10(a0), $10(a1)
  000228  52aeffe8             addq.l   #$1, -$18(a6)
  00022C  60cc                 bra.b    loc_01FA

loc_022E:
  00022E  206efff4             movea.l  -$c(a6), a0
  000232  a02a                 _HUnlock                                 ; trap $A02A
  000234  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000238  2d40ffec             move.l   d0, -$14(a6)
  00023C  202efff0             move.l   -$10(a6), d0
  000240  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000244  2d40ffec             move.l   d0, -$14(a6)
  000248  202effec             move.l   -$14(a6), d0
  00024C  6000fdd6             bra.w    loc_0024

JT203:
  000250  4e56ff9c             link.w   a6, #$ff9c
  000254  2d4efffc             move.l   a6, -$4(a6)
  000258  486efff4             pea.l    -$c(a6)
  00025C  201f                 move.l   (a7)+, d0
  00025E  4281                 clr.l    d1
  000260  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000264  2d40ffec             move.l   d0, -$14(a6)
  000268  2e2effec             move.l   -$14(a6), d7
  00026C  6700000a             beq.w    loc_0278
  000270  202effec             move.l   -$14(a6), d0

loc_0274:
  000274  4e5e                 unlk     a6
  000276  4e75                 rts

loc_0278:
  000278  206efff4             movea.l  -$c(a6), a0
  00027C  a029                 _HLock                                   ; trap $A029
  00027E  202efff4             move.l   -$c(a6), d0
  000282  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000286  2d40ffe8             move.l   d0, -$18(a6)
  00028A  206efff4             movea.l  -$c(a6), a0
  00028E  2050                 movea.l  (a0), a0
  000290  226efff4             movea.l  -$c(a6), a1
  000294  2251                 movea.l  (a1), a1
  000296  1029000d             move.b   $d(a1), d0
  00029A  e508                 lsl.b    #$2, d0
  00029C  024000ff             andi.w   #$ff, d0
  0002A0  02800000ffff         andi.l   #$ffff, d0
  0002A6  d1c0                 adda.l   d0, a0
  0002A8  d1fc00000010         adda.l   #$10, a0
  0002AE  2d48ffdc             move.l   a0, -$24(a6)
  0002B2  206efff4             movea.l  -$c(a6), a0
  0002B6  2050                 movea.l  (a0), a0
  0002B8  1028000d             move.b   $d(a0), d0
  0002BC  0280000000ff         andi.l   #$ff, d0
  0002C2  2d40ffe0             move.l   d0, -$20(a6)
  0002C6  206efff4             movea.l  -$c(a6), a0
  0002CA  2050                 movea.l  (a0), a0
  0002CC  1028000c             move.b   $c(a0), d0
  0002D0  4efa01ac             jmp      loc_047E(pc)

loc_02D4:
  0002D4  206efff4             movea.l  -$c(a6), a0
  0002D8  a02a                 _HUnlock                                 ; trap $A02A
  0002DA  4280                 clr.l    d0
  0002DC  6096                 bra.b    loc_0274

loc_02DE:
  0002DE  486efff0             pea.l    -$10(a6)
  0002E2  201f                 move.l   (a7)+, d0
  0002E4  4281                 clr.l    d1
  0002E6  7402                 moveq    #$2, d2
  0002E8  262effe0             move.l   -$20(a6), d3
  0002EC  282effe8             move.l   -$18(a6), d4
  0002F0  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0002F4  2d40ffec             move.l   d0, -$14(a6)
  0002F8  2e2effec             move.l   -$14(a6), d7
  0002FC  67000010             beq.w    loc_030E
  000300  206efff4             movea.l  -$c(a6), a0
  000304  a02a                 _HUnlock                                 ; trap $A02A
  000306  202effec             move.l   -$14(a6), d0
  00030A  6000ff68             bra.w    loc_0274

loc_030E:
  00030E  206efff0             movea.l  -$10(a6), a0
  000312  2050                 movea.l  (a0), a0
  000314  226efff0             movea.l  -$10(a6), a1
  000318  2251                 movea.l  (a1), a1
  00031A  1029000d             move.b   $d(a1), d0
  00031E  e508                 lsl.b    #$2, d0
  000320  024000ff             andi.w   #$ff, d0
  000324  02800000ffff         andi.l   #$ffff, d0
  00032A  d1c0                 adda.l   d0, a0
  00032C  d1fc00000010         adda.l   #$10, a0
  000332  2d48ffd8             move.l   a0, -$28(a6)
  000336  41edf130             lea.l    -$ed0(a5), a0
  00033A  302df12e             move.w   -$ed2(a5), d0
  00033E  c1fc019a             muls.w   #$19a, d0
  000342  d1c0                 adda.l   d0, a0
  000344  2d680142ffce         move.l   $142(a0), -$32(a6)
  00034A  2d680146ffd2         move.l   $146(a0), -$2e(a6)
  000350  3d68014affd6         move.w   $14a(a0), -$2a(a6)
  000356  7001                 moveq    #$1, d0
  000358  41eeff9c             lea.l    -$64(a6), a0
  00035C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000360  486effce             pea.l    -$32(a6)
  000364  2f08                 move.l   a0, -(a7)
  000366  3f3c0002             move.w   #$2, -(a7)
  00036A  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  00036C  2d50ffc4             move.l   (a0), -$3c(a6)
  000370  2d680004ffc8         move.l   $4(a0), -$38(a6)
  000376  3d680008ffcc         move.w   $8(a0), -$34(a6)

loc_037C:
  00037C  53aeffe8             subq.l   #$1, -$18(a6)
  000380  202effe8             move.l   -$18(a6), d0
  000384  5280                 addq.l   #$1, d0
  000386  4a80                 tst.l    d0
  000388  670000e0             beq.w    loc_046A
  00038C  206effdc             movea.l  -$24(a6), a0
  000390  4280                 clr.l    d0
  000392  2248                 movea.l  a0, a1
  000394  41eeff9c             lea.l    -$64(a6), a0
  000398  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00039C  2f08                 move.l   a0, -(a7)
  00039E  4851                 pea.l    (a1)
  0003A0  3f3c000a             move.w   #$a, -(a7)
  0003A4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003A6  6400005c             bcc.w    loc_0404
  0003AA  defcffd8             adda.w   #$ffd8, a7
  0003AE  486eff9c             pea.l    -$64(a6)
  0003B2  defcfff6             adda.w   #$fff6, a7
  0003B6  206effdc             movea.l  -$24(a6), a0
  0003BA  2d50ff74             move.l   (a0), -$8c(a6)
  0003BE  2d680004ff78         move.l   $4(a0), -$88(a6)
  0003C4  3d680008ff7c         move.w   $8(a0), -$84(a6)
  0003CA  486effce             pea.l    -$32(a6)
  0003CE  486eff74             pea.l    -$8c(a6)
  0003D2  4267                 clr.w    -(a7)
  0003D4  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0003D6  2d6eff74ff66         move.l   -$8c(a6), -$9a(a6)
  0003DC  2d6eff78ff6a         move.l   -$88(a6), -$96(a6)
  0003E2  3d6eff7cff6e         move.w   -$84(a6), -$92(a6)
  0003E8  4ead007a             jsr      $7a(a5)                         ; -> CODE 1 JT11
  0003EC  defc0036             adda.w   #$36, a7
  0003F0  206effd8             movea.l  -$28(a6), a0
  0003F4  2248                 movea.l  a0, a1
  0003F6  41eeff9c             lea.l    -$64(a6), a0
  0003FA  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  0003FE  2280                 move.l   d0, (a1)
  000400  4efa0058             jmp      loc_045A(pc)

loc_0404:
  000404  defcffd8             adda.w   #$ffd8, a7
  000408  486eff9c             pea.l    -$64(a6)
  00040C  defcfff6             adda.w   #$fff6, a7
  000410  206effdc             movea.l  -$24(a6), a0
  000414  2d50ff74             move.l   (a0), -$8c(a6)
  000418  2d680004ff78         move.l   $4(a0), -$88(a6)
  00041E  3d680008ff7c         move.w   $8(a0), -$84(a6)
  000424  486effc4             pea.l    -$3c(a6)
  000428  486eff74             pea.l    -$8c(a6)
  00042C  4267                 clr.w    -(a7)
  00042E  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000430  2d6eff74ff66         move.l   -$8c(a6), -$9a(a6)
  000436  2d6eff78ff6a         move.l   -$88(a6), -$96(a6)
  00043C  3d6eff7cff6e         move.w   -$84(a6), -$92(a6)
  000442  4ead007a             jsr      $7a(a5)                         ; -> CODE 1 JT11
  000446  defc0036             adda.w   #$36, a7
  00044A  206effd8             movea.l  -$28(a6), a0
  00044E  2248                 movea.l  a0, a1
  000450  41eeff9c             lea.l    -$64(a6), a0
  000454  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000458  2280                 move.l   d0, (a1)

loc_045A:
  00045A  58aeffd8             addq.l   #$4, -$28(a6)
  00045E  06ae0000000affdc     addi.l   #$a, -$24(a6)
  000466  6000ff14             bra.w    loc_037C

loc_046A:
  00046A  4efa003e             jmp      loc_04AA(pc)

loc_046E:
  00046E  206efff4             movea.l  -$c(a6), a0
  000472  a02a                 _HUnlock                                 ; trap $A02A
  000474  700c                 moveq    #$c, d0
  000476  6000fdfc             bra.w    loc_0274
  00047A  4efa002e             jmp      loc_04AA(pc)

loc_047E:
  00047E  024000ff             andi.w   #$ff, d0
  000482  0640fffe             addi.w   #$fffe, d0
  000486  6700fe4c             beq.w    loc_02D4
  00048A  5340                 subq.w   #$1, d0
  00048C  6700fe50             beq.w    loc_02DE
  000490  5340                 subq.w   #$1, d0
  000492  6700fe40             beq.w    loc_02D4
  000496  5140                 subq.w   #$8, d0
  000498  6700fe3a             beq.w    loc_02D4
  00049C  5340                 subq.w   #$1, d0
  00049E  6700fe34             beq.w    loc_02D4
  0004A2  5340                 subq.w   #$1, d0
  0004A4  6700fe2e             beq.w    loc_02D4
  0004A8  60c4                 bra.b    loc_046E

loc_04AA:
  0004AA  42aeffe8             clr.l    -$18(a6)

loc_04AE:
  0004AE  202effe8             move.l   -$18(a6), d0
  0004B2  b0aeffe0             cmp.l    -$20(a6), d0
  0004B6  6c00002a             bge.w    loc_04E2
  0004BA  206efff4             movea.l  -$c(a6), a0
  0004BE  2050                 movea.l  (a0), a0
  0004C0  202effe8             move.l   -$18(a6), d0
  0004C4  e588                 lsl.l    #$2, d0
  0004C6  d1c0                 adda.l   d0, a0
  0004C8  226efff0             movea.l  -$10(a6), a1
  0004CC  2251                 movea.l  (a1), a1
  0004CE  202effe8             move.l   -$18(a6), d0
  0004D2  e588                 lsl.l    #$2, d0
  0004D4  d3c0                 adda.l   d0, a1
  0004D6  236800100010         move.l   $10(a0), $10(a1)
  0004DC  52aeffe8             addq.l   #$1, -$18(a6)
  0004E0  60cc                 bra.b    loc_04AE

loc_04E2:
  0004E2  206efff4             movea.l  -$c(a6), a0
  0004E6  a02a                 _HUnlock                                 ; trap $A02A
  0004E8  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0004EC  2d40ffec             move.l   d0, -$14(a6)
  0004F0  202efff0             move.l   -$10(a6), d0
  0004F4  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0004F8  2d40ffec             move.l   d0, -$14(a6)
  0004FC  202effec             move.l   -$14(a6), d0
  000500  6000fd72             bra.w    loc_0274

JT213:
  000504  4e56ffa6             link.w   a6, #$ffa6
  000508  2d4efffc             move.l   a6, -$4(a6)
  00050C  486efff4             pea.l    -$c(a6)
  000510  201f                 move.l   (a7)+, d0
  000512  4281                 clr.l    d1
  000514  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000518  2d40ffec             move.l   d0, -$14(a6)
  00051C  2e2effec             move.l   -$14(a6), d7
  000520  6700000a             beq.w    loc_052C
  000524  202effec             move.l   -$14(a6), d0

loc_0528:
  000528  4e5e                 unlk     a6
  00052A  4e75                 rts

loc_052C:
  00052C  206efff4             movea.l  -$c(a6), a0
  000530  a029                 _HLock                                   ; trap $A029
  000532  202efff4             move.l   -$c(a6), d0
  000536  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00053A  2d40ffe8             move.l   d0, -$18(a6)
  00053E  206efff4             movea.l  -$c(a6), a0
  000542  2050                 movea.l  (a0), a0
  000544  226efff4             movea.l  -$c(a6), a1
  000548  2251                 movea.l  (a1), a1
  00054A  1029000d             move.b   $d(a1), d0
  00054E  e508                 lsl.b    #$2, d0
  000550  024000ff             andi.w   #$ff, d0
  000554  02800000ffff         andi.l   #$ffff, d0
  00055A  d1c0                 adda.l   d0, a0
  00055C  d1fc00000010         adda.l   #$10, a0
  000562  2d48ffdc             move.l   a0, -$24(a6)
  000566  206efff4             movea.l  -$c(a6), a0
  00056A  2050                 movea.l  (a0), a0
  00056C  1028000d             move.b   $d(a0), d0
  000570  0280000000ff         andi.l   #$ff, d0
  000576  2d40ffe0             move.l   d0, -$20(a6)
  00057A  206efff4             movea.l  -$c(a6), a0
  00057E  2050                 movea.l  (a0), a0
  000580  1028000c             move.b   $c(a0), d0
  000584  4efa021a             jmp      loc_07A0(pc)

loc_0588:
  000588  486efff0             pea.l    -$10(a6)
  00058C  201f                 move.l   (a7)+, d0
  00058E  4281                 clr.l    d1
  000590  7403                 moveq    #$3, d2
  000592  262effe0             move.l   -$20(a6), d3
  000596  282effe8             move.l   -$18(a6), d4
  00059A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00059E  2d40ffec             move.l   d0, -$14(a6)
  0005A2  2e2effec             move.l   -$14(a6), d7
  0005A6  67000010             beq.w    loc_05B8
  0005AA  206efff4             movea.l  -$c(a6), a0
  0005AE  a02a                 _HUnlock                                 ; trap $A02A
  0005B0  202effec             move.l   -$14(a6), d0
  0005B4  6000ff72             bra.w    loc_0528

loc_05B8:
  0005B8  206efff0             movea.l  -$10(a6), a0
  0005BC  2050                 movea.l  (a0), a0
  0005BE  226efff0             movea.l  -$10(a6), a1
  0005C2  2251                 movea.l  (a1), a1
  0005C4  1029000d             move.b   $d(a1), d0
  0005C8  e508                 lsl.b    #$2, d0
  0005CA  024000ff             andi.w   #$ff, d0
  0005CE  02800000ffff         andi.l   #$ffff, d0
  0005D4  d1c0                 adda.l   d0, a0
  0005D6  d1fc00000010         adda.l   #$10, a0
  0005DC  2d48ffd8             move.l   a0, -$28(a6)

loc_05E0:
  0005E0  53aeffe8             subq.l   #$1, -$18(a6)
  0005E4  202effe8             move.l   -$18(a6), d0
  0005E8  5280                 addq.l   #$1, d0
  0005EA  4a80                 tst.l    d0
  0005EC  67000046             beq.w    loc_0634
  0005F0  206effdc             movea.l  -$24(a6), a0
  0005F4  2010                 move.l   (a0), d0
  0005F6  41eeffce             lea.l    -$32(a6), a0
  0005FA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0005FE  206effd8             movea.l  -$28(a6), a0
  000602  2f08                 move.l   a0, -(a7)
  000604  4850                 pea.l    (a0)
  000606  defcfff6             adda.w   #$fff6, a7
  00060A  2d6effceff94         move.l   -$32(a6), -$6c(a6)
  000610  2d6effd2ff98         move.l   -$2e(a6), -$68(a6)
  000616  3d6effd6ff9c         move.w   -$2a(a6), -$64(a6)
  00061C  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000620  defc000e             adda.w   #$e, a7
  000624  584f                 addq.w   #$4, a7
  000626  06ae0000000affd8     addi.l   #$a, -$28(a6)
  00062E  58aeffdc             addq.l   #$4, -$24(a6)
  000632  60ac                 bra.b    loc_05E0

loc_0634:
  000634  4efa0184             jmp      loc_07BA(pc)

loc_0638:
  000638  486efff0             pea.l    -$10(a6)
  00063C  201f                 move.l   (a7)+, d0
  00063E  4281                 clr.l    d1
  000640  7403                 moveq    #$3, d2
  000642  262effe0             move.l   -$20(a6), d3
  000646  282effe8             move.l   -$18(a6), d4
  00064A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00064E  2d40ffec             move.l   d0, -$14(a6)
  000652  2e2effec             move.l   -$14(a6), d7
  000656  67000010             beq.w    loc_0668
  00065A  206efff4             movea.l  -$c(a6), a0
  00065E  a02a                 _HUnlock                                 ; trap $A02A
  000660  202effec             move.l   -$14(a6), d0
  000664  6000fec2             bra.w    loc_0528

loc_0668:
  000668  206efff0             movea.l  -$10(a6), a0
  00066C  2050                 movea.l  (a0), a0
  00066E  226efff0             movea.l  -$10(a6), a1
  000672  2251                 movea.l  (a1), a1
  000674  1029000d             move.b   $d(a1), d0
  000678  e508                 lsl.b    #$2, d0
  00067A  024000ff             andi.w   #$ff, d0
  00067E  02800000ffff         andi.l   #$ffff, d0
  000684  d1c0                 adda.l   d0, a0
  000686  d1fc00000010         adda.l   #$10, a0
  00068C  2d48ffd8             move.l   a0, -$28(a6)

loc_0690:
  000690  53aeffe8             subq.l   #$1, -$18(a6)
  000694  202effe8             move.l   -$18(a6), d0
  000698  5280                 addq.l   #$1, d0
  00069A  4a80                 tst.l    d0
  00069C  6700003e             beq.w    loc_06DC
  0006A0  206effd8             movea.l  -$28(a6), a0
  0006A4  2f08                 move.l   a0, -(a7)
  0006A6  4850                 pea.l    (a0)
  0006A8  defcfff6             adda.w   #$fff6, a7
  0006AC  206effdc             movea.l  -$24(a6), a0
  0006B0  2d50ff94             move.l   (a0), -$6c(a6)
  0006B4  2d680004ff98         move.l   $4(a0), -$68(a6)
  0006BA  3d680008ff9c         move.w   $8(a0), -$64(a6)
  0006C0  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  0006C4  defc000e             adda.w   #$e, a7
  0006C8  584f                 addq.w   #$4, a7
  0006CA  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0006D2  06ae0000000affdc     addi.l   #$a, -$24(a6)
  0006DA  60b4                 bra.b    loc_0690

loc_06DC:
  0006DC  4efa00dc             jmp      loc_07BA(pc)

loc_06E0:
  0006E0  486efff0             pea.l    -$10(a6)
  0006E4  201f                 move.l   (a7)+, d0
  0006E6  4281                 clr.l    d1
  0006E8  7403                 moveq    #$3, d2
  0006EA  262effe0             move.l   -$20(a6), d3
  0006EE  282effe8             move.l   -$18(a6), d4
  0006F2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0006F6  2d40ffec             move.l   d0, -$14(a6)
  0006FA  2e2effec             move.l   -$14(a6), d7
  0006FE  67000010             beq.w    loc_0710
  000702  206efff4             movea.l  -$c(a6), a0
  000706  a02a                 _HUnlock                                 ; trap $A02A
  000708  202effec             move.l   -$14(a6), d0
  00070C  6000fe1a             bra.w    loc_0528

loc_0710:
  000710  206efff0             movea.l  -$10(a6), a0
  000714  2050                 movea.l  (a0), a0
  000716  226efff0             movea.l  -$10(a6), a1
  00071A  2251                 movea.l  (a1), a1
  00071C  1029000d             move.b   $d(a1), d0
  000720  e508                 lsl.b    #$2, d0
  000722  024000ff             andi.w   #$ff, d0
  000726  02800000ffff         andi.l   #$ffff, d0
  00072C  d1c0                 adda.l   d0, a0
  00072E  d1fc00000010         adda.l   #$10, a0
  000734  2d48ffd8             move.l   a0, -$28(a6)

loc_0738:
  000738  53aeffe8             subq.l   #$1, -$18(a6)
  00073C  202effe8             move.l   -$18(a6), d0
  000740  5280                 addq.l   #$1, d0
  000742  4a80                 tst.l    d0
  000744  67000046             beq.w    loc_078C
  000748  206effdc             movea.l  -$24(a6), a0
  00074C  1010                 move.b   (a0), d0
  00074E  41eeffce             lea.l    -$32(a6), a0
  000752  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  000756  206effd8             movea.l  -$28(a6), a0
  00075A  2f08                 move.l   a0, -(a7)
  00075C  4850                 pea.l    (a0)
  00075E  defcfff6             adda.w   #$fff6, a7
  000762  2d6effceff94         move.l   -$32(a6), -$6c(a6)
  000768  2d6effd2ff98         move.l   -$2e(a6), -$68(a6)
  00076E  3d6effd6ff9c         move.w   -$2a(a6), -$64(a6)
  000774  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000778  defc000e             adda.w   #$e, a7
  00077C  584f                 addq.w   #$4, a7
  00077E  06ae0000000affd8     addi.l   #$a, -$28(a6)
  000786  52aeffdc             addq.l   #$1, -$24(a6)
  00078A  60ac                 bra.b    loc_0738

loc_078C:
  00078C  4efa002c             jmp      loc_07BA(pc)

loc_0790:
  000790  206efff4             movea.l  -$c(a6), a0
  000794  a02a                 _HUnlock                                 ; trap $A02A
  000796  700c                 moveq    #$c, d0
  000798  6000fd8e             bra.w    loc_0528
  00079C  4efa001c             jmp      loc_07BA(pc)

loc_07A0:
  0007A0  0c000002             cmpi.b   #$2, d0
  0007A4  6700fde2             beq.w    loc_0588
  0007A8  0c000003             cmpi.b   #$3, d0
  0007AC  6700fe8a             beq.w    loc_0638
  0007B0  0c000004             cmpi.b   #$4, d0
  0007B4  6700ff2a             beq.w    loc_06E0
  0007B8  60d6                 bra.b    loc_0790

loc_07BA:
  0007BA  42aeffe8             clr.l    -$18(a6)

loc_07BE:
  0007BE  202effe8             move.l   -$18(a6), d0
  0007C2  b0aeffe0             cmp.l    -$20(a6), d0
  0007C6  6c00002a             bge.w    loc_07F2
  0007CA  206efff4             movea.l  -$c(a6), a0
  0007CE  2050                 movea.l  (a0), a0
  0007D0  202effe8             move.l   -$18(a6), d0
  0007D4  e588                 lsl.l    #$2, d0
  0007D6  d1c0                 adda.l   d0, a0
  0007D8  226efff0             movea.l  -$10(a6), a1
  0007DC  2251                 movea.l  (a1), a1
  0007DE  202effe8             move.l   -$18(a6), d0
  0007E2  e588                 lsl.l    #$2, d0
  0007E4  d3c0                 adda.l   d0, a1
  0007E6  236800100010         move.l   $10(a0), $10(a1)
  0007EC  52aeffe8             addq.l   #$1, -$18(a6)
  0007F0  60cc                 bra.b    loc_07BE

loc_07F2:
  0007F2  206efff4             movea.l  -$c(a6), a0
  0007F6  a02a                 _HUnlock                                 ; trap $A02A
  0007F8  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0007FC  2d40ffec             move.l   d0, -$14(a6)
  000800  202efff0             move.l   -$10(a6), d0
  000804  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000808  2d40ffec             move.l   d0, -$14(a6)
  00080C  202effec             move.l   -$14(a6), d0
  000810  6000fd16             bra.w    loc_0528

JT207:
  000814  4e56ffa6             link.w   a6, #$ffa6
  000818  2d4efffc             move.l   a6, -$4(a6)
  00081C  486efff4             pea.l    -$c(a6)
  000820  201f                 move.l   (a7)+, d0
  000822  4281                 clr.l    d1
  000824  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000828  2d40ffec             move.l   d0, -$14(a6)
  00082C  2e2effec             move.l   -$14(a6), d7
  000830  6700000a             beq.w    loc_083C
  000834  202effec             move.l   -$14(a6), d0

loc_0838:
  000838  4e5e                 unlk     a6
  00083A  4e75                 rts

loc_083C:
  00083C  206efff4             movea.l  -$c(a6), a0
  000840  a029                 _HLock                                   ; trap $A029
  000842  202efff4             move.l   -$c(a6), d0
  000846  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00084A  2d40ffe8             move.l   d0, -$18(a6)
  00084E  206efff4             movea.l  -$c(a6), a0
  000852  2050                 movea.l  (a0), a0
  000854  226efff4             movea.l  -$c(a6), a1
  000858  2251                 movea.l  (a1), a1
  00085A  1029000d             move.b   $d(a1), d0
  00085E  e508                 lsl.b    #$2, d0
  000860  024000ff             andi.w   #$ff, d0
  000864  02800000ffff         andi.l   #$ffff, d0
  00086A  d1c0                 adda.l   d0, a0
  00086C  d1fc00000010         adda.l   #$10, a0
  000872  2d48ffdc             move.l   a0, -$24(a6)
  000876  206efff4             movea.l  -$c(a6), a0
  00087A  2050                 movea.l  (a0), a0
  00087C  1028000d             move.b   $d(a0), d0
  000880  0280000000ff         andi.l   #$ff, d0
  000886  2d40ffe0             move.l   d0, -$20(a6)
  00088A  206efff4             movea.l  -$c(a6), a0
  00088E  2050                 movea.l  (a0), a0
  000890  1028000c             move.b   $c(a0), d0
  000894  4efa021a             jmp      loc_0AB0(pc)

loc_0898:
  000898  486efff0             pea.l    -$10(a6)
  00089C  201f                 move.l   (a7)+, d0
  00089E  4281                 clr.l    d1
  0008A0  7403                 moveq    #$3, d2
  0008A2  262effe0             move.l   -$20(a6), d3
  0008A6  282effe8             move.l   -$18(a6), d4
  0008AA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0008AE  2d40ffec             move.l   d0, -$14(a6)
  0008B2  2e2effec             move.l   -$14(a6), d7
  0008B6  67000010             beq.w    loc_08C8
  0008BA  206efff4             movea.l  -$c(a6), a0
  0008BE  a02a                 _HUnlock                                 ; trap $A02A
  0008C0  202effec             move.l   -$14(a6), d0
  0008C4  6000ff72             bra.w    loc_0838

loc_08C8:
  0008C8  206efff0             movea.l  -$10(a6), a0
  0008CC  2050                 movea.l  (a0), a0
  0008CE  226efff0             movea.l  -$10(a6), a1
  0008D2  2251                 movea.l  (a1), a1
  0008D4  1029000d             move.b   $d(a1), d0
  0008D8  e508                 lsl.b    #$2, d0
  0008DA  024000ff             andi.w   #$ff, d0
  0008DE  02800000ffff         andi.l   #$ffff, d0
  0008E4  d1c0                 adda.l   d0, a0
  0008E6  d1fc00000010         adda.l   #$10, a0
  0008EC  2d48ffd8             move.l   a0, -$28(a6)

loc_08F0:
  0008F0  53aeffe8             subq.l   #$1, -$18(a6)
  0008F4  202effe8             move.l   -$18(a6), d0
  0008F8  5280                 addq.l   #$1, d0
  0008FA  4a80                 tst.l    d0
  0008FC  67000046             beq.w    loc_0944
  000900  206effdc             movea.l  -$24(a6), a0
  000904  2010                 move.l   (a0), d0
  000906  41eeffce             lea.l    -$32(a6), a0
  00090A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00090E  206effd8             movea.l  -$28(a6), a0
  000912  2f08                 move.l   a0, -(a7)
  000914  4850                 pea.l    (a0)
  000916  defcfff6             adda.w   #$fff6, a7
  00091A  2d6effceff94         move.l   -$32(a6), -$6c(a6)
  000920  2d6effd2ff98         move.l   -$2e(a6), -$68(a6)
  000926  3d6effd6ff9c         move.w   -$2a(a6), -$64(a6)
  00092C  4ead00ca             jsr      $ca(a5)                         ; -> CODE 1 JT21
  000930  defc000e             adda.w   #$e, a7
  000934  584f                 addq.w   #$4, a7
  000936  06ae0000000affd8     addi.l   #$a, -$28(a6)
  00093E  58aeffdc             addq.l   #$4, -$24(a6)
  000942  60ac                 bra.b    loc_08F0

loc_0944:
  000944  4efa0184             jmp      loc_0ACA(pc)

loc_0948:
  000948  486efff0             pea.l    -$10(a6)
  00094C  201f                 move.l   (a7)+, d0
  00094E  4281                 clr.l    d1
  000950  7403                 moveq    #$3, d2
  000952  262effe0             move.l   -$20(a6), d3
  000956  282effe8             move.l   -$18(a6), d4
  00095A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00095E  2d40ffec             move.l   d0, -$14(a6)
  000962  2e2effec             move.l   -$14(a6), d7
  000966  67000010             beq.w    loc_0978
  00096A  206efff4             movea.l  -$c(a6), a0
  00096E  a02a                 _HUnlock                                 ; trap $A02A
  000970  202effec             move.l   -$14(a6), d0
  000974  6000fec2             bra.w    loc_0838

loc_0978:
  000978  206efff0             movea.l  -$10(a6), a0
  00097C  2050                 movea.l  (a0), a0
  00097E  226efff0             movea.l  -$10(a6), a1
  000982  2251                 movea.l  (a1), a1
  000984  1029000d             move.b   $d(a1), d0
  000988  e508                 lsl.b    #$2, d0
  00098A  024000ff             andi.w   #$ff, d0
  00098E  02800000ffff         andi.l   #$ffff, d0
  000994  d1c0                 adda.l   d0, a0
  000996  d1fc00000010         adda.l   #$10, a0
  00099C  2d48ffd8             move.l   a0, -$28(a6)

loc_09A0:
  0009A0  53aeffe8             subq.l   #$1, -$18(a6)
  0009A4  202effe8             move.l   -$18(a6), d0
  0009A8  5280                 addq.l   #$1, d0
  0009AA  4a80                 tst.l    d0
  0009AC  6700003e             beq.w    loc_09EC
  0009B0  206effd8             movea.l  -$28(a6), a0
  0009B4  2f08                 move.l   a0, -(a7)
  0009B6  4850                 pea.l    (a0)
  0009B8  defcfff6             adda.w   #$fff6, a7
  0009BC  206effdc             movea.l  -$24(a6), a0
  0009C0  2d50ff94             move.l   (a0), -$6c(a6)
  0009C4  2d680004ff98         move.l   $4(a0), -$68(a6)
  0009CA  3d680008ff9c         move.w   $8(a0), -$64(a6)
  0009D0  4ead00ca             jsr      $ca(a5)                         ; -> CODE 1 JT21
  0009D4  defc000e             adda.w   #$e, a7
  0009D8  584f                 addq.w   #$4, a7
  0009DA  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0009E2  06ae0000000affdc     addi.l   #$a, -$24(a6)
  0009EA  60b4                 bra.b    loc_09A0

loc_09EC:
  0009EC  4efa00dc             jmp      loc_0ACA(pc)

loc_09F0:
  0009F0  486efff0             pea.l    -$10(a6)
  0009F4  201f                 move.l   (a7)+, d0
  0009F6  4281                 clr.l    d1
  0009F8  7403                 moveq    #$3, d2
  0009FA  262effe0             move.l   -$20(a6), d3
  0009FE  282effe8             move.l   -$18(a6), d4
  000A02  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000A06  2d40ffec             move.l   d0, -$14(a6)
  000A0A  2e2effec             move.l   -$14(a6), d7
  000A0E  67000010             beq.w    loc_0A20
  000A12  206efff4             movea.l  -$c(a6), a0
  000A16  a02a                 _HUnlock                                 ; trap $A02A
  000A18  202effec             move.l   -$14(a6), d0
  000A1C  6000fe1a             bra.w    loc_0838

loc_0A20:
  000A20  206efff0             movea.l  -$10(a6), a0
  000A24  2050                 movea.l  (a0), a0
  000A26  226efff0             movea.l  -$10(a6), a1
  000A2A  2251                 movea.l  (a1), a1
  000A2C  1029000d             move.b   $d(a1), d0
  000A30  e508                 lsl.b    #$2, d0
  000A32  024000ff             andi.w   #$ff, d0
  000A36  02800000ffff         andi.l   #$ffff, d0
  000A3C  d1c0                 adda.l   d0, a0
  000A3E  d1fc00000010         adda.l   #$10, a0
  000A44  2d48ffd8             move.l   a0, -$28(a6)

loc_0A48:
  000A48  53aeffe8             subq.l   #$1, -$18(a6)
  000A4C  202effe8             move.l   -$18(a6), d0
  000A50  5280                 addq.l   #$1, d0
  000A52  4a80                 tst.l    d0
  000A54  67000046             beq.w    loc_0A9C
  000A58  206effdc             movea.l  -$24(a6), a0
  000A5C  1010                 move.b   (a0), d0
  000A5E  41eeffce             lea.l    -$32(a6), a0
  000A62  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  000A66  206effd8             movea.l  -$28(a6), a0
  000A6A  2f08                 move.l   a0, -(a7)
  000A6C  4850                 pea.l    (a0)
  000A6E  defcfff6             adda.w   #$fff6, a7
  000A72  2d6effceff94         move.l   -$32(a6), -$6c(a6)
  000A78  2d6effd2ff98         move.l   -$2e(a6), -$68(a6)
  000A7E  3d6effd6ff9c         move.w   -$2a(a6), -$64(a6)
  000A84  4ead00ca             jsr      $ca(a5)                         ; -> CODE 1 JT21
  000A88  defc000e             adda.w   #$e, a7
  000A8C  584f                 addq.w   #$4, a7
  000A8E  06ae0000000affd8     addi.l   #$a, -$28(a6)
  000A96  52aeffdc             addq.l   #$1, -$24(a6)
  000A9A  60ac                 bra.b    loc_0A48

loc_0A9C:
  000A9C  4efa002c             jmp      loc_0ACA(pc)

loc_0AA0:
  000AA0  206efff4             movea.l  -$c(a6), a0
  000AA4  a02a                 _HUnlock                                 ; trap $A02A
  000AA6  700c                 moveq    #$c, d0
  000AA8  6000fd8e             bra.w    loc_0838
  000AAC  4efa001c             jmp      loc_0ACA(pc)

loc_0AB0:
  000AB0  0c000002             cmpi.b   #$2, d0
  000AB4  6700fde2             beq.w    loc_0898
  000AB8  0c000003             cmpi.b   #$3, d0
  000ABC  6700fe8a             beq.w    loc_0948
  000AC0  0c000004             cmpi.b   #$4, d0
  000AC4  6700ff2a             beq.w    loc_09F0
  000AC8  60d6                 bra.b    loc_0AA0

loc_0ACA:
  000ACA  42aeffe8             clr.l    -$18(a6)

loc_0ACE:
  000ACE  202effe8             move.l   -$18(a6), d0
  000AD2  b0aeffe0             cmp.l    -$20(a6), d0
  000AD6  6c00002a             bge.w    loc_0B02
  000ADA  206efff4             movea.l  -$c(a6), a0
  000ADE  2050                 movea.l  (a0), a0
  000AE0  202effe8             move.l   -$18(a6), d0
  000AE4  e588                 lsl.l    #$2, d0
  000AE6  d1c0                 adda.l   d0, a0
  000AE8  226efff0             movea.l  -$10(a6), a1
  000AEC  2251                 movea.l  (a1), a1
  000AEE  202effe8             move.l   -$18(a6), d0
  000AF2  e588                 lsl.l    #$2, d0
  000AF4  d3c0                 adda.l   d0, a1
  000AF6  236800100010         move.l   $10(a0), $10(a1)
  000AFC  52aeffe8             addq.l   #$1, -$18(a6)
  000B00  60cc                 bra.b    loc_0ACE

loc_0B02:
  000B02  206efff4             movea.l  -$c(a6), a0
  000B06  a02a                 _HUnlock                                 ; trap $A02A
  000B08  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000B0C  2d40ffec             move.l   d0, -$14(a6)
  000B10  202efff0             move.l   -$10(a6), d0
  000B14  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000B18  2d40ffec             move.l   d0, -$14(a6)
  000B1C  202effec             move.l   -$14(a6), d0
  000B20  6000fd16             bra.w    loc_0838

JT204:
  000B24  4e56ffa2             link.w   a6, #$ffa2
  000B28  2d4efffc             move.l   a6, -$4(a6)
  000B2C  486efff4             pea.l    -$c(a6)
  000B30  201f                 move.l   (a7)+, d0
  000B32  4281                 clr.l    d1
  000B34  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000B38  2d40ffe8             move.l   d0, -$18(a6)
  000B3C  2e2effe8             move.l   -$18(a6), d7
  000B40  6700000a             beq.w    loc_0B4C
  000B44  202effe8             move.l   -$18(a6), d0

loc_0B48:
  000B48  4e5e                 unlk     a6
  000B4A  4e75                 rts

loc_0B4C:
  000B4C  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  000B52  486efff4             pea.l    -$c(a6)
  000B56  201f                 move.l   (a7)+, d0
  000B58  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000B5C  2d40ffe8             move.l   d0, -$18(a6)
  000B60  0cae0000000cffe8     cmpi.l   #$c, -$18(a6)
  000B68  66000006             bne.w    loc_0B70
  000B6C  7011                 moveq    #$11, d0
  000B6E  60d8                 bra.b    loc_0B48

loc_0B70:
  000B70  2e2effe8             move.l   -$18(a6), d7
  000B74  67000008             beq.w    loc_0B7E
  000B78  202effe8             move.l   -$18(a6), d0
  000B7C  60ca                 bra.b    loc_0B48

loc_0B7E:
  000B7E  202efff4             move.l   -$c(a6), d0
  000B82  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000B86  2d40ffe4             move.l   d0, -$1c(a6)
  000B8A  206efff4             movea.l  -$c(a6), a0
  000B8E  2050                 movea.l  (a0), a0
  000B90  1628000d             move.b   $d(a0), d3
  000B94  0283000000ff         andi.l   #$ff, d3
  000B9A  486efff0             pea.l    -$10(a6)
  000B9E  201f                 move.l   (a7)+, d0
  000BA0  4281                 clr.l    d1
  000BA2  7403                 moveq    #$3, d2
  000BA4  282effe4             move.l   -$1c(a6), d4
  000BA8  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000BAC  2d40ffe8             move.l   d0, -$18(a6)
  000BB0  2e2effe8             move.l   -$18(a6), d7
  000BB4  67000006             beq.w    loc_0BBC
  000BB8  4efa01c4             jmp      loc_0D7E(pc)

loc_0BBC:
  000BBC  42aeffdc             clr.l    -$24(a6)

loc_0BC0:
  000BC0  206efff4             movea.l  -$c(a6), a0
  000BC4  2050                 movea.l  (a0), a0
  000BC6  1028000d             move.b   $d(a0), d0
  000BCA  0280000000ff         andi.l   #$ff, d0
  000BD0  b0aeffdc             cmp.l    -$24(a6), d0
  000BD4  6300002a             bls.w    loc_0C00
  000BD8  206efff4             movea.l  -$c(a6), a0
  000BDC  2050                 movea.l  (a0), a0
  000BDE  202effdc             move.l   -$24(a6), d0
  000BE2  e588                 lsl.l    #$2, d0
  000BE4  d1c0                 adda.l   d0, a0
  000BE6  226efff0             movea.l  -$10(a6), a1
  000BEA  2251                 movea.l  (a1), a1
  000BEC  202effdc             move.l   -$24(a6), d0
  000BF0  e588                 lsl.l    #$2, d0
  000BF2  d3c0                 adda.l   d0, a1
  000BF4  236800100010         move.l   $10(a0), $10(a1)
  000BFA  52aeffdc             addq.l   #$1, -$24(a6)
  000BFE  60c0                 bra.b    loc_0BC0

loc_0C00:
  000C00  206efff4             movea.l  -$c(a6), a0
  000C04  a029                 _HLock                                   ; trap $A029
  000C06  206efff0             movea.l  -$10(a6), a0
  000C0A  a029                 _HLock                                   ; trap $A029
  000C0C  206efff4             movea.l  -$c(a6), a0
  000C10  2050                 movea.l  (a0), a0
  000C12  226efff4             movea.l  -$c(a6), a1
  000C16  2251                 movea.l  (a1), a1
  000C18  1029000d             move.b   $d(a1), d0
  000C1C  e508                 lsl.b    #$2, d0
  000C1E  024000ff             andi.w   #$ff, d0
  000C22  02800000ffff         andi.l   #$ffff, d0
  000C28  d1c0                 adda.l   d0, a0
  000C2A  d1fc00000010         adda.l   #$10, a0
  000C30  2d48ffca             move.l   a0, -$36(a6)
  000C34  206efff0             movea.l  -$10(a6), a0
  000C38  2050                 movea.l  (a0), a0
  000C3A  226efff0             movea.l  -$10(a6), a1
  000C3E  2251                 movea.l  (a1), a1
  000C40  1029000d             move.b   $d(a1), d0
  000C44  e508                 lsl.b    #$2, d0
  000C46  024000ff             andi.w   #$ff, d0
  000C4A  02800000ffff         andi.l   #$ffff, d0
  000C50  d1c0                 adda.l   d0, a0
  000C52  d1fc00000010         adda.l   #$10, a0
  000C58  2d48ffce             move.l   a0, -$32(a6)

loc_0C5C:
  000C5C  53aeffe4             subq.l   #$1, -$1c(a6)
  000C60  202effe4             move.l   -$1c(a6), d0
  000C64  5280                 addq.l   #$1, d0
  000C66  4a80                 tst.l    d0
  000C68  670000f8             beq.w    loc_0D62
  000C6C  58aeffca             addq.l   #$4, -$36(a6)
  000C70  206effca             movea.l  -$36(a6), a0
  000C74  2d68fffcffe0         move.l   -$4(a0), -$20(a6)
  000C7A  0cae00000001ffe0     cmpi.l   #$1, -$20(a6)
  000C82  6c000016             bge.w    loc_0C9A
  000C86  2d7c0000000cffe8     move.l   #$c, -$18(a6)
  000C8E  202efff0             move.l   -$10(a6), d0
  000C92  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000C96  4efa00e6             jmp      loc_0D7E(pc)

loc_0C9A:
  000C9A  0cae0000000cffe0     cmpi.l   #$c, -$20(a6)
  000CA2  6e00003a             bgt.w    loc_0CDE
  000CA6  2d7c00000001ffdc     move.l   #$1, -$24(a6)

loc_0CAE:
  000CAE  2e2effe0             move.l   -$20(a6), d7
  000CB2  6700001a             beq.w    loc_0CCE
  000CB6  53aeffe0             subq.l   #$1, -$20(a6)
  000CBA  202effe0             move.l   -$20(a6), d0
  000CBE  5280                 addq.l   #$1, d0
  000CC0  222effdc             move.l   -$24(a6), d1
  000CC4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000CC8  2d41ffdc             move.l   d1, -$24(a6)
  000CCC  60e0                 bra.b    loc_0CAE

loc_0CCE:
  000CCE  202effdc             move.l   -$24(a6), d0
  000CD2  41eeffd2             lea.l    -$2e(a6), a0
  000CD6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000CDA  4efa0064             jmp      loc_0D40(pc)

loc_0CDE:
  000CDE  2d7a10b0ffd2         move.l   $1d90(pc), -$2e(a6)
  000CE4  2d7a10aeffd6         move.l   $1d94(pc), -$2a(a6)
  000CEA  3d7a10acffda         move.w   $1d98(pc), -$26(a6)

loc_0CF0:
  000CF0  0cae0000000cffe0     cmpi.l   #$c, -$20(a6)
  000CF8  6f000046             ble.w    loc_0D40
  000CFC  53aeffe0             subq.l   #$1, -$20(a6)
  000D00  202effe0             move.l   -$20(a6), d0
  000D04  5280                 addq.l   #$1, d0
  000D06  2d6effd2ffa2         move.l   -$2e(a6), -$5e(a6)
  000D0C  2d6effd6ffa6         move.l   -$2a(a6), -$5a(a6)
  000D12  3d6effdaffaa         move.w   -$26(a6), -$56(a6)
  000D18  41eeffac             lea.l    -$54(a6), a0
  000D1C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000D20  2f08                 move.l   a0, -(a7)
  000D22  486effa2             pea.l    -$5e(a6)
  000D26  3f3c0004             move.w   #$4, -(a7)
  000D2A  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  000D2C  2d6effa2ffd2         move.l   -$5e(a6), -$2e(a6)
  000D32  2d6effa6ffd6         move.l   -$5a(a6), -$2a(a6)
  000D38  3d6effaaffda         move.w   -$56(a6), -$26(a6)
  000D3E  60b0                 bra.b    loc_0CF0

loc_0D40:
  000D40  06ae0000000affce     addi.l   #$a, -$32(a6)
  000D48  206effce             movea.l  -$32(a6), a0
  000D4C  216effd2fff6         move.l   -$2e(a6), -$a(a0)
  000D52  216effd6fffa         move.l   -$2a(a6), -$6(a0)
  000D58  316effdafffe         move.w   -$26(a6), -$2(a0)
  000D5E  6000fefc             bra.w    loc_0C5C

loc_0D62:
  000D62  206efff4             movea.l  -$c(a6), a0
  000D66  a02a                 _HUnlock                                 ; trap $A02A
  000D68  206efff0             movea.l  -$10(a6), a0
  000D6C  a02a                 _HUnlock                                 ; trap $A02A
  000D6E  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000D72  202efff0             move.l   -$10(a6), d0
  000D76  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000D7A  2d40ffe8             move.l   d0, -$18(a6)

loc_0D7E:
  000D7E  206efff4             movea.l  -$c(a6), a0
  000D82  b1eeffec             cmpa.l   -$14(a6), a0
  000D86  6700000a             beq.w    loc_0D92
  000D8A  202efff4             move.l   -$c(a6), d0
  000D8E  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0D92:
  000D92  202effe8             move.l   -$18(a6), d0
  000D96  6000fdb0             bra.w    loc_0B48

JT205:
  000D9A  4e56ff9c             link.w   a6, #$ff9c
  000D9E  2d4efffc             move.l   a6, -$4(a6)
  000DA2  486efff4             pea.l    -$c(a6)
  000DA6  201f                 move.l   (a7)+, d0
  000DA8  4281                 clr.l    d1
  000DAA  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000DAE  2d40ffec             move.l   d0, -$14(a6)
  000DB2  2e2effec             move.l   -$14(a6), d7
  000DB6  6700000a             beq.w    loc_0DC2
  000DBA  202effec             move.l   -$14(a6), d0

loc_0DBE:
  000DBE  4e5e                 unlk     a6
  000DC0  4e75                 rts

loc_0DC2:
  000DC2  206efff4             movea.l  -$c(a6), a0
  000DC6  a029                 _HLock                                   ; trap $A029
  000DC8  202efff4             move.l   -$c(a6), d0
  000DCC  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000DD0  2d40ffe8             move.l   d0, -$18(a6)
  000DD4  206efff4             movea.l  -$c(a6), a0
  000DD8  2050                 movea.l  (a0), a0
  000DDA  226efff4             movea.l  -$c(a6), a1
  000DDE  2251                 movea.l  (a1), a1
  000DE0  1029000d             move.b   $d(a1), d0
  000DE4  e508                 lsl.b    #$2, d0
  000DE6  024000ff             andi.w   #$ff, d0
  000DEA  02800000ffff         andi.l   #$ffff, d0
  000DF0  d1c0                 adda.l   d0, a0
  000DF2  d1fc00000010         adda.l   #$10, a0
  000DF8  2d48ffdc             move.l   a0, -$24(a6)
  000DFC  206efff4             movea.l  -$c(a6), a0
  000E00  2050                 movea.l  (a0), a0
  000E02  1028000d             move.b   $d(a0), d0
  000E06  0280000000ff         andi.l   #$ff, d0
  000E0C  2d40ffe0             move.l   d0, -$20(a6)
  000E10  206efff4             movea.l  -$c(a6), a0
  000E14  2050                 movea.l  (a0), a0
  000E16  1028000c             move.b   $c(a0), d0
  000E1A  4efa01ae             jmp      loc_0FCA(pc)

loc_0E1E:
  000E1E  206efff4             movea.l  -$c(a6), a0
  000E22  a02a                 _HUnlock                                 ; trap $A02A
  000E24  4280                 clr.l    d0
  000E26  6096                 bra.b    loc_0DBE

loc_0E28:
  000E28  486efff0             pea.l    -$10(a6)
  000E2C  201f                 move.l   (a7)+, d0
  000E2E  4281                 clr.l    d1
  000E30  7402                 moveq    #$2, d2
  000E32  262effe0             move.l   -$20(a6), d3
  000E36  282effe8             move.l   -$18(a6), d4
  000E3A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000E3E  2d40ffec             move.l   d0, -$14(a6)
  000E42  2e2effec             move.l   -$14(a6), d7
  000E46  67000010             beq.w    loc_0E58
  000E4A  206efff4             movea.l  -$c(a6), a0
  000E4E  a02a                 _HUnlock                                 ; trap $A02A
  000E50  202effec             move.l   -$14(a6), d0
  000E54  6000ff68             bra.w    loc_0DBE

loc_0E58:
  000E58  206efff0             movea.l  -$10(a6), a0
  000E5C  2050                 movea.l  (a0), a0
  000E5E  226efff0             movea.l  -$10(a6), a1
  000E62  2251                 movea.l  (a1), a1
  000E64  1029000d             move.b   $d(a1), d0
  000E68  e508                 lsl.b    #$2, d0
  000E6A  024000ff             andi.w   #$ff, d0
  000E6E  02800000ffff         andi.l   #$ffff, d0
  000E74  d1c0                 adda.l   d0, a0
  000E76  d1fc00000010         adda.l   #$10, a0
  000E7C  2d48ffd8             move.l   a0, -$28(a6)
  000E80  41edf130             lea.l    -$ed0(a5), a0
  000E84  302df12e             move.w   -$ed2(a5), d0
  000E88  c1fc019a             muls.w   #$19a, d0
  000E8C  d1c0                 adda.l   d0, a0
  000E8E  2d680142ffce         move.l   $142(a0), -$32(a6)
  000E94  2d680146ffd2         move.l   $146(a0), -$2e(a6)
  000E9A  3d68014affd6         move.w   $14a(a0), -$2a(a6)
  000EA0  7001                 moveq    #$1, d0
  000EA2  41eeff9c             lea.l    -$64(a6), a0
  000EA6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000EAA  486effce             pea.l    -$32(a6)
  000EAE  2f08                 move.l   a0, -(a7)
  000EB0  3f3c0002             move.w   #$2, -(a7)
  000EB4  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000EB6  2d50ffc4             move.l   (a0), -$3c(a6)
  000EBA  2d680004ffc8         move.l   $4(a0), -$38(a6)
  000EC0  3d680008ffcc         move.w   $8(a0), -$34(a6)

loc_0EC6:
  000EC6  53aeffe8             subq.l   #$1, -$18(a6)
  000ECA  202effe8             move.l   -$18(a6), d0
  000ECE  5280                 addq.l   #$1, d0
  000ED0  4a80                 tst.l    d0
  000ED2  670000e2             beq.w    loc_0FB6
  000ED6  206effdc             movea.l  -$24(a6), a0
  000EDA  4280                 clr.l    d0
  000EDC  2248                 movea.l  a0, a1
  000EDE  41eeff9c             lea.l    -$64(a6), a0
  000EE2  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000EE6  2f08                 move.l   a0, -(a7)
  000EE8  4851                 pea.l    (a1)
  000EEA  3f3c000a             move.w   #$a, -(a7)
  000EEE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000EF0  6400005e             bcc.w    loc_0F50
  000EF4  defcffd8             adda.w   #$ffd8, a7
  000EF8  486eff9c             pea.l    -$64(a6)
  000EFC  defcfff6             adda.w   #$fff6, a7
  000F00  206effdc             movea.l  -$24(a6), a0
  000F04  2d50ff74             move.l   (a0), -$8c(a6)
  000F08  2d680004ff78         move.l   $4(a0), -$88(a6)
  000F0E  3d680008ff7c         move.w   $8(a0), -$84(a6)
  000F14  486effc4             pea.l    -$3c(a6)
  000F18  486eff74             pea.l    -$8c(a6)
  000F1C  3f3c0002             move.w   #$2, -(a7)
  000F20  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000F22  2d6eff74ff66         move.l   -$8c(a6), -$9a(a6)
  000F28  2d6eff78ff6a         move.l   -$88(a6), -$96(a6)
  000F2E  3d6eff7cff6e         move.w   -$84(a6), -$92(a6)
  000F34  4ead007a             jsr      $7a(a5)                         ; -> CODE 1 JT11
  000F38  defc0036             adda.w   #$36, a7
  000F3C  206effd8             movea.l  -$28(a6), a0
  000F40  2248                 movea.l  a0, a1
  000F42  41eeff9c             lea.l    -$64(a6), a0
  000F46  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000F4A  2280                 move.l   d0, (a1)
  000F4C  4efa0058             jmp      loc_0FA6(pc)

loc_0F50:
  000F50  defcffd8             adda.w   #$ffd8, a7
  000F54  486eff9c             pea.l    -$64(a6)
  000F58  defcfff6             adda.w   #$fff6, a7
  000F5C  206effdc             movea.l  -$24(a6), a0
  000F60  2d50ff74             move.l   (a0), -$8c(a6)
  000F64  2d680004ff78         move.l   $4(a0), -$88(a6)
  000F6A  3d680008ff7c         move.w   $8(a0), -$84(a6)
  000F70  486effce             pea.l    -$32(a6)
  000F74  486eff74             pea.l    -$8c(a6)
  000F78  4267                 clr.w    -(a7)
  000F7A  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000F7C  2d6eff74ff66         move.l   -$8c(a6), -$9a(a6)
  000F82  2d6eff78ff6a         move.l   -$88(a6), -$96(a6)
  000F88  3d6eff7cff6e         move.w   -$84(a6), -$92(a6)
  000F8E  4ead007a             jsr      $7a(a5)                         ; -> CODE 1 JT11
  000F92  defc0036             adda.w   #$36, a7
  000F96  206effd8             movea.l  -$28(a6), a0
  000F9A  2248                 movea.l  a0, a1
  000F9C  41eeff9c             lea.l    -$64(a6), a0
  000FA0  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000FA4  2280                 move.l   d0, (a1)

loc_0FA6:
  000FA6  58aeffd8             addq.l   #$4, -$28(a6)
  000FAA  06ae0000000affdc     addi.l   #$a, -$24(a6)
  000FB2  6000ff12             bra.w    loc_0EC6

loc_0FB6:
  000FB6  4efa003e             jmp      loc_0FF6(pc)

loc_0FBA:
  000FBA  206efff4             movea.l  -$c(a6), a0
  000FBE  a02a                 _HUnlock                                 ; trap $A02A
  000FC0  700c                 moveq    #$c, d0
  000FC2  6000fdfa             bra.w    loc_0DBE
  000FC6  4efa002e             jmp      loc_0FF6(pc)

loc_0FCA:
  000FCA  024000ff             andi.w   #$ff, d0
  000FCE  0640fffe             addi.w   #$fffe, d0
  000FD2  6700fe4a             beq.w    loc_0E1E
  000FD6  5340                 subq.w   #$1, d0
  000FD8  6700fe4e             beq.w    loc_0E28
  000FDC  5340                 subq.w   #$1, d0
  000FDE  6700fe3e             beq.w    loc_0E1E
  000FE2  5140                 subq.w   #$8, d0
  000FE4  6700fe38             beq.w    loc_0E1E
  000FE8  5340                 subq.w   #$1, d0
  000FEA  6700fe32             beq.w    loc_0E1E
  000FEE  5340                 subq.w   #$1, d0
  000FF0  6700fe2c             beq.w    loc_0E1E
  000FF4  60c4                 bra.b    loc_0FBA

loc_0FF6:
  000FF6  42aeffe8             clr.l    -$18(a6)

loc_0FFA:
  000FFA  202effe8             move.l   -$18(a6), d0
  000FFE  b0aeffe0             cmp.l    -$20(a6), d0
  001002  6c00002a             bge.w    loc_102E
  001006  206efff4             movea.l  -$c(a6), a0
  00100A  2050                 movea.l  (a0), a0
  00100C  202effe8             move.l   -$18(a6), d0
  001010  e588                 lsl.l    #$2, d0
  001012  d1c0                 adda.l   d0, a0
  001014  226efff0             movea.l  -$10(a6), a1
  001018  2251                 movea.l  (a1), a1
  00101A  202effe8             move.l   -$18(a6), d0
  00101E  e588                 lsl.l    #$2, d0
  001020  d3c0                 adda.l   d0, a1
  001022  236800100010         move.l   $10(a0), $10(a1)
  001028  52aeffe8             addq.l   #$1, -$18(a6)
  00102C  60cc                 bra.b    loc_0FFA

loc_102E:
  00102E  206efff4             movea.l  -$c(a6), a0
  001032  a02a                 _HUnlock                                 ; trap $A02A
  001034  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001038  2d40ffec             move.l   d0, -$14(a6)
  00103C  202efff0             move.l   -$10(a6), d0
  001040  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001044  2d40ffec             move.l   d0, -$14(a6)
  001048  202effec             move.l   -$14(a6), d0
  00104C  6000fd70             bra.w    loc_0DBE

JT209:
  001050  4e56ffc4             link.w   a6, #$ffc4
  001054  2d4efffc             move.l   a6, -$4(a6)
  001058  486efff4             pea.l    -$c(a6)
  00105C  201f                 move.l   (a7)+, d0
  00105E  4281                 clr.l    d1
  001060  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001064  2d40ffec             move.l   d0, -$14(a6)
  001068  2e2effec             move.l   -$14(a6), d7
  00106C  6700000a             beq.w    loc_1078
  001070  202effec             move.l   -$14(a6), d0

loc_1074:
  001074  4e5e                 unlk     a6
  001076  4e75                 rts

loc_1078:
  001078  206efff4             movea.l  -$c(a6), a0
  00107C  2050                 movea.l  (a0), a0
  00107E  1028000c             move.b   $c(a0), d0
  001082  4efa0044             jmp      loc_10C8(pc)

loc_1086:
  001086  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  00108C  486efff4             pea.l    -$c(a6)
  001090  201f                 move.l   (a7)+, d0
  001092  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  001096  2d40ffec             move.l   d0, -$14(a6)
  00109A  2e2effec             move.l   -$14(a6), d7
  00109E  67000008             beq.w    loc_10A8
  0010A2  202effec             move.l   -$14(a6), d0
  0010A6  60cc                 bra.b    loc_1074

loc_10A8:
  0010A8  206efff0             movea.l  -$10(a6), a0
  0010AC  b1eefff4             cmpa.l   -$c(a6), a0
  0010B0  67000012             beq.w    loc_10C4
  0010B4  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0010B8  202efff4             move.l   -$c(a6), d0
  0010BC  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0010C0  2d40ffec             move.l   d0, -$14(a6)

loc_10C4:
  0010C4  4efa0014             jmp      loc_10DA(pc)

loc_10C8:
  0010C8  0c000004             cmpi.b   #$4, d0
  0010CC  67b8                 beq.b    loc_1086
  0010CE  0c00000c             cmpi.b   #$c, d0
  0010D2  67b2                 beq.b    loc_1086
  0010D4  0c00000e             cmpi.b   #$e, d0
  0010D8  67ac                 beq.b    loc_1086

loc_10DA:
  0010DA  202effec             move.l   -$14(a6), d0
  0010DE  6094                 bra.b    loc_1074

JT206:
  0010E0  4e56ffb0             link.w   a6, #$ffb0
  0010E4  2d4efffc             move.l   a6, -$4(a6)
  0010E8  486efff4             pea.l    -$c(a6)
  0010EC  201f                 move.l   (a7)+, d0
  0010EE  4281                 clr.l    d1
  0010F0  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0010F4  2d40ffec             move.l   d0, -$14(a6)
  0010F8  2e2effec             move.l   -$14(a6), d7
  0010FC  6700000a             beq.w    loc_1108
  001100  202effec             move.l   -$14(a6), d0

loc_1104:
  001104  4e5e                 unlk     a6
  001106  4e75                 rts

loc_1108:
  001108  206efff4             movea.l  -$c(a6), a0
  00110C  a029                 _HLock                                   ; trap $A029
  00110E  202efff4             move.l   -$c(a6), d0
  001112  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001116  2d40ffe8             move.l   d0, -$18(a6)
  00111A  206efff4             movea.l  -$c(a6), a0
  00111E  2050                 movea.l  (a0), a0
  001120  226efff4             movea.l  -$c(a6), a1
  001124  2251                 movea.l  (a1), a1
  001126  1029000d             move.b   $d(a1), d0
  00112A  e508                 lsl.b    #$2, d0
  00112C  024000ff             andi.w   #$ff, d0
  001130  02800000ffff         andi.l   #$ffff, d0
  001136  d1c0                 adda.l   d0, a0
  001138  d1fc00000010         adda.l   #$10, a0
  00113E  2d48ffdc             move.l   a0, -$24(a6)
  001142  206efff4             movea.l  -$c(a6), a0
  001146  2050                 movea.l  (a0), a0
  001148  1028000d             move.b   $d(a0), d0
  00114C  0280000000ff         andi.l   #$ff, d0
  001152  2d40ffe0             move.l   d0, -$20(a6)
  001156  206efff4             movea.l  -$c(a6), a0
  00115A  2050                 movea.l  (a0), a0
  00115C  1028000c             move.b   $c(a0), d0
  001160  4efa026a             jmp      loc_13CC(pc)

loc_1164:
  001164  486efff0             pea.l    -$10(a6)
  001168  201f                 move.l   (a7)+, d0
  00116A  4281                 clr.l    d1
  00116C  7402                 moveq    #$2, d2
  00116E  262effe0             move.l   -$20(a6), d3
  001172  282effe8             move.l   -$18(a6), d4
  001176  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00117A  2d40ffec             move.l   d0, -$14(a6)
  00117E  2e2effec             move.l   -$14(a6), d7
  001182  67000010             beq.w    loc_1194
  001186  206efff4             movea.l  -$c(a6), a0
  00118A  a02a                 _HUnlock                                 ; trap $A02A
  00118C  202effec             move.l   -$14(a6), d0
  001190  6000ff72             bra.w    loc_1104

loc_1194:
  001194  206efff0             movea.l  -$10(a6), a0
  001198  2050                 movea.l  (a0), a0
  00119A  226efff0             movea.l  -$10(a6), a1
  00119E  2251                 movea.l  (a1), a1
  0011A0  1029000d             move.b   $d(a1), d0
  0011A4  e508                 lsl.b    #$2, d0
  0011A6  024000ff             andi.w   #$ff, d0
  0011AA  02800000ffff         andi.l   #$ffff, d0
  0011B0  d1c0                 adda.l   d0, a0
  0011B2  d1fc00000010         adda.l   #$10, a0
  0011B8  2d48ffd8             move.l   a0, -$28(a6)

loc_11BC:
  0011BC  53aeffe8             subq.l   #$1, -$18(a6)
  0011C0  202effe8             move.l   -$18(a6), d0
  0011C4  5280                 addq.l   #$1, d0
  0011C6  4a80                 tst.l    d0
  0011C8  6700001a             beq.w    loc_11E4
  0011CC  206effdc             movea.l  -$24(a6), a0
  0011D0  4280                 clr.l    d0
  0011D2  9090                 sub.l    (a0), d0
  0011D4  206effd8             movea.l  -$28(a6), a0
  0011D8  2080                 move.l   d0, (a0)
  0011DA  58aeffd8             addq.l   #$4, -$28(a6)
  0011DE  58aeffdc             addq.l   #$4, -$24(a6)
  0011E2  60d8                 bra.b    loc_11BC

loc_11E4:
  0011E4  4efa0210             jmp      loc_13F6(pc)

loc_11E8:
  0011E8  486efff0             pea.l    -$10(a6)
  0011EC  201f                 move.l   (a7)+, d0
  0011EE  4281                 clr.l    d1
  0011F0  7403                 moveq    #$3, d2
  0011F2  262effe0             move.l   -$20(a6), d3
  0011F6  282effe8             move.l   -$18(a6), d4
  0011FA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0011FE  2d40ffec             move.l   d0, -$14(a6)
  001202  2e2effec             move.l   -$14(a6), d7
  001206  67000010             beq.w    loc_1218
  00120A  206efff4             movea.l  -$c(a6), a0
  00120E  a02a                 _HUnlock                                 ; trap $A02A
  001210  202effec             move.l   -$14(a6), d0
  001214  6000feee             bra.w    loc_1104

loc_1218:
  001218  206efff0             movea.l  -$10(a6), a0
  00121C  2050                 movea.l  (a0), a0
  00121E  226efff0             movea.l  -$10(a6), a1
  001222  2251                 movea.l  (a1), a1
  001224  1029000d             move.b   $d(a1), d0
  001228  e508                 lsl.b    #$2, d0
  00122A  024000ff             andi.w   #$ff, d0
  00122E  02800000ffff         andi.l   #$ffff, d0
  001234  d1c0                 adda.l   d0, a0
  001236  d1fc00000010         adda.l   #$10, a0
  00123C  2d48ffd8             move.l   a0, -$28(a6)

loc_1240:
  001240  53aeffe8             subq.l   #$1, -$18(a6)
  001244  202effe8             move.l   -$18(a6), d0
  001248  5280                 addq.l   #$1, d0
  00124A  4a80                 tst.l    d0
  00124C  6700004a             beq.w    loc_1298
  001250  206effdc             movea.l  -$24(a6), a0
  001254  2d7a0b44ffb0         move.l   $1d9a(pc), -$50(a6)
  00125A  2d7a0b42ffb4         move.l   $1d9e(pc), -$4c(a6)
  001260  3d7a0b40ffb8         move.w   $1da2(pc), -$48(a6)
  001266  4850                 pea.l    (a0)
  001268  486effb0             pea.l    -$50(a6)
  00126C  3f3c0002             move.w   #$2, -(a7)
  001270  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  001272  206effd8             movea.l  -$28(a6), a0
  001276  20aeffb0             move.l   -$50(a6), (a0)
  00127A  216effb40004         move.l   -$4c(a6), $4(a0)
  001280  316effb80008         move.w   -$48(a6), $8(a0)
  001286  06ae0000000affd8     addi.l   #$a, -$28(a6)
  00128E  06ae0000000affdc     addi.l   #$a, -$24(a6)
  001296  60a8                 bra.b    loc_1240

loc_1298:
  001298  4efa015c             jmp      loc_13F6(pc)

loc_129C:
  00129C  486efff0             pea.l    -$10(a6)
  0012A0  201f                 move.l   (a7)+, d0
  0012A2  4281                 clr.l    d1
  0012A4  7402                 moveq    #$2, d2
  0012A6  262effe0             move.l   -$20(a6), d3
  0012AA  282effe8             move.l   -$18(a6), d4
  0012AE  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0012B2  2d40ffec             move.l   d0, -$14(a6)
  0012B6  2e2effec             move.l   -$14(a6), d7
  0012BA  67000010             beq.w    loc_12CC
  0012BE  206efff4             movea.l  -$c(a6), a0
  0012C2  a02a                 _HUnlock                                 ; trap $A02A
  0012C4  202effec             move.l   -$14(a6), d0
  0012C8  6000fe3a             bra.w    loc_1104

loc_12CC:
  0012CC  206efff0             movea.l  -$10(a6), a0
  0012D0  2050                 movea.l  (a0), a0
  0012D2  226efff0             movea.l  -$10(a6), a1
  0012D6  2251                 movea.l  (a1), a1
  0012D8  1029000d             move.b   $d(a1), d0
  0012DC  e508                 lsl.b    #$2, d0
  0012DE  024000ff             andi.w   #$ff, d0
  0012E2  02800000ffff         andi.l   #$ffff, d0
  0012E8  d1c0                 adda.l   d0, a0
  0012EA  d1fc00000010         adda.l   #$10, a0
  0012F0  2d48ffd8             move.l   a0, -$28(a6)

loc_12F4:
  0012F4  53aeffe8             subq.l   #$1, -$18(a6)
  0012F8  202effe8             move.l   -$18(a6), d0
  0012FC  5280                 addq.l   #$1, d0
  0012FE  4a80                 tst.l    d0
  001300  6700001e             beq.w    loc_1320
  001304  206effdc             movea.l  -$24(a6), a0
  001308  4200                 clr.b    d0
  00130A  9010                 sub.b    (a0), d0
  00130C  206effd8             movea.l  -$28(a6), a0
  001310  4880                 ext.w    d0
  001312  48c0                 ext.l    d0
  001314  2080                 move.l   d0, (a0)
  001316  58aeffd8             addq.l   #$4, -$28(a6)
  00131A  52aeffdc             addq.l   #$1, -$24(a6)
  00131E  60d4                 bra.b    loc_12F4

loc_1320:
  001320  4efa00d4             jmp      loc_13F6(pc)

loc_1324:
  001324  486efff0             pea.l    -$10(a6)
  001328  201f                 move.l   (a7)+, d0
  00132A  4281                 clr.l    d1
  00132C  7402                 moveq    #$2, d2
  00132E  262effe0             move.l   -$20(a6), d3
  001332  282effe8             move.l   -$18(a6), d4
  001336  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00133A  2d40ffec             move.l   d0, -$14(a6)
  00133E  2e2effec             move.l   -$14(a6), d7
  001342  67000010             beq.w    loc_1354
  001346  206efff4             movea.l  -$c(a6), a0
  00134A  a02a                 _HUnlock                                 ; trap $A02A
  00134C  202effec             move.l   -$14(a6), d0
  001350  6000fdb2             bra.w    loc_1104

loc_1354:
  001354  206efff0             movea.l  -$10(a6), a0
  001358  2050                 movea.l  (a0), a0
  00135A  226efff0             movea.l  -$10(a6), a1
  00135E  2251                 movea.l  (a1), a1
  001360  1029000d             move.b   $d(a1), d0
  001364  e508                 lsl.b    #$2, d0
  001366  024000ff             andi.w   #$ff, d0
  00136A  02800000ffff         andi.l   #$ffff, d0
  001370  d1c0                 adda.l   d0, a0
  001372  d1fc00000010         adda.l   #$10, a0
  001378  2d48ffd8             move.l   a0, -$28(a6)
  00137C  42aeffe4             clr.l    -$1c(a6)

loc_1380:
  001380  53aeffe8             subq.l   #$1, -$18(a6)
  001384  202effe8             move.l   -$18(a6), d0
  001388  5280                 addq.l   #$1, d0
  00138A  4a80                 tst.l    d0
  00138C  6700002a             beq.w    loc_13B8
  001390  52aeffe4             addq.l   #$1, -$1c(a6)
  001394  222effe4             move.l   -$1c(a6), d1
  001398  5381                 subq.l   #$1, d1
  00139A  202effdc             move.l   -$24(a6), d0
  00139E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0013A2  4a80                 tst.l    d0
  0013A4  6704                 beq.b    loc_13AA
  0013A6  70ff                 moveq    #$ff, d0
  0013A8  6002                 bra.b    loc_13AC

loc_13AA:
  0013AA  4280                 clr.l    d0

loc_13AC:
  0013AC  206effd8             movea.l  -$28(a6), a0
  0013B0  2080                 move.l   d0, (a0)
  0013B2  58aeffd8             addq.l   #$4, -$28(a6)
  0013B6  60c8                 bra.b    loc_1380

loc_13B8:
  0013B8  4efa003c             jmp      loc_13F6(pc)

loc_13BC:
  0013BC  206efff4             movea.l  -$c(a6), a0
  0013C0  a02a                 _HUnlock                                 ; trap $A02A
  0013C2  700c                 moveq    #$c, d0
  0013C4  6000fd3e             bra.w    loc_1104
  0013C8  4efa002c             jmp      loc_13F6(pc)

loc_13CC:
  0013CC  0c000002             cmpi.b   #$2, d0
  0013D0  6700fd92             beq.w    loc_1164
  0013D4  0c000003             cmpi.b   #$3, d0
  0013D8  6700fe0e             beq.w    loc_11E8
  0013DC  0c000004             cmpi.b   #$4, d0
  0013E0  6700feba             beq.w    loc_129C
  0013E4  0c00000d             cmpi.b   #$d, d0
  0013E8  6700ff3a             beq.w    loc_1324
  0013EC  0c00000e             cmpi.b   #$e, d0
  0013F0  6700ff32             beq.w    loc_1324
  0013F4  60c6                 bra.b    loc_13BC

loc_13F6:
  0013F6  42aeffe8             clr.l    -$18(a6)

loc_13FA:
  0013FA  202effe8             move.l   -$18(a6), d0
  0013FE  b0aeffe0             cmp.l    -$20(a6), d0
  001402  6c00002a             bge.w    loc_142E
  001406  206efff4             movea.l  -$c(a6), a0
  00140A  2050                 movea.l  (a0), a0
  00140C  202effe8             move.l   -$18(a6), d0
  001410  e588                 lsl.l    #$2, d0
  001412  d1c0                 adda.l   d0, a0
  001414  226efff0             movea.l  -$10(a6), a1
  001418  2251                 movea.l  (a1), a1
  00141A  202effe8             move.l   -$18(a6), d0
  00141E  e588                 lsl.l    #$2, d0
  001420  d3c0                 adda.l   d0, a1
  001422  236800100010         move.l   $10(a0), $10(a1)
  001428  52aeffe8             addq.l   #$1, -$18(a6)
  00142C  60cc                 bra.b    loc_13FA

loc_142E:
  00142E  206efff4             movea.l  -$c(a6), a0
  001432  a02a                 _HUnlock                                 ; trap $A02A
  001434  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001438  2d40ffec             move.l   d0, -$14(a6)
  00143C  202efff0             move.l   -$10(a6), d0
  001440  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001444  2d40ffec             move.l   d0, -$14(a6)
  001448  202effec             move.l   -$14(a6), d0
  00144C  6000fcb6             bra.w    loc_1104

JT210:
  001450  4e56ffb0             link.w   a6, #$ffb0
  001454  2d4efffc             move.l   a6, -$4(a6)
  001458  486efff4             pea.l    -$c(a6)
  00145C  201f                 move.l   (a7)+, d0
  00145E  4281                 clr.l    d1
  001460  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001464  2d40ffec             move.l   d0, -$14(a6)
  001468  2e2effec             move.l   -$14(a6), d7
  00146C  6700000a             beq.w    loc_1478
  001470  202effec             move.l   -$14(a6), d0

loc_1474:
  001474  4e5e                 unlk     a6
  001476  4e75                 rts

loc_1478:
  001478  206efff4             movea.l  -$c(a6), a0
  00147C  a029                 _HLock                                   ; trap $A029
  00147E  202efff4             move.l   -$c(a6), d0
  001482  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001486  2d40ffe8             move.l   d0, -$18(a6)
  00148A  206efff4             movea.l  -$c(a6), a0
  00148E  2050                 movea.l  (a0), a0
  001490  1028000d             move.b   $d(a0), d0
  001494  0280000000ff         andi.l   #$ff, d0
  00149A  2d40ffe0             move.l   d0, -$20(a6)
  00149E  486efff0             pea.l    -$10(a6)
  0014A2  201f                 move.l   (a7)+, d0
  0014A4  4281                 clr.l    d1
  0014A6  7403                 moveq    #$3, d2
  0014A8  262effe0             move.l   -$20(a6), d3
  0014AC  282effe8             move.l   -$18(a6), d4
  0014B0  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0014B4  2d40ffec             move.l   d0, -$14(a6)
  0014B8  2e2effec             move.l   -$14(a6), d7
  0014BC  6700000e             beq.w    loc_14CC
  0014C0  206efff4             movea.l  -$c(a6), a0
  0014C4  a02a                 _HUnlock                                 ; trap $A02A
  0014C6  202effec             move.l   -$14(a6), d0
  0014CA  60a8                 bra.b    loc_1474

loc_14CC:
  0014CC  206efff0             movea.l  -$10(a6), a0
  0014D0  2050                 movea.l  (a0), a0
  0014D2  226efff0             movea.l  -$10(a6), a1
  0014D6  2251                 movea.l  (a1), a1
  0014D8  1029000d             move.b   $d(a1), d0
  0014DC  e508                 lsl.b    #$2, d0
  0014DE  024000ff             andi.w   #$ff, d0
  0014E2  02800000ffff         andi.l   #$ffff, d0
  0014E8  d1c0                 adda.l   d0, a0
  0014EA  d1fc00000010         adda.l   #$10, a0
  0014F0  2d48ffd8             move.l   a0, -$28(a6)
  0014F4  206efff4             movea.l  -$c(a6), a0
  0014F8  2050                 movea.l  (a0), a0
  0014FA  226efff4             movea.l  -$c(a6), a1
  0014FE  2251                 movea.l  (a1), a1
  001500  1029000d             move.b   $d(a1), d0
  001504  e508                 lsl.b    #$2, d0
  001506  024000ff             andi.w   #$ff, d0
  00150A  02800000ffff         andi.l   #$ffff, d0
  001510  d1c0                 adda.l   d0, a0
  001512  d1fc00000010         adda.l   #$10, a0
  001518  2d48ffdc             move.l   a0, -$24(a6)
  00151C  206efff4             movea.l  -$c(a6), a0
  001520  2050                 movea.l  (a0), a0
  001522  1028000c             move.b   $c(a0), d0
  001526  4efa0180             jmp      loc_16A8(pc)

loc_152A:
  00152A  53aeffe8             subq.l   #$1, -$18(a6)
  00152E  202effe8             move.l   -$18(a6), d0
  001532  5280                 addq.l   #$1, d0
  001534  4a80                 tst.l    d0
  001536  67000048             beq.w    loc_1580
  00153A  486effb0             pea.l    -$50(a6)
  00153E  4ead012a             jsr      $12a(a5)                        ; -> CODE 1 JT33
  001542  584f                 addq.w   #$4, a7
  001544  206effdc             movea.l  -$24(a6), a0
  001548  2010                 move.l   (a0), d0
  00154A  41eeffba             lea.l    -$46(a6), a0
  00154E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001552  2f08                 move.l   a0, -(a7)
  001554  486effb0             pea.l    -$50(a6)
  001558  3f3c0004             move.w   #$4, -(a7)
  00155C  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  00155E  206effd8             movea.l  -$28(a6), a0
  001562  20aeffb0             move.l   -$50(a6), (a0)
  001566  216effb40004         move.l   -$4c(a6), $4(a0)
  00156C  316effb80008         move.w   -$48(a6), $8(a0)
  001572  06ae0000000affd8     addi.l   #$a, -$28(a6)
  00157A  58aeffdc             addq.l   #$4, -$24(a6)
  00157E  60aa                 bra.b    loc_152A

loc_1580:
  001580  4efa0150             jmp      loc_16D2(pc)

loc_1584:
  001584  53aeffe8             subq.l   #$1, -$18(a6)
  001588  202effe8             move.l   -$18(a6), d0
  00158C  5280                 addq.l   #$1, d0
  00158E  4a80                 tst.l    d0
  001590  67000042             beq.w    loc_15D4
  001594  486effb0             pea.l    -$50(a6)
  001598  4ead012a             jsr      $12a(a5)                        ; -> CODE 1 JT33
  00159C  584f                 addq.w   #$4, a7
  00159E  206effdc             movea.l  -$24(a6), a0
  0015A2  4850                 pea.l    (a0)
  0015A4  486effb0             pea.l    -$50(a6)
  0015A8  3f3c0004             move.w   #$4, -(a7)
  0015AC  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  0015AE  206effd8             movea.l  -$28(a6), a0
  0015B2  20aeffb0             move.l   -$50(a6), (a0)
  0015B6  216effb40004         move.l   -$4c(a6), $4(a0)
  0015BC  316effb80008         move.w   -$48(a6), $8(a0)
  0015C2  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0015CA  06ae0000000affdc     addi.l   #$a, -$24(a6)
  0015D2  60b0                 bra.b    loc_1584

loc_15D4:
  0015D4  4efa00fc             jmp      loc_16D2(pc)

loc_15D8:
  0015D8  53aeffe8             subq.l   #$1, -$18(a6)
  0015DC  202effe8             move.l   -$18(a6), d0
  0015E0  5280                 addq.l   #$1, d0
  0015E2  4a80                 tst.l    d0
  0015E4  67000048             beq.w    loc_162E
  0015E8  486effb0             pea.l    -$50(a6)
  0015EC  4ead012a             jsr      $12a(a5)                        ; -> CODE 1 JT33
  0015F0  584f                 addq.w   #$4, a7
  0015F2  206effdc             movea.l  -$24(a6), a0
  0015F6  1010                 move.b   (a0), d0
  0015F8  41eeffba             lea.l    -$46(a6), a0
  0015FC  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  001600  2f08                 move.l   a0, -(a7)
  001602  486effb0             pea.l    -$50(a6)
  001606  3f3c0004             move.w   #$4, -(a7)
  00160A  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  00160C  206effd8             movea.l  -$28(a6), a0
  001610  20aeffb0             move.l   -$50(a6), (a0)
  001614  216effb40004         move.l   -$4c(a6), $4(a0)
  00161A  316effb80008         move.w   -$48(a6), $8(a0)
  001620  06ae0000000affd8     addi.l   #$a, -$28(a6)
  001628  52aeffdc             addq.l   #$1, -$24(a6)
  00162C  60aa                 bra.b    loc_15D8

loc_162E:
  00162E  4efa00a2             jmp      loc_16D2(pc)

loc_1632:
  001632  42aeffe4             clr.l    -$1c(a6)

loc_1636:
  001636  53aeffe8             subq.l   #$1, -$18(a6)
  00163A  202effe8             move.l   -$18(a6), d0
  00163E  5280                 addq.l   #$1, d0
  001640  4a80                 tst.l    d0
  001642  67000048             beq.w    loc_168C
  001646  52aeffe4             addq.l   #$1, -$1c(a6)
  00164A  222effe4             move.l   -$1c(a6), d1
  00164E  5381                 subq.l   #$1, d1
  001650  202effdc             move.l   -$24(a6), d0
  001654  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001658  4a80                 tst.l    d0
  00165A  6710                 beq.b    loc_166C
  00165C  486effb0             pea.l    -$50(a6)
  001660  4ead012a             jsr      $12a(a5)                        ; -> CODE 1 JT33
  001664  584f                 addq.w   #$4, a7
  001666  41eeffb0             lea.l    -$50(a6), a0
  00166A  6004                 bra.b    loc_1670

loc_166C:
  00166C  41fa072c             lea.l    $1d9a(pc), a0

loc_1670:
  001670  226effd8             movea.l  -$28(a6), a1
  001674  2290                 move.l   (a0), (a1)
  001676  236800040004         move.l   $4(a0), $4(a1)
  00167C  336800080008         move.w   $8(a0), $8(a1)
  001682  06ae0000000affd8     addi.l   #$a, -$28(a6)
  00168A  60aa                 bra.b    loc_1636

loc_168C:
  00168C  4efa0044             jmp      loc_16D2(pc)

loc_1690:
  001690  202efff0             move.l   -$10(a6), d0
  001694  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001698  206efff4             movea.l  -$c(a6), a0
  00169C  a02a                 _HUnlock                                 ; trap $A02A
  00169E  700c                 moveq    #$c, d0
  0016A0  6000fdd2             bra.w    loc_1474
  0016A4  4efa002c             jmp      loc_16D2(pc)

loc_16A8:
  0016A8  0c000002             cmpi.b   #$2, d0
  0016AC  6700fe7c             beq.w    loc_152A
  0016B0  0c000003             cmpi.b   #$3, d0
  0016B4  6700fece             beq.w    loc_1584
  0016B8  0c000004             cmpi.b   #$4, d0
  0016BC  6700ff1a             beq.w    loc_15D8
  0016C0  0c00000d             cmpi.b   #$d, d0
  0016C4  6700ff6c             beq.w    loc_1632
  0016C8  0c00000e             cmpi.b   #$e, d0
  0016CC  6700ff64             beq.w    loc_1632
  0016D0  60be                 bra.b    loc_1690

loc_16D2:
  0016D2  42aeffe8             clr.l    -$18(a6)

loc_16D6:
  0016D6  202effe8             move.l   -$18(a6), d0
  0016DA  b0aeffe0             cmp.l    -$20(a6), d0
  0016DE  6c00002a             bge.w    loc_170A
  0016E2  206efff4             movea.l  -$c(a6), a0
  0016E6  2050                 movea.l  (a0), a0
  0016E8  202effe8             move.l   -$18(a6), d0
  0016EC  e588                 lsl.l    #$2, d0
  0016EE  d1c0                 adda.l   d0, a0
  0016F0  226efff0             movea.l  -$10(a6), a1
  0016F4  2251                 movea.l  (a1), a1
  0016F6  202effe8             move.l   -$18(a6), d0
  0016FA  e588                 lsl.l    #$2, d0
  0016FC  d3c0                 adda.l   d0, a1
  0016FE  236800100010         move.l   $10(a0), $10(a1)
  001704  52aeffe8             addq.l   #$1, -$18(a6)
  001708  60cc                 bra.b    loc_16D6

loc_170A:
  00170A  206efff4             movea.l  -$c(a6), a0
  00170E  a02a                 _HUnlock                                 ; trap $A02A
  001710  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001714  2d40ffec             move.l   d0, -$14(a6)
  001718  202efff0             move.l   -$10(a6), d0
  00171C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001720  2d40ffec             move.l   d0, -$14(a6)
  001724  202effec             move.l   -$14(a6), d0
  001728  6000fd4a             bra.w    loc_1474

JT212:
  00172C  4e56ffb0             link.w   a6, #$ffb0
  001730  2d4efffc             move.l   a6, -$4(a6)
  001734  486efff4             pea.l    -$c(a6)
  001738  201f                 move.l   (a7)+, d0
  00173A  4281                 clr.l    d1
  00173C  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001740  2d40ffec             move.l   d0, -$14(a6)
  001744  2e2effec             move.l   -$14(a6), d7
  001748  6700000a             beq.w    loc_1754
  00174C  202effec             move.l   -$14(a6), d0

loc_1750:
  001750  4e5e                 unlk     a6
  001752  4e75                 rts

loc_1754:
  001754  206efff4             movea.l  -$c(a6), a0
  001758  a029                 _HLock                                   ; trap $A029
  00175A  202efff4             move.l   -$c(a6), d0
  00175E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001762  2d40ffe8             move.l   d0, -$18(a6)
  001766  206efff4             movea.l  -$c(a6), a0
  00176A  2050                 movea.l  (a0), a0
  00176C  1028000d             move.b   $d(a0), d0
  001770  0280000000ff         andi.l   #$ff, d0
  001776  2d40ffe0             move.l   d0, -$20(a6)
  00177A  486efff0             pea.l    -$10(a6)
  00177E  201f                 move.l   (a7)+, d0
  001780  4281                 clr.l    d1
  001782  7403                 moveq    #$3, d2
  001784  262effe0             move.l   -$20(a6), d3
  001788  282effe8             move.l   -$18(a6), d4
  00178C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001790  2d40ffec             move.l   d0, -$14(a6)
  001794  2e2effec             move.l   -$14(a6), d7
  001798  6700000e             beq.w    loc_17A8
  00179C  206efff4             movea.l  -$c(a6), a0
  0017A0  a02a                 _HUnlock                                 ; trap $A02A
  0017A2  202effec             move.l   -$14(a6), d0
  0017A6  60a8                 bra.b    loc_1750

loc_17A8:
  0017A8  206efff0             movea.l  -$10(a6), a0
  0017AC  2050                 movea.l  (a0), a0
  0017AE  226efff0             movea.l  -$10(a6), a1
  0017B2  2251                 movea.l  (a1), a1
  0017B4  1029000d             move.b   $d(a1), d0
  0017B8  e508                 lsl.b    #$2, d0
  0017BA  024000ff             andi.w   #$ff, d0
  0017BE  02800000ffff         andi.l   #$ffff, d0
  0017C4  d1c0                 adda.l   d0, a0
  0017C6  d1fc00000010         adda.l   #$10, a0
  0017CC  2d48ffd8             move.l   a0, -$28(a6)
  0017D0  206efff4             movea.l  -$c(a6), a0
  0017D4  2050                 movea.l  (a0), a0
  0017D6  226efff4             movea.l  -$c(a6), a1
  0017DA  2251                 movea.l  (a1), a1
  0017DC  1029000d             move.b   $d(a1), d0
  0017E0  e508                 lsl.b    #$2, d0
  0017E2  024000ff             andi.w   #$ff, d0
  0017E6  02800000ffff         andi.l   #$ffff, d0
  0017EC  d1c0                 adda.l   d0, a0
  0017EE  d1fc00000010         adda.l   #$10, a0
  0017F4  2d48ffdc             move.l   a0, -$24(a6)
  0017F8  206efff4             movea.l  -$c(a6), a0
  0017FC  2050                 movea.l  (a0), a0
  0017FE  1028000c             move.b   $c(a0), d0
  001802  4efa010a             jmp      loc_190E(pc)

loc_1806:
  001806  53aeffe8             subq.l   #$1, -$18(a6)
  00180A  202effe8             move.l   -$18(a6), d0
  00180E  5280                 addq.l   #$1, d0
  001810  4a80                 tst.l    d0
  001812  67000050             beq.w    loc_1864
  001816  206effdc             movea.l  -$24(a6), a0
  00181A  2d7a0588ffb0         move.l   $1da4(pc), -$50(a6)
  001820  2d7a0586ffb4         move.l   $1da8(pc), -$4c(a6)
  001826  3d7a0584ffb8         move.w   $1dac(pc), -$48(a6)
  00182C  2010                 move.l   (a0), d0
  00182E  41eeffba             lea.l    -$46(a6), a0
  001832  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001836  2f08                 move.l   a0, -(a7)
  001838  486effb0             pea.l    -$50(a6)
  00183C  3f3c0006             move.w   #$6, -(a7)
  001840  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  001842  206effd8             movea.l  -$28(a6), a0
  001846  20aeffb0             move.l   -$50(a6), (a0)
  00184A  216effb40004         move.l   -$4c(a6), $4(a0)
  001850  316effb80008         move.w   -$48(a6), $8(a0)
  001856  06ae0000000affd8     addi.l   #$a, -$28(a6)
  00185E  58aeffdc             addq.l   #$4, -$24(a6)
  001862  60a2                 bra.b    loc_1806

loc_1864:
  001864  4efa00cc             jmp      loc_1932(pc)

loc_1868:
  001868  53aeffe8             subq.l   #$1, -$18(a6)
  00186C  202effe8             move.l   -$18(a6), d0
  001870  5280                 addq.l   #$1, d0
  001872  4a80                 tst.l    d0
  001874  6700004a             beq.w    loc_18C0
  001878  206effdc             movea.l  -$24(a6), a0
  00187C  2d7a0526ffb0         move.l   $1da4(pc), -$50(a6)
  001882  2d7a0524ffb4         move.l   $1da8(pc), -$4c(a6)
  001888  3d7a0522ffb8         move.w   $1dac(pc), -$48(a6)
  00188E  4850                 pea.l    (a0)
  001890  486effb0             pea.l    -$50(a6)
  001894  3f3c0006             move.w   #$6, -(a7)
  001898  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  00189A  206effd8             movea.l  -$28(a6), a0
  00189E  20aeffb0             move.l   -$50(a6), (a0)
  0018A2  216effb40004         move.l   -$4c(a6), $4(a0)
  0018A8  316effb80008         move.w   -$48(a6), $8(a0)
  0018AE  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0018B6  06ae0000000affdc     addi.l   #$a, -$24(a6)
  0018BE  60a8                 bra.b    loc_1868

loc_18C0:
  0018C0  4efa0070             jmp      loc_1932(pc)

loc_18C4:
  0018C4  53aeffe8             subq.l   #$1, -$18(a6)
  0018C8  202effe8             move.l   -$18(a6), d0
  0018CC  5280                 addq.l   #$1, d0
  0018CE  4a80                 tst.l    d0
  0018D0  67000020             beq.w    loc_18F2
  0018D4  206effd8             movea.l  -$28(a6), a0
  0018D8  20ba04ca             move.l   $1da4(pc), (a0)
  0018DC  217a04ca0004         move.l   $1da8(pc), $4(a0)
  0018E2  317a04c80008         move.w   $1dac(pc), $8(a0)
  0018E8  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0018F0  60d2                 bra.b    loc_18C4

loc_18F2:
  0018F2  4efa003e             jmp      loc_1932(pc)

loc_18F6:
  0018F6  202efff0             move.l   -$10(a6), d0
  0018FA  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0018FE  206efff4             movea.l  -$c(a6), a0
  001902  a02a                 _HUnlock                                 ; trap $A02A
  001904  700c                 moveq    #$c, d0
  001906  6000fe48             bra.w    loc_1750
  00190A  4efa0026             jmp      loc_1932(pc)

loc_190E:
  00190E  024000ff             andi.w   #$ff, d0
  001912  0640fffe             addi.w   #$fffe, d0
  001916  6700feee             beq.w    loc_1806
  00191A  5340                 subq.w   #$1, d0
  00191C  6700ff4a             beq.w    loc_1868
  001920  5340                 subq.w   #$1, d0
  001922  67a0                 beq.b    loc_18C4
  001924  5140                 subq.w   #$8, d0
  001926  679c                 beq.b    loc_18C4
  001928  5340                 subq.w   #$1, d0
  00192A  6798                 beq.b    loc_18C4
  00192C  5340                 subq.w   #$1, d0
  00192E  6794                 beq.b    loc_18C4
  001930  60c4                 bra.b    loc_18F6

loc_1932:
  001932  42aeffe8             clr.l    -$18(a6)

loc_1936:
  001936  202effe8             move.l   -$18(a6), d0
  00193A  b0aeffe0             cmp.l    -$20(a6), d0
  00193E  6c00002a             bge.w    loc_196A
  001942  206efff4             movea.l  -$c(a6), a0
  001946  2050                 movea.l  (a0), a0
  001948  202effe8             move.l   -$18(a6), d0
  00194C  e588                 lsl.l    #$2, d0
  00194E  d1c0                 adda.l   d0, a0
  001950  226efff0             movea.l  -$10(a6), a1
  001954  2251                 movea.l  (a1), a1
  001956  202effe8             move.l   -$18(a6), d0
  00195A  e588                 lsl.l    #$2, d0
  00195C  d3c0                 adda.l   d0, a1
  00195E  236800100010         move.l   $10(a0), $10(a1)
  001964  52aeffe8             addq.l   #$1, -$18(a6)
  001968  60cc                 bra.b    loc_1936

loc_196A:
  00196A  206efff4             movea.l  -$c(a6), a0
  00196E  a02a                 _HUnlock                                 ; trap $A02A
  001970  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001974  2d40ffec             move.l   d0, -$14(a6)
  001978  202efff0             move.l   -$10(a6), d0
  00197C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001980  2d40ffec             move.l   d0, -$14(a6)
  001984  202effec             move.l   -$14(a6), d0
  001988  6000fdc6             bra.w    loc_1750

JT208:
  00198C  4e56ff9e             link.w   a6, #$ff9e
  001990  2d4efffc             move.l   a6, -$4(a6)
  001994  486efff4             pea.l    -$c(a6)
  001998  201f                 move.l   (a7)+, d0
  00199A  4281                 clr.l    d1
  00199C  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0019A0  2d40ffec             move.l   d0, -$14(a6)
  0019A4  2e2effec             move.l   -$14(a6), d7
  0019A8  6700000a             beq.w    loc_19B4
  0019AC  202effec             move.l   -$14(a6), d0

loc_19B0:
  0019B0  4e5e                 unlk     a6
  0019B2  4e75                 rts

loc_19B4:
  0019B4  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  0019BA  486efff0             pea.l    -$10(a6)
  0019BE  201f                 move.l   (a7)+, d0
  0019C0  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0019C4  2d40ffec             move.l   d0, -$14(a6)
  0019C8  2e2effec             move.l   -$14(a6), d7
  0019CC  67000008             beq.w    loc_19D6
  0019D0  202effec             move.l   -$14(a6), d0
  0019D4  60da                 bra.b    loc_19B0

loc_19D6:
  0019D6  486efff0             pea.l    -$10(a6)
  0019DA  201f                 move.l   (a7)+, d0
  0019DC  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  0019E0  2d40ffec             move.l   d0, -$14(a6)
  0019E4  2e2effec             move.l   -$14(a6), d7
  0019E8  67000008             beq.w    loc_19F2
  0019EC  202effec             move.l   -$14(a6), d0
  0019F0  60be                 bra.b    loc_19B0

loc_19F2:
  0019F2  202efff0             move.l   -$10(a6), d0
  0019F6  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0019FA  2d40ffe8             move.l   d0, -$18(a6)
  0019FE  206efff0             movea.l  -$10(a6), a0
  001A02  a029                 _HLock                                   ; trap $A029
  001A04  206efff0             movea.l  -$10(a6), a0
  001A08  2050                 movea.l  (a0), a0
  001A0A  226efff0             movea.l  -$10(a6), a1
  001A0E  2251                 movea.l  (a1), a1
  001A10  1029000d             move.b   $d(a1), d0
  001A14  e508                 lsl.b    #$2, d0
  001A16  024000ff             andi.w   #$ff, d0
  001A1A  02800000ffff         andi.l   #$ffff, d0
  001A20  d1c0                 adda.l   d0, a0
  001A22  d1fc00000010         adda.l   #$10, a0
  001A28  2d48ffdc             move.l   a0, -$24(a6)
  001A2C  41edf130             lea.l    -$ed0(a5), a0
  001A30  302df12e             move.w   -$ed2(a5), d0
  001A34  c1fc019a             muls.w   #$19a, d0
  001A38  d1c0                 adda.l   d0, a0
  001A3A  2d68013effd4         move.l   $13e(a0), -$2c(a6)

loc_1A40:
  001A40  53aeffe8             subq.l   #$1, -$18(a6)
  001A44  202effe8             move.l   -$18(a6), d0
  001A48  5280                 addq.l   #$1, d0
  001A4A  4a80                 tst.l    d0
  001A4C  67000076             beq.w    loc_1AC4
  001A50  206effdc             movea.l  -$24(a6), a0
  001A54  2d50ffd0             move.l   (a0), -$30(a6)
  001A58  2e2effd0             move.l   -$30(a6), d7
  001A5C  6c000010             bge.w    loc_1A6E
  001A60  202efff0             move.l   -$10(a6), d0
  001A64  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001A68  700c                 moveq    #$c, d0
  001A6A  6000ff44             bra.w    loc_19B0

loc_1A6E:
  001A6E  2e2effd0             move.l   -$30(a6), d7
  001A72  67000048             beq.w    loc_1ABC
  001A76  486effc6             pea.l    -$3a(a6)
  001A7A  41edf130             lea.l    -$ed0(a5), a0
  001A7E  302df12e             move.w   -$ed2(a5), d0
  001A82  c1fc019a             muls.w   #$19a, d0
  001A86  d1c0                 adda.l   d0, a0
  001A88  d1fc00000154         adda.l   #$154, a0
  001A8E  2008                 move.l   a0, d0
  001A90  4ead0152             jsr      $152(a5)                        ; -> CODE 1 JT38
  001A94  584f                 addq.w   #$4, a7
  001A96  41eeffc6             lea.l    -$3a(a6), a0
  001A9A  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  001A9E  2d40ffd8             move.l   d0, -$28(a6)
  001AA2  202effd8             move.l   -$28(a6), d0
  001AA6  5380                 subq.l   #$1, d0
  001AA8  222effd0             move.l   -$30(a6), d1
  001AAC  c141                 exg.l    d0, d1
  001AAE  4ead015a             jsr      $15a(a5)                        ; -> CODE 1 LDIVS (JT42)
  001AB2  d0aeffd4             add.l    -$2c(a6), d0
  001AB6  206effdc             movea.l  -$24(a6), a0
  001ABA  2080                 move.l   d0, (a0)

loc_1ABC:
  001ABC  58aeffdc             addq.l   #$4, -$24(a6)
  001AC0  6000ff7e             bra.w    loc_1A40

loc_1AC4:
  001AC4  206efff0             movea.l  -$10(a6), a0
  001AC8  a02a                 _HUnlock                                 ; trap $A02A
  001ACA  486efff4             pea.l    -$c(a6)
  001ACE  201f                 move.l   (a7)+, d0
  001AD0  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001AD4  2d40ffec             move.l   d0, -$14(a6)
  001AD8  202efff0             move.l   -$10(a6), d0
  001ADC  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001AE0  2d40ffec             move.l   d0, -$14(a6)
  001AE4  202effec             move.l   -$14(a6), d0
  001AE8  6000fec6             bra.w    loc_19B0

JT202:
  001AEC  4e56ffa6             link.w   a6, #$ffa6
  001AF0  2d4efffc             move.l   a6, -$4(a6)
  001AF4  486efff4             pea.l    -$c(a6)
  001AF8  201f                 move.l   (a7)+, d0
  001AFA  4281                 clr.l    d1
  001AFC  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001B00  2d40ffec             move.l   d0, -$14(a6)
  001B04  2e2effec             move.l   -$14(a6), d7
  001B08  6700000a             beq.w    loc_1B14
  001B0C  202effec             move.l   -$14(a6), d0

loc_1B10:
  001B10  4e5e                 unlk     a6
  001B12  4e75                 rts

loc_1B14:
  001B14  206efff4             movea.l  -$c(a6), a0
  001B18  a029                 _HLock                                   ; trap $A029
  001B1A  202efff4             move.l   -$c(a6), d0
  001B1E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001B22  2d40ffe8             move.l   d0, -$18(a6)
  001B26  206efff4             movea.l  -$c(a6), a0
  001B2A  2050                 movea.l  (a0), a0
  001B2C  226efff4             movea.l  -$c(a6), a1
  001B30  2251                 movea.l  (a1), a1
  001B32  1029000d             move.b   $d(a1), d0
  001B36  e508                 lsl.b    #$2, d0
  001B38  024000ff             andi.w   #$ff, d0
  001B3C  02800000ffff         andi.l   #$ffff, d0
  001B42  d1c0                 adda.l   d0, a0
  001B44  d1fc00000010         adda.l   #$10, a0
  001B4A  2d48ffdc             move.l   a0, -$24(a6)
  001B4E  206efff4             movea.l  -$c(a6), a0
  001B52  2050                 movea.l  (a0), a0
  001B54  1028000d             move.b   $d(a0), d0
  001B58  0280000000ff         andi.l   #$ff, d0
  001B5E  2d40ffe0             move.l   d0, -$20(a6)
  001B62  206efff4             movea.l  -$c(a6), a0
  001B66  2050                 movea.l  (a0), a0
  001B68  1028000c             move.b   $c(a0), d0
  001B6C  4efa01a4             jmp      loc_1D12(pc)

loc_1B70:
  001B70  486efff0             pea.l    -$10(a6)
  001B74  201f                 move.l   (a7)+, d0
  001B76  4281                 clr.l    d1
  001B78  7402                 moveq    #$2, d2
  001B7A  262effe0             move.l   -$20(a6), d3
  001B7E  282effe8             move.l   -$18(a6), d4
  001B82  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001B86  2d40ffec             move.l   d0, -$14(a6)
  001B8A  2e2effec             move.l   -$14(a6), d7
  001B8E  67000010             beq.w    loc_1BA0
  001B92  206efff4             movea.l  -$c(a6), a0
  001B96  a02a                 _HUnlock                                 ; trap $A02A
  001B98  202effec             move.l   -$14(a6), d0
  001B9C  6000ff72             bra.w    loc_1B10

loc_1BA0:
  001BA0  206efff0             movea.l  -$10(a6), a0
  001BA4  2050                 movea.l  (a0), a0
  001BA6  226efff0             movea.l  -$10(a6), a1
  001BAA  2251                 movea.l  (a1), a1
  001BAC  1029000d             move.b   $d(a1), d0
  001BB0  e508                 lsl.b    #$2, d0
  001BB2  024000ff             andi.w   #$ff, d0
  001BB6  02800000ffff         andi.l   #$ffff, d0
  001BBC  d1c0                 adda.l   d0, a0
  001BBE  d1fc00000010         adda.l   #$10, a0
  001BC4  2d48ffd8             move.l   a0, -$28(a6)

loc_1BC8:
  001BC8  53aeffe8             subq.l   #$1, -$18(a6)
  001BCC  202effe8             move.l   -$18(a6), d0
  001BD0  5280                 addq.l   #$1, d0
  001BD2  4a80                 tst.l    d0
  001BD4  67000046             beq.w    loc_1C1C
  001BD8  206effdc             movea.l  -$24(a6), a0
  001BDC  2d50ffe4             move.l   (a0), -$1c(a6)
  001BE0  2e2effe4             move.l   -$1c(a6), d7
  001BE4  6f000010             ble.w    loc_1BF6
  001BE8  206effd8             movea.l  -$28(a6), a0
  001BEC  20bc00000001         move.l   #$1, (a0)
  001BF2  4efa001e             jmp      loc_1C12(pc)

loc_1BF6:
  001BF6  2e2effe4             move.l   -$1c(a6), d7
  001BFA  6600000c             bne.w    loc_1C08
  001BFE  206effd8             movea.l  -$28(a6), a0
  001C02  4290                 clr.l    (a0)
  001C04  4efa000c             jmp      loc_1C12(pc)

loc_1C08:
  001C08  206effd8             movea.l  -$28(a6), a0
  001C0C  20bcffffffff         move.l   #$ffffffff, (a0)

loc_1C12:
  001C12  58aeffd8             addq.l   #$4, -$28(a6)
  001C16  58aeffdc             addq.l   #$4, -$24(a6)
  001C1A  60ac                 bra.b    loc_1BC8

loc_1C1C:
  001C1C  4efa0118             jmp      loc_1D36(pc)

loc_1C20:
  001C20  486efff0             pea.l    -$10(a6)
  001C24  201f                 move.l   (a7)+, d0
  001C26  4281                 clr.l    d1
  001C28  7402                 moveq    #$2, d2
  001C2A  262effe0             move.l   -$20(a6), d3
  001C2E  282effe8             move.l   -$18(a6), d4
  001C32  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001C36  2d40ffec             move.l   d0, -$14(a6)
  001C3A  2e2effec             move.l   -$14(a6), d7
  001C3E  67000010             beq.w    loc_1C50
  001C42  206efff4             movea.l  -$c(a6), a0
  001C46  a02a                 _HUnlock                                 ; trap $A02A
  001C48  202effec             move.l   -$14(a6), d0
  001C4C  6000fec2             bra.w    loc_1B10

loc_1C50:
  001C50  206efff0             movea.l  -$10(a6), a0
  001C54  2050                 movea.l  (a0), a0
  001C56  226efff0             movea.l  -$10(a6), a1
  001C5A  2251                 movea.l  (a1), a1
  001C5C  1029000d             move.b   $d(a1), d0
  001C60  e508                 lsl.b    #$2, d0
  001C62  024000ff             andi.w   #$ff, d0
  001C66  02800000ffff         andi.l   #$ffff, d0
  001C6C  d1c0                 adda.l   d0, a0
  001C6E  d1fc00000010         adda.l   #$10, a0
  001C74  2d48ffd8             move.l   a0, -$28(a6)

loc_1C78:
  001C78  53aeffe8             subq.l   #$1, -$18(a6)
  001C7C  202effe8             move.l   -$18(a6), d0
  001C80  5280                 addq.l   #$1, d0
  001C82  4a80                 tst.l    d0
  001C84  6700006c             beq.w    loc_1CF2
  001C88  206effdc             movea.l  -$24(a6), a0
  001C8C  2d50ffce             move.l   (a0), -$32(a6)
  001C90  2d680004ffd2         move.l   $4(a0), -$2e(a6)
  001C96  3d680008ffd6         move.w   $8(a0), -$2a(a6)
  001C9C  41eeffce             lea.l    -$32(a6), a0
  001CA0  4ead00a2             jsr      $a2(a5)                         ; -> CODE 1 _X2B (JT16)
  001CA4  6600000c             bne.w    loc_1CB2
  001CA8  206effd8             movea.l  -$28(a6), a0
  001CAC  4290                 clr.l    (a0)
  001CAE  4efa0034             jmp      loc_1CE4(pc)

loc_1CB2:
  001CB2  4280                 clr.l    d0
  001CB4  41eeffa6             lea.l    -$5a(a6), a0
  001CB8  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001CBC  2f08                 move.l   a0, -(a7)
  001CBE  486effce             pea.l    -$32(a6)
  001CC2  3f3c000a             move.w   #$a, -(a7)
  001CC6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001CC8  64000010             bcc.w    loc_1CDA
  001CCC  206effd8             movea.l  -$28(a6), a0
  001CD0  20bcffffffff         move.l   #$ffffffff, (a0)
  001CD6  4efa000c             jmp      loc_1CE4(pc)

loc_1CDA:
  001CDA  206effd8             movea.l  -$28(a6), a0
  001CDE  20bc00000001         move.l   #$1, (a0)

loc_1CE4:
  001CE4  58aeffd8             addq.l   #$4, -$28(a6)
  001CE8  06ae0000000affdc     addi.l   #$a, -$24(a6)
  001CF0  6086                 bra.b    loc_1C78

loc_1CF2:
  001CF2  4efa0042             jmp      loc_1D36(pc)

loc_1CF6:
  001CF6  206efff4             movea.l  -$c(a6), a0
  001CFA  a02a                 _HUnlock                                 ; trap $A02A
  001CFC  4280                 clr.l    d0
  001CFE  6000fe10             bra.w    loc_1B10

loc_1D02:
  001D02  206efff4             movea.l  -$c(a6), a0
  001D06  a02a                 _HUnlock                                 ; trap $A02A
  001D08  700c                 moveq    #$c, d0
  001D0A  6000fe04             bra.w    loc_1B10
  001D0E  4efa0026             jmp      loc_1D36(pc)

loc_1D12:
  001D12  024000ff             andi.w   #$ff, d0
  001D16  0640fffe             addi.w   #$fffe, d0
  001D1A  6700fe54             beq.w    loc_1B70
  001D1E  5340                 subq.w   #$1, d0
  001D20  6700fefe             beq.w    loc_1C20
  001D24  5340                 subq.w   #$1, d0
  001D26  67ce                 beq.b    loc_1CF6
  001D28  5140                 subq.w   #$8, d0
  001D2A  67ca                 beq.b    loc_1CF6
  001D2C  5340                 subq.w   #$1, d0
  001D2E  67c6                 beq.b    loc_1CF6
  001D30  5340                 subq.w   #$1, d0
  001D32  67c2                 beq.b    loc_1CF6
  001D34  60cc                 bra.b    loc_1D02

loc_1D36:
  001D36  42aeffe8             clr.l    -$18(a6)

loc_1D3A:
  001D3A  202effe8             move.l   -$18(a6), d0
  001D3E  b0aeffe0             cmp.l    -$20(a6), d0
  001D42  6c00002a             bge.w    loc_1D6E
  001D46  206efff4             movea.l  -$c(a6), a0
  001D4A  2050                 movea.l  (a0), a0
  001D4C  202effe8             move.l   -$18(a6), d0
  001D50  e588                 lsl.l    #$2, d0
  001D52  d1c0                 adda.l   d0, a0
  001D54  226efff0             movea.l  -$10(a6), a1
  001D58  2251                 movea.l  (a1), a1
  001D5A  202effe8             move.l   -$18(a6), d0
  001D5E  e588                 lsl.l    #$2, d0
  001D60  d3c0                 adda.l   d0, a1
  001D62  236800100010         move.l   $10(a0), $10(a1)
  001D68  52aeffe8             addq.l   #$1, -$18(a6)
  001D6C  60cc                 bra.b    loc_1D3A

loc_1D6E:
  001D6E  206efff4             movea.l  -$c(a6), a0
  001D72  a02a                 _HUnlock                                 ; trap $A02A
  001D74  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001D78  2d40ffec             move.l   d0, -$14(a6)
  001D7C  202efff0             move.l   -$10(a6), d0
  001D80  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001D84  2d40ffec             move.l   d0, -$14(a6)
  001D88  202effec             move.l   -$14(a6), d0
  001D8C  6000fd82             bra.w    loc_1B10
  001D90  401b                 negx.b   (a3)+
  001D92  e467                 asr.w    d2, d7
  001D94  e000                 asr.b    #$8, d0
  001D96  00000000             ori.b    #$0, d0
  001D9A  00000000             ori.b    #$0, d0
  001D9E  00000000             ori.b    #$0, d0
  001DA2  00003fff             ori.b    #$ff, d0
  001DA6  8000                 or.b     d0, d0
  001DA8  00000000             ori.b    #$0, d0
  001DAC  0000                 ori.b    #$aa, d0
