#include<iostream>
#include <algorithm>
#include "Player.h"

Player::Player()
{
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
	position.x = std::clamp<float>(position.x + speed * direction, width / 2, Window::WIDTH - width / 2);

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

Vector2 Player::GetPos() const 
{
	return { position.x + width / 2, position.y };
}

Rectangle Player::GetRectangle() const
{
	return Rectangle{ position.x , position.y , width , height };
}

bool Player::IsAlive() const
{
	return lives > 0;
}

void Player::Render(Texture2D texture)
{
	DrawTextureEx(texture, position, 0.0f, scale, WHITE);
	DrawRectangleLinesEx(GetRectangle(), 2.0f, GREEN);
}