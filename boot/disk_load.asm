[BITS 16]
disk_load:
	pusha

	push dx
	;; using BIOS interrupt 0x13, ah = 0x02
	;; Low level disk read
	mov ah, 0x02
	mov al, dh
	mov ch, 0
	mov cl, 2
	mov dh, 0

	int 0x13

	pop dx

	jc disk_error

	cmp al, dh ;; not sure why al and not ah
	jne disk_error

	popa
	ret

	disk_error:
		mov bx, ERROR_MSG
		call print_string_rm
		jmp $

	ERROR_MSG:
		db "DISK ERROR", 0
