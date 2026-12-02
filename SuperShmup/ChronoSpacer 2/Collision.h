#pragma once
#include <iostream>
#include<SFML/Graphics.hpp>


class Collision
{
	private:
		sf::Vector2f center;
		float radius;
	public:
		float GetRadius();
		Collision(sf::Vector2f center, float radius);
		bool IsThereACollision(Collision other);
		sf::CircleShape GetHitBoxShape();
};

