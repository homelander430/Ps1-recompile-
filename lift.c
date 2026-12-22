#include <stdio.h>
#include <stdint.h>
#include "mips_decode.h"

static void emit_r_write(FILE *out, uint32_t reg, const char *expr) {
    if (reg == 0) {
        fprintf(out, "  // write to $zero ignored (%s)\n", expr);
        return;
    }
    fprintf(out, "  r[%u] = %s;\n", reg, expr);
}

void lift_special(MipsInsn in, uint32_t pc, FILE *out) {
    if (in.raw == 0) {
        fprintf(out, "  // nop\n");
        return;
    }
    char buf[128];
    switch (in.funct) {
        case 0x00:
            snprintf(buf, sizeof(buf), "r[%u] << %u", in.rt, in.shamt);
            emit_r_write(out, in.rd, buf);
            break;
        case 0x02:
            snprintf(buf, sizeof(buf), "r[%u] >> %u", in.rt, in.shamt);
            emit_r_write(out, in.rd, buf);
            break;
        case 0x08:
            fprintf(out, "  // jr r[%u] (delay slot follows)\n", in.rs);
            fprintf(out, "  return;\n");
            break;
        case 0x20:
        case 0x21:
            snprintf(buf, sizeof(buf), "r[%u] + r[%u]", in.rs, in.rt);
            emit_r_write(out, in.rd, buf);
            break;
        case 0x22:
        case 0x23:
            snprintf(buf, sizeof(buf), "r[%u] - r[%u]", in.rs, in.rt);
            emit_r_write(out, in.rd, buf);
            break;
        case 0x24:
            snprintf(buf, sizeof(buf), "r[%u] & r[%u]", in.rs, in.rt);
            emit_r_write(out, in.rd, buf);
            break;
        case 0x25:
            snprintf(buf, sizeof(buf), "r[%u] | r[%u]", in.rs, in.rt);
            emit_r_write(out, in.rd, buf);
            break;
        case 0x26:
            snprintf(buf, sizeof(buf), "r[%u] ^ r[%u]", in.rs, in.rt);
            emit_r_write(out, in.rd, buf);
            break;
        case 0x2B:
            snprintf(buf, sizeof(buf), "(r[%u] < r[%u]) ? 1u : 0u", in.rs, in.rt);
            emit_r_write(out, in.rd, buf);
            break;
        default:
            fprintf(out, "  // special funct 0x%X at off_%u\n", in.funct, pc);
            break;
    }
}

void lift_mem(MipsInsn in, FILE *out) {
    char buf[128];
    switch (in.op) {
        case 0x23:
            snprintf(buf, sizeof(buf), "mem_read32(r[%u] + %d)", in.rs, in.simm);
            emit_r_write(out, in.rt, buf);
            break;
        case 0x2B:
            fprintf(out, "  mem_write32(r[%u] + %d, r[%u]);\n", in.rs, in.simm, in.rt);
            break;
        default:
            fprintf(out, "  // unimpl op 0x%X\n", in.op);
            break;
    }
}

void lift_insn(MipsInsn in, uint32_t pc, FILE *out) {
    char buf[128];
    switch (in.op) {
        case 0x02:
            fprintf(out, "  // j target 0x%X (delay slot follows)\n", in.target << 2);
            fprintf(out, "  goto off_%u;\n", (uint32_t)(in.target << 2));
            break;
        case 0x03: {
            uint32_t target = (uint32_t)(in.target << 2);
            snprintf(buf, sizeof(buf), "0x%Xu", pc + 8);
            emit_r_write(out, 31, buf);
            fprintf(out, "  // jal target 0x%X (delay slot follows)\n", target);
            fprintf(out, "  goto off_%u;\n", target);
            break;
        }
        case 0x04: {
            uint32_t target = pc + 4 + (uint32_t)((int32_t)in.simm << 2);
            fprintf(out, "  if (r[%u] == r[%u]) goto off_%u;\n", in.rs, in.rt, target);
            break;
        }
        case 0x05: {
            uint32_t target = pc + 4 + (uint32_t)((int32_t)in.simm << 2);
            fprintf(out, "  if (r[%u] != r[%u]) goto off_%u;\n", in.rs, in.rt, target);
            break;
        }
        case 0x09:
            snprintf(buf, sizeof(buf), "r[%u] + %d", in.rs, in.simm);
            emit_r_write(out, in.rt, buf);
            break;
        case 0x0D:
            snprintf(buf, sizeof(buf), "r[%u] | 0x%X", in.rs, in.imm);
            emit_r_write(out, in.rt, buf);
            break;
        case 0x0F:
            snprintf(buf, sizeof(buf), "0x%X", (uint32_t)in.imm << 16);
            emit_r_write(out, in.rt, buf);
            break;
        case 0x00:
            lift_special(in, pc, out);
            break;
        case 0x23:
        case 0x2B:
            lift_mem(in, out);
            break;
        default:
            fprintf(out, "  // unimpl op 0x%X\n", in.op);
            break;
    }
}
