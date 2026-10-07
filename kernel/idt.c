#include <stdint.h>
#include "idt.h"

typedef struct {
	uint16_t offset_low;
	uint16_t segment_selector;
	uint8_t reserved;
	uint8_t flags;
	uint16_t offset_high;
} __attribute__((packed)) IDT_entry;

typedef struct {
	uint16_t size;
	IDT_entry* offset;
} __attribute__((packed)) IDT_descriptor;

typedef enum {
	IDT_FLAG_GATE_TASK = 0x5,
	IDT_FLAG_GATE_16BIT_INT = 0x6,
	IDT_FLAG_GATE_16BIT_TRAP = 0x7,
	IDT_FLAG_GATE_32BIT_INT  = 0xE,
	IDT_FLAG_GATE_32BIT_TRAP = 0xF,

	// 5 bits precede DPL;
	// refer to osdev wiki: IDT page
	IDT_FLAG_RING0 = (0 << 5),
	IDT_FLAG_RING1 = (1 << 5),
	IDT_FLAG_RING2 = (2 << 5),
	IDT_FLAG_RING3 = (3 << 5),

	IDT_FLAG_PRESENT = 0x80,
} IDT_flags;

IDT_entry idt[256]; 
IDT_descriptor idt_descriptor = {sizeof(idt) - 1, idt};

void i386_load_IDT(IDT_descriptor* idt_descriptor);

//void i386_IDT_set_gate(uint8_t interrupt, void* base, uint16_t segment_descriptor, uint8_t flags) {
	
//}
