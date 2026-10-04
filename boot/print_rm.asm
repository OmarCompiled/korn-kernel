[BITS 16]
print_string_rm:
	pusha
	mov si, bx 

print_string_rm_loop:
	lodsb
	or al, al
	jz print_string_rm_end
	mov ah, 0x0E
	int 0x10
	jmp print_string_rm_loop

print_string_rm_end:
	popa
	ret
