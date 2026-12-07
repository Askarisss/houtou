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
	void Begin() override;
	void End() override;
	OffensiveComportementPlayer(Player* player);
	Player* player;
	void Draw(sf::RenderWindow& window);

private:

	float bulletCooldown = 0.3f;

	float bulletCooldownTimer;

	sf::Sound ShootSound;
	
};

