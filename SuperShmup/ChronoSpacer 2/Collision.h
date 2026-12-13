#pragma once
#include <iostream>
#include<SFML/Graphics.hpp>


class Collision
{
	private:
		sf::Vector2f center;
		float radius;

	public:
		Collision(sf::Vector2f center = {0,0}, float radius = 0);
		void MoveCenter(sf::Vector2f newPosition);
		bool IsThereACollision(Collision other);

		float GetRadius();
		sf::CircleShape GetHitBoxShape();
		sf::Vector2f* GetCenterPosition();
};

