#ifndef CHIP8_INSTRUCTIONS_H
#define CHIP8_INSTRUCTIONS_H

#include "chip8.h"

void chip8_OP_00E0(chip8 *chip);
void chip8_OP_00E0(chip8 *chip);
void chip8_OP_00EE(chip8 *chip);
void chip8_OP_1NNN(chip8 *chip);
void chip8_OP_2NNN(chip8 *chip);
void chip8_OP_3XKK(chip8 *chip);
void chip8_OP_4XKK(chip8 *chip);
void chip8_OP_5XY0(chip8 *chip);
void chip8_OP_6XKK(chip8 *chip);
void chip8_OP_7XKK(chip8 *chip);
void chip8_OP_8XY0(chip8 *chip);
void chip8_OP_8XY1(chip8 *chip);
void chip8_OP_8XY2(chip8 *chip);
void chip8_OP_8XY3(chip8 *chip);
void chip8_OP_8XY4(chip8 *chip);
void chip8_OP_8XY5(chip8 *chip);
void chip8_OP_8XY6(chip8 *chip);
void chip8_OP_8XY7(chip8 *chip);
void chip8_OP_8XYE(chip8 *chip);
void chip8_OP_9XY0(chip8 *chip);
void chip8_OP_ANNN(chip8 *chip);
void chip8_OP_BNNN(chip8 *chip);
void chip8_OP_CXKK(chip8 *chip);
void chip8_OP_DXYN(chip8 *chip);
void chip8_OP_EX9E(chip8 *chip);
void chip8_OP_EXA1(chip8 *chip);
void chip8_OP_FX07(chip8 *chip);
void chip8_OP_FX0A(chip8 *chip);
void chip8_OP_FX15(chip8 *chip); 
void chip8_OP_FX18(chip8 *chip);
void chip8_OP_FX1E(chip8 *chip);
void chip8_OP_FX29(chip8 *chip);
void chip8_OP_FX33(chip8 *chip);
void chip8_OP_FX55(chip8 *chip);
void chip8_OP_FX65(chip8 *chip);
void op_null(chip8 *chip);
void chip8_cycle(chip8 *chip);  


#endif 
