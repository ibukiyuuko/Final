#pragma once
#include <vector>
#include <string>

#include "Resources.h"
#include "raylib.h"
#include "Window.h"


enum struct State
{
	STARTSCREEN,
	GAMEPLAY,
	ENDSCREEN
};

enum struct EntityType
{
	PLAYER,
	ENEMY,
	PLAYER_PROJECTILE,
	ENEMY_PROJECTILE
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


struct Projectile
{
public: 
	// INITIALIZE PROJECTILE WHILE DEFINING IF ITS PLAYER OR ENEMY 
	Vector2 position = {0,0};
	int speed = 15; 
	bool active = true;  
	EntityType type = {};

	// LINE WILL UPDATE WITH POSITION FOR CALCULATIONS
	Vector2 lineStart = { 0, 0 };
	Vector2 lineEnd = { 0, 0 };

	void Update();

	void Render(Texture2D texture);
};

struct Wall //TODO: RAII
{
public: 
	Vector2 position; 
	Rectangle rec; 
	bool active; 
	Color color; 
	int health = 50;
	int radius = 60;


	void Render(Texture2D texture); 
	void Update(); 
};

struct Alien //TODO: RAII Alien
{
public:
	Color color = WHITE; 
	Vector2 position = {0, 0};
	int x = 0; 
	int y = 0; 
	float radius = 30;
	bool active = true;  
	bool moveRight = true; 
	
	EntityType type = EntityType::ENEMY; 

	int speed = 2; 
		 
	void Update(); 
	void Render(Texture2D texture); 
};


struct Star //TODO: move into background
{
	Vector2 initPosition = { 0, 0 };
	Vector2 position = { 0, 0 };
	Color color = GRAY;
	float size = 0;
	void Update(float starOffset);
	void Render();
};

struct Background //TODO: RAII, make Star private
{
	std::vector<Star> Stars;

	void Initialize(int starAmount);
	void Update(float offset);
	void Render();

};

struct Game
{
	// Gamestate
	State gameState = {};
	Window window;
	// Score
	int score; //TODO: keep the variable public in game, can be changed by an interface

	// for later, make a file where you can adjust the number of walls (config file) 
	int wallCount = 5; //TODO: let window.cpp do everything, offer an interface for game to use 

	//Aliens shooting
	float shootTimer = 0; //TODO: move into Alien.cpp

	Rectangle rec = { 0, 0 ,0 ,0 }; //TODO: they are not using this

	int formationWidth = 8; //TODO: move into Alien.cpp
	int formationHeight = 5; //TODO: move into Alien.cpp
	int alienSpacing = 80; //TODO: move into Alien.cpp
	int formationX = 100; //TODO: move into Alien.cpp
	int formationY = 50; //TODO: move into Alien.cpp

	bool newHighScore = false; 
	
	void Start(); //TODO: private
	void End(); //TODO: private

	void Continue(); //TODO: private
	void Launch(); //TODO: private

	void Update(); //TODO: private
	void Render();

	void SpawnAliens(); //TODO: move into Alien.cpp

	bool CheckCollision(Vector2 circlePos, float circleRadius, Vector2 lineTop, Vector2 lineBottom); //TODO: private

	bool CheckNewHighScore(); //TODO: move into leaderBoard

	void InsertNewHighScore(std::string name); //TODO: move into leaderBoard
	 
	void LoadLeaderboard(); //TODO: move into leaderBoard
	void SaveLeaderboard(); //TODO: move into leaderBoard


	// Entity Storage and Resources
	Resources resources;

	Player player;

	std::vector<Projectile> Projectiles;

	std::vector<Wall> Walls;

	std::vector<Alien> Aliens;
	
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
