#include <iostream>
#include "Game.h"

int main(int argc, char* argv[]){
    Game game;
    game.init();
    game.update();
    game.clean();
    return 0;
}