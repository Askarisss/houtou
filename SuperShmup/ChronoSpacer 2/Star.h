#pragma once
#include <SFML/Graphics.hpp>

class Star
{
private:
	sf::ConvexShape shape;
	float size;

public:
	Star(float size, sf::Vector2f position);
	void Draw(sf::RenderWindow& window);

};

