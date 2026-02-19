#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "chip8.h"
#include <math.h> 
#include <time.h>

SDL_AudioDeviceID audioDevice;
#define WIDTH 64
#define HEIGHT 32
#define SCALE 10

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;

// Audio settings
const int AMPLITUDE = 28000;
const int SAMPLE_RATE = 44100;


int mapKey(SDL_Keycode key) {
    switch (key) {
        case SDLK_1: return 0x1;
        case SDLK_2: return 0x2;
        case SDLK_3: return 0x3;
        case SDLK_4: return 0xC;

        case SDLK_q: return 0x4;
        case SDLK_w: return 0x5;
        case SDLK_e: return 0x6;
        case SDLK_r: return 0xD;

        case SDLK_a: return 0x7;
        case SDLK_s: return 0x8;
        case SDLK_d: return 0x9;
        case SDLK_f: return 0xE;

        case SDLK_z: return 0xA;
        case SDLK_x: return 0x0;
        case SDLK_c: return 0xB;
        case SDLK_v: return 0xF;

        default: return -1;
    }
}

//Audio part created by gemini
void audio_callback(void *userdata, Uint8 *stream, int len) {
    Sint16 *buffer = (Sint16 *)stream;
    int length = len / 2; // 2 bytes per sample (16-bit)
    static int sample_nr = 0;
    
    for (int i = 0; i < length; i++, sample_nr++) {
        // Generate a 441Hz Square Wave
        // If the sample time is in the first half of the wave period, go HIGH. 
        // Otherwise go LOW.
        double time = (double)sample_nr / (double)SAMPLE_RATE;
        
        // 441 Hz tone
        if ((int)(time * 441) % 2)
            buffer[i] = AMPLITUDE;
        else
            buffer[i] = -AMPLITUDE;
    }
}



void platform_init(void) {
    //Audio
    // 1. Initialize Video AND Audio
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        exit(1);
    }

    // ... (Your existing Window/Renderer code) ...

    // 2. Setup Audio Specification
    SDL_AudioSpec want, have;
    SDL_zero(want);

    want.freq = SAMPLE_RATE;
    want.format = AUDIO_S16SYS; // 16-bit Signed Audio
    want.channels = 1;          // Mono
    want.samples = 2048;        // Buffer size
    want.callback = audio_callback; // Our function from Step 2

    // 3. Open the device
    audioDevice = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (audioDevice == 0) {
        printf("Failed to open audio: %s\n", SDL_GetError());
    }

    //video
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        exit(1);
    }

    window = SDL_CreateWindow("CHIP-8 Emulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              WIDTH * SCALE, HEIGHT * SCALE, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        exit(1);
    }

    SDL_RenderSetScale(renderer, SCALE, SCALE);

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    if (!texture) {
        printf("SDL_CreateTexture Error: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        exit(1);
    }
}



void draw_graphics(uint32_t *buffer, SDL_Renderer *renderer, SDL_Texture *texture) {
    SDL_UpdateTexture(texture, NULL, buffer, WIDTH * sizeof(uint32_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
}

void platform_draw(uint8_t *gfx) {
    static uint32_t buffer[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if(gfx[i]) buffer[i] = 0xFFFFFFFF;
        else buffer[i] = 0x00000000;
    }
    draw_graphics(buffer, renderer, texture);
}

void platform_beep(int on) {
    // SDL_PauseAudioDevice: 0 = Unpause (Play), 1 = Pause (Stop)
    SDL_PauseAudioDevice(audioDevice, on ? 0 : 1);
}

int keyPressed() {
    SDL_Event event;
    while(1) {
        if (SDL_PollEvent(&event)) {
            if(event.type == SDL_QUIT) {
                quit();
            } 
            else if(event.type == SDL_KEYDOWN) {
                int chip8Key = mapKey(event.key.keysym.sym);
                if (chip8Key != -1) {
                    return chip8Key;
                }
            }
        }
        SDL_Delay(10); 
    }
}