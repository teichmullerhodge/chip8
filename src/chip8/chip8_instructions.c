#include "chip8_instructions.h"
#include "chip8.h"
#include "chip8_font.h"
#include "chip8_rng.h"
#include <string.h>
#include <stdbool.h>
#include <stdio.h>


void chip8_OP_00E0(chip8 *chip){
  memset(chip->video, 0, sizeof(chip->video));
}

void chip8_OP_00EE(chip8 *chip){
  chip->stack_pointer--;
  chip->program_counter = chip->stack[chip->stack_pointer];
}

void chip8_OP_1NNN(chip8 *chip){
  uint16_t address = chip->opcode & 0x0FFFu; // 4095
  chip->program_counter = address;
}

void chip8_OP_2NNN(chip8 *chip){
  uint16_t address = chip->opcode & 0x0FFFu; // 4095
  chip->stack[chip->stack_pointer] = chip->program_counter;
  ++chip->stack_pointer;
  chip->program_counter = address;
} 

void chip8_OP_3XKK(chip8 *chip){
 uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
 uint8_t byte = (chip->opcode & 0x00FFu);
 if(chip->registers[vx] == byte){
    chip->program_counter += 2;
  }
}

void chip8_OP_4XKK(chip8 *chip){
 uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
 uint8_t byte = (chip->opcode & 0x00FFu);
 if(chip->registers[vx] != byte){
    chip->program_counter += 2;
  }
}

void chip8_OP_5XY0(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
	uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;

	if (chip->registers[vx] == chip->registers[vy]){
		chip->program_counter += 2;
	}
}

void chip8_OP_6XKK(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
	uint8_t byte = (chip->opcode & 0x00FFu);
  chip->registers[vx] = byte;
}

void chip8_OP_7XKK(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
	uint8_t byte = (chip->opcode & 0x00FFu);
  chip->registers[vx] += byte;
}

void chip8_OP_8XY0(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  chip->registers[vx] = chip->registers[vy];
}

void chip8_OP_8XY1(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  chip->registers[vx] |= chip->registers[vy];
}

void chip8_OP_8XY2(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  chip->registers[vx] &= chip->registers[vy];
}

void chip8_OP_8XY3(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  chip->registers[vx] ^= chip->registers[vy];
}


void chip8_OP_8XY4(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  uint16_t sum = chip->registers[vx] + chip->registers[vy];
  chip->registers[0xF] = sum > 255U ? 1 : 0;
  chip->registers[vx] = sum & 0xFFu;

}

void chip8_OP_8XY5(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  chip->registers[0xF] = chip->registers[vx] > chip->registers[vy] ? 1 : 0;
  chip->registers[vx] -= chip->registers[vy];

}

void chip8_OP_8XY6(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  chip->registers[0xF] = (chip->registers[vx] & 0x1u);
  chip->registers[vx] >>= 1;
}

void chip8_OP_8XY7(chip8 *chip){
  
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  chip->registers[0xF] = chip->registers[vy] > chip->registers[vx] ? 1 : 0;
  chip->registers[vx] = chip->registers[vy] - chip->registers[vx];

}

void chip8_OP_8XYE(chip8 *chip){
  
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  chip->registers[0xF] = (chip->registers[vx] & 0x80u) >> 7u;
  chip->registers[vx] <<= 1;

}



void chip8_OP_9XY0(chip8 *chip){
  
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  if(chip->registers[vx] != chip->registers[vy]){
    chip->program_counter += 2;
  }
}

void chip8_OP_ANNN(chip8 *chip){

  uint16_t address = chip->opcode & 0x0FFFu;
  chip->index = address;

}

void chip8_OP_BNNN(chip8 *chip){

  uint16_t address = chip->opcode & 0x0FFFu;
  chip->program_counter = chip->registers[0] + address;
  
}

void chip8_OP_CXKK(chip8 *chip){
  
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t byte = (chip->opcode & 0x00FFu);
  chip->registers[vx] = chip8_random_number() & byte;
  
}

void chip8_OP_DXYN(chip8 *chip){
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t vy = (chip->opcode & 0x00F0u) >> 4u;
  uint8_t height = (chip->opcode & 0x000Fu);
  
  uint8_t xpos = chip->registers[vx] % CHIP8_VIDEO_WIDTH;
  uint8_t ypos = chip->registers[vy] % CHIP8_VIDEO_HEIGHT;
  chip->registers[0xF] = 0;


  for(uint32_t row = 0; row < height; ++row){
    
    uint8_t sprite_byte = chip->memory[chip->index + row];

    for(uint32_t col = 0; col < 8; ++col){

      uint8_t sprite_pixel = sprite_byte & (0x80u >> col);
      uint32_t *screen_pixel = &chip->video[(ypos + row) * CHIP8_VIDEO_WIDTH + (xpos + col)];
      if(sprite_pixel){
        if(*screen_pixel == 0xFFFFFFFF){
          chip->registers[0xF] = 1;
        }
        *screen_pixel ^= 0xFFFFFFFF;
      }
    }
  }
}

void chip8_OP_EX9E(chip8 *chip){
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t key = chip->registers[vx];
  if(chip->keypad[key]){
    chip->program_counter += 2;
  }
}


void chip8_OP_EXA1(chip8 *chip){
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t key = chip->registers[vx];
  if(!chip->keypad[key]){
    chip->program_counter += 2;
  }
}


void chip8_OP_FX07(chip8 *chip){
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  chip->registers[vx] = chip->delay_timer;
}


void chip8_OP_FX0A(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  bool key_pressed = false;
  for(uint8_t k = 0; k < 16; k++){
    if(chip->keypad[k]) {
      chip->registers[vx] = k;
      key_pressed = true;
      break;
    }
  }

  if(!key_pressed){ 
    chip->program_counter -= 2;
  }
}

void chip8_OP_FX15(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  chip->delay_timer = chip->registers[vx]; 
}

void chip8_OP_FX18(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  chip->sound_timer = chip->registers[vx]; 
}

void chip8_OP_FX1E(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  chip->index += chip->registers[vx]; 
}


void chip8_OP_FX29(chip8 *chip){
  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t digit = chip->registers[vx];
  chip->index = FONTSET_START_ADDRESS + (5 * digit); 
}

void chip8_OP_FX33(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  uint8_t value = chip->registers[vx];
  
  chip->memory[chip->index + 2] = value % 10;
  value /= 10;

  chip->memory[chip->index + 1] = value % 10;
  value /= 10; 
  
  chip->memory[chip->index] = value % 10;

}


void chip8_OP_FX55(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  for(uint8_t i = 0; i <= vx; ++i){
    chip->memory[chip->index + i] = chip->registers[i];
  }
}

void chip8_OP_FX65(chip8 *chip){

  uint8_t vx = (chip->opcode & 0x0F00u) >> 8u;
  for(uint8_t i = 0; i <= vx; ++i){
    chip->registers[i] = chip->memory[chip->index + i];
  }
}

void chip8_cycle(chip8 *chip) {
    chip->opcode = (chip->memory[chip->program_counter] << 8u) | chip->memory[chip->program_counter + 1];
    chip->program_counter += 2;
    
    uint8_t first_nibble = (chip->opcode & 0xF000u) >> 12u;
    uint8_t last_nibble = chip->opcode & 0x000Fu;
    uint8_t last_byte = chip->opcode & 0x00FFu;
   
    
    switch(first_nibble) {
        case 0x0:
            switch(last_nibble) {
                case 0x0: 
                    chip8_OP_00E0(chip); 
                    break;
                case 0xE: 
                    chip8_OP_00EE(chip); 
                    break;
                default:
                    printf("Unknown opcode: 0x%04X\n", chip->opcode);
                    break;
            }
            break;
            
        case 0x1: 
            chip8_OP_1NNN(chip); 
            break;
        case 0x2: 
            chip8_OP_2NNN(chip); 
            break;
        case 0x3: 
            chip8_OP_3XKK(chip); 
            break;
        case 0x4: 
            chip8_OP_4XKK(chip); 
            break;
        case 0x5: 
            chip8_OP_5XY0(chip); 
            break;
        case 0x6: 
            chip8_OP_6XKK(chip); 
            break;
        case 0x7: 
            chip8_OP_7XKK(chip); 
            break;
            
        case 0x8:
            switch(last_nibble) {
                case 0x0: chip8_OP_8XY0(chip); break;
                case 0x1: chip8_OP_8XY1(chip); break;
                case 0x2: chip8_OP_8XY2(chip); break;
                case 0x3: chip8_OP_8XY3(chip); break;
                case 0x4: chip8_OP_8XY4(chip); break;
                case 0x5: chip8_OP_8XY5(chip); break;
                case 0x6: chip8_OP_8XY6(chip); break;
                case 0x7: chip8_OP_8XY7(chip); break;
                case 0xE: chip8_OP_8XYE(chip); break;
                default:
                    printf("Unknown opcode: 0x%04X\n", chip->opcode);
                    break;
            }
            break;
            
        case 0x9: 
            chip8_OP_9XY0(chip); 
            break;
        case 0xA: 
            chip8_OP_ANNN(chip); 
            break;
        case 0xB: 
            chip8_OP_BNNN(chip); 
            break;
        case 0xC: 
            chip8_OP_CXKK(chip); 
            break;
        case 0xD: 
            chip8_OP_DXYN(chip); 
            break;
            
        case 0xE:
            switch(last_byte) {
                case 0x9E: chip8_OP_EX9E(chip); break;
                case 0xA1: chip8_OP_EXA1(chip); break;
                default:
                    printf("Unknown opcode: 0x%04X\n", chip->opcode);
                    break;
            }
            break;
            
        case 0xF:
            switch(last_byte) {
                case 0x07: chip8_OP_FX07(chip); break;
                case 0x0A: chip8_OP_FX0A(chip); break;
                case 0x15: chip8_OP_FX15(chip); break;
                case 0x18: chip8_OP_FX18(chip); break;
                case 0x1E: chip8_OP_FX1E(chip); break;
                case 0x29: chip8_OP_FX29(chip); break;
                case 0x33: chip8_OP_FX33(chip); break;
                case 0x55: chip8_OP_FX55(chip); break;
                case 0x65: chip8_OP_FX65(chip); break;
                default:
                    printf("Unknown opcode: 0x%04X\n", chip->opcode);
                    break;
            }
            break;
            
        default:
            printf("Unknown opcode: 0x%04X\n", chip->opcode);
            break;
    }
    
    if(chip->delay_timer > 0){ 
        --chip->delay_timer;
    }
    if(chip->sound_timer > 0){
        --chip->sound_timer;
    }
}


