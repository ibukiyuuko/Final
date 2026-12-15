#include "Wall.h"

Wall::Wall(Vector2 position, Texture2D texture) : position(position), texture(texture) {}

void Wall::Update()
{
	// set walls as inactive when out of health
	if (health < 1)
	{
		active = false;
		return;
	}
}

void Wall::Render()
{
	if (!active) return;
	Rectangle dest{ position.x, position.y, width, height };
	DrawTexturePro(texture, src, dest, origin, 0, WHITE);
	DrawText(TextFormat("%i", health), position.x - 21, position.y + 10, 40, RED);
	//DrawRectangleLinesEx(GetRectangle(), 2.0f, GREEN);  //show collider
}

Rectangle Wall::GetRectangle()
{
	return Rectangle{ position.x - (width-32) / 2, position.y - (height-74) / 2, (width - 32), (height - 74) }; //TODO: too ugly
}

bool Wall::IsActive()
{
	return active;
}

void Wall::OnHit()
{
	if (!IsActive()) return;
	health -= 1;
}

