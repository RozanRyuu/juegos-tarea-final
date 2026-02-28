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

class UISystem : public System {
    public:
        UISystem() {
            RequiredComponent<ClickableComponent>();
            RequiredComponent<TransformComponent>();
            RequiredComponent<TextComponent>();
        }

        void SubscribeToClickEvent(std::unique_ptr<EventManager>& eventManager) {
            eventManager->SuscribersToEvent<ClickEvent, UISystem>(this
            ,&UISystem::OnClickEvent);
        }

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