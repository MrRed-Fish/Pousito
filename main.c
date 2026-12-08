#include "config.h"
#include "init.h"
#include "juego.h" // Incluimos nuestro nuevo modulo
#include <stdio.h>

int main(int argc, char* argv[])
{

    // 1. Iniciar Sistemas
    if (!iniciarSDL())
        return 1;

    SDL_Window* window = SDL_CreateWindow("Proyecto Modular Pro", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ANCHO_VENTANA, ALTO_VENTANA, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_ShowCursor(SDL_DISABLE);

    // 2. Iniciar Datos del Juego (Aquí se crea el "Bolso")
    Juego miJuego;
    initJuego(&miJuego, renderer); // Le pasamos la dirección del bolso para que lo llene

    // 3. Bucle Principal
    int corriendo = 1;
    while (corriendo)
    {

        procesarEventos(&miJuego, &corriendo); // Input

        actualizarJuego(&miJuego);             // Update logic

        renderizarJuego(&miJuego, renderer);   // Draw

    }

    // 4. Limpieza
    limpiarJuego(&miJuego);       // Limpia recursos del juego (texturas)
    cerrarSDL(window, renderer);  // Limpia sistemas de SDL

    return 0;
}
