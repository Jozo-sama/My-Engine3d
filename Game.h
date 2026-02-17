#ifndef GAME_H
#define GAME_H
#include <SDL.h>
#include <SDL_image.h>
#include "Constantes.h"
#include "Engine.h"

    class Game{

        public:
            void init();
            void render();
            void update();
            void handleEvents();
            void clean();
        private:
            SDL_Window *window = nullptr;
            SDL_Renderer *renderer = nullptr;
            int  actuelTimer = 0, afterGraphicTimer = 0;
            bool running = true;
            SDL_Surface *icon = nullptr;
            SDL_Event event;

            Engine *myEngine = nullptr;//mon moteur 3D
            
    };
#endif
