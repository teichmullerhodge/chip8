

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
    printf("========================================\n");
    printf("          CH8 - CHIP-8 Emulator         \n");
    printf("========================================\n\n");
    printf("Usage:\n");
    printf("  %s <ROM-PATH> [VIDEO-SCALE]\n\n", argv[0]);
    printf("Arguments:\n");
    printf("  ROM-PATH       Path to the CHIP-8 ROM file (.ch8) to load and run.\n");
    printf("  VIDEO-SCALE    Optional. Integer scale factor for the display. \n");
    printf("                 Each CHIP-8 pixel is drawn as a square of this size.\n");
    printf("                 Default is 12 if not specified.\n\n");
    printf("Example:\n");
    printf("  %s games/PONG.ch8 10\n", argv[0]);
    printf("    Runs the PONG.ch8 ROM with each pixel scaled by 12.\n\n");
}

int init_audio(){

  SDL_AudioSpec want, have;
  SDL_zero(want);

  want.freq = SAMPLE_RATE;
  want.format = AUDIO_S16SYS;
  want.channels = 1; 
  want.samples = 4096;
  want.callback = audio_callback;
  if (SDL_OpenAudio(&want, &have) < 0) {
    fprintf(stderr, "Failed to open audio: %s\n", SDL_GetError());
    return 1;
  }
    SDL_PauseAudio(0);
    return 0;
}

int main(int argc, char **argv){

    if(argc < 2){
      usage(argv);
      return 1;
    }
    
    int video_scale = 12;
    if(argc > 2){
      const int user_scale = atoi(argv[2]);
      video_scale = user_scale != 0 ? user_scale : 16;
    }
    char *const rom_filename = argv[1];
     if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL video: %s\n", SDL_GetError());
        return 1;
    }

    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        fprintf(stderr, "Could not initialize SDL audio: %s\n", SDL_GetError());
        return 1;
    }

    int initialized_audio = init_audio();
    if(initialized_audio != 0){
      return initialized_audio;
    }

    SDL_Window *win = SDL_CreateWindow(APP_WIN_TITLE, 
        0, 
        0, 
        video_scale * CHIP8_VIDEO_WIDTH, 
        video_scale * CHIP8_VIDEO_HEIGHT, 
        SDL_WINDOW_SHOWN
    );
    
    SDL_Renderer *renderer = SDL_CreateRenderer(win, 
        -1, 
        SDL_RENDERER_ACCELERATED
    );
    SDL_Texture *texture = SDL_CreateTexture(renderer, 
        SDL_PIXELFORMAT_RGBA8888, 
        SDL_TEXTUREACCESS_STREAMING, 
        CHIP8_VIDEO_WIDTH, 
        CHIP8_VIDEO_HEIGHT
    );
    chip8 chip = {0};
    initialize_chip8(&chip);
    load_rom(rom_filename, &chip);
    int video_pitch = sizeof(uint32_t) * CHIP8_VIDEO_WIDTH;
    
    struct timespec last_cycle_time;
    clock_gettime(CLOCK_MONOTONIC, &last_cycle_time);
    const int FPS = 60;
    const int CYCLES_PER_FRAME = 10;
    struct timespec last_time;
    clock_gettime(CLOCK_MONOTONIC, &last_time);

    bool quit = false;
    while(!quit){
      quit = process_input(chip.keypad);
      for(int i=0; i<CYCLES_PER_FRAME; ++i){
        chip8_cycle(&chip);
      }

      update(chip.video, renderer, texture, video_pitch);
      update_sound(chip.sound_timer);
      struct timespec current_time;
      clock_gettime(CLOCK_MONOTONIC, &current_time);
      long frame_time_ms = (current_time.tv_sec - last_time.tv_sec) * 1000 +
                         (current_time.tv_nsec - last_time.tv_nsec) / 1000000;

      if(frame_time_ms < 1000 / FPS){
        usleep((1000 / FPS - frame_time_ms) * 1000);
      }

      last_time = current_time;
    }

  SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(win);
	SDL_Quit();
} 
