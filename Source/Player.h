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
	Vector2 GetPos();
	Rectangle GetRectangle();
	bool IsAlive();
	static constexpr int height = 100;
	//static constexpr float height = 70.0f;
	float radius = 50;
	int activeTexture = 0;
	int lives = 3;
};