#include "Star.h"

Star::Star(float size, sf::Vector2f position, float speed, int pointsAmount)
	:size(size), speed(speed)
{
	shape = sf::ConvexShape(pointsAmount * 2);

	sf::CircleShape refShape(size, pointsAmount * 2);
	refShape.setOrigin(sf::Vector2f{ refShape.getLocalBounds().height / 2, refShape.getLocalBounds().width / 2 });
	//refShape.setPosition(windowX / 2, windowY / 2);

	sf::CircleShape refShapeSmall(size/2, pointsAmount * 2);
	refShapeSmall.setOrigin(sf::Vector2f{ refShapeSmall.getLocalBounds().height / 2, refShapeSmall.getLocalBounds().width / 2 });
	//refShapeSmall.setPosition(windowX/2, windowY/2);


	for (int i = 0; i < shape.getPointCount(); i ++) 
	{
		if (i%2 == 0) 
		{
			shape.setPoint(i, refShape.getPoint(i) + sf::Vector2f{refShape.getGlobalBounds().left, refShape.getGlobalBounds().top});
		}
		else 
		{
			shape.setPoint(i, refShapeSmall.getPoint(i) + sf::Vector2f{refShapeSmall.getGlobalBounds().left, refShapeSmall.getGlobalBounds().top});
		}
	}
	shape.setPosition(position);
	shape.setFillColor({ 240,230,140,70 });
}

void Star::Update(float dt)
{
	shape.setPosition({ shape.getPosition().x, shape.getPosition().y + speed * dt});

	if (shape.getPosition().y >= windowY)
		shape.setPosition( rand() % windowX, -size );
}

void Star::Draw(sf::RenderWindow& window)
{
	window.draw(shape);
}
