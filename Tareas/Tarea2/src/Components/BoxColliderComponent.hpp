#ifndef BOXCOLLIDERCOMPONENT_HPP
#define BOXCOLLIDERCOMPONENT_HPP

#include <glm/glm.hpp>

/**
* @brief estructura que contiene los componentes para el boxcollider
*/
struct BoxColliderComponent {
    int width;
    int height;
    glm::vec2 offset;

    /**
    * @brief Constructor de la clase
    * @param int width = 0, 
    * @param int height = 0
    * @param glm::vec2 offset = glm::vec2(0)
    */
    BoxColliderComponent(int width = 0, int height = 0,
        glm::vec2 offset = glm::vec2(0) ) {
        this->width = width;
        this->height = height;
        this->offset = offset;
    }
};



#endif  //  BOXCOLLIDERCOMPONENT_HPP