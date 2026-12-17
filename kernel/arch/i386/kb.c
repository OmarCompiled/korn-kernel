#include "system.h"

uint8_t right_shift_pressed = 0;
uint8_t left_shift_pressed = 0;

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

unsigned char kbdus_shift[128] =
{
	0,  27, '!', '@', '#', '$', '%', '^', '&', '*',  /* 9 */
	'(', ')', '_', '+', '\b',                         /* Backspace */
	'\t',                                            /* Tab */
	'Q', 'W', 'E', 'R',                              /* 19 */
	'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',    /* Enter */
	0,                                               /* Control */
	'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':',
	'"', '~', 0,                                     /* Left Shift */
	'|', 'Z', 'X', 'C', 'V', 'B', 'N',
	'M', '<', '>', '?', 0,                           /* Right Shift */
	'*',
	0,                                               /* Alt */
	' ',                                             /* Space */
	0,                                               /* Caps Lock */
	0, 0, 0, 0, 0, 0, 0, 0, 0,                      /* F1-F9 */
	0,                                               /* F10 */
	0,                                               /* Num Lock */
	0,                                               /* Scroll Lock */
	0, 0, 0,                                         /* Home, Up, Page Up */
	'_',                                             /* Keypad - (unchanged) */
	0, 0, 0,                                         /* Left, Center, Right */
	'+',                                             /* Keypad + */
	0, 0, 0, 0, 0,                                   /* Navigation */
	0, 0, 0,                                         /* Remaining keys */
	0,                                               /* F11 */
	0,                                               /* F12 */
	0                                                /* Undefined */
};

void disable_cursor() {
	outportb(0x3D4, 0x0A);
	outportb(0x3D5, 0x20);
}

void (*kb_callback)(unsigned char ch);

void set_kb_callback(void (*callback)(unsigned char ch)) {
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
		//if (scancode < 0 || scancode >= 128) return;

		if (scancode == 0x2A) {
			left_shift_pressed = 1;
			return;
		}

		if (scancode == 0x36) {
			right_shift_pressed = 1;
			return;
		}

		if (scancode == 0xAA) {
			left_shift_pressed = 0;
			return;
		}

		if (scancode == 0xB6) {
			right_shift_pressed = 0;	
			return;
		}

		if (scancode & 0x80) return;

		if (left_shift_pressed || right_shift_pressed) {
			if (kb_callback) {
				kb_callback(kbdus_shift[scancode]);
			}
		} else {
			if (kb_callback) {
				kb_callback(kbdus[scancode]);
			}
		}
	}	
}

extern void irq_install_handler(int irq, void (*handler)(regs_t* r));
extern void shell(unsigned char ch);

void kb_init() {
	irq_install_handler(1, kb_handler); 
}
