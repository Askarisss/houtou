#pragma once
#include "Enemy.h"

class EnemyComportementDefensive
	:EnemyComportement
{
	private:
		Enemy* enemy;

	public:
		void Update(float dt) override;
		void BeginComportement() override;
};

