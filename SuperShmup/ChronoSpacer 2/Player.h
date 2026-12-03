#pragma once
#include <SFML/Graphics.hpp>
#include "PlayerComportement.h"
#include "OffensiveComportementPlayer.h"
#include "Collision.h"

class Player
{
private:
	sf::Vector2f position;
	float runSpeed;
	float walkSpeed;
	std::unique_ptr<PlayerComportement> comportement;
	std::shared_ptr<Collision> collision;

public:
	sf::CircleShape shape;
	Player(sf::Vector2f pos, float runSpeed, float WalkSpeed);
	sf::Vector2f GetPosition();
	float GetRunSpeed();
	float GetWalkSpeed();
	void SetPosition(sf::Vector2f pos);
	void ChangeComportement(std::unique_ptr<PlayerComportement> newComportement);
	void Update(float dt);
	std::shared_ptr<Collision> GetCollision();


};

