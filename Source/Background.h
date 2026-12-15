#pragma once
#include<vector>
#include "raylib.h"
#include "Window.h"

class Background 
{
	struct Star 
	{
		Vector2 initPosition = { 0, 0 };
		Vector2 position = { 0, 0 };
		Color color = GRAY;
		float size = 0;
	};

	int starAmount = 600; //TODO: const
	std::vector<Star> Stars;

public:
	Background();
	void Update(float offset);
	void Render();

};
