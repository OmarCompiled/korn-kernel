[BITS 32]
VGA_MEMORY equ 0xb8000

global printx
printx:
	pusha

	mov byte [VGA_MEMORY], 'X'
	mov byte [VGA_MEMORY+1], 0x0f	

	popa
	ret

global clear_screen
clear_screen:
	pusha
	mov ecx, 0
clear_screen_loop:
	mov word [VGA_MEMORY+ecx], 0x0020
	add ecx, 2
	cmp ecx, 80*25
	jne clear_screen_loop
	popa
	ret
	
global putc
putc:
	push ebp
	mov ebp, esp

	xor eax, eax
	xor ebx, ebx

	mov ebx, [ebp+8]
	mov eax, [ebp+12]
	mov ah, 0x0f
	mov word [VGA_MEMORY+ebx], ax

	mov esp, ebp
	pop ebp
	ret 8
