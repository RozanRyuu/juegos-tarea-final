#ifndef LIFETIMECOMPONENT_HPP
#define LIFETIMECOMPONENT_HPP

/**
* @brief estructura que contiene los componentes para el conteo del tiempo de 
* vida de las entidades
*/
struct LifeTimeComponent {

    float timeRemaining; 

    /**
    * @brief Constructor de la clase
    * @param float timeRemaining = 3.0f
    */
    LifeTimeComponent(float timeRemaining = 3.0f) {
        this->timeRemaining = timeRemaining;
    };
};

#endif  //  LIFETIMECOMPONENT_HPP