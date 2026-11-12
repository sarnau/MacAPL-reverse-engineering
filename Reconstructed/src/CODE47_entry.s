| CODE47_entry.s - CODE 47 entry points (assembled by make key), at the segment offsets MacAPL's jump table expects:
|   JT334 (File > Save)    -> offset $0000
|   JT333 (File > Save As) -> offset $0010
	.section .entry,"ax"
	.globl	_start
_start:
	bra.w	JT334			| $0000: Save
	.balignw 16, 0x4E71		| nop padding up to $0010
	bra.w	JT333			| $0010: Save As
