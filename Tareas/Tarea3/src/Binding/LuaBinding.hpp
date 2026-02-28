#ifndef LUABINDING_HPP
#define LUABINDING_HPP

#include <string>
#include <iostream>
#include <SDL2/SDL.h>

#include "../AnimationManager/AnimationManager.hpp"

#include "../Components/RigidBodyComponent.hpp"
#include "../Components/AnimationComponent.hpp"
#include "../Components/BoxColliderComponent.hpp"
#include "../Components/SpriteComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../Components/TagComponent.hpp"
#include "../Game/Game.hpp"
#include "../ECS/ECS.hpp"

#include <AttackEvent.hpp>
#include <LandingEvent.hpp>

#include <AttackSystem.hpp>
#include <ScoreSystem.hpp>

void ChangeAnimations(Entity entity, const std::string& animationsId) {
    auto& animation = entity.GetComponent<AnimationComponent>();
    auto& sprite = entity.GetComponent<SpriteComponent>();

    AnimationData animationData;
    animationData = Game::GetInstance().animationManager->
        GetAnimation(animationsId);

    sprite.textureId = animationData.textureId;
    sprite.width = animationData.width;
    sprite.heigth = animationData.height;
    sprite.srcRect.x = 0;
    sprite.srcRect.y = 0;

    animation.currentFrame = 1;
    animation.frameSpeedRate = animationData.frameSpeedRate;
    animation.numFrames = animationData.nunFrames;
    animation.isLoop = animationData.isLoop;
    animation.startTime = SDL_GetTicks();
}

bool IsActionActivate(const std::string& action) {
    return Game::GetInstance().controllerManager->IsActionActivate(action);
}

std::tuple<int, int> GetVelocity(Entity entity) {
    auto& rigidBody = entity.GetComponent<RigidBodyComponent>();

    return {
        static_cast<int>(rigidBody.velocity.x),
        static_cast<int>(rigidBody.velocity.y)
    };
}

void SetVelocity(Entity e, float x, float y) {
    auto& rigidBody = e.GetComponent<RigidBodyComponent>();
    rigidBody.velocity.x = x;
    rigidBody.velocity.y = y;
}

void AddForce(Entity e, float x, float y) {
    auto& rigidBody = e.GetComponent<RigidBodyComponent>();
    rigidBody.sumForces += glm::vec2(x, y);
}

std::string GetTag(Entity entity) {
    return entity.GetComponent<TagComponent>().tag;
}

void GoToScene(const std::string& sceneName) {
    Game::GetInstance().sceneManager->SetNextScene(sceneName);
    Game::GetInstance().sceneManager->StopScene();
}

bool LeftCollision(Entity e, Entity other) {
    const auto& eCollider = e.GetComponent<BoxColliderComponent>();
    const auto& eTransform = e.GetComponent<TransformComponent>();

    const auto& oCollider = other.GetComponent<BoxColliderComponent>();
    const auto& oTransform = other.GetComponent<TransformComponent>();

    float eX = eTransform.previousPosition.x;
    float eY = eTransform.previousPosition.y;
    float eH = static_cast<float>(eCollider.height);

    float oX = oTransform.previousPosition.x;
    float oY = oTransform.previousPosition.y;
    float oH = static_cast<float>(oCollider.height);

    return (
        oY < eY + eH && oY + oH > eY && oX < eX
    );
}

bool RightCollision(Entity e, Entity other) {
    const auto& eCollider = e.GetComponent<BoxColliderComponent>();
    const auto& eTransform = e.GetComponent<TransformComponent>();

    const auto& oCollider = other.GetComponent<BoxColliderComponent>();
    const auto& oTransform = other.GetComponent<TransformComponent>();

    float eX = eTransform.previousPosition.x;
    float eY = eTransform.previousPosition.y;
    float eH = static_cast<float>(eCollider.height);

    float oX = oTransform.previousPosition.x;
    float oY = oTransform.previousPosition.y;
    float oH = static_cast<float>(oCollider.height);

    return (
        oY < eY + eH && oY + oH > eY && oX > eX
    );
}

std::tuple<int, int> GetPosition(Entity entity) {
    const auto& transform = entity.GetComponent<TransformComponent>();

    return {
        static_cast<int>(transform.position.x),
        static_cast<int>(transform.position.y)
    };
}

void SetPosition(Entity entity, int x, int y) {
    auto& transform = entity.GetComponent<TransformComponent>();

    transform.position.x = x;
    transform.position.y = y;
}

std::tuple<int, int> GetSize(Entity entity) {
    const auto& sprite = entity.GetComponent<SpriteComponent>();
    const auto& transform = entity.GetComponent<TransformComponent>();

    int width = sprite.width * transform.scale.x;
    int height = sprite.heigth * transform.scale.y;

    return {width, height};
} 

void FlipSprite(Entity entity, bool flip) {
    auto& sprite = entity.GetComponent<SpriteComponent>();
    sprite.flip = flip;
}

bool IsControllerActionJustPressed(const std::string& action) {
	return Game::GetInstance().controllerManager->IsControllerActionJustPressed(action);
}

bool EmitJumpEvent(Entity& entity, int playerIndex, int direction) {
	TransformComponent& transform = entity.GetComponent<TransformComponent>();
	Game::GetInstance().eventManager->EmitEvent<AttackEvent>(
		transform.position.x, transform.position.y,
		325, // TODO(revisar): definir velocidad real
		playerIndex,
		direction,
		entity.GetComponent<RigidBodyComponent>()
	);
	return true;
}

void EmitLandingEvent(Entity& entity, int playerIndex) {
	RigidBodyComponent& rigidBody = entity.GetComponent<RigidBodyComponent>();
	Game::GetInstance().eventManager->EmitEvent<LandingEvent>(
		playerIndex,
		rigidBody
	);
}

void DestroyEntity(Entity& entity) {
	entity.Kill();
}

void PowerUpJumpLimit(Entity& entity, int playerIndex) {
	Game::GetInstance().registry->GetSystem<AttackSystem>().PowerJumpLimitUp(playerIndex);
}

void PowerUpShotDirection(Entity& entity, int playerIndex) {
	Game::GetInstance().registry->GetSystem<AttackSystem>().PowerShotDirectionUp(playerIndex);
}

void Die(Entity& entity, int playerIndex) {
	if (Game::GetInstance().registry->GetSystem<ScoreSystem>().KillPlayer(playerIndex) > 0) {
		entity.GetComponent<TransformComponent>().position = {100, 100};
	} else {
		entity.Kill();
	}
}

void GoToNextLevel() {
	ScoreSystem& scoreSystem = Game::GetInstance().registry->GetSystem<ScoreSystem>();
	AttackSystem& attackSystem = Game::GetInstance().registry->GetSystem<AttackSystem>();

	std::string next = scoreSystem.nextLevel;

	attackSystem.ResetJumpsAll();
	attackSystem.ResetJumpPowerAll();
	attackSystem.ResetShotDirectionPowerAll();
	scoreSystem.ResetLivesAll();
	GoToScene(next);
}

void GoToLevel(std::string levelId) {
	Game::GetInstance().registry->GetSystem<ScoreSystem>().nextLevel = levelId;
	GoToNextLevel();
}

#endif  //  LUABINDING_HPP