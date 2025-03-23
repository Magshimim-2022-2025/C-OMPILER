.intel_syntax


.section .data
	main_return: .long 0
	str1: .ascii "hello world %s %s"
	str2: .ascii "123"
	str3: .ascii "312"

.text
	 .global 	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push ebp
	mov ebp, esp
	sub esp, 16

	mov dword ptr [esp + 12], 123

	mov dword ptr [esp + 12], 3

	mov dword ptr [esp + 0], OFFSET FLAT:str1
	mov dword ptr [esp + 4], OFFSET FLAT:str2
	mov dword ptr [esp + 8], OFFSET FLAT:str3
	call _printf
	mov eax, 0
	mov [main_return], eax
	mov esp, ebp
	pop ebp
	ret


