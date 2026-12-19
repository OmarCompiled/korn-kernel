#ifndef SYS_H
#define SYS_H

#include <stdint.h>

// what the stack looks like when we push, after calling isr
typedef struct {
	unsigned int gs, fs, es, ds;
	unsigned int edi, esi, ebp, esp, ebx, edx, ecx, eax;
	unsigned int int_no, error_code;
	unsigned int eip, cs, eflags, useresp, ss;   
} regs_t;

typedef regs_t stack_frame;

extern void putc(unsigned char ch) __attribute__((stdcall));
extern void print(unsigned char* str) __attribute__((stdcall));
extern void print_exception_message(unsigned int int_no) __attribute__((stdcall));
extern void clear_screen();
extern void backspace();
extern void print_prompt();

// witing these functions in C is safer
extern unsigned char inportb (unsigned short _port);
extern void outportb (unsigned short _port, unsigned char _data);

extern bool streq(char* string1, char* string2);
extern uint32_t strlen(char* str);

extern void set_kb_callback(void (*callback)(unsigned char scancode));

extern unsigned char kbdus[128];

#define PIC1_COMMAND 	0x20
#define PIC1_DATA			0x21
#define PIC2_COMMAND 	0xA0
#define PIC2_DATA			0xA1

#endif
