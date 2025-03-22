.intel_syntax


.section .data
	main_a: .long 1, 2, 3
	main_return: .long 0

.text
	 .global 	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push ebp
	mov ebp, esp
	sub esp, 4

	mov eax, 0
	mov esp, ebp
	pop ebp
	ret


