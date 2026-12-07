#pragma once
#include <SFML/Graphics.hpp>
#include "Utils.h"
class Button
{
public :
	Button(sf::Vector2f pos, State state);
	Button(sf::Vector2f pos, State state, sf::Color color);
	State GetClick(sf::RenderWindow &window);
	void SetPosition(sf::Vector2f pos);
	sf::RectangleShape GetShape();
private :
	sf::RectangleShape shape;
	State state;
	bool IsMouseInsideAABB(sf::RenderWindow &window);
};

