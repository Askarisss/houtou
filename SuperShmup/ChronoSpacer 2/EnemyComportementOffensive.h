#pragma once
#include "EnemyComportement.h"
#include "Enemy.h"
#include <iostream>
#include <list>

class Enemy;

class EnemyComportementOffensive 
	: public EnemyComportement
{
	private:
		Enemy* enemy;
		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets;
		float shootTimer;
		float shootCooldown;
		int malus = 0;
		float bulletSpeed;
		
	public:
		EnemyComportementOffensive(Enemy* enemy);
		void Update(float dt) override;
		void BeginComportement() override;
		void ShootForward();
};

