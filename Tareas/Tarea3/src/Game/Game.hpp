#ifndef GAME_HPP
#define GAME_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <memory>
#include <sol/sol.hpp>

#include "../ECS/ECS.hpp"
#include "../AnimationManager/AnimationManager.hpp"
#include "../AssetManager/AssetManager.hpp"
#include "../ControllerManager/ControllerManager.hpp"
#include "../EventManager/EventManager.hpp"
#include "../SceneManager/SceneManager.hpp"

const int FPS = 30;
const int MILLSECS_PER_FRAME = 1000 / FPS;

class Game {
    private:
        SDL_Window* window = nullptr;

        SDL_Rect camera = {0, 0, 0, 0};

        bool isRunning = false;

        int millisecsPreviosFrame = 0;

        bool isDebugMode = false;

		std::vector<SDL_GameController*> controllers;
        
    public:
        int windowWidth = 0;
        int windowheigth = 0;
        int mapWidth = 0;
        int mapHeigth = 0;

        SDL_Renderer* renderer = nullptr;
        
        Mix_Music* backgroundMusic;
        std::unique_ptr<ControllerManager> controllerManager;
        std::unique_ptr<AssetManager> assetManager;
        std::unique_ptr<AnimationManager> animationManager;
        std::unique_ptr<Registry> registry;
        std::unique_ptr<EventManager> eventManager;
        std::unique_ptr<SceneManager> sceneManager;

        sol::state lua;

    private:
        void Setup();
        void ProcessInput();
        void Update();
        void Render();
        void RunScene();

		void SetupControllers();
		void CloseControllers();

        Game();
        ~Game();

    public:
        static Game& GetInstance();

        void Init();
        void Run();
        void Destroy();

};

#endif  // GAME_HPP
