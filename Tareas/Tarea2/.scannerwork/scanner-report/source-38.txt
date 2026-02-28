#ifndef LIFETIMESYSTEM_HPP
#define LIFETIMESYSTEM_HPP

#include "../ECS/ECS.hpp"
#include "../Components/LifeTimeComponent.hpp"

/**
* @brief Sistema encargado de manejar los tiempos de vida de las entidades
* @details Hereda publicamente de System
* @see System
*/
class LifeTimeSystem : public System {
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        LifeTimeSystem() {
            RequiredComponent<LifeTimeComponent>();
        }

        /**
        * @brief funcion encargada de eliminar las entidades con sus tiempos
        * @param double dt
        */
        void Update(double dt) {
            for (auto entity : GetSystemEntities()) {
                auto& lifeTime = entity.GetComponent<LifeTimeComponent>();
                lifeTime.timeRemaining -= dt;
                if (lifeTime.timeRemaining <= 0) {
                    entity.Kill();
                }
            }
        }
};

#endif  //  LIFETIMESYSTEM_HPP