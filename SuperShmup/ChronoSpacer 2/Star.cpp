#include "Star.h"

Star::Star(float size, sf::Vector2f position)
{
	shape = sf::ConvexShape(10);
	shape.setPosition(position);
	shape.setOrigin(sf::Vector2f{ shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2 });

	sf::CircleShape refShape;
	refShape.setPointCount(10);
	refShape.setRadius(2);
	refShape.setOrigin(sf::Vector2f{ refShape.getLocalBounds().height / 2, refShape.getLocalBounds().width / 2 });
	refShape.setPosition(100, 100);

	sf::CircleShape refShapeSmall;
	refShapeSmall.setPointCount(10);
	refShapeSmall.setRadius(1);
	refShapeSmall.setOrigin(sf::Vector2f{ refShapeSmall.getLocalBounds().height / 2, refShapeSmall.getLocalBounds().width / 2 });
	refShapeSmall.setPosition(100, 100);


	for (int i = 0; i < shape.getPointCount(); i ++) 
	{
		if (true) 
		{
			shape.setPoint(i, refShapeSmall.getPoint(i) * size);
		}
		else 
		{
			shape.setPoint(i, refShapeSmall.getPoint(i) * size);
			//shape.setPoint(i, sf::Vector2f{ refShape.getPoint(i).x * 2, refShape.getPoint(i).y * 2});
		}
	}
}

void Star::Draw(sf::RenderWindow& window)
{
	window.draw(shape);
}
