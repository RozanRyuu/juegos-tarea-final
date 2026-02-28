#ifndef CIRCLECOLLIDERCOMPONENT_HPP
#define CIRCLECOLLIDERCOMPONENT_HPP

/**
* @brief estructura que contiene los componentes para las colisiones circulares
*/
struct CircleColliderComponent {

    int radius;
    int width;
    int heigth;

    /**
    * @brief Constructor de la clase
    * @param int radius = 0, 
    * @param int width = 0, 
    * @param int heigth = 0
    */
    CircleColliderComponent(int radius = 0, int width = 0, int heigth = 0) {
        this->radius = radius;
        this->width = width;
        this->heigth = heigth;
    }
};

#endif  //  CIRCLECOLLIDERCOMPONENT_HPP