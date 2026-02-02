#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

#include "SDL3/SDL_dialog.h"
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_stdinc.h"
#include "chip8.h"
#include "command_args.h"
#include "gfx.h"
#include "screen.h"

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>

#include "common.h"

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec2i {
    i32 x, y;
} Vec2i;

SDL_Window* window;

GFX gfx;
Screen screen;

const bool* keyboard = NULL;
bool* prev_keyboard  = NULL;
i32 numkeys          = 0;

Vec2f mouse_pos, mouse_delta;
u32 mouse, prev_mouse;

Vec2i screen_size = {.x = 800, .y = 600};

bool should_close = false;

Chip8 cpu;

bool key_is_pressed(SDL_Scancode scancode) {
    return keyboard[scancode] && !prev_keyboard[scancode];
}

bool key_is_released(SDL_Scancode scancode) {
    return !keyboard[scancode] && prev_keyboard[scancode];
}

bool key_is_held(SDL_Scancode scancode) { return keyboard[scancode]; }

SDL_AppResult SDL_Fail(void) {
    LogError("SDL_Error: %s", SDL_GetError());
    return SDL_APP_FAILURE;
}

/* static const SDL_DialogFileFilter filters[] = { */
/*     {"Chip8 rom", "ch8"}, {"All files", "*"}}; */

/* static void SDLCALL */
/* open_file_callback(void* userdata, const char* const* filelist, int filter) {
 */
/*     UNUSED(userdata); */
/*     UNUSED(filter); */

/*     if (!filelist) { */
/*         SDL_Fail(); */
/*         return; */
/*     } */
/* } */

#define EXE_NAME "Chip8 Emulator"
#define MAJOR_VERSION 0
#define MINOR_VERSION 1

/* void versionParser(int argc, char** argv) { */
/*     UNUSED(argc); */
/*     UNUSED(argv); */

/*     LogInfo("%s v%u.%u", EXE_NAME, MAJOR_VERSION, MINOR_VERSION); */
/* } */

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    UNUSED(appstate);

    UNUSED(argc);
    UNUSED(argv);

    /* Argument validArguments[] = { */
    /*     MAKE_ARGUMENT("version", "output the version", &versionParser), */
    /* }; */

    /* ParseArguments(argc, argv, validArguments, ARRAY_LEN(validArguments)); */

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return SDL_Fail();
    }

    window = SDL_CreateWindow(
        "Chip8",
        screen_size.x,
        screen_size.y,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);

    if (!window) {
        return SDL_Fail();
    }

    gfx = GFX_make(window);

    screen = Screen_make(&gfx, CHIP8_SCREEN_WIDTH, CHIP8_SCREEN_HEIGHT);

    keyboard      = SDL_GetKeyboardState(&numkeys);
    prev_keyboard = malloc(sizeof(*prev_keyboard) * numkeys);

    cpu = Chip8_make();
    /* Chip8_load(&cpu, "test/1-chip8-logo.ch8"); */
    Chip8_load(&cpu, "test/2-ibm-logo.ch8");
    /* Chip8_load(&cpu, "test/3-corax+.ch8"); */
    /* Chip8_load(&cpu, "test/4-flags.ch8"); */
    /* Chip8_load(&cpu, "test/5-quirks.ch8"); */
    /* Chip8_load(&cpu, "test/6-keypad.ch8"); */
    /* Chip8_load(&cpu, "test/7-beep.ch8"); */
    /* Chip8_load(&cpu, "test/8-scrolling.ch8"); */

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    UNUSED(appstate);
    UNUSED(result);

    Chip8_free(&cpu);

    free(prev_keyboard);

    Screen_free(&screen);
    GFX_free(&gfx);

    SDL_DestroyWindow(window);
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    UNUSED(appstate);

    if (key_is_pressed(SDL_SCANCODE_ESCAPE)) {
        return SDL_APP_SUCCESS;
    }

    Chip8_clear_keypad(&cpu);

    if (key_is_held(SDL_SCANCODE_1))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_1);
    if (key_is_held(SDL_SCANCODE_2))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_2);
    if (key_is_held(SDL_SCANCODE_3))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_3);
    if (key_is_held(SDL_SCANCODE_4))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_C);

    if (key_is_held(SDL_SCANCODE_Q))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_4);
    if (key_is_held(SDL_SCANCODE_W))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_5);
    if (key_is_held(SDL_SCANCODE_E))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_6);
    if (key_is_held(SDL_SCANCODE_R))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_D);

    if (key_is_held(SDL_SCANCODE_A))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_7);
    if (key_is_held(SDL_SCANCODE_S))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_8);
    if (key_is_held(SDL_SCANCODE_D))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_9);
    if (key_is_held(SDL_SCANCODE_F))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_E);

    if (key_is_held(SDL_SCANCODE_Z))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_A);
    if (key_is_held(SDL_SCANCODE_X))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_0);
    if (key_is_held(SDL_SCANCODE_C))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_B);
    if (key_is_held(SDL_SCANCODE_V))
        Chip8_set_key(&cpu, CHIP8_KEYPAD_F);

    switch (Chip8_cycle(&cpu)) {
    case CHIP8_RESULT_CONTINUE:
        break;
    case CHIP8_RESULT_SUCCESS:
    case CHIP8_RESULT_UNKNOWN_OPCODE:
        return SDL_APP_SUCCESS;
    case CHIP8_RESULT_NOT_LOADED:
        /* SDL_ShowOpenFileDialog( */
        /*     &open_file_callback, */
        /*     NULL, */
        /*     window, */
        /*     filters, */
        /*     ARRAY_LEN(filters), */
        /*     NULL, */
        /*     false); */
        break;
    }

    GFX_start_frame(&gfx);
    Screen_update_buffer(&screen, &cpu);
    Screen_draw(&screen, &gfx);
    GFX_end_frame(&gfx);

    memcpy(prev_keyboard, keyboard, numkeys * sizeof(bool));

    prev_mouse = mouse;
    mouse      = SDL_GetMouseState(NULL, NULL);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    UNUSED(appstate);

    switch (event->type) {
    case SDL_EVENT_QUIT: {
        return SDL_APP_SUCCESS;
    } break;
    case SDL_EVENT_WINDOW_RESIZED: {
        screen_size =
            (Vec2i){.x = event->window.data1, .y = event->window.data2};
        // resize gpu or
        // something
    } break;
    case SDL_EVENT_MOUSE_MOTION: {
        mouse_pos   = (Vec2f){.x = event->motion.x, .y = event->motion.y};
        mouse_delta = (Vec2f){.x = event->motion.xrel, .y = event->motion.yrel};
    } break;
    }

    return SDL_APP_CONTINUE;
}
