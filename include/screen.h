#ifndef SCREEN_H
#define SCREEN_H

#include "chip8.h"
#include "common.h"

#include "SDL3/SDL_render.h"
#include "gfx.h"

typedef struct Screen {
    i32 width, height;
    u32* buffer;
    SDL_Texture* texture;

    u32 on, off;
} Screen;

Screen Screen_make(GFX* gfx, i32 width, i32 height);
void Screen_free(Screen* screen);

void Screen_update_buffer(Screen* screen, Chip8* cpu);
void Screen_draw(Screen* screen, GFX* gfx);

#endif
