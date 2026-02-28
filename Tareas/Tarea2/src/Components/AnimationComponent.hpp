#ifndef ANIMATIONCOMPONENT_HPP
#define ANIMATIONCOMPONENT_HPP

#include <SDL2/SDL.h>

/**
* @brief estructura que contiene los componentes de la animacion
*/
struct AnimationComponent {
    int numFrames;
    int currentFrame;
    int frameSpeedRate;
    bool isLoop;
    int startTime;

    /**
    * @brief Constructor de la clase
    * @param int numFrames = 1, 
    * @param int frameSpeedRate = 1,
    * @param bool isLoop = true
    */
    AnimationComponent(int numFrames = 1, int frameSpeedRate = 1
        , bool isLoop = true) {
        this->numFrames = numFrames;
        this->frameSpeedRate = frameSpeedRate;
        this->currentFrame = 1;
        this->isLoop = isLoop;
        this->startTime = SDL_GetTicks();
    }
};

#endif  //  ANIMATIONCOMPONENT_HPP