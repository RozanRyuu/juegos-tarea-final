#ifndef SHOOTINGCOMPONENT_HPP
#define SHOOTINGCOMPONENT_HPP

#include <chrono>

/**
* @brief estructura que contiene los componentes para el manejo de los disparos
* de las entidades que lo poseen
*/
struct ShootingComponent {

    float cooldown;
    std::chrono::time_point<std::chrono::steady_clock> lastShootTime;
    float bulletLifeTime;

    /**
    * @brief Constructor de la clase
    * @param float cooldown = 0.5f
    * @param float bulletLifeTime = 2.0f
    */
    ShootingComponent(float cooldown = 0.5f, float bulletLifeTime = 2.0f) {
        this->lastShootTime = std::chrono::steady_clock::now();
        this->cooldown = cooldown;
        this->bulletLifeTime = bulletLifeTime;
    }
};

#endif  // SHOOTINGCOMPONENT_HPP
