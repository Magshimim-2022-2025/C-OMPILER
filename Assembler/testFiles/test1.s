	.file	"test1.c"
	.intel_syntax noprefix
	.def	___main;	.scl	2;	.type	32;	.endef
	.section .rdata,"dr"
LC0:
	.ascii "this is a test\0"
	.align 4
LC1:
	.ascii "to check whether or not printfs\0"
LC2:
	.ascii "with multiple strings\0"
LC3:
	.ascii "would work\0"
	.text
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push	ebp
	mov	ebp, esp
	and	esp, -16
	sub	esp, 16
	call	___main
	mov	DWORD PTR [esp], OFFSET FLAT:LC0
	call	_puts
	mov	DWORD PTR [esp], OFFSET FLAT:LC1
	call	_puts
	mov	DWORD PTR [esp], OFFSET FLAT:LC2
	call	_puts
	mov	DWORD PTR [esp], OFFSET FLAT:LC3
	call	_puts
	mov	eax, 10
	leave
	ret
	.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
	.def	_puts;	.scl	2;	.type	32;	.endef
