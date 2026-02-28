#ifndef BOXCOLLISIONSYSTEM_HPP
#define BOXCOLLISIONSYSTEM_HPP

#include <iostream>

#include "../ECS/ECS.hpp"
#include "../Components/BoxColliderComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../Components/ScriptComponent.hpp"

/**
* @brief Sistema encargado de manejar las collisiones del componente
* @details Hereda publicamente de System
* @see System
*/
class BoxColliderSystem : public System {
    private:

        /**
        * @brief funcion encargadad de carcular las colisiones
        * @param float aX, posicion x de la entidad a
        * @param float aY, posicion y de la entidad a
        * @param float aW, ancho de la entidad a
        * @param float aH, alto de la entidad a
        * @param float bX, posicion x de la entidad b
        * @param float bY, posicion y de la entidad b
        * @param float bW, ancho de la entidad b
        * @param float bH, alto de la entidad b
        * @return bool, valor de falso o verdadero
        */
        bool CheckAABBCollision(float aX, float aY, float aW, float aH, 
            float bX, float bY, float bW, float bH) {
            return(
                aX < bX + bW && aX + aW > bX &&
                aY < bY + bH && aY + aH > bY
            );
        }

    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el systema
        */
        BoxColliderSystem() {
            RequiredComponent<BoxColliderComponent>();
            RequiredComponent<TransformComponent>();
        };

        /**
        * @brief Fucnion encargada de las animaciones de los sprites
        * @param sol::state& lua
        */
        void Update(sol::state& lua) {
            auto entities = GetSystemEntities();
            for (auto i = entities.begin() ; i != entities.end() ; i++) {
                Entity a = *i;
                const auto& aCollider = a.GetComponent<BoxColliderComponent>();
                const auto& aTransform = a.GetComponent<TransformComponent>();

                for (auto j = i ; j != entities.end() ; j++) {
                    Entity b = *j;
                    if (a == b) {
                        continue;
                    }
                    const auto& bCollider = b.GetComponent<BoxColliderComponent>();
                    const auto& bTransform = b.GetComponent<TransformComponent>();

                    bool collision = CheckAABBCollision(
                        aTransform.position.x,
                        aTransform.position.y,
                        static_cast<float>(aCollider.width),
                        static_cast<float>(aCollider.height),
                        bTransform.position.x,
                        bTransform.position.y,
                        static_cast<float>(bCollider.width),
                        static_cast<float>(bCollider.height)
                    );

                    if (collision) {
                        if (a.HasComponent<ScriptComponent>()) {
                            const auto& script = a.GetComponent<ScriptComponent>();
                            if (script.onCollision != sol::nil) {
                                lua["this"] = a;
                                script.onCollision(b);
                            }
                        }
                        if (b.HasComponent<ScriptComponent>()) {
                            const auto& script = b.GetComponent<ScriptComponent>();
                            if (script.onCollision != sol::nil) {
                                lua["this"] = b;
                                script.onCollision(a);
                            }
                        }
                    }
                }
            }
        };
};

#endif  //  BOXCOLLISIONSYSTEM_HPP