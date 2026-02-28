#ifndef UISYSTEM_HPP
#define UISYSTEM_HPP

#include <SDL2/SDL.h>

#include <memory>
#include <iostream>
#include <string>

#include "../ECS/ECS.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../Components/TextComponent.hpp"
#include "../Components/ScriptComponent.hpp"
#include "../Components/ClickableComponent.hpp"
#include "../Events/ClickEvent.hpp"
#include "../EventManager/EventManager.hpp"

/**
* @brief Sistema encargado manejar los eventos de click
* @details Hereda publicamente de System
* @see System
*/
class UISystem : public System {
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        UISystem() {
            RequiredComponent<ClickableComponent>();
            RequiredComponent<TransformComponent>();
            RequiredComponent<TextComponent>();
        }

        /**
        * @brief funcion encargadad de suscribirse al evento de click
        * @param std::unique_ptr<EventManager>& eventManager, sirve para suscri
        * birse al evento
        */
        void SubscribeToClickEvent(std::unique_ptr<EventManager>& eventManager) {
            eventManager->SuscribersToEvent<ClickEvent, UISystem>(this
            ,&UISystem::OnClickEvent);
        }

        /**
        * @brief funcion que ejecuta el onclick especifico de cada entidad que 
        * lo posea
        */
        void OnClickEvent(ClickEvent& e) {
            for (auto entity : GetSystemEntities()) {
                const auto& text = entity.GetComponent<TextComponent>();
                const auto& transform = entity.GetComponent<TransformComponent>();

                if (transform.position.x < e.posX 
                    && e.posX < transform.position.x + text.width
                    && transform.position.y < e.posY
                    && e.posY < transform.position.y + text.height) {
                    if (entity.HasComponent<ScriptComponent>()) {
                        const auto& script = entity.GetComponent<ScriptComponent>();
                        if(script.onClick != sol::nil) {
                            script.onClick();
                        }
                    }
                }
            }
        }
};

#endif  //  UISYSTEM_HPP