#include "init.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>

int iniciarSDL()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0)
    {
        printf("Error SDL: %s\n", SDL_GetError());
        return 0;
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        printf("Error IMG: %s\n", IMG_GetError());
        return 0;
    }
    if (TTF_Init() == -1)
    {
        printf("Error TTF: %s\n", TTF_GetError());
        return 0;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    {
        printf("Error Mixer: %s\n", Mix_GetError());
        return 0;
    }
    return 1; // Todo OK
}

void cerrarSDL(SDL_Window* window, SDL_Renderer* renderer)
{
    // Aquí pones todos los destroys y quits
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_Quit();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}
