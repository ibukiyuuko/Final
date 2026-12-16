#pragma once
#include<vector>

#include "raylib.h"
#include "EntityType.h"

class Projectiles
{
	static constexpr Rectangle src{ 0,0,176,176 };
	static constexpr Vector2 origin{ 25, 25 };
	static constexpr int originSpeed = 30;

	struct Projectile {
		EntityType type = {};
		Vector2 position = { 0,0 };
		int speed = originSpeed;
		bool active = true;
		Vector2 lineStart = { 0, 0 };
		Vector2 lineEnd = { 0, 0 };
	};

	Texture2D texture{};

public:
	Projectiles(Texture2D texture);
	std::vector<Projectile> group{};

	// LINE WILL UPDATE WITH POSITION FOR CALCULATIONS

	void Update();
	void Render();
	void Spawn(EntityType type, Vector2 pos);
	bool isActive();
};