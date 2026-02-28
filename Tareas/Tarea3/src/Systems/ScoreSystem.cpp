#include <ScoreSystem.hpp>

#include <glm/glm.hpp>

#include <Game.hpp>

#include <ScriptComponent.hpp>
#include <SpriteComponent.hpp>
#include <TrasnformComponent.hpp>

ScoreSystem::ScoreSystem(int maxLives) {
	for (int i = 0; i < 4; i++)	this->lives[i] = maxLives;
}

void ScoreSystem::Update() {
	int playersAlive = 0;
	for (int i = 0; i < 4; i++) {
		if (lives[i] > 0) {
			++playersAlive;
		}
	}
	if (playersAlive == 1) {
		for (int i = 0; i < 4; i++) {
			if (lives[i] > 0) {
				DeclareWinner(i);
				break;
			}
		}
	} else if (playersAlive == 0) {
		DeclareWinner(4);
	}
}

int ScoreSystem::KillPlayer(int playerIndex) {
	if (lives[playerIndex] > 0) {
		--lives[playerIndex];
	}
	if (!winnerDeclared)
	this->Update();
	return lives[playerIndex];
}

// TODO(siguiente): mostrar texto de instrucciones
// "Jugador 1 presione A para ir al sifuiente nivel" o algo así
void ScoreSystem::DeclareWinner(int playerIndex) {
	std::unique_ptr<Registry>& registry = Game::GetInstance().registry;
	auto& lua = Game::GetInstance().lua;

	Entity winnerBanner = registry->CreateEntity();

	winnerBanner.AddComponent<SpriteComponent>("winner"
		, WINNERSIGNWIDTH, WINNERSIGNHEIGHT
		, 0, playerIndex * WINNERSIGNHEIGHT);

	winnerBanner.AddComponent<TransformComponent>(glm::vec2(300, 200)
		, glm::vec2(1, 1), 0);

	
	// SCRIPT
	lua["on_collision"] = sol::nil;
	lua["on_click"] = sol::nil;
	lua["update"] = sol::nil;

	std::string scriptPath = "./assets/scripts/winner_banner.lua";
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

	winnerBanner.AddComponent<ScriptComponent>(onCollision, update, onClick);
	winnerDeclared = true;
}


void ScoreSystem::ResetLives(int playerIndex) {
	lives[playerIndex] = MAXLIVES;
}

void ScoreSystem::ResetLivesAll() {
	winnerDeclared = false;
	for (int i = 0; i < 4; i++) {
		lives[i] = MAXLIVES;
	}
}