#pragma once
#include "PlayerComportement.h"
#include "Player.h"
#include "Bullet.h"
#include <list>
#include "Shield.h"

class Player;

class DefensiveComportementPlayer
	: public PlayerComportement
{
public:
	void DetectInput(float dt) override;
	void Draw(sf::RenderWindow& window) override;
	void Init() override;
	void Begin() override;
	void End() override;
	DefensiveComportementPlayer(Player* player);
	Player* player;
	std::unique_ptr<Shield> shield;


	


};