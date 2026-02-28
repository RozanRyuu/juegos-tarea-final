#include "Entity.h"

#include <iostream>

Entity::Entity(){
    std::cout << "construyendo entidad" << std::endl;
}

Entity::~Entity(){
    SDL_DestroyTexture(this->imgTexture);
    SDL_DestroyTexture(this->txtTexture);
    std::cout << "destruyendo entidad" << std::endl;
}