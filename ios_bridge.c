#include "ios_bridge.h"
#include <string.h>

int psx_ios_run_entry(uint32_t stack_ptr, uint32_t out_regs[32]) {
    uint32_t r[32];
    memset(r, 0, sizeof(r));
    r[29] = (stack_ptr != 0) ? stack_ptr : 0x801FFF00u;

    psx_entry(r);

    if (out_regs) {
        memcpy(out_regs, r, sizeof(r));
    }
    return 0;
}
