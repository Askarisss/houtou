#include "OffensiveComportementPlayer.h"
#include <math.h>
#include <algorithm>




void OffensiveComportementPlayer::DetectInput(float dt)
{
    sf::Vector2f dir;
    sf::Vector2f pos = player->GetPosition();

    bulletCooldownTimer += dt;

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
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {

        if (bulletCooldownTimer >= bulletCooldown) {

            float speed = 500 + (1 + std::clamp(0,10000,(50 * (GetDeathSaveFile("Player") - GetDeathSaveFile("Enemy")))));
            player->GetAllBulletsRef().push_front(std::make_unique<Bullet>(player->enemyCollision, player->GetPosition(), sf::Vector2f(0, -1), speed, 0,nullptr,sf::Color::Yellow));
            bulletCooldownTimer = 0.f;
            player->GetShootSound();
        }


    }

        

    dir = normalized(dir);
    sf::Vector2f newPos;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
        newPos = { pos.x + (dir.x * player->GetWalkSpeed() * dt),pos.y + (dir.y * player->GetWalkSpeed() * dt) };
    }
    else {
        newPos = { pos.x + (dir.x * player->GetRunSpeed() * dt),pos.y + (dir.y * player->GetRunSpeed() * dt) };
    }
    newPos = { std::clamp(newPos.x,0 + playerSize,windowX - playerSize),std::clamp(newPos.y,0 + playerSize,windowY - playerSize) };
    player->SetPosition(newPos);
}

void OffensiveComportementPlayer::Init()
{
    player->GetAllBulletsRef();
}

OffensiveComportementPlayer::OffensiveComportementPlayer(Player* player):
    player(player)
{
    bulletCooldownTimer = bulletCooldown;
}

void OffensiveComportementPlayer::Draw(sf::RenderWindow& window)
{
}

void OffensiveComportementPlayer::Begin() {

}

void OffensiveComportementPlayer::End()
{
}
