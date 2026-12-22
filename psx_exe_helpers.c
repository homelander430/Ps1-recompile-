#include <stdint.h>
#include <stdlib.h>
#include "psx_exe.h"

uint32_t read_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

void psx_exe_free(PsxExeInfo *info) {
    if (info) {
        if (info->code_buf) {
            free(info->code_buf);
            info->code_buf = NULL;
        }
        info->text_size = 0;
    }
}