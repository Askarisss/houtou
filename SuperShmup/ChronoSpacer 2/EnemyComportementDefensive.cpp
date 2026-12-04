#include "EnemyComportementDefensive.h"

void EnemyComportementDefensive::Update(float dt)
{
	if (enemy->GetPosition() != sf::Vector2f{ 253, 50 }) 
	{
		enemy->MoveTowards(sf::Vector2f{ 253,50 }, dt);
	}
	else 
	{
		//ShootFromRandomSpawner();
	}
}

void EnemyComportementDefensive::BeginComportement()
{
}

void EnemyComportementDefensive::ShootFromRandomSpawner()
{
	switch (rand() % 5)
	{
		case 1:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerEast, sf::Vector2f{ -1,0 }, 150, 0));
			break;

		case 2:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerWest, sf::Vector2f{ 1,0 }, 150, 0));
			break;

		case 3:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerNorth, sf::Vector2f{ 0,1 }, 150, 0));
			break;

		case 4:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerSouth, sf::Vector2f{ 0,-1 }, 150, 0));
			break;

		default:
			bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), bulletSpawnerEast, sf::Vector2f{ -1,0 }, 150, 0));
			break;
	}
}

EnemyComportementDefensive::EnemyComportementDefensive(Enemy* enemy)
	: enemy(enemy)
{
	bullets = enemy->GetAllBulletsPtr();
	bulletSpawnerNorth = { 0, 100 };
}
