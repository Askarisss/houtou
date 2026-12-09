#include "GameManager.h"
#include <memory>
#include <Windows.h>
GameManager::GameManager(sf::RenderWindow& window) :
	//player({ { windowX/2 - playerSize , windowY/2 - playerSize },200,50 }),
	player({ windowX/2, 3*windowY/4}, 200, 10),
	window(&window),
	enemy(100, 100,50,0, windowX ,0,70)
{
	char cExeFilePath[256];
	GetModuleFileNameA(NULL, cExeFilePath, 256);
	std::string exeFilePath = cExeFilePath;
	int exeNamePos = exeFilePath.find_last_of("\\/");
	std::string appPath = exeFilePath.substr(0, exeNamePos + 1);

	std::cout << appPath << std::endl;

	font.loadFromFile(appPath + "MyFont.ttf");
}

void GameManager::Init()
{
	enemyBullets = enemy.GetAllBulletsPtr();
	player.Init();
	player.SetEnemy(enemy.GetCollision());
	enemy.SetPlayerCollision(player.GetCollision(),player.GetShield());
	ScreenFlash::init();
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
							ScreenFlash::flashStart(0.4f, sf::Color::Red);
							player.ChangeComportement(false);
							enemy.SwitchComportement();
							//player.Init();
							screen = State::Defense;
							cooldownTimer = 0;
							playerTouched = true;

						}
						else {
							ScreenFlash::flashStart(0.4f, sf::Color::Red);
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
	ScreenFlash::draw((*window));
	switch ((int)screen) {
	case 0 : 
		DrawMenu();
		break;
	case 1:
		DrawOffense();
		break;
	case 2:
		DrawDefense();
		break;
	default : 
		DrawFinish("Victory");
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

void GameManager::DrawMenu()
{
	sf::Text text;
	text.setFont(font);
	text.setString("HOUTOU");
	text.setCharacterSize(104);
	text.setFillColor(sf::Color::Red);
	text.setStyle(sf::Text::Bold | sf::Text::Underlined);
	window->draw(text);
	window->draw(menuButtons[0].GetShape());
	window->draw(menuButtons[1].GetShape());
}

void GameManager::DrawFinish(std::string title)
{
	window->draw(finishButtons[0].GetShape());
	window->draw(finishButtons[1].GetShape());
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
	ScreenFlash::update(deltaTime);
	switch ((int)screen) {
	case 0: 
		UpdateMenu(menuButtons,2);
		break;
	case 1:
		UpdateOffense(deltaTime);
		break;
	case 2: 
		UpdateDefense(deltaTime);
		break;
	default :
		UpdateMenu(finishButtons,2);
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

void GameManager::UpdateMenu(Button buttons[], int length)
{
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
	{
		for (int i = 0; i < length; i++) {
			ButtonState buttonState = buttons[i].GetClick(*window);
			switch ((int)buttonState) {
			case 0:
				screen = State::Offense;
				return;
				break;
			case 1:
				window->close();
				break;
			case 2:
				Reset();
				return;
				break;
			}
		}
	}
}

void GameManager::Reset()
{
	playerTouched = true;
	player = { { windowX / 2 - playerSize , windowY / 2 - playerSize },200,50 };
	enemy = std::move(Enemy{100, 100, 50, 0, windowX, 0, 70 });
	Init();
	DestroyBullets();
	screen = State::Offense;
}
