#include <stdint.h>
#include <string.h>

static uint8_t psx_ram[2 * 1024 * 1024];

uint32_t mem_read32(uint32_t addr) {
    uint32_t off = addr & 0x1FFFFCU;
    return (uint32_t)psx_ram[off] |
           ((uint32_t)psx_ram[off + 1] << 8) |
           ((uint32_t)psx_ram[off + 2] << 16) |
           ((uint32_t)psx_ram[off + 3] << 24);
}

void mem_write32(uint32_t addr, uint32_t val) {
    uint32_t off = addr & 0x1FFFFCU;
    psx_ram[off]     = (uint8_t)(val & 0xFFU);
    psx_ram[off + 1] = (uint8_t)((val >> 8) & 0xFFU);
    psx_ram[off + 2] = (uint8_t)((val >> 16) & 0xFFU);
    psx_ram[off + 3] = (uint8_t)((val >> 24) & 0xFFU);
}