#include<algorithm>
#include<ranges>

#include "Aliens.h"
#include "Window.h"

void Aliens::Spawn() {
	for (int row = 0; row < formatRow; row++) {
		for (int col = 0; col < formatCol; col++) {
			Vector2 pos = { formationX + (col * alienSpacing), formationY + (row * alienSpacing) };
			group.emplace_back(pos);
		}
	}
}

std::optional<Vector2> Aliens::Shoot() {
	if(group.empty()) return std::nullopt;

	shootTimer += 1;
	if (shootTimer > 59) //once per second
	{
		int randomAlienIndex = 0;
		if (group.size() > 1)
		{
			randomAlienIndex = rand() % group.size();
		}
		
		Vector2 pos = group[randomAlienIndex].position;
		pos.x += width / 2;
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
	std::ranges::for_each(group, [this](auto& alien) {
		if(alien.active)
		{
			DrawTextureEx(texture, alien.position, 0.0f, scale, WHITE);
			DrawRectangleLinesEx(GetRectangle(alien), 2.0f, RED);
		}
		});
}

Rectangle Aliens::GetRectangle(alien alien) const
{
	return Rectangle{ alien.position.x , alien.position.y , width , height };
}

bool Aliens::IsOverHeight(const float playerHeight) const
{
	auto result = std::ranges::any_of(group, [playerHeight](const auto& a) {
		return a.position.y + height > playerHeight; //TODO: why comparing with player's position, not the walls?
		});
	return result;
}
