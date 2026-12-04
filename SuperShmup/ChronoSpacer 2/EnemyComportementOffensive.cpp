#include "EnemyComportementOffensive.h"

EnemyComportementOffensive::EnemyComportementOffensive(Enemy* enemy)
	: enemy(enemy)
{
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
}
