#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Collision.h"
#include "Utils.h"
#include "BulletStatus.h"

class Bullet
{
private :

	std::shared_ptr<Collision> targetCollision;
	sf::Vector2f position;
	sf::Vector2f direction;
	float speed;
	float acceleration;
	std::unique_ptr<Collision> collision;
	std::shared_ptr<Collision> shieldCollision;
	sf::Color color = sf::Color::Red;

	bool IsBulletOutsideOfTheGameWindow();

public :
	sf::CircleShape shape;
	Bullet(std::shared_ptr<Collision> targetCollision, sf::Vector2f position, sf::Vector2f direction, float speed, float acceleration, std::shared_ptr<Collision> shieldCollision = nullptr, sf::Color color = sf::Color::Red);
	void UpdateBullet(float deltaTime);

	BulletStatus GetBulletStatus();
	sf::Vector2f GetPosition();
	sf::Vector2f GetDirection();

	void SetPosition(sf::Vector2f pos);

};

