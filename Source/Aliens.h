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
	static constexpr int width = 100;
	static constexpr int height = 100;
	static constexpr int formatRow = 5;
	static constexpr int formatCol = 8;
	static constexpr int alienSpacing = 100;
	static constexpr int formationX = 100;
	static constexpr int formationY = 50;
	static constexpr int speed = 2;

	Texture2D texture{};
	float shootTimer = 0; 
	bool moveRight = true;
	EntityType type = EntityType::ENEMY;

	void Spawn();
	void Move();

public:
	std::vector<alien> group{};
	Aliens(Texture2D texture);
	void Update();
	void Render();
	Rectangle GetRectangle(alien alien);
	bool IsOverHeight(int playerHeight);
	std::optional<Vector2> Shoot();
};