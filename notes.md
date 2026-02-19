- CHIP-8: Compact Hexadecimal Interpretive Programming – 8-bit

## Specifications:

CHIP-8 has the following components:
    - Memory: CHIP-8 has direct access to up to 4 kilobytes of RAM
    - Display: 64 x 32 pixels (or 128 x 64 for SUPER-CHIP) monochrome, ie. black or white
    - A program counter, often called just “PC”, which points at the current instruction in memory
    - One 16-bit index register called “I” which is used to point at locations in memory
    - A stack for 16-bit addresses, which is used to call subroutines/functions and return from them
    - An 8-bit delay timer which is decremented at a rate of 60 Hz (60 times per second) until it reaches 0
    - An 8-bit sound timer which functions like the delay timer, but which also gives off a beeping sound as long as it’s not 0
    - 16 8-bit (one byte) general-purpose variable registers numbered 0 through F hexadecimal, ie. 0 through 15 in decimal, called V0 through VF
        - VF is also used as a flag register; many instructions will set it to either 1 or 0 based on some rule, for example using it as a carry flag



---

- program counter and stack entries are all actually 16 bits long
- Each font character should be 4 pixels wide by 5 pixels tall
- It would expect a CHIP-8 program to be loaded into memory after it, starting at address 200 (512 in decimal)
- font should be represented Anywhere in the first 512 bytes (000–1FF) is fine. For some reason, it’s become popular to put it at 050–09F (it should be placed in memory)


The font most people use is represented in bytes like this:

```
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
```


- The display is 64 pixels wide and 32 pixels tall. Each pixel can be on or off. In other words, each pixel is a boolean value, or a bit.


*This method of drawing will inevitable cause some flickering objects; when a sprite is moved, it’s first erased from the screen (by simply drawing it again, flipping all its lit pixels) and then re-drawn in the new position, so it will disappear for a little while, often causing a flickering effect. If you want, you can try to think of ways to mitigate this. For example, pixels that are erased could fade out instead of disappearing completely, giving an old phosphorous CRT-style effect.*






✔ 1. Memory

4096 bytes

Load fonts into 0x050–0x09F

Load ROM starting at 0x200

✔ 2. CPU State

16 8-bit registers V[0..F]

16-bit register I

Timers

Stack + stack pointer

Program counter

- each address in memory contain one byte 
- we will need to fetch two successive bytes and merge them to get the actual opcode.

![alt text](image.png)