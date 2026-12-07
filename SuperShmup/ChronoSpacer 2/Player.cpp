#include "Player.h"

Player::Player(sf::Vector2f pos, float runSpeed, float walkSpeed):position(pos), runSpeed(runSpeed), walkSpeed(walkSpeed)
{
	shape = sf::CircleShape (playerSize, 3);
	shape.setOrigin((shape.getPoint(0).x+ shape.getPoint(1).x+ shape.getPoint(2).x)/3, (shape.getPoint(0).y + shape.getPoint(1).y + shape.getPoint(2).y) / 3);
	shape.setFillColor(sf::Color(100, 250, 50));
	collision = std::make_unique<Collision>(position,playerSize/2);
	collision->MoveCenter(position);
	offense = std::make_unique<OffensiveComportementPlayer>(this);
	defense = std::make_unique<DefensiveComportementPlayer>(this);
	comportement = offense.get();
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
		comportement->End();
		comportement = offense.get();
	}
	else {
		comportement->End();
		comportement = defense.get();
	}
	comportement->Begin();
}

void Player::Update(float dt)
{
	comportement->DetectInput(dt);
	shape.setPosition(position);
	collision->MoveCenter(position);
}

void Player::Draw(sf::RenderWindow& window, bool drawHitbox)
{
	window.draw(shape);
	if (drawHitbox)
	{
		window.draw(collision->GetHitBoxShape());
	}
	comportement->Draw(window);
}

std::shared_ptr<Collision> Player::GetShield()
{
	return dynamic_cast<DefensiveComportementPlayer*>(defense.get())->shield->GetCollision();
}

std::list<std::unique_ptr<Bullet>>& Player::GetAllBulletsRef()
{
	return bullets;
}

void Player::Init()
{
	offense->Init();
	defense->Init();
	comportement = offense.get();

}

std::shared_ptr<Collision> Player::GetCollision() {

	return collision;

}

void Player::SetShootSound(sf::SoundBuffer newShootSound)
{
	ShootSound = newShootSound;
}

sf::SoundBuffer Player::GetShootSound()
{
	return ShootSound;
}
