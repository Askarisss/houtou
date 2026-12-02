#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Collision.h"



class Bullet
{
private :

	sf::Vector2f position;

	sf::Vector2f direction;

	float speed;

	float acceleration;

	std::unique_ptr<Collision> collision;

public :

	Bullet(sf::Vector2f position, sf::Vector2f direction, float speed, float acceleration);

	void UpdateBullet(float deltaTime);

};

