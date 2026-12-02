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
		void MoveCenter(sf::Vector2f newPosition);
		Collision(sf::Vector2f center = {0,0}, float radius = 0);
		bool IsThereACollision(Collision other);
		sf::CircleShape GetHitBoxShape();
};

