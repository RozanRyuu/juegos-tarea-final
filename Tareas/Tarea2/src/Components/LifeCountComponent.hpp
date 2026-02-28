#ifndef LIFECOMPONENT_HPP
#define LIFECOMPONENT_HPP

/**
* @brief estructura que contiene los componentes para el conteo de las vidas de 
* las entidades que las utilizan
*/
struct LifeCountComponent {

    int lifeCount;
    
    /**
    * @brief Constructor de la clase
    * @param int lifeCount = 3
    */
    LifeCountComponent(int lifeCount = 3) {
        this->lifeCount = lifeCount;
    }
};

#endif  //  LIFECOMPONENT_HPP