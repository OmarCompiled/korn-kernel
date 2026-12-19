ASM=nasm
CC=gcc
LINKER=ld
FILES=kernel_entry.o kernel.o vga.o ports.o

kernel.o: kernel.asm
	${ASM} kernel.asm -f elf -o kernel.o

kernel_entry.o: kernel_entry.asm
	${ASM} kernel_entry.asm -f elf -o kernel_entry.o

int.o: ./arch/i386/idt.c ./arch/i386/isr.asm ./arch/i386/irq.asm
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/idt.c -o idt.o 
	${ASM} ./arch/i386/isr.asm -f elf -o isr.o
	${ASM} ./arch/i386/irq.asm -f elf -o irq.o
	${LINKER} -m elf_i386 -r idt.o irq.o isr.o -o int.o

kb.o: ./arch/i386/kb.c
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/kb.c -o kb.o

vga.o: ./arch/i386/vga.asm
	${ASM} ./arch/i386/vga.asm -f elf -o vga.o

ports.o: ./arch/i386/ports.c
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/ports.c -o ports.o

system.o: ./arch/i386/system.c
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/system.c -o system.o

shell.o: ./arch/i386/shell.c
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/shell.c -o shell.o

memory.o: ./arch/i386/memory.c ./arch/i386/memory.asm
	${ASM} ./arch/i386/memory.asm -f elf -o mem_asm.o
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/memory.c -o mem_c.o
	${LINKER} -m elf_i386 -r mem_asm.o mem_c.o -o memory.o

ram_fs.o: ./arch/i386/ram_fs.c
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/ram_fs.c -o ram_fs.o

utils.o: ./arch/i386/utils.c
	${CC} -ffreestanding -fno-pie -m32 -c ./arch/i386/utils.c -o utils.o

kernel.bin: kernel_entry.o kernel.o vga.o int.o kb.o ports.o shell.o system.o ram_fs.o memory.o utils.o
	${LINKER} -m elf_i386 -Ttext 0x1000 kernel_entry.o kernel.o system.o ports.o vga.o int.o shell.o kb.o memory.o ram_fs.o utils.o -o kernel.bin --oformat binary

clean:
	rm ./*.o

all: kernel.o kernel_entry.o kernel.bin clean

