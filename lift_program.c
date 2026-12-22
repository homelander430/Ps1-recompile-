#include <stdio.h>
#include <stdint.h>
#include "psx_exe.h"
#include "mips_decode.h"

uint32_t read_le32(const uint8_t *p);
void lift_insn(MipsInsn in, uint32_t pc, FILE *out);

void lift_program(const PsxExeInfo *info, FILE *out) {
    if (!info || !out || !info->code_buf) {
        return;
    }

    fprintf(out, "void psx_entry(uint32_t r[32]) {\n");
    uint32_t i = 0;
    while (i + 4 <= info->text_size) {
        uint32_t raw = read_le32(info->code_buf + i);
        fprintf(out, "  off_%u:\n", i);
        lift_insn(mips_decode(raw), i, out);
        i += 4;
    }
    fprintf(out, "  off_%u:;\n", i);
    fprintf(out, "}\n");
}
