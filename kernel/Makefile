kernel.o: kernel.asm
	nasm kernel.asm -f elf -o kernel.o

kernel_entry.o: kernel_entry.asm
	nasm kernel_entry.asm -f elf -o kernel_entry.o

vga.o: ./arch/i386/vga.asm
	nasm -f elf ./arch/i386/vga.asm -o vga.o

idt.o: ./arch/i386/idt.c ./arch/i386/idt.asm
	gcc -m32 -ffreestanding -fno-pie -c ./arch/i386/idt.c -o idt_c.o
	nasm ./arch/i386/idt.asm -f elf -o idt_asm.o
	ld -m elf_i386 -r idt_asm.o idt_c.o -o idt.o

kernel.bin: kernel_entry.o kernel.o idt.o idt_asm.o vga.o
	ld -m elf_i386 -Ttext 0x1000 kernel_entry.o kernel.o vga.o idt.o -o kernel.bin --oformat binary

clean:
	rm ./*.o

all: kernel.o kernel_entry.o kernel.bin clean

