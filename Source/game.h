#pragma once
#include <vector>
#include <string>

#include "raylib.h"
#include "Resources.h"
#include "Window.h"
#include "Background.h"
#include "Wall.h"
#include "Aliens.h"
#include "EntityType.h"
#include "Projectile.h"

enum struct State
{
	STARTSCREEN,
	GAMEPLAY,
	ENDSCREEN
};

struct PlayerData
{
	std::string name;
	int score;
};

struct Player
{
public:
	float x_pos = 0;
	float speed = 7;
	float player_base_height = 70.0f;  
	float radius = 50;
	int lives = 3;
	int direction = 0;
	int activeTexture = 0;
	float timer = 0;

	EntityType type = EntityType::PLAYER;

	void Initialize();
	void Render(Texture2D texture); //TODO: add a renderManager
	void Update();
};

struct Game
{
	// Gamestate
	State gameState = {};
	Window window{};
	Resources resources{};

	// Score
	int score; //TODO: keep the variable public in game, can be changed by an interface

	// for later, make a file where you can adjust the number of walls (config file) 
	static constexpr int wallCount = 5; //TODO: find a better place

	Rectangle rec = { 0, 0 ,0 ,0 }; //TODO: they are not using this

	bool newHighScore = false; 
	
	void Start(); //TODO: private
	void End(); //TODO: private

	void Continue(); //TODO: private
	//void Launch(); //TODO: private

	void Update(); //TODO: private
	void Render();

	//void SpawnAliens(); //TODO: move into Alien.cpp

	bool CheckCollision(Vector2 circlePos, float circleRadius, Vector2 lineTop, Vector2 lineBottom); //TODO: private

	bool CheckNewHighScore(); //TODO: move into leaderBoard

	void InsertNewHighScore(std::string name); //TODO: move into leaderBoard
	 
	void LoadLeaderboard(); //TODO: move into leaderBoard
	void SaveLeaderboard(); //TODO: move into leaderBoard


	// Entity Storage and Resources

	Player player;

	//std::vector<Projectiles> projectiles{};
	Projectiles projectiles{ resources.laserTexture };

	std::vector<Wall> Walls;

	//std::vector<Alien> Aliens;
	Aliens aliens{ resources.alienTexture };
	
	std::vector<PlayerData> Leaderboard = { {"Player 1", 500}, {"Player 2", 400}, {"Player 3", 300}, {"Player 4", 200}, {"Player 5", 100} };  //TODO: RAII learderBoard
	
	Background background;

	Vector2 playerPos; //TODO: only for background
	Vector2 alienPos; //TODO: they are not using this
	Vector2 cornerPos;
	float offset; //TODO: only use for background, using playerPos

	//TEXTBOX ENTER //TODO: RAII learderBoard
	char name[9 + 1] = "\0";      //One extra space required for null terminator char '\0'
	int letterCount = 0;

	Rectangle textBox = { 600, 500, 225, 50 };
	bool mouseOnText = false;

	int framesCounter = 0;

};
