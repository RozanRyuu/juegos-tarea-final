#ifndef SHOOTENEMYSYSTEM_HPP
#define SHOOTENEMYSYSTEM_HPP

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
* @brief Sistema encargado manejar las balas de los enemigos
* @details Hereda publicamente de System
* @see System
*/
class ShootEnemySystem : public System {

    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        ShootEnemySystem() {
            RequiredComponent<ShootingComponent>();
            RequiredComponent<TransformComponent>();
            RequiredComponent<TagComponent>();
        }

        /**
        * @brief funcion encargada de crear los disparos enemigos si su tiempo
        * de cooldown se termina
        */
        void Update() {
            auto entities = GetSystemEntities();
            auto currentTime = std::chrono::steady_clock::now();

            for (auto entity : entities) {
                const auto& tag = entity.GetComponent<TagComponent>().tag;

                if (tag == "Enemy") {
                    auto& shootingComponent = 
                        entity.GetComponent<ShootingComponent>();
                    float timeSinceLastShoot = std::chrono::duration<float>
                    (currentTime - shootingComponent.lastShootTime).count();
                    if (timeSinceLastShoot >= shootingComponent.cooldown) {
                        shootingComponent.lastShootTime = currentTime;

                        const auto& transform = 
                            entity.GetComponent<TransformComponent>();
                        Entity bullet = entity.registry->CreateEntity();
                        bullet.AddComponent<AnimationComponent>(
                            4,
                            10,
                            true
                        );
                        bullet.AddComponent<TransformComponent>(
                            glm::vec2(transform.position.x, transform.position.y 
                                + 30),
                            glm::vec2(1.0, 1.0),
                            0.0
                        );
                        bullet.AddComponent<RigidBodyComponent>(
                            glm::vec2(0, 400)
                        );
                        bullet.AddComponent<SpriteComponent>(
                            "Bullet_enemy",
                            16,
                            16,
                            0,
                            0
                        );
                        bullet.AddComponent<CircleColliderComponent>(
                            8,
                            16, 16
                        );
                        bullet.AddComponent<TagComponent>("Bullet_enemy");
                        bullet.AddComponent<LifeTimeComponent>
                            (shootingComponent.bulletLifeTime);
                    }
                }
            }
        }
};

#endif  // SHOOTENEMYSYSTEM_HPP
