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

private:
	sf::RectangleShape shape;
	ButtonState state;
	bool IsMouseInsideAABB(sf::RenderWindow& window);

public :
	Button(sf::Vector2f pos, ButtonState state);
	Button(sf::Vector2f pos, ButtonState state, sf::Color color);
	sf::Text CreateButtonText(int size, sf::Font& , std::string text,sf::Color);

	ButtonState GetClick(sf::RenderWindow& window);
	sf::RectangleShape GetShape();

	void SetPosition(sf::Vector2f pos);
};

