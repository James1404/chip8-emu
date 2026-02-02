#ifndef NES_H
#define NES_H

#include "mos6502.h"

typedef struct PPU {
    u8 temp__REMOVE;
} PPU;

typedef struct NES {
    mos6502 cpu;
    PPU ppu;

    u8 ram[2048];
} NES;

typedef enum Flags6 {
    FLAGS6_ARRANGEMENT      = 1 << 0,
    FLAGS6_BATTERY          = 1 << 1,
    FLAGS6_TRAINER          = 1 << 2,
    FLAGS6_ALTERNATE_LAYOUT = 1 << 3,
} Flags6;

typedef struct iNesHeader {
    u8 constant[4];

    u8 prg_len;
    u8 chr_len;

    u8 flags6;
    u8 flags7;
    u8 flags8;
    u8 flags9;
    u8 flags10;

    u8 unused[5];
} iNesHeader;

void load_iNes(const char* path);

#endif
