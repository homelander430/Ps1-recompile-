#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "psx_exe.h"

uint32_t read_le32(const uint8_t *p);

int psx_exe_load(const char *path, PsxExeInfo *out) {
    if (!path || !out) return 1;
    memset(out, 0, sizeof(*out));

    FILE *fp = fopen(path, "rb");
    if (!fp) return 1;

    uint8_t hdr[2048];
    if (fread(hdr, 1, sizeof(hdr), fp) != sizeof(hdr)) {
        fclose(fp);
        return 1;
    }

    if (memcmp(hdr, "PS-X EXE", 8) != 0) {
        fclose(fp);
        return 1;
    }

    out->initial_pc = read_le32(hdr + 0x10);
    out->initial_gp = read_le32(hdr + 0x14);
    out->load_addr  = read_le32(hdr + 0x18);
    out->text_size  = read_le32(hdr + 0x1C);
    out->initial_sp = read_le32(hdr + 0x30) + read_le32(hdr + 0x34);

    if (out->text_size > 0) {
        out->code_buf = (uint8_t *)malloc(out->text_size);
        if (!out->code_buf) {
            fclose(fp);
            return 1;
        }

        if (fseek(fp, 0x800, SEEK_SET) != 0 ||
            fread(out->code_buf, 1, out->text_size, fp) != out->text_size) {
            psx_exe_free(out);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}