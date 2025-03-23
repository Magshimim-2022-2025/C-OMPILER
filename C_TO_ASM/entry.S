.intel_syntax


.section .data
	main_return: .long 0
	str1: .asciz "%d"

.text
	 .global 	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push ebp
	mov ebp, esp
	sub esp, 16

	mov dword ptr [esp + 8], 1

	mov eax, dword ptr [esp + 8]
	mov ebx, 1
	SUB eax, ebx

	mov dword ptr [esp + 12], eax

	mov eax, dword ptr [esp + 12]
	mov dword ptr [esp + 0], eax

	mov dword ptr [esp + 0], OFFSET FLAT:str1
	call _printf
	mov eax, 0
	mov [main_return], eax
	mov esp, ebp
	pop ebp
	ret


