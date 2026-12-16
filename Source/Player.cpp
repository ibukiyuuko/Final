#include<iostream>
#include <algorithm>
#include "Player.h"
#include "Window.h"


Player::Player()
{
	x_pos = Window::WIDTH / 2;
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
	x_pos += speed * direction;
	x_pos = std::clamp(x_pos, 0 + radius, Window::WIDTH - radius);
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
	return Vector2 { x_pos, height };
}

bool Player::IsAlive()
{
	return lives > 0;
}

void Player::Render(Texture2D texture)
{
	Rectangle dest{ x_pos, Window::HEIGHT - height,100,100 };
	DrawTexturePro(texture, src, dest, origin, 0, WHITE);
}