#include "GameManager.h"

GameManager::GameManager(sf::RenderWindow& window) :
	//player({ { windowX/2 - playerSize , windowY/2 - playerSize },200,50 }),
	player({ windowX/2, 3*windowY/4}, 200, 10),
	window(&window),
	enemy(100, 100,50,0, windowX ,0,70)
{
}

void GameManager::Init()
{
	enemyBullets = enemy.GetAllBulletsPtr();
	player.Init();
	player.SetEnemy(enemy.GetCollision());
	enemy.SetPlayerCollision(player.GetCollision(),player.GetShield());
}

void GameManager::UpdateBullets(float deltaTime)
{
	std::list<std::unique_ptr<Bullet>> *bullets[2] = { enemyBullets.get(), &player.GetAllBulletsRef()};
	for (int i = 0; i < 2;i++) {

		std::list<std::unique_ptr<Bullet>>::iterator it = bullets[i]->begin();
		while (it != bullets[i]->end()) {
			(*it)->UpdateBullet(deltaTime);
			BulletStatus status = (*it)->GetBulletStatus();
			if (status == BulletStatus::TouchBordure || playerTouched) {
				bulletsToDestroy.push_front(std::move((*it)));
				it = bullets[i]->erase(it);
				continue;
			}
			else {
				if (status == BulletStatus::TouchEnemy) {
					bulletsToDestroy.push_front(std::move((*it)));
					it = bullets[i]->erase(it);
					if (i == 1) {
						enemy.TakeAHit();
					}
					else {
						if (screen == State::Offense) {
							player.ChangeComportement(false);
							enemy.SwitchComportement();
							//player.Init();
							screen = State::Defense;
							cooldownTimer = 0;
							playerTouched = true;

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
	player.Draw(*window,true);
	DrawBullets();
	enemy.Draw(*window);
}

void GameManager::DrawDefense()
{
	window->draw(player.shape);
	DrawBullets();
	enemy.Draw(*window);
	player.comportement->Draw(*window);
}

void GameManager::DrawBullets()
{
	std::list<std::unique_ptr<Bullet>>* bullets[2] = { enemyBullets.get(), &player.GetAllBulletsRef() };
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

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::X)) 
	{
		switch (isRecording) 
		{
		case false:
			StartShootSoundRecording();
			break;
		case true:
			StopShootSoundRecording();
			break;
		}
	}

}

void GameManager::UpdateDefense(float deltaTime)
{
	player.Update(deltaTime);
	UpdateBullets(deltaTime);
	enemy.Update(deltaTime);
	cooldownTimer += deltaTime;
	if (cooldownTimer > defenseCooldown) {
		screen = State::Offense;
		enemyBullets->clear();
		player.ChangeComportement(true);
		enemy.SwitchComportement();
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
	if (playerTouched) {
		enemyBullets.get()->clear();
		player.GetAllBulletsRef().clear();
		playerTouched = false;
	}
	bulletsToDestroy.clear();
}

void GameManager::StartShootSoundRecording()
{
	isRecording = true;
	player.StartShootSoundRecording();
}

void GameManager::StopShootSoundRecording()
{
	isRecording = false;
	player.StopShootSoundRecording();
}
