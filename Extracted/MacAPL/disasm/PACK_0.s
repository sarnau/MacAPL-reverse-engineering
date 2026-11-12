; PACK 0 (4542 bytes)
; reconstructed as C in Reconstructed/src/PACK0_listmgr.c


entry:
  000000  600a                 bra.b    Pack0_Dispatch
  000002  0000                 dc.w     $0000                           ; header: flags
  000004  5041434b             dc.b     'PACK'                          ; header: resource type
  000008  0000                 dc.w     0                               ; header: resource id
  00000A  0004                 dc.w     4                               ; header: version

Pack0_Dispatch:
  00000C  41fafff2             lea.l    $0(pc), a0
  000010  a128                 _RecoverHandle                           ; trap $A128
  000012  1210                 move.b   (a0), d1
  000014  a029                 _HLock                                   ; trap $A029
  000016  205f                 movea.l  (a7)+, a0
  000018  301f                 move.w   (a7)+, d0
  00001A  2f08                 move.l   a0, -(a7)
  00001C  e248                 lsr.w    #$1, d0
  00001E  41fa0016             lea.l    $36(pc), a0
  000022  d0f00000             adda.w   (a0, d0.w), a0
  000026  43fa0004             lea.l    $2c(pc), a1
  00002A  4ed0                 jmp      (a0)

Pack0_RestoreState:
  00002C  41faffd2             lea.l    $0(pc), a0
  000030  a128                 _RecoverHandle                           ; trap $A128
  000032  1081                 move.b   d1, (a0)
  000034  4e75                 rts

selector_table:
  000036  0130                 dc.w     $0130                           ; selector 0: Pack0_LActivate at $0166
  000038  0a00                 dc.w     $0A00                           ; selector 4: Pack0_LAddColumn at $0A36
  00003A  09f8                 dc.w     $09F8                           ; selector 8: Pack0_LAddRow at $0A2E
  00003C  1064                 dc.w     $1064                           ; selector 12: Pack0_LAddToCell at $109A
  00003E  0190                 dc.w     $0190                           ; selector 16: Pack0_LAutoScroll at $01C6
  000040  06c6                 dc.w     $06C6                           ; selector 20: Pack0_LCellSize at $06FC
  000042  01e2                 dc.w     $01E2                           ; selector 24: Pack0_LClick at $0218
  000044  1022                 dc.w     $1022                           ; selector 28: Pack0_LClrCell at $1058
  000046  0ace                 dc.w     $0ACE                           ; selector 32: Pack0_LDelColumn at $0B04
  000048  0ac6                 dc.w     $0AC6                           ; selector 36: Pack0_LDelRow at $0AFC
  00004A  09b0                 dc.w     $09B0                           ; selector 40: Pack0_LDispose at $09E6
  00004C  07f8                 dc.w     $07F8                           ; selector 44: Pack0_LDoDraw at $082E
  00004E  0618                 dc.w     $0618                           ; selector 48: Pack0_LDraw at $064E
  000050  0f8e                 dc.w     $0F8E                           ; selector 52: Pack0_LFind at $0FC4
  000052  10c2                 dc.w     $10C2                           ; selector 56: Pack0_LGetCell at $10F8
  000054  0f00                 dc.w     $0F00                           ; selector 60: Pack0_LGetSelect at $0F36
  000056  00aa                 dc.w     $00AA                           ; selector 64: Pack0_LLastClick at $00E0
  000058  0818                 dc.w     $0818                           ; selector 68: Pack0_LNew at $084E
  00005A  0f46                 dc.w     $0F46                           ; selector 72: Pack0_LNextCell at $0F7C
  00005C  0c16                 dc.w     $0C16                           ; selector 76: Pack0_LRect at $0C4C
  00005E  0c90                 dc.w     $0C90                           ; selector 80: Pack0_LScroll at $0CC6
  000060  10f8                 dc.w     $10F8                           ; selector 84: Pack0_LSearch at $112E
  000062  102e                 dc.w     $102E                           ; selector 88: Pack0_LSetCell at $1064
  000064  0ebe                 dc.w     $0EBE                           ; selector 92: Pack0_LSetSelect at $0EF4
  000066  0710                 dc.w     $0710                           ; selector 96: Pack0_LSize at $0746
  000068  0d70                 dc.w     $0D70                           ; selector 100: Pack0_LUpdate at $0DA6

EnterListFromLNew:
  00006A  205f                 movea.l  (a7)+, a0
  00006C  6014                 bra.b    LockList

EnterList:
  00006E  205f                 movea.l  (a7)+, a0
  000070  4e56ffdc             link.w   a6, #$ffdc
  000074  48e77f78             movem.l  d1-d7/a1-a4, -(a7)
  000078  286e0008             movea.l  $8(a6), a4
  00007C  2654                 movea.l  (a4), a3
  00007E  2e2e000c             move.l   $c(a6), d7

LockList:
  000082  1f14                 move.b   (a4), -(a7)
  000084  2f08                 move.l   a0, -(a7)
  000086  204c                 movea.l  a4, a0
  000088  a029                 _HLock                                   ; trap $A029
  00008A  486efffc             pea.l    -$4(a6)
  00008E  a874                 _GetPort                                 ; trap $A874
  000090  2f2b0008             move.l   $8(a3), -(a7)
  000094  a873                 _SetPort                                 ; trap $A873
  000096  4e75                 rts

loc_0098:
  000098  41fafffc             lea.l    $96(pc), a0
  00009C  2f48001e             move.l   a0, $1e(a7)

LeaveList:
  0000A0  286e0008             movea.l  $8(a6), a4

loc_00A4:
  0000A4  2f2efffc             move.l   -$4(a6), -(a7)
  0000A8  a873                 _SetPort                                 ; trap $A873
  0000AA  189f                 move.b   (a7)+, (a4)
  0000AC  4cdf1efe             movem.l  (a7)+, d1-d7/a1-a4
  0000B0  4e5e                 unlk     a6
  0000B2  205f                 movea.l  (a7)+, a0
  0000B4  dec0                 adda.w   d0, a7
  0000B6  2f08                 move.l   a0, -(a7)
  0000B8  4ed1                 jmp      (a1)

GetScrollExtent:
  0000BA  2d6b0048ffdc         move.l   $48(a3), -$24(a6)
  0000C0  2d6b004cffe0         move.l   $4c(a3), -$20(a6)
  0000C6  082b00020026         btst.b   #$2, $26(a3)
  0000CC  6704                 beq.b    loc_00D2
  0000CE  526effe2             addq.w   #$1, -$1e(a6)

loc_00D2:
  0000D2  082b00000026         btst.b   #$0, $26(a3)
  0000D8  6704                 beq.b    loc_00DE
  0000DA  526effe0             addq.w   #$1, -$20(a6)

loc_00DE:
  0000DE  4e75                 rts

Pack0_LLastClick:
  0000E0  206f0004             movea.l  $4(a7), a0
  0000E4  2050                 movea.l  (a0), a0
  0000E6  2f6800380008         move.l   $38(a0), $8(a7)
  0000EC  2e9f                 move.l   (a7)+, (a7)
  0000EE  4e75                 rts

UpdateScrollBars:
  0000F0  6100ff7c             bsr.w    EnterList
  0000F4  45fa005a             lea.l    $150(pc), a2
  0000F8  6008                 bra.b    AdjustScrollBars

SetScrollBarValues:
  0000FA  6100ff72             bsr.w    EnterList
  0000FE  45fa004e             lea.l    $14e(pc), a2

AdjustScrollBars:
  000102  082b00030026         btst.b   #$3, $26(a3)
  000108  6614                 bne.b    loc_011E
  00010A  61ae                 bsr.b    GetScrollExtent
  00010C  206b0020             movea.l  $20(a3), a0
  000110  383c0002             move.w   #$2, d4
  000114  610e                 bsr.b    AdjustOneBar
  000116  206b001c             movea.l  $1c(a3), a0
  00011A  4244                 clr.w    d4
  00011C  6106                 bsr.b    AdjustOneBar

loc_011E:
  00011E  7004                 moveq    #$4, d0
  000120  6000ff76             bra.w    loc_0098

AdjustOneBar:
  000124  2e08                 move.l   a0, d7
  000126  6726                 beq.b    loc_014E
  000128  3c3640dc             move.w   -$24(a6, d4.w), d6
  00012C  3a3640e0             move.w   -$20(a6, d4.w), d5
  000130  9a734018             sub.w    $18(a3, d4.w), d5
  000134  36334014             move.w   $14(a3, d4.w), d3
  000138  da43                 add.w    d3, d5
  00013A  4e92                 jsr      (a2)
  00013C  2f07                 move.l   d7, -(a7)
  00013E  3f06                 move.w   d6, -(a7)
  000140  a964                 _SetControlMinimum                       ; trap $A964
  000142  2f07                 move.l   d7, -(a7)
  000144  3f05                 move.w   d5, -(a7)
  000146  a965                 _SetControlMaximum                       ; trap $A965
  000148  2f07                 move.l   d7, -(a7)
  00014A  3f03                 move.w   d3, -(a7)
  00014C  a963                 _SetControlValue                         ; trap $A963

loc_014E:
  00014E  4e75                 rts
  000150  4a2b0025             tst.b    $25(a3)
  000154  6706                 beq.b    loc_015C
  000156  2f07                 move.l   d7, -(a7)
  000158  a957                 _ShowControl                             ; trap $A957
  00015A  ba46                 cmp.w    d6, d5

loc_015C:
  00015C  5fc0                 sle.b    d0
  00015E  2f07                 move.l   d7, -(a7)
  000160  3f00                 move.w   d0, -(a7)
  000162  a95d                 _HiliteControl                           ; trap $A95D
  000164  4e75                 rts

Pack0_LActivate:
  000166  6100ff06             bsr.w    EnterList
  00016A  082b00030026         btst.b   #$3, $26(a3)
  000170  6624                 bne.b    loc_0196
  000172  176e000c0025         move.b   $c(a6), $25(a3)
  000178  45fa0d26             lea.l    $ea0(pc), a2
  00017C  61000d02             bsr.w    ForEachSelected
  000180  4a2b0025             tst.b    $25(a3)
  000184  670e                 beq.b    loc_0194
  000186  246b0020             movea.l  $20(a3), a2
  00018A  6124                 bsr.b    RedrawBar
  00018C  246b001c             movea.l  $1c(a3), a2
  000190  611e                 bsr.b    RedrawBar
  000192  6002                 bra.b    loc_0196

loc_0194:
  000194  6106                 bsr.b    HideScrollBars

loc_0196:
  000196  7006                 moveq    #$6, d0
  000198  6000ff06             bra.w    LeaveList

HideScrollBars:
  00019C  202b0020             move.l   $20(a3), d0
  0001A0  6104                 bsr.b    DisposeBarIfAny
  0001A2  202b001c             move.l   $1c(a3), d0

DisposeBarIfAny:
  0001A6  6706                 beq.b    loc_01AE
  0001A8  2440                 movea.l  d0, a2
  0001AA  2f0a                 move.l   a2, -(a7)
  0001AC  a958                 _HideControl                             ; trap $A958

loc_01AE:
  0001AE  4e75                 rts

RedrawBar:
  0001B0  200a                 move.l   a2, d0
  0001B2  6710                 beq.b    loc_01C4
  0001B4  2452                 movea.l  (a2), a2
  0001B6  422a0010             clr.b    $10(a2)
  0001BA  2f00                 move.l   d0, -(a7)
  0001BC  a957                 _ShowControl                             ; trap $A957
  0001BE  486a0008             pea.l    $8(a2)
  0001C2  a92a                 _ValidRect                               ; trap $A92A

loc_01C4:
  0001C4  4e75                 rts

Pack0_LAutoScroll:
  0001C6  6100fea6             bsr.w    EnterList
  0001CA  554f                 subq.w   #$2, a7
  0001CC  1f3c0001             move.b   #$1, -(a7)
  0001D0  486effe4             pea.l    -$1c(a6)
  0001D4  2d6b0048ffe4         move.l   $48(a3), -$1c(a6)
  0001DA  2f0c                 move.l   a4, -(a7)
  0001DC  3f3c003c             move.w   #$3c, -(a7)
  0001E0  a9e7                 _Pack0                                   ; trap $A9E7  LGetSelect
  0001E2  101f                 move.b   (a7)+, d0
  0001E4  671e                 beq.b    loc_0204
  0001E6  2e2effe4             move.l   -$1c(a6), d7
  0001EA  611e                 bsr.b    PtInVisible
  0001EC  6616                 bne.b    loc_0204
  0001EE  9e6b0016             sub.w    $16(a3), d7
  0001F2  4847                 swap     d7
  0001F4  9e6b0014             sub.w    $14(a3), d7
  0001F8  4847                 swap     d7
  0001FA  2f07                 move.l   d7, -(a7)
  0001FC  2f0c                 move.l   a4, -(a7)
  0001FE  3f3c0050             move.w   #$50, -(a7)
  000202  a9e7                 _Pack0                                   ; trap $A9E7  LScroll

loc_0204:
  000204  7004                 moveq    #$4, d0
  000206  6000fe98             bra.w    LeaveList

PtInVisible:
  00020A  554f                 subq.w   #$2, a7
  00020C  2f07                 move.l   d7, -(a7)
  00020E  486b0014             pea.l    $14(a3)
  000212  a8ad                 _PtInRect                                ; trap $A8AD
  000214  4a1f                 tst.b    (a7)+
  000216  4e75                 rts

Pack0_LClick:
  000218  6100fe54             bsr.w    EnterList
  00021C  6100fe9c             bsr.w    GetScrollExtent
  000220  422e0012             clr.b    $12(a6)
  000224  08ee0007000c         bset.b   #$7, $c(a6)
  00022A  2e3c80008000         move.l   #$80008000, d7
  000230  514f                 subq.w   #$8, a7
  000232  2a2e000e             move.l   $e(a6), d5
  000236  1d6b0024000e         move.b   $24(a3), $e(a6)
  00023C  554f                 subq.w   #$2, a7
  00023E  2f05                 move.l   d5, -(a7)
  000240  2f2b0008             move.l   $8(a3), -(a7)
  000244  486effe4             pea.l    -$1c(a6)
  000248  a96c                 _FindControl                             ; trap $A96C
  00024A  3c1f                 move.w   (a7)+, d6
  00024C  66000248             bne.w    ClickScrollBar
  000250  554f                 subq.w   #$2, a7
  000252  2f05                 move.l   d5, -(a7)
  000254  4853                 pea.l    (a3)
  000256  a8ad                 _PtInRect                                ; trap $A8AD
  000258  4a1f                 tst.b    (a7)+
  00025A  6700029c             beq.w    loc_04F8

loc_025E:
  00025E  202b0034             move.l   $34(a3), d0
  000262  6708                 beq.b    loc_026C
  000264  2040                 movea.l  d0, a0
  000266  4e90                 jsr      (a0)
  000268  6700028e             beq.w    loc_04F8

loc_026C:
  00026C  594f                 subq.w   #$4, a7
  00026E  4853                 pea.l    (a3)
  000270  2f05                 move.l   d5, -(a7)
  000272  a94e                 _PinRect                                 ; trap $A94E
  000274  2a1f                 move.l   (a7)+, d5
  000276  ba6b0006             cmp.w    $6(a3), d5
  00027A  6602                 bne.b    loc_027E
  00027C  5345                 subq.w   #$1, d5

loc_027E:
  00027E  4845                 swap     d5
  000280  ba6b0004             cmp.w    $4(a3), d5
  000284  6602                 bne.b    loc_0288
  000286  5345                 subq.w   #$1, d5

loc_0288:
  000288  4845                 swap     d5
  00028A  7200                 moveq    #$0, d1
  00028C  7400                 moveq    #$0, d2
  00028E  2005                 move.l   d5, d0
  000290  b06b0002             cmp.w    $2(a3), d0
  000294  6e14                 bgt.b    loc_02AA
  000296  362effde             move.w   -$22(a6), d3
  00029A  b66b0016             cmp.w    $16(a3), d3
  00029E  6c0a                 bge.b    loc_02AA
  0002A0  082b00000027         btst.b   #$0, $27(a3)
  0002A6  6702                 beq.b    loc_02AA
  0002A8  74ff                 moveq    #$ff, d2

loc_02AA:
  0002AA  5240                 addq.w   #$1, d0
  0002AC  b06b0006             cmp.w    $6(a3), d0
  0002B0  6d14                 blt.b    loc_02C6
  0002B2  362effe2             move.w   -$1e(a6), d3
  0002B6  b66b001a             cmp.w    $1a(a3), d3
  0002BA  6f0a                 ble.b    loc_02C6
  0002BC  082b00000027         btst.b   #$0, $27(a3)
  0002C2  6702                 beq.b    loc_02C6
  0002C4  7401                 moveq    #$1, d2

loc_02C6:
  0002C6  4840                 swap     d0
  0002C8  b053                 cmp.w    (a3), d0
  0002CA  6e14                 bgt.b    loc_02E0
  0002CC  362effdc             move.w   -$24(a6), d3
  0002D0  b66b0014             cmp.w    $14(a3), d3
  0002D4  6c0a                 bge.b    loc_02E0
  0002D6  082b00010027         btst.b   #$1, $27(a3)
  0002DC  6702                 beq.b    loc_02E0
  0002DE  72ff                 moveq    #$ff, d1

loc_02E0:
  0002E0  5240                 addq.w   #$1, d0
  0002E2  b06b0004             cmp.w    $4(a3), d0
  0002E6  6d14                 blt.b    loc_02FC
  0002E8  362effe0             move.w   -$20(a6), d3
  0002EC  b66b0018             cmp.w    $18(a3), d3
  0002F0  6f0a                 ble.b    loc_02FC
  0002F2  082b00010027         btst.b   #$1, $27(a3)
  0002F8  6702                 beq.b    loc_02FC
  0002FA  7201                 moveq    #$1, d1

loc_02FC:
  0002FC  3601                 move.w   d1, d3
  0002FE  8642                 or.w     d2, d3
  000300  6712                 beq.b    loc_0314
  000302  262effdc             move.l   -$24(a6), d3
  000306  5343                 subq.w   #$1, d3
  000308  3f02                 move.w   d2, -(a7)
  00030A  3f01                 move.w   d1, -(a7)
  00030C  2f0c                 move.l   a4, -(a7)
  00030E  3f3c0050             move.w   #$50, -(a7)
  000312  a9e7                 _Pack0                                   ; trap $A9E7  LScroll

loc_0314:
  000314  2f05                 move.l   d5, -(a7)
  000316  2f13                 move.l   (a3), -(a7)
  000318  486f0004             pea.l    $4(a7)
  00031C  a87f                 _SubPt                                   ; trap $A87F
  00031E  7600                 moveq    #$0, d3
  000320  361f                 move.w   (a7)+, d3
  000322  86eb0010             divu.w   $10(a3), d3
  000326  d66b0014             add.w    $14(a3), d3
  00032A  4843                 swap     d3
  00032C  7000                 moveq    #$0, d0
  00032E  301f                 move.w   (a7)+, d0
  000330  80eb0012             divu.w   $12(a3), d0
  000334  d06b0016             add.w    $16(a3), d0
  000338  3600                 move.w   d0, d3
  00033A  be83                 cmp.l    d3, d7
  00033C  6700013e             beq.w    loc_047C
  000340  08ae0007000c         bclr.b   #$7, $c(a6)
  000346  67000132             beq.w    loc_047A
  00034A  b6ab0038             cmp.l    $38(a3), d3
  00034E  57ee0012             seq.b    $12(a6)
  000352  27430038             move.l   d3, $38(a3)
  000356  48e71100             movem.l  d3/d7, -(a7)
  00035A  2e03                 move.l   d3, d7
  00035C  61000ccc             bsr.w    CellIndex
  000360  4a333056             tst.b    $56(a3, d3.w)
  000364  5ac4                 spl.b    d4
  000366  1d44000d             move.b   d4, $d(a6)
  00036A  4cdf0088             movem.l  (a7)+, d3/d7
  00036E  594f                 subq.w   #$4, a7
  000370  a975                 _TickCount                               ; trap $A975
  000372  2017                 move.l   (a7), d0
  000374  90ab0028             sub.l    $28(a3), d0
  000378  275f0028             move.l   (a7)+, $28(a3)
  00037C  b0b802f0             cmp.l    $2f0.w, d0
  000380  5fc1                 sle.b    d1
  000382  4604                 not.b    d4
  000384  c204                 and.b    d4, d1
  000386  c32e0012             and.b    d1, $12(a6)
  00038A  2f2b002c             move.l   $2c(a3), -(a7)
  00038E  2f17                 move.l   (a7), -(a7)
  000390  2f0f                 move.l   a7, -(a7)
  000392  2f3cfffdfffd         move.l   #$fffdfffd, -(a7)
  000398  a8a9                 _InsetRect                               ; trap $A8A9
  00039A  554f                 subq.w   #$2, a7
  00039C  2f05                 move.l   d5, -(a7)
  00039E  486f0006             pea.l    $6(a7)
  0003A2  a8ad                 _PtInRect                                ; trap $A8AD
  0003A4  121f                 move.b   (a7)+, d1
  0003A6  c32e0012             and.b    d1, $12(a6)
  0003AA  504f                 addq.w   #$8, a7
  0003AC  2745002c             move.l   d5, $2c(a3)
  0003B0  082e0007000e         btst.b   #$7, $e(a6)
  0003B6  6600007e             bne.w    loc_0436
  0003BA  082e0008000c         btst.b   #$8, $c(a6)
  0003C0  6718                 beq.b    loc_03DA
  0003C2  08ee0002000e         bset.b   #$2, $e(a6)

loc_03C8:
  0003C8  08ee0004000e         bset.b   #$4, $e(a6)
  0003CE  08ee0003000e         bset.b   #$3, $e(a6)
  0003D4  2c03                 move.l   d3, d6
  0003D6  6000008a             bra.w    loc_0462

loc_03DA:
  0003DA  082e0009000c         btst.b   #$9, $c(a6)
  0003E0  674c                 beq.b    loc_042E

loc_03E2:
  0003E2  2f03                 move.l   d3, -(a7)
  0003E4  203c7fff7fff         move.l   #$7fff7fff, d0
  0003EA  2200                 move.l   d0, d1
  0003EC  4681                 not.l    d1
  0003EE  45fa0126             lea.l    $516(pc), a2
  0003F2  61000a8c             bsr.w    ForEachSelected
  0003F6  261f                 move.l   (a7)+, d3
  0003F8  0c8180008000         cmpi.l   #$80008000, d1
  0003FE  6708                 beq.b    loc_0408
  000400  082e0004000e         btst.b   #$4, $e(a6)
  000406  6706                 beq.b    loc_040E

loc_0408:
  000408  2e03                 move.l   d3, d7
  00040A  2003                 move.l   d3, d0
  00040C  2203                 move.l   d3, d1

loc_040E:
  00040E  2e80                 move.l   d0, (a7)
  000410  2f410004             move.l   d1, $4(a7)
  000414  2403                 move.l   d3, d2
  000416  2c00                 move.l   d0, d6
  000418  b680                 cmp.l    d0, d3
  00041A  670c                 beq.b    loc_0428
  00041C  b640                 cmp.w    d0, d3
  00041E  6d08                 blt.b    loc_0428
  000420  4843                 swap     d3
  000422  4840                 swap     d0
  000424  b640                 cmp.w    d0, d3
  000426  6c02                 bge.b    loc_042A

loc_0428:
  000428  2c01                 move.l   d1, d6

loc_042A:
  00042A  2602                 move.l   d2, d3
  00042C  6034                 bra.b    loc_0462

loc_042E:
  00042E  082e0006000e         btst.b   #$6, $e(a6)
  000434  660e                 bne.b    loc_0444

loc_0436:
  000436  45fa00c8             lea.l    $500(pc), a2
  00043A  4a2e000d             tst.b    $d(a6)
  00043E  673a                 beq.b    loc_047A
  000440  2f0a                 move.l   a2, -(a7)
  000442  602c                 bra.b    loc_0470

loc_0444:
  000444  08ee0004000e         bset.b   #$4, $e(a6)
  00044A  082e0003000e         btst.b   #$3, $e(a6)
  000450  6790                 beq.b    loc_03E2
  000452  08ae0002000e         bclr.b   #$2, $e(a6)
  000458  08ee0005000e         bset.b   #$5, $e(a6)
  00045E  6000ff68             bra.w    loc_03C8

loc_0462:
  000462  45fa00d0             lea.l    $534(pc), a2
  000466  2f0a                 move.l   a2, -(a7)
  000468  082e0005000e         btst.b   #$5, $e(a6)
  00046E  6708                 beq.b    loc_0478

loc_0470:
  000470  45fa0a6e             lea.l    $ee0(pc), a2
  000474  61000a0a             bsr.w    ForEachSelected

loc_0478:
  000478  245f                 movea.l  (a7)+, a2

loc_047A:
  00047A  4e92                 jsr      (a2)

loc_047C:
  00047C  594f                 subq.w   #$4, a7
  00047E  2f0f                 move.l   a7, -(a7)
  000480  a972                 _GetMouse                                ; trap $A972
  000482  2a1f                 move.l   (a7)+, d5
  000484  27450030             move.l   d5, $30(a3)
  000488  554f                 subq.w   #$2, a7
  00048A  a973                 _StillDown                               ; trap $A973
  00048C  4a1f                 tst.b    (a7)+
  00048E  67000068             beq.w    loc_04F8
  000492  6000fdca             bra.w    loc_025E

ClickScrollBar:
  000496  2e2effe4             move.l   -$1c(a6), d7
  00049A  beab0020             cmp.l    $20(a3), d7
  00049E  6706                 beq.b    loc_04A6
  0004A0  beab001c             cmp.l    $1c(a3), d7
  0004A4  6652                 bne.b    loc_04F8

loc_04A6:
  0004A6  0c460080             cmpi.w   #$80, d6
  0004AA  6f38                 ble.b    loc_04E4
  0004AC  0c4600fe             cmpi.w   #$fe, d6
  0004B0  6c32                 bge.b    loc_04E4
  0004B2  554f                 subq.w   #$2, a7
  0004B4  2f07                 move.l   d7, -(a7)
  0004B6  a960                 _GetControlValue                         ; trap $A960
  0004B8  554f                 subq.w   #$2, a7
  0004BA  2f07                 move.l   d7, -(a7)
  0004BC  2f05                 move.l   d5, -(a7)
  0004BE  2f380a06             move.l   $a06.w, -(a7)
  0004C2  a968                 _TrackControl                            ; trap $A968
  0004C4  2f07                 move.l   d7, -(a7)
  0004C6  a960                 _GetControlValue                         ; trap $A960
  0004C8  7000                 moveq    #$0, d0
  0004CA  301f                 move.w   (a7)+, d0
  0004CC  905f                 sub.w    (a7)+, d0
  0004CE  6728                 beq.b    loc_04F8
  0004D0  beab0020             cmp.l    $20(a3), d7
  0004D4  6702                 beq.b    loc_04D8
  0004D6  4840                 swap     d0

loc_04D8:
  0004D8  2f00                 move.l   d0, -(a7)
  0004DA  2f0c                 move.l   a4, -(a7)
  0004DC  3f3c0050             move.w   #$50, -(a7)
  0004E0  a9e7                 _Pack0                                   ; trap $A9E7  LScroll
  0004E2  6014                 bra.b    loc_04F8

loc_04E4:
  0004E4  2f07                 move.l   d7, -(a7)
  0004E6  2f0c                 move.l   a4, -(a7)
  0004E8  a95b                 _SetControlReference                     ; trap $A95B
  0004EA  554f                 subq.w   #$2, a7
  0004EC  2f07                 move.l   d7, -(a7)
  0004EE  2f05                 move.l   d5, -(a7)
  0004F0  487a00d6             pea.l    $5c8(pc)
  0004F4  a968                 _TrackControl                            ; trap $A968
  0004F6  544f                 addq.w   #$2, a7

loc_04F8:
  0004F8  504f                 addq.w   #$8, a7

loc_04FA:
  0004FA  700a                 moveq    #$a, d0
  0004FC  6000fba2             bra.w    LeaveList

SelectOnly:
  000500  7c00                 moveq    #$0, d6
  000502  6104                 bsr.b    CallLSetSelect
  000504  7cff                 moveq    #$ff, d6
  000506  2e03                 move.l   d3, d7

CallLSetSelect:
  000508  1f06                 move.b   d6, -(a7)
  00050A  2f07                 move.l   d7, -(a7)
  00050C  2f0c                 move.l   a4, -(a7)
  00050E  3f3c005c             move.w   #$5c, -(a7)
  000512  a9e7                 _Pack0                                   ; trap $A9E7  LSetSelect
  000514  4e75                 rts

GrowSelBounds:
  000516  61000b26             bsr.w    IndexToCell
  00051A  7401                 moveq    #$1, d2

loc_051C:
  00051C  be40                 cmp.w    d0, d7
  00051E  6c02                 bge.b    loc_0522
  000520  3007                 move.w   d7, d0

loc_0522:
  000522  be41                 cmp.w    d1, d7
  000524  6f02                 ble.b    loc_0528
  000526  3207                 move.w   d7, d1

loc_0528:
  000528  4847                 swap     d7
  00052A  4840                 swap     d0
  00052C  4841                 swap     d1
  00052E  51caffec             dbra     d2, loc_051C
  000532  4e75                 rts

SelectRange:
  000534  48e71020             movem.l  d3/a2, -(a7)
  000538  2f06                 move.l   d6, -(a7)
  00053A  2f03                 move.l   d3, -(a7)
  00053C  486effe4             pea.l    -$1c(a6)
  000540  a8ac                 _Pt2Rect                                 ; trap $A8AC
  000542  526effe8             addq.w   #$1, -$18(a6)
  000546  526effea             addq.w   #$1, -$16(a6)
  00054A  45ef000c             lea.l    $c(a7), a2
  00054E  082e0003000e         btst.b   #$3, $e(a6)
  000554  6706                 beq.b    loc_055C
  000556  2c03                 move.l   d3, d6
  000558  45eeffe4             lea.l    -$1c(a6), a2

loc_055C:
  00055C  2f0a                 move.l   a2, -(a7)
  00055E  486effe4             pea.l    -$1c(a6)
  000562  2f0a                 move.l   a2, -(a7)
  000564  a8ab                 _UnionRect                               ; trap $A8AB
  000566  3a1a                 move.w   (a2)+, d5
  000568  241a                 move.l   (a2)+, d2
  00056A  3812                 move.w   (a2), d4
  00056C  2622                 move.l   -(a2), d3

loc_056E:
  00056E  3612                 move.w   (a2), d3

loc_0570:
  000570  554f                 subq.w   #$2, a7
  000572  3f03                 move.w   d3, -(a7)
  000574  3f05                 move.w   d5, -(a7)
  000576  486effe4             pea.l    -$1c(a6)
  00057A  a8ad                 _PtInRect                                ; trap $A8AD
  00057C  101f                 move.b   (a7)+, d0
  00057E  6610                 bne.b    loc_0590
  000580  082e0003000e         btst.b   #$3, $e(a6)
  000586  6622                 bne.b    loc_05AA
  000588  082e0004000e         btst.b   #$4, $e(a6)
  00058E  661a                 bne.b    loc_05AA

loc_0590:
  000590  082e0002000e         btst.b   #$2, $e(a6)
  000596  6704                 beq.b    loc_059C
  000598  c02e000d             and.b    $d(a6), d0

loc_059C:
  00059C  1f00                 move.b   d0, -(a7)
  00059E  3f03                 move.w   d3, -(a7)
  0005A0  3f01                 move.w   d1, -(a7)
  0005A2  2f0c                 move.l   a4, -(a7)
  0005A4  3f3c005c             move.w   #$5c, -(a7)
  0005A8  a9e7                 _Pack0                                   ; trap $A9E7  LSetSelect

loc_05AA:
  0005AA  5243                 addq.w   #$1, d3
  0005AC  b843                 cmp.w    d3, d4
  0005AE  6cc0                 bge.b    loc_0570
  0005B0  5245                 addq.w   #$1, d5
  0005B2  b445                 cmp.w    d5, d2
  0005B4  6cb8                 bge.b    loc_056E
  0005B6  2f6effe4000c         move.l   -$1c(a6), $c(a7)
  0005BC  2f6effe80010         move.l   -$18(a6), $10(a7)
  0005C2  4cdf0480             movem.l  (a7)+, d7/a2
  0005C6  4e75                 rts

ScrollAction:
  0005C8  4e560000             link.w   a6, #$0
  0005CC  2f03                 move.l   d3, -(a7)
  0005CE  206e000a             movea.l  $a(a6), a0
  0005D2  2608                 move.l   a0, d3
  0005D4  2050                 movea.l  (a0), a0
  0005D6  20680024             movea.l  $24(a0), a0
  0005DA  2408                 move.l   a0, d2
  0005DC  2050                 movea.l  (a0), a0
  0005DE  43e80014             lea.l    $14(a0), a1
  0005E2  b6a80020             cmp.l    $20(a0), d3
  0005E6  6702                 beq.b    loc_05EA
  0005E8  5549                 subq.w   #$2, a1

loc_05EA:
  0005EA  7201                 moveq    #$1, d1
  0005EC  70ec                 moveq    #$ec, d0
  0005EE  d06e0008             add.w    $8(a6), d0
  0005F2  6b32                 bmi.b    loc_0626
  0005F4  5540                 subq.w   #$2, d0
  0005F6  6b10                 bmi.b    loc_0608
  0005F8  0c400001             cmpi.w   #$1, d0
  0005FC  6e28                 bgt.b    loc_0626
  0005FE  2219                 move.l   (a1)+, d1
  000600  9299                 sub.l    (a1)+, d1
  000602  4641                 not.w    d1
  000604  6602                 bne.b    loc_0608
  000606  5241                 addq.w   #$1, d1

loc_0608:
  000608  08000000             btst.b   #$0, d0
  00060C  6602                 bne.b    loc_0610
  00060E  4441                 neg.w    d1

loc_0610:
  000610  4841                 swap     d1
  000612  4241                 clr.w    d1
  000614  b6a80020             cmp.l    $20(a0), d3
  000618  6602                 bne.b    loc_061C
  00061A  4841                 swap     d1

loc_061C:
  00061C  2f01                 move.l   d1, -(a7)
  00061E  2f02                 move.l   d2, -(a7)
  000620  3f3c0050             move.w   #$50, -(a7)
  000624  a9e7                 _Pack0                                   ; trap $A9E7  LScroll

loc_0626:
  000626  261f                 move.l   (a7)+, d3
  000628  303c0006             move.w   #$6, d0

loc_062C:
  00062C  4e5e                 unlk     a6
  00062E  205f                 movea.l  (a7)+, a0
  000630  dec0                 adda.w   d0, a7
  000632  4ed0                 jmp      (a0)

HiliteCell:
  000634  6100fa38             bsr.w    EnterList
  000638  4a2b0025             tst.b    $25(a3)
  00063C  6702                 beq.b    loc_0640
  00063E  6106                 bsr.b    SendHiliteMsg

loc_0640:
  000640  7008                 moveq    #$8, d0
  000642  6000fa54             bra.w    loc_0098

SendHiliteMsg:
  000646  2f06                 move.l   d6, -(a7)
  000648  3c3c0002             move.w   #$2, d6
  00064C  6012                 bra.b    DrawCellMsg

Pack0_LDraw:
  00064E  6100fa1e             bsr.w    EnterList
  000652  6106                 bsr.b    SendDrawMsg

loc_0654:
  000654  7008                 moveq    #$8, d0
  000656  6000fa48             bra.w    LeaveList

SendDrawMsg:
  00065A  2f06                 move.l   d6, -(a7)
  00065C  3c3c0001             move.w   #$1, d6

DrawCellMsg:
  000660  082b00030026         btst.b   #$3, $26(a3)
  000666  6670                 bne.b    loc_06D8
  000668  6100097a             bsr.w    GetCellInfo
  00066C  676a                 beq.b    loc_06D8
  00066E  594f                 subq.w   #$4, a7
  000670  a8d8                 _NewRgn                                  ; trap $A8D8
  000672  2f17                 move.l   (a7), -(a7)
  000674  a87a                 _GetClip                                 ; trap $A87A
  000676  486effe4             pea.l    -$1c(a6)
  00067A  2f07                 move.l   d7, -(a7)
  00067C  2f0c                 move.l   a4, -(a7)
  00067E  3f3c004c             move.w   #$4c, -(a7)
  000682  a9e7                 _Pack0                                   ; trap $A9E7  LRect
  000684  554f                 subq.w   #$2, a7
  000686  4853                 pea.l    (a3)
  000688  486effe4             pea.l    -$1c(a6)
  00068C  2f17                 move.l   (a7), -(a7)
  00068E  a8aa                 _SectRect                                ; trap $A8AA
  000690  4a1f                 tst.b    (a7)+
  000692  673e                 beq.b    loc_06D2
  000694  486effe4             pea.l    -$1c(a6)
  000698  a87b                 _ClipRect                                ; trap $A87B
  00069A  2f17                 move.l   (a7), -(a7)
  00069C  246b0008             movea.l  $8(a3), a2
  0006A0  2f2a001c             move.l   $1c(a2), -(a7)
  0006A4  2f17                 move.l   (a7), -(a7)
  0006A6  a8e4                 _SectRgn                                 ; trap $A8E4
  0006A8  6132                 bsr.b    LockDefProc
  0006AA  6726                 beq.b    loc_06D2
  0006AC  3f06                 move.w   d6, -(a7)
  0006AE  302effec             move.w   -$14(a6), d0
  0006B2  4a330056             tst.b    $56(a3, d0.w)
  0006B6  5bc0                 smi.b    d0
  0006B8  c02b0025             and.b    $25(a3), d0
  0006BC  1f00                 move.b   d0, -(a7)
  0006BE  486effe4             pea.l    -$1c(a6)
  0006C2  2f07                 move.l   d7, -(a7)
  0006C4  3f2efff4             move.w   -$c(a6), -(a7)
  0006C8  3f2efff0             move.w   -$10(a6), -(a7)
  0006CC  2f0c                 move.l   a4, -(a7)
  0006CE  4e90                 jsr      (a0)
  0006D0  6120                 bsr.b    UnlockDefProc

loc_06D2:
  0006D2  2f17                 move.l   (a7), -(a7)
  0006D4  a879                 _SetClip                                 ; trap $A879
  0006D6  a8d9                 _DisposeRgn                              ; trap $A8D9

loc_06D8:
  0006D8  2c1f                 move.l   (a7)+, d6
  0006DA  4e75                 rts

LockDefProc:
  0006DC  202b0040             move.l   $40(a3), d0
  0006E0  670c                 beq.b    loc_06EE
  0006E2  2040                 movea.l  d0, a0
  0006E4  2f08                 move.l   a0, -(a7)
  0006E6  a9a2                 _LoadResource                            ; trap $A9A2
  0006E8  a029                 _HLock                                   ; trap $A029
  0006EA  2050                 movea.l  (a0), a0
  0006EC  70ff                 moveq    #$ff, d0

loc_06EE:
  0006EE  4a80                 tst.l    d0
  0006F0  4e75                 rts

UnlockDefProc:
  0006F2  206b0040             movea.l  $40(a3), a0
  0006F6  6702                 beq.b    loc_06FA
  0006F8  a02a                 _HUnlock                                 ; trap $A02A

loc_06FA:
  0006FA  4e75                 rts

Pack0_LCellSize:
  0006FC  6100f970             bsr.w    EnterList
  000700  27470010             move.l   d7, $10(a3)
  000704  610a                 bsr.b    ComputeVisibleEnd

loc_0706:
  000706  2f0c                 move.l   a4, -(a7)
  000708  6100f9e6             bsr.w    UpdateScrollBars
  00070C  6000ff46             bra.w    loc_0654

ComputeVisibleEnd:
  000710  7600                 moveq    #$0, d3
  000712  6102                 bsr.b    VisibleEnd
  000714  7602                 moveq    #$2, d3

VisibleEnd:
  000716  7000                 moveq    #$0, d0
  000718  d0733004             add.w    $4(a3, d3.w), d0
  00071C  90733000             sub.w    (a3, d3.w), d0
  000720  d0733010             add.w    $10(a3, d3.w), d0
  000724  5340                 subq.w   #$1, d0
  000726  80f33010             divu.w   $10(a3, d3.w), d0
  00072A  d0733014             add.w    $14(a3, d3.w), d0
  00072E  37803018             move.w   d0, $18(a3, d3.w)
  000732  07ab0026             bclr.b   d3, $26(a3)
  000736  4840                 swap     d0
  000738  5240                 addq.w   #$1, d0
  00073A  b0733010             cmp.w    $10(a3, d3.w), d0
  00073E  6704                 beq.b    loc_0744
  000740  07eb0026             bset.b   d3, $26(a3)

loc_0744:
  000744  4e75                 rts

Pack0_LSize:
  000746  6100f926             bsr.w    EnterList
  00074A  6168                 bsr.b    EraseGrowAreas
  00074C  2f2b0004             move.l   $4(a3), -(a7)
  000750  2f13                 move.l   (a3), -(a7)
  000752  2013                 move.l   (a3), d0
  000754  d047                 add.w    d7, d0
  000756  4840                 swap     d0
  000758  4847                 swap     d7
  00075A  d047                 add.w    d7, d0
  00075C  4840                 swap     d0
  00075E  27400004             move.l   d0, $4(a3)
  000762  61ac                 bsr.b    ComputeVisibleEnd
  000764  282b0020             move.l   $20(a3), d4
  000768  7000                 moveq    #$0, d0
  00076A  6100007a             bsr.w    PlaceScrollBar
  00076E  282b001c             move.l   $1c(a3), d4
  000772  7002                 moveq    #$2, d0
  000774  6170                 bsr.b    PlaceScrollBar
  000776  2d6b0014ffe4         move.l   $14(a3), -$1c(a6)
  00077C  2d6b0018ffe8         move.l   $18(a3), -$18(a6)
  000782  6100056c             bsr.w    ClampVisible
  000786  6626                 bne.b    loc_07AE
  000788  4853                 pea.l    (a3)
  00078A  a928                 _InvalRect                               ; trap $A928
  00078C  610005f4             bsr.w    ScrollDelta
  000790  2f0f                 move.l   a7, -(a7)
  000792  2f00                 move.l   d0, -(a7)
  000794  a8a8                 _OffsetRect                              ; trap $A8A8
  000796  554f                 subq.w   #$2, a7
  000798  4853                 pea.l    (a3)
  00079A  486f0006             pea.l    $6(a7)
  00079E  2f17                 move.l   (a7), -(a7)
  0007A0  a8aa                 _SectRect                                ; trap $A8AA
  0007A2  4a1f                 tst.b    (a7)+
  0007A4  2f0f                 move.l   a7, -(a7)
  0007A6  a92a                 _ValidRect                               ; trap $A92A
  0007A8  4240                 clr.w    d0
  0007AA  61000594             bsr.w    ScrollVisible

loc_07AE:
  0007AE  504f                 addq.w   #$8, a7
  0007B0  6000ff54             bra.w    loc_0706

EraseGrowAreas:
  0007B4  082b00010026         btst.b   #$1, $26(a3)
  0007BA  6728                 beq.b    loc_07E4
  0007BC  244f                 movea.l  a7, a2
  0007BE  7000                 moveq    #$0, d0
  0007C0  6102                 bsr.b    EraseBarArea
  0007C2  7002                 moveq    #$2, d0

EraseBarArea:
  0007C4  2800                 move.l   d0, d4
  0007C6  2f2b0004             move.l   $4(a3), -(a7)
  0007CA  2f13                 move.l   (a3), -(a7)
  0007CC  244f                 movea.l  a7, a2
  0007CE  610001f8             bsr.w    ScrollBarRect
  0007D2  4444                 neg.w    d4
  0007D4  067200104006         addi.w   #$10, $6(a2, d4.w)
  0007DA  2f0a                 move.l   a2, -(a7)
  0007DC  a8a3                 _EraseRect                               ; trap $A8A3
  0007DE  2f0a                 move.l   a2, -(a7)
  0007E0  a928                 _InvalRect                               ; trap $A928
  0007E2  504f                 addq.w   #$8, a7

loc_07E4:
  0007E4  4e75                 rts

PlaceScrollBar:
  0007E6  2f2b0004             move.l   $4(a3), -(a7)
  0007EA  2f13                 move.l   (a3), -(a7)
  0007EC  244f                 movea.l  a7, a2
  0007EE  610001d8             bsr.w    ScrollBarRect
  0007F2  4a84                 tst.l    d4
  0007F4  660e                 bne.b    loc_0804
  0007F6  082b00010026         btst.b   #$1, $26(a3)
  0007FC  6728                 beq.b    loc_0826
  0007FE  2f0a                 move.l   a2, -(a7)
  000800  a8a3                 _EraseRect                               ; trap $A8A3
  000802  6022                 bra.b    loc_0826

loc_0804:
  000804  2f04                 move.l   d4, -(a7)
  000806  a958                 _HideControl                             ; trap $A958
  000808  2f04                 move.l   d4, -(a7)
  00080A  2f12                 move.l   (a2), -(a7)
  00080C  a959                 _MoveControl                             ; trap $A959
  00080E  2f04                 move.l   d4, -(a7)
  000810  202a0004             move.l   $4(a2), d0
  000814  906a0002             sub.w    $2(a2), d0
  000818  3f00                 move.w   d0, -(a7)
  00081A  4840                 swap     d0
  00081C  9052                 sub.w    (a2), d0
  00081E  3f00                 move.w   d0, -(a7)
  000820  a95c                 _SizeControl                             ; trap $A95C
  000822  2f04                 move.l   d4, -(a7)
  000824  a957                 _ShowControl                             ; trap $A957

loc_0826:
  000826  2f0a                 move.l   a2, -(a7)
  000828  a92a                 _ValidRect                               ; trap $A92A
  00082A  504f                 addq.w   #$8, a7
  00082C  4e75                 rts

Pack0_LDoDraw:
  00082E  6100f83e             bsr.w    EnterList
  000832  08eb00030026         bset.b   #$3, $26(a3)
  000838  4a2e000c             tst.b    $c(a6)
  00083C  670c                 beq.b    loc_084A
  00083E  08ab00030026         bclr.b   #$3, $26(a3)
  000844  2f0c                 move.l   a4, -(a7)
  000846  6100f8a8             bsr.w    UpdateScrollBars

loc_084A:
  00084A  6000f94a             bra.w    loc_0196

Pack0_LNew:
  00084E  4e56ffdc             link.w   a6, #$ffdc
  000852  48e77f78             movem.l  d1-d7/a1-a4, -(a7)
  000856  42ae0022             clr.l    $22(a6)
  00085A  246e001a             movea.l  $1a(a6), a2
  00085E  7000                 moveq    #$0, d0
  000860  7200                 moveq    #$0, d1
  000862  302a0006             move.w   $6(a2), d0
  000866  906a0002             sub.w    $2(a2), d0
  00086A  322a0004             move.w   $4(a2), d1
  00086E  9252                 sub.w    (a2), d1
  000870  c0c1                 mulu.w   d1, d0
  000872  e348                 lsl.w    #$1, d0
  000874  2e00                 move.l   d0, d7
  000876  068000000058         addi.l   #$58, d0
  00087C  a322                 _NewHandleClear                          ; trap $A322
  00087E  2848                 movea.l  a0, a4
  000880  2654                 movea.l  (a4), a3
  000882  276e00100008         move.l   $10(a6), $8(a3)
  000888  6100f7e0             bsr.w    EnterListFromLNew
  00088C  275a0048             move.l   (a2)+, $48(a3)
  000890  2752004c             move.l   (a2), $4c(a3)
  000894  37470054             move.w   d7, $54(a3)
  000898  45d3                 lea.l    (a3), a2
  00089A  226e001e             movea.l  $1e(a6), a1
  00089E  24d9                 move.l   (a1)+, (a2)+
  0008A0  24d1                 move.l   (a1), (a2)+
  0008A2  7e00                 moveq    #$0, d7
  0008A4  7c00                 moveq    #$0, d6
  0008A6  3e2e0016             move.w   $16(a6), d7
  0008AA  3c2e0018             move.w   $18(a6), d6
  0008AE  42ab000c             clr.l    $c(a3)
  0008B2  514f                 subq.w   #$8, a7
  0008B4  2f0f                 move.l   a7, -(a7)
  0008B6  a88b                 _GetFontInfo                             ; trap $A88B
  0008B8  226e001a             movea.l  $1a(a6), a1
  0008BC  4a47                 tst.w    d7
  0008BE  660a                 bne.b    loc_08CA
  0008C0  3e17                 move.w   (a7), d7
  0008C2  de6f0002             add.w    $2(a7), d7
  0008C6  de6f0006             add.w    $6(a7), d7

loc_08CA:
  0008CA  4a46                 tst.w    d6
  0008CC  6618                 bne.b    loc_08E6
  0008CE  206e001e             movea.l  $1e(a6), a0
  0008D2  3c280006             move.w   $6(a0), d6
  0008D6  9c680002             sub.w    $2(a0), d6
  0008DA  30290006             move.w   $6(a1), d0
  0008DE  90690002             sub.w    $2(a1), d0
  0008E2  6702                 beq.b    loc_08E6
  0008E4  8cc0                 divu.w   d0, d6

loc_08E6:
  0008E6  504f                 addq.w   #$8, a7
  0008E8  27510014             move.l   (a1), $14(a3)
  0008EC  3f06                 move.w   d6, -(a7)
  0008EE  3f07                 move.w   d7, -(a7)
  0008F0  2f0c                 move.l   a4, -(a7)
  0008F2  3f3c0014             move.w   #$14, -(a7)
  0008F6  a9e7                 _Pack0                                   ; trap $A9E7  LCellSize
  0008F8  177c00010025         move.b   #$1, $25(a3)
  0008FE  1f2e000e             move.b   $e(a6), -(a7)
  000902  2f0c                 move.l   a4, -(a7)
  000904  3f3c002c             move.w   #$2c, -(a7)
  000908  a9e7                 _Pack0                                   ; trap $A9E7  LSetDrawingMode
  00090A  4a2e000c             tst.b    $c(a6)
  00090E  6706                 beq.b    loc_0916
  000910  08eb00010026         bset.b   #$1, $26(a3)

loc_0916:
  000916  4a2e000a             tst.b    $a(a6)
  00091A  6712                 beq.b    loc_092E
  00091C  7000                 moveq    #$0, d0
  00091E  594f                 subq.w   #$4, a7
  000920  61000070             bsr.w    NewScrollBar
  000924  275f0020             move.l   (a7)+, $20(a3)
  000928  08eb00000027         bset.b   #$0, $27(a3)

loc_092E:
  00092E  4a2e0008             tst.b    $8(a6)
  000932  6712                 beq.b    loc_0946
  000934  7002                 moveq    #$2, d0
  000936  594f                 subq.w   #$4, a7
  000938  61000058             bsr.w    NewScrollBar
  00093C  275f001c             move.l   (a7)+, $1c(a3)
  000940  08eb00010027         bset.b   #$1, $27(a3)

loc_0946:
  000946  2f0c                 move.l   a4, -(a7)
  000948  6100f7a6             bsr.w    UpdateScrollBars
  00094C  46ab0038             not.l    $38(a3)
  000950  4280                 clr.l    d0
  000952  a322                 _NewHandleClear                          ; trap $A322
  000954  2008                 move.l   a0, d0
  000956  6732                 beq.b    loc_098A
  000958  27480050             move.l   a0, $50(a3)
  00095C  362e0014             move.w   $14(a6), d3
  000960  594f                 subq.w   #$4, a7
  000962  2f3c4c444546         move.l   #$4c444546, -(a7)
  000968  3f03                 move.w   d3, -(a7)
  00096A  a9a0                 _GetResource                             ; trap $A9A0
  00096C  275f0040             move.l   (a7)+, $40(a3)
  000970  6100fd6a             bsr.w    LockDefProc
  000974  6710                 beq.b    loc_0986
  000976  4267                 clr.w    -(a7)
  000978  9ffc0000000e         suba.l   #$e, a7
  00097E  2f0c                 move.l   a4, -(a7)
  000980  4e90                 jsr      (a0)
  000982  6100fd6e             bsr.w    UnlockDefProc

loc_0986:
  000986  2d4c0022             move.l   a4, $22(a6)

loc_098A:
  00098A  303c001a             move.w   #$1a, d0
  00098E  6000f714             bra.w    loc_00A4

NewScrollBar:
  000992  246e001e             movea.l  $1e(a6), a2
  000996  2f2a0004             move.l   $4(a2), -(a7)
  00099A  2f12                 move.l   (a2), -(a7)
  00099C  244f                 movea.l  a7, a2
  00099E  6128                 bsr.b    ScrollBarRect
  0009A0  594f                 subq.w   #$4, a7
  0009A2  2f2b0008             move.l   $8(a3), -(a7)
  0009A6  2f0a                 move.l   a2, -(a7)
  0009A8  426efff0             clr.w    -$10(a6)
  0009AC  486efff0             pea.l    -$10(a6)
  0009B0  1f2e000e             move.b   $e(a6), -(a7)
  0009B4  42a7                 clr.l    -(a7)
  0009B6  4267                 clr.w    -(a7)
  0009B8  3f3c0010             move.w   #$10, -(a7)
  0009BC  42a7                 clr.l    -(a7)
  0009BE  a954                 _NewControl                              ; trap $A954
  0009C0  2f5f000c             move.l   (a7)+, $c(a7)
  0009C4  504f                 addq.w   #$8, a7
  0009C6  4e75                 rts

ScrollBarRect:
  0009C8  32320004             move.w   $4(a2, d0.w), d1
  0009CC  5241                 addq.w   #$1, d1
  0009CE  35810000             move.w   d1, (a2, d0.w)
  0009D2  0641000e             addi.w   #$e, d1
  0009D6  35810004             move.w   d1, $4(a2, d0.w)
  0009DA  2f0a                 move.l   a2, -(a7)
  0009DC  2f3cffffffff         move.l   #$ffffffff, -(a7)
  0009E2  a8a9                 _InsetRect                               ; trap $A8A9
  0009E4  4e75                 rts

Pack0_LDispose:
  0009E6  6100f686             bsr.w    EnterList
  0009EA  6108                 bsr.b    DisposeList
  0009EC  42ae0008             clr.l    $8(a6)
  0009F0  6000f812             bra.w    loc_0204

DisposeList:
  0009F4  6100fce6             bsr.w    LockDefProc
  0009F8  6714                 beq.b    loc_0A0E
  0009FA  3f3c0003             move.w   #$3, -(a7)
  0009FE  42a7                 clr.l    -(a7)
  000A00  42a7                 clr.l    -(a7)
  000A02  42a7                 clr.l    -(a7)
  000A04  4267                 clr.w    -(a7)
  000A06  2f0c                 move.l   a4, -(a7)
  000A08  4e90                 jsr      (a0)
  000A0A  6100fce6             bsr.w    UnlockDefProc

loc_0A0E:
  000A0E  206b0050             movea.l  $50(a3), a0
  000A12  a023                 _DisposeHandle                           ; trap $A023
  000A14  202b0020             move.l   $20(a3), d0
  000A18  6704                 beq.b    loc_0A1E
  000A1A  2f00                 move.l   d0, -(a7)
  000A1C  a955                 _DisposeControl                          ; trap $A955

loc_0A1E:
  000A1E  202b001c             move.l   $1c(a3), d0
  000A22  6704                 beq.b    loc_0A28
  000A24  2f00                 move.l   d0, -(a7)
  000A26  a955                 _DisposeControl                          ; trap $A955

loc_0A28:
  000A28  204c                 movea.l  a4, a0
  000A2A  a023                 _DisposeHandle                           ; trap $A023
  000A2C  4e75                 rts

Pack0_LAddRow:
  000A2E  6100f63e             bsr.w    EnterList
  000A32  7c02                 moveq    #$2, d6
  000A34  6006                 bra.b    AddCells

Pack0_LAddColumn:
  000A36  6100f636             bsr.w    EnterList
  000A3A  7c00                 moveq    #$0, d6

AddCells:
  000A3C  2a06                 move.l   d6, d5
  000A3E  4445                 neg.w    d5
  000A40  4847                 swap     d7
  000A42  3033504e             move.w   $4e(a3, d5.w), d0
  000A46  be73504a             cmp.w    $4a(a3, d5.w), d7
  000A4A  6d04                 blt.b    loc_0A50
  000A4C  be40                 cmp.w    d0, d7
  000A4E  6f02                 ble.b    loc_0A52

loc_0A50:
  000A50  3e00                 move.w   d0, d7

loc_0A52:
  000A52  3d470010             move.w   d7, $10(a6)
  000A56  4847                 swap     d7
  000A58  3833604c             move.w   $4c(a3, d6.w), d4
  000A5C  3e336048             move.w   $48(a3, d6.w), d7
  000A60  3604                 move.w   d4, d3
  000A62  9647                 sub.w    d7, d3
  000A64  48c3                 ext.l    d3
  000A66  c6ee000e             mulu.w   $e(a6), d3
  000A6A  6162                 bsr.b    ResizeList
  000A6C  302e000e             move.w   $e(a6), d0
  000A70  d173504e             add.w    d0, $4e(a3, d5.w)
  000A74  6050                 bra.b    loc_0AC6

loc_0A76:
  000A76  4a46                 tst.w    d6
  000A78  6602                 bne.b    loc_0A7C
  000A7A  4847                 swap     d7

loc_0A7C:
  000A7C  610005ac             bsr.w    CellIndex
  000A80  41f33056             lea.l    $56(a3, d3.w), a0
  000A84  2248                 movea.l  a0, a1
  000A86  322e000e             move.w   $e(a6), d1
  000A8A  48c1                 ext.l    d1
  000A8C  e381                 asl.l    #$1, d1
  000A8E  d3c1                 adda.l   d1, a1
  000A90  302b0054             move.w   $54(a3), d0
  000A94  5440                 addq.w   #$2, d0
  000A96  9043                 sub.w    d3, d0
  000A98  48c0                 ext.l    d0
  000A9A  d36b0054             add.w    d1, $54(a3)
  000A9E  a02e                 _BlockMove                               ; trap $A02E
  000AA0  204b                 movea.l  a3, a0
  000AA2  48c3                 ext.l    d3
  000AA4  d1c3                 adda.l   d3, a0
  000AA6  302e000e             move.w   $e(a6), d0
  000AAA  e340                 asl.w    #$1, d0
  000AAC  32300056             move.w   $56(a0, d0.w), d1
  000AB0  0881000f             bclr.b   #$f, d1
  000AB4  6004                 bra.b    loc_0ABA

loc_0AB6:
  000AB6  31810056             move.w   d1, $56(a0, d0.w)

loc_0ABA:
  000ABA  5540                 subq.w   #$2, d0
  000ABC  6af8                 bpl.b    loc_0AB6
  000ABE  4a46                 tst.w    d6
  000AC0  6602                 bne.b    loc_0AC4
  000AC2  4847                 swap     d7

loc_0AC4:
  000AC4  5247                 addq.w   #$1, d7

loc_0AC6:
  000AC6  be44                 cmp.w    d4, d7
  000AC8  6dac                 blt.b    loc_0A76
  000ACA  600000fc             bra.w    RedrawFrom

ResizeList:
  000ACE  204c                 movea.l  a4, a0
  000AD0  a02a                 _HUnlock                                 ; trap $A02A
  000AD2  a025                 _GetHandleSize                           ; trap $A025
  000AD4  d043                 add.w    d3, d0
  000AD6  d043                 add.w    d3, d0
  000AD8  48c0                 ext.l    d0
  000ADA  a024                 _SetHandleSize                           ; trap $A024
  000ADC  a029                 _HLock                                   ; trap $A029
  000ADE  2654                 movea.l  (a4), a3
  000AE0  4e75                 rts

HomeVisible:
  000AE2  202b0048             move.l   $48(a3), d0
  000AE6  906b0016             sub.w    $16(a3), d0
  000AEA  4840                 swap     d0
  000AEC  906b0014             sub.w    $14(a3), d0
  000AF0  4840                 swap     d0
  000AF2  486b0014             pea.l    $14(a3)
  000AF6  2f00                 move.l   d0, -(a7)
  000AF8  a8a8                 _OffsetRect                              ; trap $A8A8
  000AFA  4e75                 rts

Pack0_LDelRow:
  000AFC  6100f570             bsr.w    EnterList
  000B00  7c02                 moveq    #$2, d6
  000B02  6006                 bra.b    DeleteCells

Pack0_LDelColumn:
  000B04  6100f568             bsr.w    EnterList
  000B08  7c00                 moveq    #$0, d6

DeleteCells:
  000B0A  2a06                 move.l   d6, d5
  000B0C  4445                 neg.w    d5
  000B0E  3007                 move.w   d7, d0
  000B10  6b00011a             bmi.w    loc_0C2C
  000B14  6604                 bne.b    loc_0B1A
  000B16  7e00                 moveq    #$0, d7
  000B18  6016                 bra.b    loc_0B30

loc_0B1A:
  000B1A  4847                 swap     d7
  000B1C  3233504e             move.w   $4e(a3, d5.w), d1
  000B20  3433504a             move.w   $4a(a3, d5.w), d2
  000B24  b447                 cmp.w    d7, d2
  000B26  6614                 bne.b    loc_0B3C
  000B28  3601                 move.w   d1, d3
  000B2A  9642                 sub.w    d2, d3
  000B2C  b043                 cmp.w    d3, d0
  000B2E  6d0c                 blt.b    loc_0B3C

loc_0B30:
  000B30  610000fe             bsr.w    DeleteAllCells
  000B34  61ac                 bsr.b    HomeVisible
  000B36  4847                 swap     d7
  000B38  6000008e             bra.w    RedrawFrom

loc_0B3C:
  000B3C  be42                 cmp.w    d2, d7
  000B3E  6d0000ec             blt.w    loc_0C2C
  000B42  be41                 cmp.w    d1, d7
  000B44  6c0000e6             bge.w    loc_0C2C
  000B48  3607                 move.w   d7, d3
  000B4A  d640                 add.w    d0, d3
  000B4C  b641                 cmp.w    d1, d3
  000B4E  6f06                 ble.b    loc_0B56
  000B50  9247                 sub.w    d7, d1
  000B52  3d41000e             move.w   d1, $e(a6)

loc_0B56:
  000B56  1f2b0026             move.b   $26(a3), -(a7)
  000B5A  08eb00030026         bset.b   #$3, $26(a3)
  000B60  4847                 swap     d7
  000B62  3e33604c             move.w   $4c(a3, d6.w), d7
  000B66  38336048             move.w   $48(a3, d6.w), d4
  000B6A  603c                 bra.b    loc_0BA8

loc_0B6C:
  000B6C  346e000e             movea.w  $e(a6), a2
  000B70  4a46                 tst.w    d6
  000B72  6602                 bne.b    loc_0B76
  000B74  4847                 swap     d7

loc_0B76:
  000B76  2f07                 move.l   d7, -(a7)
  000B78  2f0c                 move.l   a4, -(a7)
  000B7A  3f3c001c             move.w   #$1c, -(a7)
  000B7E  a9e7                 _Pack0                                   ; trap $A9E7  LClrCell
  000B80  610004a8             bsr.w    CellIndex
  000B84  43f33056             lea.l    $56(a3, d3.w), a1
  000B88  2049                 movea.l  a1, a0
  000B8A  5488                 addq.l   #$2, a0
  000B8C  302b0054             move.w   $54(a3), d0
  000B90  556b0054             subq.w   #$2, $54(a3)
  000B94  9043                 sub.w    d3, d0
  000B96  48c0                 ext.l    d0
  000B98  a02e                 _BlockMove                               ; trap $A02E
  000B9A  94fc0001             suba.w   #$1, a2
  000B9E  300a                 move.w   a2, d0
  000BA0  66d4                 bne.b    loc_0B76
  000BA2  4a46                 tst.w    d6
  000BA4  6602                 bne.b    loc_0BA8
  000BA6  4847                 swap     d7

loc_0BA8:
  000BA8  5347                 subq.w   #$1, d7
  000BAA  be44                 cmp.w    d4, d7
  000BAC  6cbe                 bge.b    loc_0B6C
  000BAE  175f0026             move.b   (a7)+, $26(a3)
  000BB2  302e000e             move.w   $e(a6), d0
  000BB6  9173504e             sub.w    d0, $4e(a3, d5.w)
  000BBA  3604                 move.w   d4, d3
  000BBC  9673604c             sub.w    $4c(a3, d6.w), d3
  000BC0  48c3                 ext.l    d3
  000BC2  c7c0                 muls.w   d0, d3
  000BC4  6100ff08             bsr.w    ResizeList

RedrawFrom:
  000BC8  082b00030026         btst.b   #$3, $26(a3)
  000BCE  665c                 bne.b    loc_0C2C
  000BD0  45eeffe4             lea.l    -$1c(a6), a2
  000BD4  24ab0014             move.l   $14(a3), (a2)
  000BD8  256b00180004         move.l   $18(a3), $4(a2)
  000BDE  61000110             bsr.w    ClampVisible
  000BE2  6606                 bne.b    loc_0BEA
  000BE4  50c0                 st.b     d0
  000BE6  61000158             bsr.w    ScrollVisible

loc_0BEA:
  000BEA  24ab0014             move.l   $14(a3), (a2)
  000BEE  4847                 swap     d7
  000BF0  be725002             cmp.w    $2(a2, d5.w), d7
  000BF4  6f04                 ble.b    loc_0BFA
  000BF6  35875002             move.w   d7, $2(a2, d5.w)

loc_0BFA:
  000BFA  2f0a                 move.l   a2, -(a7)
  000BFC  2f12                 move.l   (a2), -(a7)
  000BFE  2f0c                 move.l   a4, -(a7)
  000C00  3f3c004c             move.w   #$4c, -(a7)
  000C04  a9e7                 _Pack0                                   ; trap $A9E7  LRect
  000C06  256b00040004         move.l   $4(a3), $4(a2)
  000C0C  594f                 subq.w   #$4, a7
  000C0E  a8d8                 _NewRgn                                  ; trap $A8D8
  000C10  2f17                 move.l   (a7), -(a7)
  000C12  2f17                 move.l   (a7), -(a7)
  000C14  2f0a                 move.l   a2, -(a7)
  000C16  a8df                 _RectRgn                                 ; trap $A8DF
  000C18  2f17                 move.l   (a7), -(a7)
  000C1A  a8d4                 _EraseRgn                                ; trap $A8D4
  000C1C  2f0c                 move.l   a4, -(a7)
  000C1E  3f3c0064             move.w   #$64, -(a7)
  000C22  a9e7                 _Pack0                                   ; trap $A9E7  LUpdate
  000C24  a8d9                 _DisposeRgn                              ; trap $A8D9
  000C26  2f0c                 move.l   a4, -(a7)
  000C28  6100f4c6             bsr.w    UpdateScrollBars

loc_0C2C:
  000C2C  6000fa26             bra.w    loc_0654

DeleteAllCells:
  000C30  204c                 movea.l  a4, a0
  000C32  7058                 moveq    #$58, d0
  000C34  a024                 _SetHandleSize                           ; trap $A024
  000C36  3033504a             move.w   $4a(a3, d5.w), d0
  000C3A  3780504e             move.w   d0, $4e(a3, d5.w)
  000C3E  206b0050             movea.l  $50(a3), a0
  000C42  7000                 moveq    #$0, d0
  000C44  a024                 _SetHandleSize                           ; trap $A024
  000C46  42ab0054             clr.l    $54(a3)
  000C4A  4e75                 rts

Pack0_LRect:
  000C4C  6100f420             bsr.w    EnterList
  000C50  226e0010             movea.l  $10(a6), a1
  000C54  2293                 move.l   (a3), (a1)
  000C56  4847                 swap     d7
  000C58  3007                 move.w   d7, d0
  000C5A  906b0014             sub.w    $14(a3), d0
  000C5E  c0eb0010             mulu.w   $10(a3), d0
  000C62  d151                 add.w    d0, (a1)
  000C64  3011                 move.w   (a1), d0
  000C66  d06b0010             add.w    $10(a3), d0
  000C6A  33400004             move.w   d0, $4(a1)
  000C6E  4847                 swap     d7
  000C70  3007                 move.w   d7, d0
  000C72  6d18                 blt.b    loc_0C8C
  000C74  906b0016             sub.w    $16(a3), d0
  000C78  c0eb0012             mulu.w   $12(a3), d0
  000C7C  d1690002             add.w    d0, $2(a1)
  000C80  30290002             move.w   $2(a1), d0
  000C84  d06b0012             add.w    $12(a3), d0
  000C88  33400006             move.w   d0, $6(a1)

loc_0C8C:
  000C8C  700c                 moveq    #$c, d0
  000C8E  6000f410             bra.w    LeaveList

PinPoint:
  000C92  205f                 movea.l  (a7)+, a0
  000C94  201f                 move.l   (a7)+, d0
  000C96  225f                 movea.l  (a7)+, a1
  000C98  2e80                 move.l   d0, (a7)
  000C9A  b0690002             cmp.w    $2(a1), d0
  000C9E  6c06                 bge.b    loc_0CA6
  000CA0  3f6900020002         move.w   $2(a1), $2(a7)

loc_0CA6:
  000CA6  b0690006             cmp.w    $6(a1), d0
  000CAA  6f06                 ble.b    loc_0CB2
  000CAC  3f6900060002         move.w   $6(a1), $2(a7)

loc_0CB2:
  000CB2  4840                 swap     d0
  000CB4  b051                 cmp.w    (a1), d0
  000CB6  6c02                 bge.b    loc_0CBA
  000CB8  3e91                 move.w   (a1), (a7)

loc_0CBA:
  000CBA  b0690004             cmp.w    $4(a1), d0
  000CBE  6f04                 ble.b    loc_0CC4
  000CC0  3ea90004             move.w   $4(a1), (a7)

loc_0CC4:
  000CC4  4ed0                 jmp      (a0)

Pack0_LScroll:
  000CC6  6100f3a6             bsr.w    EnterList
  000CCA  2d6b0014ffe4         move.l   $14(a3), -$1c(a6)
  000CD0  2d6b0018ffe8         move.l   $18(a3), -$18(a6)
  000CD6  486effe4             pea.l    -$1c(a6)
  000CDA  2f07                 move.l   d7, -(a7)
  000CDC  a8a8                 _OffsetRect                              ; trap $A8A8
  000CDE  6110                 bsr.b    ClampVisible
  000CE0  660a                 bne.b    loc_0CEC
  000CE2  50c0                 st.b     d0
  000CE4  615a                 bsr.b    ScrollVisible
  000CE6  2f0c                 move.l   a4, -(a7)
  000CE8  6100f410             bsr.w    SetScrollBarValues

loc_0CEC:
  000CEC  6000f966             bra.w    loc_0654

ClampVisible:
  000CF0  6100f3c8             bsr.w    GetScrollExtent
  000CF4  48e70320             movem.l  d6-d7/a2, -(a7)
  000CF8  7c04                 moveq    #$4, d6
  000CFA  6118                 bsr.b    ClampCorner
  000CFC  7c00                 moveq    #$0, d6
  000CFE  6114                 bsr.b    ClampCorner
  000D00  554f                 subq.w   #$2, a7
  000D02  486effe4             pea.l    -$1c(a6)
  000D06  486b0014             pea.l    $14(a3)
  000D0A  a8a6                 _EqualRect                               ; trap $A8A6
  000D0C  4a1f                 tst.b    (a7)+

loc_0D0E:
  000D0E  4cdf04c0             movem.l  (a7)+, d6-d7/a2
  000D12  4e75                 rts

ClampCorner:
  000D14  594f                 subq.w   #$4, a7
  000D16  486effdc             pea.l    -$24(a6)
  000D1A  2f3660e4             move.l   -$1c(a6, d6.w), -(a7)
  000D1E  6100ff72             bsr.w    PinPoint
  000D22  2e1f                 move.l   (a7)+, d7
  000D24  beb660e4             cmp.l    -$1c(a6, d6.w), d7
  000D28  6714                 beq.b    loc_0D3E
  000D2A  486effe4             pea.l    -$1c(a6)
  000D2E  9e7660e6             sub.w    -$1a(a6, d6.w), d7
  000D32  4847                 swap     d7
  000D34  9e7660e4             sub.w    -$1c(a6, d6.w), d7
  000D38  4847                 swap     d7
  000D3A  2f07                 move.l   d7, -(a7)
  000D3C  a8a8                 _OffsetRect                              ; trap $A8A8

loc_0D3E:
  000D3E  4e75                 rts

ScrollVisible:
  000D40  48e70320             movem.l  d6-d7/a2, -(a7)
  000D44  663a                 bne.b    loc_0D80
  000D46  1f00                 move.b   d0, -(a7)
  000D48  594f                 subq.w   #$4, a7
  000D4A  a8d8                 _NewRgn                                  ; trap $A8D8
  000D4C  245f                 movea.l  (a7)+, a2
  000D4E  082b00030026         btst.b   #$3, $26(a3)
  000D54  660c                 bne.b    loc_0D62
  000D56  4853                 pea.l    (a3)
  000D58  6128                 bsr.b    ScrollDelta
  000D5A  2f00                 move.l   d0, -(a7)
  000D5C  2e17                 move.l   (a7), d7
  000D5E  2f0a                 move.l   a2, -(a7)
  000D60  a8ef                 _ScrollRect                              ; trap $A8EF

loc_0D62:
  000D62  276effe40014         move.l   -$1c(a6), $14(a3)
  000D68  276effe80018         move.l   -$18(a6), $18(a3)
  000D6E  4a1f                 tst.b    (a7)+
  000D70  670a                 beq.b    loc_0D7C
  000D72  2f0a                 move.l   a2, -(a7)
  000D74  2f0c                 move.l   a4, -(a7)
  000D76  3f3c0064             move.w   #$64, -(a7)
  000D7A  a9e7                 _Pack0                                   ; trap $A9E7  LUpdate

loc_0D7C:
  000D7C  2f0a                 move.l   a2, -(a7)
  000D7E  a8d9                 _DisposeRgn                              ; trap $A8D9

loc_0D80:
  000D80  608c                 bra.b    loc_0D0E

ScrollDelta:
  000D82  7000                 moveq    #$0, d0
  000D84  302b0016             move.w   $16(a3), d0
  000D88  906effe6             sub.w    -$1a(a6), d0
  000D8C  c0eb0012             mulu.w   $12(a3), d0
  000D90  3f00                 move.w   d0, -(a7)
  000D92  7000                 moveq    #$0, d0
  000D94  302b0014             move.w   $14(a3), d0
  000D98  906effe4             sub.w    -$1c(a6), d0
  000D9C  c0eb0010             mulu.w   $10(a3), d0
  000DA0  3f00                 move.w   d0, -(a7)
  000DA2  201f                 move.l   (a7)+, d0
  000DA4  4e75                 rts

Pack0_LUpdate:
  000DA6  6100f2c6             bsr.w    EnterList
  000DAA  3c2b0014             move.w   $14(a3), d6
  000DAE  382b0018             move.w   $18(a3), d4
  000DB2  3a2b001a             move.w   $1a(a3), d5
  000DB6  6036                 bra.b    loc_0DEE

loc_0DB8:
  000DB8  362b0016             move.w   $16(a3), d3
  000DBC  602a                 bra.b    loc_0DE8

loc_0DBE:
  000DBE  3e06                 move.w   d6, d7
  000DC0  4847                 swap     d7
  000DC2  3e03                 move.w   d3, d7
  000DC4  486effe4             pea.l    -$1c(a6)
  000DC8  2f07                 move.l   d7, -(a7)
  000DCA  2f0c                 move.l   a4, -(a7)
  000DCC  3f3c004c             move.w   #$4c, -(a7)
  000DD0  a9e7                 _Pack0                                   ; trap $A9E7  LRect
  000DD2  554f                 subq.w   #$2, a7
  000DD4  486effe4             pea.l    -$1c(a6)
  000DD8  2f2e000c             move.l   $c(a6), -(a7)
  000DDC  6136                 bsr.b    RectMeetsRgn
  000DDE  4a1f                 tst.b    (a7)+
  000DE0  6704                 beq.b    loc_0DE6
  000DE2  6100f876             bsr.w    SendDrawMsg

loc_0DE6:
  000DE6  5243                 addq.w   #$1, d3

loc_0DE8:
  000DE8  b645                 cmp.w    d5, d3
  000DEA  6dd2                 blt.b    loc_0DBE
  000DEC  5246                 addq.w   #$1, d6

loc_0DEE:
  000DEE  bc44                 cmp.w    d4, d6
  000DF0  6dc6                 blt.b    loc_0DB8
  000DF2  4a2b0025             tst.b    $25(a3)
  000DF6  6606                 bne.b    loc_0DFE
  000DF8  6100f3a2             bsr.w    HideScrollBars
  000DFC  6012                 bra.b    loc_0E10

loc_0DFE:
  000DFE  2f0c                 move.l   a4, -(a7)
  000E00  6100f2ee             bsr.w    UpdateScrollBars
  000E04  246b0020             movea.l  $20(a3), a2
  000E08  6144                 bsr.b    RedrawBarInRgn
  000E0A  246b001c             movea.l  $1c(a3), a2
  000E0E  613e                 bsr.b    RedrawBarInRgn

loc_0E10:
  000E10  6000f842             bra.w    loc_0654

RectMeetsRgn:
  000E14  4e560000             link.w   a6, #$0
  000E18  426e0010             clr.w    $10(a6)
  000E1C  594f                 subq.w   #$4, a7
  000E1E  a8d8                 _NewRgn                                  ; trap $A8D8
  000E20  2f17                 move.l   (a7), -(a7)
  000E22  2f2e000c             move.l   $c(a6), -(a7)
  000E26  a8df                 _RectRgn                                 ; trap $A8DF
  000E28  2f17                 move.l   (a7), -(a7)
  000E2A  2f2e0008             move.l   $8(a6), -(a7)
  000E2E  2f2f0004             move.l   $4(a7), -(a7)
  000E32  a8e4                 _SectRgn                                 ; trap $A8E4
  000E34  554f                 subq.w   #$2, a7
  000E36  2f2f0002             move.l   $2(a7), -(a7)
  000E3A  a8e2                 _EmptyRgn                                ; trap $A8E2
  000E3C  4a1f                 tst.b    (a7)+
  000E3E  6606                 bne.b    loc_0E46
  000E40  3d7c10000010         move.w   #$1000, $10(a6)

loc_0E46:
  000E46  a8d9                 _DisposeRgn                              ; trap $A8D9
  000E48  7008                 moveq    #$8, d0
  000E4A  6000f7e0             bra.w    loc_062C

RedrawBarInRgn:
  000E4E  200a                 move.l   a2, d0
  000E50  672c                 beq.b    loc_0E7E
  000E52  082b00030026         btst.b   #$3, $26(a3)
  000E58  6624                 bne.b    loc_0E7E
  000E5A  554f                 subq.w   #$2, a7
  000E5C  2052                 movea.l  (a2), a0
  000E5E  48680008             pea.l    $8(a0)
  000E62  2f2e000c             move.l   $c(a6), -(a7)
  000E66  61ac                 bsr.b    RectMeetsRgn
  000E68  4a1f                 tst.b    (a7)+
  000E6A  6712                 beq.b    loc_0E7E
  000E6C  2052                 movea.l  (a2), a0
  000E6E  42280010             clr.b    $10(a0)
  000E72  2f0a                 move.l   a2, -(a7)
  000E74  a957                 _ShowControl                             ; trap $A957
  000E76  2052                 movea.l  (a2), a0
  000E78  48680008             pea.l    $8(a0)
  000E7C  a92a                 _ValidRect                               ; trap $A92A

loc_0E7E:
  000E7E  4e75                 rts

ForEachSelected:
  000E80  48e71900             movem.l  d3-d4/d7, -(a7)
  000E84  7600                 moveq    #$0, d3
  000E86  382b0054             move.w   $54(a3), d4
  000E8A  600a                 bra.b    loc_0E96

loc_0E8C:
  000E8C  4a333056             tst.b    $56(a3, d3.w)
  000E90  6a02                 bpl.b    loc_0E94
  000E92  4e92                 jsr      (a2)

loc_0E94:
  000E94  5443                 addq.w   #$2, d3

loc_0E96:
  000E96  b644                 cmp.w    d4, d3
  000E98  6ff2                 ble.b    loc_0E8C
  000E9A  4cdf0098             movem.l  (a7)+, d3-d4/d7
  000E9E  4e75                 rts

RedrawSelected:
  000EA0  082b00030026         btst.b   #$3, $26(a3)
  000EA6  6626                 bne.b    loc_0ECE
  000EA8  6126                 bsr.b    CallLDraw
  000EAA  486effe4             pea.l    -$1c(a6)
  000EAE  2f07                 move.l   d7, -(a7)
  000EB0  2f0c                 move.l   a4, -(a7)
  000EB2  3f3c004c             move.w   #$4c, -(a7)
  000EB6  a9e7                 _Pack0                                   ; trap $A9E7  LRect
  000EB8  554f                 subq.w   #$2, a7
  000EBA  4853                 pea.l    (a3)
  000EBC  486effe4             pea.l    -$1c(a6)
  000EC0  2f17                 move.l   (a7), -(a7)
  000EC2  a8aa                 _SectRect                                ; trap $A8AA
  000EC4  4a1f                 tst.b    (a7)+
  000EC6  6706                 beq.b    loc_0ECE
  000EC8  486effe4             pea.l    -$1c(a6)
  000ECC  a92a                 _ValidRect                               ; trap $A92A

loc_0ECE:
  000ECE  4e75                 rts

CallLDraw:
  000ED0  6100016c             bsr.w    IndexToCell
  000ED4  2f07                 move.l   d7, -(a7)
  000ED6  2f0c                 move.l   a4, -(a7)
  000ED8  3f3c0030             move.w   #$30, -(a7)
  000EDC  a9e7                 _Pack0                                   ; trap $A9E7  LDraw
  000EDE  4e75                 rts

DeselectCell:
  000EE0  08b300073056         bclr.b   #$7, $56(a3, d3.w)
  000EE6  61000156             bsr.w    IndexToCell

HiliteCellAt:
  000EEA  2f07                 move.l   d7, -(a7)
  000EEC  2f0c                 move.l   a4, -(a7)
  000EEE  6100f744             bsr.w    HiliteCell
  000EF2  4e75                 rts

Pack0_LSetSelect:
  000EF4  6100f178             bsr.w    EnterList
  000EF8  610000ea             bsr.w    GetCellInfo
  000EFC  6734                 beq.b    loc_0F32
  000EFE  082b00010024         btst.b   #$1, $24(a3)
  000F04  6706                 beq.b    loc_0F0C
  000F06  4a6efff0             tst.w    -$10(a6)
  000F0A  6726                 beq.b    loc_0F32

loc_0F0C:
  000F0C  6100011c             bsr.w    CellIndex
  000F10  4a2e0010             tst.b    $10(a6)
  000F14  660a                 bne.b    loc_0F20
  000F16  08b300073056         bclr.b   #$7, $56(a3, d3.w)
  000F1C  6714                 beq.b    loc_0F32
  000F1E  6008                 bra.b    loc_0F28

loc_0F20:
  000F20  08f300073056         bset.b   #$7, $56(a3, d3.w)
  000F26  660a                 bne.b    loc_0F32

loc_0F28:
  000F28  082b00030026         btst.b   #$3, $26(a3)
  000F2E  6602                 bne.b    loc_0F32
  000F30  61b8                 bsr.b    HiliteCellAt

loc_0F32:
  000F32  6000f5c6             bra.w    loc_04FA

Pack0_LGetSelect:
  000F36  6100f136             bsr.w    EnterList
  000F3A  426e0012             clr.w    $12(a6)
  000F3E  2447                 movea.l  d7, a2
  000F40  2e12                 move.l   (a2), d7
  000F42  610000a0             bsr.w    GetCellInfo
  000F46  6730                 beq.b    loc_0F78
  000F48  362effec             move.w   -$14(a6), d3
  000F4C  4a2e0010             tst.b    $10(a6)
  000F50  660e                 bne.b    loc_0F60
  000F52  4a333056             tst.b    $56(a3, d3.w)
  000F56  6a20                 bpl.b    loc_0F78

loc_0F58:
  000F58  3d7c01000012         move.w   #$100, $12(a6)
  000F5E  6018                 bra.b    loc_0F78

loc_0F60:
  000F60  382b0054             move.w   $54(a3), d4

loc_0F64:
  000F64  4a333056             tst.b    $56(a3, d3.w)
  000F68  6a08                 bpl.b    loc_0F72
  000F6A  610000d2             bsr.w    IndexToCell
  000F6E  2487                 move.l   d7, (a2)
  000F70  60e6                 bra.b    loc_0F58

loc_0F72:
  000F72  5443                 addq.w   #$2, d3
  000F74  b843                 cmp.w    d3, d4
  000F76  66ec                 bne.b    loc_0F64

loc_0F78:
  000F78  6000f580             bra.w    loc_04FA

Pack0_LNextCell:
  000F7C  6100f0f0             bsr.w    EnterList
  000F80  2447                 movea.l  d7, a2
  000F82  2e12                 move.l   (a2), d7
  000F84  6100005e             bsr.w    GetCellInfo
  000F88  6724                 beq.b    loc_0FAE
  000F8A  4a2e0012             tst.b    $12(a6)
  000F8E  670c                 beq.b    loc_0F9C
  000F90  5247                 addq.w   #$1, d7
  000F92  be6b004e             cmp.w    $4e(a3), d7
  000F96  6d20                 blt.b    loc_0FB8
  000F98  3e2b004a             move.w   $4a(a3), d7

loc_0F9C:
  000F9C  4a2e0010             tst.b    $10(a6)
  000FA0  670c                 beq.b    loc_0FAE
  000FA2  4847                 swap     d7
  000FA4  5247                 addq.w   #$1, d7
  000FA6  be6b004c             cmp.w    $4c(a3), d7
  000FAA  6d0a                 blt.b    loc_0FB6
  000FAC  4847                 swap     d7

loc_0FAE:
  000FAE  426e0014             clr.w    $14(a6)
  000FB2  6000000a             bra.w    loc_0FBE

loc_0FB6:
  000FB6  4847                 swap     d7

loc_0FB8:
  000FB8  3d7c01000014         move.w   #$100, $14(a6)

loc_0FBE:
  000FBE  2487                 move.l   d7, (a2)
  000FC0  6000fcca             bra.w    loc_0C8C

Pack0_LFind:
  000FC4  6100f0a8             bsr.w    EnterList
  000FC8  6138                 bsr.b    LocateCell
  000FCA  4a04                 tst.b    d4
  000FCC  6604                 bne.b    loc_0FD2
  000FCE  7cff                 moveq    #$ff, d6
  000FD0  7aff                 moveq    #$ff, d5

loc_0FD2:
  000FD2  226e0010             movea.l  $10(a6), a1
  000FD6  3286                 move.w   d6, (a1)
  000FD8  226e0014             movea.l  $14(a6), a1
  000FDC  3285                 move.w   d5, (a1)

loc_0FDE:
  000FDE  7010                 moveq    #$10, d0
  000FE0  6000f0be             bra.w    LeaveList

GetCellInfo:
  000FE4  48e77f78             movem.l  d1-d7/a1-a4, -(a7)
  000FE8  61000018             bsr.w    LocateCell
  000FEC  3d46fff0             move.w   d6, -$10(a6)
  000FF0  3d45fff4             move.w   d5, -$c(a6)
  000FF4  3d43ffec             move.w   d3, -$14(a6)
  000FF8  1d44fff8             move.b   d4, -$8(a6)
  000FFC  4cdf1efe             movem.l  (a7)+, d1-d7/a1-a4
  001000  4e75                 rts

LocateCell:
  001002  7a00                 moveq    #$0, d5
  001004  7c00                 moveq    #$0, d6
  001006  554f                 subq.w   #$2, a7
  001008  2f07                 move.l   d7, -(a7)
  00100A  486b0048             pea.l    $48(a3)
  00100E  a8ad                 _PtInRect                                ; trap $A8AD
  001010  181f                 move.b   (a7)+, d4
  001012  6714                 beq.b    loc_1028
  001014  6114                 bsr.b    CellIndex

EntryRange:
  001016  41f33056             lea.l    $56(a3, d3.w), a0
  00101A  3a18                 move.w   (a0)+, d5
  00101C  02457fff             andi.w   #$7fff, d5
  001020  3c10                 move.w   (a0), d6
  001022  02467fff             andi.w   #$7fff, d6
  001026  9c45                 sub.w    d5, d6

loc_1028:
  001028  4e75                 rts

CellIndex:
  00102A  4847                 swap     d7
  00102C  362b004e             move.w   $4e(a3), d3
  001030  966b004a             sub.w    $4a(a3), d3
  001034  c6c7                 mulu.w   d7, d3
  001036  4847                 swap     d7
  001038  d647                 add.w    d7, d3
  00103A  e34b                 lsl.w    #$1, d3
  00103C  4e75                 rts

IndexToCell:
  00103E  2f01                 move.l   d1, -(a7)
  001040  3e03                 move.w   d3, d7
  001042  48c7                 ext.l    d7
  001044  670e                 beq.b    loc_1054
  001046  e28f                 lsr.l    #$1, d7
  001048  322b004e             move.w   $4e(a3), d1
  00104C  926b004a             sub.w    $4a(a3), d1
  001050  8ec1                 divu.w   d1, d7
  001052  4847                 swap     d7

loc_1054:
  001054  221f                 move.l   (a7)+, d1
  001056  4e75                 rts

Pack0_LClrCell:
  001058  4cdf0105             movem.l  (a7)+, d0/d2/a0
  00105C  42a7                 clr.l    -(a7)
  00105E  4267                 clr.w    -(a7)
  001060  48e7a080             movem.l  d0/d2/a0, -(a7)

Pack0_LSetCell:
  001064  6100f008             bsr.w    EnterList
  001068  6100ff7a             bsr.w    GetCellInfo
  00106C  67000066             beq.w    loc_10D4
  001070  3c2efff0             move.w   -$10(a6), d6
  001074  3a2e0010             move.w   $10(a6), d5
  001078  594f                 subq.w   #$4, a7
  00107A  2f2b0050             move.l   $50(a3), -(a7)
  00107E  3f2efff4             move.w   -$c(a6), -(a7)
  001082  4267                 clr.w    -(a7)
  001084  42a7                 clr.l    -(a7)
  001086  3f06                 move.w   d6, -(a7)
  001088  4267                 clr.w    -(a7)
  00108A  2f2e0012             move.l   $12(a6), -(a7)
  00108E  3f05                 move.w   d5, -(a7)
  001090  4267                 clr.w    -(a7)
  001092  a9e0                 _Munger                                  ; trap $A9E0
  001094  584f                 addq.w   #$4, a7
  001096  9a46                 sub.w    d6, d5
  001098  6032                 bra.b    loc_10CC

Pack0_LAddToCell:
  00109A  6100efd2             bsr.w    EnterList
  00109E  6100ff44             bsr.w    GetCellInfo
  0010A2  6730                 beq.b    loc_10D4
  0010A4  3a2e0010             move.w   $10(a6), d5
  0010A8  672a                 beq.b    loc_10D4
  0010AA  594f                 subq.w   #$4, a7
  0010AC  2f2b0050             move.l   $50(a3), -(a7)
  0010B0  7000                 moveq    #$0, d0
  0010B2  302efff4             move.w   -$c(a6), d0
  0010B6  d06efff0             add.w    -$10(a6), d0
  0010BA  2f00                 move.l   d0, -(a7)
  0010BC  42a7                 clr.l    -(a7)
  0010BE  42a7                 clr.l    -(a7)
  0010C0  2f2e0012             move.l   $12(a6), -(a7)
  0010C4  3f05                 move.w   d5, -(a7)
  0010C6  4267                 clr.w    -(a7)
  0010C8  a9e0                 _Munger                                  ; trap $A9E0
  0010CA  584f                 addq.w   #$4, a7

loc_10CC:
  0010CC  3005                 move.w   d5, d0
  0010CE  610c                 bsr.b    ShiftOffsets
  0010D0  6100f588             bsr.w    SendDrawMsg

loc_10D4:
  0010D4  700e                 moveq    #$e, d0
  0010D6  6000efc8             bra.w    LeaveList
  0010DA  4e75                 rts

ShiftOffsets:
  0010DC  4a40                 tst.w    d0
  0010DE  6716                 beq.b    loc_10F6
  0010E0  322b0054             move.w   $54(a3), d1
  0010E4  43f31056             lea.l    $56(a3, d1.w), a1
  0010E8  322effec             move.w   -$14(a6), d1
  0010EC  41f31058             lea.l    $58(a3, d1.w), a0

loc_10F0:
  0010F0  d158                 add.w    d0, (a0)+
  0010F2  b1c9                 cmpa.l   a1, a0
  0010F4  6ffa                 ble.b    loc_10F0

loc_10F6:
  0010F6  4e75                 rts

Pack0_LGetCell:
  0010F8  6100ef74             bsr.w    EnterList
  0010FC  6100fee6             bsr.w    GetCellInfo
  001100  6728                 beq.b    loc_112A
  001102  206e0010             movea.l  $10(a6), a0
  001106  302efff0             move.w   -$10(a6), d0
  00110A  b050                 cmp.w    (a0), d0
  00110C  6c02                 bge.b    loc_1110
  00110E  3080                 move.w   d0, (a0)

loc_1110:
  001110  3010                 move.w   (a0), d0
  001112  6716                 beq.b    loc_112A
  001114  554f                 subq.w   #$2, a7
  001116  48c0                 ext.l    d0
  001118  206b0050             movea.l  $50(a3), a0
  00111C  2050                 movea.l  (a0), a0
  00111E  d0eefff4             adda.w   -$c(a6), a0
  001122  226e0014             movea.l  $14(a6), a1
  001126  a02e                 _BlockMove                               ; trap $A02E
  001128  544f                 addq.w   #$2, a7

loc_112A:
  00112A  6000feb2             bra.w    loc_0FDE

Pack0_LSearch:
  00112E  6100ef3e             bsr.w    EnterList
  001132  3d7c0100001a         move.w   #$100, $1a(a6)
  001138  2447                 movea.l  d7, a2
  00113A  2e12                 move.l   (a2), d7
  00113C  594f                 subq.w   #$4, a7
  00113E  2f3c5041434b         move.l   #$5041434b, -(a7)
  001144  3f3c0006             move.w   #$6, -(a7)
  001148  a9a0                 _GetResource                             ; trap $A9A0
  00114A  205f                 movea.l  (a7)+, a0
  00114C  1f10                 move.b   (a0), -(a7)
  00114E  a029                 _HLock                                   ; trap $A029
  001150  2f08                 move.l   a0, -(a7)
  001152  206b0050             movea.l  $50(a3), a0
  001156  1f10                 move.b   (a0), -(a7)
  001158  a029                 _HLock                                   ; trap $A029
  00115A  382b0054             move.w   $54(a3), d4
  00115E  6100feca             bsr.w    CellIndex
  001162  6100fe80             bsr.w    GetCellInfo
  001166  673c                 beq.b    loc_11A4

loc_1168:
  001168  6100feac             bsr.w    EntryRange
  00116C  2f03                 move.l   d3, -(a7)
  00116E  554f                 subq.w   #$2, a7
  001170  206b0050             movea.l  $50(a3), a0
  001174  2050                 movea.l  (a0), a0
  001176  d0c5                 adda.w   d5, a0
  001178  2f08                 move.l   a0, -(a7)
  00117A  2f2e0016             move.l   $16(a6), -(a7)
  00117E  3f06                 move.w   d6, -(a7)
  001180  3f2e0014             move.w   $14(a6), -(a7)
  001184  242e0010             move.l   $10(a6), d2
  001188  6706                 beq.b    loc_1190
  00118A  2042                 movea.l  d2, a0
  00118C  4e90                 jsr      (a0)
  00118E  6006                 bra.b    loc_1196

loc_1190:
  001190  3f3c000c             move.w   #$c, -(a7)
  001194  a9ed                 _Pack6                                   ; trap $A9ED  IUMagIDString

loc_1196:
  001196  301f                 move.w   (a7)+, d0
  001198  261f                 move.l   (a7)+, d3
  00119A  4a40                 tst.w    d0
  00119C  670a                 beq.b    loc_11A8
  00119E  5443                 addq.w   #$2, d3
  0011A0  b644                 cmp.w    d4, d3
  0011A2  6dc4                 blt.b    loc_1168

loc_11A4:
  0011A4  426e001a             clr.w    $1a(a6)

loc_11A8:
  0011A8  6100fe94             bsr.w    IndexToCell
  0011AC  2487                 move.l   d7, (a2)
  0011AE  206b0050             movea.l  $50(a3), a0
  0011B2  109f                 move.b   (a7)+, (a0)
  0011B4  205f                 movea.l  (a7)+, a0
  0011B6  109f                 move.b   (a7)+, (a0)
  0011B8  7012                 moveq    #$12, d0
  0011BA  6000eee4             bra.w    LeaveList
