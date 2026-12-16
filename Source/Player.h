#pragma once
#include<string>
#include "raylib.h"
#include "EntityType.h"

class Player
{
	struct PlayerData
	{
		std::string name;
		int score;
	};
	static constexpr float speed = 7;
	static constexpr Rectangle src{ 0, 0, 352, 352 };
	static constexpr Vector2 origin{ 50, 50 };
	float x_pos = 0;
	
	Texture2D texture{};
	int direction = 0;
	float timer = 0;
	EntityType type = EntityType::PLAYER;

public:
	Player();
	void Render(Texture2D texture); 
	void Update();
	void onHit();
	Vector2 getPos();
	bool isAlive();
	static constexpr float height = 70.0f;
	float radius = 50;
	int activeTexture = 0;
	int lives = 3;
};