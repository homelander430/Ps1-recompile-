#include <stdint.h>
#include <string.h>

static uint8_t psx_ram[2u * 1024u * 1024u];
static int psx_ram_ready = 0;

static void ensure_ram_init(void) {
    if (!psx_ram_ready) {
        memset(psx_ram, 0, sizeof(psx_ram));
        psx_ram_ready = 1;
    }
}

uint32_t mem_read32(uint32_t addr) {
    ensure_ram_init();
    uint32_t phys = addr & 0x1FFFFFFFu;
    if (phys < sizeof(psx_ram)) {
        uint32_t aligned = phys & ~3u;
        uint32_t val = 0;
        memcpy(&val, psx_ram + aligned, sizeof(val));
        return val;
    }
    return 0;
}

void mem_write32(uint32_t addr, uint32_t val) {
    ensure_ram_init();
    uint32_t phys = addr & 0x1FFFFFFFu;
    if (phys < sizeof(psx_ram)) {
        uint32_t aligned = phys & ~3u;
        memcpy(psx_ram + aligned, &val, sizeof(val));
    }
}
