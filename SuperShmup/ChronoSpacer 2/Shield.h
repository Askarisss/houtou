#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Collision.h"
#include "Utils.h"


class Shield
{
private:

	sf::Vector2f position;

	std::shared_ptr<Collision> collision;

	sf::Color color = sf::Color::Yellow;

	float Xsize = 50.f;

	float Ysize = 6.f;

	sf::Vector2f playerPosition = sf::Vector2f(0, 0);

	float distanceShieldPlayer = 40.f;


public :
	sf::RectangleShape shape;
	Shield();

	void shieldBegin(sf::Vector2f playerPos);

	void GoLeft();

	void GoRight();

	void GoUp();

	void GoDown();

	void Draw();

	std::shared_ptr<Collision> GetCollision();




};

