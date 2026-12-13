#include "Player.h"
#include <algorithm>

Player::Player(sf::Vector2f pos, float runSpeed, float walkSpeed):position(pos), runSpeed(runSpeed* (1 + (0.1f * malus))), walkSpeed(walkSpeed* (1 + (0.1f * malus)))
{
	shape = sf::CircleShape (playerSize, 3);
	shape.setOrigin((shape.getPoint(0).x+ shape.getPoint(1).x+ shape.getPoint(2).x)/3, (shape.getPoint(0).y + shape.getPoint(1).y + shape.getPoint(2).y) / 3);
	shape.setFillColor(sf::Color(100, 250, 50));
	collision = std::make_unique<Collision>(position,playerSize/3);
	collision->MoveCenter(position);
	offense = std::make_unique<OffensiveComportementPlayer>(this);
	defense = std::make_unique<DefensiveComportementPlayer>(this);
	comportement = offense.get();
	if (!shootSoundBuffer.loadFromFile("BaseShoot.ogg"))
		std::cout << "failed to load the sound" << std::endl;
	shootSound.setBuffer(shootSoundBuffer);
	shootSound.setVolume(100);
	shootBufferRecorder.setChannelCount(1);
	//shootSound.setBuffer(shootBufferRecorder.getBuffer());
	malus = std::fmax(0, std::log2f(1 * differentielPlayerEnemyDeath));
}

sf::Vector2f Player::GetPosition()
{
	return position;
}

float Player::GetRunSpeed()
{
	return runSpeed;
}

float Player::GetWalkSpeed()
{
	return walkSpeed;
}

void Player::SetEnemy(std::shared_ptr<Collision> newEnemyCollision)
{
	enemyCollision = newEnemyCollision;
}

void Player::SetPosition(sf::Vector2f pos)
{
	position = pos;
}

void Player::ChangeComportement(bool isOffensive)
{
	if (isOffensive) {
		comportement->End();
		comportement = offense.get();
	}
	else {
		comportement->End();
		comportement = defense.get();
	}
	comportement->Begin();
}

void Player::Update(float dt)
{
	comportement->DetectInput(dt);
	shape.setPosition(position);
	collision->MoveCenter(position);
}

void Player::Draw(sf::RenderWindow& window, bool drawHitbox)
{
	window.draw(shape);
	if (drawHitbox)
	{
		window.draw(collision->GetHitBoxShape());
	}
	comportement->Draw(window);
}

std::shared_ptr<Collision> Player::GetShield()
{
	return dynamic_cast<DefensiveComportementPlayer*>(defense.get())->shield->GetCollision();
}

std::list<std::unique_ptr<Bullet>>& Player::GetAllBulletsRef()
{
	return bullets;
}

void Player::Init()
{
	offense->Init();
	defense->Init();
	comportement = offense.get();

}

std::shared_ptr<Collision> Player::GetCollision() {

	return collision;

}

void Player::StartShootSoundRecording()
{
	shootBufferRecorder.start();
	std::cout << "recording started" << std::endl;
}

void Player::StopShootSoundRecording()
{
	shootBufferRecorder.stop();
	const sf::SoundBuffer& buffer = shootBufferRecorder.getBuffer();
	shootSound.setBuffer(buffer);
	std::cout << "recording stopped" << std::endl;
}

sf::Sound& Player::GetShootSound()
{
	//if (shootSound.getBuffer() != nullptr) {
	//	std::unique_ptr<sf::Sound> sound = std::make_unique<sf::Sound>();
	//	sound->setBuffer((*shootSound.getBuffer()));
	//	sound->setVolume(100);
	//	//int intRand = (rand() % 20) ; si vous voulez etre chaotique
	//	int intRand = (rand() % 120) + 50;
	//	float newPitch = intRand / 100.f;
	//	sound->setPitch(newPitch);
	//	sound->play();
	//	sounds.push_front(std::move(sound));
	//}
	shootSound.setPitch(0.85f + static_cast<float>(std::rand()) / (static_cast<float>(RAND_MAX / (1.05f - 0.9f))));
	return shootSound;
}

void Player::Reset()
{
	SetPosition({ windowX / 2, 3 * windowY / 4 });
	ChangeComportement(true);
}

std::list<std::unique_ptr<sf::Sound>>& Player::GetAllSoundsRef()
{
	return sounds;
}


