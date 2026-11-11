; CODE 24  (1520 bytes; first jump-table entry at A5+$0940, 3 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT292:
  000000  4e56ff10             link.w   a6, #$ff10
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  2e2dfaea             move.l   -$516(a5), d7
  00000C  6700000e             beq.w    loc_001C
  000010  2f2dfaea             move.l   -$516(a5), -(a7)
  000014  a91f                 _SelectWindow                            ; trap $A91F
  000016  4280                 clr.l    d0

loc_0018:
  000018  4e5e                 unlk     a6
  00001A  4e75                 rts

loc_001C:
  00001C  42a7                 clr.l    -(a7)
  00001E  3f3c0152             move.w   #$152, -(a7)
  000022  a9ba                 _GetString                               ; trap $A9BA
  000024  205f                 movea.l  (a7)+, a0
  000026  2d48ff8a             move.l   a0, -$76(a6)
  00002A  2e2eff8a             move.l   -$76(a6), d7
  00002E  66000006             bne.w    loc_0036
  000032  7003                 moveq    #$3, d0
  000034  60e2                 bra.b    loc_0018

loc_0036:
  000036  206eff8a             movea.l  -$76(a6), a0
  00003A  a029                 _HLock                                   ; trap $A029
  00003C  206eff8a             movea.l  -$76(a6), a0
  000040  2d50ffa6             move.l   (a0), -$5a(a6)
  000044  206eff8a             movea.l  -$76(a6), a0
  000048  2050                 movea.l  (a0), a0
  00004A  1010                 move.b   (a0), d0
  00004C  5200                 addq.b   #$1, d0
  00004E  4880                 ext.w    d0
  000050  48c0                 ext.l    d0
  000052  2d40ff8e             move.l   d0, -$72(a6)
  000056  206eff8a             movea.l  -$76(a6), a0
  00005A  2010                 move.l   (a0), d0
  00005C  d1aeff8e             add.l    d0, -$72(a6)
  000060  202eff8e             move.l   -$72(a6), d0
  000064  028000000001         andi.l   #$1, d0
  00006A  d1aeff8e             add.l    d0, -$72(a6)
  00006E  206eff8e             movea.l  -$72(a6), a0
  000072  3d50ffaa             move.w   (a0), -$56(a6)
  000076  422effae             clr.b    -$52(a6)
  00007A  426effb0             clr.w    -$50(a6)
  00007E  302ded8a             move.w   -$1276(a5), d0
  000082  02400800             andi.w   #$800, d0
  000086  4a40                 tst.w    d0
  000088  67000012             beq.w    loc_009C
  00008C  026df7ffed8a         andi.w   #$f7ff, -$1276(a5)
  000092  3d7c0001ff92         move.w   #$1, -$6e(a6)
  000098  4efa0018             jmp      loc_00B2(pc)

loc_009C:
  00009C  486eff94             pea.l    -$6c(a6)
  0000A0  201f                 move.l   (a7)+, d0
  0000A2  4281                 clr.l    d1
  0000A4  243c0000a00c         move.l   #$a00c, d2
  0000AA  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0000AE  3d40ff92             move.w   d0, -$6e(a6)

loc_00B2:
  0000B2  3e2eff92             move.w   -$6e(a6), d7
  0000B6  670000de             beq.w    loc_0196
  0000BA  3d7c0050ff3c         move.w   #$50, -$c4(a6)
  0000C0  3d7c0050ff3e         move.w   #$50, -$c2(a6)
  0000C6  2d7c54455854ff8e     move.l   #$54455854, -$72(a6)
  0000CE  42a7                 clr.l    -(a7)
  0000D0  3f3c0157             move.w   #$157, -(a7)
  0000D4  42a7                 clr.l    -(a7)
  0000D6  2f3cffffffff         move.l   #$ffffffff, -(a7)
  0000DC  a97c                 _GetNewDialog                            ; trap $A97C
  0000DE  205f                 movea.l  (a7)+, a0
  0000E0  2d48ff38             move.l   a0, -$c8(a6)
  0000E4  2f2eff38             move.l   -$c8(a6), -(a7)
  0000E8  a981                 _DrawDialog                              ; trap $A981
  0000EA  486eff3c             pea.l    -$c4(a6)
  0000EE  201f                 move.l   (a7)+, d0
  0000F0  4281                 clr.l    d1
  0000F2  4282                 clr.l    d2
  0000F4  7601                 moveq    #$1, d3
  0000F6  486eff8e             pea.l    -$72(a6)
  0000FA  281f                 move.l   (a7)+, d4
  0000FC  4285                 clr.l    d5
  0000FE  486eff40             pea.l    -$c0(a6)
  000102  2c1f                 move.l   (a7)+, d6
  000104  4ead0342             jsr      $342(a5)                        ; -> CODE 9 SFGetFile (JT100)
  000108  2f2eff38             move.l   -$c8(a6), -(a7)
  00010C  a983                 _DisposeDialog                           ; trap $A983
  00010E  1e2eff40             move.b   -$c0(a6), d7
  000112  66000008             bne.w    loc_011C
  000116  4280                 clr.l    d0
  000118  6000fefe             bra.w    loc_0018

loc_011C:
  00011C  41eeff4a             lea.l    -$b6(a6), a0
  000120  2d48ffa6             move.l   a0, -$5a(a6)
  000124  3d6eff46ffaa         move.w   -$ba(a6), -$56(a6)
  00012A  102eff4a             move.b   -$b6(a6), d0
  00012E  02000001             andi.b   #$1, d0
  000132  4a00                 tst.b    d0
  000134  6706                 beq.b    loc_013C
  000136  103c0003             move.b   #$3, d0
  00013A  6004                 bra.b    loc_0140

loc_013C:
  00013C  103c0004             move.b   #$4, d0

loc_0140:
  000140  122eff4a             move.b   -$b6(a6), d1
  000144  d200                 add.b    d0, d1
  000146  4881                 ext.w    d1
  000148  48c1                 ext.l    d1
  00014A  2d41ff8e             move.l   d1, -$72(a6)
  00014E  206eff8a             movea.l  -$76(a6), a0
  000152  a02a                 _HUnlock                                 ; trap $A02A
  000154  206eff8a             movea.l  -$76(a6), a0
  000158  202eff8e             move.l   -$72(a6), d0
  00015C  a024                 _SetHandleSize                           ; trap $A024
  00015E  206eff8a             movea.l  -$76(a6), a0
  000162  a029                 _HLock                                   ; trap $A029
  000164  41eeff4a             lea.l    -$b6(a6), a0
  000168  226eff8a             movea.l  -$76(a6), a1
  00016C  2251                 movea.l  (a1), a1
  00016E  202eff8e             move.l   -$72(a6), d0
  000172  a02e                 _BlockMove                               ; trap $A02E
  000174  206eff8a             movea.l  -$76(a6), a0
  000178  202eff8e             move.l   -$72(a6), d0
  00017C  5580                 subq.l   #$2, d0
  00017E  2050                 movea.l  (a0), a0
  000180  d1c0                 adda.l   d0, a0
  000182  30aeff46             move.w   -$ba(a6), (a0)
  000186  2f2eff8a             move.l   -$76(a6), -(a7)
  00018A  a9aa                 _ChangedResource                         ; trap $A9AA
  00018C  2f2eff8a             move.l   -$76(a6), -(a7)
  000190  a9b0                 _WriteResource                           ; trap $A9B0
  000192  6000fea2             bra.w    loc_0036

loc_0196:
  000196  206eff8a             movea.l  -$76(a6), a0
  00019A  a02a                 _HUnlock                                 ; trap $A02A
  00019C  2d6effcaff8e         move.l   -$36(a6), -$72(a6)
  0001A2  0cae00007d00ff8e     cmpi.l   #$7d00, -$72(a6)
  0001AA  6f00000a             ble.w    loc_01B6
  0001AE  2d7c00007d00ff8e     move.l   #$7d00, -$72(a6)

loc_01B6:
  0001B6  202eff8e             move.l   -$72(a6), d0
  0001BA  a122                 _NewHandle                               ; trap $A122
  0001BC  2d48ff8a             move.l   a0, -$76(a6)
  0001C0  2e2eff8a             move.l   -$76(a6), d7
  0001C4  66000008             bne.w    loc_01CE
  0001C8  7003                 moveq    #$3, d0
  0001CA  6000fe4c             bra.w    loc_0018

loc_01CE:
  0001CE  1d7c0001ffaf         move.b   #$1, -$51(a6)
  0001D4  42aeffb0             clr.l    -$50(a6)
  0001D8  486eff94             pea.l    -$6c(a6)
  0001DC  201f                 move.l   (a7)+, d0
  0001DE  4281                 clr.l    d1
  0001E0  243c0000a000         move.l   #$a000, d2
  0001E6  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  0001EA  3d40ff92             move.w   d0, -$6e(a6)
  0001EE  3e2eff92             move.w   -$6e(a6), d7
  0001F2  6700000c             beq.w    loc_0200
  0001F6  302eff92             move.w   -$6e(a6), d0
  0001FA  48c0                 ext.l    d0
  0001FC  6000fe1a             bra.w    loc_0018

loc_0200:
  000200  3d7c0001ffc0         move.w   #$1, -$40(a6)
  000206  42aeffc2             clr.l    -$3e(a6)
  00020A  486eff94             pea.l    -$6c(a6)
  00020E  201f                 move.l   (a7)+, d0
  000210  4281                 clr.l    d1
  000212  243c0000a044         move.l   #$a044, d2
  000218  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  00021C  3d40ff92             move.w   d0, -$6e(a6)
  000220  3e2eff92             move.w   -$6e(a6), d7
  000224  67000006             beq.w    loc_022C
  000228  4efa015a             jmp      loc_0384(pc)

loc_022C:
  00022C  42a7                 clr.l    -(a7)
  00022E  3f3c0147             move.w   #$147, -(a7)
  000232  42a7                 clr.l    -(a7)
  000234  2f3cffffffff         move.l   #$ffffffff, -(a7)
  00023A  a9bd                 _GetNewWindow                            ; trap $A9BD
  00023C  205f                 movea.l  (a7)+, a0
  00023E  2b48faea             move.l   a0, -$516(a5)
  000242  206dfaea             movea.l  -$516(a5), a0
  000246  317c0083006c         move.w   #$83, $6c(a0)
  00024C  2f2dfaea             move.l   -$516(a5), -(a7)
  000250  a873                 _SetPort                                 ; trap $A873
  000252  3f3c00f2             move.w   #$f2, -(a7)
  000256  a887                 _TextFont                                ; trap $A887
  000258  206dfaea             movea.l  -$516(a5), a0
  00025C  2d680010ffec         move.l   $10(a0), -$14(a6)
  000262  2d680014fff0         move.l   $14(a0), -$10(a6)
  000268  302efff2             move.w   -$e(a6), d0
  00026C  0440000f             subi.w   #$f, d0
  000270  3d40ffee             move.w   d0, -$12(a6)
  000274  526efff2             addq.w   #$1, -$e(a6)
  000278  046e000efff0         subi.w   #$e, -$10(a6)
  00027E  536effec             subq.w   #$1, -$14(a6)
  000282  42a7                 clr.l    -(a7)
  000284  2f2dfaea             move.l   -$516(a5), -(a7)
  000288  486effec             pea.l    -$14(a6)
  00028C  487a0360             pea.l    $5ee(pc)
  000290  1f3cffff             move.b   #$ff, -(a7)
  000294  4267                 clr.w    -(a7)
  000296  4267                 clr.w    -(a7)
  000298  3f3c0240             move.w   #$240, -(a7)
  00029C  3f3c0010             move.w   #$10, -(a7)
  0002A0  42a7                 clr.l    -(a7)
  0002A2  a954                 _NewControl                              ; trap $A954
  0002A4  205f                 movea.l  (a7)+, a0
  0002A6  2b48faee             move.l   a0, -$512(a5)
  0002AA  206dfaea             movea.l  -$516(a5), a0
  0002AE  2d680010ffec         move.l   $10(a0), -$14(a6)
  0002B4  2d680014fff0         move.l   $14(a0), -$10(a6)
  0002BA  046e0010fff2         subi.w   #$10, -$e(a6)
  0002C0  046e0010fff0         subi.w   #$10, -$10(a6)
  0002C6  2d6effecffe4         move.l   -$14(a6), -$1c(a6)
  0002CC  2d6efff0ffe8         move.l   -$10(a6), -$18(a6)
  0002D2  586effe6             addq.w   #$4, -$1a(a6)
  0002D6  42a7                 clr.l    -(a7)
  0002D8  486effe4             pea.l    -$1c(a6)
  0002DC  486effec             pea.l    -$14(a6)
  0002E0  a9d2                 _TENew                                   ; trap $A9D2
  0002E2  205f                 movea.l  (a7)+, a0
  0002E4  2b48faf2             move.l   a0, -$50e(a5)
  0002E8  206dfaf2             movea.l  -$50e(a5), a0
  0002EC  2050                 movea.l  (a0), a0
  0002EE  317cffff0048         move.w   #$ffff, $48(a0)
  0002F4  206eff8a             movea.l  -$76(a6), a0
  0002F8  a029                 _HLock                                   ; trap $A029
  0002FA  206eff8a             movea.l  -$76(a6), a0
  0002FE  2d50ffb4             move.l   (a0), -$4c(a6)
  000302  2d6eff8effb8         move.l   -$72(a6), -$48(a6)
  000308  486eff94             pea.l    -$6c(a6)
  00030C  201f                 move.l   (a7)+, d0
  00030E  4281                 clr.l    d1
  000310  243c0000a002         move.l   #$a002, d2
  000316  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  00031A  3d40ff92             move.w   d0, -$6e(a6)
  00031E  206eff8a             movea.l  -$76(a6), a0
  000322  a02a                 _HUnlock                                 ; trap $A02A
  000324  3e2eff92             move.w   -$6e(a6), d7
  000328  67000006             beq.w    loc_0330
  00032C  4efa0056             jmp      loc_0384(pc)

loc_0330:
  000330  206dfaf2             movea.l  -$50e(a5), a0
  000334  2050                 movea.l  (a0), a0
  000336  2068003e             movea.l  $3e(a0), a0
  00033A  a023                 _DisposeHandle                           ; trap $A023
  00033C  206dfaf2             movea.l  -$50e(a5), a0
  000340  2050                 movea.l  (a0), a0
  000342  216eff8a003e         move.l   -$76(a6), $3e(a0)
  000348  206dfaf2             movea.l  -$50e(a5), a0
  00034C  2050                 movea.l  (a0), a0
  00034E  316eff90003c         move.w   -$70(a6), $3c(a0)
  000354  2f2dfaf2             move.l   -$50e(a5), -(a7)
  000358  a9d0                 _TECalText                               ; trap $A9D0
  00035A  206dfaf2             movea.l  -$50e(a5), a0
  00035E  2050                 movea.l  (a0), a0
  000360  226dfaf2             movea.l  -$50e(a5), a1
  000364  2251                 movea.l  (a1), a1
  000366  3029005e             move.w   $5e(a1), d0
  00036A  5340                 subq.w   #$1, d0
  00036C  32280018             move.w   $18(a0), d1
  000370  c3c0                 muls.w   d0, d1
  000372  2d41ff8e             move.l   d1, -$72(a6)
  000376  2f2dfaee             move.l   -$512(a5), -(a7)
  00037A  3f2eff90             move.w   -$70(a6), -(a7)
  00037E  a965                 _SetControlMaximum                       ; trap $A965
  000380  426eff92             clr.w    -$6e(a6)

loc_0384:
  000384  486eff94             pea.l    -$6c(a6)
  000388  201f                 move.l   (a7)+, d0
  00038A  4281                 clr.l    d1
  00038C  243c0000a001         move.l   #$a001, d2
  000392  4ead0072             jsr      $72(a5)                         ; -> CODE 1 pbCall (JT10)
  000396  302eff92             move.w   -$6e(a6), d0
  00039A  48c0                 ext.l    d0
  00039C  6000fc7a             bra.w    loc_0018

JT293:
  0003A0  4e56ffd0             link.w   a6, #$ffd0
  0003A4  2d4efffc             move.l   a6, -$4(a6)
  0003A8  2f2dfaee             move.l   -$512(a5), -(a7)
  0003AC  a955                 _DisposeControl                          ; trap $A955
  0003AE  2f2dfaf2             move.l   -$50e(a5), -(a7)
  0003B2  a9cd                 _TEDispose                               ; trap $A9CD
  0003B4  2f2dfaea             move.l   -$516(a5), -(a7)
  0003B8  a914                 _DisposeWindow                           ; trap $A914
  0003BA  42adfaea             clr.l    -$516(a5)
  0003BE  4e5e                 unlk     a6
  0003C0  4e75                 rts

JT294:
  0003C2  4e56ffb8             link.w   a6, #$ffb8
  0003C6  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0003CC  2e2dfaf6             move.l   -$50a(a5), d7
  0003D0  6600000e             bne.w    loc_03E0
  0003D4  4280                 clr.l    d0
  0003D6  a122                 _NewHandle                               ; trap $A122
  0003D8  2b48faf6             move.l   a0, -$50a(a5)
  0003DC  42adfafa             clr.l    -$506(a5)

loc_03E0:
  0003E0  2d6dfafaffe0         move.l   -$506(a5), -$20(a6)
  0003E6  102efff7             move.b   -$9(a6), d0
  0003EA  024000ff             andi.w   #$ff, d0
  0003EE  41edfdb2             lea.l    -$24e(a5), a0
  0003F2  02800000ffff         andi.l   #$ffff, d0
  0003F8  d1c0                 adda.l   d0, a0
  0003FA  1d50fff7             move.b   (a0), -$9(a6)
  0003FE  102efff7             move.b   -$9(a6), d0
  000402  4efa0056             jmp      loc_045A(pc)

loc_0406:
  000406  206dfaf6             movea.l  -$50a(a5), a0
  00040A  4280                 clr.l    d0
  00040C  a024                 _SetHandleSize                           ; trap $A024
  00040E  4efa005e             jmp      loc_046E(pc)

loc_0412:
  000412  4efa005a             jmp      loc_046E(pc)

loc_0416:
  000416  206dfaf6             movea.l  -$50a(a5), a0
  00041A  a025                 _GetHandleSize                           ; trap $A025
  00041C  2d40ffe8             move.l   d0, -$18(a6)
  000420  4a80                 tst.l    d0
  000422  6700000e             beq.w    loc_0432
  000426  206dfaf6             movea.l  -$50a(a5), a0
  00042A  202effe8             move.l   -$18(a6), d0
  00042E  5380                 subq.l   #$1, d0
  000430  a024                 _SetHandleSize                           ; trap $A024

loc_0432:
  000432  42aeffe0             clr.l    -$20(a6)
  000436  4efa0036             jmp      loc_046E(pc)

loc_043A:
  00043A  206dfaf6             movea.l  -$50a(a5), a0
  00043E  4280                 clr.l    d0
  000440  a024                 _SetHandleSize                           ; trap $A024
  000442  41eefff7             lea.l    -$9(a6), a0
  000446  226dfaf6             movea.l  -$50a(a5), a1
  00044A  7001                 moveq    #$1, d0
  00044C  a9ef                 _PtrAndHand                              ; trap $A9EF
  00044E  42aeffe0             clr.l    -$20(a6)
  000452  4efa001a             jmp      loc_046E(pc)
  000456  4efa0016             jmp      loc_046E(pc)

loc_045A:
  00045A  0c000003             cmpi.b   #$3, d0
  00045E  67b2                 beq.b    loc_0412
  000460  0c000008             cmpi.b   #$8, d0
  000464  67b0                 beq.b    loc_0416
  000466  0c00000d             cmpi.b   #$d, d0
  00046A  679a                 beq.b    loc_0406
  00046C  60cc                 bra.b    loc_043A

loc_046E:
  00046E  2f2dfaea             move.l   -$516(a5), -(a7)
  000472  a873                 _SetPort                                 ; trap $A873
  000474  206dfaea             movea.l  -$516(a5), a0
  000478  2d680010ffec         move.l   $10(a0), -$14(a6)
  00047E  2d680014fff0         move.l   $14(a0), -$10(a6)
  000484  302efff0             move.w   -$10(a6), d0
  000488  0440000e             subi.w   #$e, d0
  00048C  3d40ffec             move.w   d0, -$14(a6)
  000490  046e0010fff2         subi.w   #$10, -$e(a6)
  000496  486effec             pea.l    -$14(a6)
  00049A  a928                 _InvalRect                               ; trap $A928
  00049C  206dfaf6             movea.l  -$50a(a5), a0
  0004A0  a025                 _GetHandleSize                           ; trap $A025
  0004A2  2d40ffe8             move.l   d0, -$18(a6)
  0004A6  2e2effe8             move.l   -$18(a6), d7
  0004AA  66000008             bne.w    loc_04B4
  0004AE  4280                 clr.l    d0

loc_04B0:
  0004B0  4e5e                 unlk     a6
  0004B2  4e75                 rts

loc_04B4:
  0004B4  206dfaf2             movea.l  -$50e(a5), a0
  0004B8  a029                 _HLock                                   ; trap $A029
  0004BA  206dfaf2             movea.l  -$50e(a5), a0
  0004BE  2050                 movea.l  (a0), a0
  0004C0  2068003e             movea.l  $3e(a0), a0
  0004C4  a029                 _HLock                                   ; trap $A029
  0004C6  206dfaf6             movea.l  -$50a(a5), a0
  0004CA  a029                 _HLock                                   ; trap $A029
  0004CC  206dfaf2             movea.l  -$50e(a5), a0
  0004D0  2050                 movea.l  (a0), a0
  0004D2  3028005e             move.w   $5e(a0), d0
  0004D6  48c0                 ext.l    d0
  0004D8  2d40ffe4             move.l   d0, -$1c(a6)
  0004DC  42aeffe0             clr.l    -$20(a6)

loc_04E0:
  0004E0  202effe0             move.l   -$20(a6), d0
  0004E4  b0aeffe4             cmp.l    -$1c(a6), d0
  0004E8  6c000038             bge.w    loc_0522
  0004EC  206dfaf6             movea.l  -$50a(a5), a0
  0004F0  2050                 movea.l  (a0), a0
  0004F2  226dfaf2             movea.l  -$50e(a5), a1
  0004F6  2251                 movea.l  (a1), a1
  0004F8  2269003e             movea.l  $3e(a1), a1
  0004FC  246dfaf2             movea.l  -$50e(a5), a2
  000500  2452                 movea.l  (a2), a2
  000502  202effe0             move.l   -$20(a6), d0
  000506  e388                 lsl.l    #$1, d0
  000508  d5c0                 adda.l   d0, a2
  00050A  2251                 movea.l  (a1), a1
  00050C  d2ea0060             adda.w   $60(a2), a1
  000510  1010                 move.b   (a0), d0
  000512  b011                 cmp.b    (a1), d0
  000514  66000006             bne.w    loc_051C
  000518  4efa0008             jmp      loc_0522(pc)

loc_051C:
  00051C  52aeffe0             addq.l   #$1, -$20(a6)
  000520  60be                 bra.b    loc_04E0

loc_0522:
  000522  206dfaf2             movea.l  -$50e(a5), a0
  000526  a02a                 _HUnlock                                 ; trap $A02A
  000528  206dfaf2             movea.l  -$50e(a5), a0
  00052C  2050                 movea.l  (a0), a0
  00052E  2068003e             movea.l  $3e(a0), a0
  000532  a02a                 _HUnlock                                 ; trap $A02A
  000534  206dfaf6             movea.l  -$50a(a5), a0
  000538  a02a                 _HUnlock                                 ; trap $A02A
  00053A  202effe4             move.l   -$1c(a6), d0
  00053E  b0aeffe0             cmp.l    -$20(a6), d0
  000542  6600000c             bne.w    loc_0550
  000546  3f3c0001             move.w   #$1, -(a7)
  00054A  a9c8                 _SysBeep                                 ; trap $A9C8
  00054C  42aeffe0             clr.l    -$20(a6)

loc_0550:
  000550  206dfaf2             movea.l  -$50e(a5), a0
  000554  2050                 movea.l  (a0), a0
  000556  30280018             move.w   $18(a0), d0
  00055A  48c0                 ext.l    d0
  00055C  222effe0             move.l   -$20(a6), d1
  000560  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000564  2d41ffe8             move.l   d1, -$18(a6)
  000568  4267                 clr.w    -(a7)
  00056A  2f2dfaee             move.l   -$512(a5), -(a7)
  00056E  a960                 _GetControlValue                         ; trap $A960
  000570  301f                 move.w   (a7)+, d0
  000572  48c0                 ext.l    d0
  000574  2d40ffe0             move.l   d0, -$20(a6)
  000578  202effe0             move.l   -$20(a6), d0
  00057C  90aeffe8             sub.l    -$18(a6), d0
  000580  2d40ffe4             move.l   d0, -$1c(a6)
  000584  4a80                 tst.l    d0
  000586  6700001e             beq.w    loc_05A6
  00058A  4267                 clr.w    -(a7)
  00058C  3f2effe6             move.w   -$1a(a6), -(a7)
  000590  2f2dfaf2             move.l   -$50e(a5), -(a7)
  000594  a9dd                 _TEScroll                                ; trap $A9DD
  000596  2f2dfaf2             move.l   -$50e(a5), -(a7)
  00059A  a9d0                 _TECalText                               ; trap $A9D0
  00059C  2f2dfaee             move.l   -$512(a5), -(a7)
  0005A0  3f2effea             move.w   -$16(a6), -(a7)
  0005A4  a963                 _SetControlValue                         ; trap $A963

loc_05A6:
  0005A6  70ff                 moveq    #$ff, d0
  0005A8  6000ff06             bra.w    loc_04B0
  0005AC  4e56ffc4             link.w   a6, #$ffc4
  0005B0  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)

loc_05B6:
  0005B6  53aefff4             subq.l   #$1, -$c(a6)
  0005BA  202efff4             move.l   -$c(a6), d0
  0005BE  5280                 addq.l   #$1, d0
  0005C0  4a80                 tst.l    d0
  0005C2  67000026             beq.w    loc_05EA
  0005C6  52aeffec             addq.l   #$1, -$14(a6)
  0005CA  206effec             movea.l  -$14(a6), a0
  0005CE  52aefff0             addq.l   #$1, -$10(a6)
  0005D2  226efff0             movea.l  -$10(a6), a1
  0005D6  1028ffff             move.b   -$1(a0), d0
  0005DA  b029ffff             cmp.b    -$1(a1), d0
  0005DE  67000008             beq.w    loc_05E8
  0005E2  4280                 clr.l    d0

loc_05E4:
  0005E4  4e5e                 unlk     a6
  0005E6  4e75                 rts

loc_05E8:
  0005E8  60cc                 bra.b    loc_05B6

loc_05EA:
  0005EA  70ff                 moveq    #$ff, d0
  0005EC  60f6                 bra.b    loc_05E4
  0005EE  0000                 ori.b    #$aa, d0
