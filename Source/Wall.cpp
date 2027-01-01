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
	
	DrawTextureEx(texture, { position.x - width / 2, position.y - height / 2 }, 0.0f, scale, RED);
	DrawText(TextFormat("%i", health), position.x-21, position.y+10, 40, RED);
	DrawRectangleLinesEx(GetRectangle(), 2.0f, GREEN);  //show collider
}

Rectangle Wall::GetRectangle() const
{
	return Rectangle{ position.x - width / 2, position.y - height / 2, width, height }; 
}

void Wall::OnHit()
{
	if (!active) return;
	health -= 1;
}

bool Wall::IsActive() const
{
	return active;
}

