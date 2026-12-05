# CHIP-8 Virtual Machine & Emulator in C

![Language](https://img.shields.io/badge/Language-C11-00599C?style=flat-square&logo=c&logoColor=white)
![Graphics](https://img.shields.io/badge/Graphics-SDL2-173B6C?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-00FF88?style=flat-square)

A complete 8-bit **CHIP-8** interpretive virtual machine implemented from specification in C11 with an SDL2 rendering and input layer. Built to explore instruction set architecture (ISA) emulation, fetch-decode-execute pipelines, bitwise opcode decoding, and hardware timer synchronization at the byte level.

---

## Architecture Overview

| Component | Specification |
| :--- | :--- |
| **Memory** | `4096` bytes (`0x000`–`0xFFF`) linear RAM (`0x000`–`0x1FF` interpreter/font area, ROMs loaded at `0x200`) |
| **Fontset** | 80-byte built-in hexadecimal font sprites (`0`–`F`, 4×5 px) loaded at `0x050`–`0x09F` |
| **Registers** | 16 × 8-bit general-purpose registers `V0`–`VF` (`VF` serves as carry/borrow/collision flag), 16-bit Index (`I`), 16-bit Program Counter (`PC`) |
| **Stack** | 16-level 16-bit call stack with Stack Pointer (`SP`) |
| **Display** | `64 × 32` monochrome framebuffer (`gfx[64 * 32]`) rendered via SDL2 with XOR sprite blitting |
| **Timers** | 8-bit `delay_timer` and `sound_timer` decremented at 60Hz |
| **Input** | 16-key hexadecimal keypad (`0x0`–`0xF`) mapped to the host keyboard |

---

## Project Structure

```text
chip-8/
├── src/
│   ├── chip8.h         # Core Chip8 CPU struct, registers, memory, and function declarations
│   ├── chip8.c         # Fetch-decode-execute cycle, 35 opcodes, fontset, timers
│   ├── platform.h      # Host platform interface (SDL2 window, renderer, input)
│   ├── platform.c      # SDL2 framebuffer rendering and keyboard polling
│   └── main.c          # Entry point, ROM loading, and main emulation loop
├── roms/               # Standard CHIP-8 test suite ROMs (1-chip8-logo .. 8-scrolling)
├── ahmed.ch8           # Custom test ROM
├── notes.md            # Implementation and specification notes
└── Makefile            # Build targets (all, debug, run, clean)
```

---

## Prerequisites

- **GCC** (or any C11-compatible compiler)
- **Make**
- **SDL2 development headers**
  - Debian / Ubuntu: `sudo apt install libsdl2-dev build-essential`
  - Fedora: `sudo dnf install SDL2-devel gcc make`
  - Arch Linux: `sudo pacman -S sdl2 base-devel`

---

## Build & Run

```bash
# Build optimized release binary (bin/chip8)
make

# Run with any CHIP-8 ROM
./bin/chip8 roms/1-chip8-logo.ch8
./bin/chip8 roms/3-corax+.ch8
./bin/chip8 ahmed.ch8

# Build debug binary with symbols (-g -DDEBUG)
make debug

# Clean object and binary artifacts
make clean
```

---

## Included Test ROMs

The `roms/` directory includes standard CHIP-8 verification ROMs covering opcode correctness, flags, quirks, keypad handling, audio beep, and scrolling:
- `1-chip8-logo.ch8` — Basic sprite rendering
- `2-ibm-logo.ch8` — Classic IBM logo test
- `3-corax+.ch8` — Core opcode test suite
- `4-flags.ch8` — `VF` carry/borrow/shift flag behavior
- `5-quirks.ch8` — CHIP-8 / SUPER-CHIP quirk checks
- `6-keypad.ch8` — 16-key input validation
- `7-beep.ch8` — Sound timer test
- `8-scrolling.ch8` — Display scrolling test

---

## References

- [Guide to Making a CHIP-8 Emulator — Tobias V. Langhoff](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)

## License

This project is licensed under the [MIT License](LICENSE).
