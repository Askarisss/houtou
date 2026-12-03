#pragma once
#include "Player.h"
#include <list>
#include "Bullet.h"
#include "Enemy.h"

enum class Screen {
	StartScreen,
	GameScreen,
	VictoryScreen,
	DefeatScreen
};


class GameManager
{
public:
	Player player;
	Enemy enemy;
	Screen screen = Screen::GameScreen;
	sf::RenderWindow* window;
	GameManager(sf::RenderWindow& window);
	void Init();
	void GameOver();
	void UpdateBullets(float deltaTime);
	void Draw();
	void DrawBullets();
	void Update(float deltaTime);
	void DestroyBullets();
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> enemyBullets;
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> playerBullets;
	std::list < std::unique_ptr<Bullet>> bulletsToDestroy;
};

