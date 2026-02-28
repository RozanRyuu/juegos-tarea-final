#ifndef SPRITECOMPONENT_HPP
#define SPRITECOMPONENT_HPP

#include <SDL2/SDL.h>

#include <string>

struct SpriteComponent {
    std::string textureId;
    int width;
    int heigth;
    SDL_Rect srcRect;
    bool flip = false;

    SpriteComponent(const std::string& textureId = "none", int width = 0
        , int heigth = 0, int srcRectX = 0, int srcRectY = 0) {
        this->textureId = textureId;
        this->width = width;
        this->heigth = heigth;
        this->srcRect = {srcRectX, srcRectY, width, heigth};
    }
};

#endif  //  SPRITECOMPONENT_HPP