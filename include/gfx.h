#ifndef GFX_H
#define GFX_H

#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

typedef struct GFX {
    SDL_Renderer* renderer;
} GFX;

GFX GFX_make(SDL_Window* window);
void GFX_free(GFX* gfx);

void GFX_start_frame(GFX* gfx);
void GFX_end_frame(GFX* gfx);

#endif
