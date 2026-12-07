#pragma once
#include "Player.h"
#include <list>
#include "Bullet.h"
#include "Enemy.h"
#include "DefensiveComportementPlayer.h"
#include "Utils.h"
#include "Button.h"

class GameManager
{
public:
	Player player;
	Enemy enemy;
	State screen = State::Start;
	sf::RenderWindow* window;
	float defenseCooldown =20.0f;
	float cooldownTimer;
	bool playerTouched = false;
	GameManager(sf::RenderWindow& window);
	void Init();
	void Begin();
	void End();
	void GameOver();
	void UpdateBullets(float deltaTime);
	void Draw();
	void DrawOffense();
	void DrawDefense();
	void DrawMenu();
	void DrawFinish(std::string title);
	void DrawBullets();
	void Update(float deltaTime);
	void UpdateFinish();
	void UpdateDefense(float deltaTime);
	void UpdateOffense(float deltaTime);
	void DestroyBullets();
	void UpdateMenu();
	void Reset();
	Button menuButtons[2] = { { { (windowX/2)-125,600 },State::Offense },{ { (windowX / 2) - 125,750 },State::Defense ,sf::Color::Red} };
	Button finishButtons[2] = { { { (windowX / 2) - 125,600 },State::Offense ,sf::Color::Yellow},{ { (windowX / 2) - 125,750 },State::Defense ,sf::Color::Red } };
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> enemyBullets;
	std::list < std::unique_ptr<Bullet>> bulletsToDestroy;

};

