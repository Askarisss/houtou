#include "Enemy.h"

Enemy::Enemy(float heathPoint, float speed, float size)
	:healthPoint(healthPoint), speed(speed)
{
	shape = sf::CircleShape();
	shape.setRadius(size);
	shape.setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
	shape.setFillColor({ 150,50,50,255 });
	shape.setPosition(position);
	collision = Collision(position, size);
}

void Enemy::TakeAHit()
{
	healthPoint--;
}


void Enemy::Draw(sf::RenderWindow& window)
{
	window.draw(shape);
	window.draw(collision.GetHitBoxShape());
}

void Enemy::MovePosition(sf::Vector2f newPosition)
{
	position = newPosition;
	shape.setPosition(position);
	collision.MoveCenter(position);
}

void Enemy::Update()
{

}

