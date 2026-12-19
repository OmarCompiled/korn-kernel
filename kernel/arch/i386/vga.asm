[BITS 32]
VGA_MEMORY equ 0xb8000

[extern _memset_asm]
[extern _memcpy_asm]

;; FOR DEBUGGING!!
global printx
printx:
	pusha

	mov byte [VGA_MEMORY], 'X'
	mov byte [VGA_MEMORY+1], 0x0f	

	popa
	ret

global print_prompt
print_prompt:
	pusha 

	push prompt
	call print		

	popa 
	ret

global backspace
backspace:
	pusha

	cmp byte [pos_x], prompt_len
	je end_backspace
	sub byte [pos_x], 1
	push ' '
	call putc
	sub byte [pos_x], 1

end_backspace:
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
	mov byte [pos_x], 0
	mov byte [pos_y], 0
	popa
	ret
	
global putc
putc:
	push ebx
	push ebp
	mov ebp, esp

	;xor eax, eax
	;xor ebx, ebx
	
	cmp byte [pos_x], 79
	jae update_pos

	mov ebx, [ebp+12]
	mov bh, 0x0f
	cmp bl, 10
	je update_pos

	movzx eax, byte [pos_y]
	imul eax, 160
	movzx ecx, byte [pos_x]
	shl ecx, 1

	mov word [VGA_MEMORY + eax + ecx], bx
	add byte [pos_x], 1
	jmp end_putc

update_pos:
	mov byte [pos_x], 0
	cmp byte [pos_y], 25
	jae scroll
	add byte [pos_y], 1
	jmp end_putc	

scroll:
	mov byte [pos_y], 0
	call clear_screen

end_putc:
	mov esp, ebp
	pop ebp
	pop ebx	
	ret 4

global print
print:
	push ebp
	mov ebp, esp

	mov eax, [ebp+8]
	mov esi, eax ;; string src

print_loop:
	cmp [esi], 0
	je print_end
	push [esi]
	call putc
	inc esi ;; lodsb does the same thing, ya 3abeet.
	jmp print_loop

print_end:
	mov esp, ebp
	pop ebp
	ret 4

global print_exception_message
print_exception_message:
	push ebp
	mov ebp, esp

	mov eax, [ebp+8] ;; int_no
	push [exceptions + eax*4]
	call print

	mov esp, ebp
	pop ebp
	ret 4

global pos_x
global pos_y

pos_x: db 0
pos_y: db 0

exceptions:
	dd msg_0
	dd msg_1
	dd msg_2
	dd msg_3
  dd msg_4
  dd msg_5
  dd msg_6
  dd msg_7
  dd msg_8
  dd msg_9
  dd msg_10
  dd msg_11
  dd msg_12
  dd msg_13
  dd msg_14
  dd msg_15
  dd msg_16
  dd msg_17
  dd msg_18
  dd msg_19
  dd msg_20
  dd msg_21
  dd msg_22
  dd msg_23
  dd msg_24
  dd msg_25
  dd msg_26
  dd msg_27
  dd msg_28
  dd msg_29
  dd msg_30
  dd msg_31

msg_0:	db "Division by Zero Error", 10, 0
msg_1:	db "Debug Exception", 10, 0
msg_2:	db "NMI Interrupt", 10, 0
msg_3:	db "Breakpoint", 10, 0
msg_4:	db "Overflow", 10, 0
msg_5:	db "BOUND Range Exceeded", 10, 0
msg_6:	db "Invalid Opcode", 10, 0
msg_7:	db "Device Not Available", 10, 0
msg_8:	db "Double Fault", 10, 0
msg_9:	db "Coprocessor Segment Overrun", 10, 0
msg_10: db "Invalid TSS", 10, 0
msg_11: db "Segment Not Present", 10, 0
msg_12: db "Stack-Segment Fault", 10, 0
msg_13: db "General Protection", 10, 0
msg_14: db "Page Fault", 10, 0
msg_15: db 0 ;; intel reserved; DO NOT USE!
msg_16: db "x87 FPU Floating-Point Error", 10, 0
msg_17: db "Alignment Check", 10, 0
msg_18: db "Machine Check", 10, 0 
msg_19: db "SIMD Floating-Point Exception", 10, 0
msg_20: db "Virtualization Exception", 10, 0
msg_21: db "Control Protection Exception", 10, 0
msg_22: db 0
msg_23: db 0
msg_24: db 0
msg_25: db 0
msg_26: db 0
msg_27: db 0
msg_28: db 0
msg_29: db 0
msg_30: db 0
msg_31: db 0 ;; N/A

prompt: db "korn-kernel> ", 0
prompt_len equ $ - prompt - 1

