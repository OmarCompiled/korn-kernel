gdt_start:

gdt_null: ;; first entry of gdt
	dd 0x0  ;; should be the null descriptor
	dd 0x0  ;; shall never be referenced

gdt_code:		;	relative : physical/actual
	dw 0xffff ; limit 0-15 (bits 0 - 15)
	dw 0x0		;	base 0-15 (bits 16 - 31)
	db 0x0 		;	base 16-23 (bits 32 - 39)
	db 10011010b		;	access byte (bits 40 - 47)
	db 11001111b 		;	flags, limit 16-19 (bits 48 - 55)
	db 0x0					;	base 24-31 (bits 56-63)

gdt_data:		;	relative : physical/actual
	dw 0xffff ; limit 0-15 (bits 0 - 15)
	dw 0x0		;	base 0-15 (bits 16 - 31)
	db 0x0 		;	base 16-23 (bits 32 - 39)
	db 10010010b		;	access byte (bits 40 - 47)
	db 11001111b 		;	flags, limit 16-19 (bits 48 - 55)
	db 0x0					;	base 24-31 (bits 56-63)

gdt_end:


gdt_descriptor:
	dw gdt_end - gdt_start - 1 ; size
	dd gdt_start	; start address

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

global gdt_install
gdt_install:
	lgdt [gdt_descriptor]

	jmp CODE_SEG:reload_cs

reload_cs:
	mov ax, CODE_SEG
	mov ds, ax
	mov ss, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	ret
