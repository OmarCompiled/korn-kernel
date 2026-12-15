; add 0x7C00 to every single address
[org 0x7C00]

KERNEL_OFFSET equ 0x1000

[BITS 16]
start:
	mov [BOOT_DRIVE], dl
	
	xor ax, ax
	mov ds, ax
	mov ss, ax
	mov es, ax
	mov bp, 0x9C00
	mov sp, bp ;; 0x7C00 + 0x200 ;; enough

	mov bx, MSG_RM
	call print_string_rm

	call load_kernel

	call enter_pm

	jmp $

%include "print_rm.asm"
%include "disk_load.asm"
%include "print_pm.asm"
%include "gdt.asm"
%include "enter_pm.asm"

[BITS 16]
load_kernel:
	mov bx, MSG_LOAD_KERNEL
	call print_string_rm

	mov bx, KERNEL_OFFSET
	mov dh, 25 ;; number of sectors to load
	mov dl, [BOOT_DRIVE]
	call disk_load

	ret

[BITS 32]
pm_entry_point:
	call clear_screen

	mov ebx, MSG_PM
	call print_string_pm

	mov eax, KERNEL_OFFSET
	call eax

	jmp $
	
BOOT_DRIVE: db 0x0

MSG_RM:  db "booted into real mode", 13, 10, 0
MSG_PM: db "entered real mode", 0
MSG_LOAD_KERNEL: db "loading kernel into memory", 13, 10, 0

times 510-($-$$) db 0
dw 0xAA55
