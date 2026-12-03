#pragma once
#include "Player.h"
#include <list>
#include "Bullet.h"
class GameManager
{
public:
	Player player;
	sf::RenderWindow* window;
	GameManager(sf::RenderWindow& window);
	void Init();
	void GameOver();
	void UpdateBullets();
	void Draw();
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> enemyBullets;
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> playerBullets;
};

