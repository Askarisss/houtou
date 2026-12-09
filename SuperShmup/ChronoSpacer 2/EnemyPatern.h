#pragma once
#include "Bullet.h"
#include <vector>
#include <list>
#include "Collision.h"
#include <SFML/Graphics.hpp>

enum PaternType{
	Wall,
	Sprinkler

};

class EnemyPatern
{
	private:
		PaternType paternType;
		std::shared_ptr<Collision> playerCollision;
		sf::Vector2f enemyPosition;
		float difficulty;
		float baseBulletSpeed;

	public:
		EnemyPatern(PaternType paternType, std::shared_ptr<Collision> playerCollision, sf::Vector2f enemyPosition,float baseBulletSpeed, float difficulty);
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreatePattern();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateWall();

};

