#include<algorithm>
#include "Background.h"
#include "Window.h"

Background::Background()
{
	for (int i = 0; i < starAmount; i++)
	{
		Star newStar{};

		newStar.initPosition.x = static_cast<float>(GetRandomValue(-150, Window::WIDTH + 150));
		newStar.initPosition.y = static_cast<float>(GetRandomValue(0, Window::HEIGHT));

		//random color?
		newStar.color = SKYBLUE;
		newStar.size = static_cast<float>(GetRandomValue(1, 4) / 2);
		Stars.push_back(newStar);
	}
}

void Background::Update(const float offset)
{
	std::for_each(Stars.begin(), Stars.end(), [offset](auto& star) {
		star.position.x = star.initPosition.x + offset;
		star.position.y = star.initPosition.y;
		});
}

void Background::Render()
{
	std::for_each(Stars.begin(), Stars.end(), [](const auto& star) {
		DrawCircle(static_cast<int>(star.position.x), static_cast<int>(star.position.y), star.size, star.color);
		});
}