

isr_common:
	pusha

	xor eax, eax
	mov ax, ds

	push eax
	
	mov ax, 0x10
	mov ds, ax	
	mov es, ax	
	mov fs, ax	
	mov gs, ax	

	push esp

	call i386_ISR_handler
	add esp, 4

	pop eax

	mov ds, ax	
	mov es, ax	
	mov fs, ax	
	mov gs, ax	

	popa
