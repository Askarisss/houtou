#include "EnemyComportementDefensive.h"
#include <algorithm>

void EnemyComportementDefensive::Update(float dt)
{
	if (enemy->GetPosition().x < windowX/2 -5 || enemy->GetPosition().x > windowX / 2 + 5
		|| enemy->GetPosition().y < 100 - 5 || enemy->GetPosition().y > 100 + 5)
	{
		enemy->MoveTowards(sf::Vector2f{ 253,100 }, dt);
	}
	else 
	{
		shootTimer += dt;
		if (shootTimer >= shootCooldown) 
		{
			shootTimer = 0;
			ShootFromRandomSpawner();
		}
	}
}

void EnemyComportementDefensive::BeginComportement()
{
	if (enemy->IsHealthy() ){
		shootCooldown = 0.55F;
	}
	shootCooldown =shootCooldown- 0.05;
	if (shootCooldown < 0.1) {
		shootCooldown = 0.1;
	}
}

void EnemyComportementDefensive::ShootFromRandomSpawner()
{
	switch (rand() % 5)
	{
		case 1:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerEast, sf::Vector2f{ -1,0 }, std::fmax(bulletSpeed, bulletSpeed * std::log2f(2 + differentielPlayerEnemyDeath)), 0, enemy->GetShieldCollision()));
			break;
			
		case 2:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerWest, sf::Vector2f{ 1,0 }, std::fmax(bulletSpeed, bulletSpeed * std::log2f(2 + differentielPlayerEnemyDeath)), 0, enemy->GetShieldCollision()));
			break;

		case 3:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerNorth, sf::Vector2f{ 0,-1 }, std::fmax(bulletSpeed, bulletSpeed * std::log2f(2 + differentielPlayerEnemyDeath)), 0, enemy->GetShieldCollision()));
			break;

		case 4:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerSouth, sf::Vector2f{ 0,1 }, std::fmax(bulletSpeed, bulletSpeed * std::log2f(2 + differentielPlayerEnemyDeath)), 0, enemy->GetShieldCollision()));
			break;

		default:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerEast, sf::Vector2f{ -1,0 }, std::fmax(bulletSpeed, bulletSpeed * std::log2f(2 + differentielPlayerEnemyDeath)), 0, enemy->GetShieldCollision()));
			break;
	}
}

EnemyComportementDefensive::EnemyComportementDefensive(Enemy* enemy)
	: enemy(enemy)
{
	shootCooldown = 0.55f;
	shootTimer = 0;

	bullets = enemy->GetAllBulletsPtr();
	bulletSpawnerEast = { windowX/2 + 250, windowY/2 };
	bulletSpawnerWest = { windowX/2 - 250, windowY/2 };
	bulletSpawnerNorth = { windowX/2, windowY/2 + 250 };
	bulletSpawnerSouth = { windowX/2, windowY/2 - 250 };
	malus = GetDeathSaveFile("Enemy") - GetDeathSaveFile("Player");
	if (malus < 0) malus = 0;

	bulletSpeed = 150 * (1 + (0.05 * malus));
}
