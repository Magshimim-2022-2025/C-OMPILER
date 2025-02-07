	.file	"entry.c"
	.intel_syntax noprefix
	.def	___main;	.scl	2;	.type	32;	.endef
	.text
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push	ebp
	mov	ebp, esp
	and	esp, -16
	sub	esp, 16
	call	___main
	fld		DWORD PTR LC0
	fstp	DWORD PTR [esp+12]
	fld		DWORD PTR LC1
	fstp	DWORD PTR [esp+8]
	mov		DWORD PTR [esp+4], 12
	fld		DWORD PTR [esp+12]
	fadd	DWORD PTR [esp+8]
	fstp	DWORD PTR [esp+12]
	fld		DWORD PTR [esp+8]
	fmul	DWORD PTR [esp+12]
	fstp	DWORD PTR [esp+8]
	fld		DWORD PTR [esp+12]
	fsub	DWORD PTR [esp+12]
	fstp	DWORD PTR [esp+12]
	fld		DWORD PTR [esp+8]
	fmul	DWORD PTR [esp+12]
	fstp	DWORD PTR [esp+8]
	mov	eax, 0
	leave
	ret
	

.section .rdata,"dr"

.align 4
LC0:
.long	1096810496

.align 4
LC1:
.long	1094713344

.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
