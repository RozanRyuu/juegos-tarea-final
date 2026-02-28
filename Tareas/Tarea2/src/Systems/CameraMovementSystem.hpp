#ifndef CAMERAMOVEMENTSYSTEM_HPP
#define CAMERAMOVEMENTSYSTEM_HPP

#include <SDL2/SDL.h>

#include "../Components/CameraFollowComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../ECS/ECS.hpp"
#include "../Game/Game.hpp"

/**
* @brief Sistema encargado de manejar el movimiento de la camara 
* @details Hereda publicamente de System
* @see System
*/
class CameraMovementSystem : public System {
    
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el systema
        */
        CameraMovementSystem() {
            RequiredComponent<CameraFollowComponent>();
            RequiredComponent<TransformComponent>();
        }

        /**
        * @brief Fucnion encargada de movimiento de la camara
        * @param SDL_Rect& camera, consigue las posiciones de la camara
        */
        void Update(SDL_Rect& camera) {
            for (auto entity : GetSystemEntities()) {
                const auto& transform = 
                    entity.GetComponent<TransformComponent>();
                if (transform.position.x + (camera.w/2) < static_cast<float>
                    (Game::GetInstance().mapWidth)) {
                    camera.x = static_cast<int>(transform.position.x) - 
                        (camera.w / 2);
                }
                if (transform.position.y + (camera.h/2) < static_cast<float>
                    (Game::GetInstance().mapHeigth)) {
                    camera.y = static_cast<int>(transform.position.y) - 
                        (camera.h / 2);
                }
                camera.x = camera.x < 0 ? 0 : camera.x; 
                camera.y = camera.y < 0 ? 0 : camera.y;
            }
        }
};


#endif  //  CAMERAMOVEMENTSYSTEM_HPP