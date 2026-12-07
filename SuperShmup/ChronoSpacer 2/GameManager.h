#pragma once
#include "Player.h"
#include <list>
#include "Bullet.h"
#include "Enemy.h"
#include "DefensiveComportementPlayer.h"
#include <SFML/Audio.hpp>

enum class State {
	Start,
	Offense,
	Defense,
	Victory,
	Defeat
};


class GameManager
{
private:
	sf::SoundBufferRecorder SoundRecorder;
	sf::SoundBuffer ShootSound;
	bool isRecording;

public:
	Player player;
	Enemy enemy;
	State screen = State::Offense;
	sf::RenderWindow* window;
	float defenseCooldown =20.0f;
	float cooldownTimer;
	bool playerTouched = false;
	//std::shared_ptr<DefensiveComportementPlayer> defensivePlayer;
	//std::shared_ptr<OffensiveComportementPlayer> offensivePlayer;
	GameManager(sf::RenderWindow& window);
	void Init();
	void Begin();
	void End();
	void GameOver();
	void UpdateBullets(float deltaTime);
	void Draw();
	void DrawOffense();
	void DrawDefense();
	void DrawBullets();
	void Update(float deltaTime);
	void UpdateDefense(float deltaTime);
	void UpdateOffense(float deltaTime);
	void DestroyBullets();
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> enemyBullets;
	std::list < std::unique_ptr<Bullet>> bulletsToDestroy;
	void StartShootSoundRecording();
	void StopShootSoundRecording();

};

