#pragma once
#include <SFML/Graphics.hpp>
#include "Utils.h"

class Star
{
private:
	sf::ConvexShape shape;
	float size;
	float speed;

public:
	Star(float size, sf::Vector2f position, float speed, int pointsAmount = 5);
	void Update(float dt);
	void Draw(sf::RenderWindow& window);

};

