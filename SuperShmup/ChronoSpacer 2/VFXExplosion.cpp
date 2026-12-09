#include "VFXExplosion.h"

VFXExplosion::VFXExplosion(sf::Vector2f position, float circleSize, float distance, float duration):
	circleSize(circleSize),
	circlesDistances(circlesDistances),
	duration(duration)
{
	for (sf::CircleShape& shape : circleShapes) {
		shape.setPosition(position);
		shape.setOrigin(circleSize, circleSize);
		//shape.setRadius();
	}
}

void VFXExplosion::update(float dt)
{
	timer += dt;
	float percent = timer / duration;
	percent = std::clamp(percent, 0.f, 1.f);
	float distance = percent*circlesDistances;

	int index = 0;
	for (sf::CircleShape& shape : circleShapes) {
		sf::Vector2f newPosition;
		float angle = ((3.14159*2)/nbCircles) *static_cast<float>(index);
		//newPosition.x = position.x + std::cons(angle) * distance;
		//newPosition.y = position.y + std::sin(angle) *distance;
		//shape.setPosition(newPosition);
		index++;
	}
}

void VFXExplosion::draw(sf::RenderWindow& window)
{
	if (timer > duration) return;
	for (sf::CircleShape& shape : circleShapes) {
		window.draw(shape);
	}
}
