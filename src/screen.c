#include "screen.h"

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_surface.h"

#include <stdlib.h>

Screen Screen_make(GFX* gfx, i32 width, i32 height) {
    SDL_SetRenderLogicalPresentation(gfx->renderer, width, height,
                                     SDL_LOGICAL_PRESENTATION_LETTERBOX);

    SDL_Texture* texture =
        SDL_CreateTexture(gfx->renderer, SDL_PIXELFORMAT_RGBA8888,
                          SDL_TEXTUREACCESS_TARGET, width, height);

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    Screen screen = {
        .width   = width,
        .height  = height,
        .buffer  = malloc(sizeof(u32) * width * height),
        .texture = texture,

    };

    screen.on = 0x000000FF;
    screen.off = 0xFFFFFFFF;

    return screen;
}

void Screen_free(Screen* screen) {
    free(screen->buffer);
    SDL_DestroyTexture(screen->texture);
}

void Screen_update_buffer(Screen* screen, Chip8* cpu) {
    for (i32 i = 0; i < screen->width * screen->height; i++) {
        u8 pixel          = cpu->screen[i % screen->width][i / screen->width];
        screen->buffer[i] = pixel ? screen->on : screen->off;
    }
}

void Screen_draw(Screen* screen, GFX* gfx) {
    SDL_UpdateTexture(screen->texture, NULL, screen->buffer,
                      sizeof(u32) * screen->width);
    SDL_RenderTexture(gfx->renderer, screen->texture, NULL, NULL);
}
