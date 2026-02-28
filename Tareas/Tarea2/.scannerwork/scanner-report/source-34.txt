#ifndef SHOOTSYSTEM_HPP
#define SHOOTSYSTEM_HPP

#include <SDL2/SDL.h>

#include <memory>
#include <iostream>
#include <string>
#include <chrono>
#include <glm/glm.hpp>

#include "../Events/ShootEvent.hpp"
#include "../ECS/ECS.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../Components/SpriteComponent.hpp"
#include "../Components/RigidBodyComponent.hpp"
#include "../Components/TagComponent.hpp"
#include "../Components/ShootingComponent.hpp"
#include "../EventManager/EventManager.hpp"
#include "../Components/LifeTimeComponent.hpp"
#include "../Components/AnimationComponent.hpp"


/**
* @brief Sistema encargado manejar las balas del jugador
* @details Hereda publicamente de System
* @see System
*/
class ShootSystem : public System {

    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        ShootSystem() {
            RequiredComponent<ShootingComponent>();
            RequiredComponent<TransformComponent>();
            RequiredComponent<TagComponent>();
        }

        /**
        * @brief funcion encargadad de suscribirse al evento de key
        * @param std::unique_ptr<EventManager>& eventManager, sirve para suscri
        * birse al evento
        */
        void SubscribeToKeyEvent(std::unique_ptr<EventManager>& eventManager) {
            eventManager->SuscribersToEvent<ShootEvent, ShootSystem>
                (this, &ShootSystem::OnKeyEvent);
        }

        /**
        * @brief funcion encargadad de resolver los eventos de key
        * @param CollisionEvent& e, trae los datos del evento
        */
        void OnKeyEvent(ShootEvent& e) {
            (void)e;

            auto currentTime = std::chrono::steady_clock::now();

            for (auto entity : GetSystemEntities()) {
                if (entity.GetComponent<TagComponent>().tag == "player") {
                    auto& shootingComponent = 
                        entity.GetComponent<ShootingComponent>();
                    float timeSinceLastShoot = std::chrono::duration<float>
                        (currentTime - shootingComponent.lastShootTime).count();
                    if (timeSinceLastShoot < shootingComponent.cooldown) {
                        continue;
                    }
                    shootingComponent.lastShootTime = currentTime;
                    const auto& transform = 
                        entity.GetComponent<TransformComponent>();
                    Entity bullet = entity.registry->CreateEntity();
                    bullet.AddComponent<TransformComponent>(
                        glm::vec2(transform.position.x, transform.position.y 
                            - 35),
                        glm::vec2(1.0, 1.0),
                        0.0
                    );
                    bullet.AddComponent<RigidBodyComponent>(
                        glm::vec2(0, -400)
                    );
                    bullet.AddComponent<SpriteComponent>(
                        "Bullet",
                        16,
                        16,
                        0,
                        0
                    );
                    bullet.AddComponent<CircleColliderComponent>(
                        6,
                        16, 16
                    );
                    bullet.AddComponent<TagComponent>("Bullet");
                    bullet.AddComponent<LifeTimeComponent>
                        (shootingComponent.bulletLifeTime);
                }
            }
        }
};

#endif  // SHOOTSYSTEM_HPP
