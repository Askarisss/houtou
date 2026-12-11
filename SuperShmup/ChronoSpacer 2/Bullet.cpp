#include "Bullet.h"



Bullet::Bullet(std::shared_ptr<Collision> targetCollision, sf::Vector2f position, sf::Vector2f direction, float speed, float acceleration, std::shared_ptr<Collision> shieldCollision, sf::Color color ) : targetCollision(targetCollision), shieldCollision(shieldCollision), position(position), direction(direction), speed(speed), acceleration(acceleration), color(color)
{

	collision = std::make_unique<Collision>(sf::Vector2f(0,0), 10);

	shape.setPosition({ 200,200 });
	shape.setRadius(10);
	shape.setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
	shape.setFillColor(color);


}


void Bullet::UpdateBullet(float deltaTime) {

	this->speed += this->acceleration * deltaTime;

	this->position += this->direction * this->speed * deltaTime;

	collision->MoveCenter(position);

	shape.setPosition(this->position);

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

	if (this->position.y - this->collision->GetRadius() > windowY) {
		return true;
	}

	return false;


}


BulletStatus Bullet::GetBulletStatus() {

	if (collision->IsThereACollision(*targetCollision)) {
		return BulletStatus::TouchEnemy;
	}

	else if (shieldCollision != nullptr) {

		if (collision->IsThereACollision(*shieldCollision)) {
			return BulletStatus::TouchBordure;
		}

	}

	else if(IsBulletOutsideOfTheGameWindow()){
		return BulletStatus::TouchBordure;
	}

	return BulletStatus::None;

}

void Bullet::SetPosition(sf::Vector2f pos)
{
	collision->MoveCenter(pos);

	shape.setPosition(pos);
	position = pos;
}

sf::Vector2f Bullet::GetPosition()
{
	return position;
}

sf::Vector2f Bullet::GetDirection()
{
	return direction;
}


