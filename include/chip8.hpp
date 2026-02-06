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
    key_1 = 0,
    key_2,
    key_3,
    key_C,

    key_4,
    key_5,
    key_6,
    key_D,

    key_7,
    key_8,
    key_9,
    key_E,

    key_A,
    key_0,
    key_B,
    key_F,

    key_len,
};

u8 GetKeyValue(Key key);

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
