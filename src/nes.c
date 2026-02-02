#include "nes.h"
#include "common.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INES_TRAINER_LEN 512

void load_iNes(const char* path) {
    FILE* file = fopen(path, "rb");

    if (!file) {
        LogError("Load ROM error: %d (%s)", errno, strerror(errno));
        return;
    }

    iNesHeader header = {0};
    UNUSED(fread(&header, sizeof(iNesHeader), 1, file));

    if (BIT_GET(header.flags6, FLAGS6_TRAINER)) {
        u8 trainer[INES_TRAINER_LEN];
        UNUSED(fread(&trainer, INES_TRAINER_LEN, 1, file));
    }

    if (memcmp(header.constant, (u8[]){0x4E, 0x45, 0x52, 0x1A}, 4) != 0) {
        LogError("invalid iNes header, expected constant \"nes\"");
        return;
    }

    u32 prg_rom_len = 16384 * header.prg_len;
    u8* prg_rom     = malloc(prg_rom_len);
    UNUSED(fread(&prg_rom, prg_rom_len, 1, file));

    u32 chr_rom_len = 8192 * header.chr_len;
    u8* chr_rom     = malloc(chr_rom_len);
    UNUSED(fread(&chr_rom, chr_rom_len, 1, file));

    free(chr_rom);
    free(prg_rom);

    fclose(file);
}
