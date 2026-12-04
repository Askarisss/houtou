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
		std::shared_ptr<Collision> collision;
		float minPosX;
		float maxPosX;
		float minPosY;
		float maxPosY;
		sf::Vector2f direction;
		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets;
		bool isDead;
	public:
		Enemy(float heathPoint, float speed, float size, float minPosX, float maxPosX, float minPosY, float maxPosY);
		void TakeAHit(int damage = 1);
		void Update(float dt);
		void Draw(sf::RenderWindow& window, bool drawHitbox = false);
		void MovePosition(sf::Vector2f newPosition);
		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> GetAllBulletsPtr();
		bool IsDead();
		std::shared_ptr<Collision> GetCollision();

};

