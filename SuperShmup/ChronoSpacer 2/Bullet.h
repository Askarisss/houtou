#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>



class Bullet
{
private :

	sf::Vector2f direction;

	float speed;

	float acceleration;

public :

	Bullet(sf::Vector2f direction, float speed, float acceleration);

};

