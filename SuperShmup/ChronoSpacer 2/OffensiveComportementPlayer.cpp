#include "OffensiveComportementPlayer.h"
#include <math.h>

sf::Vector2f normalized(sf::Vector2f vector) {
    float magnitude = sqrt((vector.x * vector.x) + (vector.y * vector.y));
    if (magnitude != 0) {
        return { vector.x / magnitude, vector.y / magnitude };
    }
    return vector;

}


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

            player->GetAllBulletsRef().push_front(std::make_unique<Bullet>(player->enemyCollision, player->GetPosition(), sf::Vector2f(0, -1), 100, 0,nullptr,sf::Color::Blue));
            bulletCooldownTimer = 0.f;
            player->GetShootSound()->play();
        }


    }

        

    dir = normalized(dir);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
        player->SetPosition({ pos.x + (dir.x * player->GetWalkSpeed() * dt),pos.y + (dir.y * player->GetWalkSpeed() * dt) });
    }
    else {
        player->SetPosition({ pos.x + (dir.x * player->GetRunSpeed() * dt),pos.y + (dir.y * player->GetRunSpeed() * dt) });
    }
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
