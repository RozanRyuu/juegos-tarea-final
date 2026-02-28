#ifndef SCRIPTSYSTEM_HPP
#define SCRIPTSYSTEM_HPP

#include <memory>
#include <sol/sol.hpp>

#include "../Components/ScriptComponent.hpp"
#include "../ECS/ECS.hpp"
#include "../Binding/LuaBinding.hpp"

class ScriptSystem : public System {
        
    public:
        ScriptSystem(){
            RequiredComponent<ScriptComponent>();
        };

        void CreateLuaBinding(sol::state& lua) {
            lua.new_usertype<Entity>("entity");
            lua.set_function("is_action_activate", IsActionActivate);
            lua.set_function("set_velocity", SetVelocity);
            lua.set_function("get_velocity", GetVelocity);
            lua.set_function("add_force", AddForce);
            lua.set_function("get_tag", GetTag);
            lua.set_function("go_to_scene", GoToScene);
            lua.set_function("left_collision", LeftCollision);
            lua.set_function("right_collision", RightCollision);
            lua.set_function("get_position", GetPosition);
            lua.set_function("set_position", SetPosition);
            lua.set_function("get_size", GetSize);
            lua.set_function("change_animation", ChangeAnimations);
            lua.set_function("flip_sprite", FlipSprite);
			
			lua.set_function("is_controller_action_just_pressed", IsControllerActionJustPressed);
			lua.set_function("jump", EmitJumpEvent);
			lua.set_function("land", EmitLandingEvent);
			lua.set_function("destroy_entity", DestroyEntity);
			lua.set_function("power_up_jump_limit", PowerUpJumpLimit);
			lua.set_function("power_up_shot_direction", PowerUpShotDirection);
			lua.set_function("die", Die);
			lua.set_function("go_to_next_level", GoToNextLevel);
			lua.set_function("go_to_level", GoToLevel);
        };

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