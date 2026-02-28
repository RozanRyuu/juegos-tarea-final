#ifndef SCRIPTCOMPONENT_HPP
#define SCRIPTCOMPONENT_HPP

#include <sol/sol.hpp>

/**
* @brief estructura que contiene los componentes para el manejo de las funciones
* que vienen de lua
*/
struct ScriptComponent {
    sol::function update;
    sol::function onCollision;
    sol::function onClick;

    /**
    * @brief Constructor de la clase
    * @param sol::function onCollision = sol::lua_nil
    * @param sol::function update = sol::lua_nil
    * @param sol::function onClick = sol::lua_nil
    */
    ScriptComponent(sol::function onCollision = sol::lua_nil,
        sol::function update = sol::lua_nil,
        sol::function onClick = sol::lua_nil) {
        this->update = update;
        this->onClick = onClick;
        this->onCollision = onCollision;
    }
};

#endif  //  SCRIPTCOMPONENT_HPP