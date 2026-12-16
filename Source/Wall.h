#pragma once
#include "raylib.h"

class Wall
{
	static constexpr Rectangle src{ 0, 0, 704, 704 };
	static constexpr Vector2 origin{ 100, 100 };
	static constexpr int width = 200;
	static constexpr int height = 200;
	Texture2D texture{};
	Vector2 position{};
	int health = 50;
	bool active = true;

public:
	Wall(Vector2 position, Texture2D texture);
	void Update();
	void Render();
	Rectangle GetRectangle();
	void OnHit();
	bool IsActive();
};
