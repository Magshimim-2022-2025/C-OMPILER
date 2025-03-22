.intel_syntax


section .data
	main_return dd 0 

.text
	 .global 	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push ebp
	mov ebp, esp
	sub esp, 0

	push "%d hello world, 123"
	push 1
	call _printf

	mov eax, 0
	mov esp, ebp
	pop ebp
	ret


