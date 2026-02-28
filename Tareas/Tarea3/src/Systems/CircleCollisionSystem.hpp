#ifndef CIRCLECOLLISIONSYSTEM_HPP
#define CIRCLECOLLISIONSYSTEM_HPP

#include "../Components/CircleColliderComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../ECS/ECS.hpp"
#include "../EventManager/EventManager.hpp"
#include "../Events/CollisionEvent.hpp"

#include <iostream>
#include <memory>

class CircleCollisionSystem : public System {
   
    public:
        CircleCollisionSystem() {
            RequiredComponent<CircleColliderComponent>();
            RequiredComponent<TransformComponent>();
        }
        
        void Update(std::unique_ptr<EventManager>& eventManager) {
            auto entities = GetSystemEntities();
            for (auto i = entities.begin() ; i != entities.end() ; i++) {
                Entity a = *i;
                auto aCollider = a.GetComponent<CircleColliderComponent>();
                auto aTransform = a.GetComponent<TransformComponent>();

                for (auto j = i ; j != entities.end() ; j++) {
                    Entity b = *j;
                    if (a == b) {
                        continue;
                    }
                    auto bCollider = b.GetComponent<CircleColliderComponent>();
                    auto bTransform = b.GetComponent<TransformComponent>();

                    glm::vec2 aCenterPos = glm::vec2(
                        aTransform.position.x - (aCollider.width/2) *
                            aTransform.scale.x,
                        aTransform.position.y - (aCollider.heigth/2) *
                            aTransform.scale.y
                    );

                    glm::vec2 bCenterPos = glm::vec2(
                        bTransform.position.x - (bCollider.width/2) *
                            bTransform.scale.x,
                        bTransform.position.y - (bCollider.heigth/2) *
                            bTransform.scale.y
                    );
                    
                    int aRadius = aCollider.radius  * aTransform.scale.x;
                    int bRadius = bCollider.radius  * bTransform.scale.x;

                    bool collision = CheckCircularCollision(aRadius, bRadius,
                        aCenterPos, bCenterPos);
                    if (collision){
                            eventManager->EmitEvent<CollisionEvent>(a, b);
                    }
                }
            }
            
        }

        bool CheckCircularCollision(int aRadius, int bRadius, glm::vec2 aPos,
            glm::vec2 bPos) {
            glm::vec2 dif = aPos - bPos;
            double length = glm::sqrt((dif.x * dif.x) + (dif.y * dif.y));
            return (aRadius + bRadius) >= length;

        };
};

#endif  //  CIRCLECOLLISIONSYSTEM_HPP