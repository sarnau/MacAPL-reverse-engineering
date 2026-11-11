; CODE 46  (1366 bytes; first jump-table entry at A5+$0A70, 3 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


sub_0000:
  000000  4e56ff94             link.w   a6, #$ff94
  000004  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  00000A  3d7cfff6ffd4         move.w   #$fff6, -$2c(a6)
  000010  3d7c00fdffd6         move.w   #$fd, -$2a(a6)
  000016  1d6effefffd8         move.b   -$11(a6), -$28(a6)
  00001C  1d6efff3ffd9         move.b   -$d(a6), -$27(a6)
  000022  1d7c0001ffde         move.b   #$1, -$22(a6)
  000028  2d6efff4ffda         move.l   -$c(a6), -$26(a6)
  00002E  486effbc             pea.l    -$44(a6)
  000032  201f                 move.l   (a7)+, d0
  000034  4281                 clr.l    d1
  000036  243c0000a004         move.l   #$a004, d2
  00003C  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000040  4e5e                 unlk     a6
  000042  4e75                 rts

sub_0044:
  000044  4e56ff9c             link.w   a6, #$ff9c
  000048  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00004E  3d7cfff6ffdc         move.w   #$fff6, -$24(a6)
  000054  3d7c00fcffde         move.w   #$fc, -$22(a6)
  00005A  2d6efff4ffe2         move.l   -$c(a6), -$1e(a6)
  000060  486effc4             pea.l    -$3c(a6)
  000064  201f                 move.l   (a7)+, d0
  000066  4281                 clr.l    d1
  000068  243c0000a004         move.l   #$a004, d2
  00006E  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000072  4e5e                 unlk     a6
  000074  4e75                 rts

sub_0076:
  000076  4e56ff9c             link.w   a6, #$ff9c
  00007A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000080  3d7cfff5ffdc         move.w   #$fff5, -$24(a6)
  000086  3d7c00feffde         move.w   #$fe, -$22(a6)
  00008C  422effe0             clr.b    -$20(a6)
  000090  426effe2             clr.w    -$1e(a6)
  000094  422effe4             clr.b    -$1c(a6)
  000098  422effe5             clr.b    -$1b(a6)
  00009C  486effc4             pea.l    -$3c(a6)
  0000A0  201f                 move.l   (a7)+, d0
  0000A2  4281                 clr.l    d1
  0000A4  243c0000a004         move.l   #$a004, d2
  0000AA  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0000AE  4a40                 tst.w    d0
  0000B0  6704                 beq.b    loc_00B6
  0000B2  4200                 clr.b    d0
  0000B4  6004                 bra.b    loc_00BA

loc_00B6:
  0000B6  102effe0             move.b   -$20(a6), d0

loc_00BA:
  0000BA  206efff4             movea.l  -$c(a6), a0
  0000BE  1080                 move.b   d0, (a0)
  0000C0  302effd4             move.w   -$2c(a6), d0
  0000C4  4e5e                 unlk     a6
  0000C6  4e75                 rts

sub_00C8:
  0000C8  4e56ff9c             link.w   a6, #$ff9c
  0000CC  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0000D2  3d7cfff5ffdc         move.w   #$fff5, -$24(a6)
  0000D8  3d7c00faffde         move.w   #$fa, -$22(a6)
  0000DE  1d6efff7ffe0         move.b   -$9(a6), -$20(a6)
  0000E4  486effc4             pea.l    -$3c(a6)
  0000E8  201f                 move.l   (a7)+, d0
  0000EA  4281                 clr.l    d1
  0000EC  243c0000a004         move.l   #$a004, d2
  0000F2  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0000F6  4e5e                 unlk     a6
  0000F8  4e75                 rts

sub_00FA:
  0000FA  4e56ffc4             link.w   a6, #$ffc4
  0000FE  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000104  2e2efff4             move.l   -$c(a6), d7
  000108  6600000a             bne.w    loc_0114
  00010C  2d7c00000001fff4     move.l   #$1, -$c(a6)

loc_0114:
  000114  202dee4e             move.l   -$11b2(a5), d0
  000118  b0aefff4             cmp.l    -$c(a6), d0
  00011C  66000008             bne.w    loc_0126
  000120  4280                 clr.l    d0

loc_0122:
  000122  4e5e                 unlk     a6
  000124  4e75                 rts

loc_0126:
  000126  2e2dee4e             move.l   -$11b2(a5), d7
  00012A  67000018             beq.w    loc_0144
  00012E  4eba021c             jsr      JT330(pc)
  000132  2d40fff0             move.l   d0, -$10(a6)
  000136  2e2efff0             move.l   -$10(a6), d7
  00013A  67000008             beq.w    loc_0144
  00013E  202efff0             move.l   -$10(a6), d0
  000142  60de                 bra.b    loc_0122

loc_0144:
  000144  202efff4             move.l   -$c(a6), d0
  000148  4efa01d6             jmp      loc_0320(pc)

loc_014C:
  00014C  700c                 moveq    #$c, d0
  00014E  60d2                 bra.b    loc_0122

loc_0150:
  000150  7011                 moveq    #$11, d0
  000152  60ce                 bra.b    loc_0122

loc_0154:
  000154  1e380291             move.b   $291.w, d7
  000158  6d00001a             blt.w    loc_0174
  00015C  10380291             move.b   $291.w, d0
  000160  0200000f             andi.b   #$f, d0
  000164  0c000001             cmpi.b   #$1, d0
  000168  67000006             beq.w    loc_0170
  00016C  7022                 moveq    #$22, d0
  00016E  60b2                 bra.b    loc_0122

loc_0170:
  000170  4efa0026             jmp      loc_0198(pc)

loc_0174:
  000174  103801fb             move.b   $1fb.w, d0
  000178  0200000f             andi.b   #$f, d0
  00017C  4efa000e             jmp      loc_018C(pc)

loc_0180:
  000180  4efa0016             jmp      loc_0198(pc)

loc_0184:
  000184  7022                 moveq    #$22, d0
  000186  609a                 bra.b    loc_0122
  000188  4efa000e             jmp      loc_0198(pc)

loc_018C:
  00018C  024000ff             andi.w   #$ff, d0
  000190  67ee                 beq.b    loc_0180
  000192  5340                 subq.w   #$1, d0
  000194  67ea                 beq.b    loc_0180
  000196  60ec                 bra.b    loc_0184

loc_0198:
  000198  defcffd0             adda.w   #$ffd0, a7
  00019C  41fa039c             lea.l    $53a(pc), a0
  0001A0  2d48ffa6             move.l   a0, -$5a(a6)
  0001A4  426effae             clr.w    -$52(a6)
  0001A8  486eff94             pea.l    -$6c(a6)
  0001AC  201f                 move.l   (a7)+, d0
  0001AE  4281                 clr.l    d1
  0001B0  243c0000a000         move.l   #$a000, d2
  0001B6  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0001BA  48c0                 ext.l    d0
  0001BC  2d40fff0             move.l   d0, -$10(a6)
  0001C0  2e2efff0             move.l   -$10(a6), d7
  0001C4  67000008             beq.w    loc_01CE
  0001C8  7024                 moveq    #$24, d0
  0001CA  6000ff56             bra.w    loc_0122

loc_01CE:
  0001CE  41fa0370             lea.l    $540(pc), a0
  0001D2  2d48ffa6             move.l   a0, -$5a(a6)
  0001D6  486eff94             pea.l    -$6c(a6)
  0001DA  201f                 move.l   (a7)+, d0
  0001DC  4281                 clr.l    d1
  0001DE  243c0000a000         move.l   #$a000, d2
  0001E4  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0001E8  48c0                 ext.l    d0
  0001EA  2d40fff0             move.l   d0, -$10(a6)
  0001EE  2e2efff0             move.l   -$10(a6), d7
  0001F2  67000008             beq.w    loc_01FC
  0001F6  7024                 moveq    #$24, d0
  0001F8  6000ff28             bra.w    loc_0122

loc_01FC:
  0001FC  defc0030             adda.w   #$30, a7
  000200  426df0bc             clr.w    -$f44(a5)
  000204  422df0be             clr.b    -$f42(a5)
  000208  486df0bf             pea.l    -$f41(a5)
  00020C  201f                 move.l   (a7)+, d0
  00020E  4ebafe66             jsr      sub_0076(pc)
  000212  48c0                 ext.l    d0
  000214  2d40fff0             move.l   d0, -$10(a6)
  000218  2e2efff0             move.l   -$10(a6), d7
  00021C  67000008             beq.w    loc_0226
  000220  7024                 moveq    #$24, d0
  000222  6000fefe             bra.w    loc_0122

loc_0226:
  000226  defcfff8             adda.w   #$fff8, a7
  00022A  42a7                 clr.l    -(a7)
  00022C  3f3cc120             move.w   #$c120, -(a7)
  000230  a9ba                 _GetString                               ; trap $A9BA
  000232  205f                 movea.l  (a7)+, a0
  000234  2d48ffc0             move.l   a0, -$40(a6)
  000238  2e2effc0             move.l   -$40(a6), d7
  00023C  6708                 beq.b    loc_0246
  00023E  206effc0             movea.l  -$40(a6), a0
  000242  2050                 movea.l  (a0), a0
  000244  1e10                 move.b   (a0), d7

loc_0246:
  000246  66000010             bne.w    loc_0258
  00024A  42a7                 clr.l    -(a7)
  00024C  3f3c0155             move.w   #$155, -(a7)
  000250  a9ba                 _GetString                               ; trap $A9BA
  000252  205f                 movea.l  (a7)+, a0
  000254  2d48ffc0             move.l   a0, -$40(a6)

loc_0258:
  000258  41edf0c2             lea.l    -$f3e(a5), a0
  00025C  2d48ffbc             move.l   a0, -$44(a6)
  000260  206effc0             movea.l  -$40(a6), a0
  000264  2050                 movea.l  (a0), a0
  000266  226effbc             movea.l  -$44(a6), a1
  00026A  246effc0             movea.l  -$40(a6), a2
  00026E  2452                 movea.l  (a2), a2
  000270  1012                 move.b   (a2), d0
  000272  5200                 addq.b   #$1, d0
  000274  4880                 ext.w    d0
  000276  48c0                 ext.l    d0
  000278  a02e                 _BlockMove                               ; trap $A02E
  00027A  206effc0             movea.l  -$40(a6), a0
  00027E  2050                 movea.l  (a0), a0
  000280  1010                 move.b   (a0), d0
  000282  5200                 addq.b   #$1, d0
  000284  024000ff             andi.w   #$ff, d0
  000288  02800000ffff         andi.l   #$ffff, d0
  00028E  d1aeffbc             add.l    d0, -$44(a6)
  000292  2f2effc0             move.l   -$40(a6), -(a7)
  000296  a9a3                 _ReleaseResource                         ; trap $A9A3
  000298  42a7                 clr.l    -(a7)
  00029A  3f3c0156             move.w   #$156, -(a7)
  00029E  a9ba                 _GetString                               ; trap $A9BA
  0002A0  205f                 movea.l  (a7)+, a0
  0002A2  2d48ffc0             move.l   a0, -$40(a6)
  0002A6  206effc0             movea.l  -$40(a6), a0
  0002AA  2050                 movea.l  (a0), a0
  0002AC  226effbc             movea.l  -$44(a6), a1
  0002B0  246effc0             movea.l  -$40(a6), a2
  0002B4  2452                 movea.l  (a2), a2
  0002B6  1012                 move.b   (a2), d0
  0002B8  5200                 addq.b   #$1, d0
  0002BA  4880                 ext.w    d0
  0002BC  48c0                 ext.l    d0
  0002BE  a02e                 _BlockMove                               ; trap $A02E
  0002C0  206effc0             movea.l  -$40(a6), a0
  0002C4  2050                 movea.l  (a0), a0
  0002C6  1010                 move.b   (a0), d0
  0002C8  5200                 addq.b   #$1, d0
  0002CA  024000ff             andi.w   #$ff, d0
  0002CE  02800000ffff         andi.l   #$ffff, d0
  0002D4  d1aeffbc             add.l    d0, -$44(a6)
  0002D8  2f2effc0             move.l   -$40(a6), -(a7)
  0002DC  a9a3                 _ReleaseResource                         ; trap $A9A3
  0002DE  52aeffbc             addq.l   #$1, -$44(a6)
  0002E2  206effbc             movea.l  -$44(a6), a0
  0002E6  117c0001ffff         move.b   #$1, -$1(a0)
  0002EC  206effbc             movea.l  -$44(a6), a0
  0002F0  10bc002a             move.b   #$2a, (a0)
  0002F4  7002                 moveq    #$2, d0
  0002F6  7208                 moveq    #$8, d1
  0002F8  486df0b8             pea.l    -$f48(a5)
  0002FC  241f                 move.l   (a7)+, d2
  0002FE  4ebafd00             jsr      sub_0000(pc)
  000302  48c0                 ext.l    d0
  000304  2d40fff0             move.l   d0, -$10(a6)
  000308  2e2efff0             move.l   -$10(a6), d7
  00030C  67000008             beq.w    loc_0316
  000310  7024                 moveq    #$24, d0
  000312  6000fe0e             bra.w    loc_0122

loc_0316:
  000316  504f                 addq.w   #$8, a7
  000318  4efa0026             jmp      loc_0340(pc)
  00031C  4efa0022             jmp      loc_0340(pc)

loc_0320:
  000320  0680ffffffff         addi.l   #$ffffffff, d0
  000326  6700fe2c             beq.w    loc_0154
  00032A  5380                 subq.l   #$1, d0
  00032C  6700fe22             beq.w    loc_0150
  000330  5380                 subq.l   #$1, d0
  000332  6700fe1c             beq.w    loc_0150
  000336  5380                 subq.l   #$1, d0
  000338  6700fe16             beq.w    loc_0150
  00033C  6000fe0e             bra.w    loc_014C

loc_0340:
  000340  2b6efff4ee4e         move.l   -$c(a6), -$11b2(a5)
  000346  4280                 clr.l    d0
  000348  6000fdd8             bra.w    loc_0122

JT330:
  00034C  4e56ffcc             link.w   a6, #$ffcc
  000350  2d4efffc             move.l   a6, -$4(a6)
  000354  2e2dee4e             move.l   -$11b2(a5), d7
  000358  66000008             bne.w    loc_0362
  00035C  4280                 clr.l    d0

loc_035E:
  00035E  4e5e                 unlk     a6
  000360  4e75                 rts

loc_0362:
  000362  486df0c2             pea.l    -$f3e(a5)
  000366  201f                 move.l   (a7)+, d0
  000368  4ebafcda             jsr      sub_0044(pc)
  00036C  48c0                 ext.l    d0
  00036E  2d40fff4             move.l   d0, -$c(a6)
  000372  102df0bf             move.b   -$f41(a5), d0
  000376  0280000000ff         andi.l   #$ff, d0
  00037C  4ebafd4a             jsr      sub_00C8(pc)
  000380  48c0                 ext.l    d0
  000382  2d40fff4             move.l   d0, -$c(a6)
  000386  42adee4e             clr.l    -$11b2(a5)
  00038A  4280                 clr.l    d0
  00038C  60d0                 bra.b    loc_035E

JT332:
  00038E  4e56ff8c             link.w   a6, #$ff8c
  000392  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000398  4280                 clr.l    d0
  00039A  4ebafd5e             jsr      sub_00FA(pc)
  00039E  2d40fff0             move.l   d0, -$10(a6)
  0003A2  2e2efff0             move.l   -$10(a6), d7
  0003A6  6700000a             beq.w    loc_03B2
  0003AA  202efff0             move.l   -$10(a6), d0

loc_03AE:
  0003AE  4e5e                 unlk     a6
  0003B0  4e75                 rts

loc_03B2:
  0003B2  203c00000400         move.l   #$400, d0
  0003B8  a11e                 _NewPtr                                  ; trap $A11E
  0003BA  2d48ffb8             move.l   a0, -$48(a6)
  0003BE  3d7cfff6ffd4         move.w   #$fff6, -$2c(a6)
  0003C4  3d7c00fbffd6         move.w   #$fb, -$2a(a6)
  0003CA  1d7c0005ffd8         move.b   #$5, -$28(a6)
  0003D0  1d7c0003ffd9         move.b   #$3, -$27(a6)
  0003D6  41fa016e             lea.l    $546(pc), a0
  0003DA  2d48ffda             move.l   a0, -$26(a6)
  0003DE  2d6effb8ffde         move.l   -$48(a6), -$22(a6)
  0003E4  3d7c0400ffe2         move.w   #$400, -$1e(a6)
  0003EA  3d7c00deffe4         move.w   #$de, -$1c(a6)
  0003F0  486effbc             pea.l    -$44(a6)
  0003F4  201f                 move.l   (a7)+, d0
  0003F6  4281                 clr.l    d1
  0003F8  243c0000a004         move.l   #$a004, d2
  0003FE  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000402  48c0                 ext.l    d0
  000404  2d40fff0             move.l   d0, -$10(a6)
  000408  2e2efff0             move.l   -$10(a6), d7
  00040C  67000006             beq.w    loc_0414
  000410  7024                 moveq    #$24, d0
  000412  609a                 bra.b    loc_03AE

loc_0414:
  000414  302effe6             move.w   -$1a(a6), d0
  000418  48c0                 ext.l    d0
  00041A  2d40ffec             move.l   d0, -$14(a6)
  00041E  206efff4             movea.l  -$c(a6), a0
  000422  7014                 moveq    #$14, d0
  000424  a024                 _SetHandleSize                           ; trap $A024
  000426  206efff4             movea.l  -$c(a6), a0
  00042A  2050                 movea.l  (a0), a0
  00042C  20bc00000014         move.l   #$14, (a0)
  000432  206efff4             movea.l  -$c(a6), a0
  000436  2050                 movea.l  (a0), a0
  000438  117c0001000d         move.b   #$1, $d(a0)
  00043E  206efff4             movea.l  -$c(a6), a0
  000442  2050                 movea.l  (a0), a0
  000444  42a80010             clr.l    $10(a0)
  000448  2d6effb8ffb4         move.l   -$48(a6), -$4c(a6)

loc_044E:
  00044E  53aeffec             subq.l   #$1, -$14(a6)
  000452  202effec             move.l   -$14(a6), d0
  000456  5280                 addq.l   #$1, d0
  000458  4a80                 tst.l    d0
  00045A  670000b6             beq.w    loc_0512
  00045E  5aaeffb4             addq.l   #$5, -$4c(a6)
  000462  206effb4             movea.l  -$4c(a6), a0
  000466  1410                 move.b   (a0), d2
  000468  4882                 ext.w    d2
  00046A  48c2                 ext.l    d2
  00046C  206effb4             movea.l  -$4c(a6), a0
  000470  202efff4             move.l   -$c(a6), d0
  000474  5288                 addq.l   #$1, a0
  000476  2208                 move.l   a0, d1
  000478  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00047C  206effb4             movea.l  -$4c(a6), a0
  000480  1010                 move.b   (a0), d0
  000482  5200                 addq.b   #$1, d0
  000484  024000ff             andi.w   #$ff, d0
  000488  02800000ffff         andi.l   #$ffff, d0
  00048E  d1aeffb4             add.l    d0, -$4c(a6)
  000492  206effb4             movea.l  -$4c(a6), a0
  000496  1010                 move.b   (a0), d0
  000498  5200                 addq.b   #$1, d0
  00049A  024000ff             andi.w   #$ff, d0
  00049E  02800000ffff         andi.l   #$ffff, d0
  0004A4  d1aeffb4             add.l    d0, -$4c(a6)
  0004A8  206effb4             movea.l  -$4c(a6), a0
  0004AC  0c28002a0001         cmpi.b   #$2a, $1(a0)
  0004B2  6700002c             beq.w    loc_04E0
  0004B6  202efff4             move.l   -$c(a6), d0
  0004BA  41fa0096             lea.l    $552(pc), a0
  0004BE  2208                 move.l   a0, d1
  0004C0  7401                 moveq    #$1, d2
  0004C2  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  0004C6  206effb4             movea.l  -$4c(a6), a0
  0004CA  1410                 move.b   (a0), d2
  0004CC  4882                 ext.w    d2
  0004CE  48c2                 ext.l    d2
  0004D0  206effb4             movea.l  -$4c(a6), a0
  0004D4  202efff4             move.l   -$c(a6), d0
  0004D8  5288                 addq.l   #$1, a0
  0004DA  2208                 move.l   a0, d1
  0004DC  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62

loc_04E0:
  0004E0  206effb4             movea.l  -$4c(a6), a0
  0004E4  1010                 move.b   (a0), d0
  0004E6  5200                 addq.b   #$1, d0
  0004E8  024000ff             andi.w   #$ff, d0
  0004EC  02800000ffff         andi.l   #$ffff, d0
  0004F2  d1aeffb4             add.l    d0, -$4c(a6)
  0004F6  2e2effec             move.l   -$14(a6), d7
  0004FA  67000012             beq.w    loc_050E
  0004FE  202efff4             move.l   -$c(a6), d0
  000502  41fa0050             lea.l    $554(pc), a0
  000506  2208                 move.l   a0, d1
  000508  7401                 moveq    #$1, d2
  00050A  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62

loc_050E:
  00050E  6000ff3e             bra.w    loc_044E

loc_0512:
  000512  202efff4             move.l   -$c(a6), d0
  000516  4ead057a             jsr      $57a(a5)                        ; -> CODE 16 JT171
  00051A  2d40fff0             move.l   d0, -$10(a6)
  00051E  206effb8             movea.l  -$48(a6), a0
  000522  a01f                 _DisposePtr                              ; trap $A01F
  000524  202efff0             move.l   -$10(a6), d0
  000528  6000fe84             bra.w    loc_03AE

JT331:
  00052C  4e56ffd0             link.w   a6, #$ffd0
  000530  2d4efffc             move.l   a6, -$4(a6)
  000534  4280                 clr.l    d0
  000536  4e5e                 unlk     a6
  000538  4e75                 rts
  00053A  042e4d505000         subi.b   #$50, $5000(a6)
  000540  042e41545000         subi.b   #$54, $5000(a6)
  000546  013d                 dc.w $013D
  000548  064d                 dc.w $064D
  00054A  6163                 bsr.b    $5af
  00054C  4150                 dc.w $4150
  00054E  4c01                 dc.w $4C01
  000550  3d00                 move.w   d0, -(a6)
  000552  4000                 negx.b   d0
  000554  0d00                 btst.l   d6, d0
