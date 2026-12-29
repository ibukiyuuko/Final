#pragma once
#include<vector>
#include "raylib.h"

class Wall
{
	static constexpr Rectangle src{ 0, 0, 584, 292 };
	static constexpr Vector2 origin{ 100, 50 };
	static constexpr int width = 200;
	static constexpr int height = 100;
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
