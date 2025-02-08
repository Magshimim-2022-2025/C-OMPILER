	.file	"entry.c"
	.intel_syntax noprefix
	.def	___main;	.scl	2;	.type	32;	.endef
	.data
	.align 32
LC0:
	.long	12
	.long	17
	.long	45
	.long	32
	.long	13
	.long	14
	.long	56
	.long	44
	.long	21
	.long	12
	.long	44
	.long	52
	.long	53
	.long	63
	.long	74
	.long	437
	.long	346
	.long	163
	.long	253
	.long	163
	.long	1354
	.text
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push	ebp
	mov	ebp, esp
	push	edi
	push	esi
	push	ebx
	and	esp, -16
	sub	esp, 96
	call	___main
	lea	eax, [esp+12]
	mov	ebx, OFFSET FLAT:LC0
	mov	edx, 21
	mov	edi, eax
	mov	esi, ebx
	mov	ecx, edx
	rep movsd
	mov	DWORD PTR [esp+20], 14
	mov	DWORD PTR [esp+20], 14
	mov	eax, 0
	lea	esp, [ebp-12]
	pop	ebx
	pop	esi
	pop	edi
	pop	ebp
	ret
	.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
