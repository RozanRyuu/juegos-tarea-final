#include <iostream>
#include <glm/glm.hpp>
#include <sol/sol.hpp>
#include <SDL2/SDL.h>

int main(int argc, char const *argv[]) {
    std::cout << "Intro a SDL2" << std::endl;

    glm::vec2 pos = glm::vec2(65.0f,98.0f);
    sol::state lua;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    int width = 800;
    int height = 600;
    bool isRunning = true;

    SDL_Rect rect= {
        (width / 2) - 25,
        (height / 2) - 25,
        50,
        50
    };

    if (SDL_Init(SDL_INIT_EVERYTHING)!= 0) {
        std::cerr << "Error al inicializar SDL" << std::endl;
    }

    window = SDL_CreateWindow (
        "Intro a SDL",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_SHOWN
    );

    renderer = SDL_CreateRenderer (
        window,
        -1,
        0
    );

    while (isRunning) {
        SDL_Event sdlEvent;
        while (SDL_PollEvent(&sdlEvent)) {
            switch (sdlEvent.type) {
            case SDL_QUIT:
                isRunning = false;
                break;

            case SDL_KEYDOWN:
                if (sdlEvent.key.keysym.sym == SDLK_ESCAPE) {
                    isRunning = false;
                }
                
                break;
            default:
                break;
            }
        }
    

        SDL_SetRenderDrawColor(renderer, 255, 255, 24, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 167, 50, 245, 255);
        SDL_RenderFillRect(renderer, &rect);
        SDL_RenderPresent(renderer);
    }
    

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

