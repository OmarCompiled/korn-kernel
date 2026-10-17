[BITS 32]
VGA_MEM equ 0xb8000

[extern clear_screen]
[extern printx]
[extern putc]
[extern print]

global main
main:
	call clear_screen
	
	push 0
	push 'X'
	call putc

	ret

