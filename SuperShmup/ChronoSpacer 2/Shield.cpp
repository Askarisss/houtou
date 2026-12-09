#include "Shield.h"


Shield::Shield() {

	collision = std::make_shared<Collision>(sf::Vector2f(0, 0), 10);

	shape.setPosition({ 200,200 });
	shape.setSize(sf::Vector2f(Xsize, Ysize));
	shape.setFillColor(color);
	shape.setOrigin(shape.getLocalBounds().width / 2, shape.getLocalBounds().height / 2);

}


void Shield::shieldBegin(sf::Vector2f playerPos) {


	playerPosition = playerPos;

	shape.setOrigin(shape.getLocalBounds().width / 2, shape.getLocalBounds().height / 2);
	position = sf::Vector2f(playerPos.x, playerPos.y - distanceShieldPlayer);
	collision->MoveCenter(position);
	shape.setPosition(position);
}

void Shield::GoUp() {

	shape.setSize(sf::Vector2f(Xsize, Ysize));

	shape.setOrigin(shape.getLocalBounds().width / 2, shape.getLocalBounds().height / 2);

	position = sf::Vector2f(playerPosition.x, playerPosition.y - distanceShieldPlayer);

}

void Shield::GoDown() {

	shape.setSize(sf::Vector2f(Xsize, Ysize));

	shape.setOrigin(shape.getLocalBounds().width / 2, shape.getLocalBounds().height / 2);

	position = sf::Vector2f(playerPosition.x, playerPosition.y + distanceShieldPlayer);

}

void Shield::GoLeft() {

	shape.setSize(sf::Vector2f(Ysize, Xsize));

	shape.setOrigin(shape.getLocalBounds().width / 2, shape.getLocalBounds().height / 2);

	position = sf::Vector2f(playerPosition.x + distanceShieldPlayer, playerPosition.y);

}

void Shield::GoRight() {

	shape.setSize(sf::Vector2f(Ysize, Xsize));

	shape.setOrigin(shape.getLocalBounds().width / 2, shape.getLocalBounds().height / 2);

	position = sf::Vector2f(playerPosition.x - distanceShieldPlayer, playerPosition.y);

}

void Shield::Draw() {

	collision->MoveCenter(position);

	shape.setPosition(position);


}

std::shared_ptr<Collision> Shield::GetCollision() {

	return collision;

}