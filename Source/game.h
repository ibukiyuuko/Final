#pragma once
#include <vector>
#include <string>

#include "raylib.h"
#include "Resources.h"
#include "Window.h"
#include "Background.h"
#include "Wall.h"
#include "Aliens.h"
#include "Projectile.h"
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
	bool isHighScore = false;

	void Start(); 
	void End(); 
	void Continue();
	bool CheckCollision(Vector2 circlePos, float circleRadius, Vector2 lineTop, Vector2 lineBottom); 

public:
	// Gamestate
	State gameState = State::STARTSCREEN;
	Window window{};
	Resources resources{};
	Background background{}; 
	Player player{};
	Projectiles projectiles{ resources.laserTexture };
	Aliens aliens{ resources.alienTexture };
	std::vector<Wall> Walls{};
	LeaderBoard leaderBoard{};

	Game();
	// Score
	//int score; //TODO: keep the variable public in game, can be changed by an interface 
	
	void Update();
	void Render();
};
