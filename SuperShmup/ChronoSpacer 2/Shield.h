#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Collision.h"
#include "Utils.h"


class Shield
{

	sf::RectangleShape shape;

	sf::Vector2f position;

	std::unique_ptr<Collision> collision;

	sf::Color color = sf::Color::Yellow;

	float Xsize = 10.f;

	float Ysize = 2.f;

	sf::Vector2f playerCenterPosition = sf::Vector2f(0, 0);

	float distanceShieldPlayer = 10.f;


public :

	Shield();

	void shieldBegin(sf::Vector2f playerPos);

	void GoLeft();

	void GoRight();

	void GoUp();

	void GoDown();

	void Draw();




};

