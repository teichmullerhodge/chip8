#ifndef C8_SCENE_H
#define C8_SCENE_H 


#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    SDL_Keycode key;
    uint8_t index;
} chip8_keymap;

extern const chip8_keymap CHIP8_KEYMAP[];


#define SAMPLE_RATE 44100      
#define AMPLITUDE 28000        
#define FREQUENCY 440     


float get_delta_ms(struct timespec last, struct timespec now);
void update(void const *buffer, SDL_Renderer *renderer, SDL_Texture *texture, int pitch);
void update_sound(uint8_t sound_timer);
bool process_input(uint8_t *keys);
void audio_callback(void *userdata, Uint8 *stream, int len);



#endif 
