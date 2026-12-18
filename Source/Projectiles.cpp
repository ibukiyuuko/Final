#include "Projectiles.h"

Projectiles::Projectiles(Texture2D texture) : texture(texture)
{
	//group.emplace_back(Projectile{ type, pos });
}

void Projectiles::Update()
{
	std::erase_if(group, [](auto& pjt) {
		return !pjt.active;
		});

	for(auto& pjt : group)
	{
		pjt.position.y -= pjt.speed;

		// UPDATE LINE POSITION
		pjt.lineStart.y = pjt.position.y - 15;
		pjt.lineEnd.y = pjt.position.y + 15;

		pjt.lineStart.x = pjt.position.x;
		pjt.lineEnd.x = pjt.position.x;

		if (pjt.position.y < 0 || pjt.position.y > 1500) //TODO: what is 1500
		{
			pjt.active = false;
		}
	}
}

void Projectiles::Render()
{
	//DrawCircle((int)position.x, (int)position.y, 10, RED);
	for (auto& pjt : group)
	{
		Rectangle dest{ pjt.position.x, pjt.position.y,50,50 };
		DrawTexturePro(texture, src, dest, origin, 0, WHITE);
	}
}

void Projectiles::Spawn(EntityType type, Vector2 pos)
{
	auto newspeed = (type == EntityType::ENEMY_PROJECTILE) ? -originSpeed : originSpeed;
	group.emplace_back(Projectile{ type, pos, newspeed });
}

