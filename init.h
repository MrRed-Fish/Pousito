#ifndef INIT_H_INCLUDED
#define INIT_H_INCLUDED

#include <SDL2/SDL.h>

// Función que inicia TODO. Retorna 0 si falla, 1 si sale bien.
int iniciarSDL();
void cerrarSDL(SDL_Window* window, SDL_Renderer* renderer);

#endif
