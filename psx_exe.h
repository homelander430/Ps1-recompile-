#ifndef PSX_EXE_H
#define PSX_EXE_H

#include <stdint.h>

typedef struct PsxExeInfo {
    uint32_t initial_pc;
    uint32_t initial_gp;
    uint32_t load_addr;
    uint32_t text_size;
    uint32_t initial_sp;
    uint8_t *code_buf;
} PsxExeInfo;

int psx_exe_load(const char *path, PsxExeInfo *out);
void psx_exe_free(PsxExeInfo *info);

#endif // PSX_EXE_H