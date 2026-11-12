; LDEF 0 (146 bytes)
; reconstructed as C in Reconstructed/src/LDEF0_textlist.c


entry:
  000000  600a                 bra.b    TextListDef
  000002  0000                 dc.w     $0000                           ; header: flags
  000004  4c444546             dc.b     'LDEF'                          ; header: resource type
  000008  0000                 dc.w     0                               ; header: resource id
  00000A  0000                 dc.w     0                               ; header: version

TextListDef:
  00000C  4e560000             link.w   a6, #$0
  000010  48e71f38             movem.l  d3-d7/a2-a4, -(a7)
  000014  286e0008             movea.l  $8(a6), a4
  000018  2654                 movea.l  (a4), a3
  00001A  302e001a             move.w   $1a(a6), d0
  00001E  5340                 subq.w   #$1, d0
  000020  6730                 beq.b    loc_0052
  000022  5340                 subq.w   #$1, d0
  000024  6724                 beq.b    loc_004A
  000026  6a12                 bpl.b    loc_003A
  000028  514f                 subq.w   #$8, a7
  00002A  2f0f                 move.l   a7, -(a7)
  00002C  a88b                 _GetFontInfo                             ; trap $A88B
  00002E  3757000c             move.w   (a7), $c(a3)
  000032  377c0004000e         move.w   #$4, $e(a3)
  000038  504f                 addq.w   #$8, a7

loc_003A:
  00003A  4cdf1cf8             movem.l  (a7)+, d3-d7/a2-a4
  00003E  4e5e                 unlk     a6
  000040  205f                 movea.l  (a7)+, a0
  000042  dffc00000014         adda.l   #$14, a7
  000048  4ed0                 jmp      (a0)

loc_004A:
  00004A  2f2e0014             move.l   $14(a6), -(a7)
  00004E  a8a4                 _InvertRect                              ; trap $A8A4
  000050  60e8                 bra.b    loc_003A

loc_0052:
  000052  286e0014             movea.l  $14(a6), a4
  000056  2f14                 move.l   (a4), -(a7)
  000058  2f2b000c             move.l   $c(a3), -(a7)
  00005C  486f0004             pea.l    $4(a7)
  000060  a87e                 _AddPt                                   ; trap $A87E
  000062  a893                 _MoveTo                                  ; trap $A893
  000064  a89e                 _PenNormal                               ; trap $A89E
  000066  246b0050             movea.l  $50(a3), a2
  00006A  1f12                 move.b   (a2), -(a7)
  00006C  08d20007             bset.b   #$7, (a2)
  000070  2f0c                 move.l   a4, -(a7)
  000072  a8a3                 _EraseRect                               ; trap $A8A3
  000074  362e000c             move.w   $c(a6), d3
  000078  6f0a                 ble.b    loc_0084
  00007A  2f12                 move.l   (a2), -(a7)
  00007C  3f2e000e             move.w   $e(a6), -(a7)
  000080  3f03                 move.w   d3, -(a7)
  000082  a885                 _DrawText                                ; trap $A885

loc_0084:
  000084  4a2e0018             tst.b    $18(a6)
  000088  6704                 beq.b    loc_008E
  00008A  2f0c                 move.l   a4, -(a7)
  00008C  a8a4                 _InvertRect                              ; trap $A8A4

loc_008E:
  00008E  149f                 move.b   (a7)+, (a2)
  000090  60a8                 bra.b    loc_003A
