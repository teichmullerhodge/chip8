#include "c8_scene.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>


void update(void const *buffer, SDL_Renderer *renderer, SDL_Texture *texture, int pitch){
  	SDL_UpdateTexture(texture, NULL, buffer, pitch);
		SDL_RenderClear(renderer);
		SDL_RenderCopy(renderer, texture, NULL, NULL);
		SDL_RenderPresent(renderer);
    
}

#define SAMPLE_RATE 44100      
#define AMPLITUDE 28000        
#define FREQUENCY 440     

static void audio_callback(void *userdata, Uint8 *stream, int len) {
  (void)userdata;  
  static double phase = 0.0;
    int16_t *buffer = (int16_t *)stream;
    int length = len / 2;
    double phase_increment = 2.0 * M_PI * FREQUENCY / SAMPLE_RATE;

    for (int i = 0; i < length; i++) {
        buffer[i] = (int16_t)(AMPLITUDE * sin(phase));
        phase += phase_increment;
        if (phase >= 2.0 * M_PI) phase -= 2.0 * M_PI;
    }
}

void update_sound(uint8_t sound_timer){
 
    static bool audio_initialized = false;
    static SDL_AudioSpec want, have;
    if(!audio_initialized){
      
      SDL_zero(want);
      want.freq = SAMPLE_RATE;
      want.format = AUDIO_S16SYS;
      want.channels = 1; 
      want.samples = 4096;
      want.callback = audio_callback;
      audio_initialized = true;
      if (SDL_OpenAudio(&want, &have) < 0) {
          fprintf(stderr, "Failed to open audio: %s\n", SDL_GetError());
       return;
      }
 
  }
   if(sound_timer > 0){
      SDL_PauseAudio(0);
      SDL_Delay(300);
  }
}
const chip8_keymap CHIP8_KEYMAP[] = {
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
};

static int lookup_chip8_key(SDL_Keycode code) {
    for (size_t i = 0; i < sizeof(CHIP8_KEYMAP) / sizeof(CHIP8_KEYMAP[0]); ++i){
        if (CHIP8_KEYMAP[i].key == code)
            return CHIP8_KEYMAP[i].index;
    }
    return -1; 
}

bool process_input(uint8_t *keys) {
    SDL_Event event;
    bool quit = false;

    while (SDL_PollEvent(&event)) {

        switch (event.type) {

            case SDL_QUIT:
                quit = true;
                break;

            case SDL_KEYDOWN: {
                SDL_Keycode code = event.key.keysym.sym;

                if (code == SDLK_ESCAPE) {
                    quit = true;
                    break;
                }

                int idx = lookup_chip8_key(code);
                if (idx >= 0)
                    keys[idx] = 1;

                break;
            }

            case SDL_KEYUP: {
                SDL_Keycode code = event.key.keysym.sym;

                int idx = lookup_chip8_key(code);
                if (idx >= 0)
                    keys[idx] = 0;

                break;
            }
        }
    }

    return quit;
}

float get_delta_ms(struct timespec last, struct timespec now){
    long sec  = now.tv_sec  - last.tv_sec;
    long nsec = now.tv_nsec - last.tv_nsec;

    if (nsec < 0) {
        sec--;
        nsec += 1000000000L;
    }

    return (float)sec * 1000.0f + (float)nsec / 1e6f;
}

