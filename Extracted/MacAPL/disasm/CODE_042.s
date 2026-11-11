; CODE 42  (1336 bytes; first jump-table entry at A5+$0A20, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT321:
  000000  4e56ff8c             link.w   a6, #$ff8c
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffd4             move.l   d0, -$2c(a6)
  000018  2e2effd4             move.l   -$2c(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effd4             move.l   -$2c(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  486efff0             pea.l    -$10(a6)
  00002C  201f                 move.l   (a7)+, d0
  00002E  7201                 moveq    #$1, d1
  000030  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000034  2d40ffd4             move.l   d0, -$2c(a6)
  000038  2e2effd4             move.l   -$2c(a6), d7
  00003C  67000008             beq.w    loc_0046
  000040  202effd4             move.l   -$2c(a6), d0
  000044  60de                 bra.b    loc_0024

loc_0046:
  000046  206efff0             movea.l  -$10(a6), a0
  00004A  2050                 movea.l  (a0), a0
  00004C  1028000c             move.b   $c(a0), d0
  000050  0280000000ff         andi.l   #$ff, d0
  000056  2d40ffb4             move.l   d0, -$4c(a6)
  00005A  202effb4             move.l   -$4c(a6), d0
  00005E  4efa004c             jmp      loc_00AC(pc)

loc_0062:
  000062  486efff0             pea.l    -$10(a6)
  000066  201f                 move.l   (a7)+, d0
  000068  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  00006C  2d40ffd4             move.l   d0, -$2c(a6)
  000070  2e2effd4             move.l   -$2c(a6), d7
  000074  67000008             beq.w    loc_007E
  000078  202effd4             move.l   -$2c(a6), d0
  00007C  60a6                 bra.b    loc_0024

loc_007E:
  00007E  486efff4             pea.l    -$c(a6)
  000082  201f                 move.l   (a7)+, d0
  000084  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  000088  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00008C  202efff0             move.l   -$10(a6), d0
  000090  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000094  202efff4             move.l   -$c(a6), d0
  000098  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00009C  4efa0024             jmp      loc_00C2(pc)

loc_00A0:
  0000A0  4efa0020             jmp      loc_00C2(pc)

loc_00A4:
  0000A4  42aeffb4             clr.l    -$4c(a6)
  0000A8  4efa0018             jmp      loc_00C2(pc)

loc_00AC:
  0000AC  0680fffffffc         addi.l   #$fffffffc, d0
  0000B2  67ec                 beq.b    loc_00A0
  0000B4  048000000009         subi.l   #$9, d0
  0000BA  67a6                 beq.b    loc_0062
  0000BC  5380                 subq.l   #$1, d0
  0000BE  67a2                 beq.b    loc_0062
  0000C0  60e2                 bra.b    loc_00A4

loc_00C2:
  0000C2  206efff4             movea.l  -$c(a6), a0
  0000C6  2d50ffe4             move.l   (a0), -$1c(a6)
  0000CA  206effe4             movea.l  -$1c(a6), a0
  0000CE  1028000d             move.b   $d(a0), d0
  0000D2  0280000000ff         andi.l   #$ff, d0
  0000D8  2d40ffbc             move.l   d0, -$44(a6)
  0000DC  0cae00000001ffbc     cmpi.l   #$1, -$44(a6)
  0000E4  6f000008             ble.w    loc_00EE
  0000E8  7008                 moveq    #$8, d0
  0000EA  6000ff38             bra.w    loc_0024

loc_00EE:
  0000EE  206effe4             movea.l  -$1c(a6), a0
  0000F2  1028000c             move.b   $c(a0), d0
  0000F6  0280000000ff         andi.l   #$ff, d0
  0000FC  2d40ffcc             move.l   d0, -$34(a6)
  000100  0cae00000002ffcc     cmpi.l   #$2, -$34(a6)
  000108  6708                 beq.b    loc_0112
  00010A  0cae00000003ffcc     cmpi.l   #$3, -$34(a6)

loc_0112:
  000112  6708                 beq.b    loc_011C
  000114  0cae00000004ffcc     cmpi.l   #$4, -$34(a6)

loc_011C:
  00011C  6708                 beq.b    loc_0126
  00011E  0cae0000000dffcc     cmpi.l   #$d, -$34(a6)

loc_0126:
  000126  6708                 beq.b    loc_0130
  000128  0cae0000000effcc     cmpi.l   #$e, -$34(a6)

loc_0130:
  000130  67000008             beq.w    loc_013A
  000134  700c                 moveq    #$c, d0
  000136  6000feec             bra.w    loc_0024

loc_013A:
  00013A  202efff4             move.l   -$c(a6), d0
  00013E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000142  2d40ffd0             move.l   d0, -$30(a6)
  000146  206efff0             movea.l  -$10(a6), a0
  00014A  2050                 movea.l  (a0), a0
  00014C  1428000c             move.b   $c(a0), d2
  000150  0282000000ff         andi.l   #$ff, d2
  000156  486effec             pea.l    -$14(a6)
  00015A  201f                 move.l   (a7)+, d0
  00015C  4281                 clr.l    d1
  00015E  262effd0             move.l   -$30(a6), d3
  000162  4284                 clr.l    d4
  000164  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000168  2d40ffd4             move.l   d0, -$2c(a6)
  00016C  2e2effd4             move.l   -$2c(a6), d7
  000170  6700000a             beq.w    loc_017C
  000174  202effd4             move.l   -$2c(a6), d0
  000178  6000feaa             bra.w    loc_0024

loc_017C:
  00017C  206effe4             movea.l  -$1c(a6), a0
  000180  226effe4             movea.l  -$1c(a6), a1
  000184  1029000d             move.b   $d(a1), d0
  000188  e508                 lsl.b    #$2, d0
  00018A  024000ff             andi.w   #$ff, d0
  00018E  02800000ffff         andi.l   #$ffff, d0
  000194  d1c0                 adda.l   d0, a0
  000196  d1fc00000010         adda.l   #$10, a0
  00019C  2d48ffd8             move.l   a0, -$28(a6)
  0001A0  206effec             movea.l  -$14(a6), a0
  0001A4  2d50ffe4             move.l   (a0), -$1c(a6)
  0001A8  2d7c00000001ffc4     move.l   #$1, -$3c(a6)
  0001B0  202effcc             move.l   -$34(a6), d0
  0001B4  4efa00f6             jmp      loc_02AC(pc)

loc_01B8:
  0001B8  42aeffc8             clr.l    -$38(a6)

loc_01BC:
  0001BC  202effc8             move.l   -$38(a6), d0
  0001C0  b0aeffd0             cmp.l    -$30(a6), d0
  0001C4  6c000046             bge.w    loc_020C
  0001C8  206effd8             movea.l  -$28(a6), a0
  0001CC  2e10                 move.l   (a0), d7
  0001CE  6c000010             bge.w    loc_01E0
  0001D2  202effec             move.l   -$14(a6), d0
  0001D6  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0001DA  700c                 moveq    #$c, d0
  0001DC  6000fe46             bra.w    loc_0024

loc_01E0:
  0001E0  206effd8             movea.l  -$28(a6), a0
  0001E4  226effe4             movea.l  -$1c(a6), a1
  0001E8  202effc8             move.l   -$38(a6), d0
  0001EC  e588                 lsl.l    #$2, d0
  0001EE  d3c0                 adda.l   d0, a1
  0001F0  23500010             move.l   (a0), $10(a1)
  0001F4  2010                 move.l   (a0), d0
  0001F6  222effc4             move.l   -$3c(a6), d1
  0001FA  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0001FE  2d41ffc4             move.l   d1, -$3c(a6)
  000202  58aeffd8             addq.l   #$4, -$28(a6)
  000206  52aeffc8             addq.l   #$1, -$38(a6)
  00020A  60b0                 bra.b    loc_01BC

loc_020C:
  00020C  4efa00be             jmp      loc_02CC(pc)

loc_0210:
  000210  42aeffc8             clr.l    -$38(a6)

loc_0214:
  000214  202effc8             move.l   -$38(a6), d0
  000218  b0aeffd0             cmp.l    -$30(a6), d0
  00021C  6c000036             bge.w    loc_0254
  000220  52aeffd8             addq.l   #$1, -$28(a6)
  000224  206effd8             movea.l  -$28(a6), a0
  000228  226effe4             movea.l  -$1c(a6), a1
  00022C  202effc8             move.l   -$38(a6), d0
  000230  e588                 lsl.l    #$2, d0
  000232  d3c0                 adda.l   d0, a1
  000234  1028ffff             move.b   -$1(a0), d0
  000238  0280000000ff         andi.l   #$ff, d0
  00023E  23400010             move.l   d0, $10(a1)
  000242  222effc4             move.l   -$3c(a6), d1
  000246  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  00024A  2d41ffc4             move.l   d1, -$3c(a6)
  00024E  52aeffc8             addq.l   #$1, -$38(a6)
  000252  60c0                 bra.b    loc_0214

loc_0254:
  000254  4efa0076             jmp      loc_02CC(pc)

loc_0258:
  000258  42aeffc8             clr.l    -$38(a6)

loc_025C:
  00025C  202effc8             move.l   -$38(a6), d0
  000260  b0aeffd0             cmp.l    -$30(a6), d0
  000264  6c000030             bge.w    loc_0296
  000268  202effd8             move.l   -$28(a6), d0
  00026C  222effc8             move.l   -$38(a6), d1
  000270  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000274  206effe4             movea.l  -$1c(a6), a0
  000278  222effc8             move.l   -$38(a6), d1
  00027C  e589                 lsl.l    #$2, d1
  00027E  d1c1                 adda.l   d1, a0
  000280  21400010             move.l   d0, $10(a0)
  000284  222effc4             move.l   -$3c(a6), d1
  000288  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  00028C  2d41ffc4             move.l   d1, -$3c(a6)
  000290  52aeffc8             addq.l   #$1, -$38(a6)
  000294  60c6                 bra.b    loc_025C

loc_0296:
  000296  4efa0034             jmp      loc_02CC(pc)

loc_029A:
  00029A  202effec             move.l   -$14(a6), d0
  00029E  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0002A2  7011                 moveq    #$11, d0
  0002A4  6000fd7e             bra.w    loc_0024
  0002A8  4efa0022             jmp      loc_02CC(pc)

loc_02AC:
  0002AC  0680fffffffe         addi.l   #$fffffffe, d0
  0002B2  6700ff04             beq.w    loc_01B8
  0002B6  5380                 subq.l   #$1, d0
  0002B8  67e0                 beq.b    loc_029A
  0002BA  5380                 subq.l   #$1, d0
  0002BC  6700ff52             beq.w    loc_0210
  0002C0  048000000009         subi.l   #$9, d0
  0002C6  6790                 beq.b    loc_0258
  0002C8  5380                 subq.l   #$1, d0
  0002CA  678c                 beq.b    loc_0258

loc_02CC:
  0002CC  2e2effc4             move.l   -$3c(a6), d7
  0002D0  6c000010             bge.w    loc_02E2
  0002D4  202effec             move.l   -$14(a6), d0
  0002D8  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0002DC  700c                 moveq    #$c, d0
  0002DE  6000fd44             bra.w    loc_0024

loc_02E2:
  0002E2  202effec             move.l   -$14(a6), d0
  0002E6  222effc4             move.l   -$3c(a6), d1
  0002EA  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  0002EE  2d40ffd4             move.l   d0, -$2c(a6)
  0002F2  2e2effd4             move.l   -$2c(a6), d7
  0002F6  67000012             beq.w    loc_030A
  0002FA  202effec             move.l   -$14(a6), d0
  0002FE  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000302  202effd4             move.l   -$2c(a6), d0
  000306  6000fd1c             bra.w    loc_0024

loc_030A:
  00030A  206efff0             movea.l  -$10(a6), a0
  00030E  2050                 movea.l  (a0), a0
  000310  226efff0             movea.l  -$10(a6), a1
  000314  2251                 movea.l  (a1), a1
  000316  1029000d             move.b   $d(a1), d0
  00031A  e508                 lsl.b    #$2, d0
  00031C  024000ff             andi.w   #$ff, d0
  000320  02800000ffff         andi.l   #$ffff, d0
  000326  d1c0                 adda.l   d0, a0
  000328  d1fc00000010         adda.l   #$10, a0
  00032E  2d48ffe0             move.l   a0, -$20(a6)
  000332  206effec             movea.l  -$14(a6), a0
  000336  2050                 movea.l  (a0), a0
  000338  226effec             movea.l  -$14(a6), a1
  00033C  2251                 movea.l  (a1), a1
  00033E  1029000d             move.b   $d(a1), d0
  000342  e508                 lsl.b    #$2, d0
  000344  024000ff             andi.w   #$ff, d0
  000348  02800000ffff         andi.l   #$ffff, d0
  00034E  d1c0                 adda.l   d0, a0
  000350  d1fc00000010         adda.l   #$10, a0
  000356  2d48ffdc             move.l   a0, -$24(a6)
  00035A  202efff0             move.l   -$10(a6), d0
  00035E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000362  2d40ffc0             move.l   d0, -$40(a6)
  000366  202effc0             move.l   -$40(a6), d0
  00036A  b0aeffc4             cmp.l    -$3c(a6), d0
  00036E  6f000008             ble.w    loc_0378
  000372  2d6effc4ffc0         move.l   -$3c(a6), -$40(a6)

loc_0378:
  000378  206efff0             movea.l  -$10(a6), a0
  00037C  2050                 movea.l  (a0), a0
  00037E  1028000c             move.b   $c(a0), d0
  000382  024000ff             andi.w   #$ff, d0
  000386  41edfba2             lea.l    -$45e(a5), a0
  00038A  02800000ffff         andi.l   #$ffff, d0
  000390  d1c0                 adda.l   d0, a0
  000392  1010                 move.b   (a0), d0
  000394  4880                 ext.w    d0
  000396  48c0                 ext.l    d0
  000398  2d40ffb8             move.l   d0, -$48(a6)
  00039C  202effb8             move.l   -$48(a6), d0
  0003A0  222effc0             move.l   -$40(a6), d1
  0003A4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003A8  2d41ffc8             move.l   d1, -$38(a6)

loc_03AC:
  0003AC  2e2effc4             move.l   -$3c(a6), d7
  0003B0  6f000022             ble.w    loc_03D4
  0003B4  206effe0             movea.l  -$20(a6), a0
  0003B8  226effdc             movea.l  -$24(a6), a1
  0003BC  202effc8             move.l   -$38(a6), d0
  0003C0  a02e                 _BlockMove                               ; trap $A02E
  0003C2  202effc8             move.l   -$38(a6), d0
  0003C6  d1aeffdc             add.l    d0, -$24(a6)
  0003CA  202effc0             move.l   -$40(a6), d0
  0003CE  91aeffc4             sub.l    d0, -$3c(a6)
  0003D2  60d8                 bra.b    loc_03AC

loc_03D4:
  0003D4  2d6effecffe8         move.l   -$14(a6), -$18(a6)
  0003DA  202effb4             move.l   -$4c(a6), d0
  0003DE  4efa0068             jmp      loc_0448(pc)

loc_03E2:
  0003E2  486effec             pea.l    -$14(a6)
  0003E6  201f                 move.l   (a7)+, d0
  0003E8  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  0003EC  2d40ffd4             move.l   d0, -$2c(a6)
  0003F0  2e2effd4             move.l   -$2c(a6), d7
  0003F4  6700000a             beq.w    loc_0400
  0003F8  202effd4             move.l   -$2c(a6), d0
  0003FC  6000fc26             bra.w    loc_0024

loc_0400:
  000400  202effe8             move.l   -$18(a6), d0
  000404  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000408  4efa0052             jmp      loc_045C(pc)

loc_040C:
  00040C  206effec             movea.l  -$14(a6), a0
  000410  2050                 movea.l  (a0), a0
  000412  0c280002000d         cmpi.b   #$2, $d(a0)
  000418  67000004             beq.w    loc_041E
  00041C  60c4                 bra.b    loc_03E2

loc_041E:
  00041E  486effec             pea.l    -$14(a6)
  000422  201f                 move.l   (a7)+, d0
  000424  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  000428  2d40ffd4             move.l   d0, -$2c(a6)
  00042C  2e2effd4             move.l   -$2c(a6), d7
  000430  6700000a             beq.w    loc_043C
  000434  202effd4             move.l   -$2c(a6), d0
  000438  6000fbea             bra.w    loc_0024

loc_043C:
  00043C  202effe8             move.l   -$18(a6), d0
  000440  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000444  4efa0016             jmp      loc_045C(pc)

loc_0448:
  000448  0680fffffffc         addi.l   #$fffffffc, d0
  00044E  6792                 beq.b    loc_03E2
  000450  048000000009         subi.l   #$9, d0
  000456  678a                 beq.b    loc_03E2
  000458  5380                 subq.l   #$1, d0
  00045A  67b0                 beq.b    loc_040C

loc_045C:
  00045C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000460  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000464  202effec             move.l   -$14(a6), d0
  000468  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00046C  4280                 clr.l    d0
  00046E  6000fbb4             bra.w    loc_0024

JT320:
  000472  4e56ffb4             link.w   a6, #$ffb4
  000476  2d4efffc             move.l   a6, -$4(a6)
  00047A  486efff4             pea.l    -$c(a6)
  00047E  201f                 move.l   (a7)+, d0
  000480  4281                 clr.l    d1
  000482  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000486  2d40ffe4             move.l   d0, -$1c(a6)
  00048A  2e2effe4             move.l   -$1c(a6), d7
  00048E  6700000a             beq.w    loc_049A
  000492  202effe4             move.l   -$1c(a6), d0

loc_0496:
  000496  4e5e                 unlk     a6
  000498  4e75                 rts

loc_049A:
  00049A  206efff4             movea.l  -$c(a6), a0
  00049E  2050                 movea.l  (a0), a0
  0004A0  1028000d             move.b   $d(a0), d0
  0004A4  0280000000ff         andi.l   #$ff, d0
  0004AA  2d40ffe0             move.l   d0, -$20(a6)
  0004AE  486efff0             pea.l    -$10(a6)
  0004B2  201f                 move.l   (a7)+, d0
  0004B4  4281                 clr.l    d1
  0004B6  7402                 moveq    #$2, d2
  0004B8  7601                 moveq    #$1, d3
  0004BA  282effe0             move.l   -$20(a6), d4
  0004BE  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0004C2  2d40ffe4             move.l   d0, -$1c(a6)
  0004C6  2e2effe4             move.l   -$1c(a6), d7
  0004CA  67000008             beq.w    loc_04D4
  0004CE  202effe4             move.l   -$1c(a6), d0
  0004D2  60c2                 bra.b    loc_0496

loc_04D4:
  0004D4  206efff4             movea.l  -$c(a6), a0
  0004D8  2d50ffec             move.l   (a0), -$14(a6)
  0004DC  206efff0             movea.l  -$10(a6), a0
  0004E0  2d50ffe8             move.l   (a0), -$18(a6)
  0004E4  42aeffdc             clr.l    -$24(a6)

loc_04E8:
  0004E8  202effdc             move.l   -$24(a6), d0
  0004EC  b0aeffe0             cmp.l    -$20(a6), d0
  0004F0  6c000028             bge.w    loc_051A
  0004F4  206effec             movea.l  -$14(a6), a0
  0004F8  202effdc             move.l   -$24(a6), d0
  0004FC  e588                 lsl.l    #$2, d0
  0004FE  d1c0                 adda.l   d0, a0
  000500  226effe8             movea.l  -$18(a6), a1
  000504  202effdc             move.l   -$24(a6), d0
  000508  5280                 addq.l   #$1, d0
  00050A  e588                 lsl.l    #$2, d0
  00050C  d3c0                 adda.l   d0, a1
  00050E  236800100010         move.l   $10(a0), $10(a1)
  000514  52aeffdc             addq.l   #$1, -$24(a6)
  000518  60ce                 bra.b    loc_04E8

loc_051A:
  00051A  206effe8             movea.l  -$18(a6), a0
  00051E  216effe00010         move.l   -$20(a6), $10(a0)
  000524  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000528  202efff0             move.l   -$10(a6), d0
  00052C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000530  202effe4             move.l   -$1c(a6), d0
  000534  6000ff60             bra.w    loc_0496
