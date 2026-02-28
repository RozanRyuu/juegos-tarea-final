#ifndef SCRIPTSYSTEM_HPP
#define SCRIPTSYSTEM_HPP

#include <memory>
#include <sol/sol.hpp>

#include "../Components/ScriptComponent.hpp"
#include "../ECS/ECS.hpp"
#include "../Binding/LuaBinding.hpp"

/**
* @brief Sistema encargado de manejar los scripts de lua 
* @details Hereda publicamente de System
* @see System
*/
class ScriptSystem : public System {
        
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        ScriptSystem(){
            RequiredComponent<ScriptComponent>();
        };

        /**
        * @brief funcion encargada de declarar y enlazar las funciones de lua y 
        * c++
        * @param sol::state& lua
        */
        void CreateLuaBinding(sol::state& lua) {
            lua.new_usertype<Entity>("entity");
            lua.set_function("is_action_activate", IsActionActivate);
            lua.set_function("set_velocity", SetVelocity);
            lua.set_function("get_velocity", GetVelocity);
            lua.set_function("get_tag", GetTag);
            lua.set_function("go_to_scene", GoToScene);
            lua.set_function("left_collision", LeftCollision);
            lua.set_function("right_collision", RightCollision);
            lua.set_function("get_position", GetPosition);
            lua.set_function("set_position", SetPosition);
            lua.set_function("get_size", GetSize);
        };

        /**
        * @brief funcion encargada de ejecutar el update de los componentes que 
        * lo posean
        * @param sol::state& lua
        */
        void Update(sol::state& lua) {
            for (auto entity : GetSystemEntities()) {
                const auto& script = entity.GetComponent<ScriptComponent>();

                if (script.update != sol::lua_nil) {
                    lua["this"] = entity;
                    script.update();
                }   
            }
        };
    };

#endif  //  SCRIPTSYSTEM_HPP