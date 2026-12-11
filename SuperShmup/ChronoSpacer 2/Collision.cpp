#include "Collision.h"

float Collision::GetRadius()
{
	return radius;
}

void Collision::MoveCenter(sf::Vector2f newPosition)
{
	center = newPosition;
}

Collision::Collision(sf::Vector2f center, float radius)
	:center(center), radius(radius)
{
}

bool Collision::IsThereACollision(Collision other)
{
	return std::sqrt((center.x - other.center.x) * (center.x - other.center.x) + (center.y - other.center.y) * (center.y - other.center.y)) < radius + other.radius;
}

sf::CircleShape Collision::GetHitBoxShape()
{
	sf::CircleShape shape;

	shape.setRadius(radius);
	shape.setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
	shape.setPosition(center);
	shape.setFillColor({ 255,255,255,0 });
	shape.setOutlineColor({ 255,0,0,255 });
	shape.setOutlineThickness(2);

	return shape;
}

sf::Vector2f* Collision::GetCenterPosition() {

	return &center;

}
