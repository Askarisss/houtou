#include "Player.h"

Player::Player(sf::Vector2f pos, float runSpeed, float walkSpeed):position(pos), runSpeed(runSpeed), walkSpeed(walkSpeed)
{
	comportement = std::make_unique<PlayerComportement>();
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
	comportement = std::move(newComportement);
}
