#ifndef CHIP8_H
#define CHIP8_H 

#include <stdint.h>
#include <stdbool.h>



typedef enum {

  CHIP8_KEY_1,
  CHIP8_KEY_2,
  CHIP8_KEY_3,
  CHIP8_KEY_C,
  CHIP8_KEY_4,
  CHIP8_KEY_5,
  CHIP8_KEY_6,
  CHIP8_KEY_D,
  CHIP8_KEY_7,
  CHIP8_KEY_8,
  CHIP8_KEY_9,
  CHIP8_KEY_E,
  CHIP8_KEY_A,
  CHIP8_KEY_0,
  CHIP8_KEY_B,
  CHIP8_KEY_F,

} chip8_keypad;






#define CHIP8_VIDEO_WIDTH 64
#define CHIP8_VIDEO_HEIGHT 32



typedef struct chip8 {

  
  uint8_t memory[2 << 11]; 
  uint8_t registers[2 << 3];
  uint16_t index; 
  uint16_t program_counter;
  uint16_t stack[2 << 3];
  uint8_t stack_pointer;
  uint8_t delay_timer;
  uint8_t sound_timer;
  uint8_t keypad[2 << 3];
  uint32_t video[CHIP8_VIDEO_WIDTH * CHIP8_VIDEO_HEIGHT];
  uint16_t opcode;


} chip8;





void initialize_chip8(chip8 *chip);
uint8_t load_rom(const char *file_path, chip8 *chip);


#endif 
