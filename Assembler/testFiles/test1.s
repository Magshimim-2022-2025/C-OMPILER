	.file	"test1.c"
	.intel_syntax noprefix
	.text
	.globl	_MakeCalculation
	.def	_MakeCalculation;	.scl	2;	.type	32;	.endef
_MakeCalculation:
	push	ebp
	mov	ebp, esp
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
	sar	edx
	mov	eax, ecx
	sar	eax, 31
	sub	edx, eax
	mov	eax, edx
	mov	DWORD PTR [ebp+12], eax
	mov	eax, 2
	pop	ebp
	ret
	.globl	_printString
	.def	_printString;	.scl	2;	.type	32;	.endef
_printString:
	push	ebp
	mov	ebp, esp
	sub	esp, 16
	mov	DWORD PTR [ebp-4], 0
	add	DWORD PTR [ebp-4], 100
	mov	eax, DWORD PTR [ebp-4]
	leave
	ret
	.def	___main;	.scl	2;	.type	32;	.endef
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push	ebp
	mov	ebp, esp
	and	esp, -16
	sub	esp, 32
	call	___main
	mov	DWORD PTR [esp+28], 10
	mov	DWORD PTR [esp+24], 15
	mov	DWORD PTR [esp+4], 15
	mov	DWORD PTR [esp], 10
	call	_MakeCalculation
	mov	DWORD PTR [esp+28], eax
	call	_printString
	mov	DWORD PTR [esp+24], eax
	mov	DWORD PTR [esp+4], 3
	mov	DWORD PTR [esp], 1
	call	_MakeCalculation
	leave
	ret
	.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
