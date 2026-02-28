#ifndef GAME_H
#define GAME_H

#include <memory>
#include <vector>
#include <SDL2/SDL.h>
#include "../entity/Entity.h"
#include "../entity/Entity.cpp"


const int FPS = 60;
const int MILLISECS_PER_FRAME = 1000 / FPS;

class Game {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
 
    //window set
    size_t windowWidth = 0;
    size_t windowHeigth = 0;
    int wR, wG, wB = 0;

    //font set
    std::string direction = "";
    int fR, fG, fB = 0;
    int sizeFont = 0;
    TTF_Font* font = nullptr;

    //Entities
    std::vector<std::unique_ptr<Entity>> entities;

    bool isRunning = true;
    bool isPaused = false;
    int pausedTime = 0;
    int mPrevFrame = 0;

    void processInput();
    void update();
    void render();

public:
    Game();  
    ~Game();
    void loadConfig();
    void init();
    void run();
    void destroy();
};
#endif // !GAME_H