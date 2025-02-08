	.file	"entry.c"
	.intel_syntax noprefix
	.def	___main;	.scl	2;	.type	32;	.endef
	.section .rdata,"dr"
LC0:
	.ascii "%d\0"
	.text
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push	ebp
	mov	ebp, esp
	and	esp, -16
	sub	esp, 48
	call	___main
	mov	DWORD PTR [esp+40], 12
	mov	DWORD PTR [esp+36], 0
	mov	DWORD PTR [esp+32], 3
	mov	DWORD PTR [esp+28], 0
	mov	edx, DWORD PTR [esp+32]
	mov	eax, DWORD PTR [esp+36]
	mov	DWORD PTR [eax], edx
	mov	edx, DWORD PTR [esp+36]
	mov	eax, DWORD PTR [esp+32]
	mov	DWORD PTR [eax], edx
	mov	eax, DWORD PTR [esp+36]
	mov	eax, DWORD PTR [eax]
	mov	DWORD PTR [esp+36], eax
	mov	edx, DWORD PTR [esp+36]
	mov	eax, DWORD PTR [esp+36]
	mov	DWORD PTR [eax], edx
	mov	eax, DWORD PTR [esp+32]
	mov	eax, DWORD PTR [eax]
	mov	DWORD PTR [esp+36], eax
	mov	eax, DWORD PTR [esp+32]
	mov	edx, DWORD PTR [eax]
	mov	eax, DWORD PTR [esp+36]
	mov	DWORD PTR [eax], edx
	mov	eax, DWORD PTR [esp+36]
	mov	DWORD PTR [eax], 4
	mov	DWORD PTR [esp+44], 0
	jmp	L2
L3:
	mov	eax, DWORD PTR [esp+44]
	lea	edx, [0+eax*4]
	mov	eax, DWORD PTR [esp+40]
	add	eax, edx
	mov	eax, DWORD PTR [eax]
	mov	DWORD PTR [esp+4], eax
	mov	DWORD PTR [esp], OFFSET FLAT:LC0
	call	_printf
	add	DWORD PTR [esp+44], 1
L2:
	cmp	DWORD PTR [esp+44], 3
	jle	L3
	mov	eax, 0
	leave
	ret
	.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
	.def	_printf;	.scl	2;	.type	32;	.endef
