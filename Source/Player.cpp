#include<iostream>
#include <algorithm>
#include "Player.h"

Player::Player()
{
	//x_pos = Window::WIDTH / 2;
	//std::cout << "Find Player -X:" << Window::WIDTH / 2 << "Find Player -Y" << Window::HEIGHT - player_base_height << std::endl;
}

void Player::Update()
{
	//Movement
	direction = 0;
	if (IsKeyDown(KEY_LEFT))
	{
		direction--;
	}
	else if (IsKeyDown(KEY_RIGHT))
	{
		direction++;
	}
	position.x += speed * direction;
	position.x = std::clamp(position.x, 0 + radius, Window::WIDTH - radius);
	timer += GetFrameTime();

	if (timer > 0.4 && activeTexture == 2)
	{
		activeTexture = 0;
		timer = 0;
	}
	else if (timer > 0.4)
	{
		activeTexture++;
		timer = 0;
	}
}

void Player::OnHit()
{
	if (lives < 1) return;
	lives--;
}

Vector2 Player::GetPos()
{
	return position;
}

Rectangle Player::GetRectangle()
{
	return Rectangle{ position.x - width / 2, position.y - height / 2, width , height };
}

bool Player::IsAlive()
{
	return lives > 0;
}

void Player::Render(Texture2D texture)
{
	Rectangle dest{ position.x, position.y, width, height };
	DrawTexturePro(texture, src, dest, origin, 0, WHITE);
	DrawRectangleLinesEx(GetRectangle(), 2.0f, GREEN);
}