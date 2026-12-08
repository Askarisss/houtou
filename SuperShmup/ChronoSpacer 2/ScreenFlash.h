#pragma once
#include <SFML/Graphics.hpp>
class ScreenFlash
{
public :
	static void init();
	static void update(float dt);
	static void draw(sf::RenderWindow& window);
	static void flashStart(float duration, sf::Color color);

private :
	static float flashDuration;
	static float flashTimer;
	static sf::Color flashcolor;
	static sf::RectangleShape rectShape;
};

