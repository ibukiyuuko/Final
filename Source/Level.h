#pragma once 
#include <iostream>
#include <string>
#include <fstream>


struct Entity //TODO: they are not using this?
{
	float x, y;

	void LoadLevelFromAFile(const std::string& filename);
};