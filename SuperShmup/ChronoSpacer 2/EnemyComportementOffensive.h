#pragma once
#include "EnemyComportement.h"
#include "Enemy.h"
class Enemy;

class EnemyComportementOffensive 
	: public EnemyComportement
{
	private:
		Enemy* enemy;
		
	public:
		EnemyComportementOffensive(Enemy* enemy);
		void Update(float dt) override;
};

