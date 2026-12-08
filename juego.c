#include "juego.h"
#include "texto.h" // Necesitamos dibujar texto aquí dentro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void initJuego(Juego* app, SDL_Renderer* renderer)
{
    // 1. Cargar Texturas
    app->tFondo = IMG_LoadTexture(renderer, "img/paisaje3.jpg");
    app->tFondoFin = IMG_LoadTexture(renderer, "img/gameover.jpg");
    app->tJugador = IMG_LoadTexture(renderer, "img/personaje.png");
    app->tFruta = IMG_LoadTexture(renderer, "img/fruta.png");
    app->tBomba = IMG_LoadTexture(renderer, "img/bomba2.png");

    // 2. Cargar Audio
    app->sMordisco = Mix_LoadWAV("snd/masticar.wav");
    app->mFondo = Mix_LoadMUS("snd/musica3.mp3");

    app->sExplosion = Mix_LoadWAV("snd/explosion.wav");//(agregado)

    // 3. Cargar Fuente
    app->fuente = TTF_OpenFont("fnt/upheavtt.ttf", 40);

    // 4. Iniciar Música
    if (app->mFondo)
    {
        Mix_PlayMusic(app->mFondo, -1);
        Mix_VolumeMusic(20);
    }

    // 5. Inicializar Variables
    app->posX = 0;
    app->posY = 0;
    app->puntos = 0;
    app->estado = 0; // Login
    strcpy(app->nombreJugador, ""); // Nombre vacío

    // Fruta Random
    srand(time(NULL));
    app->tesoroX = rand() % (ANCHO_VENTANA - 100) + 50;
    app->tesoroY = rand() % (ALTO_VENTANA - 100) + 50;

    // Configurar vidas y bomba
    app->vidas = 3;
    app->bombaX = -100; // Empieza fuera de pantalla para no molestar
    app->bombaY = -100;
    app->tiempoUltimaBomba = SDL_GetTicks(); // Marcamos la hora actual

    SDL_StartTextInput();
}

void procesarEventos(Juego* app, int* corriendo)
{
    SDL_Event evento;
    while (SDL_PollEvent(&evento))
    {
        if (evento.type == SDL_QUIT)
            *corriendo = 0;

        // ESTADO 0: LOGIN
        if (app->estado == 0)
        {
            if (evento.type == SDL_TEXTINPUT)
            {
                if (strlen(app->nombreJugador) < 20)
                {
                    strcat(app->nombreJugador, evento.text.text);
                }
            }
            else if (evento.type == SDL_KEYDOWN)
                {
                if (evento.key.keysym.sym == SDLK_BACKSPACE && strlen(app->nombreJugador) > 0)
                {
                    app->nombreJugador[strlen(app->nombreJugador) - 1] = '\0';
                }
                if (evento.key.keysym.sym == SDLK_RETURN && strlen(app->nombreJugador) > 0)
                {
                    app->estado = 1; // PASAR A JUGAR
                    SDL_StopTextInput();
                }
            }
        }
        // ESTADO 1: JUGANDO
        else
        {
            if (evento.type == SDL_MOUSEBUTTONDOWN && evento.button.button == SDL_BUTTON_LEFT)
            {
                SDL_Point toque = {evento.button.x, evento.button.y};
                SDL_Rect rFruta = {app->tesoroX, app->tesoroY, 50, 50};

                if (SDL_PointInRect(&toque, &rFruta))
                {
                    // ¡COMER!
                    app->puntos += 100;
                    if (app->sMordisco)
                        Mix_PlayChannel(-1, app->sMordisco, 0);

                    // Mover fruta
                    app->tesoroX = rand() % (ANCHO_VENTANA - 100) + 50;
                    app->tesoroY = rand() % (ALTO_VENTANA - 100) + 50;
                }
            }
        }
        if(app->estado == 2)
        {
            if (evento.type == SDL_KEYDOWN)
            {
                if (evento.key.keysym.sym == SDLK_ESCAPE)
                {//Si presiono ESC salgo del juego
                    *corriendo=0;
                }
            }
        }
    }
}

void actualizarJuego(Juego* app)
{
    if (app->estado == 1)
    {
        int mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        app->posX = mouseX - 50;
        app->posY = mouseY - 50;

        // Clamp (Limites)
        if (app->posX < 0)
            app->posX = 0;
        if (app->posX > ANCHO_VENTANA - 100)
            app->posX = ANCHO_VENTANA - 100;
        if (app->posY < 0)
            app->posY = 0;
        if (app->posY > ALTO_VENTANA - 100)
            app->posY = ALTO_VENTANA - 100;

        //----------------------------------------------------------
        //---NUEVO agregado: logica de bomba aleatoria y colision---
        if (SDL_GetTicks() - app->tiempoUltimaBomba > 3000)
        {

            // Mover bomba a un lugar aleatorio
            app->bombaX = rand() % (ANCHO_VENTANA - 100) + 50;
            app->bombaY = rand() % (ALTO_VENTANA - 100) + 50;

            // Reiniciar el cronómetro
            app->tiempoUltimaBomba = SDL_GetTicks();

            printf("¡CUIDADO! Apareció una bomba.\n");
        }

        // --- 2. COLISIÓN CON BOMBA ---
        SDL_Rect rJugador = {app->posX, app->posY, 100, 100};
        SDL_Rect rBomba = {app->bombaX, app->bombaY, 50, 50}; // Asumimos 50x50

        // Usamos HasIntersection porque la bomba te explota si la TOCAS (no hace falta clic)
        if (SDL_HasIntersection(&rJugador, &rBomba))
        {
            printf("¡BOOM! Perdiste una vida.\n");
            app->vidas--; // Restar vida

            // Sacar la bomba de la pantalla para que no te quite las 3 vidas en un segundo
            app->bombaX = -500;

            // SONIDO DE EXPLOSIÓN (Opcional si tienes uno)
            if(app->sExplosion)
                Mix_PlayChannel(-1, app->sExplosion, 0);

            // --- GAME OVER ---
            if (app->vidas <= 0)
            {
                printf("GAME OVER\n");
                app->estado = 2; // Inventamos un estado nuevo para "Perdiste"
                // O volver al menú: app->estado = 0;
            }
        }
    }
}

void renderizarJuego(Juego* app, SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    SDL_Color blanco = {255, 255, 255, 255};
    SDL_Color amarillo = {255, 215, 0, 255};
    SDL_Color rojo = {255, 50, 50, 255};

    if (app->estado == 0)
    {
        // --- LOGIN ---
        dibujarTexto(renderer, app->fuente, "INGRESA TU NOMBRE:", 50, 50, blanco);

        char textoCursor[40];
        strcpy(textoCursor, app->nombreJugador);
        strcat(textoCursor, "_");

        dibujarTexto(renderer, app->fuente, textoCursor, 120, 200, amarillo);
        dibujarTexto(renderer, app->fuente, "(Enter para jugar)", 50, 400, blanco);
    }
    else
    {
        // --- JUEGO ---
        if (app->tFondo)
            SDL_RenderCopy(renderer, app->tFondo, NULL, NULL);

        // Fruta
        SDL_Rect rTesoro = {app->tesoroX, app->tesoroY, 50, 50};
        if (app->tFruta)
            SDL_RenderCopy(renderer, app->tFruta, NULL, &rTesoro);
        else
        {
            SDL_SetRenderDrawColor(renderer, 255,215,0,255); SDL_RenderFillRect(renderer, &rTesoro);
        }

        // Jugador
        SDL_Rect rJugador = {app->posX, app->posY, 100, 100};
        if (app->tJugador)
            SDL_RenderCopy(renderer, app->tJugador, NULL, &rJugador);
        else
        {
            SDL_SetRenderDrawColor(renderer, 255,255,255,255);
            SDL_RenderFillRect(renderer, &rJugador);
        }

        // DIBUJAR BOMBA
        SDL_Rect rBomba = {app->bombaX, app->bombaY, 70, 70};
        if (app->tBomba)
            SDL_RenderCopy(renderer, app->tBomba, NULL, &rBomba);

        // HUD ACTUALIZADO (Puntos + Vidas)
        char hud[100];
        // Agregamos las vidas al texto
        sprintf(hud, "%s | Puntos: %d | Vidas: %d", app->nombreJugador, app->puntos, app->vidas);
        dibujarTexto(renderer, app->fuente, hud, 20, 20, rojo);
    }
    if (app->estado == 2)
    {
        // --- PANTALLA GAME OVER (Simple) ---
        if(app->tFondoFin)
            SDL_RenderCopy(renderer, app->tFondoFin, NULL, NULL);

        dibujarTexto(renderer, app->fuente, "¡¡¡GAME OVER!!!", 300, 300, rojo);
        dibujarTexto(renderer, app->fuente, "Presiona ESC para salir", 300, 400, blanco);


    }


    SDL_RenderPresent(renderer);
}

void limpiarJuego(Juego* app)
{
    if (app->tFondo) SDL_DestroyTexture(app->tFondo);
    if (app->tJugador) SDL_DestroyTexture(app->tJugador);
    if (app->tFruta) SDL_DestroyTexture(app->tFruta);
    if (app->fuente) TTF_CloseFont(app->fuente);
    if (app->sMordisco) Mix_FreeChunk(app->sMordisco);
    if (app->mFondo) Mix_FreeMusic(app->mFondo);
}
