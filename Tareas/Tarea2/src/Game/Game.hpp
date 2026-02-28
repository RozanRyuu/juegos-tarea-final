#ifndef GAME_HPP
#define GAME_HPP

#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <memory>
#include <sol/sol.hpp>

#include "../ECS/ECS.hpp"
#include "../AssetManager/AssetManager.hpp"
#include "../ControllerManager/ControllerManager.hpp"
#include "../EventManager/EventManager.hpp"
#include "../SceneManager/SceneManager.hpp"

const int FPS = 30;
const int MILLSECS_PER_FRAME = 1000 / FPS;

/**
* @brief Clase game principal, se encarga de contener todos los elementos
*/
class Game {
    private:
        SDL_Window* window = nullptr;

        SDL_Rect camera = {0, 0, 0, 0};

        bool isRunning = false;

        int millisecsPreviosFrame = 0;
        
    public:
        int windowWidth = 0;
        int windowheigth = 0;
        int mapWidth = 0;
        int mapHeigth = 0;

        SDL_Renderer* renderer = nullptr;

        Mix_Music* backgroundMusic;
        std::unique_ptr<ControllerManager> controllerManager;
        std::unique_ptr<AssetManager> assetManager;
        std::unique_ptr<Registry> registry;
        std::unique_ptr<EventManager> eventManager;
        std::unique_ptr<SceneManager> sceneManager;

        sol::state lua;

    private:
        
        /**
        * @brief Funcion encargada de configurar los miembros de la clase para su 
        * funcionamiento
        */
        void Setup();
        
        /**
        * @brief Funcion encargada de procesar las entradas de mouse y teclado y emitir
        * los eventos ligados a estas
        */
        void ProcessInput();
        
        /**
        * @brief Funcion encargada de ejecutarse en bucle para la actualizacion de los 
        * miembros de la clase y generar los fps del juego
        */
        void Update();
        
        /**
        * @brief Funcion encargada mandar a renderizar las entidades y los textos
        */
        void Render();
        
        /**
        * @brief Funcion encargada mandar correr en bucle las escenas
        */
        void RunScene();

        /**
        * @brief Constructor de la clase
        */
        Game();
        
        /**
        * @brief Destructor de la clase
        */
        ~Game();

    public:
        
        /**
        * @brief Funcion encargada de retornar la instancia de game
        * @return Game&
        */
        static Game& GetInstance();
        
        /**
        * @brief Funcion encargada de inicializar los componentes necesaarios
        * para la ejecucion del motor
        */
        void Init();
        
        /**
        * @brief Funcion encargada de correr el motor
        */
        void Run();
        
        /**
        * @brief Funcion encargada de realizar la limpieza final del motor
        */
        void Destroy();

};

#endif  // GAME_HPP
