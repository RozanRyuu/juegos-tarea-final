#ifndef ANIMATIONSYSTEM_HPP
#define ANIMATIONSYSTEM_HPP

#include <SDL2/SDL.h>

#include "../Components/AnimationComponent.hpp"
#include "../Components/SpriteComponent.hpp"
#include "../ECS/ECS.hpp"

/**
* @brief Sistema encargado de manejar las animaciones de los sprites
* @details Hereda publicamente de System
* @see System
*/
class AnimationSystem : public System {
    public:
        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el systema
        */
        AnimationSystem() {
            RequiredComponent<AnimationComponent>();
            RequiredComponent<SpriteComponent>();
        };

        /**
        * @brief Fucnion encargada de las animaciones de los sprites
        */
        void Update() {
            for (auto entity : GetSystemEntities()) {
                auto& animation = entity.GetComponent<AnimationComponent>();
                auto& sprite = entity.GetComponent<SpriteComponent>();

                animation.currentFrame = ((SDL_GetTicks()- animation.startTime) 
                    * animation.frameSpeedRate / 1000) % animation.numFrames;

                sprite.srcRect.x = animation.currentFrame * sprite.width;
            }
        };
};

#endif  //  ANIMATIONSYSTEM_HPP