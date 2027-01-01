#pragma once
#include<vector>
#include "raylib.h"

class Wall
{
	static constexpr int width = 200;
	static constexpr int height = 100;

	float scale = width / 584.0f;

	Vector2 position{};
	int health = 50;
	bool active = true;
	Texture2D texture{};

public:
	Wall(Vector2 position, Texture2D texture);
	void Update();
	void Render();
	Rectangle GetRectangle() const;
	void OnHit();
	bool IsActive() const;
};
