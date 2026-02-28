#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include <map>
#include <memory>
#include <sol/sol.hpp>
#include <string>

#include "SceneLoader.hpp"

/**
* @brief Clase encargada del manejo de las scenas
*/
class SceneManager {
    private:
        std::map<std::string, std::string> scenes;
        std::string nextScene;
        bool isSceneRunning = false;
        std:: unique_ptr<SceneLoader> sceneLoader;

    public:

        /**
        * @brief Constructor de la clase
        */
        SceneManager();

        /**
        * @brief Destructor de la clase
        */
        ~SceneManager();

        /**
        * @brief Funcion encargada de la carga del archivo de las scenas de lua
        * @param const std::string& path, 
        * @param sol::state& lua
        */
        void LoadSceneFromScript(const std::string& path, sol::state& lua);
        
        /**
        * @brief Funcion encargada de la carga del archivo de escena
        */
        void LoadScene();

        /**
        * @brief Funcion encargada de la carga del retornar la siguiente escena
        * @return std::string
        */
        std::string GetNextScene() const;
        
        /**
        * @brief Funcion encargada de la carga del setear la siguiente escena
        * @param const std::string& nextScene
        */
        void SetNextScene(const std::string& nextScene);

        /**
        * @brief Funcion encargada de la carga notificar si la escena esta corriendo
        * @return bool
        */
        bool IsSceneRunning() const;
        
        /**
        * @brief Funcion encargada iniciar la escena
        */
        void StartScene();
        
        /**
        * @brief Funcion encargada de parar una escena
        */
        void StopScene();
};

#endif  //  SCENEMANAGER_HPP