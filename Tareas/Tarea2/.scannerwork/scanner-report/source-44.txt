#include <iostream>

#include "Game/Game.hpp"

/**
* @brief funcion main de programa
* @param int argc, 
* @param mchar const *argv[]
* @return int codigo de error
*/
int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;
    
    Game& game = Game::GetInstance();
    
    game.Init();
    game.Run();
    game.Destroy();
    return 0;
}
