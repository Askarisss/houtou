#pragma once
#include "EnemyComportement.h"
#include "Enemy.h"
#include <iostream>
#include <list>
#include "EnemyPatern.h"
#include "Save_File.h"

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
		int currentPaternIndex = 0;
		float bulletSpeed;
		std::vector<EnemyPatern> patterns;
		std::vector<std::vector<std::unique_ptr<Bullet>>> bulletsToSpawn;
		std::vector<std::vector<std::unique_ptr<Bullet>>>::iterator it;
		bool canShoot=false;
		int differentielPlayerEnemyDeath =  GetDeathSaveFile("Enemy") - GetDeathSaveFile("Player");
		int paternDone = -1;
		float switchPaternTimer = 0.f;
		float switchPaternCooldown =0.f;

	public:
		EnemyComportementOffensive(Enemy* enemy);
		void Update(float dt) override;
		void BeginComportement() override;
		void ShootForward();

};

