#pragma once
#include "Bullet.h"
#include <vector>
#include <list>
#include "Collision.h"
#include <SFML/Graphics.hpp>

enum PaternType{
	Wall,
	Sprinkler,
	Forward

};

class EnemyPatern
{
	private:
		PaternType paternType;
		std::shared_ptr<Collision> playerCollision;
		sf::Vector2f* enemyPosition;
		float difficulty;
		float baseBulletSpeed;
		float duration;

	public:
		EnemyPatern(PaternType paternType, std::shared_ptr<Collision> playerCollision, sf::Vector2f* enemyPosition,float baseBulletSpeed, float difficulty,float duration);
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreatePatern();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateWall();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateForward();
		PaternType GetType();
		float GetDuration();
};

