; CODE 10  (976 bytes; first jump-table entry at A5+$0430, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT130:
  000000  4e56ff72             link.w   a6, #$ff72
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  3e38028e             move.w   $28e.w, d7
  00000C  6f000008             ble.w    loc_0016
  000010  a063                 _MaxApplZone                             ; trap $A063
  000012  4efa000a             jmp      loc_001E(pc)

loc_0016:
  000016  203c7fffffff         move.l   #$7fffffff, d0
  00001C  a122                 _NewHandle                               ; trap $A122

loc_001E:
  00001E  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  000022  a930                 _InitMenus                               ; trap $A930
  000024  a9cc                 _TEInit                                  ; trap $A9CC
  000026  486d006a             pea.l    $6a(a5)
  00002A  a97b                 _InitDialogs                             ; trap $A97B
  00002C  4ead01da             jsr      $1da(a5)                        ; -> CODE 4 JT55
  000030  42a7                 clr.l    -(a7)
  000032  a9f9                 _InfoScrap                               ; trap $A9F9
  000034  205f                 movea.l  (a7)+, a0
  000036  2b48ee20             move.l   a0, -$11e0(a5)
  00003A  206dee20             movea.l  -$11e0(a5), a0
  00003E  0c90000000fa         cmpi.l   #$fa, (a0)
  000044  6f000008             ble.w    loc_004E
  000048  42a7                 clr.l    -(a7)
  00004A  a9fa                 _UnloadScrap                             ; trap $A9FA
  00004C  201f                 move.l   (a7)+, d0

loc_004E:
  00004E  426dee2a             clr.w    -$11d6(a5)
  000052  4280                 clr.l    d0
  000054  a122                 _NewHandle                               ; trap $A122
  000056  2b48ee26             move.l   a0, -$11da(a5)
  00005A  4267                 clr.w    -(a7)
  00005C  a9e5                 _InitPack                                ; trap $A9E5
  00005E  4267                 clr.w    -(a7)
  000060  487a0362             pea.l    $3c4(pc)
  000064  a997                 _OpenResFile                             ; trap $A997
  000066  301f                 move.w   (a7)+, d0
  000068  0c40ffff             cmpi.w   #$ffff, d0
  00006C  6700000a             beq.w    loc_0078
  000070  426ded7a             clr.w    -$1286(a5)
  000074  4efa0008             jmp      loc_007E(pc)

loc_0078:
  000078  3b7cffffed7a         move.w   #$ffff, -$1286(a5)

loc_007E:
  00007E  42a7                 clr.l    -(a7)
  000080  3f3c013d             move.w   #$13d, -(a7)
  000084  a9bf                 _GetMenu                                 ; trap $A9BF
  000086  205f                 movea.l  (a7)+, a0
  000088  2b48ee06             move.l   a0, -$11fa(a5)
  00008C  2f2dee06             move.l   -$11fa(a5), -(a7)
  000090  4267                 clr.w    -(a7)
  000092  a935                 _InsertMenu                              ; trap $A935
  000094  42a7                 clr.l    -(a7)
  000096  3f3c013e             move.w   #$13e, -(a7)
  00009A  a9bf                 _GetMenu                                 ; trap $A9BF
  00009C  205f                 movea.l  (a7)+, a0
  00009E  2b48ee0a             move.l   a0, -$11f6(a5)
  0000A2  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000A6  4267                 clr.w    -(a7)
  0000A8  a935                 _InsertMenu                              ; trap $A935
  0000AA  42a7                 clr.l    -(a7)
  0000AC  3f3c013f             move.w   #$13f, -(a7)
  0000B0  a9bf                 _GetMenu                                 ; trap $A9BF
  0000B2  205f                 movea.l  (a7)+, a0
  0000B4  2b48ee0e             move.l   a0, -$11f2(a5)
  0000B8  2f2dee0e             move.l   -$11f2(a5), -(a7)
  0000BC  4267                 clr.w    -(a7)
  0000BE  a935                 _InsertMenu                              ; trap $A935
  0000C0  42a7                 clr.l    -(a7)
  0000C2  3f3c0140             move.w   #$140, -(a7)
  0000C6  a9bf                 _GetMenu                                 ; trap $A9BF
  0000C8  205f                 movea.l  (a7)+, a0
  0000CA  2b48ee12             move.l   a0, -$11ee(a5)
  0000CE  2f2dee12             move.l   -$11ee(a5), -(a7)
  0000D2  4267                 clr.w    -(a7)
  0000D4  a935                 _InsertMenu                              ; trap $A935
  0000D6  3e2ded7a             move.w   -$1286(a5), d7
  0000DA  67000016             beq.w    loc_00F2
  0000DE  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000E2  3f3c0004             move.w   #$4, -(a7)
  0000E6  a93a                 _DisableItem                             ; trap $A93A
  0000E8  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000EC  3f3c0005             move.w   #$5, -(a7)
  0000F0  a93a                 _DisableItem                             ; trap $A93A

loc_00F2:
  0000F2  2f2dee06             move.l   -$11fa(a5), -(a7)
  0000F6  2f3c44525652         move.l   #$44525652, -(a7)
  0000FC  a94d                 _AppendResMenu                           ; trap $A94D
  0000FE  a937                 _DrawMenuBar                             ; trap $A937
  000100  7078                 moveq    #$78, d0
  000102  a122                 _NewHandle                               ; trap $A122
  000104  2b48edd2             move.l   a0, -$122e(a5)
  000108  08ed0002edec         bset.b   #$2, -$1214(a5)
  00010E  08ed0006edec         bset.b   #$6, -$1214(a5)
  000114  08ed0005edec         bset.b   #$5, -$1214(a5)
  00011A  08ed0004edec         bset.b   #$4, -$1214(a5)
  000120  08ed0007edec         bset.b   #$7, -$1214(a5)
  000126  08ad0003edec         bclr.b   #$3, -$1214(a5)
  00012C  42a7                 clr.l    -(a7)
  00012E  3f3c0150             move.w   #$150, -(a7)
  000132  a9ba                 _GetString                               ; trap $A9BA
  000134  205f                 movea.l  (a7)+, a0
  000136  2b48ede8             move.l   a0, -$1218(a5)
  00013A  2f2dede8             move.l   -$1218(a5), -(a7)
  00013E  a992                 _DetachResource                          ; trap $A992
  000140  42adedd6             clr.l    -$122a(a5)
  000144  42a7                 clr.l    -(a7)
  000146  3f3c0141             move.w   #$141, -(a7)
  00014A  a9ba                 _GetString                               ; trap $A9BA
  00014C  205f                 movea.l  (a7)+, a0
  00014E  2d48fff4             move.l   a0, -$c(a6)
  000152  206efff4             movea.l  -$c(a6), a0
  000156  a029                 _HLock                                   ; trap $A029
  000158  2f2dee0e             move.l   -$11f2(a5), -(a7)
  00015C  3f3c0008             move.w   #$8, -(a7)
  000160  206efff4             movea.l  -$c(a6), a0
  000164  2f10                 move.l   (a0), -(a7)
  000166  a947                 _SetMenuItemText                         ; trap $A947
  000168  206efff4             movea.l  -$c(a6), a0
  00016C  a02a                 _HUnlock                                 ; trap $A02A
  00016E  2f2efff4             move.l   -$c(a6), -(a7)
  000172  a9a3                 _ReleaseResource                         ; trap $A9A3
  000174  42a7                 clr.l    -(a7)
  000176  3f3c0148             move.w   #$148, -(a7)
  00017A  a9ba                 _GetString                               ; trap $A9BA
  00017C  205f                 movea.l  (a7)+, a0
  00017E  2d48fff4             move.l   a0, -$c(a6)
  000182  206efff4             movea.l  -$c(a6), a0
  000186  a029                 _HLock                                   ; trap $A029
  000188  2f2dee12             move.l   -$11ee(a5), -(a7)
  00018C  3f3c0001             move.w   #$1, -(a7)
  000190  206efff4             movea.l  -$c(a6), a0
  000194  2f10                 move.l   (a0), -(a7)
  000196  a947                 _SetMenuItemText                         ; trap $A947
  000198  206efff4             movea.l  -$c(a6), a0
  00019C  a02a                 _HUnlock                                 ; trap $A02A
  00019E  2f2efff4             move.l   -$c(a6), -(a7)
  0001A2  a9a3                 _ReleaseResource                         ; trap $A9A3
  0001A4  206dfefc             movea.l  -$104(a5), a0
  0001A8  2b680056edee         move.l   $56(a0), -$1212(a5)
  0001AE  2b68005aedf2         move.l   $5a(a0), -$120e(a5)
  0001B4  2b6dedeeedf6         move.l   -$1212(a5), -$120a(a5)
  0001BA  2b6dedf2edfa         move.l   -$120e(a5), -$1206(a5)
  0001C0  066d0026edf6         addi.w   #$26, -$120a(a5)
  0001C6  3b7c0048edfe         move.w   #$48, -$1202(a5)
  0001CC  3b7c0090ee00         move.w   #$90, -$1200(a5)
  0001D2  302dedfc             move.w   -$1204(a5), d0
  0001D6  064001b0             addi.w   #$1b0, d0
  0001DA  3b40ee04             move.w   d0, -$11fc(a5)
  0001DE  3b6dedfaee02         move.w   -$1206(a5), -$11fe(a5)
  0001E4  42aefff0             clr.l    -$10(a6)

loc_01E8:
  0001E8  0cae00000004fff0     cmpi.l   #$4, -$10(a6)
  0001F0  6c00001e             bge.w    loc_0210
  0001F4  41edf130             lea.l    -$ed0(a5), a0
  0001F8  202efff0             move.l   -$10(a6), d0
  0001FC  223c0000019a         move.l   #$19a, d1
  000202  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000206  d1c1                 adda.l   d1, a0
  000208  4290                 clr.l    (a0)
  00020A  52aefff0             addq.l   #$1, -$10(a6)
  00020E  60d8                 bra.b    loc_01E8

loc_0210:
  000210  42aefff0             clr.l    -$10(a6)

loc_0214:
  000214  0cae00000004fff0     cmpi.l   #$4, -$10(a6)
  00021C  6c000020             bge.w    loc_023E
  000220  41edf79e             lea.l    -$862(a5), a0
  000224  202efff0             move.l   -$10(a6), d0
  000228  223c000000d2         move.l   #$d2, d1
  00022E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000232  d1c1                 adda.l   d1, a0
  000234  42a80014             clr.l    $14(a0)
  000238  52aefff0             addq.l   #$1, -$10(a6)
  00023C  60d6                 bra.b    loc_0214

loc_023E:
  00023E  42aded92             clr.l    -$126e(a5)
  000242  20780aec             movea.l  $aec.w, a0
  000246  a029                 _HLock                                   ; trap $A029
  000248  20780aec             movea.l  $aec.w, a0
  00024C  2050                 movea.l  (a0), a0
  00024E  5888                 addq.l   #$4, a0
  000250  2d48ffe4             move.l   a0, -$1c(a6)
  000254  42aeffe8             clr.l    -$18(a6)
  000258  20780aec             movea.l  $aec.w, a0
  00025C  2050                 movea.l  (a0), a0
  00025E  30280002             move.w   $2(a0), d0
  000262  48c0                 ext.l    d0
  000264  2d40ffec             move.l   d0, -$14(a6)

loc_0268:
  000268  53aeffec             subq.l   #$1, -$14(a6)
  00026C  202effec             move.l   -$14(a6), d0
  000270  5280                 addq.l   #$1, d0
  000272  4a80                 tst.l    d0
  000274  670000ee             beq.w    loc_0364
  000278  206effe4             movea.l  -$1c(a6), a0
  00027C  0ca841504c770002     cmpi.l   #$41504c77, $2(a0)
  000284  660000a6             bne.w    loc_032C
  000288  206effe4             movea.l  -$1c(a6), a0
  00028C  3d50ffa0             move.w   (a0), -$60(a6)
  000290  206effe4             movea.l  -$1c(a6), a0
  000294  5088                 addq.l   #$8, a0
  000296  43eeffa4             lea.l    -$5c(a6), a1
  00029A  7040                 moveq    #$40, d0
  00029C  a02e                 _BlockMove                               ; trap $A02E
  00029E  486eff9a             pea.l    -$66(a6)
  0002A2  201f                 move.l   (a7)+, d0
  0002A4  4ead0a4a             jsr      $a4a(a5)                        ; -> CODE 44 JT325
  0002A8  2d40fff0             move.l   d0, -$10(a6)
  0002AC  2e2efff0             move.l   -$10(a6), d7
  0002B0  6700003a             beq.w    loc_02EC
  0002B4  206effe4             movea.l  -$1c(a6), a0
  0002B8  10280008             move.b   $8(a0), d0
  0002BC  5000                 addq.b   #$8, d0
  0002BE  206effe4             movea.l  -$1c(a6), a0
  0002C2  12280008             move.b   $8(a0), d1
  0002C6  02010001             andi.b   #$1, d1
  0002CA  4a01                 tst.b    d1
  0002CC  6706                 beq.b    loc_02D4
  0002CE  123c0001             move.b   #$1, d1
  0002D2  6004                 bra.b    loc_02D8

loc_02D4:
  0002D4  123c0002             move.b   #$2, d1

loc_02D8:
  0002D8  d001                 add.b    d1, d0
  0002DA  024000ff             andi.w   #$ff, d0
  0002DE  02800000ffff         andi.l   #$ffff, d0
  0002E4  d1aeffe4             add.l    d0, -$1c(a6)
  0002E8  6000ff7e             bra.w    loc_0268

loc_02EC:
  0002EC  52aeffe8             addq.l   #$1, -$18(a6)
  0002F0  206effe4             movea.l  -$1c(a6), a0
  0002F4  42a80002             clr.l    $2(a0)
  0002F8  41edf130             lea.l    -$ed0(a5), a0
  0002FC  302df12e             move.w   -$ed2(a5), d0
  000300  c1fc019a             muls.w   #$19a, d0
  000304  d1c0                 adda.l   d0, a0
  000306  2b680004ed9c         move.l   $4(a0), -$1264(a5)
  00030C  2f2ded9c             move.l   -$1264(a5), -(a7)
  000310  a915                 _ShowWindow                              ; trap $A915
  000312  2f2ded9c             move.l   -$1264(a5), -(a7)
  000316  a91f                 _SelectWindow                            ; trap $A91F
  000318  20780aec             movea.l  $aec.w, a0
  00031C  2050                 movea.l  (a0), a0
  00031E  3e10                 move.w   (a0), d7
  000320  6700000a             beq.w    loc_032C
  000324  4ead0302             jsr      $302(a5)                        ; -> CODE 7 JT92
  000328  4ead02ea             jsr      $2ea(a5)                        ; -> CODE 6 JT89

loc_032C:
  00032C  206effe4             movea.l  -$1c(a6), a0
  000330  10280008             move.b   $8(a0), d0
  000334  5000                 addq.b   #$8, d0
  000336  206effe4             movea.l  -$1c(a6), a0
  00033A  12280008             move.b   $8(a0), d1
  00033E  02010001             andi.b   #$1, d1
  000342  4a01                 tst.b    d1
  000344  6706                 beq.b    loc_034C
  000346  123c0001             move.b   #$1, d1
  00034A  6004                 bra.b    loc_0350

loc_034C:
  00034C  123c0002             move.b   #$2, d1

loc_0350:
  000350  d001                 add.b    d1, d0
  000352  024000ff             andi.w   #$ff, d0
  000356  02800000ffff         andi.l   #$ffff, d0
  00035C  d1aeffe4             add.l    d0, -$1c(a6)
  000360  6000ff06             bra.w    loc_0268

loc_0364:
  000364  20780aec             movea.l  $aec.w, a0
  000368  a02a                 _HUnlock                                 ; trap $A02A
  00036A  20780aec             movea.l  $aec.w, a0
  00036E  2050                 movea.l  (a0), a0
  000370  3e10                 move.w   (a0), d7
  000372  67000006             beq.w    loc_037A
  000376  4ead0442             jsr      $442(a5)                        ; -> CODE 11 JT132

loc_037A:
  00037A  486d0a4a             pea.l    $a4a(a5)
  00037E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000380  2e2effe8             move.l   -$18(a6), d7
  000384  6600003a             bne.w    loc_03C0
  000388  4ead0a32             jsr      $a32(a5)                        ; -> CODE 43 JT322
  00038C  2d40fff0             move.l   d0, -$10(a6)
  000390  486d0a32             pea.l    $a32(a5)
  000394  a9f1                 _UnloadSeg                               ; trap $A9F1
  000396  2e2efff0             move.l   -$10(a6), d7
  00039A  67000004             beq.w    loc_03A0
  00039E  a9f4                 _ExitToShell                             ; trap $A9F4

loc_03A0:
  0003A0  41edf130             lea.l    -$ed0(a5), a0
  0003A4  302df12e             move.w   -$ed2(a5), d0
  0003A8  c1fc019a             muls.w   #$19a, d0
  0003AC  d1c0                 adda.l   d0, a0
  0003AE  2b680004ed9c         move.l   $4(a0), -$1264(a5)
  0003B4  2f2ded9c             move.l   -$1264(a5), -(a7)
  0003B8  a915                 _ShowWindow                              ; trap $A915
  0003BA  2f2ded9c             move.l   -$1264(a5), -(a7)
  0003BE  a91f                 _SelectWindow                            ; trap $A91F

loc_03C0:
  0003C0  4e5e                 unlk     a6
  0003C2  4e75                 rts
  0003C4  0a4d                 dc.w $0A4D
  0003C6  6163                 bsr.b    $42b
  0003C8  4150                 dc.w $4150
  0003CA  4c20                 dc.w $4C20
  0003CC  4b65                 dc.w $4B65
  0003CE  7900                 dc.w $7900
