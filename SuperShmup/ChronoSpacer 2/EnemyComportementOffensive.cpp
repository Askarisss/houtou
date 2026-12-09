#include "EnemyComportementOffensive.h"

EnemyComportementOffensive::EnemyComportementOffensive(Enemy* enemy)
	: enemy(enemy)
{
	bullets = enemy->GetAllBulletsPtr();
	shootTimer = 0;
	shootCooldown = 0.3	f;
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

	if (shootTimer >= shootCooldown && canShoot) 
	{
		if (it == bulletsToSpawn.end()) {
			bulletsToSpawn = patterns[0].CreateWall();
			it = bulletsToSpawn.begin();
		}
		shootTimer = 0;
		ShootForward();
		it++;
	}
}

void EnemyComportementOffensive::BeginComportement()
{
	patterns.clear();
	patterns.push_back(EnemyPatern(PaternType::Wall, enemy->GetPlayerCollision(), enemy->GetPosition(), 100, 1));
	it = bulletsToSpawn.begin();
	enemy->SetDirectionX(1);
	enemy->SetDirectionY(1);
	canShoot = true;
}

void EnemyComportementOffensive::ShootForward()
{
	std::vector<std::unique_ptr<Bullet>>::iterator jt = it->begin();
	while (jt != it->end()) {
		bullets->push_front(std::move((*jt)));
		jt++;
	}
	//std::vector<std::unique_ptr<Bullet>>  spawn = bulletsToSpawn.at(0);
	
	//bullets->push_front()
	//bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), enemy->GetPosition(), sf::Vector2f{0,1}, 100, 0));
}

