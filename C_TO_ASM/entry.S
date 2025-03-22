.intel_syntax


section .data
	$a dd 4 
	$c db 'd' 
	main$arr dd 2 3 4 

.text
	.global _main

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
	sub esp, 8

	mov dword ptr [ebp - 4], 0

	mov esi, main$arr
	ADD esi, i
	mov dword ptr [esi], 12

	mov esp, ebp
	pop ebp
	ret


