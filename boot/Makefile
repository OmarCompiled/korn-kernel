boot.bin: boot.asm
	nasm -f bin boot.asm -o boot.bin

os: boot.bin ../kernel/kernel.bin
	cat boot.bin ../kernel/kernel.bin > os

all: boot.bin os
