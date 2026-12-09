#pragma once
#include <SFML/Graphics.hpp>

enum class FadeState : uint8_t {
	FadeIn,
	Fadeout
};

class ScreenFader
{
public :
	static void init();
	static void update(float dt);
	static void draw(sf::RenderWindow& window);
	static void fadeIn(float duration, sf::Color color);
	static void fadeOut(float duration);
private :
	static float fadeDuration;
	static float fadeTimer;
	static sf::Color fadeColor;
	static sf::RectangleShape rectShape;
	static FadeState fadestate;
};

