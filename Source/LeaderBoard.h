#pragma once
#include<string>
#include<vector>

#include "raylib.h"

class LeaderBoard
{
	struct PlayerData
	{
		std::string name;
		int score;
	};

	//TEXTBOX ENTER 
	static constexpr std::size_t maxNameLength = 8;
	std::string name{};

	const Rectangle textBox = { 600, 500, 225, 50 };
	bool mouseOnText = false;
	bool newHighScore = false;

	int framesCounter = 0;
	void Input();
	void ShowBoard();
	

public:
	LeaderBoard();
	void CheckNewHighScore();
	bool IsNewHighScore();
	void InsertNewHighScore();

	void LoadLeaderboard(); 
	void SaveLeaderboard();

	int score = 0;
	std::vector<PlayerData> Leaderboard = { { "Player 1", 500 },{ "Player 2", 400 },{ "Player 3", 300 },{ "Player 4", 200 },{ "Player 5", 100 } };

	void Update();
	void Render();
};
