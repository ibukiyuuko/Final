#pragma once

#include<vector>
#include <optional>
#include "raylib.h"
#include "EntityType.h"

class Aliens 
{
	struct alien {
		Vector2 position = { 0, 0 };
		float radius = 30;
		bool active = true;
	};

	static constexpr Rectangle src{ 0, 0, 352, 352 };
	static constexpr Vector2 origin{ 50, 50 };
	static constexpr int formatRow = 5;
	static constexpr int formatCol = 8;
	
	Texture2D texture{};
	
	int speed = 2;
	//Aliens shooting
	float shootTimer = 0; //TODO: move into Alien.cpp
	
	bool moveRight = true;
	EntityType type = EntityType::ENEMY;
	int alienSpacing = 80; //TODO: move into Alien.cpp
	int formationX = 100; //TODO: move into Alien.cpp
	int formationY = 50; //TODO: move into Alien.cpp\

	void Spawn();
	void Move();
	

public:
	//Alien(Vector2 position, Texture2D texture);
	std::vector<alien> alienGroup{};
	Aliens(Texture2D texture);
	void Update();
	void Render();
	std::optional<Vector2> Shoot();
};