#ifndef CIRCLECOLLIDERCOMPONENT_HPP
#define CIRCLECOLLIDERCOMPONENT_HPP

struct CircleColliderComponent {

    int radius;
    int width;
    int heigth;

    CircleColliderComponent(int radius = 0, int width = 0, int heigth = 0) {
        this->radius = radius;
        this->width = width;
        this->heigth = heigth;
    }
};

#endif  //  CIRCLECOLLIDERCOMPONENT_HPP