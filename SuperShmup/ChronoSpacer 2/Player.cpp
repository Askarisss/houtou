#include "Player.h"

Player::Player(sf::Vector2f pos, float runSpeed, float walkSpeed):position(pos), runSpeed(runSpeed), walkSpeed(walkSpeed)
{
	comportement = std::make_unique<OffensiveComportementPlayer>(this);
	shape.setPosition({ 100,100 });
	shape.setRadius(10);
	shape.setFillColor(sf::Color(100, 250, 50));
	collision = std::make_shared<Collision>();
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

void Player::SetPosition(sf::Vector2f pos)
{
	position = pos;
}

void Player::ChangeComportement(std::unique_ptr<PlayerComportement> newComportement)
{
	//comportement = std::move(newComportement);
}

void Player::Update(float dt)
{
	comportement->DetectInput(dt);
	shape.setPosition(position);
}

std::shared_ptr<Collision> Player::GetCollision() {

	return collision;

}