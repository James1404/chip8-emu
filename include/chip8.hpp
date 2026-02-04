#pragma once

#include "common.hpp"

#include <array>

namespace chip8 {

constexpr int memory_size   = 4096;
constexpr int registers_len = 16;

constexpr int stack_size = 16;

constexpr int keypad_count = 16;

constexpr int screen_width  = 64;
constexpr int screen_height = 32;
constexpr f32 screen_aspect = (f32)screen_width / (f32)screen_height;

constexpr int rom_start_address = 0x200;

constexpr int fontset_size          = 80;
constexpr int fontset_start_address = 80;

enum class Result {
    continue_,
    success,
    unknown_opcode,
    not_loaded,
};

enum class Key : u8 {
    key_1 = 0x1,
    key_2 = 0x2,
    key_3 = 0x3,
    key_C = 0xC,

    key_4 = 0x4,
    key_5 = 0x5,
    key_6 = 0x6,
    key_D = 0xD,

    key_7 = 0x7,
    key_8 = 0x8,
    key_9 = 0x9,
    key_E = 0xE,

    key_A = 0xA,
    key_0 = 0x0,
    key_B = 0xB,
    key_F = 0xF,

    key_len,
};

enum class State : u8 {
    initialized,
    loaded_rom,
    running,
};

struct Chip8 {
    State state;

    std::array<u8, registers_len> registers;
    u16 index;

    std::array<u16, stack_size> stack;
    u16 sp;

    u8 delay, sound;

    u16 pc;

    std::array<u8, (i32)Key::key_len> keypad;

    std::array<u8, screen_width * screen_height> screen;

    std::array<u8, memory_size> memory;

    Chip8();

    Chip8 make();
    void free();

    void reset();

    void load(std::string path);
    void loadROMIntoMemory(u8* buffer, u32 len);

    void clear_keypad();
    void set_key(Key key);

    Result cycle();
};

} // namespace chip8
