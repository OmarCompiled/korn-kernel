[org 0x1000]
jmp main

%include "../boot/print_pm.asm"

main:
	mov ebx, MSG
	call print_string_pm 
	jmp $

MSG: db "WHAT IS HAPPENDING?", 0
