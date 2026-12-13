#pragma once
#include "Bullet.h"
#include <vector>
#include <list>
#include "Collision.h"
#include <SFML/Graphics.hpp>
#include "Utils.h"

enum PaternType{
	Wall,
	Sprinkler,
	Forward,
	AK47,
	Chinesse,
	RoundToCenter,
	WallKingWall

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
		int differentielPlayerEnemyDeath = GetDeathSaveFile("Enemy") - GetDeathSaveFile("Player");

	public:
		EnemyPatern(PaternType paternType, std::shared_ptr<Collision> playerCollision, sf::Vector2f* enemyPosition,float baseBulletSpeed, float difficulty,float duration);
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreatePatern();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateWall();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateForward();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateAK47();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateBulletFromSide();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateRoundToCenter();
		std::vector<std::vector<std::unique_ptr<Bullet>>> CreateWallKingWall();
		const PaternType GetType();
		const float GetDuration();
};

