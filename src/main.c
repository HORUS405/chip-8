#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdio.h>
#include "chip8.h"
#include "platform.h"


//problem 
//modern CPUs will run your emulator at 1,000,000 frames per second. The game will be unplayable, and the sound timer will drain instantly


int main(int argc, char **argv) {
    if(argc < 2){
        printf("Usage: %s romfile\n", argv[0]);
        return 1;
    }

    init();
    platform_init();
    load_rom(argv[1]);

    // Setup for 60Hz timing
    uint32_t last_frame_time = SDL_GetTicks();
    uint32_t frame_duration = 1000 / 60; // ~16ms per frame

    int running = 1 ;
    while(running){

        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_QUIT){
                running = 0;
            }
            else if(e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
                // Get the hex value (0-F) for the key pressed
                int key = mapKey(e.key.keysym.sym);
                
                if (key != -1) {
                    // Set keypad state: 1 for pressed, 0 for released
                    chip8.keypad[key] = (e.type == SDL_KEYDOWN) ? 1 : 0;
                }
            }
        }

        for (int i = 0; i < 10; i++) {
            emulateCycle();
        }

        delay();
        sound();

        if(chip8.drawFlag){
            platform_draw(chip8.gfx);
            chip8.drawFlag = 0;
        }

        uint32_t current_time = SDL_GetTicks();
        uint32_t elapsed = current_time - last_frame_time;
        
        if (elapsed < frame_duration) {
            // Sleep for the remaining time to maintain 60Hz
            SDL_Delay(frame_duration - elapsed);
        }
        last_frame_time = SDL_GetTicks();

    }

    //cleanup
    SDL_Quit();
    return 0;
}

