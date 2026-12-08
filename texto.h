#ifndef TEXTO_H_INCLUDED
#define TEXTO_H_INCLUDED

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

// Solo declaramos la función (el prototipo)
void dibujarTexto(SDL_Renderer* renderer, TTF_Font* fuente, const char* texto, int x, int y, SDL_Color color);

#endif // TEXTO_H_INCLUDED
