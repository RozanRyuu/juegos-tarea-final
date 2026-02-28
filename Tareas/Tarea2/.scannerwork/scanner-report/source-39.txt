#ifndef RENDERTEXTSYSTEM_HPP
#define RENDERTEXTSYSTEM_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include <memory>

#include "../Components/TextComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../ECS/ECS.hpp"

/**
* @brief Sistema encargado renderizar el texto del juego 
* @details Hereda publicamente de System
* @see System
*/
class RenderTextSystem : public System {
    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        RenderTextSystem() {
            RequiredComponent<TransformComponent>();
            RequiredComponent<TextComponent>();
        }

        /**
        * @brief funcion encargada de renderizar los elementos de texto
        * @param SDL_Renderer* renderer, 
        * @param const std::unique_ptr<AssetManager>& assetManager
        */
        void Update(SDL_Renderer* renderer, const std::unique_ptr<AssetManager>& 
            assetManager ) {
            for (auto entity : GetSystemEntities()) {
                auto& text = entity.GetComponent<TextComponent>();
                auto& transfom = entity.GetComponent<TransformComponent>();
                
                SDL_Surface* surface = TTF_RenderText_Blended(
                    assetManager->GetFont(text.fontId), text.text.c_str(),
                        text.color);
                text.width = surface->w;
                text.height = surface->h;
                SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer
                    , surface);
                SDL_FreeSurface(surface);

                SDL_Rect dstRect = {
                    static_cast<int> (transfom.position.x),
                    static_cast<int> (transfom.position.y),
                    text.width * static_cast<int> (transfom.scale.x),
                    text.height * static_cast<int> (transfom.scale.y)
                };
                SDL_RenderCopy(renderer, texture, NULL, &dstRect);
                SDL_DestroyTexture(texture);
            }
        }
};

#endif  //  RENDERTEXTSYSTEM_HPP