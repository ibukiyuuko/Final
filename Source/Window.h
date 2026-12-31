#pragma once
#include <string_view>
#include "raylib.h"
#include "GameError.h"

struct Window {
	static constexpr int WIDTH = 1920;
	static constexpr int HEIGHT = 1080;
	static constexpr std::string_view TITLE = "SPACE INVADERS";

	Window() {
		InitWindow(WIDTH, HEIGHT, TITLE.data());
		if (!IsWindowReady) {
			throw WindowError("Fail to init window.");
		}
		SetTargetFPS(60); // Set our game to run at 60 frames-per-second
	}

	~Window() {
		CloseWindow();
	}

	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	Window(Window&&) = delete;
	Window& operator=(Window&&) = delete;
};
