kernel.o: kernel.c
	gcc -m32 -ffreestanding -fno-pie -c kernel.c -o kernel.o

kernel_entry.o: kernel_entry.asm
	nasm kernel_entry.asm -f elf -o kernel_entry.o

idt.o: idt.c idt.asm
	gcc -m32 -ffreestanding -fno-pie -c idt.c -o idt_c.o
	nasm idt.asm -f elf -o idt_asm.o
	ld -m elf_i386 -r idt_asm.o idt_c.o -o idt.o

kernel.bin: kernel_entry.o kernel.o idt.o idt_asm.o
	ld -m elf_i386 -Ttext 0x1000 kernel_entry.o kernel.o idt.o -o kernel.bin --oformat binary

clean:
	rm ./*.o

all: kernel.o kernel_entry.o kernel.bin clean

