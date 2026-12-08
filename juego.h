#ifndef JUEGO_H_INCLUDED
#define JUEGO_H_INCLUDED

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include "config.h"

// --- ESTRUCTURA PRINCIPAL (EL BOLSO) ---
// Aquí guardamos TODO el estado del juego
typedef struct
{
    // Recursos
    SDL_Texture* tFondo;
    SDL_Texture* tFondoFin;
    SDL_Texture* tJugador;
    SDL_Texture* tFruta;
    SDL_Texture* tBomba;

    Mix_Chunk* sMordisco;
    Mix_Chunk* sExplosion; //(agregado)
    Mix_Music* mFondo;
    TTF_Font* fuente;

    // Variables de Juego
    int posX, posY;
    int tesoroX, tesoroY;
    int puntos;
    int estado; // 0 = Login, 1 = Jugando

    int vidas;
    int bombaX, bombaY;
    Uint32 tiempoUltimaBomba; // "Uint32" es un entero positivo grande para guardar milisegundos

    // Texto / Input
    char nombreJugador[32];

} Juego;

// --- FUNCIONES ---
// Reciben un puntero al juego (Juego* app) para poder modificar los datos inside.

void initJuego(Juego* app, SDL_Renderer* renderer); // Carga recursos y setea variables a 0
void procesarEventos(Juego* app, int* corriendo);   // Input (Teclado/Mouse)
void actualizarJuego(Juego* app);                   // Lógica (Movimiento, Colisiones)
void renderizarJuego(Juego* app, SDL_Renderer* renderer); // Dibujo
void limpiarJuego(Juego* app);                      // Destruir texturas/sonidos

#endif // JUEGO_H_INCLUDED
