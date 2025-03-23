.intel_syntax


.section .data
	main_return: .long 0
	str1: ascii. "Integer: %d, Float: %.2f, Char: %c, String: %s, Hex: 0x%X\n"
	str2: ascii. "Hello"

.text
	 .global 	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push ebp
	mov ebp, esp
	sub esp, 0

	push [str1]
	push 42
	push 3.14159
	push 'A'
	push [str2]
	push 255
	call _printf
	add esp, 93

	mov eax, 0
	mov [main_return], eax
	mov esp, ebp
	pop ebp
	ret


