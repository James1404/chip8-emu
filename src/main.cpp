#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <stdlib.h>
#include <string.h>

#include "SDL3/SDL_error.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_scancode.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_main.h>

#include "chip8.hpp"
#include "common.hpp"

#include "spdlog/fmt/bundled/format.h"

#include <glm/vec2.hpp>

#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>
#include <imgui.h>
#include <string>

i32 numkeys;
const bool* keyboard;
bool* prev_keyboard;

glm::vec2 mouse_pos, mouse_delta;
u32 mouse, prev_mouse;

bool key_is_pressed(SDL_Scancode scancode) {
    return keyboard[scancode] && !prev_keyboard[scancode];
}

bool key_is_released(SDL_Scancode scancode) {
    return !keyboard[scancode] && prev_keyboard[scancode];
}

bool key_is_held(SDL_Scancode scancode) { return keyboard[scancode]; }

SDL_AppResult SDL_Fail(void) {
    LogError("SDL Error: {}", SDL_GetError());
    return SDL_APP_FAILURE;
}

#define EXE_NAME "Chip8 Emulator"
#define MAJOR_VERSION 0
#define MINOR_VERSION 1

int main() {
    SDL_SetAppMetadata("Chip8 Emu", "0.1", "com.jamesbarnfather.chip8-emu");

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        return SDL_Fail();
    }

    glm::ivec2 screen_size(1280, 800);

    f32 main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());

    SDL_Window* window = SDL_CreateWindow(
        "Chip8",
        screen_size.x * main_scale,
        screen_size.y * main_scale,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);

    if (!window) {
        return SDL_Fail();
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        return SDL_Fail();
    }

    // SDL_SetRenderLogicalPresentation(
    //     renderer,
    //     chip8::screen_width,
    //     chip8::screen_height,
    //     SDL_LOGICAL_PRESENTATION_LETTERBOX);

    SDL_AudioSpec spec{
        .format   = SDL_AUDIO_F32,
        .channels = 1,
        .freq     = 8000,
    };

    SDL_AudioStream* stream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (!stream) {
        return SDL_Fail();
    }

    SDL_ResumeAudioStreamDevice(stream);

    keyboard      = SDL_GetKeyboardState(&numkeys);
    prev_keyboard = new bool[numkeys];

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(
        main_scale); // Bake a fixed style scale. (until we have a solution for
                     // dynamic style scaling, changing this requires resetting
                     // Style + calling this again)
    style.FontScaleDpi =
        main_scale; // Set initial font scale. (in docking branch: using
                    // io.ConfigDpiScaleFonts=true automatically overrides this
                    // for every window depending on the current monitor)

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    std::array<u32, chip8::screen_width * chip8::screen_height> screen_buffer;
    SDL_Texture* screen_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        chip8::screen_width,
        chip8::screen_height);

    SDL_SetTextureScaleMode(screen_texture, SDL_SCALEMODE_NEAREST);

    u32 off = 0x000000FF;
    u32 on  = 0xFFFFFFFF;

    (void)prev_mouse;

    chip8::Chip8 cpu;
    cpu.load("test/tetris.ch8");
    // cpu.load("test/1-chip8-logo.ch8");
    // cpu.load("test/2-ibm-logo.ch8");
    // cpu.load("test/3-corax+.ch8");
    // cpu.load("test/4-flags.ch8");
    // cpu.load("test/5-quirks.ch8");
    // cpu.load("test/6-keypad.ch8");
    // cpu.load("test/7-beep.ch8");
    // cpu.load("test/8-scrolling.ch8");

    bool running = true;

    i32 delayCycle = 3;
    bool paused    = false;

    std::chrono::high_resolution_clock timer;

    auto current  = timer.now();
    auto previous = timer.now();

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);

            switch (event.type) {
            case SDL_EVENT_QUIT: {
                return SDL_APP_SUCCESS;
            } break;
            case SDL_EVENT_WINDOW_RESIZED: {
                screen_size =
                    glm::ivec2(event.window.data1, event.window.data2);
                // resize gpu or
                // something
            } break;
            case SDL_EVENT_MOUSE_MOTION: {
                mouse_pos   = glm::vec2(event.motion.x, event.motion.y);
                mouse_delta = glm::vec2(event.motion.xrel, event.motion.yrel);
            } break;
            }
        }

        if (key_is_pressed(SDL_SCANCODE_ESCAPE)) {
            return SDL_APP_SUCCESS;
        }

        cpu.clear_keypad();

        if (key_is_held(SDL_SCANCODE_1))
            cpu.set_key(chip8::Key::key_1);
        if (key_is_held(SDL_SCANCODE_2))
            cpu.set_key(chip8::Key::key_2);
        if (key_is_held(SDL_SCANCODE_3))
            cpu.set_key(chip8::Key::key_3);
        if (key_is_held(SDL_SCANCODE_4))
            cpu.set_key(chip8::Key::key_C);

        if (key_is_held(SDL_SCANCODE_Q))
            cpu.set_key(chip8::Key::key_4);
        if (key_is_held(SDL_SCANCODE_W))
            cpu.set_key(chip8::Key::key_5);
        if (key_is_held(SDL_SCANCODE_E))
            cpu.set_key(chip8::Key::key_6);
        if (key_is_held(SDL_SCANCODE_R))
            cpu.set_key(chip8::Key::key_D);

        if (key_is_held(SDL_SCANCODE_A))
            cpu.set_key(chip8::Key::key_7);
        if (key_is_held(SDL_SCANCODE_S))
            cpu.set_key(chip8::Key::key_8);
        if (key_is_held(SDL_SCANCODE_D))
            cpu.set_key(chip8::Key::key_9);
        if (key_is_held(SDL_SCANCODE_F))
            cpu.set_key(chip8::Key::key_E);

        if (key_is_held(SDL_SCANCODE_Z))
            cpu.set_key(chip8::Key::key_A);
        if (key_is_held(SDL_SCANCODE_X))
            cpu.set_key(chip8::Key::key_0);
        if (key_is_held(SDL_SCANCODE_C))
            cpu.set_key(chip8::Key::key_B);
        if (key_is_held(SDL_SCANCODE_V))
            cpu.set_key(chip8::Key::key_F);

        current = timer.now();
        f32 dt  = std::chrono::duration<f32, std::chrono::milliseconds::period>(
                     current - previous)
                     .count();
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImGui::DockSpaceOverViewport();

        if (ImGui::Begin("Main View", NULL, ImGuiWindowFlags_NoScrollbar)) {
            ImVec2 window_size = ImGui::GetWindowContentRegionMax();
            // ImVec2 window_size = ImGui::GetWindowSize();

            f32 scalew = 1.0f * window_size.x / (f32)chip8::screen_width;
            f32 scaleh = 1.0f * window_size.y / (f32)chip8::screen_height;
            f32 aspect = fminf(scalew, scaleh);

            ImGui::Image(
                (ImTextureID)(usize)screen_texture,
                ImVec2(
                    (f32)chip8::screen_width * aspect,
                    (f32)chip8::screen_height * aspect));
            ImGui::End();
        }

        if (ImGui::Begin("Keypad")) {
            i32 size = (i32)chip8::Key::key_len / 4;

            if (ImGui::BeginTable("KeypadTable", size)) {
                for (i32 y = 0; y < size; y++) {
                    ImGui::TableNextRow();
                    for (i32 x = 0; x < size; x++) {
                        ImGui::TableSetColumnIndex(x);
                        u8 index = x + size * y;

                        ImGui::PushID(index);

                        std::string text = fmt::format("{:x}", index);
                        if (ImGui::Button(text.c_str())) {
                            if (ImGui::IsItemActive()) {
                                cpu.set_key((chip8::Key)index);
                            }
                        }

                        ImGui::PopID();
                    }
                }

                ImGui::EndTable();
            }

            ImGui::End();
        }

        if (ImGui::Begin("CPU State")) {
            ImGui::Text("I = %u", cpu.index);
            ImGui::Text("SP = %u", cpu.sp);
            ImGui::Text("Delay = %u", cpu.delay);
            ImGui::Text("Sound = %u", cpu.sound);
            ImGui::Text("PC = %u", cpu.pc);

            if (ImGui::CollapsingHeader("Keypad")) {
                i32 size = (i32)chip8::Key::key_len / 4;

                if (ImGui::BeginTable("KeypadTable", size)) {
                    for (i32 y = 0; y < size; y++) {
                        ImGui::TableNextRow();
                        for (i32 x = 0; x < size; x++) {
                            ImGui::TableSetColumnIndex(x);
                            u8 index = x + size * y;
                            // u8 key   = cpu.keypad[index];

                            ImGui::Text("%x", index);
                        }
                    }

                    ImGui::EndTable();
                }
            }

            if (ImGui::CollapsingHeader("Screen")) {
                if (ImGui::BeginTable("ScreenTable", chip8::screen_width)) {
                    for (i32 y = 0; y < chip8::screen_height; y++) {
                        ImGui::TableNextRow();
                        for (i32 x = 0; x < chip8::screen_width; x++) {
                            ImGui::TableSetColumnIndex(x);
                            u8 pixel = cpu.screen[x + chip8::screen_width * y];

                            ImGui::Text("%s", pixel ? "A" : "");
                            if (pixel) {
                            }
                        }
                    }

                    ImGui::EndTable();
                }
            }

            ImGui::End();
        }

        if (ImGui::Begin("Settings")) {
            ImGui::SliderInt("Speed", &delayCycle, 0, 10);
            ImGui::Checkbox("Pause", &paused);

            ImGui::End();
        }

        ImGui::Render();
        SDL_SetRenderScale(
            renderer,
            io.DisplayFramebufferScale.x,
            io.DisplayFramebufferScale.y);
        SDL_RenderClear(renderer);

        if (dt > delayCycle && !paused) {
            previous = current;

            switch (cpu.cycle()) {
            case chip8::Result::continue_:
                break;
            case chip8::Result::success:
            case chip8::Result::unknown_opcode:
                return SDL_APP_SUCCESS;
            case chip8::Result::not_loaded:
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
        }

        for (i32 i = 0; i < chip8::screen_width * chip8::screen_height; i++) {
            u8 pixel         = cpu.screen[i];
            screen_buffer[i] = pixel ? on : off;
        }

        SDL_UpdateTexture(
            screen_texture,
            nullptr,
            screen_buffer.data(),
            sizeof(screen_buffer[0]) * chip8::screen_width);

        // SDL_RenderTexture(renderer, screen_texture, nullptr, nullptr);

        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);

        std::memcpy(prev_keyboard, keyboard, numkeys * sizeof(bool));

        prev_mouse = mouse;
        mouse      = SDL_GetMouseState(NULL, NULL);
    }

    cpu.free();

    delete[] prev_keyboard;

    SDL_DestroyTexture(screen_texture);

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyAudioStream(stream);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}
