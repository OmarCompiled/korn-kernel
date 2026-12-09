ASM=nasm
CC=gcc
LINKER=ld
FILES=kernel_entry.o kernel.o vga.o ports.o

kernel.o: kernel.asm
	${ASM} kernel.asm -f elf -o kernel.o

kernel_entry.o: kernel_entry.asm
	${ASM} kernel_entry.asm -f elf -o kernel_entry.o

int.o: ./arch/i386/idt.c ./arch/i386/isr.asm
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/idt.c -o idt.o 
	${ASM} ./arch/i386/isr.asm -f elf -o isr.o
	${LINKER} -m elf_i386 -r idt.o isr.o -o int.o

vga.o: ./arch/i386/vga.asm
	${ASM} ./arch/i386/vga.asm -f elf -o vga.o

ports.o: ./arch/i386/ports.asm
	${ASM} ./arch/i386/ports.asm -f elf -o ports.o

kernel.bin: kernel_entry.o kernel.o ports.o vga.o int.o  
	${LINKER} -m elf_i386 -Ttext 0x1000 kernel_entry.o kernel.o int.o vga.o ports.o -o kernel.bin --oformat binary

clean:
	rm ./*.o

all: kernel.o kernel_entry.o kernel.bin clean

