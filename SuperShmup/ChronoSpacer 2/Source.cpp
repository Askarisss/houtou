#include "Header.h"



void AddParticleToSystem(ParticleSystem& system, float liveTime, float speed)
{
    Particle newParticle = Particle{
        .LiveTime = liveTime,
        .shape = sf::CircleShape(),
        .speed = speed
    };

    sf::Color colors[5] = {sf::Color(0,8,20,255), sf::Color(0,29,61,255), sf::Color(0,53,102,255), sf::Color(255,195,0,255), sf::Color(255,214,10,255)};

    const float PI = 3.14159265;
    float angle = PI * 2.0f * (float)rand() / RAND_MAX;
    float distance = system.spawnRadius * sqrt((float)rand() / RAND_MAX);
    float x = system.origin.x + cos(angle) * distance;
    float y = system.origin.y + sin(angle) * distance;
    newParticle.direction = sf::Vector2f(cos(angle), sin(angle));

    newParticle.shape.setPosition(x, y);
    newParticle.shape.setRadius(system.particleSize);
    newParticle.shape.setOrigin({ newParticle.shape.getLocalBounds().width / 2, newParticle.shape.getLocalBounds().height / 2 });
    newParticle.shape.setFillColor(colors[rand() % 5]);


    system.Particles.push_back(newParticle);
}

void UpdateParticleSystem(ParticleSystem& system, float dt)
{
    std::list<Particle>::iterator it = system.Particles.begin();
    while (it != system.Particles.end())
    {
        it->ElapsedTime += dt;
        if (it->ElapsedTime >= it->LiveTime)
        {
            it = system.Particles.erase(it);
            continue;
        }

        float newspeed = it->speed - it->speed * it->speed * 0.01 * dt;
        const float PI = 3.14159265;
        float scale = sin(PI * it->ElapsedTime / it->LiveTime);
        if (newspeed > 0) it->speed = newspeed;
        else it->speed = 0;
        
        it->shape.setScale({ scale, scale });
        it->shape.setFillColor({ it->shape.getFillColor().r, it->shape.getFillColor().g, it->shape.getFillColor().b, sf::Uint8(scale * 255) });
        it->shape.setPosition(it->shape.getPosition() + it->direction * it->speed * dt);

        it++;
    }

    system.spawnTimer += dt;
    while (system.spawnTimer > system.spawnCooldown)
    {
        system.spawnTimer -= system.spawnCooldown;
        AddParticleToSystem(system, system.minliveTime + (system.maxliveTime - system.minliveTime) * (float)rand() / RAND_MAX, 100);
    }
}

void ClearParticleSystem(ParticleSystem& system)
{
    system.Particles.clear();
    system.spawnTimer = 0;
}

ParticleSystem CreateParticleSystem(float spawnCooldown, float minLiveTime, float maxLiveTime, sf::Vector2f origin, float spawnRadius, float particlesSize)
{
    return ParticleSystem
    {
        .spawnCooldown = spawnCooldown,
        .maxliveTime = maxLiveTime,
        .minliveTime = minLiveTime,
        .origin = origin,
        .spawnRadius = spawnRadius,
        .particleSize = particlesSize
    };
}


void DrawParticleSystem(ParticleSystem& system, sf::RenderWindow& window) 
{
    std::list<Particle>::iterator it = system.Particles.begin();
    while (it != system.Particles.end()) 
    {
        window.draw(it->shape);
        it++;
    }
}





void ExercicePreparatoire()
{
    std::list<float> exercicePrep = { 5.0f, 3.5f, 10.2f, 2.0f, 1.6f, 7.8f, 5.1f };

    while (exercicePrep.size() > 0)
    {
        std::list<float>::iterator it = exercicePrep.begin();
        while (it != exercicePrep.end())
        {
            *it = *it - 1;

            if (*it <= 0.0f)
            {
                it = exercicePrep.erase(it);
                continue;
            }
            std::cout << *it << ", ";

            it++;
        }

        std::cout << std::endl;
    }
}