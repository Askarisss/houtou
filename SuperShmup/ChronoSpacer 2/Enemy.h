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

		std::list<std::unique_ptr<sf::CircleShape>> residual;
		float residualTimer=0.f;
		float residualDuration=2.5f;
		float fadeTimer = 0.f;
		int indexRainbow = 0;
		sf::Color rainbow[7] = { sf::Color(150, 0, 24),sf::Color(240, 74, 0),sf::Color(255, 215, 0),sf::Color(86, 130, 3),sf::Color(127, 255, 212),sf::Color(0, 112, 187),sf::Color(153, 102, 204)};


		sf::CircleShape eyeIrisShape;
		sf::CircleShape eyePupilShape;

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

		void UpdateResidual(float dt);
		void DrawResidual(sf::RenderWindow& window);

		void UpdateEye();
		void ChangeEyeColor(sf::Color color);
};

