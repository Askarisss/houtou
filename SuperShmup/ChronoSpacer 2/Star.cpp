#include "Star.h"

Star::Star(float size, sf::Vector2f position)
{
	shape = sf::ConvexShape(10);
	shape.setPosition(position);
	shape.setOrigin(sf::Vector2f{ shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2 });

	sf::CircleShape refShape(2, 10);
	refShape.setOrigin(sf::Vector2f{ refShape.getLocalBounds().height / 2, refShape.getLocalBounds().width / 2 });
	refShape.setPointCount(10);
	refShape.setRadius(2);

	sf::CircleShape refShapeSmall;
	refShape.setOrigin(sf::Vector2f{ refShapeSmall.getLocalBounds().height / 2, refShapeSmall.getLocalBounds().width / 2 });
	refShapeSmall.setPointCount(10);
	refShapeSmall.setRadius(1);


	for (int i = 0; i < shape.getPointCount(); i ++) 
	{
		if (i % 2 == 0) 
		{
			shape.setPoint(i, refShape.getPoint(i) * size);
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
