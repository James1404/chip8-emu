#include "gfx.h"

GFX GFX_make(SDL_Window* window) {
    GFX gfx = {
        .renderer = SDL_CreateRenderer(window, NULL),
    };

    return gfx;
}

void GFX_free(GFX* gfx) {
    SDL_DestroyRenderer(gfx->renderer);
}

void GFX_start_frame(GFX* gfx) {
    SDL_RenderClear(gfx->renderer);
}

void GFX_end_frame(GFX* gfx) {
    SDL_RenderPresent(gfx->renderer);
}
