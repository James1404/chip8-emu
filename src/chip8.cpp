#include "chip8.hpp"

#include <SDL3/SDL_stdinc.h>
#include <cstring>
#include <errno.h>
#include <fstream>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <vector>

#include "common.hpp"

namespace chip8 {

u8 GetKeyValue(Key key) {
    using enum Key;

    switch (key) {
    case key_1:
        return 0x1;
    case key_2:
        return 0x2;
    case key_3:
        return 0x3;
    case key_C:
        return 0xC;

    case key_4:
        return 0x4;
    case key_5:
        return 0x5;
    case key_6:
        return 0x6;
    case key_D:
        return 0xD;

    case key_7:
        return 0x7;
    case key_8:
        return 0x8;
    case key_9:
        return 0x9;
    case key_E:
        return 0xE;

    case key_A:
        return 0xA;
    case key_0:
        return 0x0;
    case key_B:
        return 0xB;
    case key_F:
        return 0xF;

    default:
        return 0;
    }
}

static std::array<u8, fontset_size> fontset = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

Chip8::Chip8() { this->reset(); }

void Chip8::free() {}

void Chip8::reset() {
    this->state = State::initialized;

    this->registers = {0};
    this->index     = 0;

    this->stack = {0};
    this->sp    = 0;

    this->delay = 0;
    this->sound = 0;

    this->pc = rom_start_address;

    this->keypad.fill(0);
    this->screen = {};

    this->memory = {0};

    std::memcpy(&memory[fontset_start_address], fontset.data(), fontset_size);
}

void Chip8::load(std::string path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);

    if (!file) {
        LogError("Load ROM error: {} ({})", errno, strerror(errno));
        return;
    }

    auto size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<u8> buffer(size);
    file.read(reinterpret_cast<char*>(&memory[rom_start_address]), size);
}

void Chip8::loadROMIntoMemory(u8* buffer, u32 len) {
    std::memcpy(&memory[rom_start_address], buffer, len);
}

void Chip8::clear_keypad() {
    std::memset(keypad.data(), 0, static_cast<i32>(Key::key_len));
}

void Chip8::set_key(Key key) { keypad[GetKeyValue(key)] = 1; }

// Helper macros
#define REG(vx) (this->registers[(vx)])
#define MEM(idx) (this->memory[(idx)])
#define I (this->index)

Result Chip8::cycle() {
    u16 opcode = (MEM(this->pc) << 8u) | MEM(this->pc + 1);

    /* LogInfo("[pc = %u]: %04x", this->pc, opcode); */

    this->pc += 2;

    u8 X    = static_cast<u8>((opcode & 0x0F00) >> 8);
    u8 Y    = static_cast<u8>((opcode & 0x00F0) >> 4);
    u16 NNN = opcode & 0x0FFF;
    u8 NN   = static_cast<u8>(opcode & 0x00FF);
    u8 N    = static_cast<u8>(opcode & 0x000F);

    switch (opcode & 0xF000) {
    case 0x0000:
        switch (NNN) {
        case 0x00E0: // Clear
            std::memset(this->screen.data(), 0, sizeof(this->screen));
            break;
        case 0x00EE: // Return
            this->pc = this->stack[--this->sp];
            break;
        }
        break;
    case 0x1000: // Jump 0x1NNN
        this->pc = NNN;
        break;
    case 0x2000: // Subroutine 0x2NNN
        this->stack[this->sp++] = this->pc;
        this->pc                = NNN;
        break;
    case 0x3000: // Jump 0x3XNN
        if (REG(X) == NN) {
            this->pc += 2;
        }
        break;
    case 0x4000: // Jump 0x4XNN
        if (REG(X) != NN) {
            this->pc += 2;
        }
        break;
    case 0x5000: // Jump 0x5XY0
        if (REG(X) == REG(Y)) {
            this->pc += 2;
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
            this->pc += 2;
        }
        break;
    case 0xA000: // Set Index 0xANNN
        I = NNN;
        break;

    case 0xB000: // Jump with offset 0xBNNN
        this->pc = NNN + REG(0x0);
        break;

    case 0xC000: // Random 0xCXNN
        // TODO: Check for correctness
        REG(X) = static_cast<i32>(SDL_rand_bits()) & NN;
        break;

    case 0xD000: { // DXYN
        u8 x      = REG(X) % screen_width;
        u8 y      = REG(Y) % screen_height;
        u8 height = N;

        REG(0xF) = 0;

        for (int yline = 0; yline < height; yline++) {
            u8 pixel = MEM(I + yline);

            for (int xline = 0; xline < 8; xline++) {
                if ((pixel & (0x80 >> xline))) {
                    u8* screen_pixel =
                        &this->screen[(x + xline) + screen_width * (y + yline)];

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
            if (this->keypad[REG(X)]) {
                this->pc += 2;
            }
            break;
        case 0x00A1: // 0xEXA1
            if (!this->keypad[REG(X)]) {
                this->pc += 2;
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
            I = fontset_start_address + (REG(X) * 5);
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
            for (i32 i = 1; i <= static_cast<i32>(Key::key_len); i++) {
                if (this->keypad[i]) {
                    REG(0xF) = this->keypad[i];
                    found    = true;
                }
            }

            if (!found) {
                this->pc -= 2;
            }
        } break;

        case 0x0007: // 0xFX07
            REG(X) = this->delay;
            break;
        case 0x0015: // 0xFX15
            this->delay = REG(X);
            break;
        case 0x0018: // 0xFX18
            this->sound = REG(X);
            break;
        }
        break;
    default:
        LogWarn("Unknown opcode: {}", opcode);
        return Result::unknown_opcode;
    }

    if (this->delay > 0) {
        this->delay--;
    }

    if (this->sound > 0) {
        this->sound--;
    }

    return Result::continue_;
}

} // namespace chip8
