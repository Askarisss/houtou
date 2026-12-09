#pragma once
#include <SFML/Graphics.hpp>
class VFXExplosion
{
public :
	VFXExplosion(sf::Vector2f position ,float circleSize, float distance, float duration);
	void update(float dt);
	void draw(sf::RenderWindow& window);
private :
	sf::CircleShape circleShapes[5];
	int nbCircles;
	float circleSize;
	float circlesDistances;
	float duration;
	float timer;
};

