#include "EnemyPatern.h"
#include "Utils.h"
/*EnemyPatern::EnemyPatern(PaternType paternType)
	:paternType(paternType)
{
	if (paternType == Sprinkler) 
	{
		sf::Vector2f spawnerPosition = enemyPosition;
		std::vector<std::unique_ptr<Bullet>> newBullets;

		
		std::unique_ptr<Bullet> newBullet = std::make_unique<Bullet>(Bullet(playerCollision, spawnerPosition, {0,-1}, baseBulletSpeed, 0));


		newBullets.push_back(newBullet);

		bulletsToShoot.push_back( newBullets );
	}
}*/

EnemyPatern::EnemyPatern(PaternType paternType, std::shared_ptr<Collision> playerCollision, sf::Vector2f enemyPosition, float baseBulletSpeed, float difficulty):
	paternType(paternType),playerCollision(playerCollision),enemyPosition(enemyPosition),baseBulletSpeed(baseBulletSpeed),difficulty(difficulty)
{
}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreatePattern()
{
	return CreateWall();
}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateWall()
{
	int rowCount = 10;
	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0;j < rowCount;j++) {
		offset = (offset + 1) % 2;
		for (int i = 0; i < windowX / 15;i++) {
			if ((i + offset) % 2 == 0) {
				smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet( playerCollision, {i*windowX/15.f,0.f}, sf::Vector2f{0,1}, 100, 0))));
			}
		}
		pattern.push_back(std::move(smallPattern));
		smallPattern.clear();
	}
	return pattern;
}
