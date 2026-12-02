#include "Bullet.h"



Bullet::Bullet(sf::Vector2f position, sf::Vector2f direction, float speed, float acceleration) :position(position), direction(direction), speed(speed), acceleration(acceleration)
{

	collision = std::make_unique<Collision>();

}


void Bullet::UpdateBullet(float deltaTime) {

	this->speed += this->acceleration * deltaTime;

	this->position += this->direction * this->speed * deltaTime;

}