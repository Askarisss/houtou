#pragma once
#include "PlayerComportement.h"
#include "Player.h"
#include "Bullet.h"
#include <list>
class Player;

class OffensiveComportementPlayer 
	: public PlayerComportement
{
public : 
	void DetectInput(float dt) override;
	void Init() override;
	OffensiveComportementPlayer(Player* player);
	Player* player;
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets;
};

