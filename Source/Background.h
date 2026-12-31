#pragma once
#include<vector>
#include "raylib.h"

class Background 
{
	struct Star 
	{
		Vector2 initPosition = { 0, 0 };
		Vector2 position = { 0, 0 };
		Color color = GRAY;
		float size = 0;
	};

	static constexpr int starAmount = 600;
	std::vector<Star> Stars;

public:
	Background();
	void Update(const float offset);
	void Render();
};
