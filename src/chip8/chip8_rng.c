#include "chip8_rng.h"
#include <stdlib.h>
#include <stdint.h>

uint8_t chip8_random_number(){
  
  return rand() % (2 << 7) - 1; 
}

