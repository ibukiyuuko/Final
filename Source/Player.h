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
	
	Texture2D texture{};
	int direction = 0;
	float timer = 0;
	Vector2 position = { Window::WIDTH / 2, Window::HEIGHT - height };
	//EntityType type = EntityType::PLAYER;

public:
	Player();
	void Render(Texture2D texture); 
	void Update();
	void OnHit();
	Vector2 Shoot() const;
	Vector2 GetPos() const;
	Rectangle GetRectangle() const;
	int activeTexture = 0;

	bool IsAlive() const; //TODO: Merge these two
	int lives = 5;
};