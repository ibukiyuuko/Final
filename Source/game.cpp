#include "Game.h"
#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <ranges>
#include<algorithm>

// MATH FUNCTIONS
float lineLength(Vector2 A, Vector2 B) //Uses pythagoras to calculate the length of a line
{
	float length = sqrtf(pow(B.x - A.x, 2) + pow(B.y - A.y, 2));

	return length;
}

bool pointInCircle(Vector2 circlePos, float radius, Vector2 point) // Uses pythagoras to calculate if a point is within a circle or not
{
	float distanceToCentre = lineLength(circlePos, point);

	if (distanceToCentre < radius)
	{
		return true;
	}
	else
	{
		return false;
	}
}

Game::Game()
{
	gameState = State::STARTSCREEN;
}

void Game::Start()
{
	// creating walls 
	float wall_distance = Window::WIDTH / (wallCount + 1);
	for (int i = 0; i < wallCount; i++)
	{
		Wall newWalls(Vector2{ wall_distance * (i + 1), Window::HEIGHT - 250}, resources.barrierTexture);
		Walls.push_back(newWalls); 
	}
	//reset score
	leaderBoard.score = 0;
	gameState = State::GAMEPLAY;
}

void Game::End()
{
	//SAVE SCORE AND UPDATE SCOREBOARD
	projectiles.group.clear();
	Walls.clear();
	aliens.group.clear();
	//newHighScore = CheckNewHighScore();
	isHighScore = leaderBoard.IsNewHighScore();
	gameState = State::ENDSCREEN;
}

void Game::Continue()
{
	//SaveLeaderboard();
	gameState = State::STARTSCREEN;
}

void Game::Update()
{
	switch (gameState)
	{
	case State::STARTSCREEN:
		if (IsKeyReleased(KEY_SPACE))
		{
			Start();
		}
		break;
	case State::GAMEPLAY:
	{
		if (IsKeyReleased(KEY_Q))
		{
			End();
		}

		player.Update();
		aliens.Update();
		projectiles.Update();
		std::ranges::for_each(Walls, [](auto& wall) {
			wall.Update();
			});

		if (aliens.IsOverHeight(player.height) || !player.IsAlive()) {
			End();
		}
		if (auto alienLaserPos = aliens.Shoot()) {
			projectiles.Spawn(EntityType::ENEMY_PROJECTILE, *alienLaserPos);
		}

		Vector2 cornerPos = { 0, player.height };
		auto offset = lineLength(player.GetPos(), cornerPos) * -1;
		background.Update(offset / 15);

		//CHECK ALL COLLISONS HERE
		for (int i = 0; i < projectiles.group.size(); i++) //TODO: range for
		{
			if (projectiles.group[i].type == EntityType::PLAYER_PROJECTILE)
			{
				auto result = std::ranges::find_if(aliens.group, [&lazer = projectiles.group[i].lineStart, &aliens = aliens](const auto& alien) {
					return CheckCollisionPointRec(lazer, aliens.GetRectangle(alien));
					});
				if (result != aliens.group.end())
				{
					// Kill!
					std::cout << "Hit! \n";
					// Set them as inactive, will be killed later
					projectiles.group[i].active = false;
					result->active = false;
					leaderBoard.score += 100;
				}
			}

			//ENEMY PROJECTILES HERE
			for (int i = 0; i < projectiles.group.size(); i++)
			{
				if (projectiles.group[i].type == EntityType::ENEMY_PROJECTILE && projectiles.group[i].active == true)
				{
					if (CheckCollision({ player.GetPos().x, Window::HEIGHT - player.height}, player.radius, projectiles.group[i].lineStart, projectiles.group[i].lineEnd))
					{
						std::cout << "dead!\n";
						projectiles.group[i].active = false;
						player.OnHit();
					}
				}
			}

			for (auto& wall : Walls) {
				if (CheckCollisionPointRec(projectiles.group[i].lineStart, wall.GetRectangle())) {
					// Kill!
					std::cout << "Hit! \n";
					// Set them as inactive, will be killed later
					projectiles.group[i].active = false;
					wall.OnHit();
				}
			}
		}

		//MAKE PROJECTILE
		if (IsKeyPressed(KEY_SPACE))
		{
			Vector2 pos = { player.GetPos().x, static_cast<float>(Window::HEIGHT) - 130};
			projectiles.Spawn(EntityType::PLAYER_PROJECTILE, pos);
		}

		std::erase_if(Walls, [](auto& wall) {
			return !wall.IsActive();
			});
	break;
	}
	case State::ENDSCREEN:
		//Exit endscreen
		if(!isHighScore) //TODO: too many variables declaring the same thing
		{
			if (IsKeyReleased(KEY_ENTER))
			{
				Continue();
			}
		}
		//if (leaderBoard.IsNewHighScore(score))
		else
		{
			leaderBoard.Update();
		}
		break;
	default:
		//SHOULD NOT HAPPEN
		break;
	}
}


void Game::Render()
{
	switch (gameState)
	{
	case State::STARTSCREEN:
		//Code
		DrawText("SPACE INVADERS", 200, 100, 160, YELLOW); //TODO: renderManager
		DrawText("PRESS SPACE TO BEGIN", 200, 350, 40, YELLOW);

		break;
	case State::GAMEPLAY:
		//Code
		//background render LEAVE THIS AT TOP
		background.Render();

		//DrawText("GAMEPLAY", 50, 30, 40, YELLOW);
		DrawText(TextFormat("Score: %i", leaderBoard.score), 50, 20, 40, YELLOW);
		DrawText(TextFormat("Lives: %i", player.lives), 50, 70, 40, YELLOW); //TODO: move to leaderboard?

		//player rendering 
		player.Render(resources.shipTextures[player.activeTexture]);

		//projectile rendering
		projectiles.Render();

		// wall rendering 
		for (int i = 0; i < Walls.size(); i++) //TODO: for_each
		{
			Walls[i].Render(); 
		}

		//alien rendering  
		aliens.Render();

		break;
	case State::ENDSCREEN:
		//Code
		//DrawText("END", 50, 50, 40, YELLOW);
		leaderBoard.Render();

		break;
	default:
		//SHOULD NOT HAPPEN
		break;
	}
}

bool Game::CheckCollision(Vector2 circlePos, float circleRadius, Vector2 lineStart, Vector2 lineEnd) //TODO: rewrite collision, use EntityType
{
	// our objective is to calculate the distance between the closest point on the line to the centre of the circle, 
	// and determine if it is shorter than the radius.

	// check if either edge of line is within circle
	if (pointInCircle(circlePos, circleRadius, lineStart) || pointInCircle(circlePos, circleRadius, lineEnd))
	{
		return true;
	}

	// simplify variables
	Vector2 A = lineStart;
	Vector2 B = lineEnd;
	Vector2 C = circlePos;

	// calculate the length of the line
	float length = lineLength(A, B);
	
	// calculate the dot product
	float dotP = (((C.x - A.x) * (B.x - A.x)) + ((C.y - A.y) * (B.y - A.y))) / pow(length, 2);

	// use dot product to find closest point
	float closestX = A.x + (dotP * (B.x - A.x));
	float closestY = A.y + (dotP * (B.y - A.y));

	//find out if coordinates are on the line.
	// we do this by comparing the distance of the dot to the edges, with two vectors
	// if the distance of the vectors combined is the same as the length the point is on the line

	//since we are using floating points, we will allow the distance to be slightly innaccurate to create a smoother collision
	float buffer = 0.1;

	float closeToStart = lineLength(A, { closestX, closestY }); //closestX + Y compared to line Start
	float closeToEnd = lineLength(B, { closestX, closestY });	//closestX + Y compared to line End

	float closestLength = closeToStart + closeToEnd;

	if (closestLength == length + buffer || closestLength == length - buffer)
	{
		//Point is on the line!

		//Compare length between closest point and circle centre with circle radius

		float closeToCentre = lineLength(A, { closestX, closestY }); //closestX + Y compared to circle centre

		if (closeToCentre < circleRadius)
		{
			//Line is colliding with circle!
			return true;
		}
		else
		{
			//Line is not colliding
			return false;
		}
	}
	else
	{
		// Point is not on the line, line is not colliding
		return false;
	}

}



















/*LEGACY CODE
	// our objective is to calculate the distance between the closest point of the line to the centre of the circle,
	// and determine if it is shorter than the radius.

	// we can imagine the edges of the line and circle centre to form a triangle. calculating the height of the
	// triangle will give us the distance, if the line serves as the base

	// simplify variables
	Vector2 A = lineStart;
	Vector2 B = lineEnd;
	Vector2 C = circlePos;

	// calculate area using determinant method

	float triangle_area = fabsf(A.x * (B.y - C.y) + B.x * (C.y - A.y) + C.x * (A.y - B.y)) / 2;


	// Caculate vectors AB to calculate base length
	Vector2 AB;
	AB.x = B.x - A.x;
	AB.y = B.y - A.y;

	//get the base length
	float trangle_base_length = (float)sqrt(pow(AB.x, 2) + pow(AB.y, 2));

	// we double the area to turn in into a rectangle, and then divide the base length to get the height.
	float triangle_height = (triangle_area * 2 ) / trangle_base_length;

	std::cout << triangle_area << "\n";

	if (triangle_height < circleRadius)
	{
		return true;
	}
	else
	{
		return false;
	}


	*/

