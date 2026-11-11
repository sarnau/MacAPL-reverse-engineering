; CODE 23  (4692 bytes; first jump-table entry at A5+$07D0, 46 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT249:
  000000  4e56ffcc             link.w   a6, #$ffcc
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  4280                 clr.l    d0
  00000C  4e5e                 unlk     a6
  00000E  4e75                 rts

JT267:
  000010  4e56ffc4             link.w   a6, #$ffc4
  000014  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00001A  206efff4             movea.l  -$c(a6), a0
  00001E  2050                 movea.l  (a0), a0
  000020  1e28000d             move.b   $d(a0), d7
  000024  67000008             beq.w    loc_002E
  000028  700c                 moveq    #$c, d0

loc_002A:
  00002A  4e5e                 unlk     a6
  00002C  4e75                 rts

loc_002E:
  00002E  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  000034  486efff0             pea.l    -$10(a6)
  000038  201f                 move.l   (a7)+, d0
  00003A  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  00003E  2d40ffec             move.l   d0, -$14(a6)
  000042  2e2effec             move.l   -$14(a6), d7
  000046  67000008             beq.w    loc_0050
  00004A  202effec             move.l   -$14(a6), d0
  00004E  60da                 bra.b    loc_002A

loc_0050:
  000050  206efff4             movea.l  -$c(a6), a0
  000054  2050                 movea.l  (a0), a0
  000056  2e280010             move.l   $10(a0), d7
  00005A  6c000006             bge.w    loc_0062
  00005E  700c                 moveq    #$c, d0
  000060  60c8                 bra.b    loc_002A

loc_0062:
  000062  206efff4             movea.l  -$c(a6), a0
  000066  2050                 movea.l  (a0), a0
  000068  0ca8000000010010     cmpi.l   #$1, $10(a0)
  000070  6f000006             ble.w    loc_0078
  000074  700c                 moveq    #$c, d0
  000076  60b2                 bra.b    loc_002A

loc_0078:
  000078  206efff4             movea.l  -$c(a6), a0
  00007C  2050                 movea.l  (a0), a0
  00007E  43edf130             lea.l    -$ed0(a5), a1
  000082  302df12e             move.w   -$ed2(a5), d0
  000086  c1fc019a             muls.w   #$19a, d0
  00008A  d3c0                 adda.l   d0, a1
  00008C  23680010013e         move.l   $10(a0), $13e(a1)
  000092  206efff0             movea.l  -$10(a6), a0
  000096  b1eefff4             cmpa.l   -$c(a6), a0
  00009A  6700000e             beq.w    loc_00AA
  00009E  202efff0             move.l   -$10(a6), d0
  0000A2  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  0000A6  2d40ffec             move.l   d0, -$14(a6)

loc_00AA:
  0000AA  202effec             move.l   -$14(a6), d0
  0000AE  6000ff7a             bra.w    loc_002A

JT271:
  0000B2  4e56ffba             link.w   a6, #$ffba
  0000B6  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0000BC  2038020c             move.l   $20c.w, d0
  0000C0  41eeffe2             lea.l    -$1e(a6), a0
  0000C4  a9c6                 _SecondsToDate                           ; trap $A9C6
  0000C6  2d7c00000001fff0     move.l   #$1, -$10(a6)

loc_00CE:
  0000CE  0cae00000008fff0     cmpi.l   #$8, -$10(a6)
  0000D6  6c00002c             bge.w    loc_0104
  0000DA  202efff0             move.l   -$10(a6), d0
  0000DE  5380                 subq.l   #$1, d0
  0000E0  41eeffe2             lea.l    -$1e(a6), a0
  0000E4  e388                 lsl.l    #$1, d0
  0000E6  d1c0                 adda.l   d0, a0
  0000E8  226efff4             movea.l  -$c(a6), a1
  0000EC  2251                 movea.l  (a1), a1
  0000EE  202efff0             move.l   -$10(a6), d0
  0000F2  e588                 lsl.l    #$2, d0
  0000F4  d3c0                 adda.l   d0, a1
  0000F6  3010                 move.w   (a0), d0
  0000F8  48c0                 ext.l    d0
  0000FA  23400010             move.l   d0, $10(a1)
  0000FE  52aefff0             addq.l   #$1, -$10(a6)
  000102  60ca                 bra.b    loc_00CE

loc_0104:
  000104  4280                 clr.l    d0
  000106  4e5e                 unlk     a6
  000108  4e75                 rts

JT286:
  00010A  4e56ffcc             link.w   a6, #$ffcc
  00010E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000114  4280                 clr.l    d0
  000116  4e5e                 unlk     a6
  000118  4e75                 rts

JT291:
  00011A  4e56ffcc             link.w   a6, #$ffcc
  00011E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000124  4280                 clr.l    d0
  000126  4e5e                 unlk     a6
  000128  4e75                 rts

JT257:
  00012A  4e56ffbe             link.w   a6, #$ffbe
  00012E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000134  206efff4             movea.l  -$c(a6), a0
  000138  2d50fff0             move.l   (a0), -$10(a6)
  00013C  206efff0             movea.l  -$10(a6), a0
  000140  0c280003000c         cmpi.b   #$3, $c(a0)
  000146  67000008             beq.w    loc_0150
  00014A  700c                 moveq    #$c, d0

loc_014C:
  00014C  4e5e                 unlk     a6
  00014E  4e75                 rts

loc_0150:
  000150  206efff0             movea.l  -$10(a6), a0
  000154  1e28000d             move.b   $d(a0), d7
  000158  67000006             beq.w    loc_0160
  00015C  700c                 moveq    #$c, d0
  00015E  60ec                 bra.b    loc_014C

loc_0160:
  000160  206efff0             movea.l  -$10(a6), a0
  000164  2d680010ffe6         move.l   $10(a0), -$1a(a6)
  00016A  2d680014ffea         move.l   $14(a0), -$16(a6)
  000170  3d680018ffee         move.w   $18(a0), -$12(a6)
  000176  487a10d2             pea.l    $124a(pc)
  00017A  486effe6             pea.l    -$1a(a6)
  00017E  3f3c000a             move.w   #$a, -(a7)
  000182  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000184  6518                 bcs.b    loc_019E
  000186  7001                 moveq    #$1, d0
  000188  41eeffbe             lea.l    -$42(a6), a0
  00018C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000190  2f08                 move.l   a0, -(a7)
  000192  486effe6             pea.l    -$1a(a6)
  000196  3f3c000a             move.w   #$a, -(a7)
  00019A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00019C  6d06                 blt.b    loc_01A4

loc_019E:
  00019E  103c0001             move.b   #$1, d0
  0001A2  6002                 bra.b    loc_01A6

loc_01A4:
  0001A4  4200                 clr.b    d0

loc_01A6:
  0001A6  4a00                 tst.b    d0
  0001A8  67000006             beq.w    loc_01B0
  0001AC  700c                 moveq    #$c, d0
  0001AE  609c                 bra.b    loc_014C

loc_01B0:
  0001B0  41edf130             lea.l    -$ed0(a5), a0
  0001B4  302df12e             move.w   -$ed2(a5), d0
  0001B8  c1fc019a             muls.w   #$19a, d0
  0001BC  d1c0                 adda.l   d0, a0
  0001BE  216effe60142         move.l   -$1a(a6), $142(a0)
  0001C4  216effea0146         move.l   -$16(a6), $146(a0)
  0001CA  316effee014a         move.w   -$12(a6), $14a(a0)
  0001D0  4280                 clr.l    d0
  0001D2  6000ff78             bra.w    loc_014C

JT288:
  0001D6  4e56ffcc             link.w   a6, #$ffcc
  0001DA  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0001E0  4280                 clr.l    d0
  0001E2  4e5e                 unlk     a6
  0001E4  4e75                 rts

JT251:
  0001E6  4e56ffcc             link.w   a6, #$ffcc
  0001EA  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0001F0  4280                 clr.l    d0
  0001F2  4e5e                 unlk     a6
  0001F4  4e75                 rts

JT263:
  0001F6  4e56ffcc             link.w   a6, #$ffcc
  0001FA  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000200  4280                 clr.l    d0
  000202  4e5e                 unlk     a6
  000204  4e75                 rts

JT279:
  000206  4e56ffc4             link.w   a6, #$ffc4
  00020A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000210  206efff4             movea.l  -$c(a6), a0
  000214  2050                 movea.l  (a0), a0
  000216  1e28000d             move.b   $d(a0), d7
  00021A  67000008             beq.w    loc_0224
  00021E  700c                 moveq    #$c, d0

loc_0220:
  000220  4e5e                 unlk     a6
  000222  4e75                 rts

loc_0224:
  000224  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  00022A  486efff0             pea.l    -$10(a6)
  00022E  201f                 move.l   (a7)+, d0
  000230  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000234  2d40ffec             move.l   d0, -$14(a6)
  000238  2e2effec             move.l   -$14(a6), d7
  00023C  67000008             beq.w    loc_0246
  000240  202effec             move.l   -$14(a6), d0
  000244  60da                 bra.b    loc_0220

loc_0246:
  000246  206efff4             movea.l  -$c(a6), a0
  00024A  2050                 movea.l  (a0), a0
  00024C  0ca8000000040010     cmpi.l   #$4, $10(a0)
  000254  6c000006             bge.w    loc_025C
  000258  700c                 moveq    #$c, d0
  00025A  60c4                 bra.b    loc_0220

loc_025C:
  00025C  206efff4             movea.l  -$c(a6), a0
  000260  2050                 movea.l  (a0), a0
  000262  0ca8000000130010     cmpi.l   #$13, $10(a0)
  00026A  6f000006             ble.w    loc_0272
  00026E  700c                 moveq    #$c, d0
  000270  60ae                 bra.b    loc_0220

loc_0272:
  000272  206efff4             movea.l  -$c(a6), a0
  000276  2050                 movea.l  (a0), a0
  000278  43edf130             lea.l    -$ed0(a5), a1
  00027C  302df12e             move.w   -$ed2(a5), d0
  000280  c1fc019a             muls.w   #$19a, d0
  000284  d3c0                 adda.l   d0, a1
  000286  23680010014c         move.l   $10(a0), $14c(a1)
  00028C  206efff0             movea.l  -$10(a6), a0
  000290  b1eefff4             cmpa.l   -$c(a6), a0
  000294  6700000e             beq.w    loc_02A4
  000298  202efff0             move.l   -$10(a6), d0
  00029C  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  0002A0  2d40ffec             move.l   d0, -$14(a6)

loc_02A4:
  0002A4  202effec             move.l   -$14(a6), d0
  0002A8  6000ff76             bra.w    loc_0220

JT268:
  0002AC  4e56ffcc             link.w   a6, #$ffcc
  0002B0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0002B6  206efff4             movea.l  -$c(a6), a0
  0002BA  2050                 movea.l  (a0), a0
  0002BC  216df7980010         move.l   -$868(a5), $10(a0)
  0002C2  4280                 clr.l    d0
  0002C4  4e5e                 unlk     a6
  0002C6  4e75                 rts

JT283:
  0002C8  4e56ffcc             link.w   a6, #$ffcc
  0002CC  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0002D2  4280                 clr.l    d0
  0002D4  4e5e                 unlk     a6
  0002D6  4e75                 rts

JT260:
  0002D8  4e56ffcc             link.w   a6, #$ffcc
  0002DC  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0002E2  a01c                 _FreeMem                                 ; trap $A01C
  0002E4  206efff4             movea.l  -$c(a6), a0
  0002E8  2050                 movea.l  (a0), a0
  0002EA  21400010             move.l   d0, $10(a0)
  0002EE  4280                 clr.l    d0
  0002F0  4e5e                 unlk     a6
  0002F2  4e75                 rts

JT276:
  0002F4  4e56ffcc             link.w   a6, #$ffcc
  0002F8  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0002FE  4280                 clr.l    d0
  000300  4e5e                 unlk     a6
  000302  4e75                 rts

JT259:
  000304  4e56fea8             link.w   a6, #$fea8
  000308  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00030E  202efff4             move.l   -$c(a6), d0
  000312  4281                 clr.l    d1
  000314  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  000318  2d40fff0             move.l   d0, -$10(a6)
  00031C  2e2efff0             move.l   -$10(a6), d7
  000320  6700000a             beq.w    loc_032C
  000324  202efff0             move.l   -$10(a6), d0

loc_0328:
  000328  4e5e                 unlk     a6
  00032A  4e75                 rts

loc_032C:
  00032C  206efff4             movea.l  -$c(a6), a0
  000330  2050                 movea.l  (a0), a0
  000332  42a80010             clr.l    $10(a0)
  000336  42aeffec             clr.l    -$14(a6)

loc_033A:
  00033A  422efed5             clr.b    -$12b(a6)
  00033E  52aeffec             addq.l   #$1, -$14(a6)
  000342  222effec             move.l   -$14(a6), d1
  000346  5381                 subq.l   #$1, d1
  000348  486effd4             pea.l    -$2c(a6)
  00034C  201f                 move.l   (a7)+, d0
  00034E  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  000352  2d40fff0             move.l   d0, -$10(a6)
  000356  2e2efff0             move.l   -$10(a6), d7
  00035A  67000006             beq.w    loc_0362
  00035E  4efa0152             jmp      loc_04B2(pc)

loc_0362:
  000362  302effd8             move.w   -$28(a6), d0
  000366  4efa0124             jmp      loc_048C(pc)

loc_036A:
  00036A  202efff4             move.l   -$c(a6), d0
  00036E  41fa0eca             lea.l    $123a(pc), a0
  000372  2208                 move.l   a0, d1
  000374  7401                 moveq    #$1, d2
  000376  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00037A  2d40fff0             move.l   d0, -$10(a6)
  00037E  4efa012a             jmp      loc_04AA(pc)

loc_0382:
  000382  202efff4             move.l   -$c(a6), d0
  000386  41fa0eb4             lea.l    $123c(pc), a0
  00038A  2208                 move.l   a0, d1
  00038C  7401                 moveq    #$1, d2
  00038E  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000392  2d40fff0             move.l   d0, -$10(a6)
  000396  4efa0112             jmp      loc_04AA(pc)

loc_039A:
  00039A  202efff4             move.l   -$c(a6), d0
  00039E  41fa0e9e             lea.l    $123e(pc), a0
  0003A2  2208                 move.l   a0, d1
  0003A4  7401                 moveq    #$1, d2
  0003A6  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  0003AA  2d40fff0             move.l   d0, -$10(a6)
  0003AE  4efa00fa             jmp      loc_04AA(pc)

loc_03B2:
  0003B2  206effd4             movea.l  -$2c(a6), a0
  0003B6  2050                 movea.l  (a0), a0
  0003B8  2d680008fed0         move.l   $8(a0), -$130(a6)
  0003BE  206efed0             movea.l  -$130(a6), a0
  0003C2  a029                 _HLock                                   ; trap $A029
  0003C4  206efed0             movea.l  -$130(a6), a0
  0003C8  a025                 _GetHandleSize                           ; trap $A025
  0003CA  2400                 move.l   d0, d2
  0003CC  206efed0             movea.l  -$130(a6), a0
  0003D0  202efff4             move.l   -$c(a6), d0
  0003D4  2210                 move.l   (a0), d1
  0003D6  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  0003DA  2d40fff0             move.l   d0, -$10(a6)
  0003DE  206efed0             movea.l  -$130(a6), a0
  0003E2  a02a                 _HUnlock                                 ; trap $A02A
  0003E4  202efff4             move.l   -$c(a6), d0
  0003E8  41fa0e56             lea.l    $1240(pc), a0
  0003EC  2208                 move.l   a0, d1
  0003EE  7402                 moveq    #$2, d2
  0003F0  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  0003F4  2d40fff0             move.l   d0, -$10(a6)
  0003F8  202effe8             move.l   -$18(a6), d0
  0003FC  486efed4             pea.l    -$12c(a6)
  000400  221f                 move.l   (a7)+, d1
  000402  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  000406  142efed4             move.b   -$12c(a6), d2
  00040A  4882                 ext.w    d2
  00040C  48c2                 ext.l    d2
  00040E  202efff4             move.l   -$c(a6), d0
  000412  486efed5             pea.l    -$12b(a6)
  000416  221f                 move.l   (a7)+, d1
  000418  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00041C  2d40fff0             move.l   d0, -$10(a6)
  000420  202efff4             move.l   -$c(a6), d0
  000424  41fa0e1d             lea.l    $1243(pc), a0
  000428  2208                 move.l   a0, d1
  00042A  7401                 moveq    #$1, d2
  00042C  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000430  2d40fff0             move.l   d0, -$10(a6)
  000434  2e2effe4             move.l   -$1c(a6), d7
  000438  6c000016             bge.w    loc_0450
  00043C  202efff4             move.l   -$c(a6), d0
  000440  41fa0e03             lea.l    $1245(pc), a0
  000444  2208                 move.l   a0, d1
  000446  7402                 moveq    #$2, d2
  000448  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00044C  2d40fff0             move.l   d0, -$10(a6)

loc_0450:
  000450  202efff4             move.l   -$c(a6), d0
  000454  41fa0df2             lea.l    $1248(pc), a0
  000458  2208                 move.l   a0, d1
  00045A  7401                 moveq    #$1, d2
  00045C  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000460  2d40fff0             move.l   d0, -$10(a6)
  000464  4efa0044             jmp      loc_04AA(pc)

loc_0468:
  000468  3e2effd8             move.w   -$28(a6), d7
  00046C  6c000006             bge.w    loc_0474
  000470  4efa0038             jmp      loc_04AA(pc)

loc_0474:
  000474  302effd8             move.w   -$28(a6), d0
  000478  48c0                 ext.l    d0
  00047A  2d40ffe8             move.l   d0, -$18(a6)
  00047E  2d6effdaffe4         move.l   -$26(a6), -$1c(a6)
  000484  4efa0024             jmp      loc_04AA(pc)
  000488  4efa0020             jmp      loc_04AA(pc)

loc_048C:
  00048C  06400015             addi.w   #$15, d0
  000490  6700fef0             beq.w    loc_0382
  000494  0440000e             subi.w   #$e, d0
  000498  6700ff00             beq.w    loc_039A
  00049C  5340                 subq.w   #$1, d0
  00049E  6700feca             beq.w    loc_036A
  0004A2  5d40                 subq.w   #$6, d0
  0004A4  6700ff0c             beq.w    loc_03B2
  0004A8  60be                 bra.b    loc_0468

loc_04AA:
  0004AA  2e2efff0             move.l   -$10(a6), d7
  0004AE  6700fe8a             beq.w    loc_033A

loc_04B2:
  0004B2  0cae00000015fff0     cmpi.l   #$15, -$10(a6)
  0004BA  66000006             bne.w    loc_04C2
  0004BE  42aefff0             clr.l    -$10(a6)

loc_04C2:
  0004C2  0cae00000015fff0     cmpi.l   #$15, -$10(a6)
  0004CA  66000006             bne.w    loc_04D2
  0004CE  42aefff0             clr.l    -$10(a6)

loc_04D2:
  0004D2  202efff0             move.l   -$10(a6), d0
  0004D6  6000fe50             bra.w    loc_0328

JT275:
  0004DA  4e56ffcc             link.w   a6, #$ffcc
  0004DE  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0004E4  4280                 clr.l    d0
  0004E6  4e5e                 unlk     a6
  0004E8  4e75                 rts

JT290:
  0004EA  4e56ffc8             link.w   a6, #$ffc8
  0004EE  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0004F4  3b7cfffaedac         move.w   #$fffa, -$1254(a5)
  0004FA  2b6efff4eda8         move.l   -$c(a6), -$1258(a5)
  000500  422dedb3             clr.b    -$124d(a5)
  000504  1b7c0001edb2         move.b   #$1, -$124e(a5)
  00050A  486deda8             pea.l    -$1258(a5)
  00050E  201f                 move.l   (a7)+, d0
  000510  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  000514  2d40fff0             move.l   d0, -$10(a6)
  000518  2e2efff0             move.l   -$10(a6), d7
  00051C  6700000a             beq.w    loc_0528
  000520  202efff0             move.l   -$10(a6), d0

loc_0524:
  000524  4e5e                 unlk     a6
  000526  4e75                 rts

loc_0528:
  000528  202efff4             move.l   -$c(a6), d0
  00052C  4281                 clr.l    d1
  00052E  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  000532  2d40fff0             move.l   d0, -$10(a6)
  000536  206efff4             movea.l  -$c(a6), a0
  00053A  2050                 movea.l  (a0), a0
  00053C  42a80010             clr.l    $10(a0)
  000540  41edf130             lea.l    -$ed0(a5), a0
  000544  302df12e             move.w   -$ed2(a5), d0
  000548  c1fc019a             muls.w   #$19a, d0
  00054C  d1c0                 adda.l   d0, a0
  00054E  08a800020198         bclr.b   #$2, $198(a0)
  000554  202efff0             move.l   -$10(a6), d0
  000558  60ca                 bra.b    loc_0524

JT253:
  00055A  4e56ffc8             link.w   a6, #$ffc8
  00055E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000564  202efff4             move.l   -$c(a6), d0
  000568  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00056C  2d40fff0             move.l   d0, -$10(a6)
  000570  2e2efff0             move.l   -$10(a6), d7
  000574  6700000a             beq.w    loc_0580
  000578  202efff0             move.l   -$10(a6), d0

loc_057C:
  00057C  4e5e                 unlk     a6
  00057E  4e75                 rts

loc_0580:
  000580  4ead0a5a             jsr      $a5a(a5)                        ; -> CODE 45 JT327
  000584  2d40fff0             move.l   d0, -$10(a6)
  000588  486efff4             pea.l    -$c(a6)
  00058C  201f                 move.l   (a7)+, d0
  00058E  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  000592  2e2efff0             move.l   -$10(a6), d7
  000596  67000008             beq.w    loc_05A0
  00059A  202efff0             move.l   -$10(a6), d0
  00059E  60dc                 bra.b    loc_057C

loc_05A0:
  0005A0  202efff0             move.l   -$10(a6), d0
  0005A4  60d6                 bra.b    loc_057C

JT282:
  0005A6  4e56ffc8             link.w   a6, #$ffc8
  0005AA  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0005B0  3b7cffebedac         move.w   #$ffeb, -$1254(a5)
  0005B6  2b6efff4eda8         move.l   -$c(a6), -$1258(a5)
  0005BC  422dedb3             clr.b    -$124d(a5)
  0005C0  1b7c0001edb2         move.b   #$1, -$124e(a5)
  0005C6  486deda8             pea.l    -$1258(a5)
  0005CA  201f                 move.l   (a7)+, d0
  0005CC  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  0005D0  2d40fff0             move.l   d0, -$10(a6)
  0005D4  2e2efff0             move.l   -$10(a6), d7
  0005D8  6700000a             beq.w    loc_05E4
  0005DC  202efff0             move.l   -$10(a6), d0

loc_05E0:
  0005E0  4e5e                 unlk     a6
  0005E2  4e75                 rts

loc_05E4:
  0005E4  202efff4             move.l   -$c(a6), d0
  0005E8  4281                 clr.l    d1
  0005EA  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  0005EE  2d40fff0             move.l   d0, -$10(a6)
  0005F2  206efff4             movea.l  -$c(a6), a0
  0005F6  2050                 movea.l  (a0), a0
  0005F8  42a80010             clr.l    $10(a0)
  0005FC  202efff0             move.l   -$10(a6), d0
  000600  60de                 bra.b    loc_05E0

JT256:
  000602  4e56ffc8             link.w   a6, #$ffc8
  000606  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00060C  202efff4             move.l   -$c(a6), d0
  000610  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000614  2d40fff0             move.l   d0, -$10(a6)
  000618  2e2efff0             move.l   -$10(a6), d7
  00061C  6700000a             beq.w    loc_0628
  000620  202efff0             move.l   -$10(a6), d0

loc_0624:
  000624  4e5e                 unlk     a6
  000626  4e75                 rts

loc_0628:
  000628  4ead0a6a             jsr      $a6a(a5)                        ; -> CODE 45 JT329
  00062C  2d40fff0             move.l   d0, -$10(a6)
  000630  486efff4             pea.l    -$c(a6)
  000634  201f                 move.l   (a7)+, d0
  000636  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  00063A  202efff0             move.l   -$10(a6), d0
  00063E  60e4                 bra.b    loc_0624

JT247:
  000640  4e56ffcc             link.w   a6, #$ffcc
  000644  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00064A  4280                 clr.l    d0
  00064C  4e5e                 unlk     a6
  00064E  4e75                 rts

JT274:
  000650  4e56ffcc             link.w   a6, #$ffcc
  000654  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00065A  206efff4             movea.l  -$c(a6), a0
  00065E  2050                 movea.l  (a0), a0
  000660  0c280001000c         cmpi.b   #$1, $c(a0)
  000666  67000008             beq.w    loc_0670
  00066A  700c                 moveq    #$c, d0

loc_066C:
  00066C  4e5e                 unlk     a6
  00066E  4e75                 rts

loc_0670:
  000670  206efff4             movea.l  -$c(a6), a0
  000674  2050                 movea.l  (a0), a0
  000676  0c280001000d         cmpi.b   #$1, $d(a0)
  00067C  67000006             beq.w    loc_0684
  000680  700c                 moveq    #$c, d0
  000682  60e8                 bra.b    loc_066C

loc_0684:
  000684  4280                 clr.l    d0
  000686  60e4                 bra.b    loc_066C

JT252:
  000688  4e56ffcc             link.w   a6, #$ffcc
  00068C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000692  4280                 clr.l    d0
  000694  4e5e                 unlk     a6
  000696  4e75                 rts

JT287:
  000698  4e56ffcc             link.w   a6, #$ffcc
  00069C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0006A2  206efff4             movea.l  -$c(a6), a0
  0006A6  2050                 movea.l  (a0), a0
  0006A8  0c280001000c         cmpi.b   #$1, $c(a0)
  0006AE  67000008             beq.w    loc_06B8
  0006B2  700c                 moveq    #$c, d0

loc_06B4:
  0006B4  4e5e                 unlk     a6
  0006B6  4e75                 rts

loc_06B8:
  0006B8  206efff4             movea.l  -$c(a6), a0
  0006BC  2050                 movea.l  (a0), a0
  0006BE  0c280001000d         cmpi.b   #$1, $d(a0)
  0006C4  67000006             beq.w    loc_06CC
  0006C8  700c                 moveq    #$c, d0
  0006CA  60e8                 bra.b    loc_06B4

loc_06CC:
  0006CC  4280                 clr.l    d0
  0006CE  60e4                 bra.b    loc_06B4

JT262:
  0006D0  4e56ffcc             link.w   a6, #$ffcc
  0006D4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0006DA  4280                 clr.l    d0
  0006DC  4e5e                 unlk     a6
  0006DE  4e75                 rts

JT278:
  0006E0  4e56ffcc             link.w   a6, #$ffcc
  0006E4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0006EA  206efff4             movea.l  -$c(a6), a0
  0006EE  2050                 movea.l  (a0), a0
  0006F0  0c280001000c         cmpi.b   #$1, $c(a0)
  0006F6  67000008             beq.w    loc_0700
  0006FA  700c                 moveq    #$c, d0

loc_06FC:
  0006FC  4e5e                 unlk     a6
  0006FE  4e75                 rts

loc_0700:
  000700  206efff4             movea.l  -$c(a6), a0
  000704  2050                 movea.l  (a0), a0
  000706  0c280001000d         cmpi.b   #$1, $d(a0)
  00070C  67000006             beq.w    loc_0714
  000710  700c                 moveq    #$c, d0
  000712  60e8                 bra.b    loc_06FC

loc_0714:
  000714  4280                 clr.l    d0
  000716  60e4                 bra.b    loc_06FC

JT289:
  000718  4e56ffcc             link.w   a6, #$ffcc
  00071C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000722  4280                 clr.l    d0
  000724  4e5e                 unlk     a6
  000726  4e75                 rts

JT255:
  000728  4e56ffcc             link.w   a6, #$ffcc
  00072C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000732  4280                 clr.l    d0
  000734  4e5e                 unlk     a6
  000736  4e75                 rts

JT250:
  000738  4e56ffcc             link.w   a6, #$ffcc
  00073C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000742  4280                 clr.l    d0
  000744  4e5e                 unlk     a6
  000746  4e75                 rts

JT270:
  000748  4e56ffc4             link.w   a6, #$ffc4
  00074C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000752  206efff4             movea.l  -$c(a6), a0
  000756  2050                 movea.l  (a0), a0
  000758  1e28000d             move.b   $d(a0), d7
  00075C  67000008             beq.w    loc_0766
  000760  700c                 moveq    #$c, d0

loc_0762:
  000762  4e5e                 unlk     a6
  000764  4e75                 rts

loc_0766:
  000766  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  00076C  486efff0             pea.l    -$10(a6)
  000770  201f                 move.l   (a7)+, d0
  000772  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  000776  2d40ffec             move.l   d0, -$14(a6)
  00077A  2e2effec             move.l   -$14(a6), d7
  00077E  67000008             beq.w    loc_0788
  000782  202effec             move.l   -$14(a6), d0
  000786  60da                 bra.b    loc_0762

loc_0788:
  000788  206efff4             movea.l  -$c(a6), a0
  00078C  2050                 movea.l  (a0), a0
  00078E  2e280010             move.l   $10(a0), d7
  000792  6c000006             bge.w    loc_079A
  000796  700c                 moveq    #$c, d0
  000798  60c8                 bra.b    loc_0762

loc_079A:
  00079A  206efff4             movea.l  -$c(a6), a0
  00079E  2050                 movea.l  (a0), a0
  0007A0  0ca8000000780010     cmpi.l   #$78, $10(a0)
  0007A8  6f000006             ble.w    loc_07B0
  0007AC  700c                 moveq    #$c, d0
  0007AE  60b2                 bra.b    loc_0762

loc_07B0:
  0007B0  206efff0             movea.l  -$10(a6), a0
  0007B4  b1eefff4             cmpa.l   -$c(a6), a0
  0007B8  6700000e             beq.w    loc_07C8
  0007BC  202efff0             move.l   -$10(a6), d0
  0007C0  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  0007C4  2d40ffec             move.l   d0, -$14(a6)

loc_07C8:
  0007C8  202effec             move.l   -$14(a6), d0
  0007CC  6094                 bra.b    loc_0762

JT246:
  0007CE  4e56ffac             link.w   a6, #$ffac
  0007D2  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0007D8  202efff4             move.l   -$c(a6), d0
  0007DC  4281                 clr.l    d1
  0007DE  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  0007E2  2d40fff0             move.l   d0, -$10(a6)
  0007E6  2e2efff0             move.l   -$10(a6), d7
  0007EA  6700000a             beq.w    loc_07F6
  0007EE  202efff0             move.l   -$10(a6), d0

loc_07F2:
  0007F2  4e5e                 unlk     a6
  0007F4  4e75                 rts

loc_07F6:
  0007F6  206efff4             movea.l  -$c(a6), a0
  0007FA  2050                 movea.l  (a0), a0
  0007FC  42a80010             clr.l    $10(a0)
  000800  42aeffec             clr.l    -$14(a6)

loc_0804:
  000804  52aeffec             addq.l   #$1, -$14(a6)
  000808  222effec             move.l   -$14(a6), d1
  00080C  5381                 subq.l   #$1, d1
  00080E  486effd4             pea.l    -$2c(a6)
  000812  201f                 move.l   (a7)+, d0
  000814  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  000818  2d40fff0             move.l   d0, -$10(a6)
  00081C  2e2efff0             move.l   -$10(a6), d7
  000820  67000006             beq.w    loc_0828
  000824  4efa003c             jmp      loc_0862(pc)

loc_0828:
  000828  3e2effd8             move.w   -$28(a6), d7
  00082C  6f00002e             ble.w    loc_085C
  000830  302effd8             move.w   -$28(a6), d0
  000834  48c0                 ext.l    d0
  000836  2d40ffe8             move.l   d0, -$18(a6)
  00083A  202efff4             move.l   -$c(a6), d0
  00083E  486effe8             pea.l    -$18(a6)
  000842  221f                 move.l   (a7)+, d1
  000844  7404                 moveq    #$4, d2
  000846  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00084A  2d40fff0             move.l   d0, -$10(a6)
  00084E  2e2efff0             move.l   -$10(a6), d7
  000852  67000008             beq.w    loc_085C
  000856  202efff0             move.l   -$10(a6), d0
  00085A  6096                 bra.b    loc_07F2

loc_085C:
  00085C  2e2efff0             move.l   -$10(a6), d7
  000860  67a2                 beq.b    loc_0804

loc_0862:
  000862  0cae00000015fff0     cmpi.l   #$15, -$10(a6)
  00086A  66000006             bne.w    loc_0872
  00086E  42aefff0             clr.l    -$10(a6)

loc_0872:
  000872  202efff0             move.l   -$10(a6), d0
  000876  6000ff7a             bra.w    loc_07F2

JT258:
  00087A  4e56ffcc             link.w   a6, #$ffcc
  00087E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000884  4280                 clr.l    d0
  000886  4e5e                 unlk     a6
  000888  4e75                 rts

JT265:
  00088A  4e56ffcc             link.w   a6, #$ffcc
  00088E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000894  4280                 clr.l    d0
  000896  4e5e                 unlk     a6
  000898  4e75                 rts

JT281:
  00089A  4e56ffcc             link.w   a6, #$ffcc
  00089E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0008A4  206efff4             movea.l  -$c(a6), a0
  0008A8  2050                 movea.l  (a0), a0
  0008AA  0c280001000c         cmpi.b   #$1, $c(a0)
  0008B0  67000008             beq.w    loc_08BA
  0008B4  700c                 moveq    #$c, d0

loc_08B6:
  0008B6  4e5e                 unlk     a6
  0008B8  4e75                 rts

loc_08BA:
  0008BA  206efff4             movea.l  -$c(a6), a0
  0008BE  2050                 movea.l  (a0), a0
  0008C0  1e28000d             move.b   $d(a0), d7
  0008C4  67000006             beq.w    loc_08CC
  0008C8  700c                 moveq    #$c, d0
  0008CA  60ea                 bra.b    loc_08B6

loc_08CC:
  0008CC  4280                 clr.l    d0
  0008CE  60e6                 bra.b    loc_08B6

JT269:
  0008D0  4e56ffcc             link.w   a6, #$ffcc
  0008D4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0008DA  4280                 clr.l    d0
  0008DC  4e5e                 unlk     a6
  0008DE  4e75                 rts

JT284:
  0008E0  4e56ffc4             link.w   a6, #$ffc4
  0008E4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0008EA  206efff4             movea.l  -$c(a6), a0
  0008EE  2050                 movea.l  (a0), a0
  0008F0  1e28000d             move.b   $d(a0), d7
  0008F4  67000008             beq.w    loc_08FE
  0008F8  700c                 moveq    #$c, d0

loc_08FA:
  0008FA  4e5e                 unlk     a6
  0008FC  4e75                 rts

loc_08FE:
  0008FE  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  000904  486efff0             pea.l    -$10(a6)
  000908  201f                 move.l   (a7)+, d0
  00090A  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  00090E  2d40ffec             move.l   d0, -$14(a6)
  000912  2e2effec             move.l   -$14(a6), d7
  000916  67000008             beq.w    loc_0920
  00091A  202effec             move.l   -$14(a6), d0
  00091E  60da                 bra.b    loc_08FA

loc_0920:
  000920  206efff4             movea.l  -$c(a6), a0
  000924  2050                 movea.l  (a0), a0
  000926  2e280010             move.l   $10(a0), d7
  00092A  6c000006             bge.w    loc_0932
  00092E  700c                 moveq    #$c, d0
  000930  60c8                 bra.b    loc_08FA

loc_0932:
  000932  206efff4             movea.l  -$c(a6), a0
  000936  2050                 movea.l  (a0), a0
  000938  0ca8000000780010     cmpi.l   #$78, $10(a0)
  000940  6f000006             ble.w    loc_0948
  000944  700c                 moveq    #$c, d0
  000946  60b2                 bra.b    loc_08FA

loc_0948:
  000948  206efff4             movea.l  -$c(a6), a0
  00094C  2050                 movea.l  (a0), a0
  00094E  43edf130             lea.l    -$ed0(a5), a1
  000952  302df12e             move.w   -$ed2(a5), d0
  000956  c1fc019a             muls.w   #$19a, d0
  00095A  d3c0                 adda.l   d0, a1
  00095C  236800100150         move.l   $10(a0), $150(a1)
  000962  206efff0             movea.l  -$10(a6), a0
  000966  b1eefff4             cmpa.l   -$c(a6), a0
  00096A  6700000e             beq.w    loc_097A
  00096E  202efff0             move.l   -$10(a6), d0
  000972  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  000976  2d40ffec             move.l   d0, -$14(a6)

loc_097A:
  00097A  202effec             move.l   -$14(a6), d0
  00097E  6000ff7a             bra.w    loc_08FA

JT261:
  000982  4e56ffbe             link.w   a6, #$ffbe
  000986  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00098C  41edf130             lea.l    -$ed0(a5), a0
  000990  302df12e             move.w   -$ed2(a5), d0
  000994  c1fc019a             muls.w   #$19a, d0
  000998  d1c0                 adda.l   d0, a0
  00099A  2d680154ffe6         move.l   $154(a0), -$1a(a6)
  0009A0  2d680158ffea         move.l   $158(a0), -$16(a6)
  0009A6  3d68015cffee         move.w   $15c(a0), -$12(a6)
  0009AC  41eeffe6             lea.l    -$1a(a6), a0
  0009B0  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  0009B4  2d40fff0             move.l   d0, -$10(a6)
  0009B8  206efff4             movea.l  -$c(a6), a0
  0009BC  2050                 movea.l  (a0), a0
  0009BE  216efff00010         move.l   -$10(a6), $10(a0)
  0009C4  4280                 clr.l    d0
  0009C6  4e5e                 unlk     a6
  0009C8  4e75                 rts

JT277:
  0009CA  4e56ffb6             link.w   a6, #$ffb6
  0009CE  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0009D4  202efff4             move.l   -$c(a6), d0
  0009D8  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0009DC  0c8000000001         cmpi.l   #$1, d0
  0009E2  67000008             beq.w    loc_09EC
  0009E6  700c                 moveq    #$c, d0

loc_09E8:
  0009E8  4e5e                 unlk     a6
  0009EA  4e75                 rts

loc_09EC:
  0009EC  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  0009F2  486efff0             pea.l    -$10(a6)
  0009F6  201f                 move.l   (a7)+, d0
  0009F8  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0009FC  2d40ffec             move.l   d0, -$14(a6)
  000A00  2e2effec             move.l   -$14(a6), d7
  000A04  67000008             beq.w    loc_0A0E
  000A08  202effec             move.l   -$14(a6), d0
  000A0C  60da                 bra.b    loc_09E8

loc_0A0E:
  000A0E  206efff4             movea.l  -$c(a6), a0
  000A12  2050                 movea.l  (a0), a0
  000A14  2d680010ffe8         move.l   $10(a0), -$18(a6)
  000A1A  202effe8             move.l   -$18(a6), d0
  000A1E  41eeffde             lea.l    -$22(a6), a0
  000A22  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000A26  41edf130             lea.l    -$ed0(a5), a0
  000A2A  302df12e             move.w   -$ed2(a5), d0
  000A2E  c1fc019a             muls.w   #$19a, d0
  000A32  d1c0                 adda.l   d0, a0
  000A34  216effde0154         move.l   -$22(a6), $154(a0)
  000A3A  216effe20158         move.l   -$1e(a6), $158(a0)
  000A40  316effe6015c         move.w   -$1a(a6), $15c(a0)
  000A46  206efff0             movea.l  -$10(a6), a0
  000A4A  b1eefff4             cmpa.l   -$c(a6), a0
  000A4E  6700000e             beq.w    loc_0A5E
  000A52  202efff0             move.l   -$10(a6), d0
  000A56  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  000A5A  2d40ffec             move.l   d0, -$14(a6)

loc_0A5E:
  000A5E  202effec             move.l   -$14(a6), d0
  000A62  6084                 bra.b    loc_09E8

JT254:
  000A64  4e56ffcc             link.w   a6, #$ffcc
  000A68  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000A6E  4280                 clr.l    d0
  000A70  4e5e                 unlk     a6
  000A72  4e75                 rts

JT273:
  000A74  4e56ffcc             link.w   a6, #$ffcc
  000A78  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000A7E  206efff4             movea.l  -$c(a6), a0
  000A82  2050                 movea.l  (a0), a0
  000A84  0c280001000c         cmpi.b   #$1, $c(a0)
  000A8A  67000008             beq.w    loc_0A94
  000A8E  700c                 moveq    #$c, d0

loc_0A90:
  000A90  4e5e                 unlk     a6
  000A92  4e75                 rts

loc_0A94:
  000A94  206efff4             movea.l  -$c(a6), a0
  000A98  2050                 movea.l  (a0), a0
  000A9A  0c280001000d         cmpi.b   #$1, $d(a0)
  000AA0  67000006             beq.w    loc_0AA8
  000AA4  700c                 moveq    #$c, d0
  000AA6  60e8                 bra.b    loc_0A90

loc_0AA8:
  000AA8  4280                 clr.l    d0
  000AAA  60e4                 bra.b    loc_0A90

JT272:
  000AAC  4e56ffc0             link.w   a6, #$ffc0
  000AB0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000AB6  42a7                 clr.l    -(a7)
  000AB8  2f3c41504c69         move.l   #$41504c69, -(a7)
  000ABE  4267                 clr.w    -(a7)
  000AC0  a9a0                 _GetResource                             ; trap $A9A0
  000AC2  205f                 movea.l  (a7)+, a0
  000AC4  2d48fff0             move.l   a0, -$10(a6)
  000AC8  206efff0             movea.l  -$10(a6), a0
  000ACC  2d50ffec             move.l   (a0), -$14(a6)
  000AD0  206effec             movea.l  -$14(a6), a0
  000AD4  226effec             movea.l  -$14(a6), a1
  000AD8  1011                 move.b   (a1), d0
  000ADA  024000ff             andi.w   #$ff, d0
  000ADE  02800000ffff         andi.l   #$ffff, d0
  000AE4  d1c0                 adda.l   d0, a0
  000AE6  5288                 addq.l   #$1, a0
  000AE8  2d48ffe8             move.l   a0, -$18(a6)
  000AEC  206effe8             movea.l  -$18(a6), a0
  000AF0  226efff4             movea.l  -$c(a6), a1
  000AF4  2251                 movea.l  (a1), a1
  000AF6  23500014             move.l   (a0), $14(a1)
  000AFA  206effe8             movea.l  -$18(a6), a0
  000AFE  226efff4             movea.l  -$c(a6), a1
  000B02  2251                 movea.l  (a1), a1
  000B04  236800040018         move.l   $4(a0), $18(a1)
  000B0A  206effe8             movea.l  -$18(a6), a0
  000B0E  226efff4             movea.l  -$c(a6), a1
  000B12  2251                 movea.l  (a1), a1
  000B14  23680008001c         move.l   $8(a0), $1c(a1)
  000B1A  2f2efff0             move.l   -$10(a6), -(a7)
  000B1E  a9a3                 _ReleaseResource                         ; trap $A9A3
  000B20  4280                 clr.l    d0
  000B22  4e5e                 unlk     a6
  000B24  4e75                 rts

JT285:
  000B26  4e56ffcc             link.w   a6, #$ffcc
  000B2A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000B30  4280                 clr.l    d0
  000B32  4e5e                 unlk     a6
  000B34  4e75                 rts

JT248:
  000B36  4e56ff50             link.w   a6, #$ff50
  000B3A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000B40  302dee2a             move.w   -$11d6(a5), d0
  000B44  4efa021c             jmp      loc_0D62(pc)

loc_0B48:
  000B48  42a7                 clr.l    -(a7)
  000B4A  2f2dee26             move.l   -$11da(a5), -(a7)
  000B4E  2f3c50494354         move.l   #$50494354, -(a7)
  000B54  486effec             pea.l    -$14(a6)
  000B58  a9fd                 _GetScrap                                ; trap $A9FD
  000B5A  201f                 move.l   (a7)+, d0
  000B5C  4a80                 tst.l    d0
  000B5E  6f000012             ble.w    loc_0B72
  000B62  3b7c0002ee2a         move.w   #$2, -$11d6(a5)
  000B68  42a7                 clr.l    -(a7)
  000B6A  a9fa                 _UnloadScrap                             ; trap $A9FA
  000B6C  201f                 move.l   (a7)+, d0
  000B6E  4efa00a6             jmp      loc_0C16(pc)

loc_0B72:
  000B72  4ead0412             jsr      $412(a5)                        ; -> CODE 9 JT126
  000B76  3b7c0001ee2a         move.w   #$1, -$11d6(a5)
  000B7C  42a7                 clr.l    -(a7)
  000B7E  a9fa                 _UnloadScrap                             ; trap $A9FA
  000B80  201f                 move.l   (a7)+, d0

loc_0B82:
  000B82  206efff4             movea.l  -$c(a6), a0
  000B86  2050                 movea.l  (a0), a0
  000B88  0c280001000c         cmpi.b   #$1, $c(a0)
  000B8E  6700001a             beq.w    loc_0BAA
  000B92  206efff4             movea.l  -$c(a6), a0
  000B96  2050                 movea.l  (a0), a0
  000B98  117c0001000c         move.b   #$1, $c(a0)
  000B9E  206efff4             movea.l  -$c(a6), a0
  000BA2  2050                 movea.l  (a0), a0
  000BA4  117c0001000d         move.b   #$1, $d(a0)

loc_0BAA:
  000BAA  206efff4             movea.l  -$c(a6), a0
  000BAE  30380ab0             move.w   $ab0.w, d0
  000BB2  06400014             addi.w   #$14, d0
  000BB6  48c0                 ext.l    d0
  000BB8  a024                 _SetHandleSize                           ; trap $A024
  000BBA  206efff4             movea.l  -$c(a6), a0
  000BBE  2050                 movea.l  (a0), a0
  000BC0  30380ab0             move.w   $ab0.w, d0
  000BC4  02800000ffff         andi.l   #$ffff, d0
  000BCA  21400010             move.l   d0, $10(a0)
  000BCE  206efff4             movea.l  -$c(a6), a0
  000BD2  a029                 _HLock                                   ; trap $A029
  000BD4  20780ab4             movea.l  $ab4.w, a0
  000BD8  a029                 _HLock                                   ; trap $A029
  000BDA  20780ab4             movea.l  $ab4.w, a0
  000BDE  2050                 movea.l  (a0), a0
  000BE0  226efff4             movea.l  -$c(a6), a1
  000BE4  2251                 movea.l  (a1), a1
  000BE6  246efff4             movea.l  -$c(a6), a2
  000BEA  2452                 movea.l  (a2), a2
  000BEC  102a000d             move.b   $d(a2), d0
  000BF0  e508                 lsl.b    #$2, d0
  000BF2  024000ff             andi.w   #$ff, d0
  000BF6  02800000ffff         andi.l   #$ffff, d0
  000BFC  d3c0                 adda.l   d0, a1
  000BFE  d3fc00000010         adda.l   #$10, a1
  000C04  30380ab0             move.w   $ab0.w, d0
  000C08  48c0                 ext.l    d0
  000C0A  a02e                 _BlockMove                               ; trap $A02E
  000C0C  20780ab4             movea.l  $ab4.w, a0
  000C10  a02a                 _HUnlock                                 ; trap $A02A
  000C12  4efa0160             jmp      loc_0D74(pc)

loc_0C16:
  000C16  206dee26             movea.l  -$11da(a5), a0
  000C1A  2050                 movea.l  (a0), a0
  000C1C  226dee26             movea.l  -$11da(a5), a1
  000C20  2251                 movea.l  (a1), a1
  000C22  30280008             move.w   $8(a0), d0
  000C26  90690004             sub.w    $4(a1), d0
  000C2A  48c0                 ext.l    d0
  000C2C  2b40edcc             move.l   d0, -$1234(a5)
  000C30  206dee26             movea.l  -$11da(a5), a0
  000C34  2050                 movea.l  (a0), a0
  000C36  226dee26             movea.l  -$11da(a5), a1
  000C3A  2251                 movea.l  (a1), a1
  000C3C  30280006             move.w   $6(a0), d0
  000C40  90690002             sub.w    $2(a1), d0
  000C44  48c0                 ext.l    d0
  000C46  2d40ffec             move.l   d0, -$14(a6)
  000C4A  202dedcc             move.l   -$1234(a5), d0
  000C4E  e888                 lsr.l    #$4, d0
  000C50  222dedcc             move.l   -$1234(a5), d1
  000C54  02810000000f         andi.l   #$f, d1
  000C5A  4a81                 tst.l    d1
  000C5C  6706                 beq.b    loc_0C64
  000C5E  123c0001             move.b   #$1, d1
  000C62  6002                 bra.b    loc_0C66

loc_0C64:
  000C64  4201                 clr.b    d1

loc_0C66:
  000C66  4881                 ext.w    d1
  000C68  48c1                 ext.l    d1
  000C6A  d081                 add.l    d1, d0
  000C6C  e388                 lsl.l    #$1, d0
  000C6E  2d40ffe8             move.l   d0, -$18(a6)
  000C72  206efff4             movea.l  -$c(a6), a0
  000C76  202effec             move.l   -$14(a6), d0
  000C7A  222dedcc             move.l   -$1234(a5), d1
  000C7E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000C82  068100000018         addi.l   #$18, d1
  000C88  06810000000e         addi.l   #$e, d1
  000C8E  2001                 move.l   d1, d0
  000C90  a024                 _SetHandleSize                           ; trap $A024
  000C92  206efff4             movea.l  -$c(a6), a0
  000C96  2050                 movea.l  (a0), a0
  000C98  117c000e000c         move.b   #$e, $c(a0)
  000C9E  206efff4             movea.l  -$c(a6), a0
  000CA2  2050                 movea.l  (a0), a0
  000CA4  117c0002000d         move.b   #$2, $d(a0)
  000CAA  206efff4             movea.l  -$c(a6), a0
  000CAE  2050                 movea.l  (a0), a0
  000CB0  216effec0010         move.l   -$14(a6), $10(a0)
  000CB6  206efff4             movea.l  -$c(a6), a0
  000CBA  2050                 movea.l  (a0), a0
  000CBC  216dedcc0014         move.l   -$1234(a5), $14(a0)
  000CC2  206efff4             movea.l  -$c(a6), a0
  000CC6  a029                 _HLock                                   ; trap $A029
  000CC8  206efff4             movea.l  -$c(a6), a0
  000CCC  2050                 movea.l  (a0), a0
  000CCE  226efff4             movea.l  -$c(a6), a1
  000CD2  2251                 movea.l  (a1), a1
  000CD4  1029000d             move.b   $d(a1), d0
  000CD8  e508                 lsl.b    #$2, d0
  000CDA  024000ff             andi.w   #$ff, d0
  000CDE  02800000ffff         andi.l   #$ffff, d0
  000CE4  d1c0                 adda.l   d0, a0
  000CE6  d1fc00000010         adda.l   #$10, a0
  000CEC  2d48ffe4             move.l   a0, -$1c(a6)
  000CF0  206effe4             movea.l  -$1c(a6), a0
  000CF4  226effe4             movea.l  -$1c(a6), a1
  000CF8  d1fc0000000e         adda.l   #$e, a0
  000CFE  2288                 move.l   a0, (a1)
  000D00  206effe4             movea.l  -$1c(a6), a0
  000D04  316effea0004         move.w   -$16(a6), $4(a0)
  000D0A  206effe4             movea.l  -$1c(a6), a0
  000D0E  42680006             clr.w    $6(a0)
  000D12  206effe4             movea.l  -$1c(a6), a0
  000D16  42680008             clr.w    $8(a0)
  000D1A  206effe4             movea.l  -$1c(a6), a0
  000D1E  316dedce000c         move.w   -$1232(a5), $c(a0)
  000D24  206effe4             movea.l  -$1c(a6), a0
  000D28  316effee000a         move.w   -$12(a6), $a(a0)
  000D2E  486eff78             pea.l    -$88(a6)
  000D32  a86f                 _OpenPort                                ; trap $A86F
  000D34  2f2effe4             move.l   -$1c(a6), -(a7)
  000D38  a875                 _SetPortBits                             ; trap $A875
  000D3A  206effe4             movea.l  -$1c(a6), a0
  000D3E  2d680006ff88         move.l   $6(a0), -$78(a6)
  000D44  2d68000aff8c         move.l   $a(a0), -$74(a6)
  000D4A  2f2dee26             move.l   -$11da(a5), -(a7)
  000D4E  486eff88             pea.l    -$78(a6)
  000D52  a8f6                 _DrawPicture                             ; trap $A8F6
  000D54  486eff78             pea.l    -$88(a6)
  000D58  a87d                 _ClosePort                               ; trap $A87D
  000D5A  4efa0018             jmp      loc_0D74(pc)
  000D5E  4efa0014             jmp      loc_0D74(pc)

loc_0D62:
  000D62  4a40                 tst.w    d0
  000D64  6700fde2             beq.w    loc_0B48
  000D68  5340                 subq.w   #$1, d0
  000D6A  6700fe16             beq.w    loc_0B82
  000D6E  5340                 subq.w   #$1, d0
  000D70  6700fea4             beq.w    loc_0C16

loc_0D74:
  000D74  206efff4             movea.l  -$c(a6), a0
  000D78  a025                 _GetHandleSize                           ; trap $A025
  000D7A  206efff4             movea.l  -$c(a6), a0
  000D7E  2050                 movea.l  (a0), a0
  000D80  2080                 move.l   d0, (a0)
  000D82  206efff4             movea.l  -$c(a6), a0
  000D86  a02a                 _HUnlock                                 ; trap $A02A
  000D88  4280                 clr.l    d0
  000D8A  4e5e                 unlk     a6
  000D8C  4e75                 rts

JT264:
  000D8E  4e56ff54             link.w   a6, #$ff54
  000D92  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000D98  206efff4             movea.l  -$c(a6), a0
  000D9C  2050                 movea.l  (a0), a0
  000D9E  1028000c             move.b   $c(a0), d0
  000DA2  4efa0242             jmp      loc_0FE6(pc)
  000DA6  206efff4             movea.l  -$c(a6), a0
  000DAA  2050                 movea.l  (a0), a0
  000DAC  2d680018fff0         move.l   $18(a0), -$10(a6)
  000DB2  206efff0             movea.l  -$10(a6), a0
  000DB6  b1edee26             cmpa.l   -$11da(a5), a0
  000DBA  67000028             beq.w    loc_0DE4
  000DBE  206efff0             movea.l  -$10(a6), a0
  000DC2  a029                 _HLock                                   ; trap $A029
  000DC4  206efff0             movea.l  -$10(a6), a0
  000DC8  2050                 movea.l  (a0), a0
  000DCA  226dee26             movea.l  -$11da(a5), a1
  000DCE  2f08                 move.l   a0, -(a7)
  000DD0  2f09                 move.l   a1, -(a7)
  000DD2  206efff0             movea.l  -$10(a6), a0
  000DD6  a025                 _GetHandleSize                           ; trap $A025
  000DD8  225f                 movea.l  (a7)+, a1
  000DDA  205f                 movea.l  (a7)+, a0
  000DDC  a9e2                 _PtrToXHand                              ; trap $A9E2
  000DDE  206efff0             movea.l  -$10(a6), a0
  000DE2  a02a                 _HUnlock                                 ; trap $A02A

loc_0DE4:
  000DE4  3b7c0002ee2a         move.w   #$2, -$11d6(a5)
  000DEA  3e380ab0             move.w   $ab0.w, d7
  000DEE  6700000e             beq.w    loc_0DFE
  000DF2  20780ab4             movea.l  $ab4.w, a0
  000DF6  4280                 clr.l    d0
  000DF8  a024                 _SetHandleSize                           ; trap $A024
  000DFA  42780ab0             clr.w    $ab0.w

loc_0DFE:
  000DFE  4efa021c             jmp      loc_101C(pc)
  000E02  206efff4             movea.l  -$c(a6), a0
  000E06  2050                 movea.l  (a0), a0
  000E08  0c280002000d         cmpi.b   #$2, $d(a0)
  000E0E  67000008             beq.w    loc_0E18
  000E12  7008                 moveq    #$8, d0

loc_0E14:
  000E14  4e5e                 unlk     a6
  000E16  4e75                 rts

loc_0E18:
  000E18  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  000E1E  486efff4             pea.l    -$c(a6)
  000E22  201f                 move.l   (a7)+, d0
  000E24  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000E28  2d40ffe8             move.l   d0, -$18(a6)
  000E2C  2e2effe8             move.l   -$18(a6), d7
  000E30  67000008             beq.w    loc_0E3A
  000E34  202effe8             move.l   -$18(a6), d0
  000E38  60da                 bra.b    loc_0E14

loc_0E3A:
  000E3A  4efa001a             jmp      loc_0E56(pc)
  000E3E  206efff4             movea.l  -$c(a6), a0
  000E42  2050                 movea.l  (a0), a0
  000E44  0c280002000d         cmpi.b   #$2, $d(a0)
  000E4A  67000006             beq.w    loc_0E52
  000E4E  7008                 moveq    #$8, d0
  000E50  60c2                 bra.b    loc_0E14

loc_0E52:
  000E52  42aefff0             clr.l    -$10(a6)

loc_0E56:
  000E56  486eff7c             pea.l    -$84(a6)
  000E5A  a86f                 _OpenPort                                ; trap $A86F
  000E5C  2f2eff98             move.l   -$68(a6), -(a7)
  000E60  3f3cc180             move.w   #$c180, -(a7)
  000E64  3f3cc180             move.w   #$c180, -(a7)
  000E68  3f3c3e80             move.w   #$3e80, -(a7)
  000E6C  3f3c3e80             move.w   #$3e80, -(a7)
  000E70  a8de                 _SetRectRgn                              ; trap $A8DE
  000E72  206efff4             movea.l  -$c(a6), a0
  000E76  a029                 _HLock                                   ; trap $A029
  000E78  206efff4             movea.l  -$c(a6), a0
  000E7C  2050                 movea.l  (a0), a0
  000E7E  226efff4             movea.l  -$c(a6), a1
  000E82  2251                 movea.l  (a1), a1
  000E84  1029000d             move.b   $d(a1), d0
  000E88  e508                 lsl.b    #$2, d0
  000E8A  024000ff             andi.w   #$ff, d0
  000E8E  02800000ffff         andi.l   #$ffff, d0
  000E94  d1c0                 adda.l   d0, a0
  000E96  d1fc00000010         adda.l   #$10, a0
  000E9C  2d48ffec             move.l   a0, -$14(a6)
  000EA0  202effec             move.l   -$14(a6), d0
  000EA4  06800000000e         addi.l   #$e, d0
  000EAA  206effec             movea.l  -$14(a6), a0
  000EAE  2080                 move.l   d0, (a0)
  000EB0  2e2dee26             move.l   -$11da(a5), d7
  000EB4  67000008             beq.w    loc_0EBE
  000EB8  206dee26             movea.l  -$11da(a5), a0
  000EBC  a023                 _DisposeHandle                           ; trap $A023

loc_0EBE:
  000EBE  42a7                 clr.l    -(a7)
  000EC0  206effec             movea.l  -$14(a6), a0
  000EC4  5c88                 addq.l   #$6, a0
  000EC6  2f08                 move.l   a0, -(a7)
  000EC8  a8f3                 _OpenPicture                             ; trap $A8F3
  000ECA  205f                 movea.l  (a7)+, a0
  000ECC  2b48ee26             move.l   a0, -$11da(a5)
  000ED0  2f2effec             move.l   -$14(a6), -(a7)
  000ED4  486eff7e             pea.l    -$82(a6)
  000ED8  206effec             movea.l  -$14(a6), a0
  000EDC  5c88                 addq.l   #$6, a0
  000EDE  2f08                 move.l   a0, -(a7)
  000EE0  206effec             movea.l  -$14(a6), a0
  000EE4  5c88                 addq.l   #$6, a0
  000EE6  2f08                 move.l   a0, -(a7)
  000EE8  4267                 clr.w    -(a7)
  000EEA  42a7                 clr.l    -(a7)
  000EEC  a8ec                 _CopyBits                                ; trap $A8EC
  000EEE  206efff4             movea.l  -$c(a6), a0
  000EF2  a02a                 _HUnlock                                 ; trap $A02A
  000EF4  a8f4                 _ClosePicture                            ; trap $A8F4
  000EF6  486eff7c             pea.l    -$84(a6)
  000EFA  a87d                 _ClosePort                               ; trap $A87D
  000EFC  3b7c0002ee2a         move.w   #$2, -$11d6(a5)
  000F02  2e2efff0             move.l   -$10(a6), d7
  000F06  6700000a             beq.w    loc_0F12
  000F0A  202efff4             move.l   -$c(a6), d0
  000F0E  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0F12:
  000F12  3e380ab0             move.w   $ab0.w, d7
  000F16  6700000e             beq.w    loc_0F26
  000F1A  20780ab4             movea.l  $ab4.w, a0
  000F1E  4280                 clr.l    d0
  000F20  a024                 _SetHandleSize                           ; trap $A024
  000F22  42780ab0             clr.w    $ab0.w

loc_0F26:
  000F26  4efa00f4             jmp      loc_101C(pc)
  000F2A  206efff4             movea.l  -$c(a6), a0
  000F2E  2050                 movea.l  (a0), a0
  000F30  0c280001000d         cmpi.b   #$1, $d(a0)
  000F36  63000008             bls.w    loc_0F40
  000F3A  7008                 moveq    #$8, d0
  000F3C  6000fed6             bra.w    loc_0E14

loc_0F40:
  000F40  2e380ab4             move.l   $ab4.w, d7
  000F44  67000008             beq.w    loc_0F4E
  000F48  20780ab4             movea.l  $ab4.w, a0
  000F4C  a023                 _DisposeHandle                           ; trap $A023

loc_0F4E:
  000F4E  206efff4             movea.l  -$c(a6), a0
  000F52  2050                 movea.l  (a0), a0
  000F54  2d680010ffec         move.l   $10(a0), -$14(a6)
  000F5A  202effec             move.l   -$14(a6), d0
  000F5E  a122                 _NewHandle                               ; trap $A122
  000F60  2d48fff0             move.l   a0, -$10(a6)
  000F64  2e2efff0             move.l   -$10(a6), d7
  000F68  66000008             bne.w    loc_0F72
  000F6C  7003                 moveq    #$3, d0
  000F6E  6000fea4             bra.w    loc_0E14

loc_0F72:
  000F72  21eefff00ab4         move.l   -$10(a6), $ab4.w
  000F78  31eeffee0ab0         move.w   -$12(a6), $ab0.w
  000F7E  206efff0             movea.l  -$10(a6), a0
  000F82  a029                 _HLock                                   ; trap $A029
  000F84  206efff4             movea.l  -$c(a6), a0
  000F88  a029                 _HLock                                   ; trap $A029
  000F8A  206efff4             movea.l  -$c(a6), a0
  000F8E  2050                 movea.l  (a0), a0
  000F90  226efff4             movea.l  -$c(a6), a1
  000F94  2251                 movea.l  (a1), a1
  000F96  1029000d             move.b   $d(a1), d0
  000F9A  e508                 lsl.b    #$2, d0
  000F9C  024000ff             andi.w   #$ff, d0
  000FA0  02800000ffff         andi.l   #$ffff, d0
  000FA6  d1c0                 adda.l   d0, a0
  000FA8  d1fc00000010         adda.l   #$10, a0
  000FAE  226efff0             movea.l  -$10(a6), a1
  000FB2  2251                 movea.l  (a1), a1
  000FB4  202effec             move.l   -$14(a6), d0
  000FB8  a02e                 _BlockMove                               ; trap $A02E
  000FBA  206efff4             movea.l  -$c(a6), a0
  000FBE  a02a                 _HUnlock                                 ; trap $A02A
  000FC0  206efff0             movea.l  -$10(a6), a0
  000FC4  a02a                 _HUnlock                                 ; trap $A02A
  000FC6  3b7c0001ee2a         move.w   #$1, -$11d6(a5)
  000FCC  2e2dee26             move.l   -$11da(a5), d7
  000FD0  6700000a             beq.w    loc_0FDC
  000FD4  206dee26             movea.l  -$11da(a5), a0
  000FD8  4280                 clr.l    d0
  000FDA  a024                 _SetHandleSize                           ; trap $A024

loc_0FDC:
  000FDC  700c                 moveq    #$c, d0
  000FDE  6000fe34             bra.w    loc_0E14
  000FE2  4efa0038             jmp      loc_101C(pc)

loc_0FE6:
  000FE6  024000ff             andi.w   #$ff, d0
  000FEA  0640ffff             addi.w   #$ffff, d0
  000FEE  0c40000d             cmpi.w   #$d, d0
  000FF2  62e8                 bhi.b    loc_0FDC
  000FF4  e348                 lsl.w    #$1, d0
  000FF6  303b0006             move.w   $ffe(pc, d0.w), d0
  000FFA  4efb0002             jmp      $ffe(pc, d0.w)
  000FFE  ff2c                 dc.w     $ff2c
  001000  fe04                 dc.w     $fe04
  001002  fe04                 dc.w     $fe04
  001004  fe04                 dc.w     $fe04
  001006  ffde                 dc.w     $ffde
  001008  ffde                 dc.w     $ffde
  00100A  ffde                 dc.w     $ffde
  00100C  ffde                 dc.w     $ffde
  00100E  ffde                 dc.w     $ffde
  001010  ffde                 dc.w     $ffde
  001012  ffde                 dc.w     $ffde
  001014  fda8                 dc.w     $fda8
  001016  fe40                 dc.w     $fe40
  001018  fe54                 dc.w     $fe54
  00101A  60c0                 bra.b    loc_0FDC

loc_101C:
  00101C  202efff4             move.l   -$c(a6), d0
  001020  4281                 clr.l    d1
  001022  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  001026  2d40ffe8             move.l   d0, -$18(a6)
  00102A  206efff4             movea.l  -$c(a6), a0
  00102E  2050                 movea.l  (a0), a0
  001030  42a80010             clr.l    $10(a0)
  001034  4ead04ca             jsr      $4ca(a5)                        ; -> CODE 13 JT149
  001038  202effe8             move.l   -$18(a6), d0
  00103C  6000fdd6             bra.w    loc_0E14

JT266:
  001040  4e56ffcc             link.w   a6, #$ffcc
  001044  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00104A  4280                 clr.l    d0
  00104C  4e5e                 unlk     a6
  00104E  4e75                 rts

JT280:
  001050  4e56ffc0             link.w   a6, #$ffc0
  001054  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00105A  206efff4             movea.l  -$c(a6), a0
  00105E  2050                 movea.l  (a0), a0
  001060  0c280001000d         cmpi.b   #$1, $d(a0)
  001066  67000008             beq.w    loc_1070
  00106A  7008                 moveq    #$8, d0

loc_106C:
  00106C  4e5e                 unlk     a6
  00106E  4e75                 rts

loc_1070:
  001070  206efff4             movea.l  -$c(a6), a0
  001074  2050                 movea.l  (a0), a0
  001076  0ca8000000060010     cmpi.l   #$6, $10(a0)
  00107E  67000006             beq.w    loc_1086
  001082  7009                 moveq    #$9, d0
  001084  60e6                 bra.b    loc_106C

loc_1086:
  001086  2d6efff4fff0         move.l   -$c(a6), -$10(a6)
  00108C  486efff4             pea.l    -$c(a6)
  001090  201f                 move.l   (a7)+, d0
  001092  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  001096  2d40ffec             move.l   d0, -$14(a6)
  00109A  2e2effec             move.l   -$14(a6), d7
  00109E  67000008             beq.w    loc_10A8
  0010A2  202effec             move.l   -$14(a6), d0
  0010A6  60c4                 bra.b    loc_106C

loc_10A8:
  0010A8  206efff4             movea.l  -$c(a6), a0
  0010AC  a029                 _HLock                                   ; trap $A029
  0010AE  206efff4             movea.l  -$c(a6), a0
  0010B2  2050                 movea.l  (a0), a0
  0010B4  226efff4             movea.l  -$c(a6), a1
  0010B8  2251                 movea.l  (a1), a1
  0010BA  1029000d             move.b   $d(a1), d0
  0010BE  e508                 lsl.b    #$2, d0
  0010C0  024000ff             andi.w   #$ff, d0
  0010C4  02800000ffff         andi.l   #$ffff, d0
  0010CA  d1c0                 adda.l   d0, a0
  0010CC  d1fc00000010         adda.l   #$10, a0
  0010D2  2d48ffe8             move.l   a0, -$18(a6)
  0010D6  58aeffe8             addq.l   #$4, -$18(a6)
  0010DA  206effe8             movea.l  -$18(a6), a0
  0010DE  43edf130             lea.l    -$ed0(a5), a1
  0010E2  302df12e             move.w   -$ed2(a5), d0
  0010E6  c1fc019a             muls.w   #$19a, d0
  0010EA  d3c0                 adda.l   d0, a1
  0010EC  3368fffe016e         move.w   -$2(a0), $16e(a1)
  0010F2  58aeffe8             addq.l   #$4, -$18(a6)
  0010F6  206effe8             movea.l  -$18(a6), a0
  0010FA  43edf130             lea.l    -$ed0(a5), a1
  0010FE  302df12e             move.w   -$ed2(a5), d0
  001102  c1fc019a             muls.w   #$19a, d0
  001106  d3c0                 adda.l   d0, a1
  001108  3368fffe0170         move.w   -$2(a0), $170(a1)
  00110E  58aeffe8             addq.l   #$4, -$18(a6)
  001112  206effe8             movea.l  -$18(a6), a0
  001116  43edf130             lea.l    -$ed0(a5), a1
  00111A  302df12e             move.w   -$ed2(a5), d0
  00111E  c1fc019a             muls.w   #$19a, d0
  001122  d3c0                 adda.l   d0, a1
  001124  3368fffe0172         move.w   -$2(a0), $172(a1)
  00112A  58aeffe8             addq.l   #$4, -$18(a6)
  00112E  206effe8             movea.l  -$18(a6), a0
  001132  43edf130             lea.l    -$ed0(a5), a1
  001136  302df12e             move.w   -$ed2(a5), d0
  00113A  c1fc019a             muls.w   #$19a, d0
  00113E  d3c0                 adda.l   d0, a1
  001140  3368fffe0174         move.w   -$2(a0), $174(a1)
  001146  58aeffe8             addq.l   #$4, -$18(a6)
  00114A  206effe8             movea.l  -$18(a6), a0
  00114E  43edf130             lea.l    -$ed0(a5), a1
  001152  302df12e             move.w   -$ed2(a5), d0
  001156  c1fc019a             muls.w   #$19a, d0
  00115A  d3c0                 adda.l   d0, a1
  00115C  3368fffe0176         move.w   -$2(a0), $176(a1)
  001162  206effe8             movea.l  -$18(a6), a0
  001166  43edf130             lea.l    -$ed0(a5), a1
  00116A  302df12e             move.w   -$ed2(a5), d0
  00116E  c1fc019a             muls.w   #$19a, d0
  001172  d3c0                 adda.l   d0, a1
  001174  336800020178         move.w   $2(a0), $178(a1)
  00117A  2e2dfafe             move.l   -$502(a5), d7
  00117E  67000098             beq.w    loc_1218
  001182  2f2dfafe             move.l   -$502(a5), -(a7)
  001186  41edf130             lea.l    -$ed0(a5), a0
  00118A  302df12e             move.w   -$ed2(a5), d0
  00118E  c1fc019a             muls.w   #$19a, d0
  001192  d1c0                 adda.l   d0, a0
  001194  3f280170             move.w   $170(a0), -(a7)
  001198  41edf130             lea.l    -$ed0(a5), a0
  00119C  302df12e             move.w   -$ed2(a5), d0
  0011A0  c1fc019a             muls.w   #$19a, d0
  0011A4  d1c0                 adda.l   d0, a0
  0011A6  3f28016e             move.w   $16e(a0), -(a7)
  0011AA  4227                 clr.b    -(a7)
  0011AC  a91b                 _MoveWindow                              ; trap $A91B
  0011AE  41edf130             lea.l    -$ed0(a5), a0
  0011B2  302df12e             move.w   -$ed2(a5), d0
  0011B6  c1fc019a             muls.w   #$19a, d0
  0011BA  d1c0                 adda.l   d0, a0
  0011BC  3e280172             move.w   $172(a0), d7
  0011C0  6712                 beq.b    loc_11D4
  0011C2  41edf130             lea.l    -$ed0(a5), a0
  0011C6  302df12e             move.w   -$ed2(a5), d0
  0011CA  c1fc019a             muls.w   #$19a, d0
  0011CE  d1c0                 adda.l   d0, a0
  0011D0  3e280174             move.w   $174(a0), d7

loc_11D4:
  0011D4  67000042             beq.w    loc_1218
  0011D8  2f2dfafe             move.l   -$502(a5), -(a7)
  0011DC  41edf130             lea.l    -$ed0(a5), a0
  0011E0  302df12e             move.w   -$ed2(a5), d0
  0011E4  c1fc019a             muls.w   #$19a, d0
  0011E8  d1c0                 adda.l   d0, a0
  0011EA  3f280174             move.w   $174(a0), -(a7)
  0011EE  41edf130             lea.l    -$ed0(a5), a0
  0011F2  302df12e             move.w   -$ed2(a5), d0
  0011F6  c1fc019a             muls.w   #$19a, d0
  0011FA  d1c0                 adda.l   d0, a0
  0011FC  3f280172             move.w   $172(a0), -(a7)
  001200  4227                 clr.b    -(a7)
  001202  a91d                 _SizeWindow                              ; trap $A91D
  001204  2f2dfafe             move.l   -$502(a5), -(a7)
  001208  a873                 _SetPort                                 ; trap $A873
  00120A  206dfafe             movea.l  -$502(a5), a0
  00120E  d1fc00000010         adda.l   #$10, a0
  001214  2f08                 move.l   a0, -(a7)
  001216  a928                 _InvalRect                               ; trap $A928

loc_1218:
  001218  206efff4             movea.l  -$c(a6), a0
  00121C  a02a                 _HUnlock                                 ; trap $A02A
  00121E  206efff0             movea.l  -$10(a6), a0
  001222  b1eefff4             cmpa.l   -$c(a6), a0
  001226  6700000a             beq.w    loc_1232
  00122A  202efff4             move.l   -$c(a6), d0
  00122E  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_1232:
  001232  202effec             move.l   -$14(a6), d0
  001236  6000fe34             bra.w    loc_106C
  00123A  c200                 and.b    d0, d1
  00123C  b200                 cmp.b    d0, d1
  00123E  b300                 eor.b    d1, d0
  001240  205b                 movea.l  (a3)+, a0
  001242  005d0020             ori.w    #$20, (a5)+
  001246  2a00                 move.l   d0, d5
  001248  0d00                 btst.l   d6, d0
  00124A  00000000             ori.b    #$0, d0
  00124E  00000000             ori.b    #$0, d0
  001252  0000                 ori.b    #$aa, d0
