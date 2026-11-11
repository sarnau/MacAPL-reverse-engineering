; CODE 17  (6780 bytes; first jump-table entry at A5+$05D0, 14 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)

  000000  4e56ffa0             link.w   a6, #$ffa0
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffe0             move.l   d0, -$20(a6)
  000018  2e2effe0             move.l   -$20(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effe0             move.l   -$20(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  486efff0             pea.l    -$10(a6)
  00002C  201f                 move.l   (a7)+, d0
  00002E  7201                 moveq    #$1, d1
  000030  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000034  2d40ffe0             move.l   d0, -$20(a6)
  000038  2e2effe0             move.l   -$20(a6), d7
  00003C  67000008             beq.w    loc_0046
  000040  202effe0             move.l   -$20(a6), d0
  000044  60de                 bra.b    loc_0024

loc_0046:
  000046  202efff4             move.l   -$c(a6), d0
  00004A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00004E  0c8000000001         cmpi.l   #$1, d0
  000054  67000006             beq.w    loc_005C
  000058  700c                 moveq    #$c, d0
  00005A  60c8                 bra.b    loc_0024

loc_005C:
  00005C  202efff0             move.l   -$10(a6), d0
  000060  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000064  0c8000000001         cmpi.l   #$1, d0
  00006A  67000006             beq.w    loc_0072
  00006E  700c                 moveq    #$c, d0
  000070  60b2                 bra.b    loc_0024

loc_0072:
  000072  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  000078  2d6efff0ffe8         move.l   -$10(a6), -$18(a6)
  00007E  486efff4             pea.l    -$c(a6)
  000082  201f                 move.l   (a7)+, d0
  000084  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000088  2d40ffe0             move.l   d0, -$20(a6)
  00008C  2e2effe0             move.l   -$20(a6), d7
  000090  67000008             beq.w    loc_009A
  000094  202effe0             move.l   -$20(a6), d0
  000098  608a                 bra.b    loc_0024

loc_009A:
  00009A  486efff0             pea.l    -$10(a6)
  00009E  201f                 move.l   (a7)+, d0
  0000A0  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0000A4  2d40ffe0             move.l   d0, -$20(a6)
  0000A8  42aeffe4             clr.l    -$1c(a6)
  0000AC  2e2effe0             move.l   -$20(a6), d7
  0000B0  67000006             beq.w    loc_00B8
  0000B4  4efa01da             jmp      loc_0290(pc)

loc_00B8:
  0000B8  206efff4             movea.l  -$c(a6), a0
  0000BC  a029                 _HLock                                   ; trap $A029
  0000BE  206efff0             movea.l  -$10(a6), a0
  0000C2  a029                 _HLock                                   ; trap $A029
  0000C4  206efff4             movea.l  -$c(a6), a0
  0000C8  2050                 movea.l  (a0), a0
  0000CA  226efff4             movea.l  -$c(a6), a1
  0000CE  2251                 movea.l  (a1), a1
  0000D0  1029000d             move.b   $d(a1), d0
  0000D4  e508                 lsl.b    #$2, d0
  0000D6  024000ff             andi.w   #$ff, d0
  0000DA  02800000ffff         andi.l   #$ffff, d0
  0000E0  d1c0                 adda.l   d0, a0
  0000E2  d1fc00000010         adda.l   #$10, a0
  0000E8  2d50ffdc             move.l   (a0), -$24(a6)
  0000EC  206efff0             movea.l  -$10(a6), a0
  0000F0  2050                 movea.l  (a0), a0
  0000F2  226efff0             movea.l  -$10(a6), a1
  0000F6  2251                 movea.l  (a1), a1
  0000F8  1029000d             move.b   $d(a1), d0
  0000FC  e508                 lsl.b    #$2, d0
  0000FE  024000ff             andi.w   #$ff, d0
  000102  02800000ffff         andi.l   #$ffff, d0
  000108  d1c0                 adda.l   d0, a0
  00010A  d1fc00000010         adda.l   #$10, a0
  000110  2d50ffd8             move.l   (a0), -$28(a6)
  000114  206efff4             movea.l  -$c(a6), a0
  000118  a02a                 _HUnlock                                 ; trap $A02A
  00011A  206efff0             movea.l  -$10(a6), a0
  00011E  a02a                 _HUnlock                                 ; trap $A02A
  000120  41edf130             lea.l    -$ed0(a5), a0
  000124  302df12e             move.w   -$ed2(a5), d0
  000128  c1fc019a             muls.w   #$19a, d0
  00012C  d1c0                 adda.l   d0, a0
  00012E  2d68013effd4         move.l   $13e(a0), -$2c(a6)
  000134  202effdc             move.l   -$24(a6), d0
  000138  b0aeffd8             cmp.l    -$28(a6), d0
  00013C  6e06                 bgt.b    loc_0144
  00013E  2e2effdc             move.l   -$24(a6), d7
  000142  6c06                 bge.b    loc_014A

loc_0144:
  000144  103c0001             move.b   #$1, d0
  000148  6002                 bra.b    loc_014C

loc_014A:
  00014A  4200                 clr.b    d0

loc_014C:
  00014C  4a00                 tst.b    d0
  00014E  660a                 bne.b    loc_015A
  000150  202effd8             move.l   -$28(a6), d0
  000154  b0aeffd4             cmp.l    -$2c(a6), d0
  000158  6c06                 bge.b    loc_0160

loc_015A:
  00015A  103c0001             move.b   #$1, d0
  00015E  6002                 bra.b    loc_0162

loc_0160:
  000160  4200                 clr.b    d0

loc_0162:
  000162  4a00                 tst.b    d0
  000164  6700000e             beq.w    loc_0174
  000168  2d7c0000000cffe0     move.l   #$c, -$20(a6)
  000170  4efa011e             jmp      loc_0290(pc)

loc_0174:
  000174  486effe4             pea.l    -$1c(a6)
  000178  201f                 move.l   (a7)+, d0
  00017A  4281                 clr.l    d1
  00017C  7402                 moveq    #$2, d2
  00017E  7601                 moveq    #$1, d3
  000180  282effdc             move.l   -$24(a6), d4
  000184  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000188  2d40ffe0             move.l   d0, -$20(a6)
  00018C  2e2effe0             move.l   -$20(a6), d7
  000190  67000006             beq.w    loc_0198
  000194  4efa00fa             jmp      loc_0290(pc)

loc_0198:
  000198  206effe4             movea.l  -$1c(a6), a0
  00019C  2050                 movea.l  (a0), a0
  00019E  216effdc0010         move.l   -$24(a6), $10(a0)
  0001A4  206effe4             movea.l  -$1c(a6), a0
  0001A8  a029                 _HLock                                   ; trap $A029
  0001AA  206effe4             movea.l  -$1c(a6), a0
  0001AE  2050                 movea.l  (a0), a0
  0001B0  226effe4             movea.l  -$1c(a6), a1
  0001B4  2251                 movea.l  (a1), a1
  0001B6  1029000d             move.b   $d(a1), d0
  0001BA  e508                 lsl.b    #$2, d0
  0001BC  024000ff             andi.w   #$ff, d0
  0001C0  02800000ffff         andi.l   #$ffff, d0
  0001C6  d1c0                 adda.l   d0, a0
  0001C8  d1fc00000010         adda.l   #$10, a0
  0001CE  2d48ffcc             move.l   a0, -$34(a6)

loc_01D2:
  0001D2  53aeffdc             subq.l   #$1, -$24(a6)
  0001D6  202effdc             move.l   -$24(a6), d0
  0001DA  5280                 addq.l   #$1, d0
  0001DC  4a80                 tst.l    d0
  0001DE  670000aa             beq.w    loc_028A
  0001E2  206effcc             movea.l  -$34(a6), a0
  0001E6  2e10                 move.l   (a0), d7
  0001E8  67000002             beq.w    loc_01EC

loc_01EC:
  0001EC  486effa0             pea.l    -$60(a6)
  0001F0  41edf130             lea.l    -$ed0(a5), a0
  0001F4  302df12e             move.w   -$ed2(a5), d0
  0001F8  c1fc019a             muls.w   #$19a, d0
  0001FC  d1c0                 adda.l   d0, a0
  0001FE  d1fc00000154         adda.l   #$154, a0
  000204  2008                 move.l   a0, d0
  000206  4ead0152             jsr      $152(a5)                        ; -> CODE 1 JT38
  00020A  584f                 addq.w   #$4, a7
  00020C  41eeffa0             lea.l    -$60(a6), a0
  000210  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000214  2d40ffd0             move.l   d0, -$30(a6)
  000218  202effd0             move.l   -$30(a6), d0
  00021C  5380                 subq.l   #$1, d0
  00021E  222effd8             move.l   -$28(a6), d1
  000222  c141                 exg.l    d0, d1
  000224  4ead015a             jsr      $15a(a5)                        ; -> CODE 1 LDIVS (JT42)
  000228  d0aeffd4             add.l    -$2c(a6), d0
  00022C  206effcc             movea.l  -$34(a6), a0
  000230  2080                 move.l   d0, (a0)
  000232  2d40ffd0             move.l   d0, -$30(a6)
  000236  206effe4             movea.l  -$1c(a6), a0
  00023A  2050                 movea.l  (a0), a0
  00023C  226effe4             movea.l  -$1c(a6), a1
  000240  2251                 movea.l  (a1), a1
  000242  1029000d             move.b   $d(a1), d0
  000246  e508                 lsl.b    #$2, d0
  000248  024000ff             andi.w   #$ff, d0
  00024C  02800000ffff         andi.l   #$ffff, d0
  000252  d1c0                 adda.l   d0, a0
  000254  d1fc00000010         adda.l   #$10, a0
  00025A  2d48ffc8             move.l   a0, -$38(a6)

loc_025E:
  00025E  206effc8             movea.l  -$38(a6), a0
  000262  b1eeffcc             cmpa.l   -$34(a6), a0
  000266  6400001a             bcc.w    loc_0282
  00026A  206effc8             movea.l  -$38(a6), a0
  00026E  202effd0             move.l   -$30(a6), d0
  000272  b090                 cmp.l    (a0), d0
  000274  66000006             bne.w    loc_027C
  000278  6000ff72             bra.w    loc_01EC

loc_027C:
  00027C  58aeffc8             addq.l   #$4, -$38(a6)
  000280  60dc                 bra.b    loc_025E

loc_0282:
  000282  58aeffcc             addq.l   #$4, -$34(a6)
  000286  6000ff4a             bra.w    loc_01D2

loc_028A:
  00028A  206effe4             movea.l  -$1c(a6), a0
  00028E  a02a                 _HUnlock                                 ; trap $A02A

loc_0290:
  000290  206efff4             movea.l  -$c(a6), a0
  000294  b1eeffec             cmpa.l   -$14(a6), a0
  000298  6700000a             beq.w    loc_02A4
  00029C  202efff4             move.l   -$c(a6), d0
  0002A0  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_02A4:
  0002A4  206efff0             movea.l  -$10(a6), a0
  0002A8  b1eeffe8             cmpa.l   -$18(a6), a0
  0002AC  6700000a             beq.w    loc_02B8
  0002B0  202efff0             move.l   -$10(a6), d0
  0002B4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_02B8:
  0002B8  2e2effe0             move.l   -$20(a6), d7
  0002BC  660c                 bne.b    loc_02CA
  0002BE  2e2effe4             move.l   -$1c(a6), d7
  0002C2  6706                 beq.b    loc_02CA
  0002C4  103c0001             move.b   #$1, d0
  0002C8  6002                 bra.b    loc_02CC

loc_02CA:
  0002CA  4200                 clr.b    d0

loc_02CC:
  0002CC  4a00                 tst.b    d0
  0002CE  67000016             beq.w    loc_02E6
  0002D2  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0002D6  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0002DA  202effe4             move.l   -$1c(a6), d0
  0002DE  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0002E2  2d40ffe0             move.l   d0, -$20(a6)

loc_02E6:
  0002E6  202effe0             move.l   -$20(a6), d0
  0002EA  6000fd38             bra.w    loc_0024

JT191:
  0002EE  4e56ffd0             link.w   a6, #$ffd0
  0002F2  2d4efffc             move.l   a6, -$4(a6)
  0002F6  7011                 moveq    #$11, d0
  0002F8  4e5e                 unlk     a6
  0002FA  4e75                 rts

JT195:
  0002FC  4e56ffd0             link.w   a6, #$ffd0
  000300  2d4efffc             move.l   a6, -$4(a6)
  000304  7011                 moveq    #$11, d0
  000306  4e5e                 unlk     a6
  000308  4e75                 rts
  00030A  4e56ffd0             link.w   a6, #$ffd0
  00030E  2d4efffc             move.l   a6, -$4(a6)
  000312  7011                 moveq    #$11, d0
  000314  4e5e                 unlk     a6
  000316  4e75                 rts
  000318  4e56ffd0             link.w   a6, #$ffd0
  00031C  2d4efffc             move.l   a6, -$4(a6)
  000320  7011                 moveq    #$11, d0
  000322  4e5e                 unlk     a6
  000324  4e75                 rts

JT185:
  000326  4e56ff7c             link.w   a6, #$ff7c
  00032A  2d4efffc             move.l   a6, -$4(a6)
  00032E  486efff4             pea.l    -$c(a6)
  000332  201f                 move.l   (a7)+, d0
  000334  4281                 clr.l    d1
  000336  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00033A  2d40ffd0             move.l   d0, -$30(a6)
  00033E  2e2effd0             move.l   -$30(a6), d7
  000342  6700000a             beq.w    loc_034E
  000346  202effd0             move.l   -$30(a6), d0

loc_034A:
  00034A  4e5e                 unlk     a6
  00034C  4e75                 rts

loc_034E:
  00034E  486efff0             pea.l    -$10(a6)
  000352  201f                 move.l   (a7)+, d0
  000354  7201                 moveq    #$1, d1
  000356  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00035A  2d40ffd0             move.l   d0, -$30(a6)
  00035E  2e2effd0             move.l   -$30(a6), d7
  000362  67000008             beq.w    loc_036C
  000366  202effd0             move.l   -$30(a6), d0
  00036A  60de                 bra.b    loc_034A

loc_036C:
  00036C  206efff4             movea.l  -$c(a6), a0
  000370  2050                 movea.l  (a0), a0
  000372  103c0001             move.b   #$1, d0
  000376  b028000d             cmp.b    $d(a0), d0
  00037A  64000006             bcc.w    loc_0382
  00037E  7008                 moveq    #$8, d0
  000380  60c8                 bra.b    loc_034A

loc_0382:
  000382  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  000388  486efff4             pea.l    -$c(a6)
  00038C  201f                 move.l   (a7)+, d0
  00038E  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000392  2d40ffd0             move.l   d0, -$30(a6)
  000396  2e2effd0             move.l   -$30(a6), d7
  00039A  67000008             beq.w    loc_03A4
  00039E  202effd0             move.l   -$30(a6), d0
  0003A2  60a6                 bra.b    loc_034A

loc_03A4:
  0003A4  206efff0             movea.l  -$10(a6), a0
  0003A8  2050                 movea.l  (a0), a0
  0003AA  1028000c             move.b   $c(a0), d0
  0003AE  0280000000ff         andi.l   #$ff, d0
  0003B4  2d40ffa4             move.l   d0, -$5c(a6)
  0003B8  202effa4             move.l   -$5c(a6), d0
  0003BC  4efa008a             jmp      loc_0448(pc)

loc_03C0:
  0003C0  486efff0             pea.l    -$10(a6)
  0003C4  201f                 move.l   (a7)+, d0
  0003C6  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  0003CA  2d40ffd0             move.l   d0, -$30(a6)
  0003CE  2e2effd0             move.l   -$30(a6), d7
  0003D2  6700000a             beq.w    loc_03DE
  0003D6  202effd0             move.l   -$30(a6), d0
  0003DA  6000ff6e             bra.w    loc_034A

loc_03DE:
  0003DE  486efff4             pea.l    -$c(a6)
  0003E2  201f                 move.l   (a7)+, d0
  0003E4  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  0003E8  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0003EC  202efff0             move.l   -$10(a6), d0
  0003F0  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0003F4  202efff4             move.l   -$c(a6), d0
  0003F8  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68

loc_03FC:
  0003FC  486efff0             pea.l    -$10(a6)
  000400  201f                 move.l   (a7)+, d0
  000402  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  000406  2d40ffd0             move.l   d0, -$30(a6)
  00040A  2e2effd0             move.l   -$30(a6), d7
  00040E  6700000a             beq.w    loc_041A
  000412  202effd0             move.l   -$30(a6), d0
  000416  6000ff32             bra.w    loc_034A

loc_041A:
  00041A  486efff4             pea.l    -$c(a6)
  00041E  201f                 move.l   (a7)+, d0
  000420  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  000424  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000428  202efff0             move.l   -$10(a6), d0
  00042C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000430  202efff4             move.l   -$c(a6), d0
  000434  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000438  4efa0026             jmp      loc_0460(pc)

loc_043C:
  00043C  4efa0022             jmp      loc_0460(pc)

loc_0440:
  000440  42aeffa4             clr.l    -$5c(a6)
  000444  4efa001a             jmp      loc_0460(pc)

loc_0448:
  000448  0680fffffffc         addi.l   #$fffffffc, d0
  00044E  67ec                 beq.b    loc_043C
  000450  5180                 subq.l   #$8, d0
  000452  6700ff6c             beq.w    loc_03C0
  000456  5380                 subq.l   #$1, d0
  000458  67a2                 beq.b    loc_03FC
  00045A  5380                 subq.l   #$1, d0
  00045C  679e                 beq.b    loc_03FC
  00045E  60e0                 bra.b    loc_0440

loc_0460:
  000460  202efff0             move.l   -$10(a6), d0
  000464  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000468  2d40ffc8             move.l   d0, -$38(a6)
  00046C  7001                 moveq    #$1, d0
  00046E  b0aeffc8             cmp.l    -$38(a6), d0
  000472  6d00000e             blt.w    loc_0482
  000476  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00047A  2d40ffd0             move.l   d0, -$30(a6)
  00047E  4efa039e             jmp      loc_081E(pc)

loc_0482:
  000482  2d6efff0ffe8         move.l   -$10(a6), -$18(a6)
  000488  486effe8             pea.l    -$18(a6)
  00048C  201f                 move.l   (a7)+, d0
  00048E  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  000492  2d40ffd0             move.l   d0, -$30(a6)
  000496  206effe8             movea.l  -$18(a6), a0
  00049A  2050                 movea.l  (a0), a0
  00049C  1028000d             move.b   $d(a0), d0
  0004A0  0280000000ff         andi.l   #$ff, d0
  0004A6  2d40ffb4             move.l   d0, -$4c(a6)
  0004AA  206effe8             movea.l  -$18(a6), a0
  0004AE  2050                 movea.l  (a0), a0
  0004B0  202effb4             move.l   -$4c(a6), d0
  0004B4  5380                 subq.l   #$1, d0
  0004B6  e588                 lsl.l    #$2, d0
  0004B8  d1c0                 adda.l   d0, a0
  0004BA  2d680010ffbc         move.l   $10(a0), -$44(a6)
  0004C0  202efff4             move.l   -$c(a6), d0
  0004C4  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0004C8  2d40ffc4             move.l   d0, -$3c(a6)
  0004CC  0cae00000001ffc4     cmpi.l   #$1, -$3c(a6)
  0004D4  6c00000e             bge.w    loc_04E4
  0004D8  2d7c00000009ffd0     move.l   #$9, -$30(a6)
  0004E0  4efa033c             jmp      loc_081E(pc)

loc_04E4:
  0004E4  0cae00000001ffc4     cmpi.l   #$1, -$3c(a6)
  0004EC  6600000a             bne.w    loc_04F8
  0004F0  42aeffac             clr.l    -$54(a6)
  0004F4  4efa0060             jmp      loc_0556(pc)

loc_04F8:
  0004F8  2d7c00000001ffac     move.l   #$1, -$54(a6)
  000500  2d7c00000001ffcc     move.l   #$1, -$34(a6)
  000508  42aeffc0             clr.l    -$40(a6)

loc_050C:
  00050C  202effb4             move.l   -$4c(a6), d0
  000510  5380                 subq.l   #$1, d0
  000512  b0aeffc0             cmp.l    -$40(a6), d0
  000516  6f000026             ble.w    loc_053E
  00051A  206effe8             movea.l  -$18(a6), a0
  00051E  2050                 movea.l  (a0), a0
  000520  202effc0             move.l   -$40(a6), d0
  000524  e588                 lsl.l    #$2, d0
  000526  d1c0                 adda.l   d0, a0
  000528  20280010             move.l   $10(a0), d0
  00052C  222effcc             move.l   -$34(a6), d1
  000530  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000534  2d41ffcc             move.l   d1, -$34(a6)
  000538  52aeffc0             addq.l   #$1, -$40(a6)
  00053C  60ce                 bra.b    loc_050C

loc_053E:
  00053E  202effc4             move.l   -$3c(a6), d0
  000542  b0aeffcc             cmp.l    -$34(a6), d0
  000546  6700000e             beq.w    loc_0556
  00054A  2d7c00000009ffd0     move.l   #$9, -$30(a6)
  000552  4efa02ca             jmp      loc_081E(pc)

loc_0556:
  000556  206effe8             movea.l  -$18(a6), a0
  00055A  2050                 movea.l  (a0), a0
  00055C  1028000c             move.b   $c(a0), d0
  000560  024000ff             andi.w   #$ff, d0
  000564  41edfba2             lea.l    -$45e(a5), a0
  000568  02800000ffff         andi.l   #$ffff, d0
  00056E  d1c0                 adda.l   d0, a0
  000570  1010                 move.b   (a0), d0
  000572  4880                 ext.w    d0
  000574  48c0                 ext.l    d0
  000576  2d40ffcc             move.l   d0, -$34(a6)
  00057A  202effbc             move.l   -$44(a6), d0
  00057E  222effc8             move.l   -$38(a6), d1
  000582  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  000586  2d41ffb8             move.l   d1, -$48(a6)
  00058A  202effcc             move.l   -$34(a6), d0
  00058E  222effbc             move.l   -$44(a6), d1
  000592  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000596  2d41ffc0             move.l   d1, -$40(a6)
  00059A  206efff4             movea.l  -$c(a6), a0
  00059E  a029                 _HLock                                   ; trap $A029
  0005A0  206effe8             movea.l  -$18(a6), a0
  0005A4  a029                 _HLock                                   ; trap $A029
  0005A6  206efff4             movea.l  -$c(a6), a0
  0005AA  2050                 movea.l  (a0), a0
  0005AC  226efff4             movea.l  -$c(a6), a1
  0005B0  2251                 movea.l  (a1), a1
  0005B2  1029000d             move.b   $d(a1), d0
  0005B6  e508                 lsl.b    #$2, d0
  0005B8  024000ff             andi.w   #$ff, d0
  0005BC  02800000ffff         andi.l   #$ffff, d0
  0005C2  d1c0                 adda.l   d0, a0
  0005C4  d1fc00000010         adda.l   #$10, a0
  0005CA  2d48ffe0             move.l   a0, -$20(a6)
  0005CE  206effe8             movea.l  -$18(a6), a0
  0005D2  2050                 movea.l  (a0), a0
  0005D4  226effe8             movea.l  -$18(a6), a1
  0005D8  2251                 movea.l  (a1), a1
  0005DA  1029000d             move.b   $d(a1), d0
  0005DE  e508                 lsl.b    #$2, d0
  0005E0  024000ff             andi.w   #$ff, d0
  0005E4  02800000ffff         andi.l   #$ffff, d0
  0005EA  d1c0                 adda.l   d0, a0
  0005EC  d1fc00000010         adda.l   #$10, a0
  0005F2  2d48ffd8             move.l   a0, -$28(a6)

loc_05F6:
  0005F6  53aeffb8             subq.l   #$1, -$48(a6)
  0005FA  202effb8             move.l   -$48(a6), d0
  0005FE  5280                 addq.l   #$1, d0
  000600  4a80                 tst.l    d0
  000602  67000180             beq.w    loc_0784
  000606  206effe0             movea.l  -$20(a6), a0
  00060A  2d50ffb0             move.l   (a0), -$50(a6)
  00060E  202effbc             move.l   -$44(a6), d0
  000612  222effb0             move.l   -$50(a6), d1
  000616  4ead015a             jsr      $15a(a5)                        ; -> CODE 1 LDIVS (JT42)
  00061A  2200                 move.l   d0, d1
  00061C  2d41ffb0             move.l   d1, -$50(a6)
  000620  2e2effb0             move.l   -$50(a6), d7
  000624  67000148             beq.w    loc_076E
  000628  2e2effb0             move.l   -$50(a6), d7
  00062C  6f00000e             ble.w    loc_063C
  000630  2d7cffffffffffa8     move.l   #$ffffffff, -$58(a6)
  000638  4efa0010             jmp      loc_064A(pc)

loc_063C:
  00063C  42aeffa8             clr.l    -$58(a6)
  000640  202effb0             move.l   -$50(a6), d0
  000644  4480                 neg.l    d0
  000646  2d40ffb0             move.l   d0, -$50(a6)

loc_064A:
  00064A  202effcc             move.l   -$34(a6), d0
  00064E  222effb0             move.l   -$50(a6), d1
  000652  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000656  2001                 move.l   d1, d0
  000658  a11e                 _NewPtr                                  ; trap $A11E
  00065A  2d48ffd4             move.l   a0, -$2c(a6)
  00065E  2e2effd4             move.l   -$2c(a6), d7
  000662  6600001c             bne.w    loc_0680
  000666  2d7c00000003ffd0     move.l   #$3, -$30(a6)
  00066E  202effe8             move.l   -$18(a6), d0
  000672  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000676  206efff4             movea.l  -$c(a6), a0
  00067A  a02a                 _HUnlock                                 ; trap $A02A
  00067C  4efa01a0             jmp      loc_081E(pc)

loc_0680:
  000680  2e2effa8             move.l   -$58(a6), d7
  000684  67000074             beq.w    loc_06FA
  000688  206effd8             movea.l  -$28(a6), a0
  00068C  226effd4             movea.l  -$2c(a6), a1
  000690  202effcc             move.l   -$34(a6), d0
  000694  222effb0             move.l   -$50(a6), d1
  000698  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00069C  2001                 move.l   d1, d0
  00069E  a02e                 _BlockMove                               ; trap $A02E
  0006A0  202effcc             move.l   -$34(a6), d0
  0006A4  222effb0             move.l   -$50(a6), d1
  0006A8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006AC  206effd8             movea.l  -$28(a6), a0
  0006B0  d1c1                 adda.l   d1, a0
  0006B2  226effd8             movea.l  -$28(a6), a1
  0006B6  202effbc             move.l   -$44(a6), d0
  0006BA  90aeffb0             sub.l    -$50(a6), d0
  0006BE  222effcc             move.l   -$34(a6), d1
  0006C2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006C6  2001                 move.l   d1, d0
  0006C8  a02e                 _BlockMove                               ; trap $A02E
  0006CA  206effd4             movea.l  -$2c(a6), a0
  0006CE  202effbc             move.l   -$44(a6), d0
  0006D2  90aeffb0             sub.l    -$50(a6), d0
  0006D6  222effcc             move.l   -$34(a6), d1
  0006DA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006DE  2001                 move.l   d1, d0
  0006E0  226effd8             movea.l  -$28(a6), a1
  0006E4  d3c0                 adda.l   d0, a1
  0006E6  202effcc             move.l   -$34(a6), d0
  0006EA  222effb0             move.l   -$50(a6), d1
  0006EE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006F2  2001                 move.l   d1, d0
  0006F4  a02e                 _BlockMove                               ; trap $A02E
  0006F6  4efa0070             jmp      loc_0768(pc)

loc_06FA:
  0006FA  202effbc             move.l   -$44(a6), d0
  0006FE  90aeffb0             sub.l    -$50(a6), d0
  000702  222effcc             move.l   -$34(a6), d1
  000706  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00070A  2001                 move.l   d1, d0
  00070C  206effd8             movea.l  -$28(a6), a0
  000710  d1c0                 adda.l   d0, a0
  000712  226effd4             movea.l  -$2c(a6), a1
  000716  202effcc             move.l   -$34(a6), d0
  00071A  222effb0             move.l   -$50(a6), d1
  00071E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000722  2001                 move.l   d1, d0
  000724  a02e                 _BlockMove                               ; trap $A02E
  000726  206effd8             movea.l  -$28(a6), a0
  00072A  202effcc             move.l   -$34(a6), d0
  00072E  222effb0             move.l   -$50(a6), d1
  000732  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000736  226effd8             movea.l  -$28(a6), a1
  00073A  d3c1                 adda.l   d1, a1
  00073C  202effbc             move.l   -$44(a6), d0
  000740  90aeffb0             sub.l    -$50(a6), d0
  000744  222effcc             move.l   -$34(a6), d1
  000748  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00074C  2001                 move.l   d1, d0
  00074E  a02e                 _BlockMove                               ; trap $A02E
  000750  206effd4             movea.l  -$2c(a6), a0
  000754  226effd8             movea.l  -$28(a6), a1
  000758  202effcc             move.l   -$34(a6), d0
  00075C  222effb0             move.l   -$50(a6), d1
  000760  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000764  2001                 move.l   d1, d0
  000766  a02e                 _BlockMove                               ; trap $A02E

loc_0768:
  000768  206effd4             movea.l  -$2c(a6), a0
  00076C  a01f                 _DisposePtr                              ; trap $A01F

loc_076E:
  00076E  202effac             move.l   -$54(a6), d0
  000772  e588                 lsl.l    #$2, d0
  000774  d1aeffe0             add.l    d0, -$20(a6)
  000778  202effc0             move.l   -$40(a6), d0
  00077C  d1aeffd8             add.l    d0, -$28(a6)
  000780  6000fe74             bra.w    loc_05F6

loc_0784:
  000784  206efff4             movea.l  -$c(a6), a0
  000788  a02a                 _HUnlock                                 ; trap $A02A
  00078A  206effe8             movea.l  -$18(a6), a0
  00078E  a02a                 _HUnlock                                 ; trap $A02A
  000790  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000794  2d6effe8ffe4         move.l   -$18(a6), -$1c(a6)
  00079A  202effa4             move.l   -$5c(a6), d0
  00079E  4efa004e             jmp      loc_07EE(pc)

loc_07A2:
  0007A2  486effe8             pea.l    -$18(a6)
  0007A6  201f                 move.l   (a7)+, d0
  0007A8  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  0007AC  2d40ffd0             move.l   d0, -$30(a6)
  0007B0  2e2effd0             move.l   -$30(a6), d7
  0007B4  67000006             beq.w    loc_07BC
  0007B8  4efa0064             jmp      loc_081E(pc)

loc_07BC:
  0007BC  202effe4             move.l   -$1c(a6), d0
  0007C0  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0007C4  4efa003c             jmp      loc_0802(pc)

loc_07C8:
  0007C8  486effe8             pea.l    -$18(a6)
  0007CC  201f                 move.l   (a7)+, d0
  0007CE  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  0007D2  2d40ffd0             move.l   d0, -$30(a6)
  0007D6  2e2effd0             move.l   -$30(a6), d7
  0007DA  67000006             beq.w    loc_07E2
  0007DE  4efa003e             jmp      loc_081E(pc)

loc_07E2:
  0007E2  202effe4             move.l   -$1c(a6), d0
  0007E6  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0007EA  4efa0016             jmp      loc_0802(pc)

loc_07EE:
  0007EE  0680fffffffc         addi.l   #$fffffffc, d0
  0007F4  67ac                 beq.b    loc_07A2
  0007F6  5180                 subq.l   #$8, d0
  0007F8  67ce                 beq.b    loc_07C8
  0007FA  5380                 subq.l   #$1, d0
  0007FC  67a4                 beq.b    loc_07A2
  0007FE  5380                 subq.l   #$1, d0
  000800  67c6                 beq.b    loc_07C8

loc_0802:
  000802  206efff0             movea.l  -$10(a6), a0
  000806  b1eeffe8             cmpa.l   -$18(a6), a0
  00080A  67000012             beq.w    loc_081E
  00080E  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000812  202effe8             move.l   -$18(a6), d0
  000816  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00081A  2d40ffd0             move.l   d0, -$30(a6)

loc_081E:
  00081E  206efff4             movea.l  -$c(a6), a0
  000822  b1eeffec             cmpa.l   -$14(a6), a0
  000826  6700000e             beq.w    loc_0836
  00082A  202efff4             move.l   -$c(a6), d0
  00082E  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000832  2d40ffd0             move.l   d0, -$30(a6)

loc_0836:
  000836  202effd0             move.l   -$30(a6), d0
  00083A  6000fb0e             bra.w    loc_034A

JT184:
  00083E  4e56ffc8             link.w   a6, #$ffc8
  000842  2d4efffc             move.l   a6, -$4(a6)
  000846  486efff4             pea.l    -$c(a6)
  00084A  201f                 move.l   (a7)+, d0
  00084C  4281                 clr.l    d1
  00084E  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000852  2d40fff0             move.l   d0, -$10(a6)
  000856  2e2efff0             move.l   -$10(a6), d7
  00085A  6700000a             beq.w    loc_0866
  00085E  202efff0             move.l   -$10(a6), d0

loc_0862:
  000862  4e5e                 unlk     a6
  000864  4e75                 rts

loc_0866:
  000866  206efff4             movea.l  -$c(a6), a0
  00086A  2050                 movea.l  (a0), a0
  00086C  0c280001000d         cmpi.b   #$1, $d(a0)
  000872  63000006             bls.w    loc_087A
  000876  7011                 moveq    #$11, d0
  000878  60e8                 bra.b    loc_0862

loc_087A:
  00087A  4ebafaaa             jsr      JT185(pc)
  00087E  60e2                 bra.b    loc_0862

JT190:
  000880  4e56ffbc             link.w   a6, #$ffbc
  000884  2d4efffc             move.l   a6, -$4(a6)
  000888  486efff0             pea.l    -$10(a6)
  00088C  201f                 move.l   (a7)+, d0
  00088E  4281                 clr.l    d1
  000890  7401                 moveq    #$1, d2
  000892  7601                 moveq    #$1, d3
  000894  4284                 clr.l    d4
  000896  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00089A  2d40ffec             move.l   d0, -$14(a6)
  00089E  2e2effec             move.l   -$14(a6), d7
  0008A2  6700000a             beq.w    loc_08AE
  0008A6  202effec             move.l   -$14(a6), d0

loc_08AA:
  0008AA  4e5e                 unlk     a6
  0008AC  4e75                 rts

loc_08AE:
  0008AE  41edf130             lea.l    -$ed0(a5), a0
  0008B2  302df12e             move.w   -$ed2(a5), d0
  0008B6  c1fc019a             muls.w   #$19a, d0
  0008BA  d1c0                 adda.l   d0, a0
  0008BC  2d6800acffe8         move.l   $ac(a0), -$18(a6)
  0008C2  41edf130             lea.l    -$ed0(a5), a0
  0008C6  302df12e             move.w   -$ed2(a5), d0
  0008CA  c1fc019a             muls.w   #$19a, d0
  0008CE  d1c0                 adda.l   d0, a0
  0008D0  2d6800d0ffe4         move.l   $d0(a0), -$1c(a6)
  0008D6  41edf130             lea.l    -$ed0(a5), a0
  0008DA  302df12e             move.w   -$ed2(a5), d0
  0008DE  c1fc019a             muls.w   #$19a, d0
  0008E2  d1c0                 adda.l   d0, a0
  0008E4  217c0000000600ac     move.l   #$6, $ac(a0)
  0008EC  41edf130             lea.l    -$ed0(a5), a0
  0008F0  302df12e             move.w   -$ed2(a5), d0
  0008F4  c1fc019a             muls.w   #$19a, d0
  0008F8  d1c0                 adda.l   d0, a0
  0008FA  216efff000d0         move.l   -$10(a6), $d0(a0)
  000900  4ead0a6a             jsr      $a6a(a5)                        ; -> CODE 45 JT329
  000904  2d40ffec             move.l   d0, -$14(a6)
  000908  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00090C  2e2effec             move.l   -$14(a6), d7
  000910  67000010             beq.w    loc_0922
  000914  202efff0             move.l   -$10(a6), d0
  000918  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00091C  202effec             move.l   -$14(a6), d0
  000920  6088                 bra.b    loc_08AA

loc_0922:
  000922  206efff0             movea.l  -$10(a6), a0
  000926  a025                 _GetHandleSize                           ; trap $A025
  000928  206efff0             movea.l  -$10(a6), a0
  00092C  2050                 movea.l  (a0), a0
  00092E  2080                 move.l   d0, (a0)
  000930  206efff0             movea.l  -$10(a6), a0
  000934  a025                 _GetHandleSize                           ; trap $A025
  000936  048000000014         subi.l   #$14, d0
  00093C  206efff0             movea.l  -$10(a6), a0
  000940  2050                 movea.l  (a0), a0
  000942  21400010             move.l   d0, $10(a0)
  000946  41edf130             lea.l    -$ed0(a5), a0
  00094A  302df12e             move.w   -$ed2(a5), d0
  00094E  c1fc019a             muls.w   #$19a, d0
  000952  d1c0                 adda.l   d0, a0
  000954  216effe800ac         move.l   -$18(a6), $ac(a0)
  00095A  41edf130             lea.l    -$ed0(a5), a0
  00095E  302df12e             move.w   -$ed2(a5), d0
  000962  c1fc019a             muls.w   #$19a, d0
  000966  d1c0                 adda.l   d0, a0
  000968  216effe400d0         move.l   -$1c(a6), $d0(a0)
  00096E  202efff0             move.l   -$10(a6), d0
  000972  4ead057a             jsr      $57a(a5)                        ; -> CODE 16 JT171
  000976  2d40ffec             move.l   d0, -$14(a6)
  00097A  202efff0             move.l   -$10(a6), d0
  00097E  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000982  2d40ffec             move.l   d0, -$14(a6)
  000986  202effec             move.l   -$14(a6), d0
  00098A  6000ff1e             bra.w    loc_08AA

JT192:
  00098E  4e56ffb8             link.w   a6, #$ffb8
  000992  2d4efffc             move.l   a6, -$4(a6)
  000996  486efff4             pea.l    -$c(a6)
  00099A  201f                 move.l   (a7)+, d0
  00099C  4281                 clr.l    d1
  00099E  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0009A2  2d40ffe0             move.l   d0, -$20(a6)
  0009A6  2e2effe0             move.l   -$20(a6), d7
  0009AA  6700000a             beq.w    loc_09B6
  0009AE  202effe0             move.l   -$20(a6), d0

loc_09B2:
  0009B2  4e5e                 unlk     a6
  0009B4  4e75                 rts

loc_09B6:
  0009B6  202efff4             move.l   -$c(a6), d0
  0009BA  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0009BE  0c8000000001         cmpi.l   #$1, d0
  0009C4  67000006             beq.w    loc_09CC
  0009C8  700c                 moveq    #$c, d0
  0009CA  60e6                 bra.b    loc_09B2

loc_09CC:
  0009CC  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  0009D2  486efff0             pea.l    -$10(a6)
  0009D6  201f                 move.l   (a7)+, d0
  0009D8  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0009DC  2d40ffe0             move.l   d0, -$20(a6)
  0009E0  2e2effe0             move.l   -$20(a6), d7
  0009E4  67000008             beq.w    loc_09EE
  0009E8  202effe0             move.l   -$20(a6), d0
  0009EC  60c4                 bra.b    loc_09B2

loc_09EE:
  0009EE  206efff0             movea.l  -$10(a6), a0
  0009F2  2050                 movea.l  (a0), a0
  0009F4  226efff0             movea.l  -$10(a6), a1
  0009F8  2251                 movea.l  (a1), a1
  0009FA  1029000d             move.b   $d(a1), d0
  0009FE  e508                 lsl.b    #$2, d0
  000A00  024000ff             andi.w   #$ff, d0
  000A04  02800000ffff         andi.l   #$ffff, d0
  000A0A  d1c0                 adda.l   d0, a0
  000A0C  d1fc00000010         adda.l   #$10, a0
  000A12  2d50ffe8             move.l   (a0), -$18(a6)
  000A16  206efff0             movea.l  -$10(a6), a0
  000A1A  b1eefff4             cmpa.l   -$c(a6), a0
  000A1E  6700000a             beq.w    loc_0A2A
  000A22  202efff0             move.l   -$10(a6), d0
  000A26  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0A2A:
  000A2A  486efff0             pea.l    -$10(a6)
  000A2E  201f                 move.l   (a7)+, d0
  000A30  4281                 clr.l    d1
  000A32  7402                 moveq    #$2, d2
  000A34  7601                 moveq    #$1, d3
  000A36  282effe8             move.l   -$18(a6), d4
  000A3A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000A3E  2d40ffe0             move.l   d0, -$20(a6)
  000A42  2e2effe0             move.l   -$20(a6), d7
  000A46  6700000a             beq.w    loc_0A52
  000A4A  202effe0             move.l   -$20(a6), d0
  000A4E  6000ff62             bra.w    loc_09B2

loc_0A52:
  000A52  206efff0             movea.l  -$10(a6), a0
  000A56  2050                 movea.l  (a0), a0
  000A58  216effe80010         move.l   -$18(a6), $10(a0)
  000A5E  206efff0             movea.l  -$10(a6), a0
  000A62  2050                 movea.l  (a0), a0
  000A64  226efff0             movea.l  -$10(a6), a1
  000A68  2251                 movea.l  (a1), a1
  000A6A  1029000d             move.b   $d(a1), d0
  000A6E  e508                 lsl.b    #$2, d0
  000A70  024000ff             andi.w   #$ff, d0
  000A74  02800000ffff         andi.l   #$ffff, d0
  000A7A  d1c0                 adda.l   d0, a0
  000A7C  d1fc00000010         adda.l   #$10, a0
  000A82  2d48ffec             move.l   a0, -$14(a6)
  000A86  41edf130             lea.l    -$ed0(a5), a0
  000A8A  302df12e             move.w   -$ed2(a5), d0
  000A8E  c1fc019a             muls.w   #$19a, d0
  000A92  d1c0                 adda.l   d0, a0
  000A94  2d68013effe4         move.l   $13e(a0), -$1c(a6)

loc_0A9A:
  000A9A  53aeffe8             subq.l   #$1, -$18(a6)
  000A9E  202effe8             move.l   -$18(a6), d0
  000AA2  5280                 addq.l   #$1, d0
  000AA4  4a80                 tst.l    d0
  000AA6  6700001a             beq.w    loc_0AC2
  000AAA  52aeffe4             addq.l   #$1, -$1c(a6)
  000AAE  202effe4             move.l   -$1c(a6), d0
  000AB2  5380                 subq.l   #$1, d0
  000AB4  58aeffec             addq.l   #$4, -$14(a6)
  000AB8  206effec             movea.l  -$14(a6), a0
  000ABC  2140fffc             move.l   d0, -$4(a0)
  000AC0  60d8                 bra.b    loc_0A9A

loc_0AC2:
  000AC2  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000AC6  202efff0             move.l   -$10(a6), d0
  000ACA  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000ACE  202effe0             move.l   -$20(a6), d0
  000AD2  6000fede             bra.w    loc_09B2

JT182:
  000AD6  4e56ffd0             link.w   a6, #$ffd0
  000ADA  2d4efffc             move.l   a6, -$4(a6)
  000ADE  7011                 moveq    #$11, d0
  000AE0  4e5e                 unlk     a6
  000AE2  4e75                 rts

JT187:
  000AE4  4e56ffb0             link.w   a6, #$ffb0
  000AE8  2d4efffc             move.l   a6, -$4(a6)
  000AEC  486efff4             pea.l    -$c(a6)
  000AF0  201f                 move.l   (a7)+, d0
  000AF2  4281                 clr.l    d1
  000AF4  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000AF8  2d40ffe4             move.l   d0, -$1c(a6)
  000AFC  2e2effe4             move.l   -$1c(a6), d7
  000B00  6700000a             beq.w    loc_0B0C
  000B04  202effe4             move.l   -$1c(a6), d0

loc_0B08:
  000B08  4e5e                 unlk     a6
  000B0A  4e75                 rts

loc_0B0C:
  000B0C  206efff4             movea.l  -$c(a6), a0
  000B10  2050                 movea.l  (a0), a0
  000B12  1028000c             move.b   $c(a0), d0
  000B16  0280000000ff         andi.l   #$ff, d0
  000B1C  2d40ffdc             move.l   d0, -$24(a6)
  000B20  0cae0000000cffdc     cmpi.l   #$c, -$24(a6)
  000B28  66000030             bne.w    loc_0B5A
  000B2C  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  000B32  486efff4             pea.l    -$c(a6)
  000B36  201f                 move.l   (a7)+, d0
  000B38  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  000B3C  2d40ffe4             move.l   d0, -$1c(a6)
  000B40  2e2effe4             move.l   -$1c(a6), d7
  000B44  67000008             beq.w    loc_0B4E
  000B48  202effe4             move.l   -$1c(a6), d0
  000B4C  60ba                 bra.b    loc_0B08

loc_0B4E:
  000B4E  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000B52  202efff4             move.l   -$c(a6), d0
  000B56  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68

loc_0B5A:
  000B5A  202efff4             move.l   -$c(a6), d0
  000B5E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000B62  2d40ffe0             move.l   d0, -$20(a6)
  000B66  2b6effe0edcc         move.l   -$20(a6), -$1234(a5)
  000B6C  486efff0             pea.l    -$10(a6)
  000B70  201f                 move.l   (a7)+, d0
  000B72  4281                 clr.l    d1
  000B74  242effdc             move.l   -$24(a6), d2
  000B78  7601                 moveq    #$1, d3
  000B7A  282effe0             move.l   -$20(a6), d4
  000B7E  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000B82  2d40ffe4             move.l   d0, -$1c(a6)
  000B86  2e2effe4             move.l   -$1c(a6), d7
  000B8A  6700000a             beq.w    loc_0B96
  000B8E  202effe4             move.l   -$1c(a6), d0
  000B92  6000ff74             bra.w    loc_0B08

loc_0B96:
  000B96  206efff4             movea.l  -$c(a6), a0
  000B9A  2d50ffec             move.l   (a0), -$14(a6)
  000B9E  206efff0             movea.l  -$10(a6), a0
  000BA2  2d50ffe8             move.l   (a0), -$18(a6)
  000BA6  206effe8             movea.l  -$18(a6), a0
  000BAA  216effe00010         move.l   -$20(a6), $10(a0)
  000BB0  206effec             movea.l  -$14(a6), a0
  000BB4  226effec             movea.l  -$14(a6), a1
  000BB8  1029000d             move.b   $d(a1), d0
  000BBC  e508                 lsl.b    #$2, d0
  000BBE  024000ff             andi.w   #$ff, d0
  000BC2  02800000ffff         andi.l   #$ffff, d0
  000BC8  d1c0                 adda.l   d0, a0
  000BCA  d1fc00000010         adda.l   #$10, a0
  000BD0  226effe8             movea.l  -$18(a6), a1
  000BD4  246effe8             movea.l  -$18(a6), a2
  000BD8  102a000d             move.b   $d(a2), d0
  000BDC  e508                 lsl.b    #$2, d0
  000BDE  024000ff             andi.w   #$ff, d0
  000BE2  02800000ffff         andi.l   #$ffff, d0
  000BE8  d3c0                 adda.l   d0, a1
  000BEA  d3fc00000010         adda.l   #$10, a1
  000BF0  246effe8             movea.l  -$18(a6), a2
  000BF4  2012                 move.l   (a2), d0
  000BF6  048000000014         subi.l   #$14, d0
  000BFC  a02e                 _BlockMove                               ; trap $A02E
  000BFE  202effdc             move.l   -$24(a6), d0
  000C02  4efa0092             jmp      loc_0C96(pc)

loc_0C06:
  000C06  206effe8             movea.l  -$18(a6), a0
  000C0A  226effe8             movea.l  -$18(a6), a1
  000C0E  1029000d             move.b   $d(a1), d0
  000C12  e508                 lsl.b    #$2, d0
  000C14  024000ff             andi.w   #$ff, d0
  000C18  02800000ffff         andi.l   #$ffff, d0
  000C1E  d1c0                 adda.l   d0, a0
  000C20  d1fc00000010         adda.l   #$10, a0
  000C26  2d48ffd8             move.l   a0, -$28(a6)
  000C2A  206effd8             movea.l  -$28(a6), a0
  000C2E  317c0001000a         move.w   #$1, $a(a0)
  000C34  206effd8             movea.l  -$28(a6), a0
  000C38  316effe2000c         move.w   -$1e(a6), $c(a0)
  000C3E  202dedcc             move.l   -$1234(a5), d0
  000C42  e888                 lsr.l    #$4, d0
  000C44  222dedcc             move.l   -$1234(a5), d1
  000C48  02810000000f         andi.l   #$f, d1
  000C4E  4a81                 tst.l    d1
  000C50  6706                 beq.b    loc_0C58
  000C52  123c0001             move.b   #$1, d1
  000C56  6002                 bra.b    loc_0C5A

loc_0C58:
  000C58  4201                 clr.b    d1

loc_0C5A:
  000C5A  4881                 ext.w    d1
  000C5C  48c1                 ext.l    d1
  000C5E  d081                 add.l    d1, d0
  000C60  2d40ffe0             move.l   d0, -$20(a6)
  000C64  202effe0             move.l   -$20(a6), d0
  000C68  e388                 lsl.l    #$1, d0
  000C6A  2d40ffe0             move.l   d0, -$20(a6)
  000C6E  0cae00007fffffe0     cmpi.l   #$7fff, -$20(a6)
  000C76  6f000010             ble.w    loc_0C88
  000C7A  202efff0             move.l   -$10(a6), d0
  000C7E  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000C82  7009                 moveq    #$9, d0
  000C84  6000fe82             bra.w    loc_0B08

loc_0C88:
  000C88  206effd8             movea.l  -$28(a6), a0
  000C8C  316effe20004         move.w   -$1e(a6), $4(a0)
  000C92  4efa0012             jmp      loc_0CA6(pc)

loc_0C96:
  000C96  0680fffffff3         addi.l   #$fffffff3, d0
  000C9C  6700ff68             beq.w    loc_0C06
  000CA0  5380                 subq.l   #$1, d0
  000CA2  6700ff62             beq.w    loc_0C06

loc_0CA6:
  000CA6  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000CAA  202efff0             move.l   -$10(a6), d0
  000CAE  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000CB2  4280                 clr.l    d0
  000CB4  6000fe52             bra.w    loc_0B08

JT186:
  000CB8  4e56ff92             link.w   a6, #$ff92
  000CBC  2d4efffc             move.l   a6, -$4(a6)
  000CC0  486efff4             pea.l    -$c(a6)
  000CC4  201f                 move.l   (a7)+, d0
  000CC6  4281                 clr.l    d1
  000CC8  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000CCC  2d40ffe8             move.l   d0, -$18(a6)
  000CD0  2e2effe8             move.l   -$18(a6), d7
  000CD4  6700000a             beq.w    loc_0CE0
  000CD8  202effe8             move.l   -$18(a6), d0

loc_0CDC:
  000CDC  4e5e                 unlk     a6
  000CDE  4e75                 rts

loc_0CE0:
  000CE0  202efff4             move.l   -$c(a6), d0
  000CE4  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000CE8  0c8000000001         cmpi.l   #$1, d0
  000CEE  6c000006             bge.w    loc_0CF6
  000CF2  4280                 clr.l    d0
  000CF4  60e6                 bra.b    loc_0CDC

loc_0CF6:
  000CF6  206efff4             movea.l  -$c(a6), a0
  000CFA  2050                 movea.l  (a0), a0
  000CFC  1028000c             move.b   $c(a0), d0
  000D00  0280000000ff         andi.l   #$ff, d0
  000D06  2d40ffd0             move.l   d0, -$30(a6)
  000D0A  202effd0             move.l   -$30(a6), d0
  000D0E  4efa0062             jmp      loc_0D72(pc)

loc_0D12:
  000D12  486efff4             pea.l    -$c(a6)
  000D16  201f                 move.l   (a7)+, d0
  000D18  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000D1C  2d40ffe8             move.l   d0, -$18(a6)
  000D20  2e2effe8             move.l   -$18(a6), d7
  000D24  67000008             beq.w    loc_0D2E
  000D28  202effe8             move.l   -$18(a6), d0
  000D2C  60ae                 bra.b    loc_0CDC

loc_0D2E:
  000D2E  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000D32  202efff4             move.l   -$c(a6), d0
  000D36  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68

loc_0D3A:
  000D3A  486efff4             pea.l    -$c(a6)
  000D3E  201f                 move.l   (a7)+, d0
  000D40  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  000D44  2d40ffe8             move.l   d0, -$18(a6)
  000D48  2e2effe8             move.l   -$18(a6), d7
  000D4C  67000008             beq.w    loc_0D56
  000D50  202effe8             move.l   -$18(a6), d0
  000D54  6086                 bra.b    loc_0CDC

loc_0D56:
  000D56  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000D5A  202efff4             move.l   -$c(a6), d0
  000D5E  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000D62  4efa0024             jmp      loc_0D88(pc)

loc_0D66:
  000D66  4efa0020             jmp      loc_0D88(pc)

loc_0D6A:
  000D6A  42aeffd0             clr.l    -$30(a6)
  000D6E  4efa0018             jmp      loc_0D88(pc)

loc_0D72:
  000D72  0680fffffffc         addi.l   #$fffffffc, d0
  000D78  67ec                 beq.b    loc_0D66
  000D7A  5180                 subq.l   #$8, d0
  000D7C  6794                 beq.b    loc_0D12
  000D7E  5380                 subq.l   #$1, d0
  000D80  67b8                 beq.b    loc_0D3A
  000D82  5380                 subq.l   #$1, d0
  000D84  67b4                 beq.b    loc_0D3A
  000D86  60e2                 bra.b    loc_0D6A

loc_0D88:
  000D88  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  000D8E  486efff4             pea.l    -$c(a6)
  000D92  201f                 move.l   (a7)+, d0
  000D94  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  000D98  2d40ffe8             move.l   d0, -$18(a6)
  000D9C  206efff4             movea.l  -$c(a6), a0
  000DA0  2050                 movea.l  (a0), a0
  000DA2  1028000d             move.b   $d(a0), d0
  000DA6  0280000000ff         andi.l   #$ff, d0
  000DAC  2d40ffd8             move.l   d0, -$28(a6)
  000DB0  2d7c00000001ffe4     move.l   #$1, -$1c(a6)
  000DB8  42aeffdc             clr.l    -$24(a6)

loc_0DBC:
  000DBC  202effd8             move.l   -$28(a6), d0
  000DC0  5380                 subq.l   #$1, d0
  000DC2  b0aeffdc             cmp.l    -$24(a6), d0
  000DC6  6f000026             ble.w    loc_0DEE
  000DCA  206efff4             movea.l  -$c(a6), a0
  000DCE  2050                 movea.l  (a0), a0
  000DD0  202effdc             move.l   -$24(a6), d0
  000DD4  e588                 lsl.l    #$2, d0
  000DD6  d1c0                 adda.l   d0, a0
  000DD8  20280010             move.l   $10(a0), d0
  000DDC  222effe4             move.l   -$1c(a6), d1
  000DE0  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000DE4  2d41ffe4             move.l   d1, -$1c(a6)
  000DE8  52aeffdc             addq.l   #$1, -$24(a6)
  000DEC  60ce                 bra.b    loc_0DBC

loc_0DEE:
  000DEE  206efff4             movea.l  -$c(a6), a0
  000DF2  2050                 movea.l  (a0), a0
  000DF4  202effdc             move.l   -$24(a6), d0
  000DF8  e588                 lsl.l    #$2, d0
  000DFA  d1c0                 adda.l   d0, a0
  000DFC  20280010             move.l   $10(a0), d0
  000E00  5380                 subq.l   #$1, d0
  000E02  2d40ffe0             move.l   d0, -$20(a6)
  000E06  206efff4             movea.l  -$c(a6), a0
  000E0A  2050                 movea.l  (a0), a0
  000E0C  1028000c             move.b   $c(a0), d0
  000E10  024000ff             andi.w   #$ff, d0
  000E14  41edfba2             lea.l    -$45e(a5), a0
  000E18  02800000ffff         andi.l   #$ffff, d0
  000E1E  d1c0                 adda.l   d0, a0
  000E20  1010                 move.b   (a0), d0
  000E22  4880                 ext.w    d0
  000E24  48c0                 ext.l    d0
  000E26  2d40ffd4             move.l   d0, -$2c(a6)
  000E2A  206efff4             movea.l  -$c(a6), a0
  000E2E  a029                 _HLock                                   ; trap $A029
  000E30  206efff4             movea.l  -$c(a6), a0
  000E34  2050                 movea.l  (a0), a0
  000E36  226efff4             movea.l  -$c(a6), a1
  000E3A  2251                 movea.l  (a1), a1
  000E3C  1029000d             move.b   $d(a1), d0
  000E40  e508                 lsl.b    #$2, d0
  000E42  024000ff             andi.w   #$ff, d0
  000E46  02800000ffff         andi.l   #$ffff, d0
  000E4C  d1c0                 adda.l   d0, a0
  000E4E  d1fc00000010         adda.l   #$10, a0
  000E54  2d48ffc2             move.l   a0, -$3e(a6)

loc_0E58:
  000E58  53aeffe4             subq.l   #$1, -$1c(a6)
  000E5C  202effe4             move.l   -$1c(a6), d0
  000E60  5280                 addq.l   #$1, d0
  000E62  4a80                 tst.l    d0
  000E64  67000082             beq.w    loc_0EE8
  000E68  2d6effc2ffbe         move.l   -$3e(a6), -$42(a6)
  000E6E  202effe0             move.l   -$20(a6), d0
  000E72  222effd4             move.l   -$2c(a6), d1
  000E76  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000E7A  206effbe             movea.l  -$42(a6), a0
  000E7E  d1c1                 adda.l   d1, a0
  000E80  2d48ffba             move.l   a0, -$46(a6)

loc_0E84:
  000E84  206effba             movea.l  -$46(a6), a0
  000E88  d1eeffd4             adda.l   -$2c(a6), a0
  000E8C  b1eeffbe             cmpa.l   -$42(a6), a0
  000E90  6300003e             bls.w    loc_0ED0
  000E94  206effbe             movea.l  -$42(a6), a0
  000E98  43eeffc6             lea.l    -$3a(a6), a1
  000E9C  202effd4             move.l   -$2c(a6), d0
  000EA0  a02e                 _BlockMove                               ; trap $A02E
  000EA2  206effba             movea.l  -$46(a6), a0
  000EA6  226effbe             movea.l  -$42(a6), a1
  000EAA  202effd4             move.l   -$2c(a6), d0
  000EAE  a02e                 _BlockMove                               ; trap $A02E
  000EB0  41eeffc6             lea.l    -$3a(a6), a0
  000EB4  226effba             movea.l  -$46(a6), a1
  000EB8  202effd4             move.l   -$2c(a6), d0
  000EBC  a02e                 _BlockMove                               ; trap $A02E
  000EBE  202effd4             move.l   -$2c(a6), d0
  000EC2  d1aeffbe             add.l    d0, -$42(a6)
  000EC6  202effd4             move.l   -$2c(a6), d0
  000ECA  91aeffba             sub.l    d0, -$46(a6)
  000ECE  60b4                 bra.b    loc_0E84

loc_0ED0:
  000ED0  202effe0             move.l   -$20(a6), d0
  000ED4  5280                 addq.l   #$1, d0
  000ED6  222effd4             move.l   -$2c(a6), d1
  000EDA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000EDE  2001                 move.l   d1, d0
  000EE0  d1aeffc2             add.l    d0, -$3e(a6)
  000EE4  6000ff72             bra.w    loc_0E58

loc_0EE8:
  000EE8  206efff4             movea.l  -$c(a6), a0
  000EEC  a02a                 _HUnlock                                 ; trap $A02A
  000EEE  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  000EF4  202effd0             move.l   -$30(a6), d0
  000EF8  4efa004e             jmp      loc_0F48(pc)

loc_0EFC:
  000EFC  486efff4             pea.l    -$c(a6)
  000F00  201f                 move.l   (a7)+, d0
  000F02  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000F06  2d40ffe8             move.l   d0, -$18(a6)
  000F0A  2e2effe8             move.l   -$18(a6), d7
  000F0E  67000006             beq.w    loc_0F16
  000F12  6000f90a             bra.w    loc_081E

loc_0F16:
  000F16  202effec             move.l   -$14(a6), d0
  000F1A  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000F1E  4efa003c             jmp      loc_0F5C(pc)

loc_0F22:
  000F22  486efff4             pea.l    -$c(a6)
  000F26  201f                 move.l   (a7)+, d0
  000F28  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  000F2C  2d40ffe8             move.l   d0, -$18(a6)
  000F30  2e2effe8             move.l   -$18(a6), d7
  000F34  67000006             beq.w    loc_0F3C
  000F38  6000f8e4             bra.w    loc_081E

loc_0F3C:
  000F3C  202effec             move.l   -$14(a6), d0
  000F40  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000F44  4efa0016             jmp      loc_0F5C(pc)

loc_0F48:
  000F48  0680fffffffc         addi.l   #$fffffffc, d0
  000F4E  67ac                 beq.b    loc_0EFC
  000F50  5180                 subq.l   #$8, d0
  000F52  67ce                 beq.b    loc_0F22
  000F54  5380                 subq.l   #$1, d0
  000F56  67a4                 beq.b    loc_0EFC
  000F58  5380                 subq.l   #$1, d0
  000F5A  67c6                 beq.b    loc_0F22

loc_0F5C:
  000F5C  206efff4             movea.l  -$c(a6), a0
  000F60  b1eefff0             cmpa.l   -$10(a6), a0
  000F64  67000012             beq.w    loc_0F78
  000F68  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000F6C  202efff4             move.l   -$c(a6), d0
  000F70  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000F74  2d40ffe8             move.l   d0, -$18(a6)

loc_0F78:
  000F78  202effe8             move.l   -$18(a6), d0
  000F7C  6000fd5e             bra.w    loc_0CDC

JT189:
  000F80  4e56ff92             link.w   a6, #$ff92
  000F84  2d4efffc             move.l   a6, -$4(a6)
  000F88  486efff4             pea.l    -$c(a6)
  000F8C  201f                 move.l   (a7)+, d0
  000F8E  4281                 clr.l    d1
  000F90  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000F94  2d40ffe8             move.l   d0, -$18(a6)
  000F98  2e2effe8             move.l   -$18(a6), d7
  000F9C  6700000a             beq.w    loc_0FA8
  000FA0  202effe8             move.l   -$18(a6), d0

loc_0FA4:
  000FA4  4e5e                 unlk     a6
  000FA6  4e75                 rts

loc_0FA8:
  000FA8  202efff4             move.l   -$c(a6), d0
  000FAC  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000FB0  0c8000000001         cmpi.l   #$1, d0
  000FB6  6c000006             bge.w    loc_0FBE
  000FBA  4280                 clr.l    d0
  000FBC  60e6                 bra.b    loc_0FA4

loc_0FBE:
  000FBE  206efff4             movea.l  -$c(a6), a0
  000FC2  2050                 movea.l  (a0), a0
  000FC4  1028000c             move.b   $c(a0), d0
  000FC8  0280000000ff         andi.l   #$ff, d0
  000FCE  2d40ffd0             move.l   d0, -$30(a6)
  000FD2  202effd0             move.l   -$30(a6), d0
  000FD6  4efa007e             jmp      loc_1056(pc)

loc_0FDA:
  000FDA  486efff4             pea.l    -$c(a6)
  000FDE  201f                 move.l   (a7)+, d0
  000FE0  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000FE4  2d40ffe8             move.l   d0, -$18(a6)
  000FE8  2e2effe8             move.l   -$18(a6), d7
  000FEC  67000008             beq.w    loc_0FF6
  000FF0  202effe8             move.l   -$18(a6), d0
  000FF4  60ae                 bra.b    loc_0FA4

loc_0FF6:
  000FF6  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000FFA  202efff4             move.l   -$c(a6), d0
  000FFE  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68

loc_1002:
  001002  206efff4             movea.l  -$c(a6), a0
  001006  2050                 movea.l  (a0), a0
  001008  0c280002000d         cmpi.b   #$2, $d(a0)
  00100E  6600000c             bne.w    loc_101C
  001012  202efff4             move.l   -$c(a6), d0
  001016  4eba0264             jsr      sub_127C(pc)
  00101A  6088                 bra.b    loc_0FA4

loc_101C:
  00101C  486efff4             pea.l    -$c(a6)
  001020  201f                 move.l   (a7)+, d0
  001022  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  001026  2d40ffe8             move.l   d0, -$18(a6)
  00102A  2e2effe8             move.l   -$18(a6), d7
  00102E  6700000a             beq.w    loc_103A
  001032  202effe8             move.l   -$18(a6), d0
  001036  6000ff6c             bra.w    loc_0FA4

loc_103A:
  00103A  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00103E  202efff4             move.l   -$c(a6), d0
  001042  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001046  4efa0026             jmp      loc_106E(pc)

loc_104A:
  00104A  4efa0022             jmp      loc_106E(pc)

loc_104E:
  00104E  42aeffd0             clr.l    -$30(a6)
  001052  4efa001a             jmp      loc_106E(pc)

loc_1056:
  001056  0680fffffffc         addi.l   #$fffffffc, d0
  00105C  67ec                 beq.b    loc_104A
  00105E  5180                 subq.l   #$8, d0
  001060  6700ff78             beq.w    loc_0FDA
  001064  5380                 subq.l   #$1, d0
  001066  679a                 beq.b    loc_1002
  001068  5380                 subq.l   #$1, d0
  00106A  6796                 beq.b    loc_1002
  00106C  60e0                 bra.b    loc_104E

loc_106E:
  00106E  206efff4             movea.l  -$c(a6), a0
  001072  2050                 movea.l  (a0), a0
  001074  0c280001000d         cmpi.b   #$1, $d(a0)
  00107A  63000008             bls.w    loc_1084
  00107E  7011                 moveq    #$11, d0
  001080  6000ff22             bra.w    loc_0FA4

loc_1084:
  001084  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  00108A  486efff4             pea.l    -$c(a6)
  00108E  201f                 move.l   (a7)+, d0
  001090  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  001094  2d40ffe8             move.l   d0, -$18(a6)
  001098  206efff4             movea.l  -$c(a6), a0
  00109C  2050                 movea.l  (a0), a0
  00109E  1028000d             move.b   $d(a0), d0
  0010A2  0280000000ff         andi.l   #$ff, d0
  0010A8  2d40ffd8             move.l   d0, -$28(a6)
  0010AC  2d7c00000001ffe4     move.l   #$1, -$1c(a6)
  0010B4  42aeffdc             clr.l    -$24(a6)

loc_10B8:
  0010B8  202effd8             move.l   -$28(a6), d0
  0010BC  5380                 subq.l   #$1, d0
  0010BE  b0aeffdc             cmp.l    -$24(a6), d0
  0010C2  6f000026             ble.w    loc_10EA
  0010C6  206efff4             movea.l  -$c(a6), a0
  0010CA  2050                 movea.l  (a0), a0
  0010CC  202effdc             move.l   -$24(a6), d0
  0010D0  e588                 lsl.l    #$2, d0
  0010D2  d1c0                 adda.l   d0, a0
  0010D4  20280010             move.l   $10(a0), d0
  0010D8  222effe4             move.l   -$1c(a6), d1
  0010DC  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0010E0  2d41ffe4             move.l   d1, -$1c(a6)
  0010E4  52aeffdc             addq.l   #$1, -$24(a6)
  0010E8  60ce                 bra.b    loc_10B8

loc_10EA:
  0010EA  206efff4             movea.l  -$c(a6), a0
  0010EE  2050                 movea.l  (a0), a0
  0010F0  202effdc             move.l   -$24(a6), d0
  0010F4  e588                 lsl.l    #$2, d0
  0010F6  d1c0                 adda.l   d0, a0
  0010F8  20280010             move.l   $10(a0), d0
  0010FC  5380                 subq.l   #$1, d0
  0010FE  2d40ffe0             move.l   d0, -$20(a6)
  001102  206efff4             movea.l  -$c(a6), a0
  001106  2050                 movea.l  (a0), a0
  001108  1028000c             move.b   $c(a0), d0
  00110C  024000ff             andi.w   #$ff, d0
  001110  41edfba2             lea.l    -$45e(a5), a0
  001114  02800000ffff         andi.l   #$ffff, d0
  00111A  d1c0                 adda.l   d0, a0
  00111C  1010                 move.b   (a0), d0
  00111E  4880                 ext.w    d0
  001120  48c0                 ext.l    d0
  001122  2d40ffd4             move.l   d0, -$2c(a6)
  001126  206efff4             movea.l  -$c(a6), a0
  00112A  a029                 _HLock                                   ; trap $A029
  00112C  206efff4             movea.l  -$c(a6), a0
  001130  2050                 movea.l  (a0), a0
  001132  226efff4             movea.l  -$c(a6), a1
  001136  2251                 movea.l  (a1), a1
  001138  1029000d             move.b   $d(a1), d0
  00113C  e508                 lsl.b    #$2, d0
  00113E  024000ff             andi.w   #$ff, d0
  001142  02800000ffff         andi.l   #$ffff, d0
  001148  d1c0                 adda.l   d0, a0
  00114A  d1fc00000010         adda.l   #$10, a0
  001150  2d48ffc2             move.l   a0, -$3e(a6)

loc_1154:
  001154  53aeffe4             subq.l   #$1, -$1c(a6)
  001158  202effe4             move.l   -$1c(a6), d0
  00115C  5280                 addq.l   #$1, d0
  00115E  4a80                 tst.l    d0
  001160  67000082             beq.w    loc_11E4
  001164  2d6effc2ffbe         move.l   -$3e(a6), -$42(a6)
  00116A  202effe0             move.l   -$20(a6), d0
  00116E  222effd4             move.l   -$2c(a6), d1
  001172  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001176  206effbe             movea.l  -$42(a6), a0
  00117A  d1c1                 adda.l   d1, a0
  00117C  2d48ffba             move.l   a0, -$46(a6)

loc_1180:
  001180  206effba             movea.l  -$46(a6), a0
  001184  d1eeffd4             adda.l   -$2c(a6), a0
  001188  b1eeffbe             cmpa.l   -$42(a6), a0
  00118C  6300003e             bls.w    loc_11CC
  001190  206effbe             movea.l  -$42(a6), a0
  001194  43eeffc6             lea.l    -$3a(a6), a1
  001198  202effd4             move.l   -$2c(a6), d0
  00119C  a02e                 _BlockMove                               ; trap $A02E
  00119E  206effba             movea.l  -$46(a6), a0
  0011A2  226effbe             movea.l  -$42(a6), a1
  0011A6  202effd4             move.l   -$2c(a6), d0
  0011AA  a02e                 _BlockMove                               ; trap $A02E
  0011AC  41eeffc6             lea.l    -$3a(a6), a0
  0011B0  226effba             movea.l  -$46(a6), a1
  0011B4  202effd4             move.l   -$2c(a6), d0
  0011B8  a02e                 _BlockMove                               ; trap $A02E
  0011BA  202effd4             move.l   -$2c(a6), d0
  0011BE  d1aeffbe             add.l    d0, -$42(a6)
  0011C2  202effd4             move.l   -$2c(a6), d0
  0011C6  91aeffba             sub.l    d0, -$46(a6)
  0011CA  60b4                 bra.b    loc_1180

loc_11CC:
  0011CC  202effe0             move.l   -$20(a6), d0
  0011D0  5280                 addq.l   #$1, d0
  0011D2  222effd4             move.l   -$2c(a6), d1
  0011D6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0011DA  2001                 move.l   d1, d0
  0011DC  d1aeffc2             add.l    d0, -$3e(a6)
  0011E0  6000ff72             bra.w    loc_1154

loc_11E4:
  0011E4  206efff4             movea.l  -$c(a6), a0
  0011E8  a02a                 _HUnlock                                 ; trap $A02A
  0011EA  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  0011F0  202effd0             move.l   -$30(a6), d0
  0011F4  4efa004e             jmp      loc_1244(pc)

loc_11F8:
  0011F8  486efff4             pea.l    -$c(a6)
  0011FC  201f                 move.l   (a7)+, d0
  0011FE  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  001202  2d40ffe8             move.l   d0, -$18(a6)
  001206  2e2effe8             move.l   -$18(a6), d7
  00120A  67000006             beq.w    loc_1212
  00120E  6000f60e             bra.w    loc_081E

loc_1212:
  001212  202effec             move.l   -$14(a6), d0
  001216  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00121A  4efa003c             jmp      loc_1258(pc)

loc_121E:
  00121E  486efff4             pea.l    -$c(a6)
  001222  201f                 move.l   (a7)+, d0
  001224  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  001228  2d40ffe8             move.l   d0, -$18(a6)
  00122C  2e2effe8             move.l   -$18(a6), d7
  001230  67000006             beq.w    loc_1238
  001234  6000f5e8             bra.w    loc_081E

loc_1238:
  001238  202effec             move.l   -$14(a6), d0
  00123C  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001240  4efa0016             jmp      loc_1258(pc)

loc_1244:
  001244  0680fffffffc         addi.l   #$fffffffc, d0
  00124A  67ac                 beq.b    loc_11F8
  00124C  5180                 subq.l   #$8, d0
  00124E  67ce                 beq.b    loc_121E
  001250  5380                 subq.l   #$1, d0
  001252  67a4                 beq.b    loc_11F8
  001254  5380                 subq.l   #$1, d0
  001256  67c6                 beq.b    loc_121E

loc_1258:
  001258  206efff4             movea.l  -$c(a6), a0
  00125C  b1eefff0             cmpa.l   -$10(a6), a0
  001260  67000012             beq.w    loc_1274
  001264  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001268  202efff4             move.l   -$c(a6), d0
  00126C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001270  2d40ffe8             move.l   d0, -$18(a6)

loc_1274:
  001274  202effe8             move.l   -$18(a6), d0
  001278  6000fd2a             bra.w    loc_0FA4

sub_127C:
  00127C  4e56ffac             link.w   a6, #$ffac
  001280  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001286  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  00128C  486efff4             pea.l    -$c(a6)
  001290  201f                 move.l   (a7)+, d0
  001292  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  001296  2d40ffe8             move.l   d0, -$18(a6)
  00129A  2e2effe8             move.l   -$18(a6), d7
  00129E  6700000a             beq.w    loc_12AA
  0012A2  202effe8             move.l   -$18(a6), d0

loc_12A6:
  0012A6  4e5e                 unlk     a6
  0012A8  4e75                 rts

loc_12AA:
  0012AA  206efff4             movea.l  -$c(a6), a0
  0012AE  a029                 _HLock                                   ; trap $A029
  0012B0  206efff4             movea.l  -$c(a6), a0
  0012B4  2050                 movea.l  (a0), a0
  0012B6  226efff4             movea.l  -$c(a6), a1
  0012BA  2251                 movea.l  (a1), a1
  0012BC  1029000d             move.b   $d(a1), d0
  0012C0  e508                 lsl.b    #$2, d0
  0012C2  024000ff             andi.w   #$ff, d0
  0012C6  02800000ffff         andi.l   #$ffff, d0
  0012CC  d1c0                 adda.l   d0, a0
  0012CE  d1fc00000010         adda.l   #$10, a0
  0012D4  2d48ffec             move.l   a0, -$14(a6)
  0012D8  206effec             movea.l  -$14(a6), a0
  0012DC  d1fc0000000e         adda.l   #$e, a0
  0012E2  2d48ffd8             move.l   a0, -$28(a6)
  0012E6  206effec             movea.l  -$14(a6), a0
  0012EA  30280004             move.w   $4(a0), d0
  0012EE  48c0                 ext.l    d0
  0012F0  2d40ffe4             move.l   d0, -$1c(a6)
  0012F4  206effec             movea.l  -$14(a6), a0
  0012F8  226effec             movea.l  -$14(a6), a1
  0012FC  3028000a             move.w   $a(a0), d0
  001300  90690006             sub.w    $6(a1), d0
  001304  48c0                 ext.l    d0
  001306  2d40ffe0             move.l   d0, -$20(a6)
  00130A  202effe0             move.l   -$20(a6), d0
  00130E  5380                 subq.l   #$1, d0
  001310  222effe4             move.l   -$1c(a6), d1
  001314  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001318  206effd8             movea.l  -$28(a6), a0
  00131C  d1c1                 adda.l   d1, a0
  00131E  2d48ffd4             move.l   a0, -$2c(a6)
  001322  202effe4             move.l   -$1c(a6), d0
  001326  a11e                 _NewPtr                                  ; trap $A11E
  001328  2d48ffdc             move.l   a0, -$24(a6)
  00132C  2e2effdc             move.l   -$24(a6), d7
  001330  6600000e             bne.w    loc_1340
  001334  206efff4             movea.l  -$c(a6), a0
  001338  a02a                 _HUnlock                                 ; trap $A02A
  00133A  7003                 moveq    #$3, d0
  00133C  6000ff68             bra.w    loc_12A6

loc_1340:
  001340  202effe0             move.l   -$20(a6), d0
  001344  e280                 asr.l    #$1, d0
  001346  2d40ffe0             move.l   d0, -$20(a6)

loc_134A:
  00134A  53aeffe0             subq.l   #$1, -$20(a6)
  00134E  202effe0             move.l   -$20(a6), d0
  001352  5280                 addq.l   #$1, d0
  001354  4a80                 tst.l    d0
  001356  6700003e             beq.w    loc_1396
  00135A  206effd8             movea.l  -$28(a6), a0
  00135E  226effdc             movea.l  -$24(a6), a1
  001362  202effe4             move.l   -$1c(a6), d0
  001366  a02e                 _BlockMove                               ; trap $A02E
  001368  206effd4             movea.l  -$2c(a6), a0
  00136C  226effd8             movea.l  -$28(a6), a1
  001370  202effe4             move.l   -$1c(a6), d0
  001374  a02e                 _BlockMove                               ; trap $A02E
  001376  206effdc             movea.l  -$24(a6), a0
  00137A  226effd4             movea.l  -$2c(a6), a1
  00137E  202effe4             move.l   -$1c(a6), d0
  001382  a02e                 _BlockMove                               ; trap $A02E
  001384  202effe4             move.l   -$1c(a6), d0
  001388  d1aeffd8             add.l    d0, -$28(a6)
  00138C  202effe4             move.l   -$1c(a6), d0
  001390  91aeffd4             sub.l    d0, -$2c(a6)
  001394  60b4                 bra.b    loc_134A

loc_1396:
  001396  206efff4             movea.l  -$c(a6), a0
  00139A  a02a                 _HUnlock                                 ; trap $A02A
  00139C  206effdc             movea.l  -$24(a6), a0
  0013A0  a01f                 _DisposePtr                              ; trap $A01F
  0013A2  206efff0             movea.l  -$10(a6), a0
  0013A6  b1eefff4             cmpa.l   -$c(a6), a0
  0013AA  67000012             beq.w    loc_13BE
  0013AE  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0013B2  202efff4             move.l   -$c(a6), d0
  0013B6  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0013BA  2d40ffe8             move.l   d0, -$18(a6)

loc_13BE:
  0013BE  202effe8             move.l   -$18(a6), d0
  0013C2  6000fee2             bra.w    loc_12A6

JT183:
  0013C6  4e56ffbc             link.w   a6, #$ffbc
  0013CA  2d4efffc             move.l   a6, -$4(a6)
  0013CE  486efff4             pea.l    -$c(a6)
  0013D2  201f                 move.l   (a7)+, d0
  0013D4  4281                 clr.l    d1
  0013D6  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0013DA  2d40fff0             move.l   d0, -$10(a6)
  0013DE  2e2efff0             move.l   -$10(a6), d7
  0013E2  6700000a             beq.w    loc_13EE
  0013E6  202efff0             move.l   -$10(a6), d0

loc_13EA:
  0013EA  4e5e                 unlk     a6
  0013EC  4e75                 rts

loc_13EE:
  0013EE  486efff4             pea.l    -$c(a6)
  0013F2  201f                 move.l   (a7)+, d0
  0013F4  4ead0572             jsr      $572(a5)                        ; -> CODE 16 JT170
  0013F8  2d40fff0             move.l   d0, -$10(a6)
  0013FC  2e2efff0             move.l   -$10(a6), d7
  001400  67000008             beq.w    loc_140A
  001404  202efff0             move.l   -$10(a6), d0
  001408  60e0                 bra.b    loc_13EA

loc_140A:
  00140A  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00140E  2d40fff0             move.l   d0, -$10(a6)
  001412  3d7cfff9ffe8         move.w   #$fff9, -$18(a6)
  001418  2d6efff4ffe4         move.l   -$c(a6), -$1c(a6)
  00141E  206efff4             movea.l  -$c(a6), a0
  001422  2050                 movea.l  (a0), a0
  001424  08a800070004         bclr.b   #$7, $4(a0)
  00142A  206efff4             movea.l  -$c(a6), a0
  00142E  a029                 _HLock                                   ; trap $A029
  001430  206efff4             movea.l  -$c(a6), a0
  001434  2050                 movea.l  (a0), a0
  001436  2d680010ffea         move.l   $10(a0), -$16(a6)
  00143C  206efff4             movea.l  -$c(a6), a0
  001440  2050                 movea.l  (a0), a0
  001442  226efff4             movea.l  -$c(a6), a1
  001446  2251                 movea.l  (a1), a1
  001448  1029000d             move.b   $d(a1), d0
  00144C  e508                 lsl.b    #$2, d0
  00144E  024000ff             andi.w   #$ff, d0
  001452  02800000ffff         andi.l   #$ffff, d0
  001458  d1c0                 adda.l   d0, a0
  00145A  43edf130             lea.l    -$ed0(a5), a1
  00145E  302df12e             move.w   -$ed2(a5), d0
  001462  c1fc019a             muls.w   #$19a, d0
  001466  d3c0                 adda.l   d0, a1
  001468  d1fc00000010         adda.l   #$10, a0
  00146E  23480194             move.l   a0, $194(a1)
  001472  41edf130             lea.l    -$ed0(a5), a0
  001476  302df12e             move.w   -$ed2(a5), d0
  00147A  c1fc019a             muls.w   #$19a, d0
  00147E  d1c0                 adda.l   d0, a0
  001480  20680194             movea.l  $194(a0), a0
  001484  d1eeffea             adda.l   -$16(a6), a0
  001488  43edf130             lea.l    -$ed0(a5), a1
  00148C  302df12e             move.w   -$ed2(a5), d0
  001490  c1fc019a             muls.w   #$19a, d0
  001494  d3c0                 adda.l   d0, a1
  001496  5388                 subq.l   #$1, a0
  001498  23480190             move.l   a0, $190(a1)
  00149C  41edf130             lea.l    -$ed0(a5), a0
  0014A0  302df12e             move.w   -$ed2(a5), d0
  0014A4  c1fc019a             muls.w   #$19a, d0
  0014A8  d1c0                 adda.l   d0, a0
  0014AA  1d68017fffee         move.b   $17f(a0), -$12(a6)
  0014B0  486effe4             pea.l    -$1c(a6)
  0014B4  201f                 move.l   (a7)+, d0
  0014B6  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  0014BA  2d40fff0             move.l   d0, -$10(a6)
  0014BE  41edf130             lea.l    -$ed0(a5), a0
  0014C2  302df12e             move.w   -$ed2(a5), d0
  0014C6  c1fc019a             muls.w   #$19a, d0
  0014CA  d1c0                 adda.l   d0, a0
  0014CC  08a800070198         bclr.b   #$7, $198(a0)
  0014D2  41edf130             lea.l    -$ed0(a5), a0
  0014D6  302df12e             move.w   -$ed2(a5), d0
  0014DA  c1fc019a             muls.w   #$19a, d0
  0014DE  d1c0                 adda.l   d0, a0
  0014E0  216effe40182         move.l   -$1c(a6), $182(a0)
  0014E6  216effe80186         move.l   -$18(a6), $186(a0)
  0014EC  216effec018a         move.l   -$14(a6), $18a(a0)
  0014F2  4280                 clr.l    d0
  0014F4  6000fef4             bra.w    loc_13EA

JT194:
  0014F8  4e56ff94             link.w   a6, #$ff94
  0014FC  2d4efffc             move.l   a6, -$4(a6)
  001500  486efff4             pea.l    -$c(a6)
  001504  201f                 move.l   (a7)+, d0
  001506  4281                 clr.l    d1
  001508  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00150C  2d40ffdc             move.l   d0, -$24(a6)
  001510  2e2effdc             move.l   -$24(a6), d7
  001514  6700000a             beq.w    loc_1520
  001518  202effdc             move.l   -$24(a6), d0

loc_151C:
  00151C  4e5e                 unlk     a6
  00151E  4e75                 rts

loc_1520:
  001520  206efff4             movea.l  -$c(a6), a0
  001524  2050                 movea.l  (a0), a0
  001526  1028000c             move.b   $c(a0), d0
  00152A  0280000000ff         andi.l   #$ff, d0
  001530  2d40ffbc             move.l   d0, -$44(a6)
  001534  202effbc             move.l   -$44(a6), d0
  001538  4efa0056             jmp      loc_1590(pc)

loc_153C:
  00153C  486efff4             pea.l    -$c(a6)
  001540  201f                 move.l   (a7)+, d0
  001542  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  001546  2d40ffdc             move.l   d0, -$24(a6)
  00154A  2e2effdc             move.l   -$24(a6), d7
  00154E  67000008             beq.w    loc_1558
  001552  202effdc             move.l   -$24(a6), d0
  001556  60c4                 bra.b    loc_151C

loc_1558:
  001558  486efff4             pea.l    -$c(a6)
  00155C  201f                 move.l   (a7)+, d0
  00155E  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  001562  2d40ffdc             move.l   d0, -$24(a6)
  001566  2e2effdc             move.l   -$24(a6), d7
  00156A  67000008             beq.w    loc_1574
  00156E  202effdc             move.l   -$24(a6), d0
  001572  60a8                 bra.b    loc_151C

loc_1574:
  001574  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001578  202efff4             move.l   -$c(a6), d0
  00157C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001580  4efa0024             jmp      loc_15A6(pc)

loc_1584:
  001584  4efa0020             jmp      loc_15A6(pc)

loc_1588:
  001588  42aeffbc             clr.l    -$44(a6)
  00158C  4efa0018             jmp      loc_15A6(pc)

loc_1590:
  001590  0680fffffffc         addi.l   #$fffffffc, d0
  001596  67ec                 beq.b    loc_1584
  001598  5180                 subq.l   #$8, d0
  00159A  67a0                 beq.b    loc_153C
  00159C  5380                 subq.l   #$1, d0
  00159E  67b8                 beq.b    loc_1558
  0015A0  5380                 subq.l   #$1, d0
  0015A2  67b4                 beq.b    loc_1558
  0015A4  60e2                 bra.b    loc_1588

loc_15A6:
  0015A6  206efff4             movea.l  -$c(a6), a0
  0015AA  2050                 movea.l  (a0), a0
  0015AC  1028000d             move.b   $d(a0), d0
  0015B0  0280000000ff         andi.l   #$ff, d0
  0015B6  2d40ffd8             move.l   d0, -$28(a6)
  0015BA  2e2effd8             move.l   -$28(a6), d7
  0015BE  66000008             bne.w    loc_15C8
  0015C2  4280                 clr.l    d0
  0015C4  6000ff56             bra.w    loc_151C

loc_15C8:
  0015C8  0cae00000002ffd8     cmpi.l   #$2, -$28(a6)
  0015D0  6f000008             ble.w    loc_15DA
  0015D4  7011                 moveq    #$11, d0
  0015D6  6000ff44             bra.w    loc_151C

loc_15DA:
  0015DA  202efff4             move.l   -$c(a6), d0
  0015DE  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0015E2  2d40ffd4             move.l   d0, -$2c(a6)
  0015E6  206efff4             movea.l  -$c(a6), a0
  0015EA  2050                 movea.l  (a0), a0
  0015EC  1028000c             move.b   $c(a0), d0
  0015F0  024000ff             andi.w   #$ff, d0
  0015F4  41edfba2             lea.l    -$45e(a5), a0
  0015F8  02800000ffff         andi.l   #$ffff, d0
  0015FE  d1c0                 adda.l   d0, a0
  001600  1010                 move.b   (a0), d0
  001602  4880                 ext.w    d0
  001604  48c0                 ext.l    d0
  001606  2d40ffd0             move.l   d0, -$30(a6)
  00160A  0cae00000001ffd8     cmpi.l   #$1, -$28(a6)
  001612  6600000e             bne.w    loc_1622
  001616  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  00161E  4efa000e             jmp      loc_162E(pc)

loc_1622:
  001622  206efff4             movea.l  -$c(a6), a0
  001626  2050                 movea.l  (a0), a0
  001628  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_162E:
  00162E  206efff4             movea.l  -$c(a6), a0
  001632  2050                 movea.l  (a0), a0
  001634  1428000c             move.b   $c(a0), d2
  001638  0282000000ff         andi.l   #$ff, d2
  00163E  486efff0             pea.l    -$10(a6)
  001642  201f                 move.l   (a7)+, d0
  001644  4281                 clr.l    d1
  001646  7602                 moveq    #$2, d3
  001648  282effd4             move.l   -$2c(a6), d4
  00164C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001650  2d40ffdc             move.l   d0, -$24(a6)
  001654  2e2effdc             move.l   -$24(a6), d7
  001658  6700000a             beq.w    loc_1664
  00165C  202effdc             move.l   -$24(a6), d0
  001660  6000feba             bra.w    loc_151C

loc_1664:
  001664  206efff4             movea.l  -$c(a6), a0
  001668  a029                 _HLock                                   ; trap $A029
  00166A  206efff0             movea.l  -$10(a6), a0
  00166E  a029                 _HLock                                   ; trap $A029
  001670  206efff4             movea.l  -$c(a6), a0
  001674  2050                 movea.l  (a0), a0
  001676  226efff4             movea.l  -$c(a6), a1
  00167A  2251                 movea.l  (a1), a1
  00167C  1029000d             move.b   $d(a1), d0
  001680  e508                 lsl.b    #$2, d0
  001682  024000ff             andi.w   #$ff, d0
  001686  02800000ffff         andi.l   #$ffff, d0
  00168C  d1c0                 adda.l   d0, a0
  00168E  d1fc00000010         adda.l   #$10, a0
  001694  2d48ffe8             move.l   a0, -$18(a6)
  001698  206efff0             movea.l  -$10(a6), a0
  00169C  2050                 movea.l  (a0), a0
  00169E  226efff0             movea.l  -$10(a6), a1
  0016A2  2251                 movea.l  (a1), a1
  0016A4  1029000d             move.b   $d(a1), d0
  0016A8  e508                 lsl.b    #$2, d0
  0016AA  024000ff             andi.w   #$ff, d0
  0016AE  02800000ffff         andi.l   #$ffff, d0
  0016B4  d1c0                 adda.l   d0, a0
  0016B6  d1fc00000010         adda.l   #$10, a0
  0016BC  2d48ffe4             move.l   a0, -$1c(a6)
  0016C0  0cae00000001ffd8     cmpi.l   #$1, -$28(a6)
  0016C8  6600003e             bne.w    loc_1708
  0016CC  206efff4             movea.l  -$c(a6), a0
  0016D0  2050                 movea.l  (a0), a0
  0016D2  226efff0             movea.l  -$10(a6), a1
  0016D6  2251                 movea.l  (a1), a1
  0016D8  236800100010         move.l   $10(a0), $10(a1)
  0016DE  206efff0             movea.l  -$10(a6), a0
  0016E2  2050                 movea.l  (a0), a0
  0016E4  217c000000010014     move.l   #$1, $14(a0)
  0016EC  206effe8             movea.l  -$18(a6), a0
  0016F0  226effe4             movea.l  -$1c(a6), a1
  0016F4  202effd0             move.l   -$30(a6), d0
  0016F8  222effd4             move.l   -$2c(a6), d1
  0016FC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001700  2001                 move.l   d1, d0
  001702  a02e                 _BlockMove                               ; trap $A02E
  001704  4efa011e             jmp      loc_1824(pc)

loc_1708:
  001708  206efff4             movea.l  -$c(a6), a0
  00170C  2050                 movea.l  (a0), a0
  00170E  226efff0             movea.l  -$10(a6), a1
  001712  2251                 movea.l  (a1), a1
  001714  236800140010         move.l   $14(a0), $10(a1)
  00171A  2d680014ffcc         move.l   $14(a0), -$34(a6)
  001720  206efff4             movea.l  -$c(a6), a0
  001724  2050                 movea.l  (a0), a0
  001726  226efff0             movea.l  -$10(a6), a1
  00172A  2251                 movea.l  (a1), a1
  00172C  236800100014         move.l   $10(a0), $14(a1)
  001732  2d680010ffc4         move.l   $10(a0), -$3c(a6)
  001738  42aeffc0             clr.l    -$40(a6)
  00173C  42aeffc8             clr.l    -$38(a6)
  001740  2d6effe4ffe0         move.l   -$1c(a6), -$20(a6)

loc_1746:
  001746  53aeffd4             subq.l   #$1, -$2c(a6)
  00174A  202effd4             move.l   -$2c(a6), d0
  00174E  5280                 addq.l   #$1, d0
  001750  4a80                 tst.l    d0
  001752  67000056             beq.w    loc_17AA
  001756  206effe8             movea.l  -$18(a6), a0
  00175A  226effe4             movea.l  -$1c(a6), a1
  00175E  202effd0             move.l   -$30(a6), d0
  001762  a02e                 _BlockMove                               ; trap $A02E
  001764  202effd0             move.l   -$30(a6), d0
  001768  d1aeffe8             add.l    d0, -$18(a6)
  00176C  52aeffc8             addq.l   #$1, -$38(a6)
  001770  202effc8             move.l   -$38(a6), d0
  001774  b0aeffcc             cmp.l    -$34(a6), d0
  001778  6d00000a             blt.w    loc_1784
  00177C  42aeffc8             clr.l    -$38(a6)
  001780  52aeffc0             addq.l   #$1, -$40(a6)

loc_1784:
  001784  202effc4             move.l   -$3c(a6), d0
  001788  222effc8             move.l   -$38(a6), d1
  00178C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001790  d2aeffc0             add.l    -$40(a6), d1
  001794  202effd0             move.l   -$30(a6), d0
  001798  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00179C  2001                 move.l   d1, d0
  00179E  206effe0             movea.l  -$20(a6), a0
  0017A2  d1c0                 adda.l   d0, a0
  0017A4  2d48ffe4             move.l   a0, -$1c(a6)
  0017A8  609c                 bra.b    loc_1746

loc_17AA:
  0017AA  2d6efff0ffec         move.l   -$10(a6), -$14(a6)
  0017B0  202effbc             move.l   -$44(a6), d0
  0017B4  4efa005a             jmp      loc_1810(pc)

loc_17B8:
  0017B8  206efff0             movea.l  -$10(a6), a0
  0017BC  a02a                 _HUnlock                                 ; trap $A02A
  0017BE  486efff0             pea.l    -$10(a6)
  0017C2  201f                 move.l   (a7)+, d0
  0017C4  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  0017C8  2d40ffdc             move.l   d0, -$24(a6)
  0017CC  2e2effdc             move.l   -$24(a6), d7
  0017D0  67000006             beq.w    loc_17D8
  0017D4  6000f048             bra.w    loc_081E

loc_17D8:
  0017D8  202effec             move.l   -$14(a6), d0
  0017DC  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0017E0  4efa0042             jmp      loc_1824(pc)

loc_17E4:
  0017E4  206efff0             movea.l  -$10(a6), a0
  0017E8  a02a                 _HUnlock                                 ; trap $A02A
  0017EA  486efff0             pea.l    -$10(a6)
  0017EE  201f                 move.l   (a7)+, d0
  0017F0  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  0017F4  2d40ffdc             move.l   d0, -$24(a6)
  0017F8  2e2effdc             move.l   -$24(a6), d7
  0017FC  67000006             beq.w    loc_1804
  001800  6000f01c             bra.w    loc_081E

loc_1804:
  001804  202effec             move.l   -$14(a6), d0
  001808  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00180C  4efa0016             jmp      loc_1824(pc)

loc_1810:
  001810  0680fffffffc         addi.l   #$fffffffc, d0
  001816  67a0                 beq.b    loc_17B8
  001818  5180                 subq.l   #$8, d0
  00181A  67c8                 beq.b    loc_17E4
  00181C  5380                 subq.l   #$1, d0
  00181E  6798                 beq.b    loc_17B8
  001820  5380                 subq.l   #$1, d0
  001822  67c0                 beq.b    loc_17E4

loc_1824:
  001824  206efff4             movea.l  -$c(a6), a0
  001828  a02a                 _HUnlock                                 ; trap $A02A
  00182A  206efff0             movea.l  -$10(a6), a0
  00182E  a02a                 _HUnlock                                 ; trap $A02A
  001830  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001834  202efff0             move.l   -$10(a6), d0
  001838  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00183C  2d40ffdc             move.l   d0, -$24(a6)
  001840  202effdc             move.l   -$24(a6), d0
  001844  6000fcd6             bra.w    loc_151C

JT188:
  001848  4e56ffb8             link.w   a6, #$ffb8
  00184C  2d4efffc             move.l   a6, -$4(a6)
  001850  486efff4             pea.l    -$c(a6)
  001854  201f                 move.l   (a7)+, d0
  001856  4281                 clr.l    d1
  001858  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00185C  2d40ffe8             move.l   d0, -$18(a6)
  001860  2e2effe8             move.l   -$18(a6), d7
  001864  6700000a             beq.w    loc_1870
  001868  202effe8             move.l   -$18(a6), d0

loc_186C:
  00186C  4e5e                 unlk     a6
  00186E  4e75                 rts

loc_1870:
  001870  206efff4             movea.l  -$c(a6), a0
  001874  2050                 movea.l  (a0), a0
  001876  0c280001000d         cmpi.b   #$1, $d(a0)
  00187C  67000006             beq.w    loc_1884
  001880  7008                 moveq    #$8, d0
  001882  60e8                 bra.b    loc_186C

loc_1884:
  001884  202efff4             move.l   -$c(a6), d0
  001888  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00188C  2d40ffe4             move.l   d0, -$1c(a6)
  001890  486effec             pea.l    -$14(a6)
  001894  201f                 move.l   (a7)+, d0
  001896  7201                 moveq    #$1, d1
  001898  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00189C  2d40ffe8             move.l   d0, -$18(a6)
  0018A0  2e2effe8             move.l   -$18(a6), d7
  0018A4  67000008             beq.w    loc_18AE
  0018A8  202effe8             move.l   -$18(a6), d0
  0018AC  60be                 bra.b    loc_186C

loc_18AE:
  0018AE  206effec             movea.l  -$14(a6), a0
  0018B2  2050                 movea.l  (a0), a0
  0018B4  1028000d             move.b   $d(a0), d0
  0018B8  0280000000ff         andi.l   #$ff, d0
  0018BE  b0aeffe4             cmp.l    -$1c(a6), d0
  0018C2  67000006             beq.w    loc_18CA
  0018C6  7009                 moveq    #$9, d0
  0018C8  60a2                 bra.b    loc_186C

loc_18CA:
  0018CA  0cae00000002ffe4     cmpi.l   #$2, -$1c(a6)
  0018D2  6f000006             ble.w    loc_18DA
  0018D6  7011                 moveq    #$11, d0
  0018D8  6092                 bra.b    loc_186C

loc_18DA:
  0018DA  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  0018E0  486efff4             pea.l    -$c(a6)
  0018E4  201f                 move.l   (a7)+, d0
  0018E6  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0018EA  2d40ffe8             move.l   d0, -$18(a6)
  0018EE  2e2effe8             move.l   -$18(a6), d7
  0018F2  6700000a             beq.w    loc_18FE
  0018F6  202effe8             move.l   -$18(a6), d0
  0018FA  6000ff70             bra.w    loc_186C

loc_18FE:
  0018FE  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001902  2d40ffe8             move.l   d0, -$18(a6)
  001906  2e2effe8             move.l   -$18(a6), d7
  00190A  67000006             beq.w    loc_1912
  00190E  4efa00bc             jmp      loc_19CC(pc)

loc_1912:
  001912  41edf130             lea.l    -$ed0(a5), a0
  001916  302df12e             move.w   -$ed2(a5), d0
  00191A  c1fc019a             muls.w   #$19a, d0
  00191E  d1c0                 adda.l   d0, a0
  001920  2d68013effe0         move.l   $13e(a0), -$20(a6)
  001926  0cae00000002ffe4     cmpi.l   #$2, -$1c(a6)
  00192E  6600006a             bne.w    loc_199A
  001932  206efff4             movea.l  -$c(a6), a0
  001936  2050                 movea.l  (a0), a0
  001938  20280014             move.l   $14(a0), d0
  00193C  b0aeffe0             cmp.l    -$20(a6), d0
  001940  6610                 bne.b    loc_1952
  001942  206efff4             movea.l  -$c(a6), a0
  001946  2050                 movea.l  (a0), a0
  001948  202effe0             move.l   -$20(a6), d0
  00194C  5280                 addq.l   #$1, d0
  00194E  b0a80018             cmp.l    $18(a0), d0

loc_1952:
  001952  6600000a             bne.w    loc_195E
  001956  42aeffe8             clr.l    -$18(a6)
  00195A  4efa003a             jmp      loc_1996(pc)

loc_195E:
  00195E  206efff4             movea.l  -$c(a6), a0
  001962  2050                 movea.l  (a0), a0
  001964  202effe0             move.l   -$20(a6), d0
  001968  5280                 addq.l   #$1, d0
  00196A  b0a80014             cmp.l    $14(a0), d0
  00196E  660e                 bne.b    loc_197E
  001970  206efff4             movea.l  -$c(a6), a0
  001974  2050                 movea.l  (a0), a0
  001976  20280018             move.l   $18(a0), d0
  00197A  b0aeffe0             cmp.l    -$20(a6), d0

loc_197E:
  00197E  6600000e             bne.w    loc_198E
  001982  4ebafb74             jsr      JT194(pc)
  001986  2d40ffe8             move.l   d0, -$18(a6)
  00198A  4efa000a             jmp      loc_1996(pc)

loc_198E:
  00198E  2d7c0000000cffe8     move.l   #$c, -$18(a6)

loc_1996:
  001996  4efa0034             jmp      loc_19CC(pc)

loc_199A:
  00199A  0cae00000001ffe4     cmpi.l   #$1, -$1c(a6)
  0019A2  66000028             bne.w    loc_19CC
  0019A6  206efff4             movea.l  -$c(a6), a0
  0019AA  2050                 movea.l  (a0), a0
  0019AC  20280014             move.l   $14(a0), d0
  0019B0  b0aeffe0             cmp.l    -$20(a6), d0
  0019B4  6600000e             bne.w    loc_19C4
  0019B8  4ebafb3e             jsr      JT194(pc)
  0019BC  2d40ffe8             move.l   d0, -$18(a6)
  0019C0  4efa000a             jmp      loc_19CC(pc)

loc_19C4:
  0019C4  2d7c0000000cffe8     move.l   #$c, -$18(a6)

loc_19CC:
  0019CC  206efff0             movea.l  -$10(a6), a0
  0019D0  b1eefff4             cmpa.l   -$c(a6), a0
  0019D4  6700000a             beq.w    loc_19E0
  0019D8  202efff4             move.l   -$c(a6), d0
  0019DC  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_19E0:
  0019E0  202effe8             move.l   -$18(a6), d0
  0019E4  6000fe86             bra.w    loc_186C

JT193:
  0019E8  4e56ffc4             link.w   a6, #$ffc4
  0019EC  2d4efffc             move.l   a6, -$4(a6)
  0019F0  486efff4             pea.l    -$c(a6)
  0019F4  201f                 move.l   (a7)+, d0
  0019F6  4281                 clr.l    d1
  0019F8  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0019FC  2d40ffec             move.l   d0, -$14(a6)
  001A00  2e2effec             move.l   -$14(a6), d7
  001A04  6700000a             beq.w    loc_1A10
  001A08  202effec             move.l   -$14(a6), d0

loc_1A0C:
  001A0C  4e5e                 unlk     a6
  001A0E  4e75                 rts

loc_1A10:
  001A10  206efff4             movea.l  -$c(a6), a0
  001A14  2050                 movea.l  (a0), a0
  001A16  1028000c             move.b   $c(a0), d0
  001A1A  4efa0016             jmp      loc_1A32(pc)

loc_1A1E:
  001A1E  206efff4             movea.l  -$c(a6), a0
  001A22  2050                 movea.l  (a0), a0
  001A24  117c000e000c         move.b   #$e, $c(a0)

loc_1A2A:
  001A2A  4280                 clr.l    d0
  001A2C  60de                 bra.b    loc_1A0C
  001A2E  4efa0014             jmp      loc_1A44(pc)

loc_1A32:
  001A32  0c00000c             cmpi.b   #$c, d0
  001A36  67f2                 beq.b    loc_1A2A
  001A38  0c00000d             cmpi.b   #$d, d0
  001A3C  67e0                 beq.b    loc_1A1E
  001A3E  0c00000e             cmpi.b   #$e, d0
  001A42  67e6                 beq.b    loc_1A2A

loc_1A44:
  001A44  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  001A4A  486efff4             pea.l    -$c(a6)
  001A4E  201f                 move.l   (a7)+, d0
  001A50  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  001A54  2d40ffec             move.l   d0, -$14(a6)
  001A58  2e2effec             move.l   -$14(a6), d7
  001A5C  67000008             beq.w    loc_1A66
  001A60  202effec             move.l   -$14(a6), d0
  001A64  60a6                 bra.b    loc_1A0C

loc_1A66:
  001A66  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001A6A  202efff4             move.l   -$c(a6), d0
  001A6E  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001A72  2d40ffec             move.l   d0, -$14(a6)
  001A76  202effec             move.l   -$14(a6), d0
  001A7A  6090                 bra.b    loc_1A0C
