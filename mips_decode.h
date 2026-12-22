#ifndef MIPS_DECODE_H
#define MIPS_DECODE_H

#include <stdint.h>

typedef struct MipsInsn {
    uint32_t raw;
    uint8_t op;
    uint8_t rs;
    uint8_t rt;
    uint8_t rd;
    uint8_t shamt;
    uint8_t funct;
    uint16_t imm;
    int32_t simm;
    uint32_t target;
} MipsInsn;

static inline MipsInsn mips_decode(uint32_t raw) {
    uint8_t op = (raw >> 26) & 0x3F;
    uint8_t rs = (raw >> 21) & 0x1F;
    uint8_t rt = (raw >> 16) & 0x1F;
    uint8_t rd = (raw >> 11) & 0x1F;
    uint8_t shamt = (raw >> 6) & 0x1F;
    uint8_t funct = raw & 0x3F;
    uint16_t imm = raw & 0xFFFF;
    int32_t simm = (int32_t)(int16_t)(raw & 0xFFFF);
    uint32_t target = raw & 0x3FFFFFF;
    return (MipsInsn){raw, op, rs, rt, rd, shamt, funct, imm, simm, target};
}

#endif // MIPS_DECODE_H