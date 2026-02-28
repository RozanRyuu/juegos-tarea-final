#include <AttackSystem.hpp>

#include <AnimationComponent.hpp>

AttackSystem::AttackSystem(int maxJumps) {
	startingJumps = maxJumps;
	for (int i = 0; i < 4; i++)	this->maxJumps[i] = maxJumps;
}

void AttackSystem::SubscribeToAttackEvents(std::unique_ptr<EventManager>& eventManager) {
	eventManager->SuscribersToEvent<AttackEvent, AttackSystem>(this, &AttackSystem::OnAttackEvent);
	eventManager->SuscribersToEvent<LandingEvent, AttackSystem>(this, &AttackSystem::OnLandingEvent);
}

void AttackSystem::OnAttackEvent(AttackEvent& attackEvent) {
	if (attackEvent.player > 4 || attackEvent.player < 0) return;
	if (performedJumps[attackEvent.player] >= maxJumps[attackEvent.player]) return;

	std::cerr << "Jugador " << attackEvent.player << " ha realizado " << performedJumps[attackEvent.player] << " saltos" << std::endl;
	++performedJumps[attackEvent.player];
	if (attackEvent.direction == AttackEvent::CENTER) {
		// El salto vertical tiene una velocidad de √2 para que sea
		// igual a la diagonal
		ApplyForce(0.0, -1, attackEvent.jumpSpeed, *attackEvent.rigidBody);
		CreateProjectile(attackEvent.x, attackEvent.y+20, attackEvent.shotSpeed, attackEvent.player, attackEvent.direction);
	} else if (attackEvent.direction == AttackEvent::LEFT) {

		ApplyForce(-0.5, -0.866, attackEvent.jumpSpeed, *attackEvent.rigidBody);
		if (diagonalShot[attackEvent.player]) {
			CreateProjectile(attackEvent.x-20, attackEvent.y+20, attackEvent.shotSpeed, attackEvent.player, attackEvent.direction);
		} // aqui este ei que es lo que hace mae no entendi??
		// lo saqe para probar donde es que aparece
		// Eso es para que solo aparezca la bala si tiene el powerup
		// de de disparo diagonal
	} else if (attackEvent.direction == AttackEvent::RIGHT) {
		ApplyForce(0.5, -0.866, attackEvent.jumpSpeed, *attackEvent.rigidBody);
		if (diagonalShot[attackEvent.player]) {
			CreateProjectile(attackEvent.x-20, attackEvent.y+20, attackEvent.shotSpeed, attackEvent.player, attackEvent.direction);
		}// aqui este ei que es lo que hace mae no entendi??
		// lo saqe para probar donde es que aparece
	}
}

void AttackSystem::OnLandingEvent(LandingEvent& landingEvent) {
	if(landingEvent.player < 4 && landingEvent.player >= 0)
		ResetJumps(landingEvent.player);
	
	landingEvent.rigidBody->velocity.x = 0;
}

void AttackSystem::ResetJumps(int player) {
	performedJumps[player] = 0;
}

void AttackSystem::ResetJumpsAll() {
	for (int i = 0; i < 4; i++)	performedJumps[i] = 0;
}

void AttackSystem::PowerJumpLimitUp(int player) {
	if (maxJumps[player] < JUMPLIMIT) ++maxJumps[player];
}

void AttackSystem::PowerShotDirectionUp(int player) {
	diagonalShot[player] = true;
}

void AttackSystem::ResetJumpPower(int player) {
	maxJumps[player] = startingJumps;
}

void AttackSystem::ResetShotDirectionPower(int player) {
	diagonalShot[player] = false;
}

void AttackSystem::ResetJumpPowerAll() {
	for (int i = 0; i < 4; i++)	maxJumps[i] = startingJumps;
}

void AttackSystem::ResetShotDirectionPowerAll() {
	for (int i = 0; i < 4; i++)	diagonalShot[i] = false;
}

void AttackSystem::ApplyForce(double x, double y, double speed, RigidBodyComponent& rigidBody) {
	rigidBody.velocity.x = x * speed;
	rigidBody.velocity.y = y * speed;
}

void AttackSystem::CreateProjectile(int x, int y, double speed, int player, int direction) {
	
	std::unique_ptr<Registry>& registry = Game::GetInstance().registry;
	auto& lua = Game::GetInstance().lua;

	Entity projectile = registry->CreateEntity();

	projectile.AddComponent<AnimationComponent>(4,10,true);

	projectile.AddComponent<BoxColliderComponent>(PROJECTILEWIDTH, PROJECTILEHEIGHT, PROJECTILEOFFSET);
	projectile.AddComponent<RigidBodyComponent>(false, false, 1.0f);
	switch (direction) {
		case AttackEvent::CENTER:
			projectile.GetComponent<RigidBodyComponent>().velocity = glm::vec2(0.0f, speed);
			break;
		case AttackEvent::LEFT:
			projectile.GetComponent<RigidBodyComponent>().velocity = glm::vec2(0.5*speed, 0.866*speed);
			break;
		case AttackEvent::RIGHT:
			projectile.GetComponent<RigidBodyComponent>().velocity = glm::vec2(-0.5*speed, 0.866*speed);
			break;
	}

	projectile.AddComponent<SpriteComponent>("Bullet_player", PROJECTILEWIDTH, PROJECTILEHEIGHT, 0, 0);
	projectile.AddComponent<TagComponent>("Bullet");
	projectile.AddComponent<TransformComponent>(glm::vec2(x, y), glm::vec2(1.0, 1.0), 0.0);

	// Script
	lua["on_collision"] = sol::nil;
	lua["on_click"] = sol::nil;
	lua["update"] = sol::nil;

	std::string scriptPath = "./assets/scripts/bullet.lua";
	lua.script_file(scriptPath);
	sol::optional<sol::function> hasOnCollision = lua["on_collision"];
	sol::function onCollision = sol::nil;

	if (hasOnCollision != sol::nullopt) {
		onCollision = lua["on_collision"];
	}
	sol::optional<sol::function> hasOnClick = lua["on_click"];
	sol::function onClick = sol::nil;
	if (hasOnClick != sol::nullopt) {
		onClick = lua["on_click"];
	}
	sol::optional<sol::function> hasUpdate = lua["update"];
	sol::function update = sol::nil;
	if (hasUpdate != sol::nullopt) {
		update = lua["update"];
	}

	projectile.AddComponent<ScriptComponent>(onCollision, update, onClick);
}