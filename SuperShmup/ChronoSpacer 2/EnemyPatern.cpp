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

EnemyPatern::EnemyPatern(PaternType paternType, std::shared_ptr<Collision> playerCollision, sf::Vector2f* enemyPosition, float baseBulletSpeed, float difficulty,float duration):
	paternType(paternType),playerCollision(playerCollision),enemyPosition(enemyPosition),baseBulletSpeed(baseBulletSpeed),difficulty(difficulty),duration(duration)
{
}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreatePatern()
{
	switch (paternType) {
	case PaternType::Wall:
		return CreateWall();
	case PaternType::Forward:
		return CreateForward();
	case PaternType::AK47:
		return CreateAK47();
	case PaternType::Chinesse:
		return CreateOmertaChinoise();
	}
	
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

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateForward()
{
	int rowCount = 20;
	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0;j < rowCount;j++) {
		int randLine =1+( rand() % 3);
		for (int i = 0; i < randLine;i++) {
				smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, *enemyPosition, sf::Vector2f{ 0,1 }, 100, 0))));
		}
		pattern.push_back(std::move(smallPattern));
		smallPattern.clear();
	}
	return pattern;
}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateAK47() {

	int rowCount = 500;
	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0; j < rowCount; j++) {

		float angleChange = rand() % 10;
		int negativ = rand() % 2;

		float finalAngle;
		if (negativ == 0) {
			finalAngle = angleChange;
		}
		else {
			finalAngle = -angleChange;
		}

		float speed = baseBulletSpeed-30 + (rand() % 131);

		smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, *enemyPosition, normalized(sf::Vector2f{ 0 + finalAngle,1 + angleChange }), speed, 0))));

		pattern.push_back(std::move(smallPattern));
		smallPattern.clear();


	}

	return pattern;

}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateOmertaChinoise() {

	int rowCount = 100;
	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0; j < rowCount; j++) {

		int negativ = rand() % 2;

		float speed = baseBulletSpeed - 30 + (rand() % 131);

		int position = rand() % windowY;

		if (negativ == 0) {

			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(0.1, position), sf::Vector2f(1,0), speed, 0))));

		}

		else {

			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(windowX-0.1f, position), sf::Vector2f(-1, 0), speed, 0))));

		}

		

		pattern.push_back(std::move(smallPattern));
		smallPattern.clear();


	}

	return pattern;

}

const PaternType EnemyPatern::GetType()
{
	return paternType;
}

const float EnemyPatern::GetDuration()
{
	return duration;
}
