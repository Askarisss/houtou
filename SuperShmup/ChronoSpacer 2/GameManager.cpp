#include "GameManager.h"

GameManager::GameManager(sf::RenderWindow& window) :
	player({ { 0,0 },200,50 }),
	window(&window),
	enemy(100, 100,50,0,200,0,70)
{
}

void GameManager::Init()
{
	enemyBullets = enemy.GetAllBulletsPtr();
	playerBullets = player.GetAllBulletsPtr();
	offensivePlayer = std::make_shared<OffensiveComportementPlayer>(&player);
	defensivePlayer = std::make_shared<DefensiveComportementPlayer>(&player);
	player.ChangeComportement(offensivePlayer);
	player.Init();
	player.SetEnemy(enemy.GetCollision());
	enemy.SetPlayerCollision(player.GetCollision());
}

void GameManager::UpdateBullets(float deltaTime)
{
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets[2] = { enemyBullets, playerBullets };
	for (int i = 0; i < 2;i++) {

		std::list<std::unique_ptr<Bullet>>::iterator it = bullets[i]->begin();
		while (it != bullets[i]->end()) {
			(*it)->UpdateBullet(deltaTime);
			BulletStatus status = (*it)->GetBulletStatus();
			if (status == BulletStatus::TouchBordure) {
				bulletsToDestroy.push_front(std::move((*it)));
				it = bullets[i]->erase(it);
				continue;
			}
			else {
				if (status == BulletStatus::TouchEnemy) {
					bulletsToDestroy.push_front(std::move((*it)));
					it = bullets[i]->erase(it);
					if (i == 0) {
						enemy.TakeAHit();
					}
					else {
						if (screen == State::Offense) {
							//player.ChangeComportement(defensivePlayer);
							//player.Init();
							screen = State::Defense;
							cooldownTimer = 0;

						}
						else {
							screen = State::Defeat;
						}
					}
					continue;
				}
			}
			it++;
		}
	}
}

void GameManager::Draw()
{
	switch ((int)screen) {
	case 1:
		DrawOffense();
		break;
	case 2:
		DrawDefense();
		break;
	}

}

void GameManager::DrawOffense()
{
	window->draw(player.shape);
	DrawBullets();
	enemy.Draw(*window);
}

void GameManager::DrawDefense()
{
	window->draw(player.shape);
	DrawBullets();
	enemy.Draw(*window);
}

void GameManager::DrawBullets()
{
	std::shared_ptr<std::list<std::unique_ptr<Bullet>>> bullets[2] = { enemy.GetAllBulletsPtr(), player.GetAllBulletsPtr() };
	for (int i = 0; i < 2;i++) {

		std::list<std::unique_ptr<Bullet>>::iterator it = bullets[i]->begin();
		while (it != bullets[i]->end()) {
			window->draw((*it)->shape);
			it++;
		}
	}
}

void GameManager::Update(float deltaTime)
{
	switch ((int)screen) {
	case 1:
		UpdateOffense(deltaTime);
		break;
	case 2: 
		UpdateDefense(deltaTime);
		break;
	}
}

void GameManager::UpdateDefense(float deltaTime)
{
	player.Update(deltaTime);
	UpdateBullets(deltaTime);
	enemy.Update(deltaTime);
	cooldownTimer += deltaTime;
	if (cooldownTimer < defenseCooldown) {
		screen = State::Offense;
	}
}

void GameManager::UpdateOffense(float deltaTime)
{
	player.Update(deltaTime);
	UpdateBullets(deltaTime);
	enemy.Update(deltaTime);
}

void GameManager::DestroyBullets()
{
	bulletsToDestroy.clear();
}
