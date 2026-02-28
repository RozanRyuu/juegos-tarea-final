#include "game/Game.h"
#include "game/Game.cpp"
#include <iostream>

int main(int argc, char const *argv[]) {
    Game game;
    game.init();
    game.run();
    game.destroy();
    return 0;
}