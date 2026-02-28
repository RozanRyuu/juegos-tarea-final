#ifndef _ATTACK_EVENT_HPP_
#define _ATTACK_EVENT_HPP_

#include <ECS.hpp>
#include <Event.hpp>
#include <EventManager.hpp>

#include <RigidBodyComponent.hpp>

class AttackEvent : public Event {
	public:
	static const int CENTER = 0;
	static const int LEFT = 1;
	static const int RIGHT = 2;

	int x, y;
	double shotSpeed = 10.0;
	double jumpSpeed = 0.0;
	int player = 0;
	int direction = 0;
	// No entendí por qué se queja si se usa una referencia. Entonces le puse un puntero.
	RigidBodyComponent* rigidBody;

	AttackEvent(int x, int y, double speed, int player, int direction,
		RigidBodyComponent& rb) {

		this->x = x;
		this->y = y;
		// TODO(tal vez): separar los argumentos de las velocidades
		this->shotSpeed = speed <= 0.0 ? -speed : speed;
		this->jumpSpeed = speed <= 0.0 ? -speed : speed;
		this->player = player;
		this->direction = direction;
		this->rigidBody = &rb;
	}
};

#endif // _ATTACK_EVENT_HPP_