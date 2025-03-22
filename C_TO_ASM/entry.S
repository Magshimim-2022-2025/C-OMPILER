.intel_syntax


section .data
	$a dd 4 
	$c db 'd' 
	main$arr dd 2 3 4 

section .text
	global _main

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

	mov eax, dword ptr [ebp - 18446744073709551608]
	mov dword ptr [ebp - 0]eax

	mov eax, [main$arr]
	mov ebx, dword ptr [ebp - 0]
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


_add:
	mov ebp, esp
	sub esp, 12

	mov eax, dword ptr [ebp - 0]
	mov ebx, dword ptr [ebp - 4]
	ADD eax, ebx

	mov dword ptr [ebp - 8], eax

	mov eax, dword ptr [ebp - 8]
	mov esp, ebp
	pop ebp
	ret


_main:
	mov ebp, esp
	sub esp, 12

	mov dword ptr [ebp - 4], 0

	jmp L1_loop

