#include "system.h"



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

void (*kb_callback)(unsigned char scancode);

void set_kb_callback(void (*callback)(unsigned char scancode)) {
	kb_callback = callback;
}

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

		if (kb_callback) {
			kb_callback(scancode);
		}
	}
}	

extern void irq_install_handler(int irq, void (*handler)(regs_t* r));
extern void shell(unsigned char scancode);

void kb_init() {
	irq_install_handler(1, kb_handler); 
	set_kb_callback(shell);
}
