#pragma once
#include <fstream>
#include <SFML/Graphics.hpp>
#include "Utils.h"

int GetDeathSaveFile(std::string variableNameSearched);

void IncrementDeathSaveNumber(std::string variableToIncrement);

std::string GetPath();