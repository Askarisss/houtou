#include "EnemyComportementOffensive.h"

EnemyComportementOffensive::EnemyComportementOffensive(Enemy* enemy)
	: enemy(enemy)
{
	bullets = enemy->GetAllBulletsPtr();
	shootTimer = 0;
	shootCooldown = 0.3f;
	malus = GetDeathSaveFile("Player");
	bulletSpeed = 100 * (1 + (0.05 * malus));
}

void EnemyComportementOffensive::Update(float dt)
{
	if (enemy->GetPosition().x > enemy->GetMaxPosX())
	{
		enemy->SetDirectionX(-1);
	}
	if (enemy->GetPosition().x < enemy->GetMinPosX())
	{
		enemy->SetDirectionX(1);
	}
	if (enemy->GetPosition().y > enemy->GetMaxPosY())
	{
		enemy->SetDirectionY(-1);
	}
	if (enemy->GetPosition().y < enemy->GetMinPosY())
	{
		enemy->SetDirectionY(1);
	}

	enemy->MovePosition(enemy->GetPosition() + (enemy->GetDirection() * enemy->GetSpeed() * dt));




	shootTimer += dt;

	if (shootTimer >= shootCooldown) 
	{
		shootTimer = 0;
		ShootForward();
	}
}

void EnemyComportementOffensive::BeginComportement()
{
	enemy->SetDirectionX(1);
	enemy->SetDirectionY(1);
}

void EnemyComportementOffensive::ShootForward()
{
	bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), enemy->GetPosition(), sf::Vector2f{0,1}, bulletSpeed, 0));
}

