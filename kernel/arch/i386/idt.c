#include <stdint.h>
#include "system.h"

extern void isr0();
extern void isr1();
extern void isr2();
extern void isr3();
extern void isr4();
extern void isr5();
extern void isr6();
extern void isr7();
extern void isr8();
extern void isr9();
extern void isr10();
extern void isr11();
extern void isr12();
extern void isr13();
extern void isr14();
extern void isr15();
extern void isr16();
extern void isr17();
extern void isr18();
extern void isr19();
extern void isr20();
extern void isr21();
extern void isr22();
extern void isr23();
extern void isr24();
extern void isr25();
extern void isr26();
extern void isr27();
extern void isr28();
extern void isr29();
extern void isr30();
extern void isr31();

typedef struct {
	uint16_t 	base_low;
	uint16_t 	segment_selector;
	uint8_t 	_reserved_;
	uint8_t 	flags;
	uint16_t 	base_high;
} __attribute__((packed)) idt_entry_t;


// For loading idtr 
typedef struct {
	uint16_t limit;
	uint32_t base;
} __attribute__((packed)) idt_ptr_t;

idt_entry_t idt[256];
idt_ptr_t idt_ptr;
unsigned char* exception_messages[] = {
	"Division by Zero",
	"Debug",
	"Non Maskable Interrupt",
	"Breakpoint",
	"Overflow"
};

extern void idt_load();

void idt_set_gate(uint8_t num, uint32_t base, uint16_t selector, uint8_t flags) {
	idt[num].base_low = (uint16_t)(base & 0x0000FFFF);
	idt[num].base_high = (base >> 16) & 0xFFFF;
	idt[num].segment_selector = selector;
	idt[num].flags = flags;
	idt[num]._reserved_ = 0;
}

void idt_install() {
	idt_ptr.limit = (sizeof(idt_entry_t) * 256) - 1;
	idt_ptr.base = (uint32_t)(&idt);

	idt_set_gate(0x00, (unsigned)isr0, 0x8, 0x8E);
	idt_set_gate(0x01, (unsigned)isr1, 0x8, 0x8E);
	idt_set_gate(0x02, (unsigned)isr2, 0x8, 0x8E);
	idt_set_gate(0x03, (unsigned)isr3, 0x8, 0x8E);
	idt_set_gate(0x04, (unsigned)isr4, 0x8, 0x8E);
	idt_set_gate(0x05, (unsigned)isr5, 0x8, 0x8E);
	idt_set_gate(0x06, (unsigned)isr6, 0x8, 0x8E);
	idt_set_gate(0x07, (unsigned)isr7, 0x8, 0x8E);
	idt_set_gate(0x08, (unsigned)isr8, 0x8, 0x8E);
	idt_set_gate(0x09, (unsigned)isr9, 0x8, 0x8E);
	idt_set_gate(0x0A, (unsigned)isr10, 0x8, 0x8E);
	idt_set_gate(0x0B, (unsigned)isr11, 0x8, 0x8E);
	idt_set_gate(0x0C, (unsigned)isr12, 0x8, 0x8E);
	idt_set_gate(0x0D, (unsigned)isr13, 0x8, 0x8E);
	idt_set_gate(0x0E, (unsigned)isr14, 0x8, 0x8E);
	idt_set_gate(0x0F, (unsigned)isr15, 0x8, 0x8E);
	idt_set_gate(0x10, (unsigned)isr16, 0x8, 0x8E);
	idt_set_gate(0x11, (unsigned)isr17, 0x8, 0x8E);
	idt_set_gate(0x12, (unsigned)isr18, 0x8, 0x8E);
	idt_set_gate(0x13, (unsigned)isr19, 0x8, 0x8E);
	idt_set_gate(0x14, (unsigned)isr20, 0x8, 0x8E);
	idt_set_gate(0x15, (unsigned)isr21, 0x8, 0x8E);
	idt_set_gate(0x16, (unsigned)isr22, 0x8, 0x8E);
	idt_set_gate(0x17, (unsigned)isr23, 0x8, 0x8E);
	idt_set_gate(0x18, (unsigned)isr24, 0x8, 0x8E);
	idt_set_gate(0x19, (unsigned)isr25, 0x8, 0x8E);
	idt_set_gate(0x1A, (unsigned)isr26, 0x8, 0x8E);
	idt_set_gate(0x1B, (unsigned)isr27, 0x8, 0x8E);
	idt_set_gate(0x1C, (unsigned)isr28, 0x8, 0x8E);
	idt_set_gate(0x1D, (unsigned)isr29, 0x8, 0x8E);
	idt_set_gate(0x1E, (unsigned)isr30, 0x8, 0x8E);
	idt_set_gate(0x1F, (unsigned)isr31, 0x8, 0x8E);

	idt_load();
}

void fault_handler(regs_t* r) {
	for (;;);
}

