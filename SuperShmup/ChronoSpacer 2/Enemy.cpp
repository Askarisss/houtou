#include "Enemy.h"

Enemy::Enemy(float heathPoint, float speed, float size, float minPosX, float maxPosX, float minPosY, float maxPosY)
	:healthPoint(healthPoint), speed(speed), minPosX(minPosX), maxPosX(maxPosX), minPosY(minPosY), maxPosY(maxPosY)
{
	shape = sf::CircleShape();
	shape.setRadius(size);
	shape.setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
	shape.setFillColor({ 150,50,50,255 });
	shape.setPosition(position);
	collision = std::make_shared<Collision>(position, size);
	bullets = std::make_shared<std::list<std::unique_ptr<Bullet>>>();
	isDead = false;
	direction = { 1,1 };
}

void Enemy::TakeAHit(int damage)
{
	healthPoint -= damage;
	if (healthPoint <= 0)
		isDead = true;
}


void Enemy::Draw(sf::RenderWindow& window, bool drawHitbox)
{
	window.draw(shape);
	if (drawHitbox) 
	{
		window.draw(collision->GetHitBoxShape());
	}
}

void Enemy::MovePosition(sf::Vector2f newPosition)
{
	position = newPosition;
	shape.setPosition(position);
	collision->MoveCenter(position);
}

std::shared_ptr<std::list<std::unique_ptr<Bullet>>> Enemy::GetAllBulletsPtr()
{
	return bullets;
}

bool Enemy::IsDead()
{
	return isDead;
}

std::shared_ptr<Collision> Enemy::GetCollision()
{
	return collision;
}

void Enemy::Update(float dt)
{
	if (position.x > maxPosX) 
	{
		direction.x = -1;
	}
	if (position.x < minPosX) 
	{
		direction.x = 1;
	}
	if (position.y > maxPosY) 
	{
		direction.y = -1;
	}
	if (position.y < minPosY) 
	{
		direction.y = 1;
	}

	MovePosition(position + (direction * speed * dt));
}

