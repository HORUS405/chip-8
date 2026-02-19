#include <stdio.h>
#include <stdint.h>
#include <string.h>


#ifdef DEBUG
#define DEBUG_PRINT(...) printf(__VA_ARGS__)
#else
#define DEBUG_PRINT(...)
#endif

// Functions
void init();
void load_rom(char *rom);
void disp_clear();
void emulateCycle();
void delay();
void sound();
void quit();

/* CHIP-8 core */
typedef struct {

    uint8_t memory[4096];
    uint8_t V[16];
    uint16_t I;
    uint16_t pc;
    uint8_t delay_timer;
    uint8_t sound_timer;

    uint16_t stack[16];
    uint8_t sp;

    uint8_t gfx[64 * 32];
    uint8_t keypad[16];
    uint16_t opcode;
    uint8_t drawFlag;
} Chip8;

extern Chip8 chip8;

/* Fontset */
extern unsigned char chip8_fontset[80];