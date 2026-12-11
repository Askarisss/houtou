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
#include "SfxManager.h"
class GameManager
{
private:

	//Gameplay loop (Petit rangement pour toi fabien <3 )
	Player player;
	Enemy enemy;
	State screen = State::Start;
	float defenseCooldown = 20.0f;
	float cooldownTimer;
	bool playerTouched = false;
	float recordingTimer = 0.f;
	float recordingCooldown = 1.5f;
	
	//UI 
	std::vector<Star> stars;
	sf::RenderWindow* window;
	sf::Font font;
	Button menuButtons[2] = { { { (windowX / 2) - 125,600 },ButtonState::Offense,sf::Color(3, 192, 60)},{{(windowX / 2) - 125,750},ButtonState::Quit ,sf::Color(230, 0, 38)}};
	Button finishButtons[2] = { { { (windowX / 2) - 125,600 },ButtonState::Retry ,sf::Color(239, 155, 15) },{ { (windowX / 2) - 125,750 },ButtonState::Quit ,sf::Color(230, 0, 38) } };
	FeedbackShakeValue screenShake;
	
	//List
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> enemyBullets;
	std::list < std::unique_ptr<Bullet>> bulletsToDestroy;
	std::list < std::unique_ptr<sf::Sound>> soundsToDestroy;

	//sound
	bool isRecording;
	SfxManager sfxManager;
	sf::SoundBuffer shieldBlockingsoundBuffer;
	sf::Sound shieldBlockingSound;
	sf::SoundBuffer playerHitSoundBuffer;
	sf::Sound playerHitSound;



public:
	GameManager(sf::RenderWindow& window);
	void Init();
	void Begin();
	void End();
	void GameOver();
	void DestroyBullets();
	void DestroySound();
	void Reset();

	//Update
	void Update(float deltaTime);
	void UpdateDefense(float deltaTime);
	void UpdateOffense(float deltaTime);
	void UpdateMenu(Button buttons[], int length);
	void UpdateBullets(float deltaTime);
	void UpdateRecording(float deltaTime);
	void UpdateSounds();
	//Draw
	void Draw();
	void DrawOffense();
	void DrawDefense();
	void DrawMenu();
	void DrawTextMenu(std::string text, int line);
	void DrawPlayerStat();
	void DrawFinish(std::string title);
	void DrawBullets();

	//sound
	void StartShootSoundRecording();
	void StopShootSoundRecording();

};

