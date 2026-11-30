#pragma once
#include <list>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>


struct Particle {
    float LiveTime;
    float ElapsedTime = 0;
    sf::CircleShape shape;
    sf::Vector2f direction;
    float speed;
};

struct ParticleSystem {
    std::list<Particle> Particles;
    float spawnCooldown;
    float spawnTimer = 0;
    float maxliveTime;
    float minliveTime;
    sf::Vector2f origin;
    float spawnRadius;
    float particleSize;
};



void ExercicePreparatoire();
void AddParticleToSystem(ParticleSystem& system, float liveTime);
void UpdateParticleSystem(ParticleSystem& system, float dt);
void ClearParticleSystem(ParticleSystem& system);
ParticleSystem CreateParticleSystem(float spawnCooldown, float minLiveTime, float maxLiveTime, sf::Vector2f origin, float spawnRadius, float particlesSize);
void DrawParticleSystem(ParticleSystem& system, sf::RenderWindow& window);