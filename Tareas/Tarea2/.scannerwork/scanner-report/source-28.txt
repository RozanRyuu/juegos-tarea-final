#ifndef CIRCLECOLLISIONSYSTEM_HPP
#define CIRCLECOLLISIONSYSTEM_HPP

#include "../Components/CircleColliderComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../ECS/ECS.hpp"
#include "../EventManager/EventManager.hpp"
#include "../Events/CollisionEvent.hpp"

#include <iostream>
#include <memory>

/**
* @brief Sistema encargado de manejar las colisiones circulares de las entidades
* @details Hereda publicamente de System
* @see System
*/
class CircleCollisionSystem : public System {
   
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        CircleCollisionSystem() {
            RequiredComponent<CircleColliderComponent>();
            RequiredComponent<TransformComponent>();
        }
        

        /**
        * @brief Fucnion encargada de emitir evetos de colisiones
        * @param std::unique_ptr<EventManager>& eventManager, permite emitir 
        * eventos 
        */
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

        /**
        * @brief funcion encargadad de carcular las colisiones circulares
        * @param int aRadius, radio de la entidad a
        * @param int bRadius, radio de la entidad b
        * @param glm::vec2 aPos, posicion de la entidad a
        * @param glm::vec2 bPos, posicion de la entidad b
        * @return bool, valor de falso o verdadero
        */
        bool CheckCircularCollision(int aRadius, int bRadius, glm::vec2 aPos,
            glm::vec2 bPos) {
            glm::vec2 dif = aPos - bPos;
            double length = glm::sqrt((dif.x * dif.x) + (dif.y * dif.y));
            return (aRadius + bRadius) >= length;

        };
};

#endif  //  CIRCLECOLLISIONSYSTEM_HPP