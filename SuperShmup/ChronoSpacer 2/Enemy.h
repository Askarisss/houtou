#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.h"
#include "Bullet.h"
#include <list>
#include "EnemyComportementOffensive.h"
#include "EnemyComportementDefensive.h"
#include "Save_File.h"

class Enemy
{
	private:
		float healthPoint;
		float maxHealthPoint;
		float speed;
		sf::CircleShape shape;
		sf::Vector2f position = { 0,0 };
		std::shared_ptr<Collision> collision;
		float minPosX;
		float maxPosX;
		float minPosY;
		float maxPosY;
		sf::Vector2f direction;
		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets;
		bool isDead;
		std::unique_ptr<EnemyComportement> currentComportement;
		std::unique_ptr<EnemyComportement> inactiveComportement;
		std::shared_ptr<Collision> playerCollision;
		std::shared_ptr<Collision> shieldCollision;

		float flashDuration;
		float flashTimer;
		sf::Color flashcolor;


	public:
		Enemy(float heathPoint, float speed, float size, float minPosX, float maxPosX, float minPosY, float maxPosY);
		void TakeAHit(float damage = 1);
		void Update(float dt);
		void Draw(sf::RenderWindow& window, bool drawHitbox = false);
		void MovePosition(sf::Vector2f newPosition);
		bool IsDead();
		void SetPlayerCollision(std::shared_ptr<Collision> newPlayerCollision, std::shared_ptr<Collision> newShieldCollision = nullptr);
		void MoveTowards(sf::Vector2f target, float dt);
		void ChangeComportement(bool isNewComportementOffense);
		void SwitchComportement();
		void Reset(float newHealthPoints, float newSpeed);
		bool IsHealthy();

		std::shared_ptr<std::list<std::unique_ptr<Bullet>>> GetAllBulletsPtr();
		std::shared_ptr<Collision> GetCollision();
		float GetMaxPosX();
		float GetMinPosX();
		float GetMaxPosY();
		float GetMinPosY();
		sf::Vector2f GetPosition();
		sf::Vector2f* GetPositionPtr();
		float GetSpeed();
		sf::Vector2f GetDirection();
		void SetDirectionX(float newX);
		void SetDirectionY(float newY);
		std::shared_ptr<Collision> GetPlayerCollision();
		std::shared_ptr<Collision> GetShieldCollision();
		EnemyComportement* GetCurrentComportement();



		void updateFlash(float dt);
		void flashStart(float duration);

};

