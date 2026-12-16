#include<algorithm>

#include "Aliens.h"
#include "Window.h"

void Aliens::Spawn() {
	for (int row = 0; row < formatRow; row++) {
		for (int col = 0; col < formatCol; col++) {
			Vector2 pos = { formationX + 450 + (col * alienSpacing), formationY + (row * alienSpacing) };
			alienGroup.emplace_back(pos);
		}
	}
}

std::optional<Vector2> Aliens::Shoot() {
	shootTimer += 1;
	if (shootTimer > 59) //once per second
	{
		int randomAlienIndex = 0;
		if (alienGroup.size() > 1)
		{
			randomAlienIndex = rand() % alienGroup.size();
		}
		
		Vector2 pos = alienGroup[randomAlienIndex].position;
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
	std::erase_if(alienGroup, [](auto& alien) {
		return !alien.active;
		});

	if (alienGroup.empty()) {
		Spawn();
	}
	for (auto& alien : alienGroup) {
		if (moveRight) {
			alien.position.x += speed;
			if (alien.position.x >= Window::WIDTH)
			{
				moveRight = false;
				Move();
			}
		}
		else {
			alien.position.x -= speed;
			if (alien.position.x <= 0)
			{
				moveRight = true;
				Move();
			}
		}
	}
}
void Aliens::Move() {
	std::ranges::for_each(alienGroup, [](auto& a) {
		a.position.y += 50;
		});
}

void Aliens::Render()
{
	//DrawRectangle((int)position.x - 25, (int)position.y, 30, 30, RED);
	//DrawCircle((int)position.x, (int)position.y, radius, GREEN);
	std::for_each(alienGroup.begin(), alienGroup.end(), [this](auto& alien) {
		if(alien.active)
		{
			Rectangle dest{ alien.position.x, alien.position.y,100,100 };
			DrawTexturePro(texture, src, dest, origin, 0, WHITE);
		}
		});
	
}