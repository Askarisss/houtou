#pragma once
#include "PlayerComportement.h"
#include "Player.h"

class Player;

class OffensiveComportementPlayer 
	: public PlayerComportement
{
public : 
	void DetectInput(float dt) override;
	OffensiveComportementPlayer(Player* player);
	Player* player;
};

