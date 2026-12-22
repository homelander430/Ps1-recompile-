#ifndef PS1_IOS_BRIDGE_H
#define PS1_IOS_BRIDGE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void psx_entry(uint32_t r[32]);
uint32_t mem_read32(uint32_t addr);
void mem_write32(uint32_t addr, uint32_t val);

int psx_ios_run_entry(uint32_t stack_ptr, uint32_t out_regs[32]);

#ifdef __cplusplus
}
#endif

#endif
