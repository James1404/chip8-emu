#include "chip8.h"

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "SDL3/SDL_stdinc.h"
#include "common.h"

Chip8 Chip8_make(void) {
    Chip8 cpu = {0};
    Chip8_reset(&cpu);

    return cpu;
}

void Chip8_free(Chip8* cpu) { UNUSED(cpu); }

void Chip8_reset(Chip8* cpu) {
    *cpu = (Chip8){
        .state = CHIP8_INITIALIZED,

        .registers = {0},
        .index     = 0,

        .stack = {0},
        .sp    = 0,

        .delay = 0,
        .sound = 0,

        .pc = CHIP8_ROM_START_ADDRESS,

        .keypad = {0},
        .screen = {0},

        .memory = {0},
    };

    memcpy(
        cpu->memory + CHIP8_FONTSET_START_ADDRESS, fontset, CHIP8_FONTSET_SIZE);
}

void Chip8_load(Chip8* cpu, const char* path) {
    FILE* file = fopen(path, "rb");

    if (!file) {
        LogError("Load ROM error: %d (%s)", errno, strerror(errno));
        return;
    }

    fseek(file, 0, SEEK_END);
    u64 len = ftell(file);
    fseek(file, 0, SEEK_SET);

    UNUSED(fread(cpu->memory + CHIP8_ROM_START_ADDRESS, len, 1, file));
    fclose(file);
}

void Chip8_loadROMIntoMemory(Chip8* cpu, u8* buffer, u32 len) {
    memcpy(cpu->memory + CHIP8_ROM_START_ADDRESS, buffer, len);
    /* cpu->state = CHIP8_LOADED_ROM; */
}

void Chip8_clear_keypad(Chip8* cpu) {
    memset(cpu->keypad, 0, CHIP8_KEYPAD_LEN);
}

void Chip8_set_key(Chip8* cpu, Chip8Key key) { cpu->keypad[key] = 1; }

// Helper macros
#define REG(vx) (cpu->registers[(vx)])
#define MEM(idx) (cpu->memory[(idx)])
#define I (cpu->index)

Chip8Result Chip8_cycle(Chip8* cpu) {
    u16 opcode = (MEM(cpu->pc) << 8u) | MEM(cpu->pc + 1);

    /* LogInfo("[pc = %u]: %04x", cpu->pc, opcode); */

    cpu->pc += 2;

    u8 X    = (u8)((opcode & 0x0F00) >> 8);
    u8 Y    = (u8)((opcode & 0x00F0) >> 4);
    u16 NNN = (opcode & 0x0FFF);
    u8 NN   = (u8)(opcode & 0x00FF);
    u8 N    = (u8)(opcode & 0x000F);

    switch (opcode & 0xF000) {
    case 0x0000:
        switch (NNN) {
        case 0x00E0: // Clear
            memset(cpu->screen, 0, sizeof(cpu->screen));
            break;
        case 0x00EE: // Return
            cpu->pc = cpu->stack[--cpu->sp];
            break;
        }
        break;
    case 0x1000: // Jump 0x1NNN
        cpu->pc = NNN;
        break;
    case 0x2000: // Subroutine 0x2NNN
        cpu->stack[cpu->sp++] = cpu->pc;
        cpu->pc               = NNN;
        break;
    case 0x3000: // Jump 0x3XNN
        if (REG(X) == NN) {
            cpu->pc += 2;
        }
        break;
    case 0x4000: // Jump 0x4XNN
        if (REG(X) != NN) {
            cpu->pc += 2;
        }
        break;
    case 0x5000: // Jump 0x5XY0
        if (REG(X) == REG(Y)) {
            cpu->pc += 2;
        }
        break;
    case 0x6000: // Load 0x6XNN
        REG(X) = NN;
        break;
    case 0x7000: { // Add 0x7XNN
        REG(X) += NN;

        /* u16 result = REG(X) + NN; */
        /* REG(0xF)   = result > 255 ? 1 : 0; */
        /* REG(X)     = result & 0x00FF; */
    } break;
    case 0x8000: // Set 8XY0
        switch (N) {
        case 0x0000: // 8XY0
            REG(X) = REG(Y);
            break;
        case 0x0001: // 8XY1
            REG(X) |= REG(Y);
            break;
        case 0x0002: // 8XY2
            REG(X) &= REG(Y);
            break;
        case 0x0003: // 8XY3
            REG(X) ^= REG(Y);
            break;
        case 0x0004: { // 8XY4
            u16 result = REG(X) + REG(Y);
            REG(X)     = result & 0x00FF;
            REG(0xF)   = result > 255 ? 1 : 0;
        } break;

        case 0x0005: { // 8XY5
            u8 x = REG(X);
            u8 y = REG(Y);
            REG(X) -= y;
            REG(0xF) = x < y ? 0 : 1;

        } break;
        case 0x0007: // 8XY7
            REG(X)   = REG(Y) - REG(X);
            REG(0xF) = REG(X) > REG(Y) ? 0 : 1;
            break;

            // TODO: These might need to change because of quirks
        case 0x0006: { // 8XY6
            u8 x = REG(X);

            REG(X) >>= 1;
            REG(0xF) = (x & 0x1u);
        } break;
        case 0x000E: { // 8XYE
            u8 x = REG(X);
            /* u8 y = REG(Y); */

            REG(X) <<= 1;
            REG(0xF) = (x & 0x80u) >> 7u;
        } break;
        }
        break;
    case 0x9000: // If 0x9XY0
        if (REG(X) != REG(Y)) {
            cpu->pc += 2;
        }
        break;
    case 0xA000: // Set Index 0xANNN
        I = NNN;
        break;

    case 0xB000: // Jump with offset 0xBNNN
        cpu->pc = NNN + REG(0x0);
        break;

    case 0xC000: // Random 0xCXNN
        // TODO: Check for correctness
        REG(X) = ((i32)SDL_rand_bits()) & NN;
        break;

    case 0xD000: { // DXYN
        u8 x      = REG(X) % CHIP8_SCREEN_WIDTH;
        u8 y      = REG(Y) % CHIP8_SCREEN_HEIGHT;
        u8 height = N;

        REG(0xF) = 0;

        for (int yline = 0; yline < height; yline++) {
            u8 pixel = MEM(I + yline);

            for (int xline = 0; xline < 8; xline++) {
                if ((pixel & (0x80 >> xline))) {
                    u8* screen_pixel = &cpu->screen[x + xline][y + yline];

                    if (*screen_pixel == 1) {
                        REG(0xF) = 1;
                    }

                    *screen_pixel ^= 1;
                }
            }
        }
    } break;

    case 0xE000: // 0xEX00
        switch (NN) {
        case 0x009E: // 0xEX9E
            if (cpu->keypad[REG(X)]) {
                cpu->pc += 2;
            }
            break;
        case 0x00A1: // 0xEXA1
            if (!cpu->keypad[REG(X)]) {
                cpu->pc += 2;
            }
            break;
        }
        break;

    case 0xF000: // 0xFX00
        switch (NN) {
        case 0x0055: // 0xFX55
            for (i32 i = 0; i <= X; i++) {
                MEM(I + i) = REG(i);
            }
            break;
        case 0x0065: // 0xFX65
            for (i32 i = 0; i <= X; i++) {
                REG(i) = MEM(I + i);
            }
            break;

        case 0x0029: // 0xFX29
            I = CHIP8_FONTSET_START_ADDRESS + (REG(X) * 5);
            break;

        case 0x0033: // 0xFX33
            MEM(I)     = REG(X) / 100;
            MEM(I + 1) = (REG(X) / 10) % 10;
            MEM(I + 2) = REG(X) % 10;
            break;
        case 0x001E: // 0xFX1E
            I += REG(X);
            break;
        case 0x000A: { // Wait until input 0xFX0A
            bool found = false;
            for (i32 i = 1; i <= CHIP8_KEYPAD_LEN; i++) {
                if (cpu->keypad[i]) {
                    REG(0xF) = cpu->keypad[i];
                    found    = true;
                }
            }

            if (!found) {
                cpu->pc -= 2;
            }
        } break;

        case 0x0007: // 0xFX07
            REG(X) = cpu->delay;
            break;
        case 0x0015: // 0xFX15
            cpu->delay = REG(X);
            break;
        case 0x0018: // 0xFX18
            cpu->sound = REG(X);
            break;
        }
        break;
    default:
        LogWarn("Unknown opcode: %x", opcode);
        return CHIP8_RESULT_UNKNOWN_OPCODE;
    }

    return CHIP8_RESULT_CONTINUE;
}
