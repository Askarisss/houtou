#include "OffensiveComportementPlayer.h"

void OffensiveComportementPlayer::DetectInput(float dt)
{
    sf::Vector2f dir;
    sf::Vector2f pos = player->GetPosition();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    {
        dir.y -= 1;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    {
        dir.y += 1;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        dir.x-=1;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        dir.x+=1;
    }
    
    player->SetPosition({ pos.x + (dir.x* player->GetRunSpeed() * dt),pos.y + (dir.y * player->GetRunSpeed() * dt) });
}

OffensiveComportementPlayer::OffensiveComportementPlayer(Player* player):player(player)
{
}
