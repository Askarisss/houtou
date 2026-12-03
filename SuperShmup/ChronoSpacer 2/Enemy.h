#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.h"
#include "Bullet.h"
#include <list>

class Enemy
{
	private:
		float healthPoint;
		float speed;
		sf::CircleShape shape;
		sf::Vector2f position;
		Collision collision;
		float minPosX;
		float maxPosX;
		float minPosY;
		float maxPosY;
		bool isGoingRight;
		bool isGoingUp;
		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets;
		bool isDead;
	public:
		Enemy(float heathPoint, float speed, float size, float minPosX, float maxPosX, float minPosY, float maxPosY);
		void TakeAHit(int damage = 1);
		void Update();
		void Draw(sf::RenderWindow& window, bool drawHitbox = false);
		void MovePosition(sf::Vector2f newPosition);
		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> GetAllBulletsPtr();
		bool IsDead();

};

