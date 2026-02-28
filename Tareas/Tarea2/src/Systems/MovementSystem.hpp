#ifndef MOVEMENTSYSTEM_HPP
#define MOVEMENTSYSTEM_HPP

#include "../ECS/ECS.hpp"
#include "../Components/RigidBodyComponent.hpp"
#include "../Components/TrasnformComponent.hpp"

/**
* @brief Sistema encargado manejar el movimiento del jugador
* @details Hereda publicamente de System
* @see System
*/
class MovementSystem : public System {
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        MovementSystem(){
            RequiredComponent<RigidBodyComponent>();
            RequiredComponent<TransformComponent>();
        };

        /**
        * @brief funcion encargada de modificar las posiciones para generar el 
        * movimiento 
        * @param double dt
        */
        void Update(double dt) {
            for(auto entity : GetSystemEntities()) {
                const auto& rigidBody = entity.GetComponent<RigidBodyComponent>();
                auto& transform = entity.GetComponent<TransformComponent>();

                transform.previousPosition = transform.position;

                transform.position.x += rigidBody.velocity.x * dt;
                transform.position.y += rigidBody.velocity.y * dt;
            }
        }
};

#endif  //  MOVEMENTSYSTEM_HPP