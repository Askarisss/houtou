#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.h"

class Enemy
{
	private:
		float healthPoint;
		float speed;
		sf::CircleShape shape;
		sf::Vector2f position;
		Collision collision;
	public:
		Enemy(float heathPoint, float speed, float size);
		void TakeAHit();
		void Update();
		void Draw(sf::RenderWindow& window);
		void MovePosition(sf::Vector2f newPosition);

};

