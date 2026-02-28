#ifndef POWERUPSYSTEM_HPP
#define POWERUPSYSTEM_HPP

#include <iostream>

#include "../ECS/ECS.hpp"

#include "../EventManager/EventManager.hpp"
#include "../Events/CollisionEvent.hpp"

#include "../Components/CircleColliderComponent.hpp"
#include "../Components/TagComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../Components/ShootingComponent.hpp"

/**
* @brief Sistema encargado manejar los power ups del juego
* @details Hereda publicamente de System
* @see System
*/
class PowerUpSystem : public System {

    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        PowerUpSystem() {
            RequiredComponent<CircleColliderComponent>();
            RequiredComponent<TagComponent>();
            RequiredComponent<TransformComponent>();
        };
        
        /**
        * @brief funcion encargadad de suscribirse al evento de colision
        * @param std::unique_ptr<EventManager>& eventManager, sirve para suscri-
        * birse al evento
        */
        void SubscribeToCollisionEvent(std::unique_ptr<EventManager>& 
            eventManager) {
            eventManager->SuscribersToEvent<CollisionEvent, PowerUpSystem>
                (this, &PowerUpSystem::OnCollision);
        };

        /**
        * @brief funcion encargadad de resolver los power ups
        * @param CollisionEvent& e, trae los datos del evento
        */
        void OnCollision(CollisionEvent& e){
            if ((e.a.GetComponent<TagComponent>().tag == "PowerUp" &&
                e.b.GetComponent<TagComponent>().tag == "player") || 
                (e.b.GetComponent<TagComponent>().tag == "PowerUp" &&
                e.a.GetComponent<TagComponent>().tag == "player")) {
                if (e.a.GetComponent<TagComponent>().tag == "PowerUp")
                {
                    auto& component = e.b.GetComponent<ShootingComponent>();
                    component.cooldown = 
                        e.a.GetComponent<ShootingComponent>().cooldown;
                        e.a.Kill();
                } else {
                    auto& component = e.a.GetComponent<ShootingComponent>();
                    component.cooldown = 
                        e.b.GetComponent<ShootingComponent>().cooldown;
                        e.b.Kill();
                }
                
            }
        }
};

#endif  //  POWERUPSYSTEM_HPP