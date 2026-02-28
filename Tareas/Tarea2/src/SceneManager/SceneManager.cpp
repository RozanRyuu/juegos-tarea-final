#include "SceneManager.hpp"

#include <iostream>

#include "../Game/Game.hpp"

/**
    * @brief Constructor de la clase
    */
SceneManager::SceneManager() {
    std::cout << "[SCENEMANAGER] se ejecuta constructor" << std::endl;
}

/**
* @brief Destructor de la clase
*/
SceneManager::~SceneManager() {
    std::cout << "[SCENEMANAGER] se ejecuta destructor" << std::endl;
}

/**
* @brief Funcion encargada de la carga del archivo de las escenas de lua
* @param const std::string& path, 
* @param sol::state& lua
*/
void SceneManager::LoadSceneFromScript(const std::string& path, sol::state& lua) {
    lua.script_file(path);

    sol::table scenes = lua["scenes"];

    int index = 0;
    while(true) {
        sol::optional<sol::table> hasScene = scenes[index];
        if(hasScene == sol::nullopt) {
            break;
        }
        sol::table scene = scenes[index];

        this->scenes.emplace(scene["name"],scene["path"]);

        if(index == 0) {
            nextScene = scene["name"];
        }

        index++;
    }
}

/**
* @brief Funcion encargada de la carga del archivo de escena
*/
void SceneManager::LoadScene() {
    Game& game = Game::GetInstance();
    std::string scenePath = scenes[nextScene];
    sceneLoader->LoadScene(scenePath, game.lua, game.assetManager,
        game.controllerManager, game.registry, game.renderer);
}

/**
* @brief Funcion encargada de la carga del retornar la siguiente escena
* @return std::string
*/
std::string SceneManager::GetNextScene() const {
    return nextScene;
}

/**
* @brief Funcion encargada de la carga del setear la siguiente escena
* @param const std::string& nextScene
*/
void SceneManager::SetNextScene(const std::string& nextScene) {
    this->nextScene = nextScene;
}

/**
* @brief Funcion encargada de la carga notificar si la escena esta corriendo
* @return bool
*/
bool SceneManager::IsSceneRunning() const {
    return isSceneRunning;
}

/**
* @brief Funcion encargada iniciar la escena
*/
void SceneManager::StartScene() {
    isSceneRunning = true;
}

/**
* @brief Funcion encargada de parar una escena
*/
void SceneManager::StopScene() {
    isSceneRunning = false;
}