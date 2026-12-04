#include "Shield.h"


Shield::Shield() {

	collision = std::make_unique<Collision>(sf::Vector2f(0, 0), 10);

	shape.setPosition({ 200,200 });
	shape.setSize(sf::Vector2f(Xsize, Ysize));
	shape.setFillColor(color);

}


void Shield::shieldBegin(sf::Vector2f playerPos) {

	playerCenterPosition = sf::Vector2f(playerPos.x + (playerSize / 2),playerPos.y - (playerSize / 2));

	position = sf::Vector2f(playerCenterPosition.x , playerCenterPosition.y - distanceShieldPlayer);
}

void Shield::GoUp() {

	shape.setSize(sf::Vector2f(Xsize, Ysize));

	position = sf::Vector2f(playerCenterPosition.x, playerCenterPosition.y - distanceShieldPlayer);

}

void Shield::GoDown() {

	shape.setSize(sf::Vector2f(Xsize, Ysize));

	position = sf::Vector2f(playerCenterPosition.x, playerCenterPosition.y + distanceShieldPlayer);

}

void Shield::GoLeft() {

	shape.setSize(sf::Vector2f(Ysize, Xsize));

	position = sf::Vector2f(playerCenterPosition.x - distanceShieldPlayer, playerCenterPosition.y);

}

void Shield::GoRight() {

	shape.setSize(sf::Vector2f(Ysize, Xsize));

	position = sf::Vector2f(playerCenterPosition.x + distanceShieldPlayer, playerCenterPosition.y);

}

void Shield::Draw() {

	collision->MoveCenter(position);

	shape.setPosition(position);


}