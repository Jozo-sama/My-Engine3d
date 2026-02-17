#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);
    
    window = SDL_CreateWindow("My 3D Engine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    icon = IMG_Load("Graphics/icon.jpg");
    SDL_SetWindowIcon(window,icon);

    myEngine = new Engine(renderer);
}

void Game:: render(){
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    float val1 = SDL_GetTicks();
    myEngine->drawEngine(renderer);
    float val2 = SDL_GetTicks();
    //std::cout<<"le programme s'est exécuté à "<<val2 - val1<<"\n";
    SDL_RenderPresent(renderer);
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym){
                    case SDLK_UP:
                        myEngine->moveZ(1);
                        break;
                    case SDLK_DOWN:
                        myEngine->moveZ(-1);
                        break;
                    case SDLK_RIGHT:
                        myEngine->moveX(-1);
                        break;
                    case SDLK_LEFT:
                        myEngine->moveX(1);
                        break;
                    case SDLK_z:
                        myEngine->rotateX(3);
                        break;
                    case SDLK_s:
                        myEngine->rotateX(-3);
                        break;
                    case SDLK_q:
                        myEngine->rotateY(-3);
                        break;
                    case SDLK_d:
                        myEngine->rotateY(3);
                        break;
                    case SDLK_8:
                        myEngine->moveY(-1);
                        break;
                    case SDLK_2:
                        myEngine->moveY(1);
                        break;
                }
            break;
            case SDL_QUIT:
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= FPS){
            render();
            afterGraphicTimer = actuelTimer;
        } 
        handleEvents();  
    }
}

void Game:: clean(){
    delete myEngine;
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_Quit();
}
