#pragma once
#include <string_view>
#include "raylib.h"

struct Window {
	static constexpr int WIDTH = 1920;
	static constexpr int HEIGHT = 1080;
	static constexpr std::string_view TITLE = "SPACE INVADERS";

	Window() {
		InitWindow(WIDTH, HEIGHT, TITLE.data());
		SetTargetFPS(60); // Set our game to run at 60 frames-per-second
	}

	~Window() {
		CloseWindow();
	}
	
};
