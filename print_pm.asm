[BITS 32]
print_string_pm:
	pusha
	mov edx, 0xb8000

print_string_pm_loop:
	mov al, [ebx]
	mov ah, 0x0f

	cmp al, 0
	je print_string_pm_end

	mov [edx], ax

	add ebx, 1
	add edx, 2

	jmp print_string_pm_loop

print_string_pm_end:
	popa
	ret

clear_screen:
	pusha
	mov edx, 0xb8000
	mov ecx, 80*25

fill_vga_mem_zero:
	mov al, 0x20
	mov ah, 0x0

	mov [edx], ax

	add edx, 2
	dec ecx
	cmp ecx, 0
	jnz fill_vga_mem_zero	

	popa
	ret
