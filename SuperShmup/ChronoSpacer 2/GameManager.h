#pragma once
#include "Player.h"
#include <list>
#include "Bullet.h"
#include "Enemy.h"
#include "DefensiveComportementPlayer.h"
#include <SFML/Audio.hpp>
#include "Utils.h"
#include "Button.h"
#include "ScreenFlash.h"
#include "ScreenFader.h"
#include "FeedbackShakeValue.h"
#include "Save_File.h"
#include "Star.h"
class GameManager
{
private:
	bool isRecording;
	std::vector<Star> stars;

public:
	Player player;
	Enemy enemy;
	FeedbackShakeValue screenShake;
	State screen = State::Start;
	sf::RenderWindow* window;
	sf::Font font;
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
	void UpdateDefense(float deltaTime);
	void UpdateOffense(float deltaTime);
	void DestroyBullets();
	void UpdateMenu(Button buttons[], int length);
	void Reset();
	Button menuButtons[2] = { { { (windowX/2)-125,600 },ButtonState::Offense },{ { (windowX / 2) - 125,750 },ButtonState::Quit ,sf::Color::Red} };
	Button finishButtons[2] = { { { (windowX / 2) - 125,600 },ButtonState::Retry ,sf::Color::Yellow},{ { (windowX / 2) - 125,750 },ButtonState::Quit ,sf::Color::Red } };
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> enemyBullets;
	std::list < std::unique_ptr<Bullet>> bulletsToDestroy;
	void StartShootSoundRecording();
	void StopShootSoundRecording();

};

