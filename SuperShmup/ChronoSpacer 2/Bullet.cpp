#include "Bullet.h"



Bullet::Bullet(sf::Vector2f direction, float speed, float acceleration) : direction(direction), speed(speed), acceleration(acceleration)
{

	collision = std::make_unique<Collision>();

}