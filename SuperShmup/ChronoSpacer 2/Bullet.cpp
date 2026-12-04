#include "Bullet.h"



Bullet::Bullet(std::shared_ptr<Collision> targetCollision, sf::Vector2f position, sf::Vector2f direction, float speed, float acceleration,sf::Color color ) : targetCollision(targetCollision), position(position), direction(direction), speed(speed), acceleration(acceleration), color(color)
{

	collision = std::make_unique<Collision>(sf::Vector2f(0,0), 10);

	shape.setPosition({ 200,200 });
	shape.setRadius(10);
	shape.setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
	shape.setFillColor(sf::Color::Red);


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

	if (this->position.y - this->collision->GetRadius() > windowX) {
		return true;
	}

	return false;


}


BulletStatus Bullet::GetBulletStatus() {

	if (collision->IsThereACollision(*targetCollision)) {
		std::cout << "Bullet a touch cible, destroy" << std::endl;
		return BulletStatus::TouchEnemy;
	}

	else if(IsBulletOutsideOfTheGameWindow()){
		std::cout << "Bullet touche bordure, destroy" << std::endl;
		return BulletStatus::TouchBordure;
	}

	return BulletStatus::None;

}