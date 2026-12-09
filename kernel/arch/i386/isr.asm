global isr0
isr0:
	cli
	push dword 0 ;; dummy error code
	push dword 0 ;; dummy return code
	jmp isr_common_handler

global isr1
isr1:
	cli
	push dword 0
	push dword 1
	jmp isr_common_handler

global isr2
isr2:
	cli
	push dword 0
	push dword 2
	jmp isr_common_handler


global isr3
isr3:
	cli
	push dword 0
	push dword 3
	jmp isr_common_handler

global isr4
isr4:
	cli
	push dword 0
	push dword 4
	jmp isr_common_handler

global isr5
isr5:
	cli
	push dword 0
	push dword 5
	jmp isr_common_handler

global isr6
isr6:
	cli
	push dword 0
	push dword 6
	jmp isr_common_handler


global isr7
isr7:
	cli
	push dword 0
	push dword 7
	jmp isr_common_handler

global isr8
isr8:
	cli
	push dword 8
	jmp isr_common_handler

global isr9
isr9:
	cli
	push dword 0
	push dword 9
	jmp isr_common_handler

global isr10
isr10:
	cli
	push dword 10
	jmp isr_common_handler

global isr11
isr11:
	cli
	push dword 11
	jmp isr_common_handler

global isr12
isr12:
	cli
	push dword 12
	jmp isr_common_handler

global isr13
isr13:
	cli
	push dword 13
	jmp isr_common_handler

global isr14
isr14:
	cli
	push dword 14
	jmp isr_common_handler

global isr15
isr15:
	cli
	push dword 0
	push dword 15
	jmp isr_common_handler

global isr16
isr16:
	cli
	push dword 0
	push dword 16
	jmp isr_common_handler

global isr17
isr17:
	cli
	push dword 17
	jmp isr_common_handler

global isr18
isr18:
	cli
	push dword 0
	push dword 18
	jmp isr_common_handler

global isr19
isr19:
	cli
	push dword 0
	push dword 19
	jmp isr_common_handler

global isr20
isr20:
	cli
	push dword 0
	push dword 20
	jmp isr_common_handler

global isr21
isr21:
	cli
	push dword 21
	jmp isr_common_handler

global isr22
isr22:
	cli
	push dword 0
	push dword 22
	jmp isr_common_handler

global isr23
isr23:
	cli
	push dword 0
	push dword 23
	jmp isr_common_handler

global isr24
isr24:
	cli
	push dword 0
	push dword 24
	jmp isr_common_handler

global isr25
isr25:
	cli
	push dword 0
	push dword 25
	jmp isr_common_handler

global isr26
isr26:
	cli
	push dword 0
	push dword 26
	jmp isr_common_handler

global isr27
isr27:
	cli
	push dword 0
	push dword 27
	jmp isr_common_handler

global isr28
isr28:
	cli
	push dword 0
	push dword 28
	jmp isr_common_handler

global isr29
isr29:
	cli
	push dword 0
	push dword 29
	jmp isr_common_handler

global isr30
isr30:
	cli
	push dword 0
	push dword 30
	jmp isr_common_handler

global isr31
isr31:
	cli
	push dword 0
	push dword 31
	jmp isr_common_handler

extern fault_handler
isr_common_handler:
	pusha
	push ds
	push es
	push fs
	push gs
	mov ax, 0x10 ;; kernel data segment
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	mov eax, esp
	push eax
	mov eax, fault_handler ;; every isr points to this function
	call eax ;; special call, saves eip
	pop eax
	pop gs
	pop fs
	pop es
	pop ds
	popa
	add esp, 8
	iret
