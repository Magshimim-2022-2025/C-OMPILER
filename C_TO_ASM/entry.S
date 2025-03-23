.intel_syntax


.section .data
	add_return: .long 0
	main_return: .long 0

.text
	 .global 	_add
	.def	_add;	.scl	2;	.type	32;	.endef
_add:
	push ebp
	mov ebp, esp
	sub esp, 12

	mov eax, dword ptr [esp + 4]
	mov ebx, dword ptr [esp + 8]
	ADD eax, ebx

	mov dword ptr [esp + 12], eax

	mov eax, dword ptr [esp + 12]
	mov [add_return], eax
	mov esp, ebp
	pop ebp
	ret


	 .global 	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push ebp
	mov ebp, esp
	sub esp, 8

	push 1
	push 2
	call _add
	add esp, 8

	mov eax, dword ptr[add_return]
	mov dword ptr [esp + 8], eax

	mov eax, dword ptr [esp + 8]
	mov dword ptr [esp + 4], eax

	mov eax, dword ptr [esp + 4]
	mov [main_return], eax
	mov esp, ebp
	pop ebp
	ret

	mov eax, 0
	mov [main_return], eax
	mov esp, ebp
	pop ebp
	ret


