#define VGA_MEMORY 0xb8000

int
main() {
	volatile unsigned char* vga_mem= (volatile unsigned char*)VGA_MEMORY;
	for (int i = 0; i < 160*25; i += 2) {
		// don't forget the endianness
		vga_mem[i] = ' ';
		vga_mem[i+1] = 0x00;
	}

	vga_mem[0] = 'X';
	vga_mem[1] = 0x0f;
}
