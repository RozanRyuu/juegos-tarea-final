#ifndef COLLISIONEVENT_HPP
#define COLLISIONEVENT_HPP

#include "../EventManager/Event.hpp"
#include "../ECS/ECS.hpp"

/**
* @brief Clase de evento especifico para las colisiones, este contiene la 
* informacion correcpondiente al evento particular
* @details hereda de Event
* @see Event
*/
class CollisionEvent : public Event {
    private:
    public:

        Entity a;
        Entity b;

        /**
        * @brief Constructor de la clase
        * @param Entity a, 
        * @param Entity b
        */
        CollisionEvent(Entity a, Entity b) : a(a), b(b) {};

};

#endif  //  COLLISIONEVENT_HPP