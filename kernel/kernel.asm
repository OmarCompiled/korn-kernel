[BITS 32]

[extern clear_screen]
[extern printx]
[extern putc]
[extern print]
[extern print_prompt]
[extern idt_ptr]
[extern idt_install]
[extern irq_install]
[extern disable_cursor]
[extern kb_init]
[extern shell]
[extern ram_fs_init]

global idt_load
idt_load:
	lidt [idt_ptr]
	ret

global main
main:
	call clear_screen

	call idt_install
	push idt_msg
	call print
			
	call irq_install
	push irq_msg
	call print

	push welcome_msg
	call print

	call disable_cursor
	call print_prompt
	call kb_init
	sti

	call ram_fs_init

	call shell

	jmp $

idt_msg: db "[IDT installed]", 10, 0
irq_msg: db "[IRQs installed]", 10, 0
welcome_msg: db 10, "Welcome to the korn-kernel", 10, 0
