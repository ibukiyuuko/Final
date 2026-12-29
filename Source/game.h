#pragma once
#include <vector>
#include "raylib.h"
#include "Resources.h"
#include "Window.h"
#include "Background.h"
#include "Wall.h"
#include "Aliens.h"
#include "Projectiles.h"
#include "Player.h"
#include "LeaderBoard.h"

enum struct State
//enum State
{
	STARTSCREEN,
	GAMEPLAY,
	ENDSCREEN
};

class Game
{
	static constexpr int wallCount = 5; //TODO: find a better place
	State gameState = State::STARTSCREEN;
	Window window{};
	Resources resources{};
	Background background{};

	Player player{};
	Projectiles projectiles{ resources.laserTexture };
	Aliens aliens{ resources.alienTexture };
	std::vector<Wall> Walls{};

	LeaderBoard leaderBoard{};

	void Start(); 
	void End(); 
	void Continue();
	void Reset();

	void UpdateStartScreen();
	void UpdateGamePlay();
	void UpdateEndScreen();
	void CheckCollision();

public:
	Game();	
	void Update();
	void Render();
};
