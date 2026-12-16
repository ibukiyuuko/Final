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

enum struct State
{
	STARTSCREEN,
	GAMEPLAY,
	ENDSCREEN
};

class Game
{
	static constexpr int wallCount = 5; //TODO: find a better place

	void Start(); 
	void End(); 
	void Continue();
	bool CheckCollision(Vector2 circlePos, float circleRadius, Vector2 lineTop, Vector2 lineBottom); 

public:
	// Gamestate
	State gameState = {};
	Window window{};
	Resources resources{};
	Background background{};
	Player player{};
	Projectiles projectiles{ resources.laserTexture };
	Aliens aliens{ resources.alienTexture };
	std::vector<Wall> Walls{};

	Game();
	// Score
	int score; //TODO: keep the variable public in game, can be changed by an interface

	bool newHighScore = false; 
	
	void Update();
	void Render();

	//bool CheckNewHighScore(); //TODO: move into leaderBoard

	//void InsertNewHighScore(std::string name); //TODO: move into leaderBoard
	 
	//void LoadLeaderboard(); //TODO: move into leaderBoard
	//void SaveLeaderboard(); //TODO: move into leaderBoard
	
	//std::vector<PlayerData> Leaderboard = { {"Player 1", 500}, {"Player 2", 400}, {"Player 3", 300}, {"Player 4", 200}, {"Player 5", 100} };  //TODO: RAII learderBoard

	//TEXTBOX ENTER //TODO: RAII learderBoard
	char name[9 + 1] = "\0";      //One extra space required for null terminator char '\0'
	int letterCount = 0;

	Rectangle textBox = { 600, 500, 225, 50 };
	bool mouseOnText = false;

	int framesCounter = 0;
};
