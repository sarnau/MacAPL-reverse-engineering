; CODE 26  (2276 bytes; first jump-table entry at A5+$0970, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT299:
  000000  4e56fef4             link.w   a6, #$fef4
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ff48             move.l   d0, -$b8(a6)
  000018  2e2eff48             move.l   -$b8(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202eff48             move.l   -$b8(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  486efff0             pea.l    -$10(a6)
  00002C  201f                 move.l   (a7)+, d0
  00002E  7201                 moveq    #$1, d1
  000030  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000034  2d40ff48             move.l   d0, -$b8(a6)
  000038  2e2eff48             move.l   -$b8(a6), d7
  00003C  67000008             beq.w    loc_0046
  000040  202eff48             move.l   -$b8(a6), d0
  000044  60de                 bra.b    loc_0024

loc_0046:
  000046  206efff4             movea.l  -$c(a6), a0
  00004A  2050                 movea.l  (a0), a0
  00004C  1028000d             move.b   $d(a0), d0
  000050  0280000000ff         andi.l   #$ff, d0
  000056  2d40ff44             move.l   d0, -$bc(a6)
  00005A  206efff0             movea.l  -$10(a6), a0
  00005E  2050                 movea.l  (a0), a0
  000060  1028000d             move.b   $d(a0), d0
  000064  0280000000ff         andi.l   #$ff, d0
  00006A  2d40ff40             move.l   d0, -$c0(a6)
  00006E  0cae00000001ff44     cmpi.l   #$1, -$bc(a6)
  000076  6e08                 bgt.b    loc_0080
  000078  0cae00000001ff40     cmpi.l   #$1, -$c0(a6)

loc_0080:
  000080  6e000036             bgt.w    loc_00B8
  000084  202dedae             move.l   -$1252(a5), d0
  000088  e088                 lsr.l    #$8, d0
  00008A  4ead032a             jsr      $32a(a5)                        ; -> CODE 8 JT97
  00008E  2d40ff48             move.l   d0, -$b8(a6)
  000092  2e2eff48             move.l   -$b8(a6), d7
  000096  67000008             beq.w    loc_00A0
  00009A  202eff48             move.l   -$b8(a6), d0
  00009E  6084                 bra.b    loc_0024

loc_00A0:
  0000A0  02ad000000ffedae     andi.l   #$ff, -$1252(a5)
  0000A8  4ead0962             jsr      $962(a5)                        ; -> CODE 25 JT296
  0000AC  2d40ff48             move.l   d0, -$b8(a6)
  0000B0  202eff48             move.l   -$b8(a6), d0
  0000B4  6000ff6e             bra.w    loc_0024

loc_00B8:
  0000B8  2e2eff44             move.l   -$bc(a6), d7
  0000BC  6704                 beq.b    loc_00C2
  0000BE  2e2eff40             move.l   -$c0(a6), d7

loc_00C2:
  0000C2  66000008             bne.w    loc_00CC
  0000C6  7011                 moveq    #$11, d0
  0000C8  6000ff5a             bra.w    loc_0024

loc_00CC:
  0000CC  0cae00000002ff44     cmpi.l   #$2, -$bc(a6)
  0000D4  6e08                 bgt.b    loc_00DE
  0000D6  0cae00000002ff40     cmpi.l   #$2, -$c0(a6)

loc_00DE:
  0000DE  6f000008             ble.w    loc_00E8
  0000E2  7011                 moveq    #$11, d0
  0000E4  6000ff3e             bra.w    loc_0024

loc_00E8:
  0000E8  206efff4             movea.l  -$c(a6), a0
  0000EC  2050                 movea.l  (a0), a0
  0000EE  202eff44             move.l   -$bc(a6), d0
  0000F2  5380                 subq.l   #$1, d0
  0000F4  e588                 lsl.l    #$2, d0
  0000F6  d1c0                 adda.l   d0, a0
  0000F8  226efff0             movea.l  -$10(a6), a1
  0000FC  2251                 movea.l  (a1), a1
  0000FE  20280010             move.l   $10(a0), d0
  000102  b0a90010             cmp.l    $10(a1), d0
  000106  67000008             beq.w    loc_0110
  00010A  7009                 moveq    #$9, d0
  00010C  6000ff16             bra.w    loc_0024

loc_0110:
  000110  206efff4             movea.l  -$c(a6), a0
  000114  2050                 movea.l  (a0), a0
  000116  1028000c             move.b   $c(a0), d0
  00011A  0280000000ff         andi.l   #$ff, d0
  000120  2d40ff90             move.l   d0, -$70(a6)
  000124  206efff0             movea.l  -$10(a6), a0
  000128  2050                 movea.l  (a0), a0
  00012A  1028000c             move.b   $c(a0), d0
  00012E  0280000000ff         andi.l   #$ff, d0
  000134  2d40ffa0             move.l   d0, -$60(a6)
  000138  262dedae             move.l   -$1252(a5), d3
  00013C  e08b                 lsr.l    #$8, d3
  00013E  486eff80             pea.l    -$80(a6)
  000142  201f                 move.l   (a7)+, d0
  000144  486eff1c             pea.l    -$e4(a6)
  000148  221f                 move.l   (a7)+, d1
  00014A  486eff3c             pea.l    -$c4(a6)
  00014E  241f                 move.l   (a7)+, d2
  000150  4ead033a             jsr      $33a(a5)                        ; -> CODE 8 JT99
  000154  2d40ff48             move.l   d0, -$b8(a6)
  000158  2e2eff48             move.l   -$b8(a6), d7
  00015C  6700000a             beq.w    loc_0168
  000160  202eff48             move.l   -$b8(a6), d0
  000164  6000febe             bra.w    loc_0024

loc_0168:
  000168  2d6eff80ffd4         move.l   -$80(a6), -$2c(a6)
  00016E  2d6eff80ffc4         move.l   -$80(a6), -$3c(a6)
  000174  262dedae             move.l   -$1252(a5), d3
  000178  0283000000ff         andi.l   #$ff, d3
  00017E  486effb4             pea.l    -$4c(a6)
  000182  201f                 move.l   (a7)+, d0
  000184  486eff20             pea.l    -$e0(a6)
  000188  221f                 move.l   (a7)+, d1
  00018A  486eff3c             pea.l    -$c4(a6)
  00018E  241f                 move.l   (a7)+, d2
  000190  4ead033a             jsr      $33a(a5)                        ; -> CODE 8 JT99
  000194  2d40ff48             move.l   d0, -$b8(a6)
  000198  2e2eff48             move.l   -$b8(a6), d7
  00019C  6700000a             beq.w    loc_01A8
  0001A0  202eff48             move.l   -$b8(a6), d0
  0001A4  6000fe7e             bra.w    loc_0024

loc_01A8:
  0001A8  2d6effb4ffc4         move.l   -$4c(a6), -$3c(a6)
  0001AE  262dedae             move.l   -$1252(a5), d3
  0001B2  0283000000ff         andi.l   #$ff, d3
  0001B8  486effb4             pea.l    -$4c(a6)
  0001BC  201f                 move.l   (a7)+, d0
  0001BE  486eff20             pea.l    -$e0(a6)
  0001C2  221f                 move.l   (a7)+, d1
  0001C4  486eff3c             pea.l    -$c4(a6)
  0001C8  241f                 move.l   (a7)+, d2
  0001CA  4ead033a             jsr      $33a(a5)                        ; -> CODE 8 JT99
  0001CE  2d40ff48             move.l   d0, -$b8(a6)
  0001D2  2e2eff48             move.l   -$b8(a6), d7
  0001D6  6700000a             beq.w    loc_01E2
  0001DA  202eff48             move.l   -$b8(a6), d0
  0001DE  6000fe44             bra.w    loc_0024

loc_01E2:
  0001E2  202eff44             move.l   -$bc(a6), d0
  0001E6  5380                 subq.l   #$1, d0
  0001E8  222eff40             move.l   -$c0(a6), d1
  0001EC  5381                 subq.l   #$1, d1
  0001EE  d081                 add.l    d1, d0
  0001F0  2d40ff30             move.l   d0, -$d0(a6)
  0001F4  2d7c00000001ff2c     move.l   #$1, -$d4(a6)
  0001FC  42aeff3c             clr.l    -$c4(a6)

loc_0200:
  000200  202eff44             move.l   -$bc(a6), d0
  000204  5380                 subq.l   #$1, d0
  000206  b0aeff3c             cmp.l    -$c4(a6), d0
  00020A  6f00002c             ble.w    loc_0238
  00020E  206efff4             movea.l  -$c(a6), a0
  000212  2050                 movea.l  (a0), a0
  000214  202eff3c             move.l   -$c4(a6), d0
  000218  e588                 lsl.l    #$2, d0
  00021A  d1c0                 adda.l   d0, a0
  00021C  2b680010edcc         move.l   $10(a0), -$1234(a5)
  000222  20280010             move.l   $10(a0), d0
  000226  222eff2c             move.l   -$d4(a6), d1
  00022A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00022E  2d41ff2c             move.l   d1, -$d4(a6)
  000232  52aeff3c             addq.l   #$1, -$c4(a6)
  000236  60c8                 bra.b    loc_0200

loc_0238:
  000238  0cae00000001ff44     cmpi.l   #$1, -$bc(a6)
  000240  6600000e             bne.w    loc_0250
  000244  2d7c00000001ff24     move.l   #$1, -$dc(a6)
  00024C  4efa0008             jmp      loc_0256(pc)

loc_0250:
  000250  2d6eff2cff24         move.l   -$d4(a6), -$dc(a6)

loc_0256:
  000256  2d7c00000001ff3c     move.l   #$1, -$c4(a6)

loc_025E:
  00025E  202eff3c             move.l   -$c4(a6), d0
  000262  b0aeff40             cmp.l    -$c0(a6), d0
  000266  6c00002c             bge.w    loc_0294
  00026A  206efff0             movea.l  -$10(a6), a0
  00026E  2050                 movea.l  (a0), a0
  000270  202eff3c             move.l   -$c4(a6), d0
  000274  e588                 lsl.l    #$2, d0
  000276  d1c0                 adda.l   d0, a0
  000278  2b680010edcc         move.l   $10(a0), -$1234(a5)
  00027E  20280010             move.l   $10(a0), d0
  000282  222eff2c             move.l   -$d4(a6), d1
  000286  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00028A  2d41ff2c             move.l   d1, -$d4(a6)
  00028E  52aeff3c             addq.l   #$1, -$c4(a6)
  000292  60ca                 bra.b    loc_025E

loc_0294:
  000294  0cae00000001ff40     cmpi.l   #$1, -$c0(a6)
  00029C  6600000a             bne.w    loc_02A8
  0002A0  2b7c00000001edcc     move.l   #$1, -$1234(a5)

loc_02A8:
  0002A8  486effec             pea.l    -$14(a6)
  0002AC  201f                 move.l   (a7)+, d0
  0002AE  4281                 clr.l    d1
  0002B0  242effb4             move.l   -$4c(a6), d2
  0002B4  262eff30             move.l   -$d0(a6), d3
  0002B8  282eff2c             move.l   -$d4(a6), d4
  0002BC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0002C0  2d40ff48             move.l   d0, -$b8(a6)
  0002C4  2e2eff48             move.l   -$b8(a6), d7
  0002C8  6700000a             beq.w    loc_02D4
  0002CC  202eff48             move.l   -$b8(a6), d0
  0002D0  6000fd52             bra.w    loc_0024

loc_02D4:
  0002D4  42aeff38             clr.l    -$c8(a6)
  0002D8  42aeff3c             clr.l    -$c4(a6)

loc_02DC:
  0002DC  202eff44             move.l   -$bc(a6), d0
  0002E0  5380                 subq.l   #$1, d0
  0002E2  b0aeff3c             cmp.l    -$c4(a6), d0
  0002E6  6f00002e             ble.w    loc_0316
  0002EA  206efff4             movea.l  -$c(a6), a0
  0002EE  2050                 movea.l  (a0), a0
  0002F0  202eff3c             move.l   -$c4(a6), d0
  0002F4  e588                 lsl.l    #$2, d0
  0002F6  d1c0                 adda.l   d0, a0
  0002F8  226effec             movea.l  -$14(a6), a1
  0002FC  2251                 movea.l  (a1), a1
  0002FE  202eff38             move.l   -$c8(a6), d0
  000302  e588                 lsl.l    #$2, d0
  000304  d3c0                 adda.l   d0, a1
  000306  236800100010         move.l   $10(a0), $10(a1)
  00030C  52aeff3c             addq.l   #$1, -$c4(a6)
  000310  52aeff38             addq.l   #$1, -$c8(a6)
  000314  60c6                 bra.b    loc_02DC

loc_0316:
  000316  2d7c00000001ff3c     move.l   #$1, -$c4(a6)

loc_031E:
  00031E  202eff3c             move.l   -$c4(a6), d0
  000322  b0aeff40             cmp.l    -$c0(a6), d0
  000326  6c00002e             bge.w    loc_0356
  00032A  206efff0             movea.l  -$10(a6), a0
  00032E  2050                 movea.l  (a0), a0
  000330  202eff3c             move.l   -$c4(a6), d0
  000334  e588                 lsl.l    #$2, d0
  000336  d1c0                 adda.l   d0, a0
  000338  226effec             movea.l  -$14(a6), a1
  00033C  2251                 movea.l  (a1), a1
  00033E  202eff38             move.l   -$c8(a6), d0
  000342  e588                 lsl.l    #$2, d0
  000344  d3c0                 adda.l   d0, a1
  000346  236800100010         move.l   $10(a0), $10(a1)
  00034C  52aeff3c             addq.l   #$1, -$c4(a6)
  000350  52aeff38             addq.l   #$1, -$c8(a6)
  000354  60c8                 bra.b    loc_031E

loc_0356:
  000356  42aeffe8             clr.l    -$18(a6)
  00035A  2d6dedccff3c         move.l   -$1234(a5), -$c4(a6)
  000360  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  000368  486effe8             pea.l    -$18(a6)
  00036C  201f                 move.l   (a7)+, d0
  00036E  4281                 clr.l    d1
  000370  242eff80             move.l   -$80(a6), d2
  000374  4283                 clr.l    d3
  000376  7801                 moveq    #$1, d4
  000378  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00037C  2d40ff48             move.l   d0, -$b8(a6)
  000380  2e2eff48             move.l   -$b8(a6), d7
  000384  67000006             beq.w    loc_038C
  000388  4efa0226             jmp      loc_05B0(pc)

loc_038C:
  00038C  2b6eff3cedcc         move.l   -$c4(a6), -$1234(a5)
  000392  206efff4             movea.l  -$c(a6), a0
  000396  a029                 _HLock                                   ; trap $A029
  000398  206efff0             movea.l  -$10(a6), a0
  00039C  a029                 _HLock                                   ; trap $A029
  00039E  206effec             movea.l  -$14(a6), a0
  0003A2  a029                 _HLock                                   ; trap $A029
  0003A4  206effe8             movea.l  -$18(a6), a0
  0003A8  a029                 _HLock                                   ; trap $A029
  0003AA  206efff4             movea.l  -$c(a6), a0
  0003AE  2050                 movea.l  (a0), a0
  0003B0  226efff4             movea.l  -$c(a6), a1
  0003B4  2251                 movea.l  (a1), a1
  0003B6  1029000d             move.b   $d(a1), d0
  0003BA  e508                 lsl.b    #$2, d0
  0003BC  024000ff             andi.w   #$ff, d0
  0003C0  02800000ffff         andi.l   #$ffff, d0
  0003C6  d1c0                 adda.l   d0, a0
  0003C8  d1fc00000010         adda.l   #$10, a0
  0003CE  2d48ff94             move.l   a0, -$6c(a6)
  0003D2  206efff0             movea.l  -$10(a6), a0
  0003D6  2050                 movea.l  (a0), a0
  0003D8  226efff0             movea.l  -$10(a6), a1
  0003DC  2251                 movea.l  (a1), a1
  0003DE  1029000d             move.b   $d(a1), d0
  0003E2  e508                 lsl.b    #$2, d0
  0003E4  024000ff             andi.w   #$ff, d0
  0003E8  02800000ffff         andi.l   #$ffff, d0
  0003EE  d1c0                 adda.l   d0, a0
  0003F0  d1fc00000010         adda.l   #$10, a0
  0003F6  2d48ffa4             move.l   a0, -$5c(a6)
  0003FA  206effe8             movea.l  -$18(a6), a0
  0003FE  2050                 movea.l  (a0), a0
  000400  226effe8             movea.l  -$18(a6), a1
  000404  2251                 movea.l  (a1), a1
  000406  1029000d             move.b   $d(a1), d0
  00040A  e508                 lsl.b    #$2, d0
  00040C  024000ff             andi.w   #$ff, d0
  000410  02800000ffff         andi.l   #$ffff, d0
  000416  d1c0                 adda.l   d0, a0
  000418  d1fc00000010         adda.l   #$10, a0
  00041E  2d48ff84             move.l   a0, -$7c(a6)
  000422  2d7c00000001ffb0     move.l   #$1, -$50(a6)
  00042A  42aeff88             clr.l    -$78(a6)
  00042E  42aeffa8             clr.l    -$58(a6)
  000432  42aeff98             clr.l    -$68(a6)
  000436  206effec             movea.l  -$14(a6), a0
  00043A  2050                 movea.l  (a0), a0
  00043C  226effec             movea.l  -$14(a6), a1
  000440  2251                 movea.l  (a1), a1
  000442  1029000d             move.b   $d(a1), d0
  000446  e508                 lsl.b    #$2, d0
  000448  024000ff             andi.w   #$ff, d0
  00044C  02800000ffff         andi.l   #$ffff, d0
  000452  d1c0                 adda.l   d0, a0
  000454  d1fc00000010         adda.l   #$10, a0
  00045A  2d48ffc8             move.l   a0, -$38(a6)
  00045E  2d6eff84ffd8         move.l   -$7c(a6), -$28(a6)
  000464  2d6effc8ffb8         move.l   -$38(a6), -$48(a6)
  00046A  2d7c00000001ffe4     move.l   #$1, -$1c(a6)
  000472  42aeffbc             clr.l    -$44(a6)
  000476  42aeffdc             clr.l    -$24(a6)
  00047A  42aeffcc             clr.l    -$34(a6)
  00047E  2d6eff84ff60         move.l   -$7c(a6), -$a0(a6)
  000484  2d6effc8ff50         move.l   -$38(a6), -$b0(a6)
  00048A  2d7c00000001ff7c     move.l   #$1, -$84(a6)
  000492  42aeff54             clr.l    -$ac(a6)
  000496  42aeff64             clr.l    -$9c(a6)
  00049A  2d6eff80ff5c         move.l   -$80(a6), -$a4(a6)
  0004A0  2d6effc4ff4c         move.l   -$3c(a6), -$b4(a6)
  0004A6  206efff4             movea.l  -$c(a6), a0
  0004AA  2050                 movea.l  (a0), a0
  0004AC  202eff44             move.l   -$bc(a6), d0
  0004B0  5380                 subq.l   #$1, d0
  0004B2  e588                 lsl.l    #$2, d0
  0004B4  d1c0                 adda.l   d0, a0
  0004B6  2d680010ff28         move.l   $10(a0), -$d8(a6)
  0004BC  42aeff34             clr.l    -$cc(a6)

loc_04C0:
  0004C0  202eff34             move.l   -$cc(a6), d0
  0004C4  b0aeff24             cmp.l    -$dc(a6), d0
  0004C8  6c0000cc             bge.w    loc_0596
  0004CC  42aeff38             clr.l    -$c8(a6)

loc_04D0:
  0004D0  202eff38             move.l   -$c8(a6), d0
  0004D4  b0adedcc             cmp.l    -$1234(a5), d0
  0004D8  6c0000a4             bge.w    loc_057E
  0004DC  42aeff3c             clr.l    -$c4(a6)

loc_04E0:
  0004E0  202eff3c             move.l   -$c4(a6), d0
  0004E4  b0aeff28             cmp.l    -$d8(a6), d0
  0004E8  6c000066             bge.w    loc_0550
  0004EC  486eff80             pea.l    -$80(a6)
  0004F0  201f                 move.l   (a7)+, d0
  0004F2  206eff1c             movea.l  -$e4(a6), a0
  0004F6  4e90                 jsr      (a0)
  0004F8  2d40ff48             move.l   d0, -$b8(a6)
  0004FC  2e2eff48             move.l   -$b8(a6), d7
  000500  67000006             beq.w    loc_0508
  000504  4efa00aa             jmp      loc_05B0(pc)

loc_0508:
  000508  2e2eff3c             move.l   -$c4(a6), d7
  00050C  66000014             bne.w    loc_0522
  000510  486eff4c             pea.l    -$b4(a6)
  000514  201f                 move.l   (a7)+, d0
  000516  4ead096a             jsr      $96a(a5)                        ; -> CODE 25 JT297
  00051A  2d40ff48             move.l   d0, -$b8(a6)
  00051E  4efa0012             jmp      loc_0532(pc)

loc_0522:
  000522  486effb4             pea.l    -$4c(a6)
  000526  201f                 move.l   (a7)+, d0
  000528  206eff20             movea.l  -$e0(a6), a0
  00052C  4e90                 jsr      (a0)
  00052E  2d40ff48             move.l   d0, -$b8(a6)

loc_0532:
  000532  2e2eff48             move.l   -$b8(a6), d7
  000536  67000006             beq.w    loc_053E
  00053A  4efa0074             jmp      loc_05B0(pc)

loc_053E:
  00053E  52aeff98             addq.l   #$1, -$68(a6)
  000542  202dedcc             move.l   -$1234(a5), d0
  000546  d1aeffa8             add.l    d0, -$58(a6)
  00054A  52aeff3c             addq.l   #$1, -$c4(a6)
  00054E  6090                 bra.b    loc_04E0

loc_0550:
  000550  202eff28             move.l   -$d8(a6), d0
  000554  91aeff98             sub.l    d0, -$68(a6)
  000558  202eff28             move.l   -$d8(a6), d0
  00055C  222dedcc             move.l   -$1234(a5), d1
  000560  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000564  5381                 subq.l   #$1, d1
  000566  93aeffa8             sub.l    d1, -$58(a6)
  00056A  52aeff54             addq.l   #$1, -$ac(a6)
  00056E  52aeffcc             addq.l   #$1, -$34(a6)
  000572  52aeffbc             addq.l   #$1, -$44(a6)
  000576  52aeff38             addq.l   #$1, -$c8(a6)
  00057A  6000ff54             bra.w    loc_04D0

loc_057E:
  00057E  202eff28             move.l   -$d8(a6), d0
  000582  d1aeff98             add.l    d0, -$68(a6)
  000586  202dedcc             move.l   -$1234(a5), d0
  00058A  91aeffa8             sub.l    d0, -$58(a6)
  00058E  52aeff34             addq.l   #$1, -$cc(a6)
  000592  6000ff2c             bra.w    loc_04C0

loc_0596:
  000596  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00059A  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00059E  202effec             move.l   -$14(a6), d0
  0005A2  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0005A6  2d40ff48             move.l   d0, -$b8(a6)
  0005AA  206effec             movea.l  -$14(a6), a0
  0005AE  a02a                 _HUnlock                                 ; trap $A02A

loc_05B0:
  0005B0  206efff4             movea.l  -$c(a6), a0
  0005B4  a02a                 _HUnlock                                 ; trap $A02A
  0005B6  206efff0             movea.l  -$10(a6), a0
  0005BA  a02a                 _HUnlock                                 ; trap $A02A
  0005BC  2e2effe8             move.l   -$18(a6), d7
  0005C0  6700000a             beq.w    loc_05CC
  0005C4  202effe8             move.l   -$18(a6), d0
  0005C8  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_05CC:
  0005CC  2e2eff48             move.l   -$b8(a6), d7
  0005D0  6700000a             beq.w    loc_05DC
  0005D4  202effec             move.l   -$14(a6), d0
  0005D8  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_05DC:
  0005DC  202eff48             move.l   -$b8(a6), d0
  0005E0  6000fa42             bra.w    loc_0024

JT298:
  0005E4  4e56ff74             link.w   a6, #$ff74
  0005E8  2d4efffc             move.l   a6, -$4(a6)
  0005EC  486efff4             pea.l    -$c(a6)
  0005F0  201f                 move.l   (a7)+, d0
  0005F2  4281                 clr.l    d1
  0005F4  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0005F8  2d40ffb4             move.l   d0, -$4c(a6)
  0005FC  2e2effb4             move.l   -$4c(a6), d7
  000600  6700000a             beq.w    loc_060C
  000604  202effb4             move.l   -$4c(a6), d0

loc_0608:
  000608  4e5e                 unlk     a6
  00060A  4e75                 rts

loc_060C:
  00060C  486efff0             pea.l    -$10(a6)
  000610  201f                 move.l   (a7)+, d0
  000612  7201                 moveq    #$1, d1
  000614  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000618  2d40ffb4             move.l   d0, -$4c(a6)
  00061C  2e2effb4             move.l   -$4c(a6), d7
  000620  67000008             beq.w    loc_062A
  000624  202effb4             move.l   -$4c(a6), d0
  000628  60de                 bra.b    loc_0608

loc_062A:
  00062A  206efff4             movea.l  -$c(a6), a0
  00062E  2050                 movea.l  (a0), a0
  000630  1028000c             move.b   $c(a0), d0
  000634  0280000000ff         andi.l   #$ff, d0
  00063A  2d40ffc8             move.l   d0, -$38(a6)
  00063E  206efff0             movea.l  -$10(a6), a0
  000642  2050                 movea.l  (a0), a0
  000644  1028000c             move.b   $c(a0), d0
  000648  0280000000ff         andi.l   #$ff, d0
  00064E  2d40ffd8             move.l   d0, -$28(a6)
  000652  262dedae             move.l   -$1252(a5), d3
  000656  e08b                 lsr.l    #$8, d3
  000658  486effb8             pea.l    -$48(a6)
  00065C  201f                 move.l   (a7)+, d0
  00065E  486eff9c             pea.l    -$64(a6)
  000662  221f                 move.l   (a7)+, d1
  000664  486effa0             pea.l    -$60(a6)
  000668  241f                 move.l   (a7)+, d2
  00066A  4ead033a             jsr      $33a(a5)                        ; -> CODE 8 JT99
  00066E  2d40ffb4             move.l   d0, -$4c(a6)
  000672  2e2effb4             move.l   -$4c(a6), d7
  000676  67000008             beq.w    loc_0680
  00067A  202effb4             move.l   -$4c(a6), d0
  00067E  6088                 bra.b    loc_0608

loc_0680:
  000680  202efff4             move.l   -$c(a6), d0
  000684  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000688  2d40ffb0             move.l   d0, -$50(a6)
  00068C  202efff0             move.l   -$10(a6), d0
  000690  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000694  2d40ffac             move.l   d0, -$54(a6)
  000698  206efff4             movea.l  -$c(a6), a0
  00069C  2050                 movea.l  (a0), a0
  00069E  1028000d             move.b   $d(a0), d0
  0006A2  0280000000ff         andi.l   #$ff, d0
  0006A8  2d40ffa8             move.l   d0, -$58(a6)
  0006AC  206efff0             movea.l  -$10(a6), a0
  0006B0  2050                 movea.l  (a0), a0
  0006B2  1028000d             move.b   $d(a0), d0
  0006B6  0280000000ff         andi.l   #$ff, d0
  0006BC  2d40ffa4             move.l   d0, -$5c(a6)
  0006C0  2e2effa4             move.l   -$5c(a6), d7
  0006C4  66000030             bne.w    loc_06F6
  0006C8  2e2effa8             move.l   -$58(a6), d7
  0006CC  6600000e             bne.w    loc_06DC
  0006D0  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  0006D8  4efa0018             jmp      loc_06F2(pc)

loc_06DC:
  0006DC  206efff4             movea.l  -$c(a6), a0
  0006E0  2050                 movea.l  (a0), a0
  0006E2  202effa8             move.l   -$58(a6), d0
  0006E6  5380                 subq.l   #$1, d0
  0006E8  e588                 lsl.l    #$2, d0
  0006EA  d1c0                 adda.l   d0, a0
  0006EC  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_06F2:
  0006F2  4efa0018             jmp      loc_070C(pc)

loc_06F6:
  0006F6  206efff0             movea.l  -$10(a6), a0
  0006FA  2050                 movea.l  (a0), a0
  0006FC  202effa4             move.l   -$5c(a6), d0
  000700  5380                 subq.l   #$1, d0
  000702  e588                 lsl.l    #$2, d0
  000704  d1c0                 adda.l   d0, a0
  000706  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_070C:
  00070C  282effac             move.l   -$54(a6), d4
  000710  202effb0             move.l   -$50(a6), d0
  000714  c941                 exg.l    d4, d1
  000716  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00071A  2001                 move.l   d1, d0
  00071C  2204                 move.l   d4, d1
  00071E  262effa8             move.l   -$58(a6), d3
  000722  d6aeffa4             add.l    -$5c(a6), d3
  000726  2200                 move.l   d0, d1
  000728  486effec             pea.l    -$14(a6)
  00072C  201f                 move.l   (a7)+, d0
  00072E  2401                 move.l   d1, d2
  000730  4281                 clr.l    d1
  000732  2802                 move.l   d2, d4
  000734  242effb8             move.l   -$48(a6), d2
  000738  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00073C  2d40ffb4             move.l   d0, -$4c(a6)
  000740  2e2effb4             move.l   -$4c(a6), d7
  000744  6700000a             beq.w    loc_0750
  000748  202effb4             move.l   -$4c(a6), d0
  00074C  6000feba             bra.w    loc_0608

loc_0750:
  000750  42aeffa0             clr.l    -$60(a6)

loc_0754:
  000754  202effa0             move.l   -$60(a6), d0
  000758  b0aeffa8             cmp.l    -$58(a6), d0
  00075C  6c00002a             bge.w    loc_0788
  000760  206efff4             movea.l  -$c(a6), a0
  000764  2050                 movea.l  (a0), a0
  000766  202effa0             move.l   -$60(a6), d0
  00076A  e588                 lsl.l    #$2, d0
  00076C  d1c0                 adda.l   d0, a0
  00076E  226effec             movea.l  -$14(a6), a1
  000772  2251                 movea.l  (a1), a1
  000774  202effa0             move.l   -$60(a6), d0
  000778  e588                 lsl.l    #$2, d0
  00077A  d3c0                 adda.l   d0, a1
  00077C  236800100010         move.l   $10(a0), $10(a1)
  000782  52aeffa0             addq.l   #$1, -$60(a6)
  000786  60cc                 bra.b    loc_0754

loc_0788:
  000788  42aeffa0             clr.l    -$60(a6)

loc_078C:
  00078C  202effa0             move.l   -$60(a6), d0
  000790  b0aeffa4             cmp.l    -$5c(a6), d0
  000794  6c00002e             bge.w    loc_07C4
  000798  206efff0             movea.l  -$10(a6), a0
  00079C  2050                 movea.l  (a0), a0
  00079E  202effa0             move.l   -$60(a6), d0
  0007A2  e588                 lsl.l    #$2, d0
  0007A4  d1c0                 adda.l   d0, a0
  0007A6  226effec             movea.l  -$14(a6), a1
  0007AA  2251                 movea.l  (a1), a1
  0007AC  202effa0             move.l   -$60(a6), d0
  0007B0  d0aeffa8             add.l    -$58(a6), d0
  0007B4  e588                 lsl.l    #$2, d0
  0007B6  d3c0                 adda.l   d0, a1
  0007B8  236800100010         move.l   $10(a0), $10(a1)
  0007BE  52aeffa0             addq.l   #$1, -$60(a6)
  0007C2  60c8                 bra.b    loc_078C

loc_07C4:
  0007C4  206efff4             movea.l  -$c(a6), a0
  0007C8  a029                 _HLock                                   ; trap $A029
  0007CA  206efff0             movea.l  -$10(a6), a0
  0007CE  a029                 _HLock                                   ; trap $A029
  0007D0  206effec             movea.l  -$14(a6), a0
  0007D4  a029                 _HLock                                   ; trap $A029
  0007D6  206efff4             movea.l  -$c(a6), a0
  0007DA  2050                 movea.l  (a0), a0
  0007DC  226efff4             movea.l  -$c(a6), a1
  0007E0  2251                 movea.l  (a1), a1
  0007E2  1029000d             move.b   $d(a1), d0
  0007E6  e508                 lsl.b    #$2, d0
  0007E8  024000ff             andi.w   #$ff, d0
  0007EC  02800000ffff         andi.l   #$ffff, d0
  0007F2  d1c0                 adda.l   d0, a0
  0007F4  d1fc00000010         adda.l   #$10, a0
  0007FA  2d48ffcc             move.l   a0, -$34(a6)
  0007FE  206efff0             movea.l  -$10(a6), a0
  000802  2050                 movea.l  (a0), a0
  000804  226efff0             movea.l  -$10(a6), a1
  000808  2251                 movea.l  (a1), a1
  00080A  1029000d             move.b   $d(a1), d0
  00080E  e508                 lsl.b    #$2, d0
  000810  024000ff             andi.w   #$ff, d0
  000814  02800000ffff         andi.l   #$ffff, d0
  00081A  d1c0                 adda.l   d0, a0
  00081C  d1fc00000010         adda.l   #$10, a0
  000822  2d48ffdc             move.l   a0, -$24(a6)
  000826  206effec             movea.l  -$14(a6), a0
  00082A  2050                 movea.l  (a0), a0
  00082C  226effec             movea.l  -$14(a6), a1
  000830  2251                 movea.l  (a1), a1
  000832  1029000d             move.b   $d(a1), d0
  000836  e508                 lsl.b    #$2, d0
  000838  024000ff             andi.w   #$ff, d0
  00083C  02800000ffff         andi.l   #$ffff, d0
  000842  d1c0                 adda.l   d0, a0
  000844  d1fc00000010         adda.l   #$10, a0
  00084A  2d48ffbc             move.l   a0, -$44(a6)
  00084E  42aeffc0             clr.l    -$40(a6)
  000852  42aeffe0             clr.l    -$20(a6)
  000856  42aeffd0             clr.l    -$30(a6)
  00085A  42aeffd4             clr.l    -$2c(a6)
  00085E  2d7c00000001ffc4     move.l   #$1, -$3c(a6)
  000866  2d7c00000001ffe4     move.l   #$1, -$1c(a6)
  00086E  2d6effacffe8         move.l   -$54(a6), -$18(a6)

loc_0874:
  000874  53aeffb0             subq.l   #$1, -$50(a6)
  000878  202effb0             move.l   -$50(a6), d0
  00087C  5280                 addq.l   #$1, d0
  00087E  4a80                 tst.l    d0
  000880  67000034             beq.w    loc_08B6
  000884  486effb8             pea.l    -$48(a6)
  000888  201f                 move.l   (a7)+, d0
  00088A  206eff9c             movea.l  -$64(a6), a0
  00088E  4e90                 jsr      (a0)
  000890  2d40ffb4             move.l   d0, -$4c(a6)
  000894  2e2effb4             move.l   -$4c(a6), d7
  000898  6700000e             beq.w    loc_08A8
  00089C  202effec             move.l   -$14(a6), d0
  0008A0  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0008A4  4efa002a             jmp      loc_08D0(pc)

loc_08A8:
  0008A8  52aeffd0             addq.l   #$1, -$30(a6)
  0008AC  202effac             move.l   -$54(a6), d0
  0008B0  d1aeffc0             add.l    d0, -$40(a6)
  0008B4  60be                 bra.b    loc_0874

loc_08B6:
  0008B6  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0008BA  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0008BE  202effec             move.l   -$14(a6), d0
  0008C2  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0008C6  2d40ffb4             move.l   d0, -$4c(a6)
  0008CA  206effec             movea.l  -$14(a6), a0
  0008CE  a02a                 _HUnlock                                 ; trap $A02A

loc_08D0:
  0008D0  206efff4             movea.l  -$c(a6), a0
  0008D4  a02a                 _HUnlock                                 ; trap $A02A
  0008D6  206efff0             movea.l  -$10(a6), a0
  0008DA  a02a                 _HUnlock                                 ; trap $A02A
  0008DC  202effb4             move.l   -$4c(a6), d0
  0008E0  6000fd26             bra.w    loc_0608
