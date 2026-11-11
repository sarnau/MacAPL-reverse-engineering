; CODE 9  (768 bytes; first jump-table entry at A5+$0340, 30 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT110:
  000000  48e7e000             movem.l  d0-d2, -(a7)
  000004  42a7                 clr.l    -(a7)
  000006  2f3c53545223         move.l   #$53545223, -(a7)
  00000C  3f01                 move.w   d1, -(a7)
  00000E  a9a0                 _GetResource                             ; trap $A9A0
  000010  245f                 movea.l  (a7)+, a2
  000012  4cdf0007             movem.l  (a7)+, d0-d2
  000016  2452                 movea.l  (a2), a2
  000018  b45a                 cmp.w    (a2)+, d2
  00001A  6e18                 bgt.b    loc_0034
  00001C  7600                 moveq    #$0, d3

loc_001E:
  00001E  1612                 move.b   (a2), d3
  000020  5342                 subq.w   #$1, d2
  000022  6706                 beq.b    loc_002A
  000024  d5c3                 adda.l   d3, a2
  000026  528a                 addq.l   #$1, a2
  000028  60f4                 bra.b    loc_001E

loc_002A:
  00002A  2240                 movea.l  d0, a1
  00002C  204a                 movea.l  a2, a0
  00002E  2003                 move.l   d3, d0
  000030  5280                 addq.l   #$1, d0
  000032  a02e                 _BlockMove                               ; trap $A02E

loc_0034:
  000034  4e75                 rts

JT112:
  000036  2041                 movea.l  d1, a0
  000038  3f3c0000             move.w   #$0, -(a7)
  00003C  a9ee                 _Pack7                                   ; trap $A9EE  NumToString
  00003E  4e75                 rts

JT102:
  000040  2f01                 move.l   d1, -(a7)
  000042  2040                 movea.l  d0, a0
  000044  3f3c0001             move.w   #$1, -(a7)
  000048  a9ee                 _Pack7                                   ; trap $A9EE
  00004A  205f                 movea.l  (a7)+, a0
  00004C  2080                 move.l   d0, (a0)
  00004E  4e75                 rts

; ----------------------------------------------------------------------
; Consulair Mac C library module SFGETFILE (Standard Library.Rel, 24 bytes)
; ----------------------------------------------------------------------

SFGetFile:                        ; JT100
  000050  2040                 movea.l  d0, a0
  000052  2f10                 move.l   (a0), -(a7)
  000054  2f01                 move.l   d1, -(a7)
  000056  2f02                 move.l   d2, -(a7)
  000058  3f03                 move.w   d3, -(a7)
  00005A  2f04                 move.l   d4, -(a7)
  00005C  2f05                 move.l   d5, -(a7)
  00005E  2f06                 move.l   d6, -(a7)
  000060  3f3c0002             move.w   #$2, -(a7)
  000064  a9ea                 _Pack3                                   ; trap $A9EA  SFGetFile
  000066  4e75                 rts

; ----------------------------------------------------------------------
; Consulair Mac C library module SFPUTFILE (Standard Library.Rel, 20 bytes)
; ----------------------------------------------------------------------

SFPutFile:                        ; JT113
  000068  2040                 movea.l  d0, a0
  00006A  2f10                 move.l   (a0), -(a7)
  00006C  2f01                 move.l   d1, -(a7)
  00006E  2f02                 move.l   d2, -(a7)
  000070  2f03                 move.l   d3, -(a7)
  000072  2f04                 move.l   d4, -(a7)
  000074  3f3c0001             move.w   #$1, -(a7)
  000078  a9ea                 _Pack3                                   ; trap $A9EA  SFPutFile
  00007A  4e75                 rts
  00007C  2f00                 move.l   d0, -(a7)
  00007E  4ead04b2             jsr      $4b2(a5)                        ; -> CODE 12 JT146
  000082  4e75                 rts

JT116:
  000084  4227                 clr.b    -(a7)
  000086  2f00                 move.l   d0, -(a7)
  000088  4ead049a             jsr      $49a(a5)                        ; -> CODE 12 JT143
  00008C  101f                 move.b   (a7)+, d0
  00008E  4e75                 rts

JT103:
  000090  4227                 clr.b    -(a7)
  000092  2f00                 move.l   d0, -(a7)
  000094  4ead0482             jsr      $482(a5)                        ; -> CODE 12 JT140
  000098  101f                 move.b   (a7)+, d0
  00009A  4e75                 rts
  00009C  4227                 clr.b    -(a7)
  00009E  2f00                 move.l   d0, -(a7)
  0000A0  4ead0472             jsr      $472(a5)                        ; -> CODE 12 JT138
  0000A4  101f                 move.b   (a7)+, d0
  0000A6  4e75                 rts

JT105:
  0000A8  2f00                 move.l   d0, -(a7)
  0000AA  2f01                 move.l   d1, -(a7)
  0000AC  2f02                 move.l   d2, -(a7)
  0000AE  2f03                 move.l   d3, -(a7)
  0000B0  2f04                 move.l   d4, -(a7)
  0000B2  4ead047a             jsr      $47a(a5)                        ; -> CODE 12 JT139
  0000B6  4e75                 rts

JT101:
  0000B8  42a7                 clr.l    -(a7)
  0000BA  2f00                 move.l   d0, -(a7)
  0000BC  2f01                 move.l   d1, -(a7)
  0000BE  2f02                 move.l   d2, -(a7)
  0000C0  4ead046a             jsr      $46a(a5)                        ; -> CODE 12 JT137
  0000C4  205f                 movea.l  (a7)+, a0
  0000C6  4e75                 rts

JT127:
  0000C8  2f00                 move.l   d0, -(a7)
  0000CA  2f01                 move.l   d1, -(a7)
  0000CC  4ead0462             jsr      $462(a5)                        ; -> CODE 12 JT136
  0000D0  4e75                 rts

JT106:
  0000D2  2f00                 move.l   d0, -(a7)
  0000D4  4ead048a             jsr      $48a(a5)                        ; -> CODE 12 JT141
  0000D8  4e75                 rts

JT121:
  0000DA  2f00                 move.l   d0, -(a7)
  0000DC  4ead04aa             jsr      $4aa(a5)                        ; -> CODE 12 JT145
  0000E0  4e75                 rts

JT126:
  0000E2  4e56ffc8             link.w   a6, #$ffc8
  0000E6  2d4efffc             move.l   a6, -$4(a6)
  0000EA  42a7                 clr.l    -(a7)
  0000EC  2f380ab4             move.l   $ab4.w, -(a7)
  0000F0  2f3c54455854         move.l   #$54455854, -(a7)
  0000F6  486efff0             pea.l    -$10(a6)
  0000FA  a9fd                 _GetScrap                                ; trap $A9FD
  0000FC  201f                 move.l   (a7)+, d0
  0000FE  2d40fff4             move.l   d0, -$c(a6)
  000102  2e2efff4             move.l   -$c(a6), d7
  000106  6d06                 blt.b    loc_010E
  000108  202efff4             move.l   -$c(a6), d0
  00010C  6002                 bra.b    loc_0110

loc_010E:
  00010E  4280                 clr.l    d0

loc_0110:
  000110  31c00ab0             move.w   d0, $ab0.w
  000114  4e5e                 unlk     a6
  000116  4e75                 rts

JT107:
  000118  4e56ffcc             link.w   a6, #$ffcc
  00011C  2d4efffc             move.l   a6, -$4(a6)
  000120  20780ab4             movea.l  $ab4.w, a0
  000124  a029                 _HLock                                   ; trap $A029
  000126  42a7                 clr.l    -(a7)
  000128  30380ab0             move.w   $ab0.w, d0
  00012C  48c0                 ext.l    d0
  00012E  2f00                 move.l   d0, -(a7)
  000130  2f3c54455854         move.l   #$54455854, -(a7)
  000136  20780ab4             movea.l  $ab4.w, a0
  00013A  2f10                 move.l   (a0), -(a7)
  00013C  a9fe                 _PutScrap                                ; trap $A9FE
  00013E  201f                 move.l   (a7)+, d0
  000140  2d40fff4             move.l   d0, -$c(a6)
  000144  20780ab4             movea.l  $ab4.w, a0
  000148  a02a                 _HUnlock                                 ; trap $A02A
  00014A  4e5e                 unlk     a6
  00014C  4e75                 rts

JT115:
  00014E  2f00                 move.l   d0, -(a7)
  000150  3f01                 move.w   d1, -(a7)
  000152  2f02                 move.l   d2, -(a7)
  000154  3f3c0000             move.w   #$0, -(a7)
  000158  a9ed                 _Pack6                                   ; trap $A9ED  IUDateString
  00015A  4e75                 rts

JT129:
  00015C  2f00                 move.l   d0, -(a7)
  00015E  3f01                 move.w   d1, -(a7)
  000160  2f02                 move.l   d2, -(a7)
  000162  3f3c0002             move.w   #$2, -(a7)
  000166  a9ed                 _Pack6                                   ; trap $A9ED  IUTimeString
  000168  4e75                 rts

JT109:
  00016A  245f                 movea.l  (a7)+, a2
  00016C  205f                 movea.l  (a7)+, a0
  00016E  225f                 movea.l  (a7)+, a1
  000170  2f0a                 move.l   a2, -(a7)
  000172  42a7                 clr.l    -(a7)
  000174  2f00                 move.l   d0, -(a7)
  000176  2f01                 move.l   d1, -(a7)
  000178  2f02                 move.l   d2, -(a7)
  00017A  3f03                 move.w   d3, -(a7)
  00017C  2f04                 move.l   d4, -(a7)
  00017E  3f05                 move.w   d5, -(a7)
  000180  3f06                 move.w   d6, -(a7)
  000182  3f08                 move.w   a0, -(a7)
  000184  3f09                 move.w   a1, -(a7)
  000186  3f3c0044             move.w   #$44, -(a7)
  00018A  a9e7                 _Pack0                                   ; trap $A9E7  LNew
  00018C  205f                 movea.l  (a7)+, a0
  00018E  4e75                 rts

JT128:
  000190  2f00                 move.l   d0, -(a7)
  000192  3f3c0028             move.w   #$28, -(a7)
  000196  a9e7                 _Pack0                                   ; trap $A9E7  LDispose
  000198  4e75                 rts
  00019A  4267                 clr.w    -(a7)
  00019C  3f00                 move.w   d0, -(a7)
  00019E  3f01                 move.w   d1, -(a7)
  0001A0  2f02                 move.l   d2, -(a7)
  0001A2  3f3c0004             move.w   #$4, -(a7)
  0001A6  a9e7                 _Pack0                                   ; trap $A9E7  LAddColumn
  0001A8  301f                 move.w   (a7)+, d0
  0001AA  4e75                 rts

JT111:
  0001AC  4267                 clr.w    -(a7)
  0001AE  3f00                 move.w   d0, -(a7)
  0001B0  3f01                 move.w   d1, -(a7)
  0001B2  2f02                 move.l   d2, -(a7)
  0001B4  3f3c0008             move.w   #$8, -(a7)
  0001B8  a9e7                 _Pack0                                   ; trap $A9E7  LAddRow
  0001BA  301f                 move.w   (a7)+, d0
  0001BC  4e75                 rts
  0001BE  3f00                 move.w   d0, -(a7)
  0001C0  3f01                 move.w   d1, -(a7)
  0001C2  2f02                 move.l   d2, -(a7)
  0001C4  3f3c0020             move.w   #$20, -(a7)
  0001C8  a9e7                 _Pack0                                   ; trap $A9E7  LDelColumn
  0001CA  4e75                 rts

JT104:
  0001CC  3f00                 move.w   d0, -(a7)
  0001CE  3f01                 move.w   d1, -(a7)
  0001D0  2f02                 move.l   d2, -(a7)
  0001D2  3f3c0024             move.w   #$24, -(a7)
  0001D6  a9e7                 _Pack0                                   ; trap $A9E7  LDelRow
  0001D8  4e75                 rts

JT118:
  0001DA  2f00                 move.l   d0, -(a7)
  0001DC  3f01                 move.w   d1, -(a7)
  0001DE  2f02                 move.l   d2, -(a7)
  0001E0  2f03                 move.l   d3, -(a7)
  0001E2  3f3c000c             move.w   #$c, -(a7)
  0001E6  a9e7                 _Pack0                                   ; trap $A9E7  LAddToCell
  0001E8  4e75                 rts
  0001EA  2f00                 move.l   d0, -(a7)
  0001EC  2f01                 move.l   d1, -(a7)
  0001EE  3f3c001c             move.w   #$1c, -(a7)
  0001F2  a9e7                 _Pack0                                   ; trap $A9E7  LClrCell
  0001F4  4e75                 rts

JT123:
  0001F6  2f00                 move.l   d0, -(a7)
  0001F8  2f01                 move.l   d1, -(a7)
  0001FA  2f02                 move.l   d2, -(a7)
  0001FC  2f03                 move.l   d3, -(a7)
  0001FE  3f3c0038             move.w   #$38, -(a7)
  000202  a9e7                 _Pack0                                   ; trap $A9E7  LGetCell
  000204  4e75                 rts
  000206  2f00                 move.l   d0, -(a7)
  000208  2f01                 move.l   d1, -(a7)
  00020A  2f02                 move.l   d2, -(a7)
  00020C  2f03                 move.l   d3, -(a7)
  00020E  3f3c0058             move.w   #$58, -(a7)
  000212  a9e7                 _Pack0                                   ; trap $A9E7  LSetCell
  000214  4e75                 rts
  000216  2f00                 move.l   d0, -(a7)
  000218  2f01                 move.l   d1, -(a7)
  00021A  3f3c0014             move.w   #$14, -(a7)
  00021E  a9e7                 _Pack0                                   ; trap $A9E7  LCellSize
  000220  4e75                 rts

JT117:
  000222  4267                 clr.w    -(a7)
  000224  3f00                 move.w   d0, -(a7)
  000226  2f01                 move.l   d1, -(a7)
  000228  2f02                 move.l   d2, -(a7)
  00022A  3f3c003c             move.w   #$3c, -(a7)
  00022E  a9e7                 _Pack0                                   ; trap $A9E7  LGetSelect
  000230  301f                 move.w   (a7)+, d0
  000232  4e75                 rts

JT120:
  000234  3f00                 move.w   d0, -(a7)
  000236  2f01                 move.l   d1, -(a7)
  000238  2f02                 move.l   d2, -(a7)
  00023A  3f3c005c             move.w   #$5c, -(a7)
  00023E  a9e7                 _Pack0                                   ; trap $A9E7  LSetSelect
  000240  4e75                 rts

JT122:
  000242  4267                 clr.w    -(a7)
  000244  2f00                 move.l   d0, -(a7)
  000246  3f01                 move.w   d1, -(a7)
  000248  2f02                 move.l   d2, -(a7)
  00024A  3f3c0018             move.w   #$18, -(a7)
  00024E  a9e7                 _Pack0                                   ; trap $A9E7  LClick
  000250  301f                 move.w   (a7)+, d0
  000252  4e75                 rts
  000254  42a7                 clr.l    -(a7)
  000256  2f00                 move.l   d0, -(a7)
  000258  3f3c0040             move.w   #$40, -(a7)
  00025C  a9e7                 _Pack0                                   ; trap $A9E7  LLastClick
  00025E  201f                 move.l   (a7)+, d0
  000260  4e75                 rts

JT119:
  000262  2f00                 move.l   d0, -(a7)
  000264  2f01                 move.l   d1, -(a7)
  000266  2f02                 move.l   d2, -(a7)
  000268  2f03                 move.l   d3, -(a7)
  00026A  3f3c0034             move.w   #$34, -(a7)
  00026E  a9e7                 _Pack0                                   ; trap $A9E7  LGetCellDataLocation
  000270  4e75                 rts

JT125:
  000272  4267                 clr.w    -(a7)
  000274  3f00                 move.w   d0, -(a7)
  000276  3f01                 move.w   d1, -(a7)
  000278  2f02                 move.l   d2, -(a7)
  00027A  2f03                 move.l   d3, -(a7)
  00027C  3f3c0048             move.w   #$48, -(a7)
  000280  a9e7                 _Pack0                                   ; trap $A9E7  LNextCell
  000282  301f                 move.w   (a7)+, d0
  000284  4e75                 rts
  000286  2f00                 move.l   d0, -(a7)
  000288  2f01                 move.l   d1, -(a7)
  00028A  2f02                 move.l   d2, -(a7)
  00028C  3f3c004c             move.w   #$4c, -(a7)
  000290  a9e7                 _Pack0                                   ; trap $A9E7  LRect
  000292  4e75                 rts
  000294  4267                 clr.w    -(a7)
  000296  2f00                 move.l   d0, -(a7)
  000298  3f01                 move.w   d1, -(a7)
  00029A  2f02                 move.l   d2, -(a7)
  00029C  2f03                 move.l   d3, -(a7)
  00029E  2f04                 move.l   d4, -(a7)
  0002A0  3f3c0054             move.w   #$54, -(a7)
  0002A4  a9e7                 _Pack0                                   ; trap $A9E7  LSearch
  0002A6  301f                 move.w   (a7)+, d0
  0002A8  4e75                 rts
  0002AA  3f00                 move.w   d0, -(a7)
  0002AC  3f01                 move.w   d1, -(a7)
  0002AE  2f02                 move.l   d2, -(a7)
  0002B0  3f3c0060             move.w   #$60, -(a7)
  0002B4  a9e7                 _Pack0                                   ; trap $A9E7  LSize
  0002B6  4e75                 rts

JT124:
  0002B8  2f00                 move.l   d0, -(a7)
  0002BA  2f01                 move.l   d1, -(a7)
  0002BC  3f3c0030             move.w   #$30, -(a7)
  0002C0  a9e7                 _Pack0                                   ; trap $A9E7  LDraw
  0002C2  4e75                 rts

JT108:
  0002C4  3f00                 move.w   d0, -(a7)
  0002C6  2f01                 move.l   d1, -(a7)
  0002C8  3f3c002c             move.w   #$2c, -(a7)
  0002CC  a9e7                 _Pack0                                   ; trap $A9E7  LSetDrawingMode
  0002CE  4e75                 rts
  0002D0  3f00                 move.w   d0, -(a7)
  0002D2  3f01                 move.w   d1, -(a7)
  0002D4  2f02                 move.l   d2, -(a7)
  0002D6  3f3c0050             move.w   #$50, -(a7)
  0002DA  a9e7                 _Pack0                                   ; trap $A9E7  LScroll
  0002DC  4e75                 rts
  0002DE  2f00                 move.l   d0, -(a7)
  0002E0  3f3c0010             move.w   #$10, -(a7)
  0002E4  a9e7                 _Pack0                                   ; trap $A9E7  LAutoScroll
  0002E6  4e75                 rts

JT114:
  0002E8  2f00                 move.l   d0, -(a7)
  0002EA  2f01                 move.l   d1, -(a7)
  0002EC  3f3c0064             move.w   #$64, -(a7)
  0002F0  a9e7                 _Pack0                                   ; trap $A9E7  LUpdate
  0002F2  4e75                 rts
  0002F4  3f00                 move.w   d0, -(a7)
  0002F6  2f01                 move.l   d1, -(a7)
  0002F8  3f3c0000             move.w   #$0, -(a7)
  0002FC  a9e7                 _Pack0                                   ; trap $A9E7  LActivate
  0002FE  4e75                 rts
