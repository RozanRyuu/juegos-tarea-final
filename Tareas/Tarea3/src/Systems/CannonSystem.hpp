#ifndef CANNONSYSTEM_HPP
#define CANNONSYSTEM_HPP

#include <glm/glm.hpp>
#include <random>
#include <chrono>
#include <iostream>
#include "../ECS/ECS.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../Components/SpriteComponent.hpp"
#include "../Components/RigidBodyComponent.hpp"
#include "../Components/TagComponent.hpp"
#include "../Components/BoxColliderComponent.hpp"
#include "../Components/AnimationComponent.hpp"
#include "../Components/ScriptComponent.hpp"

class CannonSystem : public System {
public:
    CannonSystem() {
        RequiredComponent<RigidBodyComponent>();
        RequiredComponent<TagComponent>();
    }

    void Update() {
        auto entities = GetSystemEntities();
        auto currentTime = std::chrono::steady_clock::now();

        for (auto& cannon : entities) {
            const auto& tag = cannon.GetComponent<TagComponent>().tag;

            if (tag == "cannon") {
                if (lastShotTime.time_since_epoch().count() == 0) {
                    lastShotTime = currentTime;
                }

                auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                    currentTime - lastShotTime).count();
                if (elapsed >= 5) {
                    bool hasPowerUps = CheckForPowerUps(entities);

                    if (hasPowerUps) {
                        FireBullet(cannon);
                    } else {
                        Fire(cannon);
                    }

                    lastShotTime = currentTime;
                }
            }
        }
    }

private:
    std::chrono::steady_clock::time_point lastShotTime;

    bool CheckForPowerUps(const std::vector<Entity>& entities) {
        for (const auto& entity : entities) {
            const auto& tag = entity.GetComponent<TagComponent>().tag;
            if (tag == "powerupAttack" || tag == "powerupJump") {
                return true;
            }
        }
        return false;
    }

    void Fire(Entity& cannon) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<> dis(0, 2);

        int choice = dis(gen);
        if (choice == 0) {
            FireBullet(cannon);
        } else {
            FirePowerUp(cannon, choice);
        }
    }

    void FireBullet(Entity& cannon) {
        auto& lua = Game::GetInstance().lua;
        const auto& transform = cannon.GetComponent<TransformComponent>();
        Entity bullet = cannon.registry->CreateEntity();

        bullet.AddComponent<AnimationComponent>(4, 10, true);
        bullet.AddComponent<BoxColliderComponent>(16, 16, glm::vec2(0, 0));
        bullet.AddComponent<RigidBodyComponent>(false, false, 1.0f);
        bullet.AddComponent<SpriteComponent>("Bullet_hazard", 16, 16, 0, 0);
        bullet.AddComponent<TagComponent>("Bullet");
        bullet.AddComponent<TransformComponent>(
            glm::vec2(transform.position.x, transform.position.y + 32),
            glm::vec2(1.0, 1.0),
            0
        );
        bullet.GetComponent<RigidBodyComponent>().velocity = glm::vec2(0.0f, 385);
        lua["on_collision"] = sol::nil;
        lua["on_click"] = sol::nil;
        lua["update"] = sol::nil;

        std::string scriptPath = "./assets/scripts/bullet.lua";
        lua.script_file(scriptPath);
        sol::optional<sol::function> hasOnCollision = lua["on_collision"];
        sol::function onCollision = sol::nil;

        if (hasOnCollision != sol::nullopt) {
            onCollision = lua["on_collision"];
        }
        sol::optional<sol::function> hasOnClick = lua["on_click"];
        sol::function onClick = sol::nil;
        if (hasOnClick != sol::nullopt) {
            onClick = lua["on_click"];
        }
        sol::optional<sol::function> hasUpdate = lua["update"];
        sol::function update = sol::nil;
        if (hasUpdate != sol::nullopt) {
            update = lua["update"];
        }

        bullet.AddComponent<ScriptComponent>(onCollision, update, onClick);
    }

    void FirePowerUp(Entity& cannon, int choice) {
        const auto& transform = cannon.GetComponent<TransformComponent>();
        Entity powerUp = cannon.registry->CreateEntity();

        powerUp.AddComponent<BoxColliderComponent>(32, 32, glm::vec2(0, 0));
        powerUp.AddComponent<RigidBodyComponent>(true, true, 7);

        if (choice == 1) {
            powerUp.AddComponent<SpriteComponent>("powerups", 16, 16, 32, 48);
            powerUp.AddComponent<TagComponent>("powerupAttack");
        } else if (choice == 2) { 
            powerUp.AddComponent<SpriteComponent>("powerups", 16, 16, 0, 128);
            powerUp.AddComponent<TagComponent>("powerupJump");
        }

        powerUp.AddComponent<TransformComponent>(
            glm::vec2(transform.position.x, transform.position.y + 32),
            glm::vec2(2.0, 2.0),
            0
        );
    }
};

#endif
