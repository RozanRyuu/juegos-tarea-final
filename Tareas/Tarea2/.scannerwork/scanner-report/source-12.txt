#ifndef TRANSFORMCOMPONENT_HPP
#define TRANSFORMCOMPONENT_HPP

#include <glm/glm.hpp>

/**
* @brief estructura que contiene los componentes para el manejo de las posiciones
* de todas las entidades del motor
*/
struct TransformComponent {

    glm::vec2 position;
    glm::vec2 scale;
    glm::vec2 previousPosition;
    double rotation;

    /**
    * @brief Constructor de la clase
    * @param glm::vec2 position = glm::vec2(0.0, 0.0)
    * @param glm::vec2 scale = glm::vec2(1.0, 1.0)
    * @param double rotation = 0.0
    */
    TransformComponent(glm::vec2 position = glm::vec2(0.0, 0.0)
        ,glm::vec2 scale = glm::vec2(1.0, 1.0), double rotation = 0.0) {
        this->position = position;
        this->scale= scale;
        this->previousPosition = position;
        this->rotation = rotation;
    }
};


#endif  //  TRANSFORMCOMPONENT_HPP