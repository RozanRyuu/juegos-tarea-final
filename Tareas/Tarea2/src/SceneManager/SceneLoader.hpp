#ifndef SCENELOADER_HPP
#define SCENELOADER_HPP

#include "SDL2/SDL.h"
#include "../AssetManager/AssetManager.hpp"
#include "../ControllerManager/ControllerManager.hpp"
#include "../ECS/ECS.hpp"

#include <memory>
#include <sol/sol.hpp>
#include <string>

/**
* @brief Clase encargada de la carga de los niveles de los juegos
*/
class SceneLoader {
    private:

        /**
        * @brief Funcion encargada de hacer la carga de los sprites de los archivos de
        * lua
        * @param SDL_Renderer* renderer
        * @param const sol::table& sprites
        * @param std::unique_ptr<AssetManager>& assetManager,
        */ 
        void LoadSprites(SDL_Renderer* renderer, const sol::table& sprites,
            std::unique_ptr<AssetManager>& assetManager);
        
        /**
        * @brief Funcion encargada de hacer la carga de los las teclas directo del 
        * archivo de lua
        * @param const sol::table& keys, 
        * @param std::unique_ptr<ControllerManager>& controllerManager
        */ 
        void LoadFonts(const sol::table& fonts,
            std::unique_ptr<AssetManager>& assetManager);
        
        /**
        * @brief Funcion encargada de hacer la carga de los las teclas directo del 
        * archivo de lua
        * @param const sol::table& keys, 
        * @param std::unique_ptr<ControllerManager>& controllerManager
        */ 
        void LoadKeys(const sol::table& keys, 
            std::unique_ptr<ControllerManager>& controllerManager);
        
        /**
        * @brief Funcion encargada de hacer la carga de los botones directo del 
        * archivo de lua
        * @param const sol::table& buttons, 
        * @param std::unique_ptr<ControllerManager>& controllerManager
        */
        void LoadButtons(const sol::table& buttons, 
            std::unique_ptr<ControllerManager>& controllerManager);
        
        
        /**
        * @brief Funcion encargada de hacer la carga de los las entidades directo del 
        * archivo de lua
        * @param sol::state& lua, const sol::table& entities, 
        * @param std::unique_ptr<Registry>& registry
        */    
        void LoadEntities(sol::state& lua, const sol::table& entities,
            std::unique_ptr<Registry>& registry);
    public:
        
        
        /**
        * @brief Constructor de la clase
        */
        SceneLoader();
        
        /**
        * @brief Destructor de la clase
        */ 
        ~SceneLoader();
        
        /**
        * @brief Funcion encargada de hacer la carga de las escenas desde los 
        * archivos de configuracion de lua 
        * @param const std::string& scenePath, 
        * @param sol::state& lua,
        * @param std::unique_ptr<AssetManager>& assetManager,
        * @param std::unique_ptr<ControllerManager>& controllerManager,
        * @param std::unique_ptr<Registry>& registry, SDL_Renderer* renderer
        */ 
        void LoadScene(const std::string& scenePath, sol::state& lua,
            std::unique_ptr<AssetManager>& assetManager,
            std::unique_ptr<ControllerManager>& controllerManager,
            std::unique_ptr<Registry>& registry, SDL_Renderer* renderer);
};

#endif  //  SCENELOADER_HPP