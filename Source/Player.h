#pragma once
#include<string>
#include "raylib.h"
#include "EntityType.h"
#include "Window.h"

class Player
{
	static constexpr float speed = 7;
	static constexpr Rectangle src{ 0, 0, 352, 352 };
	static constexpr Vector2 origin{ 50, 50 };
	static constexpr int width = 100;
	static constexpr int height = 100;
	Vector2 position = { Window::WIDTH / 2, Window::HEIGHT - height };
	
	Texture2D texture{};
	int direction = 0;
	float timer = 0;
	EntityType type = EntityType::PLAYER;

public:
	Player();
	void Render(Texture2D texture); 
	void Update();
	void OnHit();
	void Shoot();
	Vector2 GetPos();
	Rectangle GetRectangle();
	int activeTexture = 0;

	bool IsAlive(); //TODO: Merge these two
	int lives = 5;
};