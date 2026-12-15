#include "system.h"
#include "memory.h"

extern unsigned char kbdus[128];

unsigned char command_buffer[100];
int command_len;

extern int8_t ls();
extern void touch(unsigned char scancode);

void shell_kb_handler(unsigned char scancode) {
	if (scancode == 28) {
		// ENTER : Newline
		print("\n");
		// null terminate command buffer
		command_buffer[command_len] = '\0';
		// Handle command
		if (streq(command_buffer, "ls")) {
			ls();
		} else if (streq(command_buffer, "clear")) {
			clear_screen();
		} else if (streq(command_buffer, "touch")) {
			print("Enter file name: ");
			set_kb_callback(touch);
			memset((uint32_t)command_buffer, 0, sizeof(command_buffer));
			command_len = 0;
			return;
		} else if (streq(command_buffer, "vgainfo")) {
			//vga_info();
		} else if (streq(command_buffer, "vgafont")) {
			//vga_font();
		} else if (streq(command_buffer, "lspci")) {
			//lspci();
		} else if (streq(command_buffer, "ide")) {
			//idetest();
		} else if (streq(command_buffer, "halt")) {
			__asm__ __volatile__ ("hlt");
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

void shell() {
	set_kb_callback(shell_kb_handler);
}
