#ifndef SPRITECOMPONENT_HPP
#define SPRITECOMPONENT_HPP

#include <SDL2/SDL.h>

#include <string>

/**
* @brief estructura que contiene los componentes para el manejo de los sprites
*/
struct SpriteComponent {

    std::string textureId;
    int width;
    int heigth;
    SDL_Rect srcRect;

    /**
    * @brief Constructor de la clase
    * @param const std::string& textureId = "none", 
    * @param int width = 0
    * @param int heigth = 0, 
    * @param int srcRectX = 0, 
    * @param int srcRectY = 0
    */
    SpriteComponent(const std::string& textureId = "none", int width = 0
        , int heigth = 0, int srcRectX = 0, int srcRectY = 0) {
        this->textureId = textureId;
        this->width = width;
        this->heigth = heigth;
        this->srcRect = {srcRectX, srcRectY, width, heigth};
    }
};

#endif  //  SPRITECOMPONENT_HPP