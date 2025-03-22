.intel_syntax


section .data
	$a dd 4 
	$c db 'd' 
	add$return dd 0 
	main$arr dd 2 3 4 
	main$return dd 0 

.text
L1_loop:
	mov eax, dword ptr [ebp - 4]
	cmp eax, 3
	SETL al
	movzx eax, al
	mov dword ptr [ebp - 8], eax

	mov eax, dword ptr [ebp - 8]
	cmp eax, 0
	jz L1_loop_final

	push 1
	push 2
	call _add

	mov eax, dword ptr[add$return]
	mov dword ptr [ebp - 12], eax

	mov eax, [main$arr]
	mov ebx, dword ptr [ebp - 12]
	SUB eax, ebx

	mov [main$arr], eax

	mov eax, dword ptr [ebp - 4]
	mov ebx, 1
	ADD eax, ebx

	mov dword ptr [ebp - 4], eax

	jmp L1_loop

L1_loop_final:
	mov eax, 0
	mov esp, ebp
	pop ebp
	ret


	 .global 	_add
	.def	_add;	.scl	2;	.type	32;	.endef
_add:
	push ebp	mov ebp, esp
	sub esp, 12

	mov eax, dword ptr [ebp - 0]
	mov ebx, dword ptr [ebp - 4]
	ADD eax, ebx

	mov dword ptr [ebp - 8], eax

	mov eax, dword ptr [ebp - 8]
	mov esp, ebp
	pop ebp
	ret


	 .global 	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
	push ebp	mov ebp, esp
	sub esp, 16

	mov dword ptr [ebp - 4], 0

	jmp L1_loop

