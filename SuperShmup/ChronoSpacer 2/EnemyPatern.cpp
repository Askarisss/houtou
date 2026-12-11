#include "EnemyPatern.h"
#include "Utils.h"
#include <algorithm>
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
	case PaternType::RoundToCenter:
		return CreateRoundToCenter();
	case PaternType::WallKingWall:
		return CreateWallKingWall();
	}
	
}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateWall()
{
	int baseRowCount = 5;
	int rowCount = baseRowCount * std::log2(1 + differentielPlayerEnemyDeath);
	rowCount = std::max(baseRowCount, rowCount);

	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0;j < rowCount;j++) {
		offset = (offset + 1) % 2;
		for (int i = 0; i < windowX / 15;i++) {
			if ((i + offset) % 2 == 0) {
				smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet( playerCollision, {i*windowX/15.f,0.f}, sf::Vector2f{0,1}, baseBulletSpeed, 0))));
			}
		}
		pattern.push_back(std::move(smallPattern));
		smallPattern.clear();
	}
	return pattern;
}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateForward()
{
	int baseRowCount = 20;
	int rowCount = baseRowCount * std::log2(1 + differentielPlayerEnemyDeath);
	rowCount = std::max(baseRowCount, rowCount);

	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0;j < rowCount;j++) {
		int randLine = 3;
		randLine += 1;

		for (int i = 0; i < randLine;i++) {
				smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f((*enemyPosition).x - (i * windowX/25), (*enemyPosition).y), sf::Vector2f{0,1}, baseBulletSpeed, 0))));
		}
		pattern.push_back(std::move(smallPattern));
		smallPattern.clear();
	}
	return pattern;
}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateAK47() {

	int baseRowCount = 200;
	int rowCount = baseRowCount * std::log2(1 + differentielPlayerEnemyDeath);
	rowCount = std::max(baseRowCount, rowCount);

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

	int baseRowCount = 50;
	int rowCount = baseRowCount * std::log2(1 + differentielPlayerEnemyDeath);
	rowCount = std::max(baseRowCount, rowCount);

	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0; j < rowCount; j++) {

		int negativ = rand() % 2;

		float speed = baseBulletSpeed/2 - 30 + (rand() % 131);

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

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateRoundToCenter() {

	int baseRowCount = 30;
	int rowCount = baseRowCount * std::log2(1 + differentielPlayerEnemyDeath);
	rowCount = std::max(baseRowCount, rowCount);

	int offset = 0;

	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;

	for (int j = 0; j < rowCount; j++) {

		int side = rand() % 4;

		if (side == 0) {
			//Left

			float angle = ((rand() % 200));

			angle = (angle - 100) / 100;

			sf::Vector2f normalizedAngle = normalized(sf::Vector2f(1, angle));

			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(0.1f,static_cast<float>(rand() % windowY)), normalizedAngle, baseBulletSpeed, 0))));
		}

		else if (side == 1) {
			//Right

			float angle = ((rand() % 200));

			angle = (angle - 100) / 100;

			sf::Vector2f normalizedAngle = normalized(sf::Vector2f(-1, angle));

			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(windowX-0.1f, static_cast<float>(rand() % windowY)), normalizedAngle, baseBulletSpeed, 0))));
		}

		else if (side == 2) {
			//Up

			float angle = ((rand() % 200));

			angle = (angle - 100) / 100;

			sf::Vector2f normalizedAngle = normalized(sf::Vector2f(angle, 1));

			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(static_cast<float>(rand() % windowX) , 0.1f), normalizedAngle, baseBulletSpeed, 0))));
		}

		else if (side == 3) {
			//Down

			float angle = ((rand() % 200));

			angle = (angle - 100) / 100;

			sf::Vector2f normalizedAngle = normalized(sf::Vector2f(angle, -1));

			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(static_cast<float>(rand() % windowX), windowY -0.1f), normalizedAngle, baseBulletSpeed, 0))));
		}

		int isThereExplosion = rand() % 4;

		if (isThereExplosion == 0) {

			int posX = rand() % windowX;

			int posY = rand() % windowY;

			sf::Vector2f position = sf::Vector2f(posX, posY);

			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, position, normalized(sf::Vector2f(0,-1)), baseBulletSpeed, 0))));
			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, position, normalized(sf::Vector2f(1, -0.5f)), baseBulletSpeed, 0))));
			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, position, normalized(sf::Vector2f(-1, -0.5f)), baseBulletSpeed, 0))));
			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, position, normalized(sf::Vector2f(0.5f, 1)), baseBulletSpeed, 0))));
			smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, position, normalized(sf::Vector2f(-0.5f, 1)), baseBulletSpeed, 0))));

		}


		pattern.push_back(std::move(smallPattern));
		smallPattern.clear();


	}

	return pattern;

}

std::vector<std::vector<std::unique_ptr<Bullet>>> EnemyPatern::CreateWallKingWall()
{
	int baseRowCount = 2;
	int rowCount = baseRowCount * std::log2(1 + differentielPlayerEnemyDeath);
	rowCount = std::max(baseRowCount, rowCount);

	int offset = 0;
	std::vector<std::vector<std::unique_ptr<Bullet>>> pattern = std::vector<std::vector<std::unique_ptr<Bullet>>>();
	std::vector<std::unique_ptr<Bullet>> smallPattern;
	for (int j = 0; j < rowCount; j++) {
		
		int horiOrVerti = rand() % 2;

		if (horiOrVerti == 0) {
			//Hori

			int ballNotSpawn = rand() % 45;

			int leftOrRight = rand() % 2; 

			if (leftOrRight == 0) {
				//Left

				for (int i = 0; i < 45; i++) {

					if (i != ballNotSpawn && i != ballNotSpawn - 1 && i != ballNotSpawn + 1 && i != ballNotSpawn + 2) {

						smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(0.1, 20*i), sf::Vector2f(1, 0), baseBulletSpeed/3, 0))));

					}

				}

			}

			else {
				//right

				for (int i = 0; i < 45; i++) {

					if (i != ballNotSpawn && i != ballNotSpawn - 1 && i != ballNotSpawn + 1 && i != ballNotSpawn + 2) {

						smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(windowX - 0.1f, 20 * i), sf::Vector2f(-1, 0), baseBulletSpeed/3, 0))));

					}

				}
			}

		}

		else {
			//Vertical

			int ballNotSpawn = rand() % 21;

			int upOrDown = rand() % 2;

			if (upOrDown == 0) {
				//Up

				for (int i = 0; i < 21; i++) {

					if (i != ballNotSpawn && i != ballNotSpawn - 1 && i != ballNotSpawn + 1 && i != ballNotSpawn + 2) {

						smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(i * 25, 0.1f), sf::Vector2f(0, 1), baseBulletSpeed/3, 0))));

					}

				}

			}

			else {
				//Down

				for (int i = 0; i < 21; i++) {

					if (i != ballNotSpawn && i != ballNotSpawn - 1 && i != ballNotSpawn + 1 && i != ballNotSpawn + 2) {

						smallPattern.push_back(std::move(std::make_unique<Bullet>(Bullet(playerCollision, sf::Vector2f(i * 25, windowY-0.1f), sf::Vector2f(0, -1), baseBulletSpeed/3, 0))));

					}

				}


			}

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
