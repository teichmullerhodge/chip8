# CH8 - A CHIP-8 Emulator

 A CHIP-8 interpreter written in C using the SDL2 library for cross-platform graphics and input handling.

 ![CHIP-8 Emulator](https://img.shields.io/badge/CHIP--8-Emulator-blue)
 ![C Language](https://img.shields.io/badge/Language-C-orange)
 ![SDL2](https://img.shields.io/badge/Graphics-SDL2-green)

## Features

- Full Instruction Set: Implementation of all 35 original CHIP-8 opcodes.
- Dynamic Scaling: Support for user-defined video scaling.
- Precise Input: Full mapping of the 16-key hex keypad.
- Robust Loading: Integrated ROM loader with validation and error handling.

## Requirements

 - Before compiling, ensure you have the following installed:
 - Compiler: GCC, Clang, or any C99-compliant compiler.
 - Libraries: SDL2 (Simple DirectMedia Layer 2).

## Usage
 
 Run the emulator via the terminal using the following syntax:

 ./chip8 <ROM-PATH> [VIDEO-SCALE]


## Arguments 
 - ROM-PATH 
  Path to the CHIP-8 ROM file (.ch8) to load and run.
 - VIDEO-SCALE
  Optional. Integer scale factor. Default is 12.

Example:
  ./chip8 games/PONG.ch8 10


## Keypad Mapping
  The original CHIP-8 used a 4x4 hexadecimal keypad. This emulator maps those keys to a standard QWERTY keyboard as follows:

  ``const chip8_keymap CHIP8_KEYMAP[] = {
    {SDLK_x, 0x0},
    {SDLK_1, 0x1},
    {SDLK_2, 0x2},
    {SDLK_3, 0x3},
    {SDLK_q, 0x4},
    {SDLK_w, 0x5},
    {SDLK_e, 0x6},
    {SDLK_a, 0x7},
    {SDLK_s, 0x8},
    {SDLK_d, 0x9},
    {SDLK_z, 0xA},
    {SDLK_c, 0xB},
    {SDLK_4, 0xC},
    {SDLK_r, 0xD},
    {SDLK_f, 0xE},
    {SDLK_v, 0xF},
  };``

## Instruction Set (Opcodes)
  The emulator implements a fetch-decode-execute cycle via chip8_cycle. Key opcodes handled include:
  - Graphics: 00E0 (Clear), DXYN (Draw Sprite).
  - Flow Control: 1NNN (Jump), 2NNN (Call), 00EE (Return).
  - Conditionals: 3XKK, 4XKK, 5XY0, 9XY0, EX9E, EXA1.
  - Math/Logic: 8XY0 through 8XYE.
  - Memory/Registers: ANNN (Set I), FX55 (Store), FX65 (Load).
  - Memory Map
    0x000 - 0x1FF: Reserved (Font set stored here).
    0x200 - 0xFFF: Program ROM and Work RAM.

## Building
  - Compile the project linking the SDL2 library OR run the cc.sh file:
    gcc main.c chip8.c -o chip8 -lSDL2 OR ./cc.sh 



