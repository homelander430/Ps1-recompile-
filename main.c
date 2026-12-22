#include <stdio.h>
#include "psx_exe.h"

void lift_program(const PsxExeInfo *info, FILE *out);

int main(int argc, char **argv) {
    PsxExeInfo exe;
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <exe_name> <output_file>\n", argv[0]);
        return 1;
    }

    if (psx_exe_load(argv[1], &exe)) {
        fprintf(stderr, "Failed to load exe: %s\n", argv[1]);
        return 1;
    }

    FILE *out = fopen(argv[2], "w");
    if (!out) {
        fprintf(stderr, "Failed to open output file: %s\n", argv[2]);
        psx_exe_free(&exe);
        return 1;
    }

    lift_program(&exe, out);

    psx_exe_free(&exe);
    fclose(out);
    return 0;
}