#include "DefensiveComportementPlayer.h"




void DefensiveComportementPlayer::DetectInput(float dt)
{

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    {
        shield->GoUp();
        shield->Draw();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    {
        shield->GoDown();
        shield->Draw();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        shield->GoRight();
        shield->Draw();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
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