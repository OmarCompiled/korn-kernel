[org 0x7C00]
	jmp main

%include "print_rm.asm"
%include "print_pm.asm"

main:
	xor ax, ax
	mov ds, ax
	mov ss, ax
	mov sp, 0x9C00 ;; 0x7C00 + 0x200 ;; enough

	print_string_rm msg
	jmp $      ; loop forever

	msg db "Hello x86", 13, 10, 0
	times 510-($-$$) db 0  ; fill sector w/ 0's
	dw 0xAA55        ; req'd by some BIOSes
