#include "chip8.h"
#include "chip8_font.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const uint16_t START_ADDRESS = 0x200;


void initialize_chip8(chip8 *chip){
  
    memset(chip, 0, sizeof(chip8));
    chip->program_counter = START_ADDRESS;
    for(uint8_t i = 0; i < FONTSET_SIZE; i++){
      chip->memory[FONTSET_START_ADDRESS + i] = CHIP8_FONTSET[i];
    }
    

}

uint8_t load_rom(const char *file_path, chip8 *chip){

  
  FILE *fp = fopen(file_path, "rb");
  if(fp == NULL) {
    perror("Error opening the rom path.");
    return 1;
  }

  fseek(fp, 0, SEEK_END);
  long file_size = ftell(fp);
  rewind(fp);

  char *buff = (char*)malloc(file_size + 1);
  if(buff == NULL){
    perror("Error allocating memory buffer.");
    fclose(fp);
    return 1;
  }

  size_t bytes_read = fread(buff, 1, file_size, fp);
  if (bytes_read != (size_t)file_size) {
        perror("Error reading file");
        free(buff);
        fclose(fp);
        return 1;
  }
  fclose(fp);
  for(long i = 0; i < file_size; i++){
    chip->memory[START_ADDRESS + i] = buff[i];
  }

  free(buff);
  return 0;


}
