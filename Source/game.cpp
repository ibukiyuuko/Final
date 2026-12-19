#include "Game.h"
#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <ranges>
#include<algorithm>

Game::Game()
{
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
	projectiles = { resources.laserTexture };
	aliens = { resources.alienTexture };
	player = {};
	Walls.clear();
	leaderBoard.CheckNewHighScore();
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
			return;
		}

		player.Update();
		aliens.Update();
		projectiles.Update();
		std::ranges::for_each(Walls, [](auto& wall) {
			wall.Update();
			});
		auto offset = (player.GetPos().x - Window::WIDTH/2) * -1; 
		background.Update(offset/15);

		if (aliens.IsOverHeight(player.GetPos().y) || !player.IsAlive()) { //TODO: Fix the height
			End();
			return;
		}
		if (auto alienLaserPos = aliens.Shoot()) {
			projectiles.Spawn(EntityType::ENEMY_PROJECTILE, *alienLaserPos);
		}

		//CHECK ALL COLLISONS HERE
		for(auto& projectile : projectiles.group)
		{
			if (projectile.type == EntityType::PLAYER_PROJECTILE)
			{
				auto result = std::ranges::find_if(aliens.group, [&lazer = projectile.lineStart, &aliens = aliens](const auto& alien) {
					return CheckCollisionPointRec(lazer, aliens.GetRectangle(alien));
					});
				if (result != aliens.group.end())
				{
					// Kill!
					std::cout << "Hit! \n";
					// Set them as inactive, will be killed later
					projectile.active = false;
					result->active = false;
					leaderBoard.score += 100;
				}
			}
			else if (projectile.type == EntityType::ENEMY_PROJECTILE) {
				if (CheckCollisionPointRec(projectile.lineEnd, player.GetRectangle())) {
					std::cout << "dead!\n";
					projectile.active = false;
					player.OnHit();
				}
			}

			for (auto& wall : Walls) {
				if (CheckCollisionPointRec(projectile.lineEnd, wall.GetRectangle())) {
					// Kill!
					std::cout << "Hit! \n";
					// Set them as inactive, will be killed later
					projectile.active = false;
					wall.OnHit();
				}
			}
		}

		//MAKE PROJECTILE
		if (IsKeyPressed(KEY_SPACE)) //TODO: use Player::Shoot()
		{
			Vector2 pos = { player.GetPos().x, player.GetPos().y };
			projectiles.Spawn(EntityType::PLAYER_PROJECTILE, pos);
		}

		std::erase_if(Walls, [](auto& wall) {
			return !wall.IsActive();
			});
	break;
	}
	case State::ENDSCREEN:
		//Exit endscreen
		if(!leaderBoard.IsNewHighScore())
		{
			if (IsKeyReleased(KEY_ENTER))
			{
				Continue();
			}
		}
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
		DrawText(TextFormat("Lives: %i", player.lives), 50, 70, 40, YELLOW); 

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

