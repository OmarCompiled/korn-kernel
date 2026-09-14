jmp main

%include "bios_print.asm"

main:
    mov ax, 0x07C0
    mov ds, ax

    mov si, msg
    cld

    bios_print msg

hang:
    jmp hang

msg db "Hello World", 13, 10, 0
    times 510 - ($ - $$) db 0
    db 0x55
    db 0xAA
