	.file	"test1.c"
	.intel_syntax noprefix
	.text
	.globl	_MakeCalculation
	.def	_MakeCalculation;	.scl	2;	.type	32;	.endef
_MakeCalculation:
LFB0:
	.cfi_startproc
	push	ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	mov	ebp, esp
	.cfi_def_cfa_register 5
	mov	eax, DWORD PTR [ebp+12]
	add	DWORD PTR [ebp+8], eax
	sub	DWORD PTR [ebp+8], 2
	mov	edx, DWORD PTR [ebp+8]
	mov	eax, edx
	sal	eax, 2
	add	eax, edx
	mov	DWORD PTR [ebp+8], eax
	mov	ecx, DWORD PTR [ebp+12]
	mov	edx, 1717986919
	mov	eax, ecx
	imul	edx
	sar	edx, 1
	mov	eax, ecx
	sar	eax, 31
	sub	edx, eax
	mov	eax, edx
	mov	DWORD PTR [ebp+12], eax
	mov	eax, 2
	pop	ebp
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
LFE0:
	.globl	_printString
	.def	_printString;	.scl	2;	.type	32;	.endef
_printString:
LFB1:
	.cfi_startproc
	push	ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	mov	ebp, esp
	.cfi_def_cfa_register 5
	sub	esp, 16
	mov	DWORD PTR [ebp-4], 0
	mov	DWORD PTR [ebp-8], 0
	jmp	L4
L5:
	mov	edx, DWORD PTR [ebp-8]
	mov	eax, DWORD PTR [ebp+8]
	add	eax, edx
	movzx	eax, BYTE PTR [eax]
	movsx	eax, al
	add	DWORD PTR [ebp-4], eax
	add	DWORD PTR [ebp-8], 1
L4:
	cmp	DWORD PTR [ebp-8], 12
	jle	L5
	mov	eax, DWORD PTR [ebp-4]
	leave
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
LFE1:
	.def	___main;	.scl	2;	.type	32;	.endef
	.section .rdata,"dr"
LC0:
	.ascii "hello, world!\0"
	.text
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
LFB2:
	.cfi_startproc
	push	ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	mov	ebp, esp
	.cfi_def_cfa_register 5
	and	esp, -16
	sub	esp, 32
	call	___main
	mov	DWORD PTR [esp+28], 10
	mov	DWORD PTR [esp+24], 15
	mov	DWORD PTR [esp+4], 15
	mov	DWORD PTR [esp], 10
	call	_MakeCalculation
	mov	DWORD PTR [esp+28], eax
	mov	DWORD PTR [esp], OFFSET FLAT:LC0
	call	_printString
	mov	DWORD PTR [esp+24], eax
	mov	eax, 0
	leave
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
LFE2:
	.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
