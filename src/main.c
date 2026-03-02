#include "c8_scene/c8_scene.h"
#include "chip8/chip8.h"
#include "chip8/chip8_instructions.h"
#include <SDL2/SDL.h>
#include "appconfig/appconfig.h"
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

void usage(char **argv){

  printf("Usage: %s ./chip8 <Scale - integer> <Delay - integer> <ROM>\n", argv[0]);

}
int main(int argc, char **argv){

    if(argc != 4){
     usage(argv);
     return 1;
    }

  
    int input_video_scale = atoi(argv[1]);
    int input_cycle_delay = atoi(argv[2]);
    
    int video_scale = input_video_scale == 0 ? 10 : input_video_scale;
    int cycle_delay = input_cycle_delay == 0 ? 3 : input_cycle_delay;

    char *const rom_filename = argv[3];
     if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL video: %s\n", SDL_GetError());
        return 1;
    }

    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        fprintf(stderr, "Could not initialize SDL audio: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window *win = SDL_CreateWindow(APP_WIN_TITLE, 0, 0, video_scale * CHIP8_VIDEO_WIDTH, video_scale * CHIP8_VIDEO_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, CHIP8_VIDEO_WIDTH, CHIP8_VIDEO_HEIGHT);

    chip8 *chip = malloc(sizeof(chip8));
    if(chip == NULL){
      perror("Malloc for chip8 failed.");
      return 1;
    }
    memset(chip, 0, sizeof(chip8));
    initialize_chip8(chip);

    load_rom(rom_filename, chip);
    int video_pitch = sizeof(chip->video[0]) * CHIP8_VIDEO_WIDTH;
    
    struct timespec last_cycle_time;
    clock_gettime(CLOCK_MONOTONIC, &last_cycle_time);
    bool quit = false;
    (void)video_pitch;
    (void)texture;
    while(!quit){
      quit = process_input(chip->keypad);
      struct timespec current_time;
      clock_gettime(CLOCK_MONOTONIC, &current_time);
      float dt = get_delta_ms(last_cycle_time, current_time);
      if(dt > cycle_delay){
        last_cycle_time = current_time;
        chip8_cycle(chip);
        update_sound(chip->sound_timer);
        update(chip->video, renderer, texture, video_pitch);
      }  
    
    usleep(1000);

  }

  free(chip);
  SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(win);
	SDL_Quit();
} 
