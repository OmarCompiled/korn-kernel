#include "system.h"

bool streq(char* string1, char* string2) {
	int i = 0;
	while (true) {
		// Char mismatch? false
		if (string1[i] != string2[i]) {
			return false;
		}
		// They're equal, AND it's null char? We're done
		if (string1[i] == '\0') {
			break;
		}
		i++;
	}
	return true;
}

unsigned char kbdus[128] =
{
	0,  27, '1', '2', '3', '4', '5', '6', '7', '8',	/* 9 */
	'9', '0', '-', '=', '\b',	/* Backspace */
	'\t',			/* Tab */
	'q', 'w', 'e', 'r',	/* 19 */
	't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',	/* Enter key */
	0,			/* 29   - Control */
	'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',	/* 39 */
	'\'', '`',   0,		/* Left shift */
	'\\', 'z', 'x', 'c', 'v', 'b', 'n',			/* 49 */
	'm', ',', '.', '/',   0,				/* Right shift */
	'*',
	0,	/* Alt */
	' ',	/* Space bar */
	0,	/* Caps lock */
	0,	/* 59 - F1 key ... > */
	0,   0,   0,   0,   0,   0,   0,   0,
	0,	/* < ... F10 */
	0,	/* 69 - Num lock*/
	0,	/* Scroll Lock */
	0,	/* Home key */
	0,	/* Up Arrow */
	0,	/* Page Up */
	'-',
	0,	/* Left Arrow */
	0,
	0,	/* Right Arrow */
	'+',
	0,	/* 79 - End key*/
	0,	/* Down Arrow */
	0,	/* Page Down */
	0,	/* Insert Key */
	0,	/* Delete Key */
	0,   0,   0,
	0,	/* F11 Key */
	0,	/* F12 Key */
	0,	/* All other keys are undefined */
};		

void disable_cursor() {
	outportb(0x3D4, 0x0A);
	outportb(0x3D5, 0x20);
}

unsigned char command_buffer[100];
int command_len;

void kb_handler(regs_t* r) {
	unsigned char scancode;

	//scancode = inportb(0x60); // kb data buffer
	//if (scancode & 0x80) {
	//return;
	//}

	unsigned char status = inportb(0x64);
	// Lowest bit of status will be set if buffer not empty
	// (thanks mkeykernel)
	if (status & 0x1) {
		scancode = inportb(0x60);
		if (scancode < 0 || scancode >= 128) return;
		if (scancode == 28) {
			// ENTER : Newline
			print("\n");
			// null terminate command buffer
			command_buffer[command_len] = '\0';
			// Handle command
			if (streq(command_buffer, "ls")) {
				print("Filesystem not yet implemented.\n");
			} else if (streq(command_buffer, "clear")) {
				clear_screen();
			} else if (streq(command_buffer, "vga")) {
				//vga_enter();
			} else if (streq(command_buffer, "vgainfo")) {
				//vga_info();
			} else if (streq(command_buffer, "vgafont")) {
				//vga_font();
			} else if (streq(command_buffer, "lspci")) {
				//lspci();
			} else if (streq(command_buffer, "ide")) {
				//idetest();
			} else if (streq(command_buffer, "halt")) {
				main();
			} else if (streq(command_buffer, "help")) {
				print("\n");
				print("clear: Clear screen\n");
				print("ls: List files\n");
				print("lspci: Enumerate PCI devices\n");
				print("ide: Run ide test\n");
				print("vga: Run VGA test\n");
				print("vgainfo: Print VGA info\n");
				print("\n");
			} else if (command_len < 1) {
				// do nothing
			} else {
				print("Command not found: ");
				print(command_buffer);
				print("\n");
				print("Write `help` to see commands.\n");
			}
			command_len = 0;
			print_prompt();
		} else if (scancode == 14) {
			// BACKSPACE: Move back one unless on prompt
			backspace();
			if (command_len > 0) {
				command_len--;
			}
		} else if (scancode == 1) {
			// ESCAPE
			//vga_exit();
		} else {
			if (command_len >= 100) return;
			command_buffer[command_len++] = kbdus[scancode];
			putc(kbdus[scancode]);
		}
	}	
}

extern void irq_install_handler(int irq, void (*handler)(regs_t* r));

void kb_init() {
	irq_install_handler(1, kb_handler); 
}
