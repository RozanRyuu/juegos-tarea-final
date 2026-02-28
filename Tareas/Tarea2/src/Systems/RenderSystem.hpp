#ifndef RENDERSYSTEM_HPP
#define RENDERSYSTEM_HPP

#include <SDL2/SDL.h>

#include "../ECS/ECS.hpp"
#include "../Components/SpriteComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../AssetManager/AssetManager.hpp"

/**
* @brief Sistema encargado renderizar el juego
* @details Hereda publicamente de System
* @see System
*/
class RenderSystem : public System {
    private:
        
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        RenderSystem() {
            RequiredComponent<SpriteComponent>();
            RequiredComponent<TransformComponent>();
        };
        /**
        * @brief Destructor de la clase
        */
        ~RenderSystem(){};

        /**
        * @brief funcion encargada de renderizar los elementos
        * @param SDL_Renderer* renderer, 
        * @param SDL_Rect& camera,
        * @param const std::unique_ptr<AssetManager>& assetManager
        */
        void Update(SDL_Renderer* renderer, SDL_Rect& camera,
            const std::unique_ptr<AssetManager>& assetManager) {
            for (auto entity : GetSystemEntities()) {
                const auto sprite = entity.GetComponent<SpriteComponent>();
                const auto transform 
                    = entity.GetComponent<TransformComponent>();

                SDL_Rect srcRect = sprite.srcRect;
                SDL_Rect dstRect = {
                    static_cast<int>(transform.position.x - camera.x),
                    static_cast<int>(transform.position.y - camera.y),
                    static_cast<int>(sprite.width * transform.scale.x),
                    static_cast<int>(sprite.heigth * transform.scale.y)
                };
                SDL_RenderCopyEx(
                    renderer,
                    assetManager->GetTexture(sprite.textureId),
                    &srcRect,
                    &dstRect,
                    transform.rotation,
                    NULL,
                    SDL_FLIP_NONE
                );
            }
        };
};

#endif  //  RENDERSYSTEM_HPP