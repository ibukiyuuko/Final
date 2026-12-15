#pragma once
#include<iostream>
#include "raylib.h"
#include "vector"

struct Resources 
{
	//void Load();
	//void Unload();

	std::vector<Texture2D> shipTextures;
	Texture2D alienTexture;
	Texture2D barrierTexture;
	Texture2D laserTexture;

	Resources() {
		std::cout << "Yay"; // yes
		alienTexture = LoadTexture("./Assets/Alien.png");
		barrierTexture = LoadTexture("./Assets/Barrier.png");
		shipTextures.push_back(LoadTexture("./Assets/Ship1.png"));
		shipTextures.push_back(LoadTexture("./Assets/Ship2.png"));
		shipTextures.push_back(LoadTexture("./Assets/Ship3.png"));
		laserTexture = LoadTexture("./Assets/Laser.png");
	}

	~Resources() {
		shipTextures.clear();
		UnloadTexture(alienTexture);
		UnloadTexture(barrierTexture);
		UnloadTexture(laserTexture);
	}

};