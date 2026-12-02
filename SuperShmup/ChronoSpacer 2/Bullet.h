#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Collision.h"
#include "Utils.h"


enum class Status;



class Bullet
{
private :

	std::shared_ptr<Collision> targetCollision;

	sf::Vector2f position;

	sf::Vector2f direction;

	float speed;

	float acceleration;

	std::unique_ptr<Collision> collision;

	bool IsBulletOutsideOfTheGameWindow();

public :

	sf::CircleShape shape;

	sf::Color color;

	Bullet(std::shared_ptr<Collision> targetCollision, sf::Vector2f position, sf::Vector2f direction, float speed, float acceleration);

	void UpdateBullet(float deltaTime);

	Status GetBulletStatus();

};

