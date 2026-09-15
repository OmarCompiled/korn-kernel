; add 0x7C00 to every single address
[org 0x7C00]
[BITS 16]
main:
	xor ax, ax
	mov ds, ax
	mov ss, ax
	mov bp, 0x9000
	mov sp, bp ;; 0x7C00 + 0x200 ;; enough

	mov bx, MSG_RM
	call print_string_rm

	call enter_pm

	jmp $

%include "print_rm.asm"
%include "print_pm.asm"
%include "gdt.asm"
%include "enter_pm.asm"

[BITS 32]
pm_entry_point:
	call clear_screen

	mov ebx, MSG_PM
	call print_string_pm

	jmp $

	MSG_RM db "booted into real mode", 13, 10, 0
	MSG_PM db "entered real mode", 0
	times 510-($-$$) db 0
	dw 0xAA55
