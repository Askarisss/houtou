#pragma once
#include <SFML/Graphics.hpp>
#include "Utils.h"

enum class ButtonState {
	Offense,
	Quit,
	Retry,
	None
};

class Button
{
public :
	Button(sf::Vector2f pos, ButtonState state);
	Button(sf::Vector2f pos, ButtonState state, sf::Color color);
	ButtonState GetClick(sf::RenderWindow &window);
	void SetPosition(sf::Vector2f pos);
	sf::RectangleShape GetShape();
	sf::Text CreateButtonText(int size, sf::Font& , std::string text,sf::Color);
private :
	sf::RectangleShape shape;
	ButtonState state;
	bool IsMouseInsideAABB(sf::RenderWindow &window);
};

