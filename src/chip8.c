#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "chip8.h"

#ifdef DEBUG
#define DEBUG_PRINT(...) printf(__VA_ARGS__)
#else
#define DEBUG_PRINT(...)
#endif

Chip8 chip8;

/* Fontset */
// like seven segment
unsigned char chip8_fontset[80] =
{ 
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


/* Initialize CHIP-8 */
void init() {
    chip8.pc = 0x200;
    chip8.opcode = 0;
    chip8.I = 0;
    chip8.sp = 0;

    memset(chip8.memory, 0, sizeof(chip8.memory));
    memset(chip8.V, 0, sizeof(chip8.V));
    memset(chip8.stack, 0, sizeof(chip8.stack));
    memset(chip8.gfx, 0, sizeof(chip8.gfx));
    srand(time(NULL));

    chip8.delay_timer = 0;
    chip8.sound_timer = 0;
    chip8.drawFlag = 0;

    // load fontset
    for(int i = 0; i < 80; i++){
        chip8.memory[i] = chip8_fontset[i];
    }
}

/* Load ROM */
void load_rom(char *rom) {
    FILE *f = fopen(rom, "rb");
    if(!f){
        printf("Failed to open ROM\n");
        return;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    if(size > (4096 - 0x200)) {
        printf("ROM too large\n");
        fclose(f);
        return;
    }

    fread(&chip8.memory[0x200], 1, size, f);
    fclose(f);
}


/* Clear display */
void disp_clear() {
    memset(chip8.gfx, 0, sizeof(chip8.gfx));
    chip8.drawFlag = 1;
}

/* Cycle */
void emulateCycle() {

    // Fetch
    chip8.opcode = chip8.memory[chip8.pc] << 8 | chip8.memory[chip8.pc + 1];
    uint8_t x = (chip8.opcode & 0x0F00) >> 8;
    uint8_t y = (chip8.opcode & 0x00F0) >> 4;
    uint8_t NN = chip8.opcode & 0x00FF;
    uint8_t N = chip8.opcode & 0x000F;
    // Decode + Execute
    switch(chip8.opcode & 0xF000){

        case 0x0000:
            if(chip8.opcode == 0x00E0){
                disp_clear();
                chip8.pc += 2;
                DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            } else if(chip8.opcode == 0x00EE){
                chip8.pc = chip8.stack[--chip8.sp];
                chip8.pc += 2;
                DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            }
            break;

        case 0x1000: // JP addr
            chip8.pc = chip8.opcode & 0x0FFF;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;

        case 0x2000: { // CALL addr
            uint16_t addr = chip8.opcode & 0x0FFF;
            chip8.stack[chip8.sp++] = chip8.pc + 2;
            chip8.pc = addr;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;
        }

        case 0x3000: { // SE chip8.Vx, byte
            
            if(chip8.V[x] == NN) chip8.pc += 4;
            else chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;
        }

        // 4XKK → SNE chip8.Vx, byte  (skip if chip8.Vx != kk)
        case 0x4000: {
            if (chip8.V[x] != NN) chip8.pc += 4;
            else chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;
        }

        // 5XY0 → SE chip8.Vx, chip8.Vy (skip if chip8.Vx == chip8.Vy)
        case 0x5000: {

            if ((chip8.opcode & 0x000F) != 0) break; // ignore invalid chip8.opcodes (5XY1–5XYF)

            if (chip8.V[x] == chip8.V[y]) chip8.pc += 4;
            else chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;
        }

    
        case 0x6000: { // LD chip8.Vx, byte
            chip8.V[x] = chip8.opcode & 0x00FF;
            chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;
        }

        case 0x7000: { // ADD chip8.Vx, byte
            chip8.V[x] += chip8.opcode & 0x00FF;
            chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;
        }

        case 0x8000: // Arithmetic and logic operations
        {
            

            switch (chip8.opcode & 0x000F) {

                case 0x0000: // chip8.Vx = chip8.Vy
                    chip8.V[x] = chip8.V[y];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0001: // chip8.Vx |= chip8.Vy
                    chip8.V[x] |= chip8.V[y];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0002: // chip8.Vx &= chip8.Vy
                    chip8.V[x] &= chip8.V[y];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0003: // chip8.Vx ^= chip8.Vy
                    chip8.V[x] ^= chip8.V[y];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0004: // chip8.Vx += chip8.Vy, set chip8.VF on carry
                {
                    uint16_t sum = chip8.V[x] + chip8.V[y];
                    chip8.V[0xF] = (sum > 0xFF) ? 1 : 0;
                    chip8.V[x] = sum & 0xFF;
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
                }

                case 0x0005: // chip8.Vx -= chip8.Vy, set chip8.VF = 1 if no borrow
                    chip8.V[0xF] = (chip8.V[x] >= chip8.V[y]) ? 1 : 0;
                    chip8.V[x] -= chip8.V[y];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0006: // chip8.Vx >>= 1, chip8.VF = LSB before shift
                    chip8.V[0xF] = chip8.V[x] & 0x1;
                    chip8.V[x] >>= 1;
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0007: // chip8.Vx = chip8.Vy - chip8.Vx, chip8.VF = 1 if no borrow
                    chip8.V[0xF] = (chip8.V[y] >= chip8.V[x]) ? 1 : 0;
                    chip8.V[x] = chip8.V[y] - chip8.V[x];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x000E: // chip8.Vx <<= 1, chip8.VF = MSB before shift
                    chip8.V[0xF] = (chip8.V[x] & 0x80) >> 7;
                    chip8.V[x] <<= 1;
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
            }
        }
        break;

        case 0x9000: // Skip next instruction if chip8.Vx != chip8.Vy (9XY0)

            if ((chip8.opcode & 0x000F) != 0x0)  break;

            if (chip8.V[x] != chip8.V[y])
                chip8.pc += 4;   // skip next instruction
            else
                chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;


        case 0xA000: // LD chip8.I, addr
            chip8.I = chip8.opcode & 0x0FFF;
            chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;

        case 0xB000: // JP chip8.V0, NNN
            uint16_t addr = chip8.opcode & 0x0FFF;
            chip8.pc = addr + chip8.V[0];
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;



        case 0xC000:  // RND chip8.Vx, byte
            chip8.V[x] = (rand() % 256) & NN;
            chip8.pc += 2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;


        case 0xD000:
        

            uint16_t hight = N;
            uint8_t pixel;
            chip8.V[0xF] = 0;
            
            for(int row=0; row<hight;row++){
                    pixel = chip8.memory[chip8.I + row];

                    for(int col=0; col<8 ; col++){
                        if((pixel & (0x80 >> col)) != 0){
                            uint16_t x_coordinate = (chip8.V[x] + col) & 63;
                            uint16_t y_coordinate = (chip8.V[y] + row) & 31;
                            
                            uint16_t index = x_coordinate + y_coordinate * 64;

                            if(chip8.gfx[index] == 1)  chip8.V[0xF] =1;

                            chip8.gfx[index] ^= 1;

                        }
                
                }
            }
            chip8.drawFlag = 1;
            chip8.pc +=2;
            DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
            break;

        case 0xE000:
            switch (chip8.opcode & 0x00FF) {

                case 0x009E: // Skip next instruction if key with the value of Vx is pressed.
                    if (chip8.keypad[chip8.V[x]] != 0) chip8.pc += 4;
                    else chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
                    
                case 0x00A1: // Skip next instruction if key with the value of Vx is not pressed.
                    if (chip8.keypad[chip8.V[x]] == 0) chip8.pc += 4;
                    else chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
           
                default:
                    printf("Unknown opcode: %X\n", chip8.opcode);
                    chip8.pc += 2;
                    break;
                }
            break;


        
        case 0xF000:
            switch (chip8.opcode & 0x00FF) {

                case 0x0007: // chip8.Vx = delay timer
                    chip8.V[x] = chip8.delay_timer;
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
                    
                case 0x0015: // delay timer = chip8.Vx
                    chip8.delay_timer = chip8.V[x];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0018: // sound timer = chip8.Vx
                    chip8.sound_timer = chip8.V[x];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
                
                case 0x001e: // add register vr to the index register 
                    chip8.I += chip8.V[x];
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x000a: // wait for for keypress,put key in register vx
                    chip8.V[x] = keyPressed();
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0033: // Binary-coded decimal conversion
                    chip8.memory[chip8.I] = (chip8.V[x]/100);
                    chip8.memory[chip8.I + 1] = (chip8.V[x] / 10) % 10;
                    chip8.memory[chip8.I + 2] = (chip8.V[x] % 100) % 10;

                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
                
                case 0x0029: 
                    chip8.I = chip8.V[x] * 5; 
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0055: //store registers v0-vr at location I onwards
                    for(uint16_t i =0;i<=x;i++){ 
                        chip8.memory[chip8.I + i] = chip8.V[i];
                    }
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;

                case 0x0065: //load registers v0-vr from location I onwards 
                    for(uint16_t i =0;i<=x;i++){ 
                        chip8.V[i] = chip8.memory[chip8.I + i];
                    }
                    chip8.pc += 2;
                    DEBUG_PRINT("PC: %04X  Opcode: %04X\n", chip8.pc, chip8.opcode);
                    break;
            }
                break;
        
        default:
            printf("Unknown chip8.opcode: %X\n", chip8.opcode);
            chip8.pc += 2;
            break;
        }


}

// Timers
void delay() {
    if(chip8.delay_timer > 0) --chip8.delay_timer;
}

void sound() {
    if(chip8.sound_timer > 0) {
        platform_beep(1); 
        --chip8.sound_timer;
    } else {
        platform_beep(0);
    }
}

void quit(){
    disp_clear();
    exit(0);

}