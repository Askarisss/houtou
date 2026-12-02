#include "Bullet.h"

 enum class Status{
	None,
	TouchEnemy,
	TouchBordure
};

Bullet::Bullet(std::shared_ptr<Collision> targetCollision, sf::Vector2f position, sf::Vector2f direction, float speed, float acceleration) : targetCollision(targetCollision), position(position), direction(direction), speed(speed), acceleration(acceleration)
{

	collision = std::make_unique<Collision>();


}


void Bullet::UpdateBullet(float deltaTime) {

	this->speed += this->acceleration * deltaTime;

	this->position += this->direction * this->speed * deltaTime;

}

bool Bullet::IsBulletOutsideOfTheGameWindow() {

	if (this->position.x + this->collision->GetRadius() < 0) {
		return true;
	}

	if (this->position.x - this->collision->GetRadius() > windowX) {
		return true;
	}

	if (this->position.y + this->collision->GetRadius() < 0) {
		return true;
	}

	if (this->position.y - this->collision->GetRadius() > windowX) {
		return true;
	}

	return false;


}


Status Bullet::GetBulletStatus() {

	if (collision->IsThereACollision(*targetCollision)) {
		return Status::TouchEnemy;
	}

	else if(IsBulletOutsideOfTheGameWindow()){
		return Status::TouchBordure;
	}

	return Status::None;

}