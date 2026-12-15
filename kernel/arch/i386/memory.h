#ifndef MEM_H
#define MEM_H

extern void _memset_asm(uint32_t address, uint32_t value, uint32_t size);
extern void _memcpy_asm(uint32_t dest, uint32_t src, uint32_t size);

void memset(uint32_t address, uint32_t value, uint32_t size);
void memcpy(uint32_t dest, uint32_t src, uint32_t size);

#endif
