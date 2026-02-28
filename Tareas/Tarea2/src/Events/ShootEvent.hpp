#ifndef SHOOTEVENT_HPP
#define SHOOTEVENT_HPP

#include "../ECS/ECS.hpp"
#include "../EventManager/Event.hpp"

/**
* @brief Clase de evento especifico para los disparos, este contiene la 
* informacion correcpondiente al evento particularEntity a, 
        * @param Entity b
* @details hereda de Event
* @see Event
*/
class ShootEvent : public Event {
    public:
        int buttonCode;

        /**
        * @brief Constructor de la clase
        * @param int buttonCode = 0
        */
        ShootEvent(int buttonCode = 0) {
            this->buttonCode = buttonCode;
        }
};

#endif  //  SHOOTEVENT_HPP