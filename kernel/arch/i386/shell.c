#include "system.h"
#include "memory.h"
#include "shell.h"

extern int8_t ls(int argc, char** argv);
extern int8_t echo(int argc, char** argv);
extern int8_t touch(int argc, char** argv);

unsigned char command_buffer[128];
char token_buffer[128][128];
char* argv_ptrs[128];
int command_len;

void shell_kb_handler(unsigned char ch) {
	if (ch == '\n') {
		// ENTER : Newline
		putc(ch);
		// null terminate command buffer
		command_buffer[command_len] = '\0';
		command_len = 0;	

		// dispatch point
		shell_main(command_buffer);

		print_prompt();
	} else if (ch == '\b') {
		// BACKSPACE: Move back one unless on prompt
		backspace();
		if (command_len > 0) {
			command_len--;
		}
	} else {
		if (command_len >= 100) return;
		command_buffer[command_len++] = ch;
		putc(ch);
	}
}

void shell_main(unsigned char* command_buffer) {		
	int token_len = 0;
	int argc = 0;
	int i = 0;
	while (command_buffer[i] != '\0') {
		if (command_buffer[i] == ' ') {
			if (token_len > 0) {
				token_buffer[argc][token_len] = '\0';
				argc++;
				token_len = 0;	
			}
		} else {
			token_buffer[argc][token_len] = command_buffer[i];
			token_len++;
		}

		i++;
	}
	if (token_len > 0) {
		token_buffer[argc][token_len] = '\0';
		argc++;
	}

	if (argc == 0) {
		return;
	}

	for (int i = 0; i < argc; i++) {
		argv_ptrs[i] = token_buffer[i];
	}

	char** argv = argv_ptrs;

	if (streq(argv[0], "ls")) {
		ls(argc, argv);
	} else if (streq(argv[0], "clear")) {
		clear_screen();
	} else if (streq(argv[0], "touch")) {
		touch(argc, argv);
	} else if (streq(argv[0], "halt")) {
		__asm__ __volatile__ ("hlt");
	} else if (streq(argv[0], "help")) {
		print("\n");
		print("clear: Clear screen\n");
		print("ls: List files\n");
		print("touch: Create an empty file\n");
		print("echo: print a string or variable\n");
		print("\n");
	} else if (streq(argv[0], "echo")) {
		echo(argc, argv);
	} else {
		print("unkown command: ");
		print(argv[0]);
		print("\n");
	}
}

void shell() {
	set_kb_callback(shell_kb_handler);
	print_prompt();
}
