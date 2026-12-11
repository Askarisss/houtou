#pragma once
#include "Enemy.h"
#include "EnemyComportement.h"
#include <list>
#include <iostream>
#include "Save_File.h"
class Enemy;


class EnemyComportementDefensive
	 : public EnemyComportement
{
	private:
		Enemy* enemy;
		float shootCooldown;
		float shootTimer;
		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets;
		sf::Vector2f bulletSpawnerEast;
		sf::Vector2f bulletSpawnerWest;
		sf::Vector2f bulletSpawnerNorth;
		sf::Vector2f bulletSpawnerSouth;
		int malus = 0;
		float bulletSpeed = 150;
		int differentielPlayerEnemyDeath =  GetDeathSaveFile("Enemy") - GetDeathSaveFile("Player");

	public:
		EnemyComportementDefensive(Enemy* enemy);
		void Update(float dt) override;
		void BeginComportement() override;
		void ShootFromRandomSpawner();
};

