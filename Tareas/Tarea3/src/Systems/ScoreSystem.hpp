#ifndef _SCORE_SYSTEM_HPP_
#define _SCORE_SYSTEM_HPP_

#include <string>

#include <ECS.hpp>

class ScoreSystem : public System {
	private:
	const int WINNERSIGNWIDTH = 224;
	const int WINNERSIGNHEIGHT = 64;


	const int MAXLIVES = 3;
	int lives[4] = {3, 3, 3, 3};
	bool winnerDeclared = false;

	public:
	std::string nextLevel = "main_menu";

	ScoreSystem(int maxLives = 3);

	void Update();

	int KillPlayer(int playerIndex);

	void DeclareWinner(int playerIndex);

	void ResetLives(int playerIndex);
	void ResetLivesAll();

	void printLives() {
		std::cerr << "Lives: ";
		for (int i = 0; i < 4; i++) {
			std::cerr << lives[i] << " ";
		}
		std::cerr << std::endl;
	}

};

#endif  // _SCORE_SYSTEM_HPP_