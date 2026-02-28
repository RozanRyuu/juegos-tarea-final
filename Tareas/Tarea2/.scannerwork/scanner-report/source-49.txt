#ifndef CONTROLLERMANAGER_HPP
#define CONTROLLERMANAGER_HPP

#include <SDL2/SDL.h>

#include <map>
#include <string>
#include <tuple>

/**
* @brief Clase encargada de manejar los controles de los juegos
*/
class ControllerManager {

    private:
        std::map<std::string, int> actionKeyName;
        std::map<int, bool> keyDown;

        std::map<std::string, int> mouseButtonName;
        std::map<int, bool> mouseButtonDown;
        int mousePosX;
        int mousePosY;

    public:
        /**
        * @brief Constructor de la clase
        */
        ControllerManager();
        
        /**
        * @brief Destructor de la clase
        */
        ~ControllerManager();
        
        /**
* @brief funcion encargada de limpiar las teclas registradas
*/
        void Clear();

        /**
        * @brief funcion encargada de agregar una tecla y su accion 
        * @param const std::string& action, 
        * @param int keyCode
        */
        void AddActionKey(const std::string& action, int keyCode);
        
        /**
        * @brief Funcion de activar una tecla
        * @param int keyCode
        */
        void KeyDown(int keyCode);
        
        /**
        * @brief Funcion de desmarcar una tecla
        * @param int keyCode
        */
        void KeyUp(int keyCode);
        
        /**
        * @brief funcion que se encarga de notificar si una accion esta activa
        * @param const std::string& action, 
        * @return bool
        */
        bool IsActionActivate(const std::string& action);

        /**
        * @brief Funcion encargada de agregar un boton de mouse
        * @param const std::string& name
        * @param int buttonCode
        */
        void AddMouseButton(const std::string& name, int buttonCode);
        
        /**
        * @brief funcion encargada de marcar como activa un boton de mouse
        * @param int buttonCode
        */
        void MouseButtonDown(int buttonCode);
        
        /**
        * @brief funcion encargada de marcar como desactiva un boton de mouse
        * @param int buttonCode
        */
        void MouseButtonUp(int buttonCode);
        
        /**
        * @brief funcion encargada de notificar si la tecla de mouse esta presionada
        * @param const std::string& name
        * @return bool
        */
        bool IsMouseButtonDown(const std::string& name);
        
        /**
        * @brief funcion que setea la posicion del mouse
        * @param int x
        * @param int y
        */
        void SetMousePosition(int x, int y);
        
        /**
        * @brief funcion encargada de retornar la posicion del mouse
        * @return std::tuple<int,int>
        */
        std::tuple<int,int> GetMousePosition();
};

#endif  // CONTROLLERMANAGER_HPP