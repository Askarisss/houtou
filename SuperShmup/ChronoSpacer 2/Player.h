#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "PlayerComportement.h"
#include "OffensiveComportementPlayer.h"
#include "DefensiveComportementPlayer.h"
#include "Collision.h"
#include <list>
#include "Bullet.h"
#include "Save_File.h"

class Player
{
private:
	sf::Vector2f position;
	float runSpeed;
	float walkSpeed;
	std::shared_ptr<Collision> collision;
	std::list<std::unique_ptr<Bullet>> bullets;
	sf::SoundBufferRecorder shootBufferRecorder;
	sf::SoundBuffer shootSoundBuffer;
	sf::Sound shootSound;
	int malus = 0;
	std::unique_ptr<PlayerComportement> offense;
	std::unique_ptr<PlayerComportement> defense;
	std::list<std::unique_ptr<sf::Sound>> sounds;
	int differentielPlayerEnemyDeath = GetDeathSaveFile("Enemy") - GetDeathSaveFile("Player");

public:
	std::shared_ptr<Collision> enemyCollision;
	sf::CircleShape shape;
	PlayerComportement* comportement;
	Player(sf::Vector2f pos, float runSpeed, float WalkSpeed);
	sf::Vector2f GetPosition();
	float GetRunSpeed();
	float GetWalkSpeed();
	void SetEnemy(std::shared_ptr<Collision> newEnemyCollision);
	void SetPosition(sf::Vector2f pos);
	void ChangeComportement(bool isOffensive);
	void Update(float dt);
	void Draw(sf::RenderWindow& window, bool drawHitbox = false);
	std::shared_ptr<Collision> GetShield();
	std::list<std::unique_ptr<Bullet>>& GetAllBulletsRef();
	void Init();
	std::shared_ptr<Collision> GetCollision();
	void StartShootSoundRecording();
	void StopShootSoundRecording();
	sf::Sound& GetShootSound();
	void Reset();

	std::list<std::unique_ptr<sf::Sound>>& GetAllSoundsRef();
	
};

