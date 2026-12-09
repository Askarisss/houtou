#include "Enemy.h"

Enemy::Enemy(float healthPoint, float speed, float size, float minPosX, float maxPosX, float minPosY, float maxPosY)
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
	currentComportement = std::make_unique<EnemyComportementOffensive>(this);
	inactiveComportement = std::make_unique<EnemyComportementDefensive>(this);
}

void Enemy::TakeAHit(float damage)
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

void Enemy::SetPlayerCollision(std::shared_ptr<Collision> newPlayerCollision, std::shared_ptr<Collision> newShieldCollision)
{
	playerCollision = newPlayerCollision;
	shieldCollision = newShieldCollision;
}

void Enemy::MoveTowards(sf::Vector2f target, float dt)
{
	sf::Vector2f newDirection = { target.x - position.x, target.y - position.y };
	float newDirectionMagnitude = sqrtf(newDirection.x * newDirection.x + newDirection.y * newDirection.y);

	direction = { newDirection.x / newDirectionMagnitude, newDirection.y / newDirectionMagnitude };
	
	MovePosition(position + (direction * speed * dt));
}

void Enemy::ChangeComportement(bool isNewComportementOffense)
{
	if (isNewComportementOffense) 
	{
		if (!(dynamic_cast<EnemyComportementOffensive*>(currentComportement.get()) != nullptr))
		{
			SwitchComportement();
		}
	}
	else 
	{
		if (dynamic_cast<EnemyComportementOffensive*>(currentComportement.get()) != nullptr)
		{
			SwitchComportement();
		}
	}
}

void Enemy::SwitchComportement()
{
	std::unique_ptr<EnemyComportement> transitionComportement;

	transitionComportement = std::move(currentComportement);
	currentComportement = std::move(inactiveComportement);
	inactiveComportement = std::move(transitionComportement);

	currentComportement->BeginComportement();
}

std::shared_ptr<Collision> Enemy::GetCollision()
{
	return collision;
}

float Enemy::GetMaxPosX()
{
	return maxPosX;
}

float Enemy::GetMinPosX()
{
	return minPosX;
}

float Enemy::GetMaxPosY()
{
	return maxPosY;
}

float Enemy::GetMinPosY()
{
	return minPosY;
}

sf::Vector2f Enemy::GetPosition()
{
	return position;
}

float Enemy::GetSpeed()
{
	return speed;
}

sf::Vector2f Enemy::GetDirection()
{
	return direction;
}

void Enemy::SetDirectionX(float newX)
{
	direction.x = newX;
}

void Enemy::SetDirectionY(float newY)
{
	direction.y = newY;
}

std::shared_ptr<Collision> Enemy::GetPlayerCollision()
{
	return playerCollision;
}

std::shared_ptr<Collision> Enemy::GetShieldCollision()
{
	return shieldCollision;
}

void Enemy::Reset(float newHealthPoints, float newSpeed)
{
	ChangeComportement(true);
	MovePosition({ 0,0 });
	isDead = false;
	healthPoint = newHealthPoints;
	speed = newSpeed;
}




void Enemy::Update(float dt)
{
	currentComportement->Update(dt);
}

