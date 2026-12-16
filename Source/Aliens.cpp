#include<algorithm>
#include<ranges>

#include "Aliens.h"
#include "Window.h"

void Aliens::Spawn() {
	for (int row = 0; row < formatRow; row++) {
		for (int col = 0; col < formatCol; col++) {
			Vector2 pos = { formationX + 450 + (col * alienSpacing), formationY + (row * alienSpacing) };
			group.emplace_back(pos);
		}
	}
}

std::optional<Vector2> Aliens::Shoot() {
	shootTimer += 1;
	if (shootTimer > 59) //once per second
	{
		int randomAlienIndex = 0;
		if (group.size() > 1)
		{
			randomAlienIndex = rand() % group.size();
		}
		
		Vector2 pos = group[randomAlienIndex].position;
		pos.y += 40;
		shootTimer = 0;
		return pos;
	}
	return std::nullopt;
}

Aliens::Aliens(Texture2D texture) : texture(texture)
{
	Spawn();
}

void Aliens::Update()
{
	std::erase_if(group, [](auto& alien) {
		return !alien.active;
		});

	if (group.empty()) {
		Spawn();
	}
	auto newSpeed = moveRight ? speed : -speed;
	for (auto& alien : group) {
		alien.position.x += newSpeed;
	}
	auto result = std::ranges::any_of(group, [](auto& alien) {
		return alien.position.x >= Window::WIDTH || alien.position.x <= 0;
		});
	if (result) {
		moveRight = !moveRight;
		Move();
	}
}
void Aliens::Move() {
	std::ranges::for_each(group, [](auto& a) {
		a.position.y += 50;
		});
}

void Aliens::Render()
{
	//DrawRectangle((int)position.x - 25, (int)position.y, 30, 30, RED);
	//DrawCircle((int)position.x, (int)position.y, radius, GREEN);
	std::ranges::for_each(group, [this](auto& alien) {
		if(alien.active)
		{
			Rectangle dest{ alien.position.x, alien.position.y,100,100 };
			DrawTexturePro(texture, src, dest, origin, 0, WHITE);
		}
		});
}

bool Aliens::IsOverHeight(int playerHeight)
{
	auto result = std::ranges::any_of(group, [playerHeight](auto& a) {
		return a.position.y > Window::HEIGHT - playerHeight;
		});
	return result;
}
