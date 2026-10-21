[BITS 32]
VGA_MEM equ 0xb8000

[extern clear_screen]
[extern printx]
[extern putc]
[extern print]

global main
main:
	call clear_screen
	
; mov eax, 'X'
; mov ebx, 0
; push eax
; push ebx
; call putc
; pop ebx
; pop eax

	push 'X'
	push 0
	call putc

	push 'e'
	push 2
	call putc

	ret

