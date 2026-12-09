#include "Star.h"

Star::Star(float size, sf::Vector2f position)
{
	shape = sf::ConvexShape(10);
	shape.setPosition(position);
	shape.setOrigin(sf::Vector2f{ shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2 });

	sf::CircleShape refShape(1, 10);
	for (int i = 0; i < shape.getPointCount(); i ++) 
	{
		if (i % 2 == 0) 
		{
			shape.setPoint(i, refShape.getPoint(i) * size);
		}
		else 
		{
			shape.setPoint(i, refShape.getPoint(i) * size/2.0f);
			//shape.setPoint(i, sf::Vector2f{ refShape.getPoint(i).x * 2, refShape.getPoint(i).y * 2});
		}
	}
}

void Star::Draw(sf::RenderWindow& window)
{
	window.draw(shape);
}
