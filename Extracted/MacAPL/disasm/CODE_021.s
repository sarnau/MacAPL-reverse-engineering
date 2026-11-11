; CODE 21  (7440 bytes; first jump-table entry at A5+$0700, 6 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT223:
  000000  4e56ff68             link.w   a6, #$ff68
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff0             pea.l    -$10(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffc8             move.l   d0, -$38(a6)
  000018  2e2effc8             move.l   -$38(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effc8             move.l   -$38(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  206efff0             movea.l  -$10(a6), a0
  00002C  2050                 movea.l  (a0), a0
  00002E  1028000c             move.b   $c(a0), d0
  000032  0280000000ff         andi.l   #$ff, d0
  000038  2d40ff98             move.l   d0, -$68(a6)
  00003C  202eff98             move.l   -$68(a6), d0
  000040  4efa0062             jmp      loc_00A4(pc)

loc_0044:
  000044  486efff0             pea.l    -$10(a6)
  000048  201f                 move.l   (a7)+, d0
  00004A  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  00004E  2d40ffc8             move.l   d0, -$38(a6)
  000052  2e2effc8             move.l   -$38(a6), d7
  000056  67000008             beq.w    loc_0060
  00005A  202effc8             move.l   -$38(a6), d0
  00005E  60c4                 bra.b    loc_0024

loc_0060:
  000060  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000064  202efff0             move.l   -$10(a6), d0
  000068  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68

loc_006C:
  00006C  486efff0             pea.l    -$10(a6)
  000070  201f                 move.l   (a7)+, d0
  000072  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  000076  2d40ffc8             move.l   d0, -$38(a6)
  00007A  2e2effc8             move.l   -$38(a6), d7
  00007E  67000008             beq.w    loc_0088
  000082  202effc8             move.l   -$38(a6), d0
  000086  609c                 bra.b    loc_0024

loc_0088:
  000088  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00008C  202efff0             move.l   -$10(a6), d0
  000090  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000094  4efa0024             jmp      loc_00BA(pc)

loc_0098:
  000098  4efa0020             jmp      loc_00BA(pc)

loc_009C:
  00009C  42aeff98             clr.l    -$68(a6)
  0000A0  4efa0018             jmp      loc_00BA(pc)

loc_00A4:
  0000A4  0680fffffffc         addi.l   #$fffffffc, d0
  0000AA  67ec                 beq.b    loc_0098
  0000AC  5180                 subq.l   #$8, d0
  0000AE  6794                 beq.b    loc_0044
  0000B0  5380                 subq.l   #$1, d0
  0000B2  67b8                 beq.b    loc_006C
  0000B4  5380                 subq.l   #$1, d0
  0000B6  67b4                 beq.b    loc_006C
  0000B8  60e2                 bra.b    loc_009C

loc_00BA:
  0000BA  206efff0             movea.l  -$10(a6), a0
  0000BE  a029                 _HLock                                   ; trap $A029
  0000C0  206efff0             movea.l  -$10(a6), a0
  0000C4  2d50ffdc             move.l   (a0), -$24(a6)
  0000C8  486efff4             pea.l    -$c(a6)
  0000CC  201f                 move.l   (a7)+, d0
  0000CE  7201                 moveq    #$1, d1
  0000D0  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0000D4  2d40ffc8             move.l   d0, -$38(a6)
  0000D8  2e2effc8             move.l   -$38(a6), d7
  0000DC  6700000a             beq.w    loc_00E8
  0000E0  202effc8             move.l   -$38(a6), d0
  0000E4  6000ff3e             bra.w    loc_0024

loc_00E8:
  0000E8  206efff4             movea.l  -$c(a6), a0
  0000EC  a029                 _HLock                                   ; trap $A029
  0000EE  206efff4             movea.l  -$c(a6), a0
  0000F2  2d50ffe0             move.l   (a0), -$20(a6)
  0000F6  206effdc             movea.l  -$24(a6), a0
  0000FA  1e28000d             move.b   $d(a0), d7
  0000FE  6600001e             bne.w    loc_011E

loc_0102:
  000102  2d7c00000008ffc8     move.l   #$8, -$38(a6)

loc_010A:
  00010A  206efff0             movea.l  -$10(a6), a0
  00010E  a02a                 _HUnlock                                 ; trap $A02A
  000110  206efff4             movea.l  -$c(a6), a0
  000114  a02a                 _HUnlock                                 ; trap $A02A
  000116  202effc8             move.l   -$38(a6), d0
  00011A  6000ff08             bra.w    loc_0024

loc_011E:
  00011E  206effdc             movea.l  -$24(a6), a0
  000122  1028000c             move.b   $c(a0), d0
  000126  024000ff             andi.w   #$ff, d0
  00012A  41edfba2             lea.l    -$45e(a5), a0
  00012E  02800000ffff         andi.l   #$ffff, d0
  000134  d1c0                 adda.l   d0, a0
  000136  1010                 move.b   (a0), d0
  000138  4880                 ext.w    d0
  00013A  48c0                 ext.l    d0
  00013C  2d40ffc4             move.l   d0, -$3c(a6)
  000140  206effe0             movea.l  -$20(a6), a0
  000144  1028000c             move.b   $c(a0), d0
  000148  0280000000ff         andi.l   #$ff, d0
  00014E  2d40ffbc             move.l   d0, -$44(a6)
  000152  0cae00000006ffbc     cmpi.l   #$6, -$44(a6)
  00015A  670000e8             beq.w    loc_0244
  00015E  2d7c00000001ffb8     move.l   #$1, -$48(a6)
  000166  206effdc             movea.l  -$24(a6), a0
  00016A  0c280001000d         cmpi.b   #$1, $d(a0)
  000170  67000004             beq.w    loc_0176
  000174  608c                 bra.b    loc_0102

loc_0176:
  000176  7014                 moveq    #$14, d0
  000178  a11e                 _NewPtr                                  ; trap $A11E
  00017A  2d48ff94             move.l   a0, -$6c(a6)
  00017E  2e2eff94             move.l   -$6c(a6), d7
  000182  6600000e             bne.w    loc_0192
  000186  2d7c00000003ffc8     move.l   #$3, -$38(a6)
  00018E  6000ff7a             bra.w    loc_010A

loc_0192:
  000192  206efff0             movea.l  -$10(a6), a0
  000196  2d50ffdc             move.l   (a0), -$24(a6)
  00019A  206efff4             movea.l  -$c(a6), a0
  00019E  a02a                 _HUnlock                                 ; trap $A02A
  0001A0  486efff4             pea.l    -$c(a6)
  0001A4  201f                 move.l   (a7)+, d0
  0001A6  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0001AA  2d40ffc8             move.l   d0, -$38(a6)
  0001AE  2e2effc8             move.l   -$38(a6), d7
  0001B2  67000014             beq.w    loc_01C8
  0001B6  206eff94             movea.l  -$6c(a6), a0
  0001BA  a01f                 _DisposePtr                              ; trap $A01F
  0001BC  2d7c0000000cffc8     move.l   #$c, -$38(a6)
  0001C4  6000ff44             bra.w    loc_010A

loc_01C8:
  0001C8  206efff4             movea.l  -$c(a6), a0
  0001CC  a029                 _HLock                                   ; trap $A029
  0001CE  206efff4             movea.l  -$c(a6), a0
  0001D2  2d50ffe0             move.l   (a0), -$20(a6)
  0001D6  206eff94             movea.l  -$6c(a6), a0
  0001DA  216efff4000c         move.l   -$c(a6), $c(a0)
  0001E0  206effe0             movea.l  -$20(a6), a0
  0001E4  226effe0             movea.l  -$20(a6), a1
  0001E8  1029000d             move.b   $d(a1), d0
  0001EC  e508                 lsl.b    #$2, d0
  0001EE  024000ff             andi.w   #$ff, d0
  0001F2  02800000ffff         andi.l   #$ffff, d0
  0001F8  d1c0                 adda.l   d0, a0
  0001FA  d1fc00000010         adda.l   #$10, a0
  000200  226eff94             movea.l  -$6c(a6), a1
  000204  2288                 move.l   a0, (a1)
  000206  206eff94             movea.l  -$6c(a6), a0
  00020A  216effc40010         move.l   -$3c(a6), $10(a0)
  000210  206effe0             movea.l  -$20(a6), a0
  000214  1028000d             move.b   $d(a0), d0
  000218  0280000000ff         andi.l   #$ff, d0
  00021E  2d40ffb4             move.l   d0, -$4c(a6)
  000222  202efff4             move.l   -$c(a6), d0
  000226  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00022A  2d40ffa8             move.l   d0, -$58(a6)
  00022E  206eff94             movea.l  -$6c(a6), a0
  000232  216effa80004         move.l   -$58(a6), $4(a0)
  000238  206eff94             movea.l  -$6c(a6), a0
  00023C  42a80008             clr.l    $8(a0)
  000240  4efa01c0             jmp      loc_0402(pc)

loc_0244:
  000244  206effe0             movea.l  -$20(a6), a0
  000248  0c280001000d         cmpi.b   #$1, $d(a0)
  00024E  6700000e             beq.w    loc_025E
  000252  2d7c0000000cffc8     move.l   #$c, -$38(a6)
  00025A  6000feae             bra.w    loc_010A

loc_025E:
  00025E  206effe0             movea.l  -$20(a6), a0
  000262  2d680010ffb8         move.l   $10(a0), -$48(a6)
  000268  206effdc             movea.l  -$24(a6), a0
  00026C  1028000d             move.b   $d(a0), d0
  000270  0280000000ff         andi.l   #$ff, d0
  000276  b0aeffb8             cmp.l    -$48(a6), d0
  00027A  6700000e             beq.w    loc_028A
  00027E  2d7c00000008ffc8     move.l   #$8, -$38(a6)
  000286  6000fe82             bra.w    loc_010A

loc_028A:
  00028A  7014                 moveq    #$14, d0
  00028C  222effb8             move.l   -$48(a6), d1
  000290  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000294  2001                 move.l   d1, d0
  000296  a11e                 _NewPtr                                  ; trap $A11E
  000298  2d48ff94             move.l   a0, -$6c(a6)
  00029C  2e2eff94             move.l   -$6c(a6), d7
  0002A0  6600000e             bne.w    loc_02B0
  0002A4  2d7c00000003ffc8     move.l   #$3, -$38(a6)
  0002AC  6000fe5c             bra.w    loc_010A

loc_02B0:
  0002B0  2d7c00000001ffa8     move.l   #$1, -$58(a6)
  0002B8  42aeffb4             clr.l    -$4c(a6)
  0002BC  2d6effc4ffa0         move.l   -$3c(a6), -$60(a6)
  0002C2  242effb8             move.l   -$48(a6), d2
  0002C6  5382                 subq.l   #$1, d2
  0002C8  202effe0             move.l   -$20(a6), d0
  0002CC  486effd4             pea.l    -$2c(a6)
  0002D0  221f                 move.l   (a7)+, d1
  0002D2  4ead0252             jsr      $252(a5)                        ; -> CODE 5 JT70
  0002D6  202effb8             move.l   -$48(a6), d0
  0002DA  5380                 subq.l   #$1, d0
  0002DC  2d40ffb0             move.l   d0, -$50(a6)
  0002E0  206eff94             movea.l  -$6c(a6), a0
  0002E4  202effb0             move.l   -$50(a6), d0
  0002E8  7214                 moveq    #$14, d1
  0002EA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002EE  d1c1                 adda.l   d1, a0
  0002F0  2d48ff90             move.l   a0, -$70(a6)

loc_02F4:
  0002F4  2e2effb0             move.l   -$50(a6), d7
  0002F8  6d000108             blt.w    loc_0402
  0002FC  206effd4             movea.l  -$2c(a6), a0
  000300  2d50ffe8             move.l   (a0), -$18(a6)
  000304  206eff90             movea.l  -$70(a6), a0
  000308  216effe8000c         move.l   -$18(a6), $c(a0)
  00030E  2e2effe8             move.l   -$18(a6), d7
  000312  67000076             beq.w    loc_038A
  000316  486effe8             pea.l    -$18(a6)
  00031A  201f                 move.l   (a7)+, d0
  00031C  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000320  2d40ffc8             move.l   d0, -$38(a6)
  000324  2e2effc8             move.l   -$38(a6), d7
  000328  6700000c             beq.w    loc_0336
  00032C  206eff94             movea.l  -$6c(a6), a0
  000330  a01f                 _DisposePtr                              ; trap $A01F
  000332  6000fdd6             bra.w    loc_010A

loc_0336:
  000336  206effe8             movea.l  -$18(a6), a0
  00033A  a029                 _HLock                                   ; trap $A029
  00033C  206effe8             movea.l  -$18(a6), a0
  000340  2050                 movea.l  (a0), a0
  000342  226effe8             movea.l  -$18(a6), a1
  000346  2251                 movea.l  (a1), a1
  000348  1029000d             move.b   $d(a1), d0
  00034C  e508                 lsl.b    #$2, d0
  00034E  024000ff             andi.w   #$ff, d0
  000352  02800000ffff         andi.l   #$ffff, d0
  000358  d1c0                 adda.l   d0, a0
  00035A  d1fc00000010         adda.l   #$10, a0
  000360  226eff90             movea.l  -$70(a6), a1
  000364  2288                 move.l   a0, (a1)
  000366  202effe8             move.l   -$18(a6), d0
  00036A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00036E  2d40ffac             move.l   d0, -$54(a6)
  000372  206effe8             movea.l  -$18(a6), a0
  000376  2050                 movea.l  (a0), a0
  000378  1028000d             move.b   $d(a0), d0
  00037C  0280000000ff         andi.l   #$ff, d0
  000382  d1aeffb4             add.l    d0, -$4c(a6)
  000386  4efa001e             jmp      loc_03A6(pc)

loc_038A:
  00038A  206eff90             movea.l  -$70(a6), a0
  00038E  4290                 clr.l    (a0)
  000390  206effdc             movea.l  -$24(a6), a0
  000394  202effb0             move.l   -$50(a6), d0
  000398  e588                 lsl.l    #$2, d0
  00039A  d1c0                 adda.l   d0, a0
  00039C  2d680010ffac         move.l   $10(a0), -$54(a6)
  0003A2  52aeffb4             addq.l   #$1, -$4c(a6)

loc_03A6:
  0003A6  206eff90             movea.l  -$70(a6), a0
  0003AA  216effa00010         move.l   -$60(a6), $10(a0)
  0003B0  206effdc             movea.l  -$24(a6), a0
  0003B4  202effb0             move.l   -$50(a6), d0
  0003B8  e588                 lsl.l    #$2, d0
  0003BA  d1c0                 adda.l   d0, a0
  0003BC  20280010             move.l   $10(a0), d0
  0003C0  222effa0             move.l   -$60(a6), d1
  0003C4  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0003C8  2d41ffa0             move.l   d1, -$60(a6)
  0003CC  206eff90             movea.l  -$70(a6), a0
  0003D0  42a80008             clr.l    $8(a0)
  0003D4  206eff90             movea.l  -$70(a6), a0
  0003D8  216effac0004         move.l   -$54(a6), $4(a0)
  0003DE  202effac             move.l   -$54(a6), d0
  0003E2  222effa8             move.l   -$58(a6), d1
  0003E6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003EA  2d41ffa8             move.l   d1, -$58(a6)
  0003EE  59aeffd4             subq.l   #$4, -$2c(a6)
  0003F2  04ae00000014ff90     subi.l   #$14, -$70(a6)
  0003FA  53aeffb0             subq.l   #$1, -$50(a6)
  0003FE  6000fef4             bra.w    loc_02F4

loc_0402:
  000402  206effdc             movea.l  -$24(a6), a0
  000406  1428000c             move.b   $c(a0), d2
  00040A  0282000000ff         andi.l   #$ff, d2
  000410  486effec             pea.l    -$14(a6)
  000414  201f                 move.l   (a7)+, d0
  000416  4281                 clr.l    d1
  000418  262effb4             move.l   -$4c(a6), d3
  00041C  282effa8             move.l   -$58(a6), d4
  000420  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000424  2d40ffc8             move.l   d0, -$38(a6)
  000428  2e2effc8             move.l   -$38(a6), d7
  00042C  67000010             beq.w    loc_043E
  000430  206eff94             movea.l  -$6c(a6), a0
  000434  a01f                 _DisposePtr                              ; trap $A01F
  000436  202effc8             move.l   -$38(a6), d0
  00043A  6000fbe8             bra.w    loc_0024

loc_043E:
  00043E  206effec             movea.l  -$14(a6), a0
  000442  a029                 _HLock                                   ; trap $A029
  000444  206effec             movea.l  -$14(a6), a0
  000448  2d50ffd8             move.l   (a0), -$28(a6)
  00044C  202efff0             move.l   -$10(a6), d0
  000450  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000454  2d40ffa4             move.l   d0, -$5c(a6)
  000458  206effd8             movea.l  -$28(a6), a0
  00045C  226effd8             movea.l  -$28(a6), a1
  000460  1029000d             move.b   $d(a1), d0
  000464  e508                 lsl.b    #$2, d0
  000466  024000ff             andi.w   #$ff, d0
  00046A  02800000ffff         andi.l   #$ffff, d0
  000470  d1c0                 adda.l   d0, a0
  000472  d1fc00000010         adda.l   #$10, a0
  000478  2d48ffd4             move.l   a0, -$2c(a6)
  00047C  206effdc             movea.l  -$24(a6), a0
  000480  226effdc             movea.l  -$24(a6), a1
  000484  1029000d             move.b   $d(a1), d0
  000488  e508                 lsl.b    #$2, d0
  00048A  024000ff             andi.w   #$ff, d0
  00048E  02800000ffff         andi.l   #$ffff, d0
  000494  d1c0                 adda.l   d0, a0
  000496  d1fc00000010         adda.l   #$10, a0
  00049C  2d48ffd0             move.l   a0, -$30(a6)
  0004A0  41edf130             lea.l    -$ed0(a5), a0
  0004A4  302df12e             move.w   -$ed2(a5), d0
  0004A8  c1fc019a             muls.w   #$19a, d0
  0004AC  d1c0                 adda.l   d0, a0
  0004AE  2d68013eff9c         move.l   $13e(a0), -$64(a6)
  0004B4  2e2eff9c             move.l   -$64(a6), d7
  0004B8  66000006             bne.w    loc_04C0
  0004BC  53aeffa4             subq.l   #$1, -$5c(a6)

loc_04C0:
  0004C0  53aeffa8             subq.l   #$1, -$58(a6)
  0004C4  202effa8             move.l   -$58(a6), d0
  0004C8  5280                 addq.l   #$1, d0
  0004CA  4a80                 tst.l    d0
  0004CC  67000114             beq.w    loc_05E2
  0004D0  2d6effd0ffcc         move.l   -$30(a6), -$34(a6)
  0004D6  2d6eff94ff90         move.l   -$6c(a6), -$70(a6)
  0004DC  42aeffb0             clr.l    -$50(a6)

loc_04E0:
  0004E0  202effb0             move.l   -$50(a6), d0
  0004E4  b0aeffb8             cmp.l    -$48(a6), d0
  0004E8  6c000086             bge.w    loc_0570
  0004EC  206eff90             movea.l  -$70(a6), a0
  0004F0  2e10                 move.l   (a0), d7
  0004F2  66000010             bne.w    loc_0504
  0004F6  206eff90             movea.l  -$70(a6), a0
  0004FA  2d680008ffac         move.l   $8(a0), -$54(a6)
  000500  4efa004a             jmp      loc_054C(pc)

loc_0504:
  000504  206eff90             movea.l  -$70(a6), a0
  000508  226eff90             movea.l  -$70(a6), a1
  00050C  2050                 movea.l  (a0), a0
  00050E  20290008             move.l   $8(a1), d0
  000512  e588                 lsl.l    #$2, d0
  000514  d1c0                 adda.l   d0, a0
  000516  2d50ffac             move.l   (a0), -$54(a6)
  00051A  202eff9c             move.l   -$64(a6), d0
  00051E  91aeffac             sub.l    d0, -$54(a6)
  000522  2e2effac             move.l   -$54(a6), d7
  000526  6d0a                 blt.b    loc_0532
  000528  202effac             move.l   -$54(a6), d0
  00052C  b0aeffa4             cmp.l    -$5c(a6), d0
  000530  6f06                 ble.b    loc_0538

loc_0532:
  000532  103c0001             move.b   #$1, d0
  000536  6002                 bra.b    loc_053A

loc_0538:
  000538  4200                 clr.b    d0

loc_053A:
  00053A  4a00                 tst.b    d0
  00053C  6700000e             beq.w    loc_054C
  000540  2d7c00000007ffc8     move.l   #$7, -$38(a6)
  000548  4efa01b6             jmp      loc_0700(pc)

loc_054C:
  00054C  206eff90             movea.l  -$70(a6), a0
  000550  20280010             move.l   $10(a0), d0
  000554  222effac             move.l   -$54(a6), d1
  000558  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00055C  d3aeffcc             add.l    d1, -$34(a6)
  000560  06ae00000014ff90     addi.l   #$14, -$70(a6)
  000568  52aeffb0             addq.l   #$1, -$50(a6)
  00056C  6000ff72             bra.w    loc_04E0

loc_0570:
  000570  206effcc             movea.l  -$34(a6), a0
  000574  226effd4             movea.l  -$2c(a6), a1
  000578  202effc4             move.l   -$3c(a6), d0
  00057C  a02e                 _BlockMove                               ; trap $A02E
  00057E  202effc4             move.l   -$3c(a6), d0
  000582  d1aeffd4             add.l    d0, -$2c(a6)
  000586  202effb8             move.l   -$48(a6), d0
  00058A  5380                 subq.l   #$1, d0
  00058C  206eff94             movea.l  -$6c(a6), a0
  000590  7214                 moveq    #$14, d1
  000592  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000596  d1c1                 adda.l   d1, a0
  000598  2d48ff90             move.l   a0, -$70(a6)
  00059C  42aeffb0             clr.l    -$50(a6)

loc_05A0:
  0005A0  202effb0             move.l   -$50(a6), d0
  0005A4  b0aeffb8             cmp.l    -$48(a6), d0
  0005A8  6c000034             bge.w    loc_05DE
  0005AC  206eff90             movea.l  -$70(a6), a0
  0005B0  52a80008             addq.l   #$1, $8(a0)
  0005B4  226eff90             movea.l  -$70(a6), a1
  0005B8  20280008             move.l   $8(a0), d0
  0005BC  b0a90004             cmp.l    $4(a1), d0
  0005C0  6c000006             bge.w    loc_05C8
  0005C4  4efa0018             jmp      loc_05DE(pc)

loc_05C8:
  0005C8  206eff90             movea.l  -$70(a6), a0
  0005CC  42a80008             clr.l    $8(a0)
  0005D0  04ae00000014ff90     subi.l   #$14, -$70(a6)
  0005D8  52aeffb0             addq.l   #$1, -$50(a6)
  0005DC  60c2                 bra.b    loc_05A0

loc_05DE:
  0005DE  6000fee0             bra.w    loc_04C0

loc_05E2:
  0005E2  206effec             movea.l  -$14(a6), a0
  0005E6  2050                 movea.l  (a0), a0
  0005E8  d1fc00000010         adda.l   #$10, a0
  0005EE  2d48ffd0             move.l   a0, -$30(a6)
  0005F2  2d6eff94ff90         move.l   -$6c(a6), -$70(a6)
  0005F8  42aeffb0             clr.l    -$50(a6)

loc_05FC:
  0005FC  202effb0             move.l   -$50(a6), d0
  000600  b0aeffb8             cmp.l    -$48(a6), d0
  000604  6c000076             bge.w    loc_067C
  000608  206eff90             movea.l  -$70(a6), a0
  00060C  2e28000c             move.l   $c(a0), d7
  000610  67000034             beq.w    loc_0646
  000614  206eff90             movea.l  -$70(a6), a0
  000618  2068000c             movea.l  $c(a0), a0
  00061C  2d50ffe0             move.l   (a0), -$20(a6)
  000620  206effe0             movea.l  -$20(a6), a0
  000624  d1fc00000010         adda.l   #$10, a0
  00062A  2d48ffd4             move.l   a0, -$2c(a6)
  00062E  206effe0             movea.l  -$20(a6), a0
  000632  1028000d             move.b   $d(a0), d0
  000636  e508                 lsl.b    #$2, d0
  000638  0280000000ff         andi.l   #$ff, d0
  00063E  2d40ffac             move.l   d0, -$54(a6)
  000642  4efa0014             jmp      loc_0658(pc)

loc_0646:
  000646  206eff90             movea.l  -$70(a6), a0
  00064A  5888                 addq.l   #$4, a0
  00064C  2d48ffd4             move.l   a0, -$2c(a6)
  000650  2d7c00000004ffac     move.l   #$4, -$54(a6)

loc_0658:
  000658  206effd4             movea.l  -$2c(a6), a0
  00065C  226effd0             movea.l  -$30(a6), a1
  000660  202effac             move.l   -$54(a6), d0
  000664  a02e                 _BlockMove                               ; trap $A02E
  000666  06ae00000014ff90     addi.l   #$14, -$70(a6)
  00066E  202effac             move.l   -$54(a6), d0
  000672  d1aeffd0             add.l    d0, -$30(a6)
  000676  52aeffb0             addq.l   #$1, -$50(a6)
  00067A  6080                 bra.b    loc_05FC

loc_067C:
  00067C  2d6effecffe4         move.l   -$14(a6), -$1c(a6)
  000682  202eff98             move.l   -$68(a6), d0
  000686  4efa0060             jmp      loc_06E8(pc)

loc_068A:
  00068A  486effec             pea.l    -$14(a6)
  00068E  201f                 move.l   (a7)+, d0
  000690  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000694  2d40ffc8             move.l   d0, -$38(a6)
  000698  2e2effc8             move.l   -$38(a6), d7
  00069C  67000006             beq.w    loc_06A4
  0006A0  4efa005e             jmp      loc_0700(pc)

loc_06A4:
  0006A4  202effe4             move.l   -$1c(a6), d0
  0006A8  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0006AC  4efa004e             jmp      loc_06FC(pc)

loc_06B0:
  0006B0  206effec             movea.l  -$14(a6), a0
  0006B4  2050                 movea.l  (a0), a0
  0006B6  0c280002000d         cmpi.b   #$2, $d(a0)
  0006BC  67000004             beq.w    loc_06C2
  0006C0  60c8                 bra.b    loc_068A

loc_06C2:
  0006C2  486effec             pea.l    -$14(a6)
  0006C6  201f                 move.l   (a7)+, d0
  0006C8  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  0006CC  2d40ffc8             move.l   d0, -$38(a6)
  0006D0  2e2effc8             move.l   -$38(a6), d7
  0006D4  67000006             beq.w    loc_06DC
  0006D8  4efa0026             jmp      loc_0700(pc)

loc_06DC:
  0006DC  202effe4             move.l   -$1c(a6), d0
  0006E0  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0006E4  4efa0016             jmp      loc_06FC(pc)

loc_06E8:
  0006E8  0680fffffffc         addi.l   #$fffffffc, d0
  0006EE  679a                 beq.b    loc_068A
  0006F0  5180                 subq.l   #$8, d0
  0006F2  67bc                 beq.b    loc_06B0
  0006F4  5380                 subq.l   #$1, d0
  0006F6  6792                 beq.b    loc_068A
  0006F8  5380                 subq.l   #$1, d0
  0006FA  67b4                 beq.b    loc_06B0

loc_06FC:
  0006FC  42aeffc8             clr.l    -$38(a6)

loc_0700:
  000700  2d6eff94ff90         move.l   -$6c(a6), -$70(a6)
  000706  42aeffb0             clr.l    -$50(a6)

loc_070A:
  00070A  202effb0             move.l   -$50(a6), d0
  00070E  b0aeffb8             cmp.l    -$48(a6), d0
  000712  6c000028             bge.w    loc_073C
  000716  206eff90             movea.l  -$70(a6), a0
  00071A  2d68000cffe8         move.l   $c(a0), -$18(a6)
  000720  2e2effe8             move.l   -$18(a6), d7
  000724  67000008             beq.w    loc_072E
  000728  206effe8             movea.l  -$18(a6), a0
  00072C  a02a                 _HUnlock                                 ; trap $A02A

loc_072E:
  00072E  06ae00000014ff90     addi.l   #$14, -$70(a6)
  000736  52aeffb0             addq.l   #$1, -$50(a6)
  00073A  60ce                 bra.b    loc_070A

loc_073C:
  00073C  206efff0             movea.l  -$10(a6), a0
  000740  a02a                 _HUnlock                                 ; trap $A02A
  000742  206efff4             movea.l  -$c(a6), a0
  000746  a02a                 _HUnlock                                 ; trap $A02A
  000748  206effec             movea.l  -$14(a6), a0
  00074C  a02a                 _HUnlock                                 ; trap $A02A
  00074E  206eff94             movea.l  -$6c(a6), a0
  000752  a01f                 _DisposePtr                              ; trap $A01F
  000754  2e2effc8             move.l   -$38(a6), d7
  000758  66000012             bne.w    loc_076C
  00075C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000760  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000764  202effec             move.l   -$14(a6), d0
  000768  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68

loc_076C:
  00076C  202effc8             move.l   -$38(a6), d0
  000770  6000f8b2             bra.w    loc_0024

JT222:
  000774  4e56fea6             link.w   a6, #$fea6
  000778  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  00077E  486effe8             pea.l    -$18(a6)
  000782  201f                 move.l   (a7)+, d0
  000784  4281                 clr.l    d1
  000786  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00078A  2d40ffd8             move.l   d0, -$28(a6)
  00078E  2e2effd8             move.l   -$28(a6), d7
  000792  6700000a             beq.w    loc_079E
  000796  202effd8             move.l   -$28(a6), d0

loc_079A:
  00079A  4e5e                 unlk     a6
  00079C  4e75                 rts

loc_079E:
  00079E  0cae00000001fff4     cmpi.l   #$1, -$c(a6)
  0007A6  66000028             bne.w    loc_07D0
  0007AA  206efff0             movea.l  -$10(a6), a0
  0007AE  1010                 move.b   (a0), d0
  0007B0  4efa0012             jmp      loc_07C4(pc)

loc_07B4:
  0007B4  4ead0a5a             jsr      $a5a(a5)                        ; -> CODE 45 JT327
  0007B8  60e0                 bra.b    loc_079A

loc_07BA:
  0007BA  4ead0a6a             jsr      $a6a(a5)                        ; -> CODE 45 JT329
  0007BE  60da                 bra.b    loc_079A
  0007C0  4efa000e             jmp      loc_07D0(pc)

loc_07C4:
  0007C4  0c0000b2             cmpi.b   #$b2, d0
  0007C8  67f0                 beq.b    loc_07BA
  0007CA  0c0000c2             cmpi.b   #$c2, d0
  0007CE  67e4                 beq.b    loc_07B4

loc_07D0:
  0007D0  4280                 clr.l    d0
  0007D2  222efff0             move.l   -$10(a6), d1
  0007D6  242efff4             move.l   -$c(a6), d2
  0007DA  486effec             pea.l    -$14(a6)
  0007DE  261f                 move.l   (a7)+, d3
  0007E0  486effe0             pea.l    -$20(a6)
  0007E4  281f                 move.l   (a7)+, d4
  0007E6  486effd4             pea.l    -$2c(a6)
  0007EA  2a1f                 move.l   (a7)+, d5
  0007EC  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0007F0  2d40ffd8             move.l   d0, -$28(a6)
  0007F4  2e2effd8             move.l   -$28(a6), d7
  0007F8  6708                 beq.b    loc_0802
  0007FA  0cae0000000affd8     cmpi.l   #$a, -$28(a6)

loc_0802:
  000802  67000008             beq.w    loc_080C
  000806  202effd8             move.l   -$28(a6), d0
  00080A  608e                 bra.b    loc_079A

loc_080C:
  00080C  2e2effd8             move.l   -$28(a6), d7
  000810  6706                 beq.b    loc_0818
  000812  2e2effec             move.l   -$14(a6), d7
  000816  6706                 beq.b    loc_081E

loc_0818:
  000818  103c0001             move.b   #$1, d0
  00081C  6002                 bra.b    loc_0820

loc_081E:
  00081E  4200                 clr.b    d0

loc_0820:
  000820  4a00                 tst.b    d0
  000822  670000a8             beq.w    loc_08CC
  000826  206effec             movea.l  -$14(a6), a0
  00082A  2050                 movea.l  (a0), a0
  00082C  082800050004         btst.b   #$5, $4(a0)
  000832  67000008             beq.w    loc_083C
  000836  4280                 clr.l    d0
  000838  6000ff60             bra.w    loc_079A

loc_083C:
  00083C  206effec             movea.l  -$14(a6), a0
  000840  2050                 movea.l  (a0), a0
  000842  0c280008000c         cmpi.b   #$8, $c(a0)
  000848  66000008             bne.w    loc_0852
  00084C  7006                 moveq    #$6, d0
  00084E  6000ff4a             bra.w    loc_079A

loc_0852:
  000852  206effec             movea.l  -$14(a6), a0
  000856  2050                 movea.l  (a0), a0
  000858  3e28000e             move.w   $e(a0), d7
  00085C  67000020             beq.w    loc_087E
  000860  202effec             move.l   -$14(a6), d0
  000864  4281                 clr.l    d1
  000866  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  00086A  2d40ffd8             move.l   d0, -$28(a6)
  00086E  2e2effd8             move.l   -$28(a6), d7
  000872  6700000a             beq.w    loc_087E
  000876  202effd8             move.l   -$28(a6), d0
  00087A  6000ff1e             bra.w    loc_079A

loc_087E:
  00087E  206effec             movea.l  -$14(a6), a0
  000882  b1edfb9e             cmpa.l   -$462(a5), a0
  000886  66000040             bne.w    loc_08C8
  00088A  206effe8             movea.l  -$18(a6), a0
  00088E  2050                 movea.l  (a0), a0
  000890  1028000c             move.b   $c(a0), d0
  000894  4efa0024             jmp      loc_08BA(pc)

loc_0898:
  000898  2f2dfafe             move.l   -$502(a5), -(a7)
  00089C  a873                 _SetPort                                 ; trap $A873
  00089E  486dfb12             pea.l    -$4ee(a5)
  0008A2  a928                 _InvalRect                               ; trap $A928
  0008A4  4efa0022             jmp      loc_08C8(pc)

loc_08A8:
  0008A8  2f2dfafe             move.l   -$502(a5), -(a7)
  0008AC  a92d                 _CloseWindow                             ; trap $A92D
  0008AE  42adfb9e             clr.l    -$462(a5)
  0008B2  42adfafe             clr.l    -$502(a5)
  0008B6  4efa0010             jmp      loc_08C8(pc)

loc_08BA:
  0008BA  0c00000d             cmpi.b   #$d, d0
  0008BE  67d8                 beq.b    loc_0898
  0008C0  0c00000e             cmpi.b   #$e, d0
  0008C4  67d2                 beq.b    loc_0898
  0008C6  60e0                 bra.b    loc_08A8

loc_08C8:
  0008C8  4efa010a             jmp      loc_09D4(pc)

loc_08CC:
  0008CC  2e2efff4             move.l   -$c(a6), d7
  0008D0  6f0a                 ble.b    loc_08DC
  0008D2  0cae000000fffff4     cmpi.l   #$ff, -$c(a6)
  0008DA  6f06                 ble.b    loc_08E2

loc_08DC:
  0008DC  103c0001             move.b   #$1, d0
  0008E0  6002                 bra.b    loc_08E4

loc_08E2:
  0008E2  4200                 clr.b    d0

loc_08E4:
  0008E4  4a00                 tst.b    d0
  0008E6  67000008             beq.w    loc_08F0
  0008EA  7017                 moveq    #$17, d0
  0008EC  6000feac             bra.w    loc_079A

loc_08F0:
  0008F0  206efff0             movea.l  -$10(a6), a0
  0008F4  43eefece             lea.l    -$132(a6), a1
  0008F8  202efff4             move.l   -$c(a6), d0
  0008FC  a02e                 _BlockMove                               ; trap $A02E
  0008FE  41eefece             lea.l    -$132(a6), a0
  000902  d1eefff4             adda.l   -$c(a6), a0
  000906  4210                 clr.b    (a0)
  000908  206effe8             movea.l  -$18(a6), a0
  00090C  2050                 movea.l  (a0), a0
  00090E  1e28000d             move.b   $d(a0), d7
  000912  6600000e             bne.w    loc_0922
  000916  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  00091E  4efa0028             jmp      loc_0948(pc)

loc_0922:
  000922  206effe8             movea.l  -$18(a6), a0
  000926  2050                 movea.l  (a0), a0
  000928  226effe8             movea.l  -$18(a6), a1
  00092C  2251                 movea.l  (a1), a1
  00092E  1029000d             move.b   $d(a1), d0
  000932  5300                 subq.b   #$1, d0
  000934  024000ff             andi.w   #$ff, d0
  000938  02800000ffff         andi.l   #$ffff, d0
  00093E  e588                 lsl.l    #$2, d0
  000940  d1c0                 adda.l   d0, a0
  000942  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_0948:
  000948  202effe8             move.l   -$18(a6), d0
  00094C  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000950  2800                 move.l   d0, d4
  000952  206effe8             movea.l  -$18(a6), a0
  000956  2050                 movea.l  (a0), a0
  000958  1628000d             move.b   $d(a0), d3
  00095C  0283000000ff         andi.l   #$ff, d3
  000962  206effe8             movea.l  -$18(a6), a0
  000966  2050                 movea.l  (a0), a0
  000968  1428000c             move.b   $c(a0), d2
  00096C  0282000000ff         andi.l   #$ff, d2
  000972  486effec             pea.l    -$14(a6)
  000976  201f                 move.l   (a7)+, d0
  000978  486efece             pea.l    -$132(a6)
  00097C  221f                 move.l   (a7)+, d1
  00097E  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000982  2d40ffd8             move.l   d0, -$28(a6)
  000986  2e2effd8             move.l   -$28(a6), d7
  00098A  6700000a             beq.w    loc_0996
  00098E  202effd8             move.l   -$28(a6), d0
  000992  6000fe06             bra.w    loc_079A

loc_0996:
  000996  41edf130             lea.l    -$ed0(a5), a0
  00099A  302df12e             move.w   -$ed2(a5), d0
  00099E  c1fc019a             muls.w   #$19a, d0
  0009A2  d1c0                 adda.l   d0, a0
  0009A4  2050                 movea.l  (a0), a0
  0009A6  2050                 movea.l  (a0), a0
  0009A8  20280014             move.l   $14(a0), d0
  0009AC  222effec             move.l   -$14(a6), d1
  0009B0  4282                 clr.l    d2
  0009B2  4283                 clr.l    d3
  0009B4  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0009B8  2d40ffd8             move.l   d0, -$28(a6)
  0009BC  2e2effd8             move.l   -$28(a6), d7
  0009C0  67000012             beq.w    loc_09D4
  0009C4  202effec             move.l   -$14(a6), d0
  0009C8  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0009CC  202effd8             move.l   -$28(a6), d0
  0009D0  6000fdc8             bra.w    loc_079A

loc_09D4:
  0009D4  206effec             movea.l  -$14(a6), a0
  0009D8  2050                 movea.l  (a0), a0
  0009DA  3e28000e             move.w   $e(a0), d7
  0009DE  6700004a             beq.w    loc_0A2A
  0009E2  206effe8             movea.l  -$18(a6), a0
  0009E6  2050                 movea.l  (a0), a0
  0009E8  3d68000effd0         move.w   $e(a0), -$30(a6)
  0009EE  206effec             movea.l  -$14(a6), a0
  0009F2  2050                 movea.l  (a0), a0
  0009F4  226effe8             movea.l  -$18(a6), a1
  0009F8  2251                 movea.l  (a1), a1
  0009FA  3368000e000e         move.w   $e(a0), $e(a1)
  000A00  202effe8             move.l   -$18(a6), d0
  000A04  7201                 moveq    #$1, d1
  000A06  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  000A0A  2d40ffd8             move.l   d0, -$28(a6)
  000A0E  206effe8             movea.l  -$18(a6), a0
  000A12  2050                 movea.l  (a0), a0
  000A14  316effd0000e         move.w   -$30(a6), $e(a0)
  000A1A  2e2effd8             move.l   -$28(a6), d7
  000A1E  6700000a             beq.w    loc_0A2A
  000A22  202effd8             move.l   -$28(a6), d0
  000A26  6000fd72             bra.w    loc_079A

loc_0A2A:
  000A2A  202effe8             move.l   -$18(a6), d0
  000A2E  222effec             move.l   -$14(a6), d1
  000A32  4ead05ba             jsr      $5ba(a5)                        ; -> CODE 16 JT179
  000A36  2d40ffd8             move.l   d0, -$28(a6)
  000A3A  41edf130             lea.l    -$ed0(a5), a0
  000A3E  302df12e             move.w   -$ed2(a5), d0
  000A42  c1fc019a             muls.w   #$19a, d0
  000A46  d1c0                 adda.l   d0, a0
  000A48  08e800060198         bset.b   #$6, $198(a0)
  000A4E  202effd8             move.l   -$28(a6), d0
  000A52  6000fd46             bra.w    loc_079A

JT221:
  000A56  4e56ff4c             link.w   a6, #$ff4c
  000A5A  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  000A60  0cae00000001fff4     cmpi.l   #$1, -$c(a6)
  000A68  66000022             bne.w    loc_0A8C
  000A6C  206efff0             movea.l  -$10(a6), a0
  000A70  1010                 move.b   (a0), d0
  000A72  4efa000c             jmp      loc_0A80(pc)

loc_0A76:
  000A76  7007                 moveq    #$7, d0

loc_0A78:
  000A78  4e5e                 unlk     a6
  000A7A  4e75                 rts
  000A7C  4efa000e             jmp      loc_0A8C(pc)

loc_0A80:
  000A80  0c0000b2             cmpi.b   #$b2, d0
  000A84  67f0                 beq.b    loc_0A76
  000A86  0c0000c2             cmpi.b   #$c2, d0
  000A8A  67ea                 beq.b    loc_0A76

loc_0A8C:
  000A8C  48e70018             movem.l  a3-a4, -(a7)
  000A90  4280                 clr.l    d0
  000A92  222efff0             move.l   -$10(a6), d1
  000A96  242efff4             move.l   -$c(a6), d2
  000A9A  486effe8             pea.l    -$18(a6)
  000A9E  261f                 move.l   (a7)+, d3
  000AA0  4284                 clr.l    d4
  000AA2  4285                 clr.l    d5
  000AA4  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000AA8  4cdf1800             movem.l  (a7)+, a3-a4
  000AAC  2d40ffb4             move.l   d0, -$4c(a6)
  000AB0  2e2effb4             move.l   -$4c(a6), d7
  000AB4  67000008             beq.w    loc_0ABE
  000AB8  202effb4             move.l   -$4c(a6), d0
  000ABC  60ba                 bra.b    loc_0A78

loc_0ABE:
  000ABE  206effe8             movea.l  -$18(a6), a0
  000AC2  2050                 movea.l  (a0), a0
  000AC4  3e28000e             move.w   $e(a0), d7
  000AC8  67000026             beq.w    loc_0AF0
  000ACC  48e70018             movem.l  a3-a4, -(a7)
  000AD0  202effe8             move.l   -$18(a6), d0
  000AD4  4281                 clr.l    d1
  000AD6  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  000ADA  4cdf1800             movem.l  (a7)+, a3-a4
  000ADE  2d40ffb4             move.l   d0, -$4c(a6)
  000AE2  2e2effb4             move.l   -$4c(a6), d7
  000AE6  67000008             beq.w    loc_0AF0
  000AEA  202effb4             move.l   -$4c(a6), d0
  000AEE  6088                 bra.b    loc_0A78

loc_0AF0:
  000AF0  48e70018             movem.l  a3-a4, -(a7)
  000AF4  486effec             pea.l    -$14(a6)
  000AF8  201f                 move.l   (a7)+, d0
  000AFA  4281                 clr.l    d1
  000AFC  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000B00  4cdf1800             movem.l  (a7)+, a3-a4
  000B04  2d40ffb4             move.l   d0, -$4c(a6)
  000B08  2e2effb4             move.l   -$4c(a6), d7
  000B0C  6700000a             beq.w    loc_0B18
  000B10  202effb4             move.l   -$4c(a6), d0
  000B14  6000ff62             bra.w    loc_0A78

loc_0B18:
  000B18  48e70018             movem.l  a3-a4, -(a7)
  000B1C  486effe0             pea.l    -$20(a6)
  000B20  201f                 move.l   (a7)+, d0
  000B22  7201                 moveq    #$1, d1
  000B24  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000B28  4cdf1800             movem.l  (a7)+, a3-a4
  000B2C  2d40ffb4             move.l   d0, -$4c(a6)
  000B30  2e2effb4             move.l   -$4c(a6), d7
  000B34  6700000a             beq.w    loc_0B40
  000B38  202effb4             move.l   -$4c(a6), d0
  000B3C  6000ff3a             bra.w    loc_0A78

loc_0B40:
  000B40  2d6effe0ffd8         move.l   -$20(a6), -$28(a6)
  000B46  2d6effe8ffd4         move.l   -$18(a6), -$2c(a6)
  000B4C  206effe8             movea.l  -$18(a6), a0
  000B50  2050                 movea.l  (a0), a0
  000B52  226effe0             movea.l  -$20(a6), a1
  000B56  2251                 movea.l  (a1), a1
  000B58  1028000c             move.b   $c(a0), d0
  000B5C  b029000c             cmp.b    $c(a1), d0
  000B60  670002d0             beq.w    loc_0E32
  000B64  206effe8             movea.l  -$18(a6), a0
  000B68  2050                 movea.l  (a0), a0
  000B6A  1028000c             move.b   $c(a0), d0
  000B6E  4efa0298             jmp      loc_0E08(pc)

loc_0B72:
  000B72  206effe0             movea.l  -$20(a6), a0
  000B76  2050                 movea.l  (a0), a0
  000B78  1028000c             move.b   $c(a0), d0
  000B7C  4efa005e             jmp      loc_0BDC(pc)

loc_0B80:
  000B80  48e70018             movem.l  a3-a4, -(a7)
  000B84  486effe0             pea.l    -$20(a6)
  000B88  201f                 move.l   (a7)+, d0
  000B8A  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000B8E  4cdf1800             movem.l  (a7)+, a3-a4
  000B92  2d40ffb4             move.l   d0, -$4c(a6)
  000B96  2e2effb4             move.l   -$4c(a6), d7
  000B9A  6700000a             beq.w    loc_0BA6
  000B9E  202effb4             move.l   -$4c(a6), d0
  000BA2  6000fed4             bra.w    loc_0A78

loc_0BA6:
  000BA6  4efa004e             jmp      loc_0BF6(pc)

loc_0BAA:
  000BAA  48e70018             movem.l  a3-a4, -(a7)
  000BAE  202effe8             move.l   -$18(a6), d0
  000BB2  4ead0582             jsr      $582(a5)                        ; -> CODE 16 JT172
  000BB6  4cdf1800             movem.l  (a7)+, a3-a4
  000BBA  2d40ffb4             move.l   d0, -$4c(a6)
  000BBE  2e2effb4             move.l   -$4c(a6), d7
  000BC2  6700000a             beq.w    loc_0BCE
  000BC6  202effb4             move.l   -$4c(a6), d0
  000BCA  6000feac             bra.w    loc_0A78

loc_0BCE:
  000BCE  4efa0026             jmp      loc_0BF6(pc)

loc_0BD2:
  000BD2  700c                 moveq    #$c, d0
  000BD4  6000fea2             bra.w    loc_0A78
  000BD8  4efa001c             jmp      loc_0BF6(pc)

loc_0BDC:
  000BDC  0c000003             cmpi.b   #$3, d0
  000BE0  67c8                 beq.b    loc_0BAA
  000BE2  0c000004             cmpi.b   #$4, d0
  000BE6  6798                 beq.b    loc_0B80
  000BE8  0c00000d             cmpi.b   #$d, d0
  000BEC  6792                 beq.b    loc_0B80
  000BEE  0c00000e             cmpi.b   #$e, d0
  000BF2  678c                 beq.b    loc_0B80
  000BF4  60dc                 bra.b    loc_0BD2

loc_0BF6:
  000BF6  4efa023a             jmp      loc_0E32(pc)

loc_0BFA:
  000BFA  206effe0             movea.l  -$20(a6), a0
  000BFE  2050                 movea.l  (a0), a0
  000C00  1028000c             move.b   $c(a0), d0
  000C04  4efa0086             jmp      loc_0C8C(pc)

loc_0C08:
  000C08  48e70018             movem.l  a3-a4, -(a7)
  000C0C  202effe8             move.l   -$18(a6), d0
  000C10  4ead055a             jsr      $55a(a5)                        ; -> CODE 16 JT167
  000C14  4cdf1800             movem.l  (a7)+, a3-a4
  000C18  2d40ffb4             move.l   d0, -$4c(a6)
  000C1C  2e2effb4             move.l   -$4c(a6), d7
  000C20  6700000a             beq.w    loc_0C2C
  000C24  202effb4             move.l   -$4c(a6), d0
  000C28  6000fe4e             bra.w    loc_0A78

loc_0C2C:
  000C2C  4efa007a             jmp      loc_0CA8(pc)

loc_0C30:
  000C30  48e70018             movem.l  a3-a4, -(a7)
  000C34  202effe8             move.l   -$18(a6), d0
  000C38  4ead058a             jsr      $58a(a5)                        ; -> CODE 16 JT173
  000C3C  4cdf1800             movem.l  (a7)+, a3-a4
  000C40  2d40ffb4             move.l   d0, -$4c(a6)
  000C44  2e2effb4             move.l   -$4c(a6), d7
  000C48  6700000a             beq.w    loc_0C54
  000C4C  202effb4             move.l   -$4c(a6), d0
  000C50  6000fe26             bra.w    loc_0A78

loc_0C54:
  000C54  4efa0052             jmp      loc_0CA8(pc)

loc_0C58:
  000C58  48e70018             movem.l  a3-a4, -(a7)
  000C5C  486effe0             pea.l    -$20(a6)
  000C60  201f                 move.l   (a7)+, d0
  000C62  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  000C66  4cdf1800             movem.l  (a7)+, a3-a4
  000C6A  2d40ffb4             move.l   d0, -$4c(a6)
  000C6E  2e2effb4             move.l   -$4c(a6), d7
  000C72  6700000a             beq.w    loc_0C7E
  000C76  202effb4             move.l   -$4c(a6), d0
  000C7A  6000fdfc             bra.w    loc_0A78

loc_0C7E:
  000C7E  4efa0028             jmp      loc_0CA8(pc)

loc_0C82:
  000C82  700c                 moveq    #$c, d0
  000C84  6000fdf2             bra.w    loc_0A78
  000C88  4efa001e             jmp      loc_0CA8(pc)

loc_0C8C:
  000C8C  0c000002             cmpi.b   #$2, d0
  000C90  6700ff76             beq.w    loc_0C08
  000C94  0c000003             cmpi.b   #$3, d0
  000C98  6796                 beq.b    loc_0C30
  000C9A  0c00000d             cmpi.b   #$d, d0
  000C9E  67b8                 beq.b    loc_0C58
  000CA0  0c00000e             cmpi.b   #$e, d0
  000CA4  67b2                 beq.b    loc_0C58
  000CA6  60da                 bra.b    loc_0C82

loc_0CA8:
  000CA8  4efa0188             jmp      loc_0E32(pc)

loc_0CAC:
  000CAC  206effe0             movea.l  -$20(a6), a0
  000CB0  2050                 movea.l  (a0), a0
  000CB2  1028000c             move.b   $c(a0), d0
  000CB6  4efa0036             jmp      loc_0CEE(pc)

loc_0CBA:
  000CBA  48e70018             movem.l  a3-a4, -(a7)
  000CBE  486effe0             pea.l    -$20(a6)
  000CC2  201f                 move.l   (a7)+, d0
  000CC4  4ead05a2             jsr      $5a2(a5)                        ; -> CODE 16 JT176
  000CC8  4cdf1800             movem.l  (a7)+, a3-a4
  000CCC  2d40ffb4             move.l   d0, -$4c(a6)
  000CD0  2e2effb4             move.l   -$4c(a6), d7
  000CD4  6700000a             beq.w    loc_0CE0
  000CD8  202effb4             move.l   -$4c(a6), d0
  000CDC  6000fd9a             bra.w    loc_0A78

loc_0CE0:
  000CE0  4efa0026             jmp      loc_0D08(pc)

loc_0CE4:
  000CE4  700c                 moveq    #$c, d0
  000CE6  6000fd90             bra.w    loc_0A78
  000CEA  4efa001c             jmp      loc_0D08(pc)

loc_0CEE:
  000CEE  0c000002             cmpi.b   #$2, d0
  000CF2  67c6                 beq.b    loc_0CBA
  000CF4  0c000004             cmpi.b   #$4, d0
  000CF8  67c0                 beq.b    loc_0CBA
  000CFA  0c00000d             cmpi.b   #$d, d0
  000CFE  67ba                 beq.b    loc_0CBA
  000D00  0c00000e             cmpi.b   #$e, d0
  000D04  67b4                 beq.b    loc_0CBA
  000D06  60dc                 bra.b    loc_0CE4

loc_0D08:
  000D08  4efa0128             jmp      loc_0E32(pc)

loc_0D0C:
  000D0C  206effe0             movea.l  -$20(a6), a0
  000D10  2050                 movea.l  (a0), a0
  000D12  1028000c             move.b   $c(a0), d0
  000D16  4efa00ca             jmp      loc_0DE2(pc)

loc_0D1A:
  000D1A  48e70018             movem.l  a3-a4, -(a7)
  000D1E  486effe0             pea.l    -$20(a6)
  000D22  201f                 move.l   (a7)+, d0
  000D24  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000D28  4cdf1800             movem.l  (a7)+, a3-a4
  000D2C  2d40ffb4             move.l   d0, -$4c(a6)
  000D30  2e2effb4             move.l   -$4c(a6), d7
  000D34  6700000a             beq.w    loc_0D40
  000D38  202effb4             move.l   -$4c(a6), d0
  000D3C  6000fd3a             bra.w    loc_0A78

loc_0D40:
  000D40  4efa00b8             jmp      loc_0DFA(pc)

loc_0D44:
  000D44  48e70018             movem.l  a3-a4, -(a7)
  000D48  486effe0             pea.l    -$20(a6)
  000D4C  201f                 move.l   (a7)+, d0
  000D4E  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000D52  4cdf1800             movem.l  (a7)+, a3-a4
  000D56  2d40ffb4             move.l   d0, -$4c(a6)
  000D5A  0cae0000000cffb4     cmpi.l   #$c, -$4c(a6)
  000D62  66000016             bne.w    loc_0D7A
  000D66  48e70018             movem.l  a3-a4, -(a7)
  000D6A  202effe8             move.l   -$18(a6), d0
  000D6E  4ead05aa             jsr      $5aa(a5)                        ; -> CODE 16 JT177
  000D72  4cdf1800             movem.l  (a7)+, a3-a4
  000D76  2d40ffb4             move.l   d0, -$4c(a6)

loc_0D7A:
  000D7A  2e2effb4             move.l   -$4c(a6), d7
  000D7E  6700000a             beq.w    loc_0D8A
  000D82  202effb4             move.l   -$4c(a6), d0
  000D86  6000fcf0             bra.w    loc_0A78

loc_0D8A:
  000D8A  4efa006e             jmp      loc_0DFA(pc)

loc_0D8E:
  000D8E  48e70018             movem.l  a3-a4, -(a7)
  000D92  486effe0             pea.l    -$20(a6)
  000D96  201f                 move.l   (a7)+, d0
  000D98  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000D9C  4cdf1800             movem.l  (a7)+, a3-a4
  000DA0  2d40ffb4             move.l   d0, -$4c(a6)
  000DA4  0cae0000000cffb4     cmpi.l   #$c, -$4c(a6)
  000DAC  66000016             bne.w    loc_0DC4
  000DB0  48e70018             movem.l  a3-a4, -(a7)
  000DB4  202effe8             move.l   -$18(a6), d0
  000DB8  4ead056a             jsr      $56a(a5)                        ; -> CODE 16 JT169
  000DBC  4cdf1800             movem.l  (a7)+, a3-a4
  000DC0  2d40ffb4             move.l   d0, -$4c(a6)

loc_0DC4:
  000DC4  2e2effb4             move.l   -$4c(a6), d7
  000DC8  6700000a             beq.w    loc_0DD4
  000DCC  202effb4             move.l   -$4c(a6), d0
  000DD0  6000fca6             bra.w    loc_0A78

loc_0DD4:
  000DD4  4efa0024             jmp      loc_0DFA(pc)

loc_0DD8:
  000DD8  700c                 moveq    #$c, d0
  000DDA  6000fc9c             bra.w    loc_0A78
  000DDE  4efa001a             jmp      loc_0DFA(pc)

loc_0DE2:
  000DE2  0c000002             cmpi.b   #$2, d0
  000DE6  6700ff5c             beq.w    loc_0D44
  000DEA  0c000003             cmpi.b   #$3, d0
  000DEE  679e                 beq.b    loc_0D8E
  000DF0  0c000004             cmpi.b   #$4, d0
  000DF4  6700ff24             beq.w    loc_0D1A
  000DF8  60de                 bra.b    loc_0DD8

loc_0DFA:
  000DFA  4efa0036             jmp      loc_0E32(pc)

loc_0DFE:
  000DFE  700c                 moveq    #$c, d0
  000E00  6000fc76             bra.w    loc_0A78
  000E04  4efa002c             jmp      loc_0E32(pc)

loc_0E08:
  000E08  0c000002             cmpi.b   #$2, d0
  000E0C  6700fd64             beq.w    loc_0B72
  000E10  0c000003             cmpi.b   #$3, d0
  000E14  6700fe96             beq.w    loc_0CAC
  000E18  0c000004             cmpi.b   #$4, d0
  000E1C  6700fddc             beq.w    loc_0BFA
  000E20  0c00000d             cmpi.b   #$d, d0
  000E24  6700fee6             beq.w    loc_0D0C
  000E28  0c00000e             cmpi.b   #$e, d0
  000E2C  6700fede             beq.w    loc_0D0C
  000E30  60cc                 bra.b    loc_0DFE

loc_0E32:
  000E32  206effe0             movea.l  -$20(a6), a0
  000E36  2050                 movea.l  (a0), a0
  000E38  1028000c             move.b   $c(a0), d0
  000E3C  4efa0016             jmp      loc_0E54(pc)

loc_0E40:
  000E40  2d7cffffffffff80     move.l   #$ffffffff, -$80(a6)
  000E48  4efa0018             jmp      loc_0E62(pc)

loc_0E4C:
  000E4C  42aeff80             clr.l    -$80(a6)
  000E50  4efa0010             jmp      loc_0E62(pc)

loc_0E54:
  000E54  0c00000d             cmpi.b   #$d, d0
  000E58  67e6                 beq.b    loc_0E40
  000E5A  0c00000e             cmpi.b   #$e, d0
  000E5E  67e0                 beq.b    loc_0E40
  000E60  60ea                 bra.b    loc_0E4C

loc_0E62:
  000E62  48e70018             movem.l  a3-a4, -(a7)
  000E66  206effe8             movea.l  -$18(a6), a0
  000E6A  a029                 _HLock                                   ; trap $A029
  000E6C  4cdf1800             movem.l  (a7)+, a3-a4
  000E70  206effe8             movea.l  -$18(a6), a0
  000E74  2d50ffcc             move.l   (a0), -$34(a6)
  000E78  48e70018             movem.l  a3-a4, -(a7)
  000E7C  206effec             movea.l  -$14(a6), a0
  000E80  a029                 _HLock                                   ; trap $A029
  000E82  4cdf1800             movem.l  (a7)+, a3-a4
  000E86  206effec             movea.l  -$14(a6), a0
  000E8A  2d50ffd0             move.l   (a0), -$30(a6)
  000E8E  48e70018             movem.l  a3-a4, -(a7)
  000E92  206effe0             movea.l  -$20(a6), a0
  000E96  a029                 _HLock                                   ; trap $A029
  000E98  4cdf1800             movem.l  (a7)+, a3-a4
  000E9C  206effe0             movea.l  -$20(a6), a0
  000EA0  2050                 movea.l  (a0), a0
  000EA2  226effe0             movea.l  -$20(a6), a1
  000EA6  2251                 movea.l  (a1), a1
  000EA8  1029000d             move.b   $d(a1), d0
  000EAC  e508                 lsl.b    #$2, d0
  000EAE  024000ff             andi.w   #$ff, d0
  000EB2  02800000ffff         andi.l   #$ffff, d0
  000EB8  d1c0                 adda.l   d0, a0
  000EBA  d1fc00000010         adda.l   #$10, a0
  000EC0  2d48ffb8             move.l   a0, -$48(a6)
  000EC4  206effe0             movea.l  -$20(a6), a0
  000EC8  2050                 movea.l  (a0), a0
  000ECA  1028000c             move.b   $c(a0), d0
  000ECE  024000ff             andi.w   #$ff, d0
  000ED2  41edfba2             lea.l    -$45e(a5), a0
  000ED6  02800000ffff         andi.l   #$ffff, d0
  000EDC  d1c0                 adda.l   d0, a0
  000EDE  1010                 move.b   (a0), d0
  000EE0  4880                 ext.w    d0
  000EE2  48c0                 ext.l    d0
  000EE4  2d40ff94             move.l   d0, -$6c(a6)
  000EE8  206effcc             movea.l  -$34(a6), a0
  000EEC  1e28000d             move.b   $d(a0), d7
  000EF0  66000058             bne.w    loc_0F4A

loc_0EF4:
  000EF4  2d7c00000008ffb4     move.l   #$8, -$4c(a6)

loc_0EFC:
  000EFC  48e70018             movem.l  a3-a4, -(a7)
  000F00  206effe8             movea.l  -$18(a6), a0
  000F04  a02a                 _HUnlock                                 ; trap $A02A
  000F06  4cdf1800             movem.l  (a7)+, a3-a4
  000F0A  48e70018             movem.l  a3-a4, -(a7)
  000F0E  206effec             movea.l  -$14(a6), a0
  000F12  a02a                 _HUnlock                                 ; trap $A02A
  000F14  4cdf1800             movem.l  (a7)+, a3-a4
  000F18  48e70018             movem.l  a3-a4, -(a7)
  000F1C  206effe0             movea.l  -$20(a6), a0
  000F20  a02a                 _HUnlock                                 ; trap $A02A
  000F22  4cdf1800             movem.l  (a7)+, a3-a4
  000F26  206effd8             movea.l  -$28(a6), a0
  000F2A  b1eeffe0             cmpa.l   -$20(a6), a0
  000F2E  67000012             beq.w    loc_0F42
  000F32  48e70018             movem.l  a3-a4, -(a7)
  000F36  202effe0             move.l   -$20(a6), d0
  000F3A  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000F3E  4cdf1800             movem.l  (a7)+, a3-a4

loc_0F42:
  000F42  202effb4             move.l   -$4c(a6), d0
  000F46  6000fb30             bra.w    loc_0A78

loc_0F4A:
  000F4A  206effcc             movea.l  -$34(a6), a0
  000F4E  1028000c             move.b   $c(a0), d0
  000F52  024000ff             andi.w   #$ff, d0
  000F56  41edfba2             lea.l    -$45e(a5), a0
  000F5A  02800000ffff         andi.l   #$ffff, d0
  000F60  d1c0                 adda.l   d0, a0
  000F62  1010                 move.b   (a0), d0
  000F64  4880                 ext.w    d0
  000F66  48c0                 ext.l    d0
  000F68  2d40ffb0             move.l   d0, -$50(a6)
  000F6C  206effd0             movea.l  -$30(a6), a0
  000F70  1028000c             move.b   $c(a0), d0
  000F74  0280000000ff         andi.l   #$ff, d0
  000F7A  2d40ffa8             move.l   d0, -$58(a6)
  000F7E  0cae00000006ffa8     cmpi.l   #$6, -$58(a6)
  000F86  67000108             beq.w    loc_1090
  000F8A  2d7c00000001ffa4     move.l   #$1, -$5c(a6)
  000F92  206effcc             movea.l  -$34(a6), a0
  000F96  0c280001000d         cmpi.b   #$1, $d(a0)
  000F9C  67000006             beq.w    loc_0FA4
  000FA0  6000ff52             bra.w    loc_0EF4

loc_0FA4:
  000FA4  48e70018             movem.l  a3-a4, -(a7)
  000FA8  7014                 moveq    #$14, d0
  000FAA  a11e                 _NewPtr                                  ; trap $A11E
  000FAC  4cdf1800             movem.l  (a7)+, a3-a4
  000FB0  2848                 movea.l  a0, a4
  000FB2  2e0c                 move.l   a4, d7
  000FB4  6600000e             bne.w    loc_0FC4
  000FB8  2d7c00000003ffb4     move.l   #$3, -$4c(a6)
  000FC0  6000ff3a             bra.w    loc_0EFC

loc_0FC4:
  000FC4  206effe8             movea.l  -$18(a6), a0
  000FC8  2d50ffcc             move.l   (a0), -$34(a6)
  000FCC  48e70018             movem.l  a3-a4, -(a7)
  000FD0  206effec             movea.l  -$14(a6), a0
  000FD4  a02a                 _HUnlock                                 ; trap $A02A
  000FD6  4cdf1800             movem.l  (a7)+, a3-a4
  000FDA  48e70018             movem.l  a3-a4, -(a7)
  000FDE  486effec             pea.l    -$14(a6)
  000FE2  201f                 move.l   (a7)+, d0
  000FE4  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000FE8  4cdf1800             movem.l  (a7)+, a3-a4
  000FEC  2d40ffb4             move.l   d0, -$4c(a6)
  000FF0  2e2effb4             move.l   -$4c(a6), d7
  000FF4  6700001c             beq.w    loc_1012
  000FF8  48e70018             movem.l  a3-a4, -(a7)
  000FFC  206eff48             movea.l  -$b8(a6), a0
  001000  a01f                 _DisposePtr                              ; trap $A01F
  001002  4cdf1800             movem.l  (a7)+, a3-a4
  001006  2d7c0000000cffb4     move.l   #$c, -$4c(a6)
  00100E  6000feec             bra.w    loc_0EFC

loc_1012:
  001012  48e70018             movem.l  a3-a4, -(a7)
  001016  206effec             movea.l  -$14(a6), a0
  00101A  a029                 _HLock                                   ; trap $A029
  00101C  4cdf1800             movem.l  (a7)+, a3-a4
  001020  206effec             movea.l  -$14(a6), a0
  001024  2d50ffd0             move.l   (a0), -$30(a6)
  001028  296effec000c         move.l   -$14(a6), $c(a4)
  00102E  206effd0             movea.l  -$30(a6), a0
  001032  226effd0             movea.l  -$30(a6), a1
  001036  1029000d             move.b   $d(a1), d0
  00103A  e508                 lsl.b    #$2, d0
  00103C  024000ff             andi.w   #$ff, d0
  001040  02800000ffff         andi.l   #$ffff, d0
  001046  d1c0                 adda.l   d0, a0
  001048  d1fc00000010         adda.l   #$10, a0
  00104E  2888                 move.l   a0, (a4)
  001050  296effb00010         move.l   -$50(a6), $10(a4)
  001056  206effd0             movea.l  -$30(a6), a0
  00105A  1028000d             move.b   $d(a0), d0
  00105E  0280000000ff         andi.l   #$ff, d0
  001064  2d40ffa0             move.l   d0, -$60(a6)
  001068  48e70018             movem.l  a3-a4, -(a7)
  00106C  202effec             move.l   -$14(a6), d0
  001070  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001074  4cdf1800             movem.l  (a7)+, a3-a4
  001078  2d40ff90             move.l   d0, -$70(a6)
  00107C  296eff900004         move.l   -$70(a6), $4(a4)
  001082  42ac0008             clr.l    $8(a4)
  001086  2b6eff90edcc         move.l   -$70(a6), -$1234(a5)
  00108C  4efa01e6             jmp      loc_1274(pc)

loc_1090:
  001090  206effd0             movea.l  -$30(a6), a0
  001094  0c280001000d         cmpi.b   #$1, $d(a0)
  00109A  6700000e             beq.w    loc_10AA
  00109E  2d7c0000000cffb4     move.l   #$c, -$4c(a6)
  0010A6  6000fe54             bra.w    loc_0EFC

loc_10AA:
  0010AA  206effd0             movea.l  -$30(a6), a0
  0010AE  2d680010ffa4         move.l   $10(a0), -$5c(a6)
  0010B4  206effcc             movea.l  -$34(a6), a0
  0010B8  1028000d             move.b   $d(a0), d0
  0010BC  0280000000ff         andi.l   #$ff, d0
  0010C2  b0aeffa4             cmp.l    -$5c(a6), d0
  0010C6  6700000e             beq.w    loc_10D6
  0010CA  2d7c00000008ffb4     move.l   #$8, -$4c(a6)
  0010D2  6000fe28             bra.w    loc_0EFC

loc_10D6:
  0010D6  48e70018             movem.l  a3-a4, -(a7)
  0010DA  7014                 moveq    #$14, d0
  0010DC  222effa4             move.l   -$5c(a6), d1
  0010E0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0010E4  2001                 move.l   d1, d0
  0010E6  a11e                 _NewPtr                                  ; trap $A11E
  0010E8  4cdf1800             movem.l  (a7)+, a3-a4
  0010EC  2848                 movea.l  a0, a4
  0010EE  2e0c                 move.l   a4, d7
  0010F0  6600000e             bne.w    loc_1100
  0010F4  2d7c00000003ffb4     move.l   #$3, -$4c(a6)
  0010FC  6000fdfe             bra.w    loc_0EFC

loc_1100:
  001100  2d7c00000001ff90     move.l   #$1, -$70(a6)
  001108  42aeffa0             clr.l    -$60(a6)
  00110C  2d6effb0ff88         move.l   -$50(a6), -$78(a6)
  001112  48e70018             movem.l  a3-a4, -(a7)
  001116  242effa4             move.l   -$5c(a6), d2
  00111A  5382                 subq.l   #$1, d2
  00111C  202effd0             move.l   -$30(a6), d0
  001120  486effc4             pea.l    -$3c(a6)
  001124  221f                 move.l   (a7)+, d1
  001126  4ead0252             jsr      $252(a5)                        ; -> CODE 5 JT70
  00112A  4cdf1800             movem.l  (a7)+, a3-a4
  00112E  202effa4             move.l   -$5c(a6), d0
  001132  5380                 subq.l   #$1, d0
  001134  2d40ff9c             move.l   d0, -$64(a6)
  001138  264c                 movea.l  a4, a3
  00113A  202eff9c             move.l   -$64(a6), d0
  00113E  7214                 moveq    #$14, d1
  001140  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001144  d7c1                 adda.l   d1, a3
  001146  2b7cffffffffedcc     move.l   #$ffffffff, -$1234(a5)

loc_114E:
  00114E  2e2eff9c             move.l   -$64(a6), d7
  001152  6d00010e             blt.w    loc_1262
  001156  206effc4             movea.l  -$3c(a6), a0
  00115A  2d50ffdc             move.l   (a0), -$24(a6)
  00115E  276effdc000c         move.l   -$24(a6), $c(a3)
  001164  2e2effdc             move.l   -$24(a6), d7
  001168  67000092             beq.w    loc_11FC
  00116C  48e70018             movem.l  a3-a4, -(a7)
  001170  486effdc             pea.l    -$24(a6)
  001174  201f                 move.l   (a7)+, d0
  001176  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  00117A  4cdf1800             movem.l  (a7)+, a3-a4
  00117E  2d40ffb4             move.l   d0, -$4c(a6)
  001182  2e2effb4             move.l   -$4c(a6), d7
  001186  67000014             beq.w    loc_119C
  00118A  48e70018             movem.l  a3-a4, -(a7)
  00118E  206eff48             movea.l  -$b8(a6), a0
  001192  a01f                 _DisposePtr                              ; trap $A01F
  001194  4cdf1800             movem.l  (a7)+, a3-a4
  001198  6000fd62             bra.w    loc_0EFC

loc_119C:
  00119C  48e70018             movem.l  a3-a4, -(a7)
  0011A0  206effdc             movea.l  -$24(a6), a0
  0011A4  a029                 _HLock                                   ; trap $A029
  0011A6  4cdf1800             movem.l  (a7)+, a3-a4
  0011AA  206effdc             movea.l  -$24(a6), a0
  0011AE  2050                 movea.l  (a0), a0
  0011B0  226effdc             movea.l  -$24(a6), a1
  0011B4  2251                 movea.l  (a1), a1
  0011B6  1029000d             move.b   $d(a1), d0
  0011BA  e508                 lsl.b    #$2, d0
  0011BC  024000ff             andi.w   #$ff, d0
  0011C0  02800000ffff         andi.l   #$ffff, d0
  0011C6  d1c0                 adda.l   d0, a0
  0011C8  d1fc00000010         adda.l   #$10, a0
  0011CE  2688                 move.l   a0, (a3)
  0011D0  48e70018             movem.l  a3-a4, -(a7)
  0011D4  202effdc             move.l   -$24(a6), d0
  0011D8  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0011DC  4cdf1800             movem.l  (a7)+, a3-a4
  0011E0  2d40ff98             move.l   d0, -$68(a6)
  0011E4  206effdc             movea.l  -$24(a6), a0
  0011E8  2050                 movea.l  (a0), a0
  0011EA  1028000d             move.b   $d(a0), d0
  0011EE  0280000000ff         andi.l   #$ff, d0
  0011F4  d1aeffa0             add.l    d0, -$60(a6)
  0011F8  4efa001a             jmp      loc_1214(pc)

loc_11FC:
  0011FC  4293                 clr.l    (a3)
  0011FE  206effcc             movea.l  -$34(a6), a0
  001202  202eff9c             move.l   -$64(a6), d0
  001206  e588                 lsl.l    #$2, d0
  001208  d1c0                 adda.l   d0, a0
  00120A  2d680010ff98         move.l   $10(a0), -$68(a6)
  001210  52aeffa0             addq.l   #$1, -$60(a6)

loc_1214:
  001214  276eff880010         move.l   -$78(a6), $10(a3)
  00121A  206effcc             movea.l  -$34(a6), a0
  00121E  202eff9c             move.l   -$64(a6), d0
  001222  e588                 lsl.l    #$2, d0
  001224  d1c0                 adda.l   d0, a0
  001226  20280010             move.l   $10(a0), d0
  00122A  222eff88             move.l   -$78(a6), d1
  00122E  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  001232  2d41ff88             move.l   d1, -$78(a6)
  001236  42ab0008             clr.l    $8(a3)
  00123A  276eff980004         move.l   -$68(a6), $4(a3)
  001240  202eff98             move.l   -$68(a6), d0
  001244  222eff90             move.l   -$70(a6), d1
  001248  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00124C  2d41ff90             move.l   d1, -$70(a6)
  001250  59aeffc4             subq.l   #$4, -$3c(a6)
  001254  97fc00000014         suba.l   #$14, a3
  00125A  53aeff9c             subq.l   #$1, -$64(a6)
  00125E  6000feee             bra.w    loc_114E

loc_1262:
  001262  0cad7fffffffedcc     cmpi.l   #$7fffffff, -$1234(a5)
  00126A  6f000008             ble.w    loc_1274
  00126E  2b6eff98edcc         move.l   -$68(a6), -$1234(a5)

loc_1274:
  001274  48e70018             movem.l  a3-a4, -(a7)
  001278  202effe0             move.l   -$20(a6), d0
  00127C  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001280  4cdf1800             movem.l  (a7)+, a3-a4
  001284  2d40ff9c             move.l   d0, -$64(a6)
  001288  0cae00000001ff9c     cmpi.l   #$1, -$64(a6)
  001290  6600000a             bne.w    loc_129C
  001294  42aeff94             clr.l    -$6c(a6)
  001298  4efa0038             jmp      loc_12D2(pc)

loc_129C:
  00129C  48e70018             movem.l  a3-a4, -(a7)
  0012A0  202effe0             move.l   -$20(a6), d0
  0012A4  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0012A8  4cdf1800             movem.l  (a7)+, a3-a4
  0012AC  b0aeff90             cmp.l    -$70(a6), d0
  0012B0  67000020             beq.w    loc_12D2
  0012B4  2d7c00000009ffb4     move.l   #$9, -$4c(a6)
  0012BC  48e70018             movem.l  a3-a4, -(a7)
  0012C0  206eff48             movea.l  -$b8(a6), a0
  0012C4  a01f                 _DisposePtr                              ; trap $A01F
  0012C6  4cdf1800             movem.l  (a7)+, a3-a4
  0012CA  202effb4             move.l   -$4c(a6), d0
  0012CE  6000f7a8             bra.w    loc_0A78

loc_12D2:
  0012D2  48e70018             movem.l  a3-a4, -(a7)
  0012D6  206effcc             movea.l  -$34(a6), a0
  0012DA  1428000c             move.b   $c(a0), d2
  0012DE  0282000000ff         andi.l   #$ff, d2
  0012E4  486effe4             pea.l    -$1c(a6)
  0012E8  201f                 move.l   (a7)+, d0
  0012EA  4281                 clr.l    d1
  0012EC  262effa0             move.l   -$60(a6), d3
  0012F0  282eff90             move.l   -$70(a6), d4
  0012F4  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0012F8  4cdf1800             movem.l  (a7)+, a3-a4
  0012FC  2d40ffb4             move.l   d0, -$4c(a6)
  001300  2e2effb4             move.l   -$4c(a6), d7
  001304  67000018             beq.w    loc_131E
  001308  48e70018             movem.l  a3-a4, -(a7)
  00130C  206eff48             movea.l  -$b8(a6), a0
  001310  a01f                 _DisposePtr                              ; trap $A01F
  001312  4cdf1800             movem.l  (a7)+, a3-a4
  001316  202effb4             move.l   -$4c(a6), d0
  00131A  6000f75c             bra.w    loc_0A78

loc_131E:
  00131E  48e70018             movem.l  a3-a4, -(a7)
  001322  206effe4             movea.l  -$1c(a6), a0
  001326  a029                 _HLock                                   ; trap $A029
  001328  4cdf1800             movem.l  (a7)+, a3-a4
  00132C  206effe4             movea.l  -$1c(a6), a0
  001330  2d50ffc8             move.l   (a0), -$38(a6)
  001334  48e70018             movem.l  a3-a4, -(a7)
  001338  202effe8             move.l   -$18(a6), d0
  00133C  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001340  4cdf1800             movem.l  (a7)+, a3-a4
  001344  2d40ff8c             move.l   d0, -$74(a6)
  001348  206effc8             movea.l  -$38(a6), a0
  00134C  226effc8             movea.l  -$38(a6), a1
  001350  1029000d             move.b   $d(a1), d0
  001354  e508                 lsl.b    #$2, d0
  001356  024000ff             andi.w   #$ff, d0
  00135A  02800000ffff         andi.l   #$ffff, d0
  001360  d1c0                 adda.l   d0, a0
  001362  d1fc00000010         adda.l   #$10, a0
  001368  2d48ffc4             move.l   a0, -$3c(a6)
  00136C  206effcc             movea.l  -$34(a6), a0
  001370  226effcc             movea.l  -$34(a6), a1
  001374  1029000d             move.b   $d(a1), d0
  001378  e508                 lsl.b    #$2, d0
  00137A  024000ff             andi.w   #$ff, d0
  00137E  02800000ffff         andi.l   #$ffff, d0
  001384  d1c0                 adda.l   d0, a0
  001386  d1fc00000010         adda.l   #$10, a0
  00138C  2d48ffc0             move.l   a0, -$40(a6)
  001390  41edf130             lea.l    -$ed0(a5), a0
  001394  302df12e             move.w   -$ed2(a5), d0
  001398  c1fc019a             muls.w   #$19a, d0
  00139C  d1c0                 adda.l   d0, a0
  00139E  2d68013eff84         move.l   $13e(a0), -$7c(a6)
  0013A4  2e2eff84             move.l   -$7c(a6), d7
  0013A8  66000006             bne.w    loc_13B0
  0013AC  53aeff8c             subq.l   #$1, -$74(a6)

loc_13B0:
  0013B0  2e2eff80             move.l   -$80(a6), d7
  0013B4  66000122             bne.w    loc_14D8

loc_13B8:
  0013B8  53aeff90             subq.l   #$1, -$70(a6)
  0013BC  202eff90             move.l   -$70(a6), d0
  0013C0  5280                 addq.l   #$1, d0
  0013C2  4a80                 tst.l    d0
  0013C4  6700010e             beq.w    loc_14D4
  0013C8  2d6effc0ffbc         move.l   -$40(a6), -$44(a6)
  0013CE  264c                 movea.l  a4, a3
  0013D0  42aeff9c             clr.l    -$64(a6)

loc_13D4:
  0013D4  202eff9c             move.l   -$64(a6), d0
  0013D8  b0aeffa4             cmp.l    -$5c(a6), d0
  0013DC  6c000070             bge.w    loc_144E
  0013E0  2e13                 move.l   (a3), d7
  0013E2  6600000c             bne.w    loc_13F0
  0013E6  2d6b0008ff98         move.l   $8(a3), -$68(a6)
  0013EC  4efa0044             jmp      loc_1432(pc)

loc_13F0:
  0013F0  204b                 movea.l  a3, a0
  0013F2  2253                 movea.l  (a3), a1
  0013F4  20280008             move.l   $8(a0), d0
  0013F8  e588                 lsl.l    #$2, d0
  0013FA  d3c0                 adda.l   d0, a1
  0013FC  2d51ff98             move.l   (a1), -$68(a6)
  001400  202eff84             move.l   -$7c(a6), d0
  001404  91aeff98             sub.l    d0, -$68(a6)
  001408  2e2eff98             move.l   -$68(a6), d7
  00140C  6d0a                 blt.b    loc_1418
  00140E  202eff98             move.l   -$68(a6), d0
  001412  b0aeff8c             cmp.l    -$74(a6), d0
  001416  6f06                 ble.b    loc_141E

loc_1418:
  001418  103c0001             move.b   #$1, d0
  00141C  6002                 bra.b    loc_1420

loc_141E:
  00141E  4200                 clr.b    d0

loc_1420:
  001420  4a00                 tst.b    d0
  001422  6700000e             beq.w    loc_1432
  001426  2d7c00000007ffb4     move.l   #$7, -$4c(a6)
  00142E  4efa033a             jmp      loc_176A(pc)

loc_1432:
  001432  202b0010             move.l   $10(a3), d0
  001436  222eff98             move.l   -$68(a6), d1
  00143A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00143E  d3aeffbc             add.l    d1, -$44(a6)
  001442  d7fc00000014         adda.l   #$14, a3
  001448  52aeff9c             addq.l   #$1, -$64(a6)
  00144C  6086                 bra.b    loc_13D4

loc_144E:
  00144E  48e70018             movem.l  a3-a4, -(a7)
  001452  206effb8             movea.l  -$48(a6), a0
  001456  226effc4             movea.l  -$3c(a6), a1
  00145A  202effb0             move.l   -$50(a6), d0
  00145E  a02e                 _BlockMove                               ; trap $A02E
  001460  4cdf1800             movem.l  (a7)+, a3-a4
  001464  48e70018             movem.l  a3-a4, -(a7)
  001468  206effb8             movea.l  -$48(a6), a0
  00146C  226effbc             movea.l  -$44(a6), a1
  001470  202effb0             move.l   -$50(a6), d0
  001474  a02e                 _BlockMove                               ; trap $A02E
  001476  4cdf1800             movem.l  (a7)+, a3-a4
  00147A  202eff94             move.l   -$6c(a6), d0
  00147E  d1aeffb8             add.l    d0, -$48(a6)
  001482  202effb0             move.l   -$50(a6), d0
  001486  d1aeffc4             add.l    d0, -$3c(a6)
  00148A  202effa4             move.l   -$5c(a6), d0
  00148E  5380                 subq.l   #$1, d0
  001490  264c                 movea.l  a4, a3
  001492  7214                 moveq    #$14, d1
  001494  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001498  d7c1                 adda.l   d1, a3
  00149A  42aeff9c             clr.l    -$64(a6)

loc_149E:
  00149E  202eff9c             move.l   -$64(a6), d0
  0014A2  b0aeffa4             cmp.l    -$5c(a6), d0
  0014A6  6c000028             bge.w    loc_14D0
  0014AA  52ab0008             addq.l   #$1, $8(a3)
  0014AE  204b                 movea.l  a3, a0
  0014B0  202b0008             move.l   $8(a3), d0
  0014B4  b0a80004             cmp.l    $4(a0), d0
  0014B8  6c000006             bge.w    loc_14C0
  0014BC  4efa0012             jmp      loc_14D0(pc)

loc_14C0:
  0014C0  42ab0008             clr.l    $8(a3)
  0014C4  97fc00000014         suba.l   #$14, a3
  0014CA  52aeff9c             addq.l   #$1, -$64(a6)
  0014CE  60ce                 bra.b    loc_149E

loc_14D0:
  0014D0  6000fee6             bra.w    loc_13B8

loc_14D4:
  0014D4  4efa016c             jmp      loc_1642(pc)

loc_14D8:
  0014D8  206effc0             movea.l  -$40(a6), a0
  0014DC  226effc0             movea.l  -$40(a6), a1
  0014E0  d1fc0000000e         adda.l   #$e, a0
  0014E6  2288                 move.l   a0, (a1)
  0014E8  206effc4             movea.l  -$3c(a6), a0
  0014EC  226effc4             movea.l  -$3c(a6), a1
  0014F0  d1fc0000000e         adda.l   #$e, a0
  0014F6  2288                 move.l   a0, (a1)
  0014F8  206effb8             movea.l  -$48(a6), a0
  0014FC  226effb8             movea.l  -$48(a6), a1
  001500  d1fc0000000e         adda.l   #$e, a0
  001506  2288                 move.l   a0, (a1)
  001508  42aeff74             clr.l    -$8c(a6)
  00150C  42aeff78             clr.l    -$88(a6)

loc_1510:
  001510  53aeff90             subq.l   #$1, -$70(a6)
  001514  202eff90             move.l   -$70(a6), d0
  001518  5280                 addq.l   #$1, d0
  00151A  4a80                 tst.l    d0
  00151C  67000124             beq.w    loc_1642
  001520  42aeff7c             clr.l    -$84(a6)
  001524  264c                 movea.l  a4, a3
  001526  42aeff9c             clr.l    -$64(a6)

loc_152A:
  00152A  202eff9c             move.l   -$64(a6), d0
  00152E  b0aeffa4             cmp.l    -$5c(a6), d0
  001532  6c000070             bge.w    loc_15A4
  001536  2e13                 move.l   (a3), d7
  001538  6600000c             bne.w    loc_1546
  00153C  2d6b0008ff98         move.l   $8(a3), -$68(a6)
  001542  4efa0044             jmp      loc_1588(pc)

loc_1546:
  001546  204b                 movea.l  a3, a0
  001548  2253                 movea.l  (a3), a1
  00154A  20280008             move.l   $8(a0), d0
  00154E  e588                 lsl.l    #$2, d0
  001550  d3c0                 adda.l   d0, a1
  001552  2d51ff98             move.l   (a1), -$68(a6)
  001556  202eff84             move.l   -$7c(a6), d0
  00155A  91aeff98             sub.l    d0, -$68(a6)
  00155E  2e2eff98             move.l   -$68(a6), d7
  001562  6d0a                 blt.b    loc_156E
  001564  202eff98             move.l   -$68(a6), d0
  001568  b0aeff8c             cmp.l    -$74(a6), d0
  00156C  6f06                 ble.b    loc_1574

loc_156E:
  00156E  103c0001             move.b   #$1, d0
  001572  6002                 bra.b    loc_1576

loc_1574:
  001574  4200                 clr.b    d0

loc_1576:
  001576  4a00                 tst.b    d0
  001578  6700000e             beq.w    loc_1588
  00157C  2d7c00000007ffb4     move.l   #$7, -$4c(a6)
  001584  4efa01e4             jmp      loc_176A(pc)

loc_1588:
  001588  202b0010             move.l   $10(a3), d0
  00158C  222eff98             move.l   -$68(a6), d1
  001590  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001594  d3aeff7c             add.l    d1, -$84(a6)
  001598  d7fc00000014         adda.l   #$14, a3
  00159E  52aeff9c             addq.l   #$1, -$64(a6)
  0015A2  6086                 bra.b    loc_152A

loc_15A4:
  0015A4  48e70018             movem.l  a3-a4, -(a7)
  0015A8  202effb8             move.l   -$48(a6), d0
  0015AC  222eff74             move.l   -$8c(a6), d1
  0015B0  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0015B4  4cdf1800             movem.l  (a7)+, a3-a4
  0015B8  2d40ff9c             move.l   d0, -$64(a6)
  0015BC  48e70018             movem.l  a3-a4, -(a7)
  0015C0  202effc4             move.l   -$3c(a6), d0
  0015C4  222eff78             move.l   -$88(a6), d1
  0015C8  242eff9c             move.l   -$64(a6), d2
  0015CC  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0015D0  4cdf1800             movem.l  (a7)+, a3-a4
  0015D4  48e70018             movem.l  a3-a4, -(a7)
  0015D8  202effc0             move.l   -$40(a6), d0
  0015DC  222eff7c             move.l   -$84(a6), d1
  0015E0  242eff9c             move.l   -$64(a6), d2
  0015E4  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0015E8  4cdf1800             movem.l  (a7)+, a3-a4
  0015EC  202eff94             move.l   -$6c(a6), d0
  0015F0  d1aeff74             add.l    d0, -$8c(a6)
  0015F4  52aeff78             addq.l   #$1, -$88(a6)
  0015F8  202effa4             move.l   -$5c(a6), d0
  0015FC  5380                 subq.l   #$1, d0
  0015FE  264c                 movea.l  a4, a3
  001600  7214                 moveq    #$14, d1
  001602  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001606  d7c1                 adda.l   d1, a3
  001608  42aeff9c             clr.l    -$64(a6)

loc_160C:
  00160C  202eff9c             move.l   -$64(a6), d0
  001610  b0aeffa4             cmp.l    -$5c(a6), d0
  001614  6c000028             bge.w    loc_163E
  001618  52ab0008             addq.l   #$1, $8(a3)
  00161C  204b                 movea.l  a3, a0
  00161E  202b0008             move.l   $8(a3), d0
  001622  b0a80004             cmp.l    $4(a0), d0
  001626  6c000006             bge.w    loc_162E
  00162A  4efa0012             jmp      loc_163E(pc)

loc_162E:
  00162E  42ab0008             clr.l    $8(a3)
  001632  97fc00000014         suba.l   #$14, a3
  001638  52aeff9c             addq.l   #$1, -$64(a6)
  00163C  60ce                 bra.b    loc_160C

loc_163E:
  00163E  6000fed0             bra.w    loc_1510

loc_1642:
  001642  206effe4             movea.l  -$1c(a6), a0
  001646  2050                 movea.l  (a0), a0
  001648  d1fc00000010         adda.l   #$10, a0
  00164E  2d48ffc0             move.l   a0, -$40(a6)
  001652  264c                 movea.l  a4, a3
  001654  42aeff9c             clr.l    -$64(a6)

loc_1658:
  001658  202eff9c             move.l   -$64(a6), d0
  00165C  b0aeffa4             cmp.l    -$5c(a6), d0
  001660  6c000072             bge.w    loc_16D4
  001664  2e2b000c             move.l   $c(a3), d7
  001668  67000030             beq.w    loc_169A
  00166C  206b000c             movea.l  $c(a3), a0
  001670  2d50ffd0             move.l   (a0), -$30(a6)
  001674  206effd0             movea.l  -$30(a6), a0
  001678  d1fc00000010         adda.l   #$10, a0
  00167E  2d48ffc4             move.l   a0, -$3c(a6)
  001682  206effd0             movea.l  -$30(a6), a0
  001686  1028000d             move.b   $d(a0), d0
  00168A  e508                 lsl.b    #$2, d0
  00168C  0280000000ff         andi.l   #$ff, d0
  001692  2d40ff98             move.l   d0, -$68(a6)
  001696  4efa0012             jmp      loc_16AA(pc)

loc_169A:
  00169A  204b                 movea.l  a3, a0
  00169C  5888                 addq.l   #$4, a0
  00169E  2d48ffc4             move.l   a0, -$3c(a6)
  0016A2  2d7c00000004ff98     move.l   #$4, -$68(a6)

loc_16AA:
  0016AA  48e70018             movem.l  a3-a4, -(a7)
  0016AE  206effc4             movea.l  -$3c(a6), a0
  0016B2  226effc0             movea.l  -$40(a6), a1
  0016B6  202eff98             move.l   -$68(a6), d0
  0016BA  a02e                 _BlockMove                               ; trap $A02E
  0016BC  4cdf1800             movem.l  (a7)+, a3-a4
  0016C0  d7fc00000014         adda.l   #$14, a3
  0016C6  202eff98             move.l   -$68(a6), d0
  0016CA  d1aeffc0             add.l    d0, -$40(a6)
  0016CE  52aeff9c             addq.l   #$1, -$64(a6)
  0016D2  6084                 bra.b    loc_1658

loc_16D4:
  0016D4  206effe8             movea.l  -$18(a6), a0
  0016D8  b1edfb9e             cmpa.l   -$462(a5), a0
  0016DC  66000058             bne.w    loc_1736
  0016E0  206effe8             movea.l  -$18(a6), a0
  0016E4  2050                 movea.l  (a0), a0
  0016E6  1028000c             move.b   $c(a0), d0
  0016EA  4efa003c             jmp      loc_1728(pc)

loc_16EE:
  0016EE  48e70018             movem.l  a3-a4, -(a7)
  0016F2  2f2dfafe             move.l   -$502(a5), -(a7)
  0016F6  a873                 _SetPort                                 ; trap $A873
  0016F8  4cdf1800             movem.l  (a7)+, a3-a4
  0016FC  48e70018             movem.l  a3-a4, -(a7)
  001700  486dfb12             pea.l    -$4ee(a5)
  001704  a928                 _InvalRect                               ; trap $A928
  001706  4cdf1800             movem.l  (a7)+, a3-a4
  00170A  4efa002a             jmp      loc_1736(pc)

loc_170E:
  00170E  48e70018             movem.l  a3-a4, -(a7)
  001712  2f2dfafe             move.l   -$502(a5), -(a7)
  001716  a92d                 _CloseWindow                             ; trap $A92D
  001718  4cdf1800             movem.l  (a7)+, a3-a4
  00171C  42adfb9e             clr.l    -$462(a5)
  001720  42adfafe             clr.l    -$502(a5)
  001724  4efa0010             jmp      loc_1736(pc)

loc_1728:
  001728  0c00000d             cmpi.b   #$d, d0
  00172C  67c0                 beq.b    loc_16EE
  00172E  0c00000e             cmpi.b   #$e, d0
  001732  67ba                 beq.b    loc_16EE
  001734  60d8                 bra.b    loc_170E

loc_1736:
  001736  206effe8             movea.l  -$18(a6), a0
  00173A  2050                 movea.l  (a0), a0
  00173C  3e28000e             move.w   $e(a0), d7
  001740  67000024             beq.w    loc_1766
  001744  48e70018             movem.l  a3-a4, -(a7)
  001748  202effe8             move.l   -$18(a6), d0
  00174C  7201                 moveq    #$1, d1
  00174E  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  001752  4cdf1800             movem.l  (a7)+, a3-a4
  001756  2d40ffb4             move.l   d0, -$4c(a6)
  00175A  2e2effb4             move.l   -$4c(a6), d7
  00175E  67000006             beq.w    loc_1766
  001762  4efa0006             jmp      loc_176A(pc)

loc_1766:
  001766  42aeffb4             clr.l    -$4c(a6)

loc_176A:
  00176A  264c                 movea.l  a4, a3
  00176C  42aeff9c             clr.l    -$64(a6)

loc_1770:
  001770  202eff9c             move.l   -$64(a6), d0
  001774  b0aeffa4             cmp.l    -$5c(a6), d0
  001778  6c00002a             bge.w    loc_17A4
  00177C  2d6b000cffdc         move.l   $c(a3), -$24(a6)
  001782  2e2effdc             move.l   -$24(a6), d7
  001786  67000010             beq.w    loc_1798
  00178A  48e70018             movem.l  a3-a4, -(a7)
  00178E  206effdc             movea.l  -$24(a6), a0
  001792  a02a                 _HUnlock                                 ; trap $A02A
  001794  4cdf1800             movem.l  (a7)+, a3-a4

loc_1798:
  001798  d7fc00000014         adda.l   #$14, a3
  00179E  52aeff9c             addq.l   #$1, -$64(a6)
  0017A2  60cc                 bra.b    loc_1770

loc_17A4:
  0017A4  48e70018             movem.l  a3-a4, -(a7)
  0017A8  206effe8             movea.l  -$18(a6), a0
  0017AC  a02a                 _HUnlock                                 ; trap $A02A
  0017AE  4cdf1800             movem.l  (a7)+, a3-a4
  0017B2  48e70018             movem.l  a3-a4, -(a7)
  0017B6  206effec             movea.l  -$14(a6), a0
  0017BA  a02a                 _HUnlock                                 ; trap $A02A
  0017BC  4cdf1800             movem.l  (a7)+, a3-a4
  0017C0  48e70018             movem.l  a3-a4, -(a7)
  0017C4  206effe4             movea.l  -$1c(a6), a0
  0017C8  a02a                 _HUnlock                                 ; trap $A02A
  0017CA  4cdf1800             movem.l  (a7)+, a3-a4
  0017CE  48e70018             movem.l  a3-a4, -(a7)
  0017D2  206effe0             movea.l  -$20(a6), a0
  0017D6  a02a                 _HUnlock                                 ; trap $A02A
  0017D8  4cdf1800             movem.l  (a7)+, a3-a4
  0017DC  48e70018             movem.l  a3-a4, -(a7)
  0017E0  206eff48             movea.l  -$b8(a6), a0
  0017E4  a01f                 _DisposePtr                              ; trap $A01F
  0017E6  4cdf1800             movem.l  (a7)+, a3-a4
  0017EA  206effd8             movea.l  -$28(a6), a0
  0017EE  b1eeffe0             cmpa.l   -$20(a6), a0
  0017F2  67000012             beq.w    loc_1806
  0017F6  48e70018             movem.l  a3-a4, -(a7)
  0017FA  202effe0             move.l   -$20(a6), d0
  0017FE  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001802  4cdf1800             movem.l  (a7)+, a3-a4

loc_1806:
  001806  2e2effb4             move.l   -$4c(a6), d7
  00180A  6600006e             bne.w    loc_187A
  00180E  206effe4             movea.l  -$1c(a6), a0
  001812  2050                 movea.l  (a0), a0
  001814  3e28000e             move.w   $e(a0), d7
  001818  67000038             beq.w    loc_1852
  00181C  48e70018             movem.l  a3-a4, -(a7)
  001820  202effe4             move.l   -$1c(a6), d0
  001824  7201                 moveq    #$1, d1
  001826  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  00182A  4cdf1800             movem.l  (a7)+, a3-a4
  00182E  2d40ffb4             move.l   d0, -$4c(a6)
  001832  2e2effb4             move.l   -$4c(a6), d7
  001836  6700001a             beq.w    loc_1852
  00183A  48e70018             movem.l  a3-a4, -(a7)
  00183E  202effe4             move.l   -$1c(a6), d0
  001842  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001846  4cdf1800             movem.l  (a7)+, a3-a4
  00184A  202effb4             move.l   -$4c(a6), d0
  00184E  6000f228             bra.w    loc_0A78

loc_1852:
  001852  48e70018             movem.l  a3-a4, -(a7)
  001856  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00185A  4cdf1800             movem.l  (a7)+, a3-a4
  00185E  48e70018             movem.l  a3-a4, -(a7)
  001862  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001866  4cdf1800             movem.l  (a7)+, a3-a4
  00186A  48e70018             movem.l  a3-a4, -(a7)
  00186E  202effe4             move.l   -$1c(a6), d0
  001872  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001876  4cdf1800             movem.l  (a7)+, a3-a4

loc_187A:
  00187A  202effb4             move.l   -$4c(a6), d0
  00187E  6000f1f8             bra.w    loc_0A78

JT225:
  001882  4e56ffb4             link.w   a6, #$ffb4
  001886  2d4efffc             move.l   a6, -$4(a6)
  00188A  486efff4             pea.l    -$c(a6)
  00188E  201f                 move.l   (a7)+, d0
  001890  4281                 clr.l    d1
  001892  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001896  2d40ffe0             move.l   d0, -$20(a6)
  00189A  2e2effe0             move.l   -$20(a6), d7
  00189E  6700000a             beq.w    loc_18AA
  0018A2  202effe0             move.l   -$20(a6), d0

loc_18A6:
  0018A6  4e5e                 unlk     a6
  0018A8  4e75                 rts

loc_18AA:
  0018AA  486efff0             pea.l    -$10(a6)
  0018AE  201f                 move.l   (a7)+, d0
  0018B0  7201                 moveq    #$1, d1
  0018B2  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0018B6  2d40ffe0             move.l   d0, -$20(a6)
  0018BA  2e2effe0             move.l   -$20(a6), d7
  0018BE  67000008             beq.w    loc_18C8
  0018C2  202effe0             move.l   -$20(a6), d0
  0018C6  60de                 bra.b    loc_18A6

loc_18C8:
  0018C8  206efff0             movea.l  -$10(a6), a0
  0018CC  2d50ffe8             move.l   (a0), -$18(a6)
  0018D0  206effe8             movea.l  -$18(a6), a0
  0018D4  082800070004         btst.b   #$7, $4(a0)
  0018DA  6712                 beq.b    loc_18EE
  0018DC  206effe8             movea.l  -$18(a6), a0
  0018E0  0c280006000c         cmpi.b   #$6, $c(a0)
  0018E6  6606                 bne.b    loc_18EE
  0018E8  103c0001             move.b   #$1, d0
  0018EC  6002                 bra.b    loc_18F0

loc_18EE:
  0018EE  4200                 clr.b    d0

loc_18F0:
  0018F0  4a00                 tst.b    d0
  0018F2  6712                 beq.b    loc_1906
  0018F4  206effe8             movea.l  -$18(a6), a0
  0018F8  0c280001000d         cmpi.b   #$1, $d(a0)
  0018FE  6606                 bne.b    loc_1906
  001900  103c0001             move.b   #$1, d0
  001904  6002                 bra.b    loc_1908

loc_1906:
  001906  4200                 clr.b    d0

loc_1908:
  001908  4a00                 tst.b    d0
  00190A  6700008e             beq.w    loc_199A
  00190E  2d6efff0ffec         move.l   -$10(a6), -$14(a6)
  001914  202efff0             move.l   -$10(a6), d0
  001918  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00191C  2d40ffdc             move.l   d0, -$24(a6)
  001920  222effdc             move.l   -$24(a6), d1
  001924  5281                 addq.l   #$1, d1
  001926  202efff0             move.l   -$10(a6), d0
  00192A  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  00192E  206efff0             movea.l  -$10(a6), a0
  001932  2d50ffe8             move.l   (a0), -$18(a6)
  001936  206effe8             movea.l  -$18(a6), a0
  00193A  226effe8             movea.l  -$18(a6), a1
  00193E  1029000d             move.b   $d(a1), d0
  001942  e508                 lsl.b    #$2, d0
  001944  024000ff             andi.w   #$ff, d0
  001948  02800000ffff         andi.l   #$ffff, d0
  00194E  d1c0                 adda.l   d0, a0
  001950  d1fc00000010         adda.l   #$10, a0
  001956  2d48ffe4             move.l   a0, -$1c(a6)
  00195A  206effe4             movea.l  -$1c(a6), a0
  00195E  226effe4             movea.l  -$1c(a6), a1
  001962  5889                 addq.l   #$4, a1
  001964  202effdc             move.l   -$24(a6), d0
  001968  e588                 lsl.l    #$2, d0
  00196A  a02e                 _BlockMove                               ; trap $A02E
  00196C  202effdc             move.l   -$24(a6), d0
  001970  5280                 addq.l   #$1, d0
  001972  206effe8             movea.l  -$18(a6), a0
  001976  21400010             move.l   d0, $10(a0)
  00197A  486efff4             pea.l    -$c(a6)
  00197E  201f                 move.l   (a7)+, d0
  001980  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  001984  206effe4             movea.l  -$1c(a6), a0
  001988  20aefff4             move.l   -$c(a6), (a0)
  00198C  486efff4             pea.l    -$c(a6)
  001990  201f                 move.l   (a7)+, d0
  001992  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001996  4efa0084             jmp      loc_1A1C(pc)

loc_199A:
  00199A  486effec             pea.l    -$14(a6)
  00199E  201f                 move.l   (a7)+, d0
  0019A0  4281                 clr.l    d1
  0019A2  7406                 moveq    #$6, d2
  0019A4  7601                 moveq    #$1, d3
  0019A6  7802                 moveq    #$2, d4
  0019A8  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0019AC  2d40ffe0             move.l   d0, -$20(a6)
  0019B0  2e2effe0             move.l   -$20(a6), d7
  0019B4  6700000a             beq.w    loc_19C0
  0019B8  202effe0             move.l   -$20(a6), d0
  0019BC  6000fee8             bra.w    loc_18A6

loc_19C0:
  0019C0  206effec             movea.l  -$14(a6), a0
  0019C4  2d50ffe8             move.l   (a0), -$18(a6)
  0019C8  206effe8             movea.l  -$18(a6), a0
  0019CC  217c000000020010     move.l   #$2, $10(a0)
  0019D4  486efff4             pea.l    -$c(a6)
  0019D8  201f                 move.l   (a7)+, d0
  0019DA  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  0019DE  486efff0             pea.l    -$10(a6)
  0019E2  201f                 move.l   (a7)+, d0
  0019E4  4ead05c2             jsr      $5c2(a5)                        ; -> CODE 16 JT180
  0019E8  206effe8             movea.l  -$18(a6), a0
  0019EC  216efff40014         move.l   -$c(a6), $14(a0)
  0019F2  206effe8             movea.l  -$18(a6), a0
  0019F6  216efff00018         move.l   -$10(a6), $18(a0)
  0019FC  486efff4             pea.l    -$c(a6)
  001A00  201f                 move.l   (a7)+, d0
  001A02  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001A06  486efff0             pea.l    -$10(a6)
  001A0A  201f                 move.l   (a7)+, d0
  001A0C  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001A10  202effec             move.l   -$14(a6), d0
  001A14  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001A18  2d40ffe0             move.l   d0, -$20(a6)

loc_1A1C:
  001A1C  202effe0             move.l   -$20(a6), d0
  001A20  6000fe84             bra.w    loc_18A6

JT224:
  001A24  4e56ffc4             link.w   a6, #$ffc4
  001A28  2d4efffc             move.l   a6, -$4(a6)
  001A2C  486effec             pea.l    -$14(a6)
  001A30  201f                 move.l   (a7)+, d0
  001A32  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001A36  2d40fff4             move.l   d0, -$c(a6)
  001A3A  2e2efff4             move.l   -$c(a6), d7
  001A3E  6700000a             beq.w    loc_1A4A
  001A42  202efff4             move.l   -$c(a6), d0

loc_1A46:
  001A46  4e5e                 unlk     a6
  001A48  4e75                 rts

loc_1A4A:
  001A4A  202effec             move.l   -$14(a6), d0
  001A4E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001A52  4a80                 tst.l    d0
  001A54  66000008             bne.w    loc_1A5E
  001A58  202efff4             move.l   -$c(a6), d0
  001A5C  60e8                 bra.b    loc_1A46

loc_1A5E:
  001A5E  486deda8             pea.l    -$1258(a5)
  001A62  201f                 move.l   (a7)+, d0
  001A64  4281                 clr.l    d1
  001A66  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001A6A  2d40fff4             move.l   d0, -$c(a6)
  001A6E  486effec             pea.l    -$14(a6)
  001A72  201f                 move.l   (a7)+, d0
  001A74  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  001A78  2d40fff4             move.l   d0, -$c(a6)
  001A7C  2e2efff4             move.l   -$c(a6), d7
  001A80  67000008             beq.w    loc_1A8A
  001A84  202efff4             move.l   -$c(a6), d0
  001A88  60bc                 bra.b    loc_1A46

loc_1A8A:
  001A8A  0c6dffffedac         cmpi.w   #$ffff, -$1254(a5)
  001A90  6600007e             bne.w    loc_1B10
  001A94  486deda8             pea.l    -$1258(a5)
  001A98  201f                 move.l   (a7)+, d0
  001A9A  7201                 moveq    #$1, d1
  001A9C  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001AA0  2d40fff4             move.l   d0, -$c(a6)
  001AA4  0cae00000015fff4     cmpi.l   #$15, -$c(a6)
  001AAC  66000006             bne.w    loc_1AB4
  001AB0  4280                 clr.l    d0
  001AB2  6092                 bra.b    loc_1A46

loc_1AB4:
  001AB4  2e2efff4             move.l   -$c(a6), d7
  001AB8  67000008             beq.w    loc_1AC2
  001ABC  202efff4             move.l   -$c(a6), d0
  001AC0  6084                 bra.b    loc_1A46

loc_1AC2:
  001AC2  3e2dedac             move.w   -$1254(a5), d7
  001AC6  6f00003c             ble.w    loc_1B04
  001ACA  2e2dedae             move.l   -$1252(a5), d7
  001ACE  6c000028             bge.w    loc_1AF8
  001AD2  486deda8             pea.l    -$1258(a5)
  001AD6  201f                 move.l   (a7)+, d0
  001AD8  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001ADC  2d40fff4             move.l   d0, -$c(a6)
  001AE0  486deda8             pea.l    -$1258(a5)
  001AE4  201f                 move.l   (a7)+, d0
  001AE6  4281                 clr.l    d1
  001AE8  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001AEC  2d40fff4             move.l   d0, -$c(a6)
  001AF0  42adedae             clr.l    -$1252(a5)
  001AF4  4efa000a             jmp      loc_1B00(pc)

loc_1AF8:
  001AF8  202efff4             move.l   -$c(a6), d0
  001AFC  6000ff48             bra.w    loc_1A46

loc_1B00:
  001B00  4efa000a             jmp      loc_1B0C(pc)

loc_1B04:
  001B04  202efff4             move.l   -$c(a6), d0
  001B08  6000ff3c             bra.w    loc_1A46

loc_1B0C:
  001B0C  4efa0012             jmp      loc_1B20(pc)

loc_1B10:
  001B10  3e2dedac             move.w   -$1254(a5), d7
  001B14  6c00000a             bge.w    loc_1B20
  001B18  202efff4             move.l   -$c(a6), d0
  001B1C  6000ff28             bra.w    loc_1A46

loc_1B20:
  001B20  206effec             movea.l  -$14(a6), a0
  001B24  a029                 _HLock                                   ; trap $A029
  001B26  206effec             movea.l  -$14(a6), a0
  001B2A  2050                 movea.l  (a0), a0
  001B2C  226effec             movea.l  -$14(a6), a1
  001B30  2251                 movea.l  (a1), a1
  001B32  1029000d             move.b   $d(a1), d0
  001B36  e508                 lsl.b    #$2, d0
  001B38  024000ff             andi.w   #$ff, d0
  001B3C  02800000ffff         andi.l   #$ffff, d0
  001B42  d1c0                 adda.l   d0, a0
  001B44  d1fc00000010         adda.l   #$10, a0
  001B4A  2d50fff0             move.l   (a0), -$10(a6)
  001B4E  3b680002edac         move.w   $2(a0), -$1254(a5)
  001B54  206effec             movea.l  -$14(a6), a0
  001B58  a02a                 _HUnlock                                 ; trap $A02A
  001B5A  1b7c0001edb2         move.b   #$1, -$124e(a5)
  001B60  486deda8             pea.l    -$1258(a5)
  001B64  201f                 move.l   (a7)+, d0
  001B66  4281                 clr.l    d1
  001B68  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001B6C  2d40fff4             move.l   d0, -$c(a6)
  001B70  2e2efff4             move.l   -$c(a6), d7
  001B74  6700000a             beq.w    loc_1B80
  001B78  202efff4             move.l   -$c(a6), d0
  001B7C  6000fec8             bra.w    loc_1A46

loc_1B80:
  001B80  41edf130             lea.l    -$ed0(a5), a0
  001B84  302df12e             move.w   -$ed2(a5), d0
  001B88  c1fc019a             muls.w   #$19a, d0
  001B8C  d1c0                 adda.l   d0, a0
  001B8E  08e800070198         bset.b   #$7, $198(a0)
  001B94  486deda8             pea.l    -$1258(a5)
  001B98  201f                 move.l   (a7)+, d0
  001B9A  7201                 moveq    #$1, d1
  001B9C  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001BA0  2d40fff4             move.l   d0, -$c(a6)
  001BA4  206deda8             movea.l  -$1258(a5), a0
  001BA8  2050                 movea.l  (a0), a0
  001BAA  202efff0             move.l   -$10(a6), d0
  001BAE  5280                 addq.l   #$1, d0
  001BB0  e588                 lsl.l    #$2, d0
  001BB2  d1c0                 adda.l   d0, a0
  001BB4  2d680010ffec         move.l   $10(a0), -$14(a6)
  001BBA  206effec             movea.l  -$14(a6), a0
  001BBE  2050                 movea.l  (a0), a0
  001BC0  082800030005         btst.b   #$3, $5(a0)
  001BC6  6700000a             beq.w    loc_1BD2
  001BCA  2d7c00000020fff4     move.l   #$20, -$c(a6)

loc_1BD2:
  001BD2  202efff4             move.l   -$c(a6), d0
  001BD6  6000fe6e             bra.w    loc_1A46

JT220:
  001BDA  4e56ffcc             link.w   a6, #$ffcc
  001BDE  2d4efffc             move.l   a6, -$4(a6)
  001BE2  41edf130             lea.l    -$ed0(a5), a0
  001BE6  302df12e             move.w   -$ed2(a5), d0
  001BEA  c1fc019a             muls.w   #$19a, d0
  001BEE  d1c0                 adda.l   d0, a0
  001BF0  08a800020198         bclr.b   #$2, $198(a0)
  001BF6  486deda8             pea.l    -$1258(a5)
  001BFA  201f                 move.l   (a7)+, d0
  001BFC  4281                 clr.l    d1
  001BFE  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001C02  2d40fff4             move.l   d0, -$c(a6)
  001C06  0c6dffffedac         cmpi.w   #$ffff, -$1254(a5)
  001C0C  6600001e             bne.w    loc_1C2C
  001C10  486deda8             pea.l    -$1258(a5)
  001C14  201f                 move.l   (a7)+, d0
  001C16  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001C1A  2d40fff4             move.l   d0, -$c(a6)
  001C1E  486deda8             pea.l    -$1258(a5)
  001C22  201f                 move.l   (a7)+, d0
  001C24  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001C28  2d40fff4             move.l   d0, -$c(a6)

loc_1C2C:
  001C2C  486deda8             pea.l    -$1258(a5)
  001C30  201f                 move.l   (a7)+, d0
  001C32  4281                 clr.l    d1
  001C34  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001C38  2d40fff4             move.l   d0, -$c(a6)
  001C3C  2e2efff4             move.l   -$c(a6), d7
  001C40  67000026             beq.w    loc_1C68

loc_1C44:
  001C44  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001C48  4a80                 tst.l    d0
  001C4A  66000004             bne.w    loc_1C50
  001C4E  60f4                 bra.b    loc_1C44

loc_1C50:
  001C50  0cae00000015fff4     cmpi.l   #$15, -$c(a6)
  001C58  66000008             bne.w    loc_1C62
  001C5C  4280                 clr.l    d0

loc_1C5E:
  001C5E  4e5e                 unlk     a6
  001C60  4e75                 rts

loc_1C62:
  001C62  202efff4             move.l   -$c(a6), d0
  001C66  60f6                 bra.b    loc_1C5E

loc_1C68:
  001C68  3e2dedac             move.w   -$1254(a5), d7
  001C6C  6e000012             bgt.w    loc_1C80
  001C70  486deda8             pea.l    -$1258(a5)
  001C74  201f                 move.l   (a7)+, d0
  001C76  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001C7A  2d40fff4             move.l   d0, -$c(a6)
  001C7E  60ac                 bra.b    loc_1C2C

loc_1C80:
  001C80  4efa0002             jmp      loc_1C84(pc)

loc_1C84:
  001C84  2e2dedae             move.l   -$1252(a5), d7
  001C88  6d000012             blt.w    loc_1C9C
  001C8C  486deda8             pea.l    -$1258(a5)
  001C90  201f                 move.l   (a7)+, d0
  001C92  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001C96  2d40fff4             move.l   d0, -$c(a6)
  001C9A  6090                 bra.b    loc_1C2C

loc_1C9C:
  001C9C  486deda8             pea.l    -$1258(a5)
  001CA0  201f                 move.l   (a7)+, d0
  001CA2  7201                 moveq    #$1, d1
  001CA4  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001CA8  2d40fff4             move.l   d0, -$c(a6)
  001CAC  2e2efff4             move.l   -$c(a6), d7
  001CB0  67000008             beq.w    loc_1CBA
  001CB4  202efff4             move.l   -$c(a6), d0
  001CB8  60a4                 bra.b    loc_1C5E

loc_1CBA:
  001CBA  41edf130             lea.l    -$ed0(a5), a0
  001CBE  302df12e             move.w   -$ed2(a5), d0
  001CC2  c1fc019a             muls.w   #$19a, d0
  001CC6  d1c0                 adda.l   d0, a0
  001CC8  102dedb2             move.b   -$124e(a5), d0
  001CCC  4880                 ext.w    d0
  001CCE  b068017e             cmp.w    $17e(a0), d0
  001CD2  6c000018             bge.w    loc_1CEC
  001CD6  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001CDA  2d40fff4             move.l   d0, -$c(a6)
  001CDE  2e2efff4             move.l   -$c(a6), d7
  001CE2  67000006             beq.w    loc_1CEA
  001CE6  4efa0004             jmp      loc_1CEC(pc)

loc_1CEA:
  001CEA  60ce                 bra.b    loc_1CBA

loc_1CEC:
  001CEC  202efff4             move.l   -$c(a6), d0
  001CF0  6000ff6c             bra.w    loc_1C5E
  001CF4  4e56ffd0             link.w   a6, #$ffd0
  001CF8  2d4efffc             move.l   a6, -$4(a6)
  001CFC  7011                 moveq    #$11, d0
  001CFE  4e5e                 unlk     a6
  001D00  4e75                 rts
  001D02  4e56ffd0             link.w   a6, #$ffd0
  001D06  2d4efffc             move.l   a6, -$4(a6)
  001D0A  7011                 moveq    #$11, d0
  001D0C  4e5e                 unlk     a6
  001D0E  4e75                 rts
