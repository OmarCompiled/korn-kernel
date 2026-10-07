;; void i386_load_IDT(IDT_descriptor* idt_descriptor);

global i386_load_IDT
i386_load_IDT:
	;; this is essentially stack argument passing
	push ebp
	mov ebp, esp

	mov eax, [ebp + 8]
	lidt [eax]

	mov esp, ebp
	pop ebp
	ret

