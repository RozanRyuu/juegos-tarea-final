#ifndef SCORESYSTEM_HPP
#define SCORESYSTEM_HPP

#include <iostream>

#include "../ECS/ECS.hpp"

#include "../EventManager/EventManager.hpp"
#include "../Events/CollisionEvent.hpp"

#include "../Components/ScoreComponent.hpp"
#include "../Components/TextComponent.hpp"
#include "../Components/TrasnformComponent.hpp"

/**
* @brief Sistema encargado de manejar el score 
* @details Hereda publicamente de System
* @see System
*/
class ScoreSystem : public System {

    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        ScoreSystem() {
            RequiredComponent<ScoreComponent>();
            RequiredComponent<TextComponent>();
            RequiredComponent<TransformComponent>();
        };
        
        /**
        * @brief funcion encargadad de suscribirse al evento de colision
        * @param std::unique_ptr<EventManager>& eventManager, sirve para suscri
        * birse al evento
        */
        void SubscribeToCollisionEvent(std::unique_ptr<EventManager>& 
            eventManager) {
            eventManager->SuscribersToEvent<CollisionEvent, ScoreSystem>
                (this, &ScoreSystem::OnCollision);
        };

        /**
        * @brief funcion encargadad de resolver las colisiones
        * @param CollisionEvent& e, trae los datos del evento
        */
        void OnCollision(CollisionEvent& e){
            for (auto& entity : GetSystemEntities()) {
                if ((e.a.GetComponent<TagComponent>().tag == "Enemy" &&
                    e.b.GetComponent<TagComponent>().tag == "Bullet") || 
                    (e.b.GetComponent<TagComponent>().tag == "Enemy" &&
                    e.a.GetComponent<TagComponent>().tag == "Bullet")) {
                    auto& textComponent = entity.GetComponent<TextComponent>();
                    std::string& text = textComponent.text;
                    
                    std::string prefix = "Score: ";
                    size_t pos = text.find(prefix);

                    if (pos != std::string::npos) {
                        std::string scoreStr = text.substr(pos + prefix.length());
                        int score = std::stoi(scoreStr);
                        score += 50;
                        text = "Score: " + std::to_string(score);
                    }
                }
            }
        };
};

#endif  //  SCORESYSTEM_HPP