#include "texto.h" // Incluimos su propio header

// Aquí pegamos el código de la función
void dibujarTexto(SDL_Renderer* renderer, TTF_Font* fuente, const char* texto, int x, int y, SDL_Color color)
{
    if (texto == NULL || texto[0] == '\0')
        return;

    SDL_Surface* surface = TTF_RenderText_Blended(fuente, texto, color);
    if (surface == NULL)
        return;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL)
    {
        SDL_FreeSurface(surface);
        return;
    }

    SDL_Rect destRect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &destRect);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}
