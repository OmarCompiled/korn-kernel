VIDEO_MEMORY equ 0xb8000
WHITE_ON_BLACK equ 0x0F ;; refer to VGA text video mode

print_string_pm:
	mov edx, VIDEO_MEMORY

print_string_pm_loop:
	mov al, [ebx]
	mov ah, WHITE_ON_BLACK

	cmp al, 0
	je print_string_pm_end

	mov [edx], ax

	add [ebx], 1
	add [edx], 2

	jmp print_string_pm_loop

print_string_pm_end:
	popa
	ret
