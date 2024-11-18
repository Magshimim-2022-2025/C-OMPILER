	.file	"test1.c"
	.text
	.globl	_MakeCalculation
	.def	_MakeCalculation;	.scl	2;	.type	32;	.endef
_MakeCalculation:
	pushl	%ebp
	movl	%esp, %ebp
	movl	12(%ebp), %eax
	addl	%eax, 8(%ebp)
	subl	$2, 8(%ebp)
	movl	8(%ebp), %edx
	movl	%edx, %eax
	sall	$2, %eax
	addl	%edx, %eax
	movl	%eax, 8(%ebp)
	movl	12(%ebp), %ecx
	movl	$1717986919, %edx
	movl	%ecx, %eax
	imull	%edx
	sarl	%edx
	movl	%ecx, %eax
	sarl	$31, %eax
	subl	%eax, %edx
	movl	%edx, %eax
	movl	%eax, 12(%ebp)
	movl	$2, %eax
	popl	%ebp
	ret
	.globl	_printString
	.def	_printString;	.scl	2;	.type	32;	.endef
_printString:
	pushl	%ebp
	movl	%esp, %ebp
	subl	$16, %esp
	movl	$0, -4(%ebp)
	movl	$0, -8(%ebp)
	jmp	L4
L5:
	movl	-8(%ebp), %edx
	movl	8(%ebp), %eax
	addl	%edx, %eax
	movzbl	(%eax), %eax
	movsbl	%al, %eax
	addl	%eax, -4(%ebp)
	addl	$1, -8(%ebp)
L4:
	cmpl	$12, -8(%ebp)
	jle	L5
	movl	-4(%ebp), %eax
	leave
	ret
	.def	___main;	.scl	2;	.type	32;	.endef
	.section .rdata,"dr"
LC0:
	.ascii "hello, world!\0"
	.text
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	pushl	%ebp
	movl	%esp, %ebp
	andl	$-16, %esp
	subl	$32, %esp
	call	___main
	movl	$10, 28(%esp)
	movl	$15, 24(%esp)
	movl	$15, 4(%esp)
	movl	$10, (%esp)
	call	_MakeCalculation
	movl	%eax, 28(%esp)
	movl	$LC0, (%esp)
	call	_printString
	movl	%eax, 24(%esp)
	movl	$0, %eax
	leave
	ret
	.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
