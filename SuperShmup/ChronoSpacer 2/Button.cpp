#include "Button.h"

bool Button::IsMouseInsideAABB(sf::RenderWindow &window)
{
    return shape.getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y);
}

Button::Button(sf::Vector2f pos,State state): state(state)
{
    shape.setPosition(pos);
    shape.setSize({ 250,100 });
    shape.setFillColor(sf::Color::Cyan);
}

Button::Button(sf::Vector2f pos, State state, sf::Color color)
{
    shape.setPosition(pos);
    shape.setSize({ 250,100 });
    shape.setFillColor(color);
}

State Button::GetClick(sf::RenderWindow &window)
{
    if (IsMouseInsideAABB(window)) {
        return state;
    }
    return State::None;
}

void Button::SetPosition(sf::Vector2f pos)
{
    shape.setPosition(pos);
}

sf::RectangleShape Button::GetShape()
{
    return shape;
}
