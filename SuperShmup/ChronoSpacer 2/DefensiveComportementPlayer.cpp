#include "DefensiveComportementPlayer.h"




void DefensiveComportementPlayer::DetectInput(float dt)
{

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Joystick::getAxisPosition(0, sf::Joystick::Y) < -30)
    {
        shield->GoUp();
        shield->Draw();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Joystick::getAxisPosition(0, sf::Joystick::Y) > 30)
    {
        shield->GoDown();
        shield->Draw();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Joystick::getAxisPosition(0, sf::Joystick::X) < -30)
    {
        shield->GoRight();
        shield->Draw();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Joystick::getAxisPosition(0, sf::Joystick::X) > 30)
    {
        shield->GoLeft();
        shield->Draw();
    }
  

    }

void DefensiveComportementPlayer::Draw(sf::RenderWindow& window)
{
    window.draw(shield->shape);
}


void DefensiveComportementPlayer::Init() {

}

void DefensiveComportementPlayer::End()
{
}


DefensiveComportementPlayer::DefensiveComportementPlayer(Player* player) :
    player(player)
{

    shield = std::make_unique<Shield>();

}

void DefensiveComportementPlayer::Begin() {

    player->SetPosition(sf::Vector2f(windowX / 2, windowY / 2));
    shield->shieldBegin(player->GetPosition());
}