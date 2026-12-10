#pragma once
#include <SFML/Graphics.hpp>
enum class State {
	Start,
	Offense,
	Defense,
	Victory,
	Defeat,
	None,
};

sf::Vector2f normalized(sf::Vector2f vector);

const int windowX = 506;

const int windowY = 900;

const float playerSize = 20.0f;