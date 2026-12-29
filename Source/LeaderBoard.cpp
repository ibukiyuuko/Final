#include<iostream>
#include<algorithm>
#include <fstream>
#include "LeaderBoard.h"

LeaderBoard::LeaderBoard() 
{
}

void LeaderBoard::CheckNewHighScore() 
{
	auto result = std::ranges::any_of(Leaderboard, [this](const auto& board) {
		return score > board.score;
		});
	newHighScore = result;
}

bool LeaderBoard::IsNewHighScore() const
{
	return newHighScore;
}

void LeaderBoard::InsertNewHighScore()
{
	Leaderboard.pop_back();
	auto result = std::ranges::find_if(Leaderboard, [this](const auto& player) {
		return score > player.score;
		});
	Leaderboard.emplace(result, PlayerData{ name, score });
	name = {};
}

void LeaderBoard::Update()
{
	//if (!newHighScore) return;
	if (CheckCollisionPointRec(GetMousePosition(), textBox)) mouseOnText = true;
	else mouseOnText = false;

	if (mouseOnText)
	{
		// Set the window's cursor to the I-Beam
		SetMouseCursor(MOUSE_CURSOR_IBEAM);

		// Get char pressed on the queue
		int key = GetCharPressed();
		// Check if more characters have been pressed on the same frame
		while (key > 0)
		{
			// NOTE: Only allow keys in range [32..125]
			if ((key >= 32) && (key <= 125) && (name.size() < maxNameLength))
			{
				name.push_back(key);
			}
			key = GetCharPressed();  // Check next character in the queue
		}

		//Remove chars 
		if (IsKeyPressed(KEY_BACKSPACE) && !name.empty())
		{
			name.pop_back();
		}
	}
	else SetMouseCursor(MOUSE_CURSOR_DEFAULT);

	framesCounter = mouseOnText ? framesCounter + 1 : 0;
	// If the name is right legth and enter is pressed, exit screen by setting highscore to false and add 
	// name + score to scoreboard
	if (!name.empty() && IsKeyReleased(KEY_ENTER)) //TODO: extract, call by Game.cpp
	{
		newHighScore = false;
		InsertNewHighScore();
	}
}

void LeaderBoard::Input() {
	DrawText("NEW HIGHSCORE!", 600, 300, 60, YELLOW);

	// BELOW CODE IS FOR NAME INPUT RENDER
	DrawText("PLACE MOUSE OVER INPUT BOX!", 600, 400, 20, YELLOW);
	DrawRectangleRec(textBox, LIGHTGRAY);
	if (mouseOnText)
	{
		// HOVER CONFIRMIATION
		DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, RED);
	}
	else
	{
		DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, DARKGRAY);
	}
	//Draw the name being typed out
	DrawText(name.c_str(), (int)textBox.x + 5, (int)textBox.y + 8, 40, MAROON);

	//Draw the text explaining how many characters are used
	DrawText(TextFormat("INPUT CHARS: %i/%i", name.size(), 8), 600, 600, 20, YELLOW);
	if (mouseOnText) //TODO: find_if
	{
		if (((framesCounter / 20) % 2) == 0)
		{
			DrawText("_", (int)textBox.x + 8 + MeasureText(name.c_str(), 40), (int)textBox.y + 12, 40, MAROON);
		}
	}
	if (!name.empty()) {
		DrawText("Press BACKSPACE to delete chars...", 600, 650, 20, YELLOW);
		DrawText("PRESS ENTER TO CONTINUE", 600, 800, 40, YELLOW);
	}
}

void LeaderBoard::ShowBoard() const {
	// If no highscore or name is entered, show scoreboard and call it a day
	DrawText("PRESS ENTER TO CONTINUE", 600, 200, 40, YELLOW);
	DrawText("LEADERBOARD", 50, 100, 40, YELLOW);

	int y = 140;
	std::ranges::for_each(Leaderboard, [&y](const auto& player) {
		DrawText(player.name.c_str(), 50, y, 40, YELLOW);
		DrawText(TextFormat("%i", player.score), 350, y, 40, YELLOW);
		y += 40;
		});
}

void LeaderBoard::Render()
{
	if (newHighScore)
	{
		Input();
	}
	else {
		ShowBoard();
	}
}

void LeaderBoard::LoadLeaderboard()
{
	// CLEAR LEADERBOARD

	// OPEN FILE

	// READ DATA

	// WRITE DATA ONTO LEADERBOARD

	//CLOSE FILE
}

void LeaderBoard::SaveLeaderboard()
{
	// SAVE LEADERBOARD AS ARRAY

	// OPEN FILE
	std::fstream file;

	file.open("Leaderboard");

	if (!file)
	{
		std::cout << "file not found \n";

	}
	else
	{
		std::cout << "file found \n";
	}
	// CLEAR FILE

	// WRITE ARRAY DATA INTO FILE

	// CLOSE FILE
}
