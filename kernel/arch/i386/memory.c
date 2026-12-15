#include "system.h"
#include "memory.h"

void memset(uint32_t address, uint32_t value, uint32_t size) {
	_memset_asm(address, value, size);	
}

void memcpy(uint32_t dest, uint32_t src, uint32_t size) {
	_memcpy_asm(dest, src, size);
}
