#include "mos6502.h"
#include "common.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

mos6502 mos6502_make(void) {
    mos6502 cpu = {
        .a      = 0,
        .x      = 0,
        .y      = 0,
        .sp     = 0xFD,
        .status = 0,
        .pc     = 0,
    };

    STATUS_SET(cpu.sp, STATUS_FLAG_INTERRUPT);

    return cpu;
}

void mos6502_free(mos6502* cpu) { UNUSED(cpu); }

void mos6502_load(mos6502* cpu, const char* path) {
    UNUSED(cpu);

    FILE* file = fopen(path, "rb");

    if (!file) {
        LogError("Load ROM error: %d (%s)", errno, strerror(errno));
        return;
    }

    fseek(file, 0, SEEK_END);
    u64 len = ftell(file);
    fseek(file, 0, SEEK_SET);

    u8* buffer = malloc(len);
    UNUSED(fread(buffer, len, 1, file));
    fclose(file);

    free(buffer);
}
