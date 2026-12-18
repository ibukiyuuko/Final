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
	bool newHighScore = false;

	//TEXTBOX ENTER 
	char name[9 + 1] = "\0";      //One extra space required for null terminator char '\0'
	int letterCount = 0;

	Rectangle textBox = { 600, 500, 225, 50 }; //TODO: const
	bool mouseOnText = false;

	int framesCounter = 0;
	void Input();
	void ShowBoard();

public:
	LeaderBoard();
	bool IsNewHighScore(); //TODO: move into leaderBoard

	void InsertNewHighScore(std::string name); //TODO: move into leaderBoard

	void LoadLeaderboard(); //TODO: move into leaderBoard
	void SaveLeaderboard(); //TODO: move into leaderBoard

	int score = 0;
	std::vector<PlayerData> Leaderboard = { { "Player 1", 500 },{ "Player 2", 400 },{ "Player 3", 300 },{ "Player 4", 200 },{ "Player 5", 100 } };

	void Update();
	void Render();
};
