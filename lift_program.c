#include <stdio.h>
#include <stdint.h>
#include "psx_exe.h"
#include "mips_decode.h"

uint32_t read_le32(const uint8_t *p);
void lift_insn(MipsInsn in, uint32_t pc, FILE *out);

static int is_branch_or_jump(uint32_t raw) {
    uint32_t op = (raw >> 26) & 0x3F;
    if (op == 0x02 || op == 0x03 || op == 0x04 || op == 0x05) {
        return 1;
    }
    if (op == 0x00 && (raw & 0x3F) == 0x08) {
        return 1;
    }
    return 0;
}

void lift_program(const PsxExeInfo *info, FILE *out) {
    if (!info || !out || !info->code_buf) {
        return;
    }

    fprintf(out, "void psx_entry(uint32_t r[32]) {\n");
    uint32_t i = 0;
    while (i + 4 <= info->text_size) {
        uint32_t raw = read_le32(info->code_buf + i);
        fprintf(out, "  off_%u:\n", i);

        if (is_branch_or_jump(raw) && i + 8 <= info->text_size) {
            uint32_t delay_raw = read_le32(info->code_buf + i + 4);
            fprintf(out, "  // delay slot at off_%u\n", i + 4);
            lift_insn(mips_decode(delay_raw), i + 4, out);
        }

        lift_insn(mips_decode(raw), i, out);
        i += 4;
    }
    fprintf(out, "  off_%u:;\n", i);
    fprintf(out, "}\n");
}
