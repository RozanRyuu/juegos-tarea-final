#ifndef _ATTACK_SYSTEM_HPP_
#define _ATTACK_SYSTEM_HPP_

#include <SDL2/SDL.h>

#include <memory>
#include <string>

#include <ECS.hpp>
#include <Game.hpp>

#include <EventManager.hpp>
#include <AttackEvent.hpp>
#include <LandingEvent.hpp>

#include <BoxColliderComponent.hpp>
#include <RigidBodyComponent.hpp>
#include <ScriptComponent.hpp>
#include <SpriteComponent.hpp>
#include <TagComponent.hpp>
#include <TrasnformComponent.hpp>

class AttackSystem : public System {
	private:
	const int JUMPLIMIT = 5;
	int startingJumps = 2;

	int PROJECTILEWIDTH = 16;
	int PROJECTILEHEIGHT = 16;
	glm::vec2 PROJECTILEOFFSET = {0.0, 0.0};
	double PROJECTILESPEED = 10.0;

	int performedJumps[4] = {0, 0, 0, 0};
	int maxJumps[4] = {2, 2, 2, 2};
	bool diagonalShot[4] = {false, false, false, false};

	public:
	AttackSystem(int maxJumps = 2);

	void SubscribeToAttackEvents(std::unique_ptr<EventManager>& eventManager);

	void OnAttackEvent(AttackEvent& attackEvent);
	void OnLandingEvent(LandingEvent& landingEvent);

	void PowerJumpLimitUp(int player);
	void PowerShotDirectionUp(int player);

	void ResetJumps(int player);
	void ResetJumpsAll();
	void ResetJumpPower(int player);
	void ResetJumpPowerAll();
	void ResetShotDirectionPower(int player);
	void ResetShotDirectionPowerAll();

	void ApplyForce(double x, double y, double speed, RigidBodyComponent& rigidBody);
	void CreateProjectile(int x, int y, double speed, int player, int direction);
	// Le ponemos al proyectil una variable para que no mate al jugador que lo lanzó??
	
};

#endif // _ATTACK_SYSTEM_HPP_