#ifndef _LANDING_EVENT_HPP_
#define _LANDING_EVENT_HPP_

#include <ECS.hpp>
#include <Event.hpp>
#include <EventManager.hpp>

class LandingEvent : public Event {
	public:
	int player = 0;
	RigidBodyComponent* rigidBody;

	LandingEvent(int player, RigidBodyComponent& rb) {
		this->player = player;
		this->rigidBody = &rb;
	}
};

#endif // _LANDING_EVENT_HPP_