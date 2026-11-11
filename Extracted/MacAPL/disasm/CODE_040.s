; CODE 40  (4194 bytes; first jump-table entry at A5+$0A08, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT318:
  000000  4e56ffd0             link.w   a6, #$ffd0
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  70ff                 moveq    #$ff, d0
  00000A  4eba0018             jsr      sub_0024(pc)
  00000E  4e5e                 unlk     a6
  000010  4e75                 rts

JT317:
  000012  4e56ffd0             link.w   a6, #$ffd0
  000016  2d4efffc             move.l   a6, -$4(a6)
  00001A  4280                 clr.l    d0
  00001C  4eba0006             jsr      sub_0024(pc)
  000020  4e5e                 unlk     a6
  000022  4e75                 rts

sub_0024:
  000024  4e56ff78             link.w   a6, #$ff78
  000028  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00002E  42aeffa0             clr.l    -$60(a6)
  000032  486efff0             pea.l    -$10(a6)
  000036  201f                 move.l   (a7)+, d0
  000038  4281                 clr.l    d1
  00003A  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00003E  2d40ffd0             move.l   d0, -$30(a6)
  000042  2e2effd0             move.l   -$30(a6), d7
  000046  6700000a             beq.w    loc_0052
  00004A  202effd0             move.l   -$30(a6), d0

loc_004E:
  00004E  4e5e                 unlk     a6
  000050  4e75                 rts

loc_0052:
  000052  486effec             pea.l    -$14(a6)
  000056  201f                 move.l   (a7)+, d0
  000058  7201                 moveq    #$1, d1
  00005A  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00005E  2d40ffd0             move.l   d0, -$30(a6)
  000062  2e2effd0             move.l   -$30(a6), d7
  000066  67000008             beq.w    loc_0070
  00006A  202effd0             move.l   -$30(a6), d0
  00006E  60de                 bra.b    loc_004E

loc_0070:
  000070  2d6efff0ffe4         move.l   -$10(a6), -$1c(a6)
  000076  2d6effecffe0         move.l   -$14(a6), -$20(a6)
  00007C  42aeffe8             clr.l    -$18(a6)
  000080  206efff0             movea.l  -$10(a6), a0
  000084  2050                 movea.l  (a0), a0
  000086  1028000c             move.b   $c(a0), d0
  00008A  4efa038c             jmp      loc_0418(pc)

loc_008E:
  00008E  206effec             movea.l  -$14(a6), a0
  000092  2050                 movea.l  (a0), a0
  000094  0c280001000c         cmpi.b   #$1, $c(a0)
  00009A  67000006             beq.w    loc_00A2
  00009E  700c                 moveq    #$c, d0
  0000A0  60ac                 bra.b    loc_004E

loc_00A2:
  0000A2  2d7c00000001ffc4     move.l   #$1, -$3c(a6)
  0000AA  2d7c00000001ffc8     move.l   #$1, -$38(a6)
  0000B2  2d7c00000001ffb4     move.l   #$1, -$4c(a6)
  0000BA  4efa038a             jmp      loc_0446(pc)

loc_00BE:
  0000BE  206effec             movea.l  -$14(a6), a0
  0000C2  2050                 movea.l  (a0), a0
  0000C4  1028000c             move.b   $c(a0), d0
  0000C8  4efa00a6             jmp      loc_0170(pc)

loc_00CC:
  0000CC  2d7c00000004ffc4     move.l   #$4, -$3c(a6)
  0000D4  2d7c00000004ffc8     move.l   #$4, -$38(a6)
  0000DC  2d7c00000002ffb4     move.l   #$2, -$4c(a6)
  0000E4  4efa00ae             jmp      loc_0194(pc)

loc_00E8:
  0000E8  2d7c00000004ffc4     move.l   #$4, -$3c(a6)
  0000F0  2d7c00000004ffc8     move.l   #$4, -$38(a6)
  0000F8  486effec             pea.l    -$14(a6)
  0000FC  201f                 move.l   (a7)+, d0
  0000FE  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000102  2d40ffd0             move.l   d0, -$30(a6)
  000106  2d7c00000002ffb4     move.l   #$2, -$4c(a6)
  00010E  4efa0084             jmp      loc_0194(pc)

loc_0112:
  000112  2d7c0000000affc4     move.l   #$a, -$3c(a6)
  00011A  2d7c0000000affc8     move.l   #$a, -$38(a6)
  000122  486efff0             pea.l    -$10(a6)
  000126  201f                 move.l   (a7)+, d0
  000128  4ead05a2             jsr      $5a2(a5)                        ; -> CODE 16 JT176
  00012C  2d40ffd0             move.l   d0, -$30(a6)
  000130  2d7c00000003ffb4     move.l   #$3, -$4c(a6)
  000138  4efa005a             jmp      loc_0194(pc)

loc_013C:
  00013C  2d7c00000004ffc4     move.l   #$4, -$3c(a6)
  000144  2d7c00000004ffc8     move.l   #$4, -$38(a6)
  00014C  486effec             pea.l    -$14(a6)
  000150  201f                 move.l   (a7)+, d0
  000152  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000156  2d40ffd0             move.l   d0, -$30(a6)
  00015A  2d7c00000002ffb4     move.l   #$2, -$4c(a6)
  000162  4efa0030             jmp      loc_0194(pc)

loc_0166:
  000166  700c                 moveq    #$c, d0
  000168  6000fee4             bra.w    loc_004E
  00016C  4efa0026             jmp      loc_0194(pc)

loc_0170:
  000170  0c000002             cmpi.b   #$2, d0
  000174  6700ff56             beq.w    loc_00CC
  000178  0c000003             cmpi.b   #$3, d0
  00017C  6794                 beq.b    loc_0112
  00017E  0c000004             cmpi.b   #$4, d0
  000182  6700ff64             beq.w    loc_00E8
  000186  0c00000d             cmpi.b   #$d, d0
  00018A  67b0                 beq.b    loc_013C
  00018C  0c00000e             cmpi.b   #$e, d0
  000190  67aa                 beq.b    loc_013C
  000192  60d2                 bra.b    loc_0166

loc_0194:
  000194  4efa02b0             jmp      loc_0446(pc)

loc_0198:
  000198  2d7c0000000affc4     move.l   #$a, -$3c(a6)
  0001A0  2d7c0000000affc8     move.l   #$a, -$38(a6)
  0001A8  486effec             pea.l    -$14(a6)
  0001AC  201f                 move.l   (a7)+, d0
  0001AE  4ead05a2             jsr      $5a2(a5)                        ; -> CODE 16 JT176
  0001B2  2d40ffd0             move.l   d0, -$30(a6)
  0001B6  2d7c00000003ffb4     move.l   #$3, -$4c(a6)
  0001BE  4efa0286             jmp      loc_0446(pc)

loc_01C2:
  0001C2  206effec             movea.l  -$14(a6), a0
  0001C6  2050                 movea.l  (a0), a0
  0001C8  1028000c             move.b   $c(a0), d0
  0001CC  4efa00a6             jmp      loc_0274(pc)

loc_01D0:
  0001D0  2d7c00000001ffc4     move.l   #$1, -$3c(a6)
  0001D8  2d7c00000001ffc8     move.l   #$1, -$38(a6)
  0001E0  2d7c00000004ffb4     move.l   #$4, -$4c(a6)
  0001E8  4efa00ae             jmp      loc_0298(pc)

loc_01EC:
  0001EC  2d7c00000004ffc4     move.l   #$4, -$3c(a6)
  0001F4  2d7c00000004ffc8     move.l   #$4, -$38(a6)
  0001FC  486efff0             pea.l    -$10(a6)
  000200  201f                 move.l   (a7)+, d0
  000202  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000206  2d40ffd0             move.l   d0, -$30(a6)
  00020A  2d7c00000002ffb4     move.l   #$2, -$4c(a6)
  000212  4efa0084             jmp      loc_0298(pc)

loc_0216:
  000216  2d7c0000000affc4     move.l   #$a, -$3c(a6)
  00021E  2d7c0000000affc8     move.l   #$a, -$38(a6)
  000226  486efff0             pea.l    -$10(a6)
  00022A  201f                 move.l   (a7)+, d0
  00022C  4ead05a2             jsr      $5a2(a5)                        ; -> CODE 16 JT176
  000230  2d40ffd0             move.l   d0, -$30(a6)
  000234  2d7c00000003ffb4     move.l   #$3, -$4c(a6)
  00023C  4efa005a             jmp      loc_0298(pc)

loc_0240:
  000240  2d7c00000001ffc4     move.l   #$1, -$3c(a6)
  000248  2d7c00000001ffc8     move.l   #$1, -$38(a6)
  000250  486effec             pea.l    -$14(a6)
  000254  201f                 move.l   (a7)+, d0
  000256  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  00025A  2d40ffd0             move.l   d0, -$30(a6)
  00025E  2d7c00000004ffb4     move.l   #$4, -$4c(a6)
  000266  4efa0030             jmp      loc_0298(pc)

loc_026A:
  00026A  700c                 moveq    #$c, d0
  00026C  6000fde0             bra.w    loc_004E
  000270  4efa0026             jmp      loc_0298(pc)

loc_0274:
  000274  0c000002             cmpi.b   #$2, d0
  000278  6700ff72             beq.w    loc_01EC
  00027C  0c000003             cmpi.b   #$3, d0
  000280  6794                 beq.b    loc_0216
  000282  0c000004             cmpi.b   #$4, d0
  000286  6700ff48             beq.w    loc_01D0
  00028A  0c00000d             cmpi.b   #$d, d0
  00028E  67b0                 beq.b    loc_0240
  000290  0c00000e             cmpi.b   #$e, d0
  000294  67aa                 beq.b    loc_0240
  000296  60d2                 bra.b    loc_026A

loc_0298:
  000298  4efa01ac             jmp      loc_0446(pc)

loc_029C:
  00029C  206effec             movea.l  -$14(a6), a0
  0002A0  2050                 movea.l  (a0), a0
  0002A2  1028000c             move.b   $c(a0), d0
  0002A6  4efa0138             jmp      loc_03E0(pc)

loc_02AA:
  0002AA  486effec             pea.l    -$14(a6)
  0002AE  201f                 move.l   (a7)+, d0
  0002B0  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  0002B4  2d40ffd0             move.l   d0, -$30(a6)
  0002B8  2e2effd0             move.l   -$30(a6), d7
  0002BC  67000006             beq.w    loc_02C4
  0002C0  4efa0148             jmp      loc_040A(pc)

loc_02C4:
  0002C4  4efa00a2             jmp      loc_0368(pc)

loc_02C8:
  0002C8  486effec             pea.l    -$14(a6)
  0002CC  201f                 move.l   (a7)+, d0
  0002CE  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  0002D2  2d40ffd0             move.l   d0, -$30(a6)
  0002D6  2e2effd0             move.l   -$30(a6), d7
  0002DA  66000006             bne.w    loc_02E2
  0002DE  4efa0088             jmp      loc_0368(pc)

loc_02E2:
  0002E2  0cae0000000cffd0     cmpi.l   #$c, -$30(a6)
  0002EA  66000028             bne.w    loc_0314
  0002EE  486efff0             pea.l    -$10(a6)
  0002F2  201f                 move.l   (a7)+, d0
  0002F4  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0002F8  2d40ffd0             move.l   d0, -$30(a6)
  0002FC  2d7c00000004ffc4     move.l   #$4, -$3c(a6)
  000304  2d7c00000004ffc8     move.l   #$4, -$38(a6)
  00030C  2d7c00000002ffb4     move.l   #$2, -$4c(a6)

loc_0314:
  000314  4efa00f4             jmp      loc_040A(pc)

loc_0318:
  000318  486effec             pea.l    -$14(a6)
  00031C  201f                 move.l   (a7)+, d0
  00031E  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000322  2d40ffd0             move.l   d0, -$30(a6)
  000326  2e2effd0             move.l   -$30(a6), d7
  00032A  66000006             bne.w    loc_0332
  00032E  4efa0038             jmp      loc_0368(pc)

loc_0332:
  000332  0cae0000000cffd0     cmpi.l   #$c, -$30(a6)
  00033A  66000028             bne.w    loc_0364
  00033E  486efff0             pea.l    -$10(a6)
  000342  201f                 move.l   (a7)+, d0
  000344  4ead05a2             jsr      $5a2(a5)                        ; -> CODE 16 JT176
  000348  2d40ffd0             move.l   d0, -$30(a6)
  00034C  2d7c0000000affc4     move.l   #$a, -$3c(a6)
  000354  2d7c0000000affc8     move.l   #$a, -$38(a6)
  00035C  2d7c00000003ffb4     move.l   #$3, -$4c(a6)

loc_0364:
  000364  4efa00a4             jmp      loc_040A(pc)

loc_0368:
  000368  202efff0             move.l   -$10(a6), d0
  00036C  222effec             move.l   -$14(a6), d1
  000370  242efff4             move.l   -$c(a6), d2
  000374  486effe8             pea.l    -$18(a6)
  000378  261f                 move.l   (a7)+, d3
  00037A  4eba08e0             jsr      sub_0C5C(pc)
  00037E  2d40ffd0             move.l   d0, -$30(a6)
  000382  2e2effd0             move.l   -$30(a6), d7
  000386  66000006             bne.w    loc_038E
  00038A  4efa0870             jmp      loc_0BFC(pc)

loc_038E:
  00038E  2d7c00000001ffc4     move.l   #$1, -$3c(a6)
  000396  2d7c00000001ffc8     move.l   #$1, -$38(a6)
  00039E  486efff0             pea.l    -$10(a6)
  0003A2  201f                 move.l   (a7)+, d0
  0003A4  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  0003A8  2d40ffd0             move.l   d0, -$30(a6)
  0003AC  2e2effd0             move.l   -$30(a6), d7
  0003B0  67000006             beq.w    loc_03B8
  0003B4  4efa0846             jmp      loc_0BFC(pc)

loc_03B8:
  0003B8  486effec             pea.l    -$14(a6)
  0003BC  201f                 move.l   (a7)+, d0
  0003BE  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  0003C2  2d40ffd0             move.l   d0, -$30(a6)
  0003C6  2d7c00000004ffb4     move.l   #$4, -$4c(a6)
  0003CE  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0003D2  4efa0036             jmp      loc_040A(pc)

loc_03D6:
  0003D6  700c                 moveq    #$c, d0
  0003D8  6000fc74             bra.w    loc_004E
  0003DC  4efa002c             jmp      loc_040A(pc)

loc_03E0:
  0003E0  0c000002             cmpi.b   #$2, d0
  0003E4  6700fee2             beq.w    loc_02C8
  0003E8  0c000003             cmpi.b   #$3, d0
  0003EC  6700ff2a             beq.w    loc_0318
  0003F0  0c000004             cmpi.b   #$4, d0
  0003F4  6700feb4             beq.w    loc_02AA
  0003F8  0c00000d             cmpi.b   #$d, d0
  0003FC  6700ff6a             beq.w    loc_0368
  000400  0c00000e             cmpi.b   #$e, d0
  000404  6700ff62             beq.w    loc_0368
  000408  60cc                 bra.b    loc_03D6

loc_040A:
  00040A  4efa003a             jmp      loc_0446(pc)

loc_040E:
  00040E  700c                 moveq    #$c, d0
  000410  6000fc3c             bra.w    loc_004E
  000414  4efa0030             jmp      loc_0446(pc)

loc_0418:
  000418  024000ff             andi.w   #$ff, d0
  00041C  0640ffff             addi.w   #$ffff, d0
  000420  6700fc6c             beq.w    loc_008E
  000424  5340                 subq.w   #$1, d0
  000426  6700fc96             beq.w    loc_00BE
  00042A  5340                 subq.w   #$1, d0
  00042C  6700fd6a             beq.w    loc_0198
  000430  5340                 subq.w   #$1, d0
  000432  6700fd8e             beq.w    loc_01C2
  000436  04400009             subi.w   #$9, d0
  00043A  6700fe60             beq.w    loc_029C
  00043E  5340                 subq.w   #$1, d0
  000440  6700fe5a             beq.w    loc_029C
  000444  60c8                 bra.b    loc_040E

loc_0446:
  000446  2e2effd0             move.l   -$30(a6), d7
  00044A  67000006             beq.w    loc_0452
  00044E  4efa07ac             jmp      loc_0BFC(pc)

loc_0452:
  000452  206efff0             movea.l  -$10(a6), a0
  000456  2050                 movea.l  (a0), a0
  000458  1028000d             move.b   $d(a0), d0
  00045C  0280000000ff         andi.l   #$ff, d0
  000462  2d40ffcc             move.l   d0, -$34(a6)
  000466  2e2effcc             move.l   -$34(a6), d7
  00046A  66000206             bne.w    loc_0672
  00046E  206effec             movea.l  -$14(a6), a0
  000472  2050                 movea.l  (a0), a0
  000474  1e28000d             move.b   $d(a0), d7
  000478  6600006c             bne.w    loc_04E6
  00047C  2d6effc8ffbc         move.l   -$38(a6), -$44(a6)
  000482  2d6effc8ffc0         move.l   -$38(a6), -$40(a6)
  000488  2d7c00000001ffac     move.l   #$1, -$54(a6)
  000490  2d7c00000001ffb8     move.l   #$1, -$48(a6)
  000498  42aefff4             clr.l    -$c(a6)
  00049C  42aeffc4             clr.l    -$3c(a6)
  0004A0  42aeffc8             clr.l    -$38(a6)
  0004A4  2d7c00000002ffb0     move.l   #$2, -$50(a6)
  0004AC  486effe8             pea.l    -$18(a6)
  0004B0  201f                 move.l   (a7)+, d0
  0004B2  4281                 clr.l    d1
  0004B4  242effb4             move.l   -$4c(a6), d2
  0004B8  262effac             move.l   -$54(a6), d3
  0004BC  282effb0             move.l   -$50(a6), d4
  0004C0  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0004C4  2d40ffd0             move.l   d0, -$30(a6)
  0004C8  2e2effd0             move.l   -$30(a6), d7
  0004CC  67000006             beq.w    loc_04D4
  0004D0  4efa072a             jmp      loc_0BFC(pc)

loc_04D4:
  0004D4  206effe8             movea.l  -$18(a6), a0
  0004D8  2050                 movea.l  (a0), a0
  0004DA  217c000000020010     move.l   #$2, $10(a0)
  0004E2  4efa018a             jmp      loc_066E(pc)

loc_04E6:
  0004E6  2e2efff4             move.l   -$c(a6), d7
  0004EA  6c000018             bge.w    loc_0504
  0004EE  206effec             movea.l  -$14(a6), a0
  0004F2  2050                 movea.l  (a0), a0
  0004F4  1028000d             move.b   $d(a0), d0
  0004F8  5300                 subq.b   #$1, d0
  0004FA  0280000000ff         andi.l   #$ff, d0
  000500  2d40fff4             move.l   d0, -$c(a6)

loc_0504:
  000504  2d6effc8ffc0         move.l   -$38(a6), -$40(a6)
  00050A  42aeffc8             clr.l    -$38(a6)
  00050E  206effec             movea.l  -$14(a6), a0
  000512  2050                 movea.l  (a0), a0
  000514  202efff4             move.l   -$c(a6), d0
  000518  e588                 lsl.l    #$2, d0
  00051A  d1c0                 adda.l   d0, a0
  00051C  20280010             move.l   $10(a0), d0
  000520  222effc4             move.l   -$3c(a6), d1
  000524  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000528  2d41ffbc             move.l   d1, -$44(a6)
  00052C  2d6effbcffc4         move.l   -$44(a6), -$3c(a6)
  000532  2d7c00000001ffb0     move.l   #$1, -$50(a6)
  00053A  2d7c00000001ffb8     move.l   #$1, -$48(a6)
  000542  206effec             movea.l  -$14(a6), a0
  000546  2050                 movea.l  (a0), a0
  000548  1028000d             move.b   $d(a0), d0
  00054C  0280000000ff         andi.l   #$ff, d0
  000552  2d40ffac             move.l   d0, -$54(a6)
  000556  42aeffcc             clr.l    -$34(a6)

loc_055A:
  00055A  202effcc             move.l   -$34(a6), d0
  00055E  b0aeffac             cmp.l    -$54(a6), d0
  000562  6c000074             bge.w    loc_05D8
  000566  202effcc             move.l   -$34(a6), d0
  00056A  b0aefff4             cmp.l    -$c(a6), d0
  00056E  67000042             beq.w    loc_05B2
  000572  206effec             movea.l  -$14(a6), a0
  000576  2050                 movea.l  (a0), a0
  000578  202effcc             move.l   -$34(a6), d0
  00057C  e588                 lsl.l    #$2, d0
  00057E  d1c0                 adda.l   d0, a0
  000580  20280010             move.l   $10(a0), d0
  000584  222effb8             move.l   -$48(a6), d1
  000588  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  00058C  2d41ffb8             move.l   d1, -$48(a6)
  000590  206effec             movea.l  -$14(a6), a0
  000594  2050                 movea.l  (a0), a0
  000596  202effcc             move.l   -$34(a6), d0
  00059A  e588                 lsl.l    #$2, d0
  00059C  d1c0                 adda.l   d0, a0
  00059E  20280010             move.l   $10(a0), d0
  0005A2  222effb0             move.l   -$50(a6), d1
  0005A6  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0005AA  2d41ffb0             move.l   d1, -$50(a6)
  0005AE  4efa0022             jmp      loc_05D2(pc)

loc_05B2:
  0005B2  206effec             movea.l  -$14(a6), a0
  0005B6  2050                 movea.l  (a0), a0
  0005B8  202effcc             move.l   -$34(a6), d0
  0005BC  e588                 lsl.l    #$2, d0
  0005BE  d1c0                 adda.l   d0, a0
  0005C0  20280010             move.l   $10(a0), d0
  0005C4  5280                 addq.l   #$1, d0
  0005C6  222effb0             move.l   -$50(a6), d1
  0005CA  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0005CE  2d41ffb0             move.l   d1, -$50(a6)

loc_05D2:
  0005D2  52aeffcc             addq.l   #$1, -$34(a6)
  0005D6  6082                 bra.b    loc_055A

loc_05D8:
  0005D8  486effe8             pea.l    -$18(a6)
  0005DC  201f                 move.l   (a7)+, d0
  0005DE  4281                 clr.l    d1
  0005E0  242effb4             move.l   -$4c(a6), d2
  0005E4  262effac             move.l   -$54(a6), d3
  0005E8  282effb0             move.l   -$50(a6), d4
  0005EC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0005F0  2d40ffd0             move.l   d0, -$30(a6)
  0005F4  2e2effd0             move.l   -$30(a6), d7
  0005F8  67000006             beq.w    loc_0600
  0005FC  4efa05fe             jmp      loc_0BFC(pc)

loc_0600:
  000600  42aeffcc             clr.l    -$34(a6)

loc_0604:
  000604  202effcc             move.l   -$34(a6), d0
  000608  b0aeffac             cmp.l    -$54(a6), d0
  00060C  6c000060             bge.w    loc_066E
  000610  202effcc             move.l   -$34(a6), d0
  000614  b0aefff4             cmp.l    -$c(a6), d0
  000618  67000028             beq.w    loc_0642
  00061C  206effec             movea.l  -$14(a6), a0
  000620  2050                 movea.l  (a0), a0
  000622  202effcc             move.l   -$34(a6), d0
  000626  e588                 lsl.l    #$2, d0
  000628  d1c0                 adda.l   d0, a0
  00062A  226effe8             movea.l  -$18(a6), a1
  00062E  2251                 movea.l  (a1), a1
  000630  202effcc             move.l   -$34(a6), d0
  000634  e588                 lsl.l    #$2, d0
  000636  d3c0                 adda.l   d0, a1
  000638  236800100010         move.l   $10(a0), $10(a1)
  00063E  4efa0028             jmp      loc_0668(pc)

loc_0642:
  000642  206effec             movea.l  -$14(a6), a0
  000646  2050                 movea.l  (a0), a0
  000648  202effcc             move.l   -$34(a6), d0
  00064C  e588                 lsl.l    #$2, d0
  00064E  d1c0                 adda.l   d0, a0
  000650  20280010             move.l   $10(a0), d0
  000654  5280                 addq.l   #$1, d0
  000656  206effe8             movea.l  -$18(a6), a0
  00065A  2050                 movea.l  (a0), a0
  00065C  222effcc             move.l   -$34(a6), d1
  000660  e589                 lsl.l    #$2, d1
  000662  d1c1                 adda.l   d1, a0
  000664  21400010             move.l   d0, $10(a0)

loc_0668:
  000668  52aeffcc             addq.l   #$1, -$34(a6)
  00066C  6096                 bra.b    loc_0604

loc_066E:
  00066E  4efa0496             jmp      loc_0B06(pc)

loc_0672:
  000672  206effec             movea.l  -$14(a6), a0
  000676  2050                 movea.l  (a0), a0
  000678  1e28000d             move.b   $d(a0), d7
  00067C  6600018e             bne.w    loc_080C
  000680  2e2efff4             move.l   -$c(a6), d7
  000684  6c000018             bge.w    loc_069E
  000688  206efff0             movea.l  -$10(a6), a0
  00068C  2050                 movea.l  (a0), a0
  00068E  1028000d             move.b   $d(a0), d0
  000692  5300                 subq.b   #$1, d0
  000694  0280000000ff         andi.l   #$ff, d0
  00069A  2d40fff4             move.l   d0, -$c(a6)

loc_069E:
  00069E  2d6effc4ffbc         move.l   -$3c(a6), -$44(a6)
  0006A4  42aeffc4             clr.l    -$3c(a6)
  0006A8  206efff0             movea.l  -$10(a6), a0
  0006AC  2050                 movea.l  (a0), a0
  0006AE  202efff4             move.l   -$c(a6), d0
  0006B2  e588                 lsl.l    #$2, d0
  0006B4  d1c0                 adda.l   d0, a0
  0006B6  20280010             move.l   $10(a0), d0
  0006BA  222effc8             move.l   -$38(a6), d1
  0006BE  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0006C2  2d41ffc0             move.l   d1, -$40(a6)
  0006C6  2d6effc0ffc8         move.l   -$40(a6), -$38(a6)
  0006CC  2d7c00000001ffb0     move.l   #$1, -$50(a6)
  0006D4  2d7c00000001ffb8     move.l   #$1, -$48(a6)
  0006DC  206efff0             movea.l  -$10(a6), a0
  0006E0  2050                 movea.l  (a0), a0
  0006E2  1028000d             move.b   $d(a0), d0
  0006E6  0280000000ff         andi.l   #$ff, d0
  0006EC  2d40ffac             move.l   d0, -$54(a6)
  0006F0  42aeffcc             clr.l    -$34(a6)

loc_06F4:
  0006F4  202effcc             move.l   -$34(a6), d0
  0006F8  b0aeffac             cmp.l    -$54(a6), d0
  0006FC  6c000074             bge.w    loc_0772
  000700  202effcc             move.l   -$34(a6), d0
  000704  b0aefff4             cmp.l    -$c(a6), d0
  000708  67000042             beq.w    loc_074C
  00070C  206efff0             movea.l  -$10(a6), a0
  000710  2050                 movea.l  (a0), a0
  000712  202effcc             move.l   -$34(a6), d0
  000716  e588                 lsl.l    #$2, d0
  000718  d1c0                 adda.l   d0, a0
  00071A  20280010             move.l   $10(a0), d0
  00071E  222effb8             move.l   -$48(a6), d1
  000722  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000726  2d41ffb8             move.l   d1, -$48(a6)
  00072A  206efff0             movea.l  -$10(a6), a0
  00072E  2050                 movea.l  (a0), a0
  000730  202effcc             move.l   -$34(a6), d0
  000734  e588                 lsl.l    #$2, d0
  000736  d1c0                 adda.l   d0, a0
  000738  20280010             move.l   $10(a0), d0
  00073C  222effb0             move.l   -$50(a6), d1
  000740  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000744  2d41ffb0             move.l   d1, -$50(a6)
  000748  4efa0022             jmp      loc_076C(pc)

loc_074C:
  00074C  206efff0             movea.l  -$10(a6), a0
  000750  2050                 movea.l  (a0), a0
  000752  202effcc             move.l   -$34(a6), d0
  000756  e588                 lsl.l    #$2, d0
  000758  d1c0                 adda.l   d0, a0
  00075A  20280010             move.l   $10(a0), d0
  00075E  5280                 addq.l   #$1, d0
  000760  222effb0             move.l   -$50(a6), d1
  000764  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000768  2d41ffb0             move.l   d1, -$50(a6)

loc_076C:
  00076C  52aeffcc             addq.l   #$1, -$34(a6)
  000770  6082                 bra.b    loc_06F4

loc_0772:
  000772  486effe8             pea.l    -$18(a6)
  000776  201f                 move.l   (a7)+, d0
  000778  4281                 clr.l    d1
  00077A  242effb4             move.l   -$4c(a6), d2
  00077E  262effac             move.l   -$54(a6), d3
  000782  282effb0             move.l   -$50(a6), d4
  000786  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00078A  2d40ffd0             move.l   d0, -$30(a6)
  00078E  2e2effd0             move.l   -$30(a6), d7
  000792  67000006             beq.w    loc_079A
  000796  4efa0464             jmp      loc_0BFC(pc)

loc_079A:
  00079A  42aeffcc             clr.l    -$34(a6)

loc_079E:
  00079E  202effcc             move.l   -$34(a6), d0
  0007A2  b0aeffac             cmp.l    -$54(a6), d0
  0007A6  6c000060             bge.w    loc_0808
  0007AA  202effcc             move.l   -$34(a6), d0
  0007AE  b0aefff4             cmp.l    -$c(a6), d0
  0007B2  67000028             beq.w    loc_07DC
  0007B6  206efff0             movea.l  -$10(a6), a0
  0007BA  2050                 movea.l  (a0), a0
  0007BC  202effcc             move.l   -$34(a6), d0
  0007C0  e588                 lsl.l    #$2, d0
  0007C2  d1c0                 adda.l   d0, a0
  0007C4  226effe8             movea.l  -$18(a6), a1
  0007C8  2251                 movea.l  (a1), a1
  0007CA  202effcc             move.l   -$34(a6), d0
  0007CE  e588                 lsl.l    #$2, d0
  0007D0  d3c0                 adda.l   d0, a1
  0007D2  236800100010         move.l   $10(a0), $10(a1)
  0007D8  4efa0028             jmp      loc_0802(pc)

loc_07DC:
  0007DC  206efff0             movea.l  -$10(a6), a0
  0007E0  2050                 movea.l  (a0), a0
  0007E2  202effcc             move.l   -$34(a6), d0
  0007E6  e588                 lsl.l    #$2, d0
  0007E8  d1c0                 adda.l   d0, a0
  0007EA  20280010             move.l   $10(a0), d0
  0007EE  5280                 addq.l   #$1, d0
  0007F0  206effe8             movea.l  -$18(a6), a0
  0007F4  2050                 movea.l  (a0), a0
  0007F6  222effcc             move.l   -$34(a6), d1
  0007FA  e589                 lsl.l    #$2, d1
  0007FC  d1c1                 adda.l   d1, a0
  0007FE  21400010             move.l   d0, $10(a0)

loc_0802:
  000802  52aeffcc             addq.l   #$1, -$34(a6)
  000806  6096                 bra.b    loc_079E

loc_0808:
  000808  4efa02fc             jmp      loc_0B06(pc)

loc_080C:
  00080C  206efff0             movea.l  -$10(a6), a0
  000810  2050                 movea.l  (a0), a0
  000812  1028000d             move.b   $d(a0), d0
  000816  0280000000ff         andi.l   #$ff, d0
  00081C  206effec             movea.l  -$14(a6), a0
  000820  2050                 movea.l  (a0), a0
  000822  1228000d             move.b   $d(a0), d1
  000826  0281000000ff         andi.l   #$ff, d1
  00082C  9081                 sub.l    d1, d0
  00082E  2d40ffcc             move.l   d0, -$34(a6)
  000832  0caeffffffffffcc     cmpi.l   #$ffffffff, -$34(a6)
  00083A  6d0a                 blt.b    loc_0846
  00083C  0cae00000001ffcc     cmpi.l   #$1, -$34(a6)
  000844  6f06                 ble.b    loc_084C

loc_0846:
  000846  103c0001             move.b   #$1, d0
  00084A  6002                 bra.b    loc_084E

loc_084C:
  00084C  4200                 clr.b    d0

loc_084E:
  00084E  4a00                 tst.b    d0
  000850  6700000e             beq.w    loc_0860
  000854  2d7c00000008ffd0     move.l   #$8, -$30(a6)
  00085C  4efa039e             jmp      loc_0BFC(pc)

loc_0860:
  000860  206effec             movea.l  -$14(a6), a0
  000864  2050                 movea.l  (a0), a0
  000866  2e2effcc             move.l   -$34(a6), d7
  00086A  6f06                 ble.b    loc_0872
  00086C  103c0001             move.b   #$1, d0
  000870  6002                 bra.b    loc_0874

loc_0872:
  000872  4200                 clr.b    d0

loc_0874:
  000874  1228000d             move.b   $d(a0), d1
  000878  d200                 add.b    d0, d1
  00087A  0281000000ff         andi.l   #$ff, d1
  000880  2d41ffac             move.l   d1, -$54(a6)
  000884  2e2efff4             move.l   -$c(a6), d7
  000888  6c00000c             bge.w    loc_0896
  00088C  202effac             move.l   -$54(a6), d0
  000890  5380                 subq.l   #$1, d0
  000892  2d40fff4             move.l   d0, -$c(a6)

loc_0896:
  000896  202effec             move.l   -$14(a6), d0
  00089A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00089E  2f00                 move.l   d0, -(a7)
  0008A0  202efff0             move.l   -$10(a6), d0
  0008A4  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0008A8  221f                 move.l   (a7)+, d1
  0008AA  d081                 add.l    d1, d0
  0008AC  2d40ffb0             move.l   d0, -$50(a6)
  0008B0  486effe8             pea.l    -$18(a6)
  0008B4  201f                 move.l   (a7)+, d0
  0008B6  4281                 clr.l    d1
  0008B8  242effb4             move.l   -$4c(a6), d2
  0008BC  262effac             move.l   -$54(a6), d3
  0008C0  282effb0             move.l   -$50(a6), d4
  0008C4  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0008C8  2d40ffd0             move.l   d0, -$30(a6)
  0008CC  2e2effd0             move.l   -$30(a6), d7
  0008D0  67000006             beq.w    loc_08D8
  0008D4  4efa0326             jmp      loc_0BFC(pc)

loc_08D8:
  0008D8  2d7c00000001ffb8     move.l   #$1, -$48(a6)
  0008E0  42aeffcc             clr.l    -$34(a6)

loc_08E4:
  0008E4  202effcc             move.l   -$34(a6), d0
  0008E8  b0aeffac             cmp.l    -$54(a6), d0
  0008EC  6c00020c             bge.w    loc_0AFA
  0008F0  202effcc             move.l   -$34(a6), d0
  0008F4  b0aefff4             cmp.l    -$c(a6), d0
  0008F8  6700007a             beq.w    loc_0974
  0008FC  206efff0             movea.l  -$10(a6), a0
  000900  2050                 movea.l  (a0), a0
  000902  202effcc             move.l   -$34(a6), d0
  000906  e588                 lsl.l    #$2, d0
  000908  d1c0                 adda.l   d0, a0
  00090A  226effec             movea.l  -$14(a6), a1
  00090E  2251                 movea.l  (a1), a1
  000910  202effcc             move.l   -$34(a6), d0
  000914  e588                 lsl.l    #$2, d0
  000916  d3c0                 adda.l   d0, a1
  000918  20280010             move.l   $10(a0), d0
  00091C  b0a90010             cmp.l    $10(a1), d0
  000920  6700000e             beq.w    loc_0930
  000924  2d7c00000009ffd0     move.l   #$9, -$30(a6)
  00092C  4efa02ce             jmp      loc_0BFC(pc)

loc_0930:
  000930  206efff0             movea.l  -$10(a6), a0
  000934  2050                 movea.l  (a0), a0
  000936  202effcc             move.l   -$34(a6), d0
  00093A  e588                 lsl.l    #$2, d0
  00093C  d1c0                 adda.l   d0, a0
  00093E  226effe8             movea.l  -$18(a6), a1
  000942  2251                 movea.l  (a1), a1
  000944  202effcc             move.l   -$34(a6), d0
  000948  e588                 lsl.l    #$2, d0
  00094A  d3c0                 adda.l   d0, a1
  00094C  236800100010         move.l   $10(a0), $10(a1)
  000952  206efff0             movea.l  -$10(a6), a0
  000956  2050                 movea.l  (a0), a0
  000958  202effcc             move.l   -$34(a6), d0
  00095C  e588                 lsl.l    #$2, d0
  00095E  d1c0                 adda.l   d0, a0
  000960  20280010             move.l   $10(a0), d0
  000964  222effb8             move.l   -$48(a6), d1
  000968  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  00096C  2d41ffb8             move.l   d1, -$48(a6)
  000970  4efa0180             jmp      loc_0AF2(pc)

loc_0974:
  000974  206efff0             movea.l  -$10(a6), a0
  000978  2050                 movea.l  (a0), a0
  00097A  1028000d             move.b   $d(a0), d0
  00097E  0280000000ff         andi.l   #$ff, d0
  000984  2d40ffa8             move.l   d0, -$58(a6)
  000988  206effec             movea.l  -$14(a6), a0
  00098C  2050                 movea.l  (a0), a0
  00098E  1028000d             move.b   $d(a0), d0
  000992  0280000000ff         andi.l   #$ff, d0
  000998  2d40ffa4             move.l   d0, -$5c(a6)
  00099C  202effa8             move.l   -$58(a6), d0
  0009A0  b0aeffa4             cmp.l    -$5c(a6), d0
  0009A4  6f000068             ble.w    loc_0A0E
  0009A8  0cae00000001ffa4     cmpi.l   #$1, -$5c(a6)
  0009B0  6700000e             beq.w    loc_09C0
  0009B4  2d7c00000011ffd0     move.l   #$11, -$30(a6)
  0009BC  4efa023e             jmp      loc_0BFC(pc)

loc_09C0:
  0009C0  206efff0             movea.l  -$10(a6), a0
  0009C4  2050                 movea.l  (a0), a0
  0009C6  202effcc             move.l   -$34(a6), d0
  0009CA  e588                 lsl.l    #$2, d0
  0009CC  d1c0                 adda.l   d0, a0
  0009CE  20280010             move.l   $10(a0), d0
  0009D2  5280                 addq.l   #$1, d0
  0009D4  206effe8             movea.l  -$18(a6), a0
  0009D8  2050                 movea.l  (a0), a0
  0009DA  222effcc             move.l   -$34(a6), d1
  0009DE  e589                 lsl.l    #$2, d1
  0009E0  d1c1                 adda.l   d1, a0
  0009E2  21400010             move.l   d0, $10(a0)
  0009E6  206efff0             movea.l  -$10(a6), a0
  0009EA  2050                 movea.l  (a0), a0
  0009EC  202effcc             move.l   -$34(a6), d0
  0009F0  e588                 lsl.l    #$2, d0
  0009F2  d1c0                 adda.l   d0, a0
  0009F4  20280010             move.l   $10(a0), d0
  0009F8  222effc8             move.l   -$38(a6), d1
  0009FC  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000A00  2d41ffc0             move.l   d1, -$40(a6)
  000A04  2d6effc4ffbc         move.l   -$3c(a6), -$44(a6)
  000A0A  4efa00e6             jmp      loc_0AF2(pc)

loc_0A0E:
  000A0E  202effa8             move.l   -$58(a6), d0
  000A12  b0aeffa4             cmp.l    -$5c(a6), d0
  000A16  6c000068             bge.w    loc_0A80
  000A1A  0cae00000001ffa8     cmpi.l   #$1, -$58(a6)
  000A22  6700000e             beq.w    loc_0A32
  000A26  2d7c00000011ffd0     move.l   #$11, -$30(a6)
  000A2E  4efa01cc             jmp      loc_0BFC(pc)

loc_0A32:
  000A32  206effec             movea.l  -$14(a6), a0
  000A36  2050                 movea.l  (a0), a0
  000A38  202effcc             move.l   -$34(a6), d0
  000A3C  e588                 lsl.l    #$2, d0
  000A3E  d1c0                 adda.l   d0, a0
  000A40  20280010             move.l   $10(a0), d0
  000A44  5280                 addq.l   #$1, d0
  000A46  206effe8             movea.l  -$18(a6), a0
  000A4A  2050                 movea.l  (a0), a0
  000A4C  222effcc             move.l   -$34(a6), d1
  000A50  e589                 lsl.l    #$2, d1
  000A52  d1c1                 adda.l   d1, a0
  000A54  21400010             move.l   d0, $10(a0)
  000A58  206effec             movea.l  -$14(a6), a0
  000A5C  2050                 movea.l  (a0), a0
  000A5E  202effcc             move.l   -$34(a6), d0
  000A62  e588                 lsl.l    #$2, d0
  000A64  d1c0                 adda.l   d0, a0
  000A66  20280010             move.l   $10(a0), d0
  000A6A  222effc4             move.l   -$3c(a6), d1
  000A6E  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000A72  2d41ffbc             move.l   d1, -$44(a6)
  000A76  2d6effc8ffc0         move.l   -$38(a6), -$40(a6)
  000A7C  4efa0074             jmp      loc_0AF2(pc)

loc_0A80:
  000A80  206efff0             movea.l  -$10(a6), a0
  000A84  2050                 movea.l  (a0), a0
  000A86  202effcc             move.l   -$34(a6), d0
  000A8A  e588                 lsl.l    #$2, d0
  000A8C  d1c0                 adda.l   d0, a0
  000A8E  226effec             movea.l  -$14(a6), a1
  000A92  2251                 movea.l  (a1), a1
  000A94  202effcc             move.l   -$34(a6), d0
  000A98  e588                 lsl.l    #$2, d0
  000A9A  d3c0                 adda.l   d0, a1
  000A9C  20280010             move.l   $10(a0), d0
  000AA0  d0a90010             add.l    $10(a1), d0
  000AA4  206effe8             movea.l  -$18(a6), a0
  000AA8  2050                 movea.l  (a0), a0
  000AAA  222effcc             move.l   -$34(a6), d1
  000AAE  e589                 lsl.l    #$2, d1
  000AB0  d1c1                 adda.l   d1, a0
  000AB2  21400010             move.l   d0, $10(a0)
  000AB6  206efff0             movea.l  -$10(a6), a0
  000ABA  2050                 movea.l  (a0), a0
  000ABC  202effcc             move.l   -$34(a6), d0
  000AC0  e588                 lsl.l    #$2, d0
  000AC2  d1c0                 adda.l   d0, a0
  000AC4  20280010             move.l   $10(a0), d0
  000AC8  222effc8             move.l   -$38(a6), d1
  000ACC  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000AD0  2d41ffc0             move.l   d1, -$40(a6)
  000AD4  206effec             movea.l  -$14(a6), a0
  000AD8  2050                 movea.l  (a0), a0
  000ADA  202effcc             move.l   -$34(a6), d0
  000ADE  e588                 lsl.l    #$2, d0
  000AE0  d1c0                 adda.l   d0, a0
  000AE2  20280010             move.l   $10(a0), d0
  000AE6  222effc4             move.l   -$3c(a6), d1
  000AEA  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000AEE  2d41ffbc             move.l   d1, -$44(a6)

loc_0AF2:
  000AF2  52aeffcc             addq.l   #$1, -$34(a6)
  000AF6  6000fdec             bra.w    loc_08E4

loc_0AFA:
  000AFA  2d6effc0ffc8         move.l   -$40(a6), -$38(a6)
  000B00  2d6effbcffc4         move.l   -$44(a6), -$3c(a6)

loc_0B06:
  000B06  2e2effd0             move.l   -$30(a6), d7
  000B0A  67000006             beq.w    loc_0B12
  000B0E  4efa00ec             jmp      loc_0BFC(pc)

loc_0B12:
  000B12  206efff0             movea.l  -$10(a6), a0
  000B16  a029                 _HLock                                   ; trap $A029
  000B18  206effec             movea.l  -$14(a6), a0
  000B1C  a029                 _HLock                                   ; trap $A029
  000B1E  206effe8             movea.l  -$18(a6), a0
  000B22  a029                 _HLock                                   ; trap $A029
  000B24  206efff0             movea.l  -$10(a6), a0
  000B28  2050                 movea.l  (a0), a0
  000B2A  226efff0             movea.l  -$10(a6), a1
  000B2E  2251                 movea.l  (a1), a1
  000B30  1029000d             move.b   $d(a1), d0
  000B34  e508                 lsl.b    #$2, d0
  000B36  024000ff             andi.w   #$ff, d0
  000B3A  02800000ffff         andi.l   #$ffff, d0
  000B40  d1c0                 adda.l   d0, a0
  000B42  d1fc00000010         adda.l   #$10, a0
  000B48  2d48ffdc             move.l   a0, -$24(a6)
  000B4C  206effec             movea.l  -$14(a6), a0
  000B50  2050                 movea.l  (a0), a0
  000B52  226effec             movea.l  -$14(a6), a1
  000B56  2251                 movea.l  (a1), a1
  000B58  1029000d             move.b   $d(a1), d0
  000B5C  e508                 lsl.b    #$2, d0
  000B5E  024000ff             andi.w   #$ff, d0
  000B62  02800000ffff         andi.l   #$ffff, d0
  000B68  d1c0                 adda.l   d0, a0
  000B6A  d1fc00000010         adda.l   #$10, a0
  000B70  2d48ffd8             move.l   a0, -$28(a6)
  000B74  206effe8             movea.l  -$18(a6), a0
  000B78  2050                 movea.l  (a0), a0
  000B7A  226effe8             movea.l  -$18(a6), a1
  000B7E  2251                 movea.l  (a1), a1
  000B80  1029000d             move.b   $d(a1), d0
  000B84  e508                 lsl.b    #$2, d0
  000B86  024000ff             andi.w   #$ff, d0
  000B8A  02800000ffff         andi.l   #$ffff, d0
  000B90  d1c0                 adda.l   d0, a0
  000B92  d1fc00000010         adda.l   #$10, a0
  000B98  2d48ffd4             move.l   a0, -$2c(a6)

loc_0B9C:
  000B9C  53aeffb8             subq.l   #$1, -$48(a6)
  000BA0  202effb8             move.l   -$48(a6), d0
  000BA4  5280                 addq.l   #$1, d0
  000BA6  4a80                 tst.l    d0
  000BA8  67000040             beq.w    loc_0BEA
  000BAC  206effdc             movea.l  -$24(a6), a0
  000BB0  226effd4             movea.l  -$2c(a6), a1
  000BB4  202effc0             move.l   -$40(a6), d0
  000BB8  a02e                 _BlockMove                               ; trap $A02E
  000BBA  202effc8             move.l   -$38(a6), d0
  000BBE  d1aeffdc             add.l    d0, -$24(a6)
  000BC2  202effc0             move.l   -$40(a6), d0
  000BC6  d1aeffd4             add.l    d0, -$2c(a6)
  000BCA  206effd8             movea.l  -$28(a6), a0
  000BCE  226effd4             movea.l  -$2c(a6), a1
  000BD2  202effbc             move.l   -$44(a6), d0
  000BD6  a02e                 _BlockMove                               ; trap $A02E
  000BD8  202effc4             move.l   -$3c(a6), d0
  000BDC  d1aeffd8             add.l    d0, -$28(a6)
  000BE0  202effbc             move.l   -$44(a6), d0
  000BE4  d1aeffd4             add.l    d0, -$2c(a6)
  000BE8  60b2                 bra.b    loc_0B9C

loc_0BEA:
  000BEA  206efff0             movea.l  -$10(a6), a0
  000BEE  a02a                 _HUnlock                                 ; trap $A02A
  000BF0  206effec             movea.l  -$14(a6), a0
  000BF4  a02a                 _HUnlock                                 ; trap $A02A
  000BF6  206effe8             movea.l  -$18(a6), a0
  000BFA  a02a                 _HUnlock                                 ; trap $A02A

loc_0BFC:
  000BFC  2e2effd0             move.l   -$30(a6), d7
  000C00  6600001a             bne.w    loc_0C1C
  000C04  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000C08  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000C0C  202effe8             move.l   -$18(a6), d0
  000C10  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000C14  2d40ffd0             move.l   d0, -$30(a6)
  000C18  4efa0012             jmp      loc_0C2C(pc)

loc_0C1C:
  000C1C  2e2effe8             move.l   -$18(a6), d7
  000C20  6700000a             beq.w    loc_0C2C
  000C24  202effe8             move.l   -$18(a6), d0
  000C28  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0C2C:
  000C2C  206efff0             movea.l  -$10(a6), a0
  000C30  b1eeffe4             cmpa.l   -$1c(a6), a0
  000C34  6700000a             beq.w    loc_0C40
  000C38  202efff0             move.l   -$10(a6), d0
  000C3C  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0C40:
  000C40  206effec             movea.l  -$14(a6), a0
  000C44  b1eeffe0             cmpa.l   -$20(a6), a0
  000C48  6700000a             beq.w    loc_0C54
  000C4C  202effec             move.l   -$14(a6), d0
  000C50  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0C54:
  000C54  202effd0             move.l   -$30(a6), d0
  000C58  6000f3f4             bra.w    loc_004E

sub_0C5C:
  000C5C  4e56ff2c             link.w   a6, #$ff2c
  000C60  48ee600fffe8         movem.l  d0-d3/a5-a6, -$18(a6)
  000C66  206effe8             movea.l  -$18(a6), a0
  000C6A  2050                 movea.l  (a0), a0
  000C6C  0c280002000d         cmpi.b   #$2, $d(a0)
  000C72  660c                 bne.b    loc_0C80
  000C74  206effec             movea.l  -$14(a6), a0
  000C78  2050                 movea.l  (a0), a0
  000C7A  0c280002000d         cmpi.b   #$2, $d(a0)

loc_0C80:
  000C80  660003da             bne.w    loc_105C
  000C84  206effe8             movea.l  -$18(a6), a0
  000C88  2050                 movea.l  (a0), a0
  000C8A  0c28000e000c         cmpi.b   #$e, $c(a0)
  000C90  670c                 beq.b    loc_0C9E
  000C92  206effec             movea.l  -$14(a6), a0
  000C96  2050                 movea.l  (a0), a0
  000C98  0c28000e000c         cmpi.b   #$e, $c(a0)

loc_0C9E:
  000C9E  6600000e             bne.w    loc_0CAE
  000CA2  2d7c0000000effd4     move.l   #$e, -$2c(a6)
  000CAA  4efa0002             jmp      loc_0CAE(pc)

loc_0CAE:
  000CAE  202efff0             move.l   -$10(a6), d0
  000CB2  4efa038c             jmp      loc_1040(pc)

loc_0CB6:
  000CB6  206effe8             movea.l  -$18(a6), a0
  000CBA  2050                 movea.l  (a0), a0
  000CBC  2d680014ffdc         move.l   $14(a0), -$24(a6)
  000CC2  206effec             movea.l  -$14(a6), a0
  000CC6  2050                 movea.l  (a0), a0
  000CC8  202effdc             move.l   -$24(a6), d0
  000CCC  b0a80014             cmp.l    $14(a0), d0
  000CD0  67000008             beq.w    loc_0CDA
  000CD4  7009                 moveq    #$9, d0

loc_0CD6:
  000CD6  4e5e                 unlk     a6
  000CD8  4e75                 rts

loc_0CDA:
  000CDA  206effe8             movea.l  -$18(a6), a0
  000CDE  2050                 movea.l  (a0), a0
  000CE0  226effec             movea.l  -$14(a6), a1
  000CE4  2251                 movea.l  (a1), a1
  000CE6  20280010             move.l   $10(a0), d0
  000CEA  d0a90010             add.l    $10(a1), d0
  000CEE  2d40ffd8             move.l   d0, -$28(a6)
  000CF2  2b6effdcedcc         move.l   -$24(a6), -$1234(a5)
  000CF8  282effd8             move.l   -$28(a6), d4
  000CFC  202effdc             move.l   -$24(a6), d0
  000D00  c941                 exg.l    d4, d1
  000D02  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000D06  2001                 move.l   d1, d0
  000D08  2204                 move.l   d4, d1
  000D0A  2200                 move.l   d0, d1
  000D0C  486effe4             pea.l    -$1c(a6)
  000D10  201f                 move.l   (a7)+, d0
  000D12  2401                 move.l   d1, d2
  000D14  4281                 clr.l    d1
  000D16  2602                 move.l   d2, d3
  000D18  242effd4             move.l   -$2c(a6), d2
  000D1C  2803                 move.l   d3, d4
  000D1E  7602                 moveq    #$2, d3
  000D20  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000D24  2d40ffe0             move.l   d0, -$20(a6)
  000D28  2e2effe0             move.l   -$20(a6), d7
  000D2C  67000008             beq.w    loc_0D36
  000D30  202effe0             move.l   -$20(a6), d0
  000D34  60a0                 bra.b    loc_0CD6

loc_0D36:
  000D36  206effe4             movea.l  -$1c(a6), a0
  000D3A  2050                 movea.l  (a0), a0
  000D3C  216effd80010         move.l   -$28(a6), $10(a0)
  000D42  206effe4             movea.l  -$1c(a6), a0
  000D46  2050                 movea.l  (a0), a0
  000D48  216effdc0014         move.l   -$24(a6), $14(a0)
  000D4E  206effe8             movea.l  -$18(a6), a0
  000D52  a029                 _HLock                                   ; trap $A029
  000D54  206effec             movea.l  -$14(a6), a0
  000D58  a029                 _HLock                                   ; trap $A029
  000D5A  206effe4             movea.l  -$1c(a6), a0
  000D5E  a029                 _HLock                                   ; trap $A029
  000D60  206effe8             movea.l  -$18(a6), a0
  000D64  2050                 movea.l  (a0), a0
  000D66  226effe8             movea.l  -$18(a6), a1
  000D6A  2251                 movea.l  (a1), a1
  000D6C  1029000d             move.b   $d(a1), d0
  000D70  e508                 lsl.b    #$2, d0
  000D72  024000ff             andi.w   #$ff, d0
  000D76  02800000ffff         andi.l   #$ffff, d0
  000D7C  d1c0                 adda.l   d0, a0
  000D7E  d1fc00000010         adda.l   #$10, a0
  000D84  2d48ffd0             move.l   a0, -$30(a6)
  000D88  206effec             movea.l  -$14(a6), a0
  000D8C  2050                 movea.l  (a0), a0
  000D8E  226effec             movea.l  -$14(a6), a1
  000D92  2251                 movea.l  (a1), a1
  000D94  1029000d             move.b   $d(a1), d0
  000D98  e508                 lsl.b    #$2, d0
  000D9A  024000ff             andi.w   #$ff, d0
  000D9E  02800000ffff         andi.l   #$ffff, d0
  000DA4  d1c0                 adda.l   d0, a0
  000DA6  d1fc00000010         adda.l   #$10, a0
  000DAC  2d48ffcc             move.l   a0, -$34(a6)
  000DB0  206effe4             movea.l  -$1c(a6), a0
  000DB4  2050                 movea.l  (a0), a0
  000DB6  226effe4             movea.l  -$1c(a6), a1
  000DBA  2251                 movea.l  (a1), a1
  000DBC  1029000d             move.b   $d(a1), d0
  000DC0  e508                 lsl.b    #$2, d0
  000DC2  024000ff             andi.w   #$ff, d0
  000DC6  02800000ffff         andi.l   #$ffff, d0
  000DCC  d1c0                 adda.l   d0, a0
  000DCE  d1fc00000010         adda.l   #$10, a0
  000DD4  2d48ffc8             move.l   a0, -$38(a6)
  000DD8  206effd0             movea.l  -$30(a6), a0
  000DDC  d1fc0000000e         adda.l   #$e, a0
  000DE2  226effd0             movea.l  -$30(a6), a1
  000DE6  2288                 move.l   a0, (a1)
  000DE8  206effcc             movea.l  -$34(a6), a0
  000DEC  d1fc0000000e         adda.l   #$e, a0
  000DF2  226effcc             movea.l  -$34(a6), a1
  000DF6  2288                 move.l   a0, (a1)
  000DF8  206effc8             movea.l  -$38(a6), a0
  000DFC  d1fc0000000e         adda.l   #$e, a0
  000E02  226effc8             movea.l  -$38(a6), a1
  000E06  2288                 move.l   a0, (a1)
  000E08  486eff5c             pea.l    -$a4(a6)
  000E0C  a86f                 _OpenPort                                ; trap $A86F
  000E0E  206effd0             movea.l  -$30(a6), a0
  000E12  2d680006ff54         move.l   $6(a0), -$ac(a6)
  000E18  2d68000aff58         move.l   $a(a0), -$a8(a6)
  000E1E  2f2effd0             move.l   -$30(a6), -(a7)
  000E22  2f2effc8             move.l   -$38(a6), -(a7)
  000E26  486eff54             pea.l    -$ac(a6)
  000E2A  486eff54             pea.l    -$ac(a6)
  000E2E  4267                 clr.w    -(a7)
  000E30  42a7                 clr.l    -(a7)
  000E32  a8ec                 _CopyBits                                ; trap $A8EC
  000E34  206effcc             movea.l  -$34(a6), a0
  000E38  2d680006ff54         move.l   $6(a0), -$ac(a6)
  000E3E  2d68000aff58         move.l   $a(a0), -$a8(a6)
  000E44  486eff54             pea.l    -$ac(a6)
  000E48  4267                 clr.w    -(a7)
  000E4A  206effd0             movea.l  -$30(a6), a0
  000E4E  3f28000a             move.w   $a(a0), -(a7)
  000E52  a8a8                 _OffsetRect                              ; trap $A8A8
  000E54  4efa01a2             jmp      loc_0FF8(pc)

loc_0E58:
  000E58  206effe8             movea.l  -$18(a6), a0
  000E5C  2050                 movea.l  (a0), a0
  000E5E  2d680010ffd8         move.l   $10(a0), -$28(a6)
  000E64  206effec             movea.l  -$14(a6), a0
  000E68  2050                 movea.l  (a0), a0
  000E6A  202effd8             move.l   -$28(a6), d0
  000E6E  b0a80010             cmp.l    $10(a0), d0
  000E72  67000008             beq.w    loc_0E7C
  000E76  7009                 moveq    #$9, d0
  000E78  6000fe5c             bra.w    loc_0CD6

loc_0E7C:
  000E7C  206effe8             movea.l  -$18(a6), a0
  000E80  2050                 movea.l  (a0), a0
  000E82  226effec             movea.l  -$14(a6), a1
  000E86  2251                 movea.l  (a1), a1
  000E88  20280014             move.l   $14(a0), d0
  000E8C  d0a90014             add.l    $14(a1), d0
  000E90  2d40ffdc             move.l   d0, -$24(a6)
  000E94  2b6effdcedcc         move.l   -$24(a6), -$1234(a5)
  000E9A  282effd8             move.l   -$28(a6), d4
  000E9E  202effdc             move.l   -$24(a6), d0
  000EA2  c941                 exg.l    d4, d1
  000EA4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000EA8  2001                 move.l   d1, d0
  000EAA  2204                 move.l   d4, d1
  000EAC  2200                 move.l   d0, d1
  000EAE  486effe4             pea.l    -$1c(a6)
  000EB2  201f                 move.l   (a7)+, d0
  000EB4  2401                 move.l   d1, d2
  000EB6  4281                 clr.l    d1
  000EB8  2602                 move.l   d2, d3
  000EBA  242effd4             move.l   -$2c(a6), d2
  000EBE  2803                 move.l   d3, d4
  000EC0  7602                 moveq    #$2, d3
  000EC2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000EC6  2d40ffe0             move.l   d0, -$20(a6)
  000ECA  2e2effe0             move.l   -$20(a6), d7
  000ECE  6700000a             beq.w    loc_0EDA
  000ED2  202effe0             move.l   -$20(a6), d0
  000ED6  6000fdfe             bra.w    loc_0CD6

loc_0EDA:
  000EDA  206effe4             movea.l  -$1c(a6), a0
  000EDE  2050                 movea.l  (a0), a0
  000EE0  216effd80010         move.l   -$28(a6), $10(a0)
  000EE6  206effe4             movea.l  -$1c(a6), a0
  000EEA  2050                 movea.l  (a0), a0
  000EEC  216effdc0014         move.l   -$24(a6), $14(a0)
  000EF2  206effe8             movea.l  -$18(a6), a0
  000EF6  a029                 _HLock                                   ; trap $A029
  000EF8  206effec             movea.l  -$14(a6), a0
  000EFC  a029                 _HLock                                   ; trap $A029
  000EFE  206effe4             movea.l  -$1c(a6), a0
  000F02  a029                 _HLock                                   ; trap $A029
  000F04  206effe8             movea.l  -$18(a6), a0
  000F08  2050                 movea.l  (a0), a0
  000F0A  226effe8             movea.l  -$18(a6), a1
  000F0E  2251                 movea.l  (a1), a1
  000F10  1029000d             move.b   $d(a1), d0
  000F14  e508                 lsl.b    #$2, d0
  000F16  024000ff             andi.w   #$ff, d0
  000F1A  02800000ffff         andi.l   #$ffff, d0
  000F20  d1c0                 adda.l   d0, a0
  000F22  d1fc00000010         adda.l   #$10, a0
  000F28  2d48ffd0             move.l   a0, -$30(a6)
  000F2C  206effec             movea.l  -$14(a6), a0
  000F30  2050                 movea.l  (a0), a0
  000F32  226effec             movea.l  -$14(a6), a1
  000F36  2251                 movea.l  (a1), a1
  000F38  1029000d             move.b   $d(a1), d0
  000F3C  e508                 lsl.b    #$2, d0
  000F3E  024000ff             andi.w   #$ff, d0
  000F42  02800000ffff         andi.l   #$ffff, d0
  000F48  d1c0                 adda.l   d0, a0
  000F4A  d1fc00000010         adda.l   #$10, a0
  000F50  2d48ffcc             move.l   a0, -$34(a6)
  000F54  206effe4             movea.l  -$1c(a6), a0
  000F58  2050                 movea.l  (a0), a0
  000F5A  226effe4             movea.l  -$1c(a6), a1
  000F5E  2251                 movea.l  (a1), a1
  000F60  1029000d             move.b   $d(a1), d0
  000F64  e508                 lsl.b    #$2, d0
  000F66  024000ff             andi.w   #$ff, d0
  000F6A  02800000ffff         andi.l   #$ffff, d0
  000F70  d1c0                 adda.l   d0, a0
  000F72  d1fc00000010         adda.l   #$10, a0
  000F78  2d48ffc8             move.l   a0, -$38(a6)
  000F7C  206effd0             movea.l  -$30(a6), a0
  000F80  d1fc0000000e         adda.l   #$e, a0
  000F86  226effd0             movea.l  -$30(a6), a1
  000F8A  2288                 move.l   a0, (a1)
  000F8C  206effcc             movea.l  -$34(a6), a0
  000F90  d1fc0000000e         adda.l   #$e, a0
  000F96  226effcc             movea.l  -$34(a6), a1
  000F9A  2288                 move.l   a0, (a1)
  000F9C  206effc8             movea.l  -$38(a6), a0
  000FA0  d1fc0000000e         adda.l   #$e, a0
  000FA6  226effc8             movea.l  -$38(a6), a1
  000FAA  2288                 move.l   a0, (a1)
  000FAC  486eff5c             pea.l    -$a4(a6)
  000FB0  a86f                 _OpenPort                                ; trap $A86F
  000FB2  206effd0             movea.l  -$30(a6), a0
  000FB6  2d680006ff54         move.l   $6(a0), -$ac(a6)
  000FBC  2d68000aff58         move.l   $a(a0), -$a8(a6)
  000FC2  2f2effd0             move.l   -$30(a6), -(a7)
  000FC6  2f2effc8             move.l   -$38(a6), -(a7)
  000FCA  486eff54             pea.l    -$ac(a6)
  000FCE  486eff54             pea.l    -$ac(a6)
  000FD2  4267                 clr.w    -(a7)
  000FD4  42a7                 clr.l    -(a7)
  000FD6  a8ec                 _CopyBits                                ; trap $A8EC
  000FD8  206effcc             movea.l  -$34(a6), a0
  000FDC  2d680006ff54         move.l   $6(a0), -$ac(a6)
  000FE2  2d68000aff58         move.l   $a(a0), -$a8(a6)
  000FE8  486eff54             pea.l    -$ac(a6)
  000FEC  206effd0             movea.l  -$30(a6), a0
  000FF0  3f28000c             move.w   $c(a0), -(a7)
  000FF4  4267                 clr.w    -(a7)
  000FF6  a8a8                 _OffsetRect                              ; trap $A8A8

loc_0FF8:
  000FF8  2f2effcc             move.l   -$34(a6), -(a7)
  000FFC  2f2effc8             move.l   -$38(a6), -(a7)
  001000  206effcc             movea.l  -$34(a6), a0
  001004  5c88                 addq.l   #$6, a0
  001006  2f08                 move.l   a0, -(a7)
  001008  486eff54             pea.l    -$ac(a6)
  00100C  4267                 clr.w    -(a7)
  00100E  42a7                 clr.l    -(a7)
  001010  a8ec                 _CopyBits                                ; trap $A8EC
  001012  486eff5c             pea.l    -$a4(a6)
  001016  a87d                 _ClosePort                               ; trap $A87D
  001018  206effe8             movea.l  -$18(a6), a0
  00101C  a02a                 _HUnlock                                 ; trap $A02A
  00101E  206effec             movea.l  -$14(a6), a0
  001022  a02a                 _HUnlock                                 ; trap $A02A
  001024  206effe4             movea.l  -$1c(a6), a0
  001028  a02a                 _HUnlock                                 ; trap $A02A
  00102A  206efff4             movea.l  -$c(a6), a0
  00102E  20aeffe4             move.l   -$1c(a6), (a0)
  001032  4efa0020             jmp      loc_1054(pc)

loc_1036:
  001036  7008                 moveq    #$8, d0
  001038  6000fc9c             bra.w    loc_0CD6
  00103C  4efa0016             jmp      loc_1054(pc)

loc_1040:
  001040  5280                 addq.l   #$1, d0
  001042  6700fe14             beq.w    loc_0E58
  001046  5380                 subq.l   #$1, d0
  001048  6700fc6c             beq.w    loc_0CB6
  00104C  5380                 subq.l   #$1, d0
  00104E  6700fe08             beq.w    loc_0E58
  001052  60e2                 bra.b    loc_1036

loc_1054:
  001054  202effe0             move.l   -$20(a6), d0
  001058  6000fc7c             bra.w    loc_0CD6

loc_105C:
  00105C  7011                 moveq    #$11, d0
  00105E  6000fc76             bra.w    loc_0CD6
