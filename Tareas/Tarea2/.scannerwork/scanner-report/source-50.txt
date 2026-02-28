#include "ControllerManager.hpp"

#include <iostream>

/**
* @brief Constructor de la clase
*/
ControllerManager::ControllerManager() {
    std::cout << "[CONTROLLERMANAGER] se ejecuta constructor" << std::endl;
}

/**
* @brief Destructor de la clase
*/
ControllerManager::~ControllerManager() {
    std::cout << "[CONTROLLERMANAGER] se ejecuta destructor" << std::endl;
}

/**
* @brief funcion encargada de limpiar las teclas registradas
*/
void ControllerManager::Clear() {
    actionKeyName.clear();
    keyDown.clear();
}

/**
* @brief funcion encargada de agregar una tecla y su accion 
* @param const std::string& action, 
* @param int keyCode
*/
void ControllerManager::AddActionKey(const std::string& action, int keyCode) {
    actionKeyName.emplace(action, keyCode);
    keyDown.emplace(keyCode, false);
}

/**
* @brief Funcion de activar una tecla
* @param int keyCode
*/
void ControllerManager::KeyDown(int keyCode) {
    auto it = keyDown.find(keyCode);
    if (it != keyDown.end()) {
        keyDown[keyCode] = true;
    }
}

/**
* @brief Funcion de desmarcar una tecla
* @param int keyCode
*/
void ControllerManager::KeyUp(int keyCode) {
    auto it = keyDown.find(keyCode);
    if (it != keyDown.end()) {
        keyDown[keyCode] = false;
    }
}

/**
* @brief funcion que se encarga de notificar si una accion esta activa
* @param const std::string& action, 
* @return bool
*/
bool ControllerManager::IsActionActivate(const std::string& action) {
    auto it = actionKeyName.find(action);
    if (it != actionKeyName.end()) {
        return keyDown[actionKeyName[action]];
    }
    return false;
}

/**
* @brief Funcion encargada de agregar un boton de mouse
* @param const std::string& name
* @param int buttonCode
*/
void ControllerManager::AddMouseButton(const std::string& name, int buttonCode) {
    mouseButtonName.emplace(name, buttonCode);
    mouseButtonDown.emplace(buttonCode, false);
}

/**
* @brief funcion encargada de marcar como activa un boton de mouse
* @param int buttonCode
*/
void ControllerManager::MouseButtonDown(int buttonCode) {
    auto it = mouseButtonDown.find(buttonCode);
    if (it != mouseButtonDown.end()) {
        mouseButtonDown[buttonCode] = true;
    }
}

/**
* @brief funcion encargada de marcar como desactiva un boton de mouse
* @param int buttonCode
*/
void ControllerManager::MouseButtonUp(int buttonCode) {
    auto it = mouseButtonDown.find(buttonCode);
    if (it != mouseButtonDown.end()) {
        mouseButtonDown[buttonCode] = false;
    }
}

/**
* @brief funcion encargada de notificar si la tecla de mouse esta presionada
* @param const std::string& name
* @return bool
*/
bool ControllerManager::IsMouseButtonDown(const std::string& name) {
    auto it = mouseButtonName.find(name);
    if (it != mouseButtonName.end()) {
        int buttonCode = mouseButtonName[name];
        return mouseButtonDown[buttonCode];
    }
    return false;
}

/**
* @brief funcion que setea la posicion del mouse
* @param int x
* @param int y
*/
void ControllerManager::SetMousePosition(int x, int y) {
    mousePosX = x;
    mousePosY = y;
}

/**
* @brief funcion encargada de retornar la posicion del mouse
* @return std::tuple<int,int>
*/
std::tuple<int,int> ControllerManager::GetMousePosition() {
    return {mousePosX, mousePosY};
}
