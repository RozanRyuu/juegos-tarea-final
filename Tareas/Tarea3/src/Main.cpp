#include <iostream>

#include "Game/Game.hpp"

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;
    
    Game& game = Game::GetInstance();
    
    game.Init();
    game.Run();
    game.Destroy();
    return 0;
}
