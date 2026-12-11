#include "EnemyComportementOffensive.h"
#include <algorithm>

EnemyComportementOffensive::EnemyComportementOffensive(Enemy* enemy)
	: enemy(enemy)
{
	bullets = enemy->GetAllBulletsPtr();
	shootTimer = 0;
	shootCooldown = 0.3f;
	malus = GetDeathSaveFile("Player");
	bulletSpeed = 100 * (1 + (0.05f * malus));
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
	switchPaternTimer += dt;
	if (switchPaternTimer > switchPaternCooldown && switchPaternCooldown>0) {
		canShoot = true;
		switchPaternTimer = 0;
		switchPaternCooldown = 0;
		while (currentPaternIndex == paternDone) {
			currentPaternIndex = rand() % patterns.size();
		}
		std::cout << currentPaternIndex << std::endl;
		bulletsToSpawn = patterns[currentPaternIndex].CreatePatern();
		it = bulletsToSpawn.begin();
		paternDone = currentPaternIndex;
	}

	if (shootTimer >= shootCooldown && canShoot) 
	{
		if (it == bulletsToSpawn.end()) {
			canShoot = false;
			switchPaternCooldown = std::fmin(1.f, std::fmax(6.f, (3.f * std::log2(1 + differentielPlayerEnemyDeath))));
			switchPaternTimer = 0;
		}
		else {
			shootTimer = 0;
			shootCooldown = patterns[currentPaternIndex].GetDuration();
			ShootForward();
			it++;
		}
	}
}

void EnemyComportementOffensive::BeginComportement()
{
	patterns.clear();
	patterns.push_back(EnemyPatern(PaternType::Wall, enemy->GetPlayerCollision(), enemy->GetPositionPtr(), std::fmax(60/1.5f, (60 * std::log2f(1.f * differentielPlayerEnemyDeath))), 1.f, 2.f));
	patterns.push_back(EnemyPatern(PaternType::Forward, enemy->GetPlayerCollision(), enemy->GetPositionPtr(), std::fmax(100/1.5f, (100 * std::log2f(1.f * differentielPlayerEnemyDeath))), 1.f,0.4f));
	patterns.push_back(EnemyPatern(PaternType::AK47, enemy->GetPlayerCollision(), enemy->GetPositionPtr(), std::fmax(100, (100/1.5f * std::log2f(1.f * differentielPlayerEnemyDeath))), 1.f, 0.02f));
	patterns.push_back(EnemyPatern(PaternType::Chinesse, enemy->GetPlayerCollision(), enemy->GetPositionPtr(), std::fmax(100, (100/1.5f * std::log2f(1.f * differentielPlayerEnemyDeath))), 1.f, 0.05f));
	patterns.push_back(EnemyPatern(PaternType::RoundToCenter, enemy->GetPlayerCollision(), enemy->GetPositionPtr(), std::fmax(100 / 1.5f, (100 * std::log2f(1.f * differentielPlayerEnemyDeath))), 1.f, 0.3f));
	patterns.push_back(EnemyPatern(PaternType::WallKingWall, enemy->GetPlayerCollision(), enemy->GetPlayerCollision()->GetCenterPosition(), std::fmax(100/1.5f, (100 * std::log2f(1.f * differentielPlayerEnemyDeath))), 1.f, 3.f));

	currentPaternIndex = rand() % patterns.size();
	paternDone = currentPaternIndex;
	bulletsToSpawn = patterns[currentPaternIndex].CreatePatern();
	shootCooldown = patterns[currentPaternIndex].GetDuration();
	it = bulletsToSpawn.begin();
	enemy->SetDirectionX(1);
	enemy->SetDirectionY(1);
	canShoot = true;
}

void EnemyComportementOffensive::ShootForward()
{
	std::vector<std::unique_ptr<Bullet>>::iterator jt = it->begin();
	while (jt != it->end()) {
		if (patterns[currentPaternIndex].GetType() == PaternType::Forward) {
			(*jt)->SetPosition(enemy->GetPosition());
		}
		else if (patterns[currentPaternIndex].GetType() == PaternType::AK47) {
			(*jt)->SetPosition(enemy->GetPosition());
		}
		bullets->push_front(std::move((*jt)));
		jt++;
		
	}
	//std::vector<std::unique_ptr<Bullet>>  spawn = bulletsToSpawn.at(0);
	
	//bullets->push_front()
	//bullets->push_front(std::make_unique<Bullet>(enemy->GetPlayerCollision(), enemy->GetPosition(), sf::Vector2f{0,1}, 100, 0));
}

