#include "Game.hpp"

#include "../Events/ClickEvent.hpp"
#include "../Events/ShootEvent.hpp"

#include "../Systems/RenderSystem.hpp"
#include "../Systems/ScriptSystem.hpp"
#include "../Systems/AnimationSystem.hpp"
#include "../Systems/DamageSystem.hpp"
#include "../Systems/MovementSystem.hpp"
#include "../Systems/CircleCollisionSystem.hpp"
#include "../Systems/RenderTextSystem.hpp"
#include "../Systems/UISystem.hpp"
#include "../Systems/CameraMovementSystem.hpp"
#include "../Systems/BoxCollisionSystem.hpp"
#include "../Systems/ShootSystem.hpp"
#include "../Systems/ShootEnemySystem.hpp"
#include "../Systems/LifeTimeSystem.hpp"
#include "../Systems/ScoreSystem.hpp"
#include "../Systems/PowerUpSystem.hpp"

#include <iostream>

/**
* @brief Constructor de la clase
*/
Game::Game() {
    std::cout << "[GAME] se ejecuta constructor" << std::endl;
    registry = std::make_unique<Registry>();
    assetManager = std::make_unique<AssetManager>();
    eventManager = std::make_unique<EventManager>();
    controllerManager = std::make_unique<ControllerManager>();
    sceneManager = std::make_unique<SceneManager>();

}

/**
* @brief Destructor de la clase
*/
Game::~Game() {
    std::cout << "[GAME] se ejecuta destructor" << std::endl;

    Mix_FreeMusic(backgroundMusic);
    Mix_CloseAudio();

    assetManager.reset();
    controllerManager.reset();
    eventManager.reset();
    registry.reset();
    sceneManager.reset();
    
}

/**
* @brief Funcion encargada de retornar la instancia de game
* @return Game&
*/
Game& Game::GetInstance() {
    static Game game;
    return game;
}

/**
* @brief Funcion encargada de inicializar los componentes necesaarios
* para la ejecucion del motor
*/
void Game::Init() {
    if(SDL_Init(SDL_INIT_EVERYTHING) != 0){
        std::cout << "[GAME] error al inicializar sdl" << std::endl;
        return;
    }
    if(TTF_Init() != 0){
        std::cout << "[GAME] error al inicializar sdl_ttf" << std::endl;
        return;
    }

    if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cout << "[GAME] error al inicializar SDL_mixer: " << Mix_GetError()
            << std::endl;
        return;
    }

    backgroundMusic = Mix_LoadMUS("./assets/music/musicGame.wav");
    if (!backgroundMusic) {
        std::cout << "[GAME] error al cargar la música: " << Mix_GetError() 
            << std::endl;
        return;
    }
    
    if (Mix_PlayMusic(backgroundMusic, -1) == -1) {
        std::cout << "[GAME] error al reproducir la música: " << Mix_GetError() 
            << std::endl;
    }

    windowWidth = 800;
    windowheigth = 600;
    mapWidth = 800;
    mapHeigth = 2000;

    window = SDL_CreateWindow(
        "Motor de juegos 2D",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        windowWidth,
        windowheigth,
        SDL_WINDOW_SHOWN
    );
    if(!window) {
       std::cout << "[GAME] error al crear la ventana" << std::endl;
        return;
    }

    renderer = SDL_CreateRenderer(window, -1, 0);
    if(!renderer) {
       std::cout << "[GAME] error al crear el renderer" << std::endl;
        return;
    }
    camera.x = 0;
    camera.y = 0;
    camera.w = windowWidth;
    camera.h = windowheigth;

    isRunning = true;
}

/**
* @brief Funcion encargada de configurar los miembros de la clase para su 
* funcionamiento
*/
void Game::Setup() {
    registry->AddSystem<RenderSystem>();
    registry->AddSystem<AnimationSystem>();
    registry->AddSystem<DamageSystem>();
    registry->AddSystem<CircleCollisionSystem>();
    registry->AddSystem<MovementSystem>();
    registry->AddSystem<ScriptSystem>();
    registry->AddSystem<RenderTextSystem>();
    registry->AddSystem<ShootSystem>();
    registry->AddSystem<ShootEnemySystem>();
    registry->AddSystem<UISystem>();
    registry->AddSystem<CameraMovementSystem>();
    registry->AddSystem<BoxColliderSystem>();
    registry->AddSystem<LifeTimeSystem>();
    registry->AddSystem<ScoreSystem>();
    registry->AddSystem<PowerUpSystem>();

    sceneManager->LoadSceneFromScript("./assets/scripts/scenes.lua", lua);

    lua.open_libraries(sol::lib::base, sol::lib::math);
    registry->GetSystem<ScriptSystem>().CreateLuaBinding(lua);
}

/**
* @brief Funcion encargada de procesar las entradas de mouse y teclado y emitir
* los eventos ligados a estas
*/
void Game::ProcessInput() {
    SDL_Event sdl_Event;
    
    while (SDL_PollEvent(&sdl_Event)) {
        switch (sdl_Event.type) 
            case SDL_QUIT: {
                sceneManager->StopScene();
                isRunning = false;
                break;
        
            case SDL_KEYDOWN: 
                if (sdl_Event.key.keysym.sym == SDLK_ESCAPE) {
                    sceneManager->StopScene();
                    this->isRunning = false;
                    break;
                }
                if (sdl_Event.key.keysym.sym == SDLK_SPACE) {
                    eventManager->EmitEvent<ShootEvent>(SDLK_SPACE);
                }
                controllerManager->KeyDown(sdl_Event.key.keysym.sym);
                break;
            
            case SDL_KEYUP :
                controllerManager->KeyUp(sdl_Event.key.keysym.sym);
                break;
            case SDL_MOUSEMOTION:
                int x, y;
                SDL_GetMouseState(&x, &y);
                controllerManager->SetMousePosition(x, y); 
                break;
            case SDL_MOUSEBUTTONDOWN:
                controllerManager->SetMousePosition(sdl_Event.button.x,
                    sdl_Event.button.y);
                controllerManager->MouseButtonDown(
                    static_cast<int>(sdl_Event.button.button));
                eventManager->EmitEvent<ClickEvent>(
                    static_cast<int>(sdl_Event.button.button),
                    sdl_Event.button.x, sdl_Event.button.y);
                break;
            case SDL_MOUSEBUTTONUP:
                controllerManager->SetMousePosition(sdl_Event.button.x,
                    sdl_Event.button.y);
                controllerManager->MouseButtonUp(
                    static_cast<int>(sdl_Event.button.button));
                break;
            default:
                break;
        }
    }
    
}

/**
* @brief Funcion encargada de ejecutarse en bucle para la actualizacion de los 
* miembros de la clase y generar los fps del juego
*/
void Game::Update() {
    int timeToWait = MILLSECS_PER_FRAME - (SDL_GetTicks() -
        millisecsPreviosFrame);
    if(0<timeToWait && timeToWait <= MILLSECS_PER_FRAME) {
        SDL_Delay(timeToWait);
    }
    double deltaTime = (SDL_GetTicks() - millisecsPreviosFrame) / 1000.0;

    millisecsPreviosFrame = SDL_GetTicks();

    eventManager->Reset();

    registry->GetSystem<DamageSystem>().SubscribeToCollisionEvent(eventManager);
    registry->GetSystem<ShootSystem>().SubscribeToKeyEvent(eventManager);
    registry->GetSystem<ScoreSystem>().SubscribeToCollisionEvent(eventManager);
    registry->GetSystem<PowerUpSystem>().SubscribeToCollisionEvent(eventManager);
    registry->GetSystem<UISystem>().SubscribeToClickEvent(eventManager);
    

    registry->Update();

    registry->GetSystem<ScriptSystem>().Update(lua);
    registry->GetSystem<AnimationSystem>().Update();
    registry->GetSystem<MovementSystem>().Update(deltaTime);
    registry->GetSystem<LifeTimeSystem>().Update(deltaTime);
    registry->GetSystem<CameraMovementSystem>().Update(camera);
    registry->GetSystem<CircleCollisionSystem>().Update(eventManager);
    registry->GetSystem<BoxColliderSystem>().Update(lua);
    registry->GetSystem<ShootEnemySystem>().Update();

}

/**
* @brief Funcion encargada mandar a renderizar las entidades y los textos
*/
void Game::Render() {
    SDL_SetRenderDrawColor(renderer, 31, 31, 31, 255);
    SDL_RenderClear(renderer);

    registry->GetSystem<RenderSystem>().Update(renderer, camera, assetManager);
    registry->GetSystem<RenderTextSystem>().Update(renderer, assetManager);

    SDL_RenderPresent(renderer);
}

/**
* @brief Funcion encargada mandar correr en bucle las escenas
*/
void Game::RunScene() {
    sceneManager->LoadScene();

    while(sceneManager->IsSceneRunning()) {
        ProcessInput();
        Update();
        Render();
    }

    assetManager->ClearAssets();
    registry->ClearAllEntities();
}

/**
* @brief Funcion encargada de correr el motor
*/
void Game::Run() {
    Setup();
    while(isRunning) {
        sceneManager->StartScene();
        RunScene();
    }
}

/**
* @brief Funcion encargada de realizar la limpieza final del motor
*/
void Game::Destroy() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();
}