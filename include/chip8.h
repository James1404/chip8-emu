#ifndef CHIP8_H
#define CHIP8_H

#include "common.h"

#define CHIP8_MEMORY_SIZE 4096
#define CHIP8_REGISTERS_LEN 16

#define CHIP8_STACK_SIZE 16

#define CHIP8_KEYPAD_COUNT 16

#define CHIP8_SCREEN_WIDTH 64
#define CHIP8_SCREEN_HEIGHT 32

#define CHIP8_ROM_START_ADDRESS 0x200

#define CHIP8_FONTSET_SIZE 80
#define CHIP8_FONTSET_START_ADDRESS 80

static u8 fontset[CHIP8_FONTSET_SIZE] = {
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

typedef enum Chip8Key {
    CHIP8_KEYPAD_1 = 0x1,
    CHIP8_KEYPAD_2 = 0x2,
    CHIP8_KEYPAD_3 = 0x3,
    CHIP8_KEYPAD_C = 0xC,

    CHIP8_KEYPAD_4 = 0x4,
    CHIP8_KEYPAD_5 = 0x5,
    CHIP8_KEYPAD_6 = 0x6,
    CHIP8_KEYPAD_D = 0xD,

    CHIP8_KEYPAD_7 = 0x7,
    CHIP8_KEYPAD_8 = 0x8,
    CHIP8_KEYPAD_9 = 0x9,
    CHIP8_KEYPAD_E = 0xE,

    CHIP8_KEYPAD_A = 0xA,
    CHIP8_KEYPAD_0 = 0x0,
    CHIP8_KEYPAD_B = 0xB,
    CHIP8_KEYPAD_F = 0xF,

    CHIP8_KEYPAD_LEN,
} Chip8Key;

typedef enum Chip8State {
    CHIP8_INITIALIZED,
    CHIP8_LOADED_ROM,
    CHIP8_RUNNING,
} Chip8State;

typedef struct Chip8 {
    u8 state;

    u8 registers[CHIP8_REGISTERS_LEN];
    u16 index;

    u16 stack[CHIP8_STACK_SIZE];
    u16 sp;

    u8 delay, sound;

    u16 pc;

    u8 keypad[CHIP8_KEYPAD_LEN];

    u8 screen[CHIP8_SCREEN_WIDTH][CHIP8_SCREEN_HEIGHT];

    u8 memory[CHIP8_MEMORY_SIZE];
} Chip8;

typedef enum Chip8Result {
    CHIP8_RESULT_CONTINUE,
    CHIP8_RESULT_SUCCESS,
    CHIP8_RESULT_UNKNOWN_OPCODE,
    CHIP8_RESULT_NOT_LOADED,
} Chip8Result;

Chip8 Chip8_make(void);
void Chip8_free(Chip8* cpu);

void Chip8_reset(Chip8* cpu);

void Chip8_load(Chip8* cpu, const char* path);
void Chip8_loadROMIntoMemory(Chip8* cpu, u8* buffer, u32 len);

void Chip8_clear_keypad(Chip8* cpu);
void Chip8_set_key(Chip8* cpu, Chip8Key key);

Chip8Result Chip8_cycle(Chip8* cpu);

#endif
