[BITS 32]
VGA_MEM equ 0xb8000

[extern clear_screen]
[extern printx]
[extern putc]
[extern ioport_in]
[extern ioport_out]
[extern idt_ptr]
[extern idt_install]

global idt_load
idt_load:
	lidt [idt_ptr]
	ret

global main
main:
	;call clear_screen
	call idt_install	

	jmp $
