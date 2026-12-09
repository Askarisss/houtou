#include "Button.h"

bool Button::IsMouseInsideAABB(sf::RenderWindow &window)
{
    return shape.getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y);
}

Button::Button(sf::Vector2f pos,ButtonState state): state(state)
{
    shape.setPosition(pos);
    shape.setSize({ 250,100 });
    shape.setFillColor(sf::Color::Cyan);
}

Button::Button(sf::Vector2f pos, ButtonState state, sf::Color color) : state(state)
{
    shape.setPosition(pos);
    shape.setSize({ 250,100 });
    shape.setFillColor(color);
}

ButtonState Button::GetClick(sf::RenderWindow &window)
{
    if (IsMouseInsideAABB(window)) {
        return state;
    }
    return ButtonState::None;
}

void Button::SetPosition(sf::Vector2f pos)
{
    shape.setPosition(pos);
}

sf::RectangleShape Button::GetShape()
{
    return shape;
}
