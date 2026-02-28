#ifndef RIGIDBOYCOMPONENT_HPP
#define RIGIDBOYCOMPONENT_HPP

#include <glm/glm.hpp>

/**
* @brief estructura que contiene los componentes para manejo de las velocidades
* de las entidades que lo posean
*/
struct RigidBodyComponent {

    glm::vec2 velocity;

    /**
    * @brief Constructor de la clase
    * @param glm::vec2 velocity = glm::vec2(0.0)
    */
    RigidBodyComponent(glm::vec2 velocity = glm::vec2(0.0)) {
        this->velocity = velocity;
    };
};

#endif  //  RIGIDBOYCOMPONENT_HPP