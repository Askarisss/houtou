#include "Player.h"

Player::Player(sf::Vector2f pos, float runSpeed, float walkSpeed):position(pos), runSpeed(runSpeed), walkSpeed(walkSpeed)
{
	comportement = std::make_unique<OffensiveComportementPlayer>(this);
	shape = sf::CircleShape (playerSize, 3);
	shape.setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
	shape.setFillColor(sf::Color(100, 250, 50));
	collision = std::make_unique<Collision>();
	bullets = std::make_shared<std::list<std::unique_ptr<Bullet>>>();
	bullets->push_front(std::make_unique<Bullet>(GetCollision(), sf::Vector2f(200, 200), sf::Vector2f(0, -1), 100, 0));
	offense = std::make_unique<OffensiveComportementPlayer>(this);
	defense = std::make_unique<DefensiveComportementPlayer>(this);
}

sf::Vector2f Player::GetPosition()
{
	return position;
}

float Player::GetRunSpeed()
{
	return runSpeed;
}

float Player::GetWalkSpeed()
{
	return walkSpeed;
}

void Player::SetEnemy(std::shared_ptr<Collision> newEnemyCollision)
{
	enemyCollision = newEnemyCollision;
}

void Player::SetPosition(sf::Vector2f pos)
{
	position = pos;
}

void Player::ChangeComportement(bool isOffensive)
{
	if (isOffensive) {
		defense = std::move(comportement);
		comportement = std::move(offense);
	}
	else {
		offense = std::move(comportement);
		comportement = std::move(defense);
	}
}

void Player::Update(float dt)
{
	comportement->DetectInput(dt);
	shape.setPosition(position);
	collision->MoveCenter(position);
}

std::shared_ptr<std::list<std::unique_ptr<Bullet>>> Player::GetAllBulletsPtr()
{
	return bullets;
}

void Player::Init()
{
	offense->Init();
	defense->Init();

}

std::shared_ptr<Collision> Player::GetCollision() {

	return collision;

}
