#include <stdio.h>
#include <stdint.h>
#include "mips_decode.h"

void lift_special(MipsInsn in, FILE *out) {
    if (in.raw == 0) {
        fprintf(out, "  // nop\n");
        return;
    }
    switch (in.funct) {
        case 0x20: fprintf(out, "  r[%u] = r[%u] + r[%u];\n", in.rd, in.rs, in.rt); break;
        case 0x21: fprintf(out, "  r[%u] = r[%u] + r[%u];\n", in.rd, in.rs, in.rt); break;
        case 0x22: fprintf(out, "  r[%u] = r[%u] - r[%u];\n", in.rd, in.rs, in.rt); break;
        case 0x23: fprintf(out, "  r[%u] = r[%u] - r[%u];\n", in.rd, in.rs, in.rt); break;
        case 0x24: fprintf(out, "  r[%u] = r[%u] & r[%u];\n", in.rd, in.rs, in.rt); break;
        case 0x25: fprintf(out, "  r[%u] = r[%u] | r[%u];\n", in.rd, in.rs, in.rt); break;
        case 0x26: fprintf(out, "  r[%u] = r[%u] ^ r[%u];\n", in.rd, in.rs, in.rt); break;
        default: fprintf(out, "  // special funct 0x%X\n", in.funct); break;
    }
}

void lift_mem(MipsInsn in, FILE *out) {
    switch (in.op) {
        case 0x23:
            fprintf(out, "  r[%u] = mem_read32(r[%u] + %d);\n", in.rt, in.rs, in.simm);
            break;
        case 0x2B:
            fprintf(out, "  mem_write32(r[%u] + %d, r[%u]);\n", in.rs, in.simm, in.rt);
            break;
        default:
            fprintf(out, "  // unimpl op 0x%X\n", in.op);
            break;
    }
}

void lift_insn(MipsInsn in, FILE *out) {
    switch (in.op) {
        case 0x02:
            fprintf(out, "  // j target 0x%X (delay slot follows)\n", in.target << 2);
            fprintf(out, "  goto addr_0x%X;\n", in.target << 2);
            break;
        case 0x04:
            fprintf(out, "  if (r[%u] == r[%u]) goto branch_%d;\n", in.rs, in.rt, in.simm);
            break;
        case 0x05:
            fprintf(out, "  if (r[%u] != r[%u]) goto branch_%d;\n", in.rs, in.rt, in.simm);
            break;
        case 0x09: fprintf(out, "  r[%u] = r[%u] + %d;\n", in.rt, in.rs, in.simm); break;
        case 0x0D: fprintf(out, "  r[%u] = r[%u] | 0x%X;\n", in.rt, in.rs, in.imm); break;
        case 0x0F: fprintf(out, "  r[%u] = 0x%X;\n", in.rt, (uint32_t)in.imm << 16); break;
        case 0x00: lift_special(in, out); break;
        case 0x23:
        case 0x2B: lift_mem(in, out); break;
        default: fprintf(out, "  // unimpl op 0x%X\n", in.op); break;
    }
}
