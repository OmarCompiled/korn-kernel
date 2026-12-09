[BITS 32]
VGA_MEMORY equ 0xb8000

;; FOR DEBUGGING!!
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
	cmp ecx, 80*25*2
	jne clear_screen_loop
	popa
	ret
	
global putc
putc:
	push ebp
	mov ebp, esp

	;xor eax, eax
	;xor ebx, ebx
	
	cmp byte [pos_x], 160
	je update_pos

	mov ebx, [ebp+8]
	mov bh, 0x0f

	movzx eax, byte [pos_y]
	imul eax, 160
	movzx ecx, byte [pos_x]
	shl ecx, 1

	mov word [VGA_MEMORY + eax + ecx], bx
	add byte [pos_x], 1
	jmp end_putc

update_pos:
	mov byte [pos_x], 0
	add byte [pos_y], 1

end_putc:
	mov esp, ebp
	pop ebp
	ret 4

pos_x: db 0
pos_y: db 0
