#include "Game.hpp"

#include "../Events/ClickEvent.hpp"

#include "../Systems/RenderSystem.hpp"
#include "../Systems/ScriptSystem.hpp"
#include "../Systems/AnimationSystem.hpp"
//#include "../Systems/DamageSystem.hpp"
#include <AttackSystem.hpp>
#include "../Systems/MovementSystem.hpp"
#include "../Systems/PhysicsSystem.hpp"
#include "../Systems/CircleCollisionSystem.hpp"
#include "../Systems/RenderTextSystem.hpp"
#include "../Systems/UISystem.hpp"
#include "../Systems/CameraMovementSystem.hpp"
#include "../Systems/BoxCollisionSystem.hpp"
#include "../Systems/RenderBoxColliderSystem.hpp"
#include "../Systems/OverlapSystem.hpp"
#include "../Systems/CannonSystem.hpp"

#include <iostream>

Game::Game() {
    std::cout << "[GAME] se ejecuta constructor" << std::endl;
    registry = std::make_unique<Registry>();
    assetManager = std::make_unique<AssetManager>();
    animationManager = std::make_unique<AnimationManager>();
    eventManager = std::make_unique<EventManager>();
    controllerManager = std::make_unique<ControllerManager>();
    sceneManager = std::make_unique<SceneManager>();

}

Game::~Game() {
    std::cout << "[GAME] se ejecuta destructor" << std::endl;

    Mix_FreeMusic(backgroundMusic);
    Mix_CloseAudio();

    animationManager.reset();
    assetManager.reset();
    controllerManager.reset();
    eventManager.reset();
    registry.reset();
    sceneManager.reset();
    
}

Game& Game::GetInstance() {
    static Game game;
    return game;
}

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
    windowheigth = 608;
    mapWidth = 800;
    mapHeigth = 608;

    window = SDL_CreateWindow(
        "Battle Frogs Arena",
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

void Game::Setup() {
    registry->AddSystem<RenderSystem>();
    registry->AddSystem<AnimationSystem>();
    //registry->AddSystem<DamageSystem>();
	registry->AddSystem<AttackSystem>();
    registry->AddSystem<CircleCollisionSystem>();
    registry->AddSystem<MovementSystem>();
    registry->AddSystem<PhysicsSystem>();
    registry->AddSystem<ScriptSystem>();
    registry->AddSystem<RenderTextSystem>();
    registry->AddSystem<RenderBoxColliderSystem>();
    registry->AddSystem<UISystem>();
    registry->AddSystem<CameraMovementSystem>();
    registry->AddSystem<BoxColliderSystem>();
    registry->AddSystem<OverlapSystem>();
	registry->AddSystem<ScoreSystem>();
    registry->AddSystem<CannonSystem>();

    sceneManager->LoadSceneFromScript("./assets/scripts/scenes.lua", lua);

	SetupControllers();

    lua.open_libraries(sol::lib::base, sol::lib::math);
    registry->GetSystem<ScriptSystem>().CreateLuaBinding(lua);

	millisecsPreviosFrame = SDL_GetTicks();
}

void Game::SetupControllers() {
	for (int i = 0; i < SDL_NumJoysticks() && controllers.size() < 4 ; ++i) {
		if (SDL_IsGameController(i)) {
			SDL_GameController* controller = SDL_GameControllerOpen(i);
			if (controller) {
				controllers.push_back(controller);
				std::cout << "Controller " << i << " connected" << std::endl;
			} else {
				std::cout << "Failed to open controller " << i << ": " << SDL_GetError() << std::endl;
			}
		}
	}
}

void Game::CloseControllers() {
	for (SDL_GameController* controller : controllers) {
		SDL_GameControllerClose(controller);
	}
}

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
                if (sdl_Event.key.keysym.sym == SDLK_i) {
                    isDebugMode = !isDebugMode;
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
			
			
			// Controles

			// Conexión
			case SDL_CONTROLLERDEVICEREMOVED:
			{
				int removedControllerId = sdl_Event.cdevice.which;
				for (auto it = controllers.begin(); it != controllers.end(); ++it) {
					if (SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(*it)) == removedControllerId) {
						SDL_GameControllerClose(*it);
						controllers.erase(it);
						std::cout << "Controller " << removedControllerId << " removed" << std::endl;
						break;
					}
				}
				break;
			}

			case SDL_CONTROLLERDEVICEADDED:
			{
				int newControllerIndex = sdl_Event.cdevice.which;
				if (SDL_IsGameController(newControllerIndex)) {
					SDL_GameController* newController = SDL_GameControllerOpen(newControllerIndex);
					if (newController) {
						controllers.push_back(newController);
						std::cout << "Controller " << newControllerIndex << " added" << std::endl;
					}
				}
				break;
			}

			// Acciones
			case SDL_CONTROLLERBUTTONDOWN:
			{
				controllerManager->ControllerButtonDown(ControllerButton{sdl_Event.cbutton.button, sdl_Event.cbutton.which});
				break;
			}

			case SDL_CONTROLLERBUTTONUP:
			{
				controllerManager->ControllerButtonUp(ControllerButton{sdl_Event.cbutton.button, sdl_Event.cbutton.which});
				break;
			}


            default:
                break;
        }
    }
    
}

void Game::Update() {
    int timeToWait = MILLSECS_PER_FRAME - (SDL_GetTicks() -
        millisecsPreviosFrame);
    if(0<timeToWait && timeToWait <= MILLSECS_PER_FRAME) {
        SDL_Delay(timeToWait);
    }
    double deltaTime = (SDL_GetTicks() - millisecsPreviosFrame) / 1000.0;

    millisecsPreviosFrame = SDL_GetTicks();

    eventManager->Reset();

    //registry->GetSystem<DamageSystem>().SubscribeToCollisionEvent(eventManager);
    registry->GetSystem<UISystem>().SubscribeToClickEvent(eventManager);
    registry->GetSystem<OverlapSystem>().SubscribeToCollisionEvent(eventManager);
	registry->GetSystem<AttackSystem>().SubscribeToAttackEvents(eventManager);

    registry->Update();

    registry->GetSystem<ScriptSystem>().Update(lua);

    registry->GetSystem<PhysicsSystem>().Update();
    registry->GetSystem<MovementSystem>().Update(deltaTime);
    
    registry->GetSystem<BoxColliderSystem>().Update(eventManager,lua);
    registry->GetSystem<CircleCollisionSystem>().Update(eventManager);

    registry->GetSystem<CannonSystem>().Update(); 

    registry->GetSystem<AnimationSystem>().Update();    
    registry->GetSystem<CameraMovementSystem>().Update(camera);
}

void Game::Render() {
    SDL_SetRenderDrawColor(renderer, 31, 31, 31, 255);
    SDL_RenderClear(renderer);

    registry->GetSystem<RenderSystem>().Update(renderer, camera, assetManager);
    registry->GetSystem<RenderTextSystem>().Update(renderer, assetManager);

    if (isDebugMode) {
        registry->GetSystem<RenderBoxColliderSystem>().Update(renderer, camera);
    }

    SDL_RenderPresent(renderer);
}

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

void Game::Run() {
    Setup();
    while(isRunning) {
        sceneManager->StartScene();
        RunScene();
    }
}

void Game::Destroy() {
	CloseControllers();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();
}