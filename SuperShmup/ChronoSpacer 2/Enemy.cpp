#include "Enemy.h"

Enemy::Enemy(float healthPoint, float speed, float size, float minPosX, float maxPosX, float minPosY, float maxPosY)
	:healthPoint(healthPoint), speed(speed), minPosX(minPosX), maxPosX(maxPosX), minPosY(minPosY), maxPosY(maxPosY),
	residual()
{
	maxHealthPoint = healthPoint;
	shape = sf::CircleShape();
	shape.setRadius(size);
	shape.setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
	shape.setFillColor({ 150,50,50,255 });
	shape.setPosition(position);
	collision = std::make_shared<Collision>(position, size);
	bullets = std::make_shared<std::list<std::unique_ptr<Bullet>>>();
	isDead = false;
	direction = { 1,1 };
	currentComportement = std::make_unique<EnemyComportementOffensive>(this);
	inactiveComportement = std::make_unique<EnemyComportementDefensive>(this);
	flashcolor.a = 0;
	flashDuration = 0;
	flashTimer = 0;


	eyeIrisShape.setRadius(20.F);
	eyeIrisShape.setOrigin(20.F, 20.F);
	eyeIrisShape.setFillColor((sf::Color(255, 153, 153)));
	eyeIrisShape.setOutlineColor(sf::Color::Black);
	eyeIrisShape.setOutlineThickness(1.f);

	eyePupilShape.setRadius(10);
	eyePupilShape.setOrigin(10, 10);
	eyePupilShape.setFillColor(sf::Color::Black);
}

void Enemy::TakeAHit(float damage)
{
	healthPoint -= damage;
	if (healthPoint <= 0)
		isDead = true;
	flashStart(0.2f);
}

 
void Enemy::Draw(sf::RenderWindow& window, bool drawHitbox)
{
	if (healthPoint < maxHealthPoint / 2) {
		DrawResidual(window);
	}
	window.draw(shape);
	if (drawHitbox) 
	{
		window.draw(collision->GetHitBoxShape());
	}
	window.draw(eyeIrisShape);
	window.draw(eyePupilShape);
}

void Enemy::MovePosition(sf::Vector2f newPosition)
{
	position = newPosition;
	shape.setPosition(position);
	collision->MoveCenter(position);
}

std::shared_ptr<std::list<std::unique_ptr<Bullet>>> Enemy::GetAllBulletsPtr()
{
	return bullets;
}

bool Enemy::IsDead()
{
	return isDead;
}

void Enemy::SetPlayerCollision(std::shared_ptr<Collision> newPlayerCollision, std::shared_ptr<Collision> newShieldCollision)
{
	playerCollision = newPlayerCollision;
	shieldCollision = newShieldCollision;
}

void Enemy::MoveTowards(sf::Vector2f target, float dt)
{
	sf::Vector2f newDirection = { target.x - position.x, target.y - position.y };
	float newDirectionMagnitude = sqrtf(newDirection.x * newDirection.x + newDirection.y * newDirection.y);

	direction = { newDirection.x / newDirectionMagnitude, newDirection.y / newDirectionMagnitude };
	
	MovePosition(position + (direction * speed * dt));
}

void Enemy::ChangeComportement(bool isNewComportementOffense)
{
	if (isNewComportementOffense) 
	{
		if (!(dynamic_cast<EnemyComportementOffensive*>(currentComportement.get()) != nullptr))
		{
			SwitchComportement();
		}
	}
	else 
	{
		if (dynamic_cast<EnemyComportementOffensive*>(currentComportement.get()) != nullptr)
		{
			SwitchComportement();
		}
	}
	eyePupilShape.setFillColor(sf::Color::Black);
}

void Enemy::SwitchComportement()
{
	std::unique_ptr<EnemyComportement> transitionComportement;

	transitionComportement = std::move(currentComportement);
	currentComportement = std::move(inactiveComportement);
	inactiveComportement = std::move(transitionComportement);

	currentComportement->BeginComportement();
	eyePupilShape.setFillColor(sf::Color::Black);
}

std::shared_ptr<Collision> Enemy::GetCollision()
{
	return collision;
}

float Enemy::GetMaxPosX()
{
	return maxPosX;
}

float Enemy::GetMinPosX()
{
	return minPosX;
}

float Enemy::GetMaxPosY()
{
	return maxPosY;
}

float Enemy::GetMinPosY()
{
	return minPosY;
}

sf::Vector2f Enemy::GetPosition()
{
	return position;
}

sf::Vector2f* Enemy::GetPositionPtr()
{
	return &position;
}

float Enemy::GetSpeed()
{
	return speed;
}

sf::Vector2f Enemy::GetDirection()
{
	return direction;
}

void Enemy::SetDirectionX(float newX)
{
	direction.x = newX;
}

void Enemy::SetDirectionY(float newY)
{
	direction.y = newY;
}

std::shared_ptr<Collision> Enemy::GetPlayerCollision()
{
	return playerCollision;
}

std::shared_ptr<Collision> Enemy::GetShieldCollision()
{
	return shieldCollision;
}

EnemyComportement* Enemy::GetCurrentComportement()
{
	return currentComportement.get();
}

void Enemy::Reset(float newHealthPoints, float newSpeed)
{
	ChangeComportement(true);
	MovePosition({ 0,0 });
	isDead = false;
	healthPoint = newHealthPoints;
	speed = newSpeed;
}

bool Enemy::IsHealthy()
{
	return healthPoint == maxHealthPoint;
}

void Enemy::updateFlash(float dt)
{
	if (flashDuration > 0.f) {
		flashTimer -= dt;
		float percent = flashTimer / flashDuration;
		percent = std::clamp(percent, 0.f, 1.f);
		flashcolor.a = static_cast<sf::Uint8>((255.f * 0.7f)+ percent * 255.f*0.3f);
		if (flashTimer < 0) {
			flashDuration = 0;
		}
	}
	else {
		float t = healthPoint/maxHealthPoint;
		float lerpResult = 0 + t * (255 - 0);
		flashcolor = sf::Color(std::clamp(165+lerpResult,0.f,255.f),0, lerpResult);
		flashDuration = 0;
		flashcolor.a = 255.f;
	}
	shape.setFillColor(flashcolor);
}

void Enemy::flashStart(float duration)
{
	flashDuration = duration;
	flashTimer = duration;
	flashcolor = shape.getFillColor();
}




void Enemy::Update(float dt)
{
	currentComportement->Update(dt);
	UpdateEye();
	updateFlash(dt);
	if (healthPoint < maxHealthPoint / 2) {
		UpdateResidual(dt);
	}
}

void Enemy::UpdateResidual(float dt)
{
	float t = healthPoint / maxHealthPoint;
	residualDuration = 0.015f + t * (1.f - 0.015f);
	residualTimer += dt;
	if (residualTimer > residualDuration) {
		std::unique_ptr<sf::CircleShape> remain = std::make_unique<sf::CircleShape>();
		remain->setRadius(shape.getRadius());
		remain->setOrigin(shape.getLocalBounds().height / 2, shape.getLocalBounds().width / 2);
		remain->setFillColor(rainbow[indexRainbow]);
		indexRainbow++;
		if (indexRainbow > 6) {
			indexRainbow = 0;
		}
		remain->setPosition({ position.x ,position.y});
		residual.push_back(std::move(remain));
		residualTimer = 0;
	}
	fadeTimer += dt;
	if (fadeTimer > 0.02f) {
		fadeTimer = 0;
		std::list<std::unique_ptr<sf::CircleShape>>::iterator it = residual.begin();
		while (it != residual.end()) {
			sf::Color color = (*it)->getFillColor();
			color.a -= 5;
			if (static_cast<int>(color.a) <= 0) {
				it = residual.erase(it);
				continue;
			}
			(*it)->setFillColor(color);
			it++;
		}
	}
}

void Enemy::DrawResidual(sf::RenderWindow& window)
{
	std::list<std::unique_ptr<sf::CircleShape>>::iterator it = residual.begin();
	while (it != residual.end()) {
		window.draw(*(*it));
		it++;
	}
}

void Enemy::UpdateEye()
{
	sf::Vector2f centre = (*collision->GetCenterPosition());
	eyeIrisShape.setPosition(centre);
	float dx = playerCollision->GetCenterPosition()->x - centre.x;
	float dy = playerCollision->GetCenterPosition()->y - centre.y;
	float dist = sqrt(dx * dx + dy * dy);
	if (dist != 0.f)
	{
		dx = dx / dist;
		dy = dy / dist;
	}
	else
	{
		dx = 0.f;
		dy = 0.f;
	}

	float moveOffset = eyeIrisShape.getRadius() - eyePupilShape.getRadius();
	eyePupilShape.setPosition(
		centre.x + dx * moveOffset,
		centre.y + dy * moveOffset
	);
}

void Enemy::ChangeEyeColor(sf::Color color)
{
	eyePupilShape.setFillColor(color);
}

